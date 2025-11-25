#pragma once
#include <string>
#include <map>
#include <vector>
#include <filesystem>

// This is a collection of utilities related to the workstation
namespace stgcore {
namespace CommUtils {
namespace TesterHost {
    struct DirectoryEntry
    {
        std::string name;
        bool        isDirectory;
        uint32_t    permissions;
        int64_t     size;
        int64_t     modifiedTime;
    };

    std::string                        getTesterName(const std::string& testerNameOrPath);
    std::string                        getTesterPath(const std::string& testerNameOrPath);
    std::string                        getBaseTesterName(const std::string& testerNameOrPath);
    std::string                        getBaseTesterPath(const std::string& testerNameOrPath);
    std::string                        getInstanceTesterName(const std::string& testerNameOrPath, int instance);
    bool                               isInstance(const std::string& testerNameOrPath);
    int                                instanceNumber(const std::string& testerNameOrPath);
    std::vector<std::string>           listDirectory(const std::string& path);
    std::vector<DirectoryEntry>        GetFileInfo(const std::string& Path);
    std::vector<std::string>           getSimulatorList();
    std::string                        getSetOSRelease();
    pid_t                              checkForUtlmon(const std::string& testerNameOrPath, std::string& release, std::string& buildNumber, unsigned int& userId);
    pid_t                              execute(const std::string& path, const std::string& args, const std::map<std::string, std::string>& envVars, int outputFd);
    std::string                        GetHardwareName();
    std::string                        readCommandLine(const std::filesystem::path& process);
    bool                               parseMIUServerCommandLine(const std::string& cmdline, std::string& testerName);
    bool                               parseUtlmonCommandLine(const std::string& cmdline, std::string& testerName, std::string& releaseArchPath);
    std::map<std::string, std::string> makeEnvVars(const std::string& release, const std::string& buildNumber, const std::string& testerName, const std::string& extraLdLibraryPaths = "", const std::string& tpraFile = "");
    int                                openLogFile(const std::string& filename);
    std::string                        getPstack(int pid);
    bool                               isInstrumentedBuild();
    bool                               getTesterReleaseNameAndBuildNumber(const std::string& tester, std::string& releaseName, std::string& buildNumber);
    std::vector<std::string>           getRunningSessions(); // get the running sims on this host
    // find a unison tools executable in a variety of search paths
    std::string findUnisonToolsExecutable(const std::string& unisonToolsRelativePath, // path to exe relative to unison tools root, e.g. Producer/bin/uxi2evxa
                                          const std::string& envVar);                 // environment variable specific to this exec, e.g. UXI2EVXA

    // Get the list of available default simulators, if ReleaseOrTpraFile is blank, use the currently selected OS
    // Returns a vector of pairs in which the first value is the name of the default sim and the second is the path to the unison_config file
    std::vector<std::pair<std::string, std::string>> GetDefaultSimulatorList(std::string const& releaseName, std::string const& buildNumber);
    std::filesystem::path getDefaultSimulatorListPath(std::string const& releaseName, std::string const& buildNumber);

    // Create a new simulator in the user's synchro_sim directory, returns the full path to the new simulator
    std::string MakeUserSimulator(std::string const& /* simulator name */, std::string const& /* unison_config */);
};
}
}
