#pragma once

#include "core/workspace_qualification.hpp"

#include <windows.h>
#include <iosfwd>
#include <string>

namespace gwin::windows {

// Data only. The supervisor never receives a COM pointer from the worker.
struct WorkspaceAcquisition {
    HRESULT apartment_init{E_PENDING}, apartment_read{E_PENDING};
    HRESULT activation{E_PENDING}, service{E_PENDING}, identity{E_PENDING};
    HRESULT interface_again{E_PENDING}, identity_again{E_PENDING};
    HRESULT provider_blanket{E_PENDING}, service_blanket{E_PENDING};
    HRESULT rpc_options{E_PENDING}, locality_read{E_PENDING};
    DWORD apartment{MAXDWORD}, apartment_qualifier{MAXDWORD}, locality{MAXDWORD};
    DWORD provider_authn_level{MAXDWORD}, service_authn_level{MAXDWORD};
    bool registration{}, pinned_files{}, canonical_identity{}, client_proxy{}, released{};

    bool acquired() const;
};

bool workspace_acquisition_build(const qualification::Build&);
void inspect_workspace_acquisition_files(WorkspaceAcquisition&);
void acquire_workspace_candidate(WorkspaceAcquisition&);
void report_workspace_acquisition(const WorkspaceAcquisition&, std::ostream&);
bool workspace_topology_contract(const qualification::Build&);
bool workspace_topology_proxies();
bool read_workspace_topology(WorkspaceAcquisition&, qualification::Snapshot&);
std::string report_workspace_topology(const qualification::Snapshot&);

#ifdef GWIN_ACTIVATION_TEST
bool check_workspace_acquisition_policy();
bool check_workspace_topology_policy();
#endif

} // namespace gwin::windows
