/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include <string>
#include <vector>
#include <set>
#include <map>

namespace stgcore {
namespace CommUtils {
namespace ProcessInfo {
    std::string getProcessName();
    std::string getProcessName(unsigned int processId);
    // find the shared library or executable file that contains the passed in address
    std::string getBinaryFile(void *address = nullptr); 
    std::string getUserName();
    std::string getHomeDir();
    std::string getHostName();
    std::string getCommandLine(unsigned int processId);
    // get the user id of the process owner
    unsigned int             getProcessOwner(unsigned int processId);
    std::vector<std::string> getUserGroups();
    // get pids for the named process. Optionally match tester name and current user
    std::vector<unsigned int> getProcessIds(const std::string& processName, bool allUsers = false);
    // parse the environ file under /proc/<pid>/environ to the the envronment variables for the process,
    // only works for processes owned by the current user
    std::map<std::string, std::string> getProcessEnvironmentVariables(int pid);
    // special execute command. Strips LD_LIBRARY_PATH of unison directories.
    struct ExecuteResults
    {
        pid_t pid;    // only set if wait == false
        int   status; // only set if wait == true
        ExecuteResults()
            : pid(-1)
            , status(-1)
        {
        }
    };
    ExecuteResults executeUnisonProcess(const std::string&              exePath,
                                        const std::vector<std::string>& args,
                                        bool                            wait    = false,
                                        const std::string&              logFile = "");
    unsigned int   getProcessId();
    unsigned int   getParentId();
    unsigned int   getParentId(unsigned int processId);
    unsigned int   getUserId();

    bool isProcessRunning(unsigned int processId);
    // check if the process is specific to the testerName
    bool isTesterProcess(int pid, std::string const& testerName);
    // recurcively get all children of the passed in process which match the list in processNames
    // if processNames is empty, return all children
    std::set<unsigned int> getChildren(unsigned int processId, std::set<std::string> const& processNames);
};
}
}
