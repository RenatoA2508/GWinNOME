"""Rebuild reviewed 01B-R2 tables from local trial folders. Standard library only."""
import argparse
import csv
import hashlib
import json
import math
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path
from statistics import median

parser = argparse.ArgumentParser()
parser.add_argument("output", type=Path)
parser.add_argument("series", nargs="+", type=Path)
parser.add_argument("--partial", action="store_true", help="Include interrupted series separately")
args = parser.parse_args()
args.output.mkdir(parents=True, exist_ok=False)
tables = defaultdict(list)
latencies = defaultdict(list)
usage = defaultdict(list)
calls = "threadId atom open times close marker root owner style visible dwm placement iconic zoomed rect foreground".split()


def read(path):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream))


def digest(folder):
    sha = hashlib.sha256()
    for file in sorted(folder.iterdir(), key=lambda p: p.name):
        if file.name in {"pairs.csv", "runs.csv", "latency.csv", "usage.csv"}:
            continue
        with file.open("rb") as stream:
            sha.update(file.name.encode() + b"\0" + hashlib.file_digest(stream, "sha256").digest())
    return sha.hexdigest()


def equal(a, b, fields=("left", "top", "right", "bottom")):
    return a and b and all(a[k] != "" and a[k] == b[k] for k in fields)


def distribution(values):
    values = sorted(values)
    return dict(n=len(values), **{label: values[math.ceil(len(values)*pct/100)-1] if values else None
                                 for label, pct in zip(("p50", "p95", "p99", "maximum"), (50, 95, 99, 100))})


def resources(rows, times, meta, info):
    hz = meta["hz"]
    intervals = {"full": (0, int(rows[-1]["qpc"]))}
    if "idleStart" in times:
        intervals.update(idle=(times["idleStart"], times["activeStart"]),
                         normal=(times["activeStart"], times["burstStart"]))
        machine = [int(r["qpc"]) for r in rows if r["role"] == "system"]
        left = max((q for q in machine if q < times["burstStart"]), default=None)
        right = min((q for q in machine if q > times["burstEnd"]), default=None)
        if left and right:
            intervals["burstBracket"] = left, right + hz/4
    fields = ("working", "resident", "commit", "handles", "threads")
    for role in sorted({r["role"] for r in rows}):
        samples = [r for r in rows if r["role"] == role and not r["error"]]
        for phase, (start, end) in intervals.items():
            values = [r for r in samples if start <= int(r["qpc"]) <= end]
            seconds = core = cpu = None
            if len(values) >= 2:
                a, b = values[0], values[-1]
                seconds = (int(b["qpc"])-int(a["qpc"]))/hz
                core = (int(b["cpu100ns"])-int(a["cpu100ns"]))/10000/seconds
                cpu = core/(10*meta["logical"])
            peaks = {k: max((int(r[k]) for r in values if r[k]), default=None) for k in fields}
            row = dict(**info, role=role, phase=phase, n=len(values), seconds=seconds,
                       cpu=cpu, coreMsPerSec=core, **peaks)
            tables["resources"].append(row)
            usage[info["series"], info["cell"], role, phase].append(row)
        if role == "observer" and info["series"] in ("Cycles", "Brief", "Soak"):
            for q in range(4):
                part = samples[len(samples)*q//4:len(samples)*(q+1)//4]
                if part:
                    stats = {k: median(int(r[k]) for r in part if r[k]) if all(r[k] for r in part)
                             else None for k in fields}
                    tables["plateau"].append(dict(**info, quarter=q+1, n=len(part), **stats))


def analyze(folder, series, meta, file):
    name = file.name.removesuffix(".fixture.csv")
    size, mode, repeat = name.split("-")
    info = dict(series=series, cell=size+"-"+mode, run=name)
    hz = meta["hz"]
    def get(suffix):
        path = folder / (name + suffix)
        return read(path) if path.exists() else []
    def metric(label, values):
        for run in (name, "pool"):
            latencies[series, info["cell"], run, label].extend(values)
    fixture = read(file)
    samples = get(".resources.csv")
    times = {f["action"]: int(f["request"]) for f in fixture}
    resources(samples, times, meta, info)
    ops = [f for f in fixture if f["action"] not in
           ("ready", "minute", "idleStart", "activeStart", "burstStart", "burstEnd")]
    normal = [f for f in ops if f["action"] == "normal"]
    burst = [f for f in ops if f["action"] == "burst"]
    run = dict(**info, operations=len(ops), confirmed=sum(f["ok"] == "1" for f in ops),
               normal=len(normal), sampleErrors=sum(bool(x["error"]) for x in samples))
    tables["runs"].append(run)
    if series in ("Brief", "Cycles"):
        run["cycleSeconds"] = (int(ops[-1]["confirm"])-int(ops[0]["request"]))/hz
    if mode == "stock":
        return
    pubs = get(".csv")
    last = pubs.pop()
    assert last["reason"] == "stop"
    events = get(".csv.events.csv")
    checks = get(".csv.audit.csv")
    audit = [a for a in checks if a["complete"] == "1"]
    run.update({k: last.get(k) for k in ("received", "peak", "merged", "lost", "overflow",
               "resync", "failed", "unknown", "denied", "after", "hooks", "wts", "session",
               "full", "incremental", "escalations", "processedLoss", "inspected", "membership")})
    run.update(batches=len(pubs), degraded=sum(int(p["degraded"]) for p in pubs),
               ownFocus=sum(p["ownForeground"] == "1" for p in pubs))
    if mode in ("r1A", "r1B") or series == "Baseline":
        run.update(full=len(pubs), incremental=0, escalations=0, membership=0)
    costs = get(".csv.cost.csv")
    if costs:
        amounts = {x["stage"]: int(x["calls"]) for x in costs}
        run["controlFiltered"] = amounts.get("filteredControl")
        run["callbacks"] = amounts["receive"]
        native = sum(amounts[k] for k in calls)
        run.update(inspected=amounts["inspect"], native=native, scheduled=amounts.get("health"), intake=amounts.get("intake"), joined=amounts.get("joined"), openDenied=amounts["openDenied"],
                   timesDenied=amounts["timesDenied"], otherError=amounts["otherDenied"])
        tables["queries"].append(dict(**info, **{k: amounts[k] for k in calls}))
        for c in costs:
            hist = [int(v) for v in c["histogram"].split()]
            if not sum(hist):
                continue
            assert sum(hist) == int(c["calls"])
            def bound(p):
                total = 0
                for i, n in enumerate(hist):
                    total += n
                    if total >= math.ceil(sum(hist)*p):
                        return min(2**i-1, int(c["max"]))*1000/hz
            tables["stages"].append(dict(**info, stage=c["stage"], n=sum(hist),
                totalMs=int(c["ticks"])*1000/hz, meanUs=int(c["ticks"])*1e6/hz/sum(hist),
                p50UpperMs=bound(.5), p95UpperMs=bound(.95), p99UpperMs=bound(.99),
                maxMs=int(c["max"])*1000/hz))
    if audit:
        def changed(a):
            return any(int(a[k]) for k in ("missing", "extra", "different"))
        run.update(audits=len(audit), incomplete=len(checks)-len(audit),
                   diffChecks=sum(map(changed, audit)),
                   syntheticDiffChecks=sum(int(a["syntheticDiff"]) > 0 for a in audit),
                   syntheticUnknownChecks=sum(int(a["syntheticUnknown"]) > 0 for a in audit),
                   lastAuditDiff=int(changed(audit[-1])), lastSynthetic=audit[-1]["synthetic"])
        columns = "missing extra different unknown syntheticDiff syntheticUnknown duplicateKeys duplicateTokens duplicateTags identityDiff identityUnknown visibilityDiff boundsDiff cloakDiff ownerDiff showDiff styleDiff focusDiff"
        tables["audit"].append(dict(**info, **{k: sum(int(a[k]) for a in audit) for k in columns.split() if k in audit[0]}))
    if series in ("Profile","Health","Baseline"):
        run["timed"] = mode not in ("A","stock")
    if mode == "minimal":
        return
    states = defaultdict(dict)
    by_id = defaultdict(set)
    by_tag = defaultdict(set)
    duplicates = renew_create = 0
    creates = {(e["version"], e["tag"]) for e in events if e["kind"] == "0"}
    for s in get(".csv.states.csv"):
        v, tag, token = s["version"], s["tag"], s["instance"]
        duplicates += tag in states[v]
        states[v][tag] = s
        if token != "0":
            if by_tag[tag] and token not in by_tag[tag]:
                renew_create += (v, tag) in creates
            by_tag[tag].add(token)
            by_id[token].add(tag)
    published = {t for group in states.values() for t in group}
    run.update(tags=len(published), identities=sum(map(len, by_tag.values())),
               renewals=sum(len(x)-1 for x in by_tag.values()), renewCreate=renew_create,
               duplicateTags=duplicates, crossedIds=sum(len(x)>1 for x in by_id.values()),
               untraced=int(last["received"])-int(last["lost"])-sum(int(e["count"]) for e in events))
    if series in ("Brief","Cycles"):
        for tag in range(1,1001):
            tables["continuity"].append(dict(**info, tag=tag, published=int(str(tag) in published),
                identities=len(by_tag[str(tag)])))
        metric("life", [(int(b["request"])-int(a["confirm"]))*1000/hz for a,b in zip(ops[::2],ops[1::2])])
        metric("gap", [(int(b["request"])-int(a["confirm"]))*1000/hz for a,b in zip(ops[1::2],ops[2::2])])
    if normal:
        end = times.get("burstStart", times["destroy"])
        start = times.get("activeStart",int(normal[0]["request"]))
        groups = [e for e in events if start <= int(e["t1"]) < end]
        valid = [e for e in groups if e["valid"] == "1"]
        run.update(groups=len(groups), valid=len(valid), invalid=len(groups)-len(valid),
                   admitted=sum(int(e["count"]) for e in groups),
                   untagged=sum(int(e["count"]) for e in groups if e["tag"]=="0"))
        metric("allInternal", [(int(e["t3"])-int(e["t1"]))*1000/hz for e in valid])
        pairs = []
        until = {}
        for f in reversed(normal):
            tag = f["tag"]
            t0 = int(f["request"])
            limit = until.get(tag,end)
            until[tag] = t0
            if f["ok"] == "1":
                for e in valid:
                    if e["kind"]!="4" or e["tag"]!=tag or not t0 <= int(e["t1"]) < limit:
                        continue
                    if equal(states[e["version"]].get(tag), f):
                        a,b,c = (int(e[k]) for k in ("t1","t2","t3"))
                        pairs.append((a-t0,b-a,c-b,c-a,c-t0,int(f["confirm"])-t0))
                        break
        run.update(paired=len(pairs), unmatched=len(normal)-len(pairs),
                   unpairedLocation=sum(int(e["count"]) for e in groups if e["kind"]=="4")-len(pairs))
        for i, label in enumerate(("delivery","queue","processing","internal","observable","confirmation")):
            metric(label,[p[i]*1000/hz for p in pairs])
        batches = {e["version"]:int(e["t3"])-int(e["t2"]) for e in groups}
        metric("batch", [v*1000/hz for v in batches.values()])
    if "idleStart" in times:
        idle = [e for e in events if times["idleStart"]<=int(e["t1"])<times["activeStart"]]
        run["idleEvents"] = sum(int(e["count"]) for e in idle)
    if burst:
        goal = {f["tag"]:f for f in burst}
        finish = int(burst[-1]["confirm"])
        end = next(int(f["request"]) for f in ops if f["action"]=="destroy")
        cutoff = finish + hz/2
        run["burstConfirmed"] = sum(f["ok"]=="1" for f in burst)
        prior = [p for p in pubs if int(p["qpc"])<times["burstStart"]]
        matched = None
        for pub in pubs:
            t = int(pub["qpc"])
            if t < finish or t >= end:
                continue
            diff = sum(not equal(states[pub["version"]].get(k),f) for k,f in goal.items())
            if t <= cutoff:
                run["burstDiff"] = diff
            if not diff and matched is None and pub["degraded"]=="0" and prior and (
                int(pub.get("processedLoss",0)) > int(prior[-1].get("processedLoss",0))):
                matched = (t-finish)*1000/hz
        check = next((a for a in audit if cutoff<=int(a["qpc"])<end),None)
        if check:
            run["controlDiff"] = sum(int(check[k]) for k in ("missing","extra","different"))
            run["controlUnknown"] = check["unknown"]
        if check and int(check["synthetic"])==len(goal) and check["syntheticDiff"]==check["syntheticUnknown"]=="0":
            run["convergenceMs"] = matched
    if series.startswith("Lifecycle"):
        ids = set()
        for f, nxt in zip(fixture[8:16],fixture[9:17]):
            cutoff = int(f["confirm"])+hz/2
            a = next((c for c in audit if cutoff <= int(c["qpc"]) < int(nxt["request"])), None)
            s = states[a["version"]].get("1") if a else None
            if s:
                ids.add(s["instance"])
            ok = bool(a and a["synthetic"] == "8" and a["syntheticDiff"] == a["syntheticUnknown"] == "0"
                      and equal(s,f,("visible","show","left","top","right","bottom")))
            tables["lifecycle"].append(dict(**info, action=f["action"], evaluated=int(a is not None),
                match=int(ok), globalDiff=int(changed(a)) if a else None, globalUnknown=a["unknown"] if a else None))
        run["sourceIdentities"] = len(ids)
    if series == "Soak":
        stamps = [int(x["qpc"]) for x in pubs]
        moves = [f for f in ops if f["action"]=="soak"]
        run["duration"] = (int(next(f for f in ops if f["action"]=="destroy")["request"]) -
                           int(moves[0]["request"]))/hz
        mismatches = skipped = 0
        for i,f in enumerate(moves):
            cutoff = int(f["confirm"])+hz/2
            if i+1<len(moves) and int(moves[i+1]["request"])<=cutoff:
                skipped += 1
                continue
            index = bisect_right(stamps,cutoff)-1
            s = states[pubs[index]["version"]].get(f["tag"]) if index>=0 else None
            mismatches += not equal(s,f,("visible","show","left","top","right","bottom"))
        run.update(soakMoves=len(moves), soakMismatch=mismatches, soakSkipped=skipped)
        observers = [s for s in samples if s["role"]=="observer" and not s["error"]]
        run["longestGap"] = max((int(b["qpc"])-int(a["qpc"]))/hz for a,b in zip(observers,observers[1:]))
        run["minHandles"] = min(int(s["handles"]) for s in observers)
        run["lastHandles"] = observers[-1]["handles"]
        run["lastResident"] = observers[-1]["resident"]
        run["lastCommit"] = observers[-1]["commit"]


for folder in args.series:
    complete = (folder/"complete.txt").exists()
    if not complete and not args.partial:
        raise ValueError(f"Incomplete series {folder.name}")
    meta = json.loads((folder/"manifest.json").read_text(encoding="utf-8-sig"))
    series = meta["trial"]
    if series == "Profile" and meta["revision"].startswith("429e37a"):
        series = "Baseline"
    if not complete:
        series += "-partial-" + folder.name.split("-")[-1][:6]
    if any(m["series"] == series for m in tables["manifests"]):
        raise ValueError("Keep separate attempts in separate outputs")
    manifest = {k:meta[k] for k in ("revision","observer","fixture","collector","build","ubr",
                                   "edition","hz","logical","memoryKiB","power","battery","compiler","sdk")}
    control = meta.get("control",{})
    tables["manifests"].append(dict(series=series, **manifest, digest=digest(folder),
        start=meta["start"], request=meta.get("powerRequest"), controlRevision=control.get("revision"), controlObserver=control.get("observer"),
        controlFixture=control.get("fixture")))
    for file in sorted(folder.glob("*.fixture.csv")):
        if not complete:
            root = file.name.removesuffix(".fixture.csv")
            if "-stock-" not in root:
                rows = read(folder / (root+".csv"))
                if not rows or rows[-1]["reason"] != "stop":
                    print("Unfinished observer", series, root)
                    continue
        analyze(folder,series,meta,file)
for (series,cell,run,metric), values in sorted(latencies.items()):
    tables["latency"].append(dict(series=series, cell=cell, run=run, metric=metric, **distribution(values)))
for (series,cell,role,phase), rows in sorted(usage.items()):
    values = [x["cpu"] for x in rows if x["cpu"] is not None]
    cores = [x["coreMsPerSec"] for x in rows if x["coreMsPerSec"] is not None]
    peaks = {k:max((x[k] for x in rows if x[k] is not None),default=None)
             for k in ("working","resident","commit","handles","threads")}
    tables["summary"].append(dict(series=series, cell=cell, role=role, phase=phase,
        n=len(values), cpuMin=min(values,default=None), cpuMedian=median(values) if values else None,
        cpuMax=max(values,default=None), coreMedian=median(cores) if cores else None, **peaks))
# Paired deltas use the same run index and telemetry modality. Stock is shared.
def paired(series,run,metric,first,second):
    if first is None or second is None:
        return
    a,b = float(first),float(second)
    tables["comparison"].append(dict(series=series, run=run, metric=metric, r1=a, r2=b,
                                   delta=b-a, pct=(b-a)*100/a if a else None))


for series in ("Matrix", "Idle"):
    for table, fields, dimensions in (
            ("runs", ("full","received","failed","paired","idleEvents"), ()),
            ("resources", ("cpu","coreMsPerSec","working","resident","commit","handles","threads"), ("phase",)),
            ("latency", ("p50","p95","p99","maximum"), ("metric",))):
        indexed = {(r["cell"],r["run"],*(r[k] for k in dimensions)):r for r in tables[table]
                   if r["series"]==series and r.get("role","observer")=="observer"}
        for (cell,run,*group),r in indexed.items():
            if cell not in ("20-A", "20-B"):
                continue
            control = indexed.get((cell.replace("20-","20-r1"),run.replace("20-","20-r1"),*group))
            if control:
                for field in fields:
                    name = cell+"-pool" if run=="pool" else run
                    paired(series,name,".".join([*group,field]),control.get(field),r.get(field))
for name, rows in tables.items():
    if not rows:
        continue
    with (args.output/(name+".csv")).open("w",encoding="utf-8",newline="") as stream:
        writer = csv.DictWriter(stream,fieldnames=list(dict.fromkeys(k for row in rows for k in row)),
                                lineterminator="\n")
        writer.writeheader()
        for row in rows:
            writer.writerow({k:round(v,7) if isinstance(v,float) else v for k,v in row.items()})
