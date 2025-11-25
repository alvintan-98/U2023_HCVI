
#include "TpraDetails.h"
#include "tpra.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <libxml/parser.h>
#include <unistd.h>  // for access function
#include <boost/filesystem.hpp>
#include <boost/foreach.hpp>
#include <boost/assign/list_of.hpp>
#include "cfg_profile.hxx"
#include <sstream>
#include <iomanip>
#include <set>
#include <map>

namespace fs = boost::filesystem;

namespace {
    const std::set<int> days31 = { 0, 2, 4, 6, 7, 9, 11 };
    const std::set<int> days30 = { 3, 5, 8, 10 };
    const std::set<int> days28 = { 1 };

    int get_days_per_month(int mo, bool is_leap) 
    {
        auto it1 = days31.find(mo);
        if (it1 != days31.end())
            return 31;
        auto it2 = days30.find(mo);
        if (it2 != days30.end())
            return 30;
        auto it3 = days28.find(mo);
        if (it3 != days28.end())
            return is_leap ? 29 : 28;
        return 0;
    }

    int get_month(int year, int dayofyear) 
    {
        int count = 0;
        bool is_leap = false;
        if ((year % 4) == 0)
            is_leap = true;
        for (int ii = 0; ii < 12; ii++) {
            int mdays = get_days_per_month(ii, is_leap);
            if ((dayofyear > count) && (dayofyear <= (count + mdays)))
                return ii;
            count += mdays;
        }
        return 13;
    }

    int get_day(int year, int dayofyear) 
    {
        int count = 0;
        bool is_leap = false;
        if ((year % 4) == 0)
            is_leap = true;
        for (int ii = 0; ii < 12; ii++) {
            int mdays = get_days_per_month(ii, is_leap);
            if ((dayofyear > count) && (dayofyear <= (count + mdays)))
                return dayofyear - count - 1;
            count += mdays;
        }
        return 32;
    }

    bool isElementNamed(xmlNode *node, const char *name)
    {
    	return ((node->type == XML_ELEMENT_NODE) &&
    	        (xmlStrcmp(node->name, (xmlChar *)name) == 0));
    }

    std::string getMatchingDir(const std::string& path, const std::string& prefix) 
    {
        try 
        {
            for (const auto& entry : fs::directory_iterator(path)) 
            {
                if (entry.is_directory()) 
                {
                    std::string dir_name = entry.path().filename().string();
                    if (dir_name.starts_with(prefix)) // Check if name starts with prefix
                    {
                        return dir_name;
                    }
                }
            }
        } 
        catch (...) {}
        return "";
    }
} // anonymous

namespace UTL { namespace TPRA {
    TpraDetails::TpraDetails(const std::string &file, bool onlyReadBuildnumber): oldRelease(false), disableArchSubstitution(-1), valid(true), onlyReadBuildnumber(onlyReadBuildnumber)
    {
        std::string tpraFile = ReplaceUnaWithTpra(file);
        tpraFile = file.empty()?"":tpraFile;
        testProgFullPath = file;
        if (tpraFile.empty()) 
        {
            errors.push_back("TpraDetails received an invalid filename: " + 
                              file + ". File extension must be una or tpra.");
        }
        else if (!fs::exists(tpraFile))
        {
            valid = false;
        }
        else if (access(tpraFile.c_str(), F_OK) == 0  && access(tpraFile.c_str(), R_OK) != 0) 
        {
            errors.push_back( "Tpra file named " + tpraFile + " is not readable.");
        }
        else
        {
            ParseXmlFile(tpraFile);
            // validate all the addon paths exist
            int len = buildNumber.empty()?addons.size():0;
            for (int i = 0; i < len; ++i) 
            {
                // Path should never be empty because if it is AppendAddon does not append it,
                // but check it anyway
                if (!addons[i].path.empty()) 
                {
                    if (access(addons[i].path.c_str(), F_OK) != 0)
                    {
                        errors.push_back("Tpra file Addon entry contains path " +
                                           addons[i].path + " and this path does not exist.");
                    }
                    else if (access(addons[i].path.c_str(), R_OK) != 0) 
                    {
                        errors.push_back("Tpra file Addon entry contains path " +
                                           addons[i].path + " and this path is not readable.");
                    }
                }
            }
        }
        if (errors.size() > 0)
            valid = false;
    }

    void TpraDetails::ParseXmlFile(const std::string &filename)
    {
        xmlDoc *doc = xmlReadFile(filename.c_str(), 0, 0);
        if (doc == NULL)
        {
            errors.push_back("Failed to parse: " + filename);
            return;
        }

        xmlNode *node = xmlDocGetRootElement(doc);
        if (node == NULL || !isElementNamed(node, "ReleaseAssociation"))
        {
            errors.push_back("Failed to find `ReleaseAssociation` in " + filename);
            return;
        }

        node = node->children;
        while (node != NULL) 
        {
            if (isElementNamed(node, "QualifiedRelease")) 
                ParseQualifiedRelease(node->children);

            if (isElementNamed(node, "Addons")) 
                ParseAddons(node->children);
          node = node->next;
        }
        xmlFreeDoc(doc);
        std::string bigRev;
        for (unsigned i = 0 ; i < addons.size(); ++i)
            if (bigRev.empty() || bigRev < addons[i].rev)
                bigRev = addons[i].rev;

        if (!bigRev.empty() && !buildNumber.empty())
                errors.push_back("BuildNumber and Addons were found in the same tpra file: " + filename);
        
        if (buildNumber.empty())
            buildNumber = RevToBuildNumber(bigRev);

        if (buildNumber.empty() && addons.size() == 0 && !version.empty() && ReleaseHasBuildNumber(version) && !onlyReadBuildnumber)
        {
            // Look for a build number in other tpra files in the same release
            std::vector<std::string> tpraFiles = AutoPickTpraFile(version, filename);
            for (unsigned int i = 0; i < tpraFiles.size(); ++i)
            {
                // Set onlyReadBuildnumber so we don't get into an endless loop
                 TpraDetails tpraDetails(tpraFiles[i], true);
                 if (!tpraDetails.GetBuildNumber().empty() && tpraDetails.Valid())
                 {
                     version = tpraDetails.GetVersion();
                     buildNumber = tpraDetails.GetBuildNumber();
                     break;
                 }
            }
            if (buildNumber.empty())
                errors.push_back("Unable to determine a build number.");
        }

        fs::path buildPath("/opt/ltx/releases/" + version);
        //if (!fs::exists(buildPath))
        //    errors.push_back("Cannot find: " + buildPath.string());

        if (!buildNumber.empty())
        {
            fs::path updatePath = buildPath /  "updates" / buildNumber;
            if (!fs::exists(updatePath))
                errors.push_back( version + " and build " + buildNumber + " required by this program is not installed");
        }
    }

    void TpraDetails::ParseQualifiedRelease(xmlNode *node)
    {
        while (node) 
        {
            if (isElementNamed(node, "Version")) {
                version = (char *)node->children->content;
                oldRelease = IsOldRelease(version);
            }
            else if (isElementNamed(node, "BuildNumber")) 
                buildNumber = (char *)node->children->content;

            node = node->next;
        }
    }

    void TpraDetails::FindBuildNumberFromRelease(const std::string &release)
    {
        std::vector<std::string> files = GetTPRAFileList(release);
        for (unsigned i = 0; i < files.size(); ++i)
        {
            TpraDetails tpraDetails(files[i]);
            if (tpraDetails.Valid() && !tpraDetails.GetBuildNumber().empty())
                buildNumber = tpraDetails.GetBuildNumber();
        }
    }

    void TpraDetails::ParseAddons(xmlNode *node)
    {
        while (node) 
        {
            if (isElementNamed(node, "Addon")) 
                ParseAddon(node->children);
            node = node->next;
        }
    }

    void TpraDetails::ParseAddon(xmlNode *node)
    {
        std::string name, rev, path;
        while (node) 
        {
            if (isElementNamed(node, "Name"))
                name = (char *)node->children->content;
            else if (isElementNamed(node, "Revision"))
                rev  = (char *)node->children->content;
            else if (isElementNamed(node, "Path"))
            {
                path = (char *)node->children->content;
                path = (DisableArchSubstitution()?path:SubstituteArchName(path));
            }
            node = node->next;
        }
        AppendAddon(name, rev, path);
    }

    std::string TpraDetails::SubstituteArchName(const std::string &path)
    {
        int archBeginLocation = path.find("x86_64_linux");
        if (archBeginLocation == -1)
            return path;
        int archEndLocation = path.find("/", archBeginLocation);
        std::string temp(path);
        return temp.replace(archBeginLocation, (archEndLocation - archBeginLocation), GetArchName());
    }

    void TpraDetails::AppendAddon(const std::string &name, const std::string &rev, const std::string &path)
    {
        AddonInfo addonInfo;
        if (oldRelease)
        {
            // if any of these fields is not there then this addon is not usable
            // just ignore for now and deal with error later
            bool addonOK = true;
            if (name.empty() || rev.empty() || path.empty()) 
            {
                std::string error = "Tpra file contains an Addon entry without the ";
                if (name.empty())
                  error.append("Name field, ");
                if (rev.empty())
                  error.append("Rev field, ");
                if (path.empty())
                  error.append("Path field, ");
                error.append("Name, Rev and Path are all required.");
                errors.push_back(error);
                addonOK = false;
            }
            // if this is a duplicate then ignore it -- for this one I don't think we need an error
            auto itr = std::find_if(addons.begin(), addons.end(),[&an = name] (const AddonInfo& a) { return a.name == an; }); 
            if (itr != std::end(addons))
                addonOK = false;

            if (addonOK) 
            {
                addonInfo.name = name;
                addonInfo.rev  = rev;
                addonInfo.path = path;
                addons.push_back(addonInfo);
            }
        }
        else
        {         
            addonInfo.name = fs::path(path).parent_path().filename().string(); 
            addonInfo.rev = fs::path(path).filename().string();
            addonInfo.path = path;
            addons.push_back(addonInfo);
        }
    }

    std::string TpraDetails::GetErrorString()
    {
        std::string errorStr;
        for (unsigned i = 0; i < errors.size(); ++i)
            errorStr += (i==0?"":"\n") + errors[i];
        return errorStr;
    }

    std::string TpraDetails::RevToBuildNumber(const std::string &rev)
    {
        auto dot1 = rev.find(".");
        if (dot1 != std::string::npos) 
        {
            auto dot2 = rev.find(".", dot1 + 1);
            if (dot2 != std::string::npos) 
            {
                std::string s_year = rev.substr(dot1 + 1, dot2 - dot1 - 1);
                std::string s_day_of_year = rev.substr(dot2 + 1);
                int year = std::atoi(s_year.c_str());
                int dayofyear = std::atoi(s_day_of_year.c_str());
                int month = get_month(year, dayofyear);
                int day = get_day(year, dayofyear);
                if ((year >= 17) && (month < 12) && (day < 31))
                {
                    int number = (((year - 17) * 367) + (month * 31) + day) * 100;
                    std::stringstream ss;
                    ss << std::setw(6) << std::setfill('0') << number;
                    return ss.str();
                }
            }
        }
        return "";
    }

    bool TpraDetails::DisableArchSubstitution()
    {
        // No longer needed since we now using containers.  
        // Keeping this would cause issues with U1709 addons and locating the Cal Revision path. 
        return true;
        /*
        if (disableArchSubstitution == -1)
        {
            CfgProfile mainCfg(CFG_SITE_FILE_NAME);
            mainCfg.Verbose(false);

            bool forceTpraArch = false;

            // if environment variable is not null, we are in unit test and want to skip global options.cfg file reading
            if (mainCfg.IsOpen() && getenv("LTXC_TPRA_UNIT_TEST") == NULL) 
            {
                mainCfg.SetSection(USER_SECTION_NAME);
                forceTpraArch = mainCfg.GetBool("force_tpra_to_defined_arch", false);
                if (forceTpraArch)
                    disableArchSubstitution = 1;
            }

            if (!forceTpraArch) // if failed to open main cfg file or setting is false within main cfg file
            {
                std::string lCfgPath = (fs::path(testProgFullPath).parent_path() / "local_options.cfg").string();
                CfgProfile localCfg(lCfgPath.c_str());

                if (localCfg.IsOpen())
                {
                    localCfg.SetSection(USER_SECTION_NAME);
                    bool localForceTpraArch = localCfg.GetBool("force_tpra_to_defined_arch", false);
                    if(localForceTpraArch)
                        disableArchSubstitution = 1; // if true in local .cfg file
                    else
                        disableArchSubstitution = 0; // if false in local .cfg file
                }
                else
                    disableArchSubstitution = 0; // if failed to open local .cfg file
            }
        }
        return bool(disableArchSubstitution);*/
    }

    std::vector<std::string> TpraDetails::GetCalRevisionPaths()
    {
        int numAddons = addons.size();
        std::vector<std::string> paths;
        fs::path diagPath;
        if (oldRelease) 
        { // before U1709
            for (int idx = 0; idx < numAddons; ++idx) 
                paths.push_back(addons[idx].path + "/" + GetArchName() + "/diagnostics");
            paths.push_back("/opt/ltx/releases/"+ version + "/" + GetArchName() + "/diagnostics");
        }
        else if (buildNumber.empty())
        { // 1709
            std::set<std::string> overrideTasks;
            std::map<std::string, fs::path> pathTracker;
            
            for (int idx = 0; idx < numAddons; ++idx) 
            {
                std::string path = addons[idx].path;
                if (path.find("diagnostics/tasks") != std::string::npos)
                {
                    std::string name = fs::path(path).parent_path().filename().string();
                    if (!name.empty())
                    {  
                        // Add the addons from the tpra file
                        paths.push_back(path);
                        overrideTasks.insert(name);
                    }
                }
            }
            // Look for addons in the U1709 build
            std::vector<std::string> allPaths = UTL::TPRA::GetCalRevisionPaths(version, oldRelease);
            for(unsigned i = 0; i < allPaths.size(); ++i)
            {
                std::string name = fs::path(allPaths[i]).parent_path().filename().string();
                if (overrideTasks.count(name) == 0) // Skip the addon if it was in the tpra file
                {
                    auto found = pathTracker.find(name);
                    // Add the addons from the build
                    if (found == pathTracker.end())
                        pathTracker[name] = allPaths[i]; // new task thats not in the tpra file
                    else
                    {
                        try 
                        {
                            float current = std::stof(found->second.filename().string());
                            float testing = std::stof(fs::path(allPaths[i]).filename().string());
                            if (testing > current) // Pick the largest version
                                pathTracker[name] = allPaths[i];
                        }
                        catch (...) {} // Keep what we have if we have a error
                    }
                }
            }
            // Add the build addons
            for (const auto & pair : pathTracker)
                paths.push_back(pair.second.string());
        }
        else
        { // U1909+
            fs::path buildNumberPath = fs::path("/opt/ltx/releases/") / version / "updates" / buildNumber;
            std::string archPath = getMatchingDir(buildNumberPath.string(), "x86_64_linux");
            fs::path diagPath = buildNumberPath / archPath / "plugins" / "diagnostics" / "tasks";
            if (fs::exists(diagPath) && fs::is_directory(diagPath))
                for (auto const & entry : fs::recursive_directory_iterator(diagPath))
                    if (fs::is_regular_file(entry) && entry.path().filename() == "calibration_revisions.xml")
                        paths.push_back(entry.path().parent_path().string());
        }
        return paths;
    }
}} // UTL::TPRA
