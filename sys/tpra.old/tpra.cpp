#include "tpra.h"
#include <boost/filesystem.hpp>
#include <boost/range/iterator_range_core.hpp>
#include "cfg_profile.hxx"
#include <sys/utsname.h>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <string>


//release should be optional if its not set
namespace fs = boost::filesystem;

namespace {
    const std::vector<std::string> trackedEvnVar = {"CONTROL_PATH", "CTM_PATH", "LD_LIBRARY_PATH",
                                                    "LTXPATH", "OPERATOR_TP_PATH","PATH", "TESTER_ROOT",
                                                    "TRILLIUM_DIR", "TARGET_NAME", "wk", "STAGE1_DIR", "STAGE2_DIR"
                                                    "STAGE3_DIR", "STAGE_DIR", "STAGE_DIR_C",
                                                    "STAGE_DIR_O", "XFILESEARCHPATH"};

    const char *CFG_SITE_FILE_NAME = "/opt/ltx/site/options.cfg";
    const char *USER_SECTION_NAME = "user_controls";

    bool MatchReleaseInTpraFile(const std::string &file, const std::string &validateRelease)
    {
        UTL::TPRA::TpraDetails tpraDetails(file, true); // Don't auto resolve build number as we can get into an endless loops
        //if (!tpraDetails.Valid())
        //    throw std::runtime_error(tpraDetails.GetErrors()[0]); // Remove throw
        return validateRelease == tpraDetails.GetVersion();
    }
    
    std::vector<std::string> GetAllTpraFilesInDirectory(const std::string &directory, const std::string &validateRelease = "")
    {
        std::vector<std::string> fileList;
        if (!fs::exists(directory))
            return fileList;

        boost::iterator_range<fs::directory_iterator> rng = boost::make_iterator_range(fs::directory_iterator(directory), fs::directory_iterator());
        for(auto const& entry : rng)
        {
            auto const& p = entry.path();
            if (p.extension() == ".tpra")
                if (validateRelease.empty() || MatchReleaseInTpraFile(p.string(), validateRelease))
                    fileList.push_back(p.string());
        }
        return fileList;
    }

    std::vector<std::string> ReadSiteDefaultTpraFile(const std::string &release)
    {
        std::vector<std::string> fileList;
        fs::path path("/opt/ltx/site/"+release+"Default.tpra");
        if (fs::exists(path) && MatchReleaseInTpraFile(path.string(), release))
            fileList.push_back(path.string());
        return fileList;
    }

    std::vector<std::string> ReadOptionsForTpraPaths(const std::string &release)
    {
        std::vector<std::string> paths;
        CfgProfile mainCfg(getenv("LTXC_TPRA_UNIT_TEST")?"./options.cfg":CFG_SITE_FILE_NAME);
        mainCfg.Verbose(false);
        if (mainCfg.IsOpen()) 
        {
            mainCfg.SetSection(USER_SECTION_NAME);
            std::string dirs =  mainCfg.GetStr("tpra_file_directory");
            if (!dirs.empty())
            {
                size_t start;
                size_t end = 0;
                while ((start = dirs.find_first_not_of(':', end)) != std::string::npos)
                {
                    end = dirs.find(':', start);
                    std::string path = dirs.substr(start, end - start);
                    std::vector<std::string> files = GetAllTpraFilesInDirectory(path);
                    for (unsigned i = 0; i < files.size(); ++i)
                    {
                        if (fs::exists(files[i]) && MatchReleaseInTpraFile(files[i], release))
                            paths.push_back(files[i]);
                    }
                }
            }
        }
        return paths;
    }

    std::vector<std::string> ReadBuildsTpraFile(const std::string &release)
    {
        return GetAllTpraFilesInDirectory((fs::path("/opt") / "ltx" / "releases" / release / "tpra_files").string(), release);
    }

} // anonymous

namespace UTL { namespace TPRA {
    std::string GetArchName()
    {
        std::string arch_name;
        struct utsname name;
 
        uname(&name);
 
        if (std::string(name.sysname) == "Linux") 
        {
            if (std::string(name.release).find("2.4") == 0) // 2.4 kernel is exceptioned due to enVision
                arch_name =  std::string(name.machine) + "_" + name.sysname;
            else // everything else uses the full kernel revision
                arch_name = std::string(name.machine) + "_" + name.sysname + "_" + name.release;
            std::transform(arch_name.begin(), arch_name.end(), arch_name.begin(),
                [](unsigned char c){ return std::tolower(c); });
            size_t loc = arch_name.find('-');
            if (loc != std::string::npos)
                arch_name = arch_name.substr(0, loc);
        }
        return arch_name;
    }

    bool IsOldRelease(const std::string &release)
    {
        try
        {
            if (!fs::exists(fs::path("/opt/ltx/releases") / release ) && release == "U1.2.3")
                return true; // unit_test

            // the xml file is split into diag instrument plugin directories from U1709
            return fs::exists(fs::path("/opt/ltx/releases")
                              / release / GetArchName()
                              / "diagnostics/calibration_revisions.xml");
        }
        catch (...) {}
        return false;
    }

    bool ReleaseHasBuildNumber(const std::string& releaseName, const std::string& path)
    {
        try
        {
            return fs::exists(fs::path(path) / releaseName / "tpra_files" / "LatestBuild.tpra" );
        }
        catch (...) {}
        return false;
    }

    // Checks the file extension and if it is .una then change it to .tpra.
    // An empty string is returned if the extension wasn't either .una or .tpra.
    std::string ReplaceUnaWithTpra(const std::string &filename, bool checkExists)
    {
        try
        {
            fs::path filenamePath = fs::path(filename);
            auto extension = filenamePath.extension();
            std::string file;
            if (extension == ".una" || extension == ".tpra")
            {
                filenamePath.replace_extension("tpra");
                file = filenamePath.string();
            }
            if (fs::exists(file) || !checkExists)
                return file;
        }
        catch (...) {}
        return "";
    }

    // Get complete list of tpra files from:
    // /opt/ltx/releases/<release>/tpra_files
    // Customer release directory specified in options.cfg (filtered by release)
    // Customer default tpra file for release
    // Test program associated tpra file (error if release does not match)
    std::vector<std::string> GetTPRAFileList (const std::string& releaseName, const std::string& testProgramPath)
    {
        std::vector<std::string> paths;
        try
        {
            fs::path testProgramPathTpra = ReplaceUnaWithTpra(testProgramPath);
            if (fs::exists(testProgramPathTpra))
                paths.push_back(testProgramPathTpra.string());

            std::vector<std::string> tempPaths = ReadBuildsTpraFile(releaseName);
            paths.insert( paths.end(), tempPaths.begin(), tempPaths.end() );
            tempPaths = ReadOptionsForTpraPaths(releaseName);
            paths.insert( paths.end(), tempPaths.begin(), tempPaths.end() );
            tempPaths = ReadSiteDefaultTpraFile(releaseName);
            paths.insert( paths.end(), tempPaths.begin(), tempPaths.end() );
        }
        catch(...) { paths.clear(); }
        return paths;
    }

    std::vector<std::string> AutoPickTpraFile(const std::string& releaseName, const std::string& testProgramPath)
    {
        std::vector<std::string> files;
        fs::path testProgramPathTpra = ReplaceUnaWithTpra(testProgramPath);
            if (fs::exists(testProgramPathTpra))
                files.push_back(testProgramPathTpra.string());

        std::vector<std::string> tempPaths = ReadSiteDefaultTpraFile(releaseName);
        if (tempPaths.size() >= 1)
            files.push_back(tempPaths[0]);

        fs::path latest = "/opt/ltx/releases/" + releaseName + "/tpra_files/LatestBuild.tpra";
            if (fs::exists(latest))
                files.push_back(latest.string());
        return files;
        
    }

    std::string GetDefaultTPRAFile(const std::string& releaseName, const std::string& testProgramPath)
    {
        try
        {
            if (!testProgramPath.empty())
            {
                fs::path testProgramPathUna = ReplaceUnaWithTpra(testProgramPath);
                if (fs::exists(testProgramPathUna))
                    return testProgramPathUna.string();
            }

            std::vector<std::string> tempPaths;
            tempPaths = ReadSiteDefaultTpraFile(releaseName);
            if (tempPaths.size())
                return tempPaths[0];

            fs::path latest = "/opt/ltx/releases/" + releaseName + "/tpra_files/LatestBuild.tpra";
            if (fs::exists(latest))
                return latest.string();
            throw std::runtime_error("Missing file: " + latest.string());
        }
        catch (...) {}
        return "";
    }

    std::vector<std::string> GetCalRevisionPaths(const std::string &release, bool checkOld)
    {
        fs::path path = fs::path("/opt/ltx/releases") / release / GetArchName();
        if (checkOld && IsOldRelease(release)) // before U1709
            return std::vector<std::string> { (path / "diagnostics").string() };

        fs::path diagPath;
        if (!ReleaseHasBuildNumber(release))
        { // 1709
            diagPath = fs::path("/opt/ltx/releases/") / release / GetArchName() /
                                    "plugins" / "diagnostics" / "tasks";
        }
        else 
        { // U1909+
            auto file =  fs::path("/opt/ltx/releases") / release / "tpra_files" / "LatestBuild.tpra";
            TpraDetails tpraDetails(file.string());
            if (tpraDetails.Valid() && !tpraDetails.GetBuildNumber().empty())
            {
                diagPath = fs::path("/opt/ltx/releases/") / release / "updates" /
                                        tpraDetails.GetBuildNumber() / GetArchName() /
                                        "plugins" / "diagnostics" / "tasks";
            }
        }
        std::vector<std::string> paths;
        if (fs::exists(diagPath) && fs::is_directory(diagPath))
                for (auto const & entry : fs::recursive_directory_iterator(diagPath))
                    if (fs::is_regular_file(entry) && entry.path().filename() == "calibration_revisions.xml")
                        paths.push_back(entry.path().parent_path().string());

        return paths;
    }

    void SetTpraFileEnvironmentVariable(const std::string &envVar)
    {
        setenv("LTXC_TPRA_FILE", envVar.c_str(), 1);
    }

    bool SaveTpraEnvironmentFile()
    {
        try
        {
            //env has already been saved
            if(getenv("LTXC_TPRA_ENV")) return false;
            fs::path tmpFile = fs::path("/tmp/") / ("tpra_env." + fs::unique_path().string());
            std::ofstream tpraEnvfile;
            tpraEnvfile.open(tmpFile.string());
            for(auto itr = trackedEvnVar.begin(); itr != trackedEvnVar.end(); ++itr)
            {
                const char* envVar = getenv(itr->c_str());
                if (envVar != NULL)
                    tpraEnvfile <<"set:" << *itr  << ":" << envVar << "\n";
                else 
                    tpraEnvfile <<"unset:" << *itr  << "\n";
            }
            setenv("LTXC_TPRA_ENV", tmpFile.string().c_str(), 1);
            tpraEnvfile.close();
            return true;
        }
        catch (...) {}
        return false;
    }

    bool LoadTpraEnvironmentFile()
    {
        try
        {
            std::string line;
            std::string tmpFile = getenv("LTXC_TPRA_ENV")?:"";
            if(tmpFile.empty() || !fs::exists(tmpFile)) return false;
            std::ifstream tpraEnvfile(tmpFile);
            if(tpraEnvfile.is_open())
            {
                while(getline(tpraEnvfile,line))
                {
                    auto found = line.find(":");
                    if(found != std::string::npos)
                    {
                        std::string cmd  = line.substr(0,found);
                        std::string nameValue = line.substr(found+1);
                        found = nameValue.find(":");
                        if(found != std::string::npos && cmd == "set")
                            setenv(nameValue.substr(0,found).c_str(), nameValue.substr(found+1).c_str(), 1);
                        else if(found == std::string::npos && cmd == "unset")
                            unsetenv(nameValue.c_str());
                    }
                }
                tpraEnvfile.close();
                return true;
            }
        }
        catch (...) {}
        return false;
    }

    void ClearTpraEnvironmentFile()
    {
        try
        {
            std::string tmpFile = getenv("LTXC_TPRA_ENV")?:"";
            unsetenv("LTXC_TPRA_ENV");
            if(!tmpFile.empty() && fs::exists(tmpFile))
                fs::remove(tmpFile);
        }
        catch (...) {}
    }
}} // UTL::TPRA
