#include <set>
#include <map>
#include <sys/utsname.h>
#include "UnisonPlugin.h"
#include "UnisonRelease.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/file/PluginRevision.h"
#include <boost/filesystem.hpp>

namespace fs = boost::filesystem;

namespace {
    std::vector<std::string> tpraPathList;

    inline void appendList(std::vector<std::string> &target, const std::vector<std::string> &list)
    {
        target.insert(target.end(), list.begin(), list.end());
    }

    void appendList(std::vector<std::string> &target, const std::vector<UTL::Plugin::PathInfo> &pathInfo)
    {
        for (auto itr = pathInfo.begin(); itr != pathInfo.end(); ++itr)
            target.push_back(itr->libPath);
    }

    void appendList(std::vector<std::string> &target, const std::vector<UTL::Plugin::ToolInfo> &toolInfo)
    {
        for (auto itr = toolInfo.begin(); itr != toolInfo.end(); ++itr)
            target.push_back(itr->path);
    }

    inline bool compareVersion(const std::string &ver1, const std::string &ver2)
    {
        return (LTXC::Cosmos::SplitPluginRevision(ver1) < LTXC::Cosmos::SplitPluginRevision(ver2));
    }

    bool compareFunc(const std::string &dir1, const std::string &dir2)
    {
        fs::path path1 = dir1;
        fs::path path2 = dir2;
        if (path1.parent_path().string() == path2.parent_path().string())
            return compareVersion(path1.filename().string(), path2.filename().string());
        return (path1.parent_path().string() < path2.parent_path().string());
    }

    inline std::string getRootPath(const std::string &releasePath)
    {
        static std::string pluginRoot;

        if (!releasePath.empty())
            return (releasePath + "/plugins");

        if (pluginRoot.empty())
            pluginRoot = LTXC::Cosmos::Silo::Manager::getPluginsRootPath();
        return pluginRoot;
    }

    inline std::string getAddOnPath()
    {
        return (getenv("UNISON_ADDON_DEV") ?: "");
    }

    std::map<std::string, fs::path> getComponentDirs(const std::string &rootPath, const fs::path &dir, int level)
    {
        std::map<std::string, fs::path> dirMap;
        fs::path path = rootPath / dir;
        if (!fs::exists(path) || !fs::is_directory(path))
            return dirMap;

        // find all directories
        int pos = rootPath.size();
	if (rootPath[pos-1] != '/')
	  pos++;
        fs::recursive_directory_iterator endItr;
        for (fs::recursive_directory_iterator itr(path); itr != endItr; ++itr) {
            if (fs::is_directory(itr->status()) && itr.depth() == level)
            {
                fs::path    path = itr->path().string().substr(pos);
                std::string key = path.filename().string();
                dirMap[key] = itr->path().string();
            }
        }
        return dirMap;
    }

    std::map<std::string, fs::path> getDirs(const std::string &rootPath, const fs::path &dir, int level)
    {
        std::map<std::string, fs::path> dirMap;
        std::vector<std::string> dirs;
        fs::path path = rootPath / dir;
        if (!fs::exists(path) || !fs::is_directory(path))
            return dirMap;

        // search for version directories expected at the given level
        fs::recursive_directory_iterator endItr;
        for (fs::recursive_directory_iterator itr(path); itr != endItr; ++itr) {
            if (fs::is_directory(itr->status()) && itr.depth() == level &&
                std::get<0>(LTXC::Cosmos::SplitPluginRevision(itr->path().filename().string())) >= 0) // valid rev
                dirs.push_back(itr->path().string());
        }

        // find directories with the newest version
        std::sort(dirs.begin(), dirs.end(), compareFunc);
        int pos = rootPath.size();
	if (rootPath[pos-1] != '/')
	  pos++;
        for (auto itr = dirs.crbegin(); itr != dirs.crend(); ++itr) {
            fs::path    path = (*itr).substr(pos);
            std::string key = path.parent_path().string();
            if (dirMap.find(key) == dirMap.end())
                dirMap[key] = *itr;
        }

        return dirMap;
    }

    // return TPRA paths matching directory
    std::vector<std::string> getTpraPaths(const fs::path &directory)
    {
        std::vector<std::string> paths;
        std::string path = "/" + directory.string() + "/";
        for (auto itr = tpraPathList.begin(); itr != tpraPathList.end(); ++itr) {
            if ((*itr).find(path) != std::string::npos)
                paths.push_back(*itr);
        }
        return paths;
    }

    inline std::vector<std::string> mergeDirMaps(std::map<std::string, fs::path> highPriorityMap,std::map<std::string, fs::path> lowPriorityMap)
    {
        // build newest path list among addOns and customerDir lists
        std::vector<std::string> paths;
        for (auto addOnItr = highPriorityMap.begin(); addOnItr != highPriorityMap.end(); ++addOnItr) {
            auto itr = lowPriorityMap.find(addOnItr->first);
            if (itr == lowPriorityMap.end()) // only in addOns
                paths.push_back(addOnItr->second.string());
            else if (!compareVersion(addOnItr->second.filename().string(), itr->second.filename().string())) {
                // if addOn has newer or same version, erase it from lowPriorityMap
                lowPriorityMap.erase(itr);
                paths.push_back(addOnItr->second.string());
            }
        }

        // copy remaining paths in lowPriorityMap
        for (auto itr = lowPriorityMap.begin(); itr != lowPriorityMap.end(); ++itr)
            paths.push_back(itr->second.string());
            
        return paths;
    }
    
    // return CUSTOMER_DIR and addOn paths for components
    std::vector<std::string> getComponentsPaths(const char *dir, 
                                                const std::string &subdir1,
                                                const std::string &releasePath = "")
    {
        auto customerDirMap = getComponentDirs(getRootPath(releasePath), dir, 0);
        auto addOnDirMap    = getComponentDirs(getAddOnPath(), dir, 0);
        return mergeDirMaps(addOnDirMap, customerDirMap);
    }
    
    // return CUSTOMER_DIR and addOn paths for plugins
    std::vector<std::string> getPaths(const char        *dir,
                                      int                level,
                                      const std::string &subdir1,
                                      const std::string &subdir2 = "",
                                      const std::string &releasePath = "")
    {
        fs::path directory = dir;
        if (!subdir1.empty()) {
            directory /= subdir1;
            --level;

            if (!subdir2.empty()) {
                directory /= subdir2;
                --level;
            }
        }

        if (!tpraPathList.empty())
            return getTpraPaths(directory);

        // get the newest version directories
        auto customerDirMap = getDirs(getRootPath(releasePath), directory, level);
        auto addOnDirMap    = getDirs(getAddOnPath(), directory, level);

        return mergeDirMaps(addOnDirMap, customerDirMap);
    }

    inline std::vector<std::string> getPaths(const char        *dir,
                                             const std::string &subdir)
    {
        return getPaths(dir, 1, subdir);
    }

    inline std::vector<std::string> getPaths(const char        *dir,
                                             const std::string &subdir1,
                                             const std::string &subdir2)
    {
        return getPaths(dir, 2, subdir1, subdir2);
    }

    std::vector<UTL::Plugin::PathInfo> getPathInfo(const std::vector<std::string> &paths)
    {
        std::vector<UTL::Plugin::PathInfo> pathInfo;
        pathInfo.reserve(paths.size());
        for (auto itr = paths.begin(); itr != paths.end(); ++itr) {
            fs::path path = *itr;
            pathInfo.push_back(UTL::Plugin::PathInfo{
                               path.parent_path().parent_path().filename().string(), // family
                               path.parent_path().filename().string(),               // instrument
                               path.string() });                                     // libPath
        }
        return pathInfo;
    }

    std::vector<UTL::Plugin::ToolInfo> getToolInfo(const std::vector<std::string> &paths)
    {
        std::vector<UTL::Plugin::ToolInfo> toolInfo;
        toolInfo.reserve(paths.size());
        for (auto itr = paths.begin(); itr != paths.end(); ++itr) {
            fs::path path = *itr;
            toolInfo.push_back(UTL::Plugin::ToolInfo{
                               path.filename().string(),               // name
                               path.string() });                       // path
        }
        return toolInfo;
    }
}


namespace UTL { namespace Plugin {
    std::vector<std::string> GetSystemConfiguratorPaths(const std::string &family)
    {
        return getPaths("config/required", family);
    }

    std::vector<std::string> GetInstrumentConfiguratorPaths(const std::string& family, const std::string& instrument)
    {
        return getPaths("config/optional", family, instrument);
    }

    std::vector<PathInfo> GetRequiredInstrumentDriverPaths(const std::string& family, const std::string& instrument)
    {
        return getPathInfo(getPaths("idrivers/required", family, instrument));
    }

    std::vector<std::string> GetOptionalInstrumentDriverPaths(const std::string& family, const std::string& instrument)
    {
        return getPaths("idrivers/optional", family, instrument);
    }

    std::vector<std::string> GetRequiredGenericPluginPaths(const std::string& name)
    {
        return getPaths("generic/required", name);
    }

    std::vector<std::string> GePluginSupportPaths(const std::string& name)
    {
        return getPaths("support", name);
    }

    std::vector<std::string> GetDiagnosticUNAPaths(const std::string& instrument)
    {
        return getPaths("diagnostics/una", instrument);
    }

    std::vector<std::string> GetDiagnosticTaskPaths(const std::string& instrument)
    {
        return getPaths("diagnostics/tasks", instrument);
    }

    std::vector<std::string> GetDiagnosticSMCPlusPaths(const std::string& instrument)
    {
        return getPaths("diagnostics/smcplus", instrument);
    }

    std::vector<std::string> GetReleaseDiagnosticTaskPaths(const std::string& releasePath)
    {
        return getPaths("diagnostics/tasks", 1, "", "", releasePath);
    }

    bool IsDiagnosticTaskPath(const std::string &path)
    {
        return (path.find("diagnostics/tasks") != std::string::npos);
    }

    std::vector<std::string> GetDiagnosticTasklibPaths(const std::string& instrument)
    {
        return getPaths("diagnostics/tasklibs", instrument);
    }

    std::vector<std::string> GetDiagnosticPatternPaths(const std::string& instrument)
    {
        return getPaths("diagnostics/patterns", instrument);
    }

    std::vector<ToolInfo> GetToolPaths(const std::string& name)
    {
       return getToolInfo(getComponentsPaths("tools", name));
    }

    std::vector<std::string> GetAllPaths()
    {
        std::vector<std::string> paths;
        appendList(paths, GetSystemConfiguratorPaths());
        appendList(paths, GetInstrumentConfiguratorPaths());
        appendList(paths, GetRequiredInstrumentDriverPaths());
        appendList(paths, GetOptionalInstrumentDriverPaths());
        appendList(paths, GetRequiredGenericPluginPaths());
        appendList(paths, GePluginSupportPaths());
        appendList(paths, GetDiagnosticUNAPaths());
        appendList(paths, GetDiagnosticSMCPlusPaths());
        appendList(paths, GetDiagnosticTaskPaths());
        appendList(paths, GetDiagnosticTasklibPaths());
        appendList(paths, GetDiagnosticPatternPaths());
        appendList(paths, GetToolPaths());
        return paths;
    }

    void SetPaths(const std::vector<std::string> &pathList)
    {
        tpraPathList = pathList;
    }

    std::vector<std::string> GetPathFiles(const std::string &path, const std::string &extension)
    {
        std::vector<std::string> files;
        if (!fs::exists(path) || !fs::is_directory(path))
            return files;

        fs::recursive_directory_iterator endItr;
        for (fs::recursive_directory_iterator itr(path); itr != endItr; ++itr) {
            if ((fs::is_regular_file(itr->status()) || fs::is_symlink(itr->status())) &&
                (extension.empty() || itr->path().extension() == extension))
                files.push_back(itr->path().string());
        }

        return files;
    }

    std::vector<std::string> GetPathFiles(const std::vector<std::string> &paths, const std::string &extension)
    {
        std::vector<std::string> allFiles;
        for (auto itr = paths.begin(); itr != paths.end(); ++itr) {
            std::vector<std::string> files = GetPathFiles(*itr, extension);
            if (!files.empty())
                allFiles.insert(allFiles.end(), files.begin(), files.end());
        }
        return allFiles;
    }

    std::string FindPathFile(const std::vector<std::string> &path, const std::string &fileName)
    {
        for (auto itr = path.begin(); itr != path.end(); ++itr) {
            if (boost::filesystem::path(*itr).filename() == fileName)
                return *itr;
        }
        return "";
    }

    std::vector<std::string> GetDirListing(const std::string &path)
    {
        std::vector<std::string> paths;
        if (!fs::exists(path) || !fs::is_directory(path))
            return paths;

        fs::directory_iterator endItr;
        for (fs::directory_iterator itr(path); itr != endItr; ++itr) {
            if (fs::is_directory(itr->status()))
                paths.push_back(itr->path().filename().string());
        }

        return paths;
    }

    std::string GetArchName()
    {
       char arch_name[1024];
       arch_name[0] = '\0';
       struct utsname name;

       uname(&name);

       if (strcmp(name.sysname,"Linux") == 0) {
          if (strncmp(name.release, "2.4", 3) == 0) { // 2.4 kernel is exceptioned due to enVision
             sprintf(arch_name, "%s_%s", name.machine, name.sysname);
          }
          else // everything else uses the full kernel revision
             sprintf(arch_name, "%s_%s_%s", name.machine, name.sysname, name.release);
          for (size_t ii = 0; ii != strlen(arch_name); ++ii) {
             arch_name[ii] = tolower(arch_name[ii]);
             if (arch_name[ii] == '-') {
                arch_name[ii] = '\0';
                break;
             }
          }
       }

       return arch_name;
    }

    std::string GetTesterDirectory()
    {
        std::string path;
        const char * LTXHOME = getenv("LTXHOME");
        const char * LTX_TESTER = getenv("LTX_TESTER");

        if (LTX_TESTER) {
            fs::path tmp;

            if (LTXHOME)
                tmp = fs::path(LTXHOME) / "testers" / LTX_TESTER;

            // If we don't find it under LTXHOME, try /opt/ltx/ltx_os
            // This is where evxa and restart_tester look
            if (tmp.empty() || !fs::is_directory(tmp))
                tmp = fs::path("/opt/ltx/ltx_os") / "testers" / LTX_TESTER;

            // If it doesn't exist, return the empty string
            if (!fs::is_directory(tmp))
                return path;

            path = tmp.string();
        }

        return path;
    }

    
    std::set<std::string> getPackages(const std::string &filename, const std::string &release)
    {
        std::set<std::string> packages;

        std::ifstream file(filename);
        if (!file.good())
            return packages;
        // get lines from the generated file which match the release
        std::string line;
        while (std::getline(file, line)) 
        {
            if (line.find(release) == 0)
                packages.insert(line);
        }
        return packages;
    }

    bool makeTpraFile(std::string file)
    {
        std::vector<std::string> pluginPaths = GetAllPaths();
        std::string target = UTL_UNISON_RELEASE;
        std::string tpraFile = "<ReleaseAssociation>\n";
        tpraFile += "   <QualifiedRelease>\n";
        tpraFile += "        <Version>"+target+"</Version>\n";
        tpraFile += "   </QualifiedRelease>\n";
        tpraFile += "   <Addons>\n";
        for (auto it = pluginPaths.begin(); it != pluginPaths.end(); ++it)
        {
            tpraFile+="     <Addon>\n";
            tpraFile+="         <Path>"+*it+"</Path>\n";
            tpraFile+="     </Addon>\n";
        }
        tpraFile += "   </Addons>\n";
        tpraFile += "</ReleaseAssociation>";
        std::ofstream out(file);
        if(!out.is_open()) return false;

        out << tpraFile;
        out.close();
        return true;
    }


    std::set<std::string> getReleasePackages()
    {
        // create temp file name
        std::string filename = fs::unique_path("/tmp/utl%%%%%%%%%%%%").string();

        // execute script to get installed LTXC packages
        std::string cmd = LTXC::Cosmos::FileUtil::getTargetPath()
                    + "/common/scripts/wsConfig -d -v LTXC -f " + filename + " &> /dev/null";
        system(cmd.c_str());

        std::string target = UTL_UNISON_RELEASE;

        // build release string to search
        // example line in file: LTXC:unison-U1709-core-1.0-1.el7.x86_64
        std::string release = "LTXC:unison-" + target + "-";

        // get lines from the generated file which match the release
        std::set<std::string> packages = getPackages(filename, release);

        // remove temp file
        unlink(filename.c_str());

        // try /opt/ltx/releases/BuildName/Arch/PackageRevisions if no packages found
        if (packages.empty())
            packages = getPackages(LTXC::Cosmos::FileUtil::getArchPath() + "/PackageRevisions", release);
        return packages;
    }
}}
