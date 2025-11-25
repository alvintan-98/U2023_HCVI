#pragma once

#ifdef __linux__

#include <string>
#include <vector>

namespace LTXC { namespace Uipc {
    // If the /opt/ltx/testers/TESTER_NAME/ports directory cannot be
    // found or opened (or has not yet been created), then the directory
    // returned by this class will be used instead as a secondary backup.

    class PortsDir
    {
    public:
        static std::string getFilename(const std::string& tester,
                                       const std::string& service);
        static std::string getPortsDir(const std::string& tester);
    };
}}
#endif
