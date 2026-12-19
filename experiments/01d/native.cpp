#include "native.hpp"
#include <shlobj.h>
#include <shellscalingapi.h>
#include <sddl.h>
#include <wtsapi32.h>
#include <algorithm>
#include <tuple>

namespace explorer {
Box box(RECT r) { return {r.left,r.top,r.right,r.bottom}; }
RECT rect(Box b) { return {b.left,b.top,b.right,b.bottom}; }
std::wstring format(Box b) {
    return L"(" + std::to_wstring(b.left) + L", " + std::to_wstring(b.top) + L", " +
           std::to_wstring(b.right) + L", " + std::to_wstring(b.bottom) + L")";
}
static BOOL CALLBACK collect(HMONITOR monitor,HDC,LPRECT,LPARAM data) {
    auto& s = *reinterpret_cast<Snapshot*>(data);
    MONITORINFO info{sizeof(info)};
    UINT x{},y{};
    if (s.count == s.screens.size() || !GetMonitorInfoW(monitor,&info) ||
        FAILED(GetDpiForMonitor(monitor,MDT_EFFECTIVE_DPI,&x,&y)) || !x || x!=y) return FALSE;
    Display d{box(info.rcMonitor),box(info.rcWork),x};
    if (!inside(d.work,d.monitor)) return FALSE;
    s.screens[s.count++] = d;
    if (info.dwFlags & MONITORINFOF_PRIMARY) std::swap(s.screens[0],s.screens[s.count-1]);
    return TRUE;
}
Snapshot snapshot() {
    Snapshot s{};
    if (!EnumDisplayMonitors(nullptr,nullptr,collect,reinterpret_cast<LPARAM>(&s)) || !s.count) return {};
    std::sort(s.screens.begin()+1,s.screens.begin()+s.count,[](const Display& a,const Display& b){
        return std::tie(a.monitor.left,a.monitor.top) < std::tie(b.monitor.left,b.monitor.top);
    });
    return s;
}
bool standard() {
    Handle t;
    TOKEN_ELEVATION_TYPE kind{};
    TOKEN_ELEVATION elevation{};
    DWORD bytes{};
    return OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&t.value) &&
        GetTokenInformation(t.value,TokenElevationType,&kind,sizeof(kind),&bytes) && kind==TokenElevationTypeDefault &&
        GetTokenInformation(t.value,TokenElevation,&elevation,sizeof(elevation),&bytes) && !elevation.TokenIsElevated;
}
bool console() {
    DWORD id{},size{};
    LPWSTR buffer{};
    if (!ProcessIdToSessionId(GetCurrentProcessId(),&id) || id!=WTSGetActiveConsoleSessionId() ||
        !WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE,id,WTSSessionInfoEx,&buffer,&size)) return false;
    auto info=reinterpret_cast<WTSINFOEXW*>(buffer);
    bool ok=size>=sizeof(*info) && info->Level==1 &&
        info->Data.WTSInfoExLevel1.SessionState==WTSActive &&
        info->Data.WTSInfoExLevel1.SessionFlags==WTS_SESSIONSTATE_UNLOCK;
    WTSFreeMemory(buffer);
    return ok;
}
DWORD shellProcess() {
    DWORD pid{};
    HWND shell=GetShellWindow();
    if (shell) GetWindowThreadProcessId(shell,&pid);
    return pid;
}
struct PrivateSecurity {
    PSECURITY_DESCRIPTOR descriptor{};
    SECURITY_ATTRIBUTES attr{sizeof(attr),nullptr,FALSE};
    PrivateSecurity() {
        if (ConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:P(A;;GA;;;OW)",SDDL_REVISION_1,
                                                                 &descriptor,nullptr)) attr.lpSecurityDescriptor=descriptor;
    }
    ~PrivateSecurity(){ if (descriptor) LocalFree(descriptor); }
};
HANDLE exclusiveEvent(const wchar_t* name,bool manual) {
    PrivateSecurity security;
    if (!security.descriptor) return nullptr;
    HANDLE h=CreateEventW(&security.attr,manual,FALSE,name);
    if (h && GetLastError()==ERROR_ALREADY_EXISTS) { CloseHandle(h); return nullptr; }
    return h;
}
static std::wstring path() {
    PWSTR folder{};
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&folder))) return {};
    std::wstring file(folder);
    CoTaskMemFree(folder);
    return file+L"\\GWinNOME-01D-v1.bin";
}
// Detect accidental corruption, including geometry and operation phase.
static unsigned signature(const Record& r) {
    unsigned sum=2166136261u;
    auto bytes=reinterpret_cast<const unsigned char*>(&r);
    for (size_t i=0;i<offsetof(Record,checksum);++i) sum=(sum^bytes[i])*16777619u;
    return sum;
}
static Read readAt(const std::wstring& file, Record& r) {
    if (file.empty()) return Read::invalid;
    Handle h(CreateFileW(file.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,
                         FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
    if (!h.value) return GetLastError()==ERROR_FILE_NOT_FOUND ? Read::absent : Read::invalid;
    DWORD bytes{};
    if (GetFileSize(h.value,nullptr)!=sizeof(r) || !ReadFile(h.value,&r,sizeof(r),&bytes,nullptr) ||
        bytes!=sizeof(r) || r.magic!=Record{}.magic || r.version!=1 || r.checksum!=signature(r) ||
        !r.baseline.count || r.baseline.count>r.baseline.screens.size() || r.stage>Stage::conflict) return Read::invalid;
    return Read::valid;
}
static bool saveAt(const std::wstring& file,Record r) {
    if (file.empty()) return false;
    auto temp=file+L".tmp";
    PrivateSecurity security;
    if (!security.descriptor) return false;
    r.checksum=signature(r);
    {
        Handle h(CreateFileW(temp.c_str(),GENERIC_WRITE,0,&security.attr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));
        if (!h.value) return false;
        DWORD written{};
        if (!WriteFile(h.value,&r,sizeof(r),&written,nullptr) || written!=sizeof(r) || !FlushFileBuffers(h.value)) return false;
    }
    return MoveFileExW(temp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
}
Read readRecord(Record& r) {return readAt(path(),r);}
bool saveRecord(Record r) {return saveAt(path(),r);}
#ifdef EXPLORER_STORAGE_TEST
bool storageTest(const std::wstring& file) {
    Record baseline{},out{};
    baseline.baseline.count=1;
    baseline.baseline.screens[0]={{-100,0,100,200},{-100,0,100,160},120};
    if(readAt(file,out)!=Read::absent || !saveAt(file,baseline) || readAt(file,out)!=Read::valid ||
       out.baseline!=baseline.baseline)return false;
    {
        Handle exclusive(CreateFileW(file.c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,0,nullptr));
        if(!exclusive.value || readAt(file,out)!=Read::invalid)return false;
    }
    {
        Handle corrupt(CreateFileW(file.c_str(),GENERIC_WRITE,0,nullptr,OPEN_EXISTING,0,nullptr));
        DWORD bytes{};DWORD zero{};
        if(!corrupt.value || !WriteFile(corrupt.value,&zero,sizeof(zero),&bytes,nullptr) || bytes!=sizeof(zero))return false;
    }
    return readAt(file,out)==Read::invalid;
}
#endif
int recover() {
    const auto start=GetTickCount64();
    Handle request(OpenEventW(EVENT_MODIFY_STATE,FALSE,releaseName));
    const DWORD error=GetLastError();
    // Hold the instance slot through post-mortem verification and journal update.
    Handle slot(request.value ? nullptr : exclusiveEvent(instanceName));
    if (!request.value && (error!=ERROR_FILE_NOT_FOUND || !slot.value)) return 3;
    if (request.value) {
        Handle ack(OpenEventW(SYNCHRONIZE|EVENT_MODIFY_STATE,FALSE,ackName));
        if (!ack.value || !ResetEvent(ack.value) || !SetEvent(request.value)) return 3;
        if (WaitForSingleObject(ack.value,5000)!=WAIT_OBJECT_0) return 4;
    }
    Record r{};
    auto status=readRecord(r);
    if (status==Read::absent) return 2; // operable, no recorded baseline
    if (status!=Read::valid || r.stage==Stage::conflict ||
        (request.value && r.stage!=Stage::verified)) return 3;
    ULONGLONG match{};
    while (GetTickCount64()-start<=5000) {
        auto current=snapshot();
        auto now=GetTickCount64();
        if (now-start>5000) break;
        if (current!=r.baseline) match=0;
        else if (!match) match=now;
        else if (now-match>=250) {
            if (!request.value && r.stage!=Stage::verified) {
                r.stage=Stage::verified;
                if (!saveRecord(r)) return 3;
            }
            return 0;
        }
        Sleep(50);
    }
    return 4;
}
}
