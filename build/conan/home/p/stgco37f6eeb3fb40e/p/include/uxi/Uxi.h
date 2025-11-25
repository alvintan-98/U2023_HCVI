//-----------------------------------------------------------------------------
//
// This is the one master file that all users of Uxi should include.
//
//-----------------------------------------------------------------------------

#pragma once

#include "idl/UxiIf.h"
#include "idl/ProgramEvents.h"

namespace LTXC {
namespace Uxi {
    // Start the UtlLauncher process so that we can communicate
    // with a local or remote tester or simulator.

    std::string StartUtlLauncher(const std::string& Hostname,
                                 const std::string& Username,
                                 const std::string& Password);

    // HostServer serves the TesterHost API, which enables RestartTester
    // among other commands
    void StartHostServer(const std::string& TesternameOrPath,
                         const std::string& Hostname = "",
                         const std::string& Username = "",
                         const std::string& Password = "");
}
}