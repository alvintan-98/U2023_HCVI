#pragma once

#include <map>
#include <string>

struct PidInfo
{
    std::string name;
    std::string exe;
    pid_t pid;
    pid_t ppid; // Parent process id
    pid_t grp;  // Process group id
};

typedef std::map<pid_t, PidInfo> ProcessMap;


//-----------------------------------------------------------------------------
//
// Find the process info for every process.
//
//-----------------------------------------------------------------------------

PidInfo ReadProcess(pid_t);
ProcessMap ReadAllProcesses();
