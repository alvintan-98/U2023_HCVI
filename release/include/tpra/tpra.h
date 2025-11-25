#pragma once
#include <string>
#include <vector>

#include "TpraDetails.h"

namespace UTL { namespace TPRA {
    // This function was copied from libsys to keep this library independent
    std::string GetArchName();

    // Checks to see if the release supports a build number.
    bool ReleaseHasBuildNumber(const std::string& releaseName, const std::string& path = "/opt/ltx/releases");

    // Get a complete list of tpra file found for a given release. If testProgramPath was paased in then it would also find
    // the test programs tpra file
    std::vector<std::string> GetTPRAFileList (const std::string& releaseName, const std::string& testProgramPath = "");

    // Get all tpra files in options.cfg and /opt/ltx/site without filtering
    // and also all files in the given release.
    std::vector<std::string> GetAllTPRAFileList (const std::string& releaseName);

    // Gets the default tpra file by looking in /opt/ltx/sites and then the build's tpra file
    std::string GetDefaultTPRAFile(const std::string& releaseName, const std::string& testProgramPath = "");

    // returns the file as a tpra file if it started as a una or tpra file. It will be an empty string if it's not a tpra/una file
    std::string ReplaceUnaWithTpra(const std::string &filename, bool checkExists = false);

    // Get the diagnostics path found in the release
    std::vector<std::string> GetCalRevisionPaths(const std::string &release);

    // Used by old tpra system
    void SetTpraFileEnvironmentVariable(const std::string &envVar = "");

    std::vector<std::string> AutoPickTpraFile(const std::string& releaseName, const std::string& testProgramPath);

    // Used to help environment varables from bleeding into launcher after optool respawns launcher when in tpra mode.
    bool SaveTpraEnvironmentFile();
    bool LoadTpraEnvironmentFile();
    void ClearTpraEnvironmentFile();
}}
