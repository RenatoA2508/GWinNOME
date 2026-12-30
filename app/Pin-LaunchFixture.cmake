file(SHA256 "${fixture}" fixture_sha)
file(WRITE "${output}.tmp"
    "#pragma once\n#define GWIN_LAUNCH_FIXTURE_PATH L\"${fixture}\"\n#define GWIN_LAUNCH_FIXTURE_SHA \"${fixture_sha}\"\n")
file(RENAME "${output}.tmp" "${output}")
