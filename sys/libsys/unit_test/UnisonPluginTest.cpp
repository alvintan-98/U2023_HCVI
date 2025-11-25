#include "unit_test/LtxSutMacros.h"
#include "UnisonPlugin.h"
#include "cosmlib/file/PluginRevision.h"
#include "cosmlib/silo/Silo.h"
#include <boost/filesystem.hpp>
#include <boost/filesystem/fstream.hpp>
#include <iostream>

namespace fs = boost::filesystem;

namespace {
    fs::path rootPath;
    fs::path pluginPath;
    std::vector<std::string> expectedAll;

    // this is the old revision form using two digits
    std::vector<std::string> configRequired = {
        { "config/required/DMD/10.0" },
        { "config/required/ICPI/10.0" },
        { "config/required/PHX/10.0" },
        { "config/required/PHX/10.0" },
        { "config/required/RACK/10.0" },
        { "config/required/Xseries/10.0" }
    };

    void appendPath(std::vector<std::string> &expected, const std::string &path)
    {
        expected.push_back(fs::path(rootPath / path).string());
    }

    std::vector<fs::path> getDirs(const fs::path &path)
    {
        std::vector<fs::path> files;
        if (!fs::exists(path) || !fs::is_directory(path))
            return files;

        fs::recursive_directory_iterator endItr;
        for (fs::recursive_directory_iterator itr(path); itr != endItr; ++itr) {
            if (fs::is_regular_file(itr->status()))
                files.push_back(itr->path().parent_path());
        }

        return files;
    }
    

    const std::vector<std::string> Components = {"tools"};
    bool isComponent(std::string comPath)
    {
        for(auto itr = Components.begin();itr != Components.end(); ++itr)
        {
            std::string component = *(itr);
            if(comPath.substr(0,component.size()) == component) 
                return true;
        }
        return false;
    }

    void createAllAddOnPaths()
    {
        // get all leaf directories under plugins path
        std::vector<fs::path> pluginPaths = getDirs(pluginPath);

        // create same files with newer version in the tmp directory
        for (auto itr = pluginPaths.begin(); itr != pluginPaths.end(); ++itr) {
            std::string ver = (*itr).filename().string();
	    int trailing = 1;
	    if (pluginPath.string()[pluginPath.string().size()-1] == '/')
	      trailing = 0;
            fs::path relPath = (*itr).string().substr(pluginPath.string().size() + trailing);
            bool isPlugin = !isComponent(relPath.string());
            if (ver.find_first_not_of(".0123456789") != std::string::npos && isPlugin)
                continue;
            
             fs::path newVer;
            if(isPlugin)
            {
                fs::path dir     = relPath.parent_path();
                newVer  = rootPath / dir / "99.99.99";
            }
            else newVer = rootPath / relPath;
                
            if (!fs::exists(newVer)) {
                fs::create_directories(newVer);
                expectedAll.push_back(newVer.string());
            }
        }

        // create some more config/required directories for multiple versions
        for (auto itr = configRequired.begin(); itr != configRequired.end(); ++itr)
            fs::create_directories(rootPath / *itr);
    }

    std::vector<std::string> buildExpected(const std::string &key)
    {
        std::vector<std::string> expected;
        for (auto itr = expectedAll.begin(); itr != expectedAll.end(); ++itr) {
            if ((*itr).find(key) != std::string::npos)
                expected.push_back(*itr);
        }
        return expected;
    }

    std::vector<std::string> getLibPaths(const std::vector<UTL::Plugin::PathInfo> &pathInfos)
    {
        std::vector<std::string> paths;
        paths.reserve(pathInfos.size());
        for (auto itr = pathInfos.begin(); itr != pathInfos.end(); ++itr)
            paths.push_back(itr->libPath);
        return paths;
    }
}

#define Compare(exptected, paths) CompareList(exptected, paths,  __FILE__, __LINE__)

void CompareList(std::vector<std::string> &expected, std::vector<std::string> &paths, const char *file, int line)
{
    IMPORT_UT_CONTEXT();

    /*for(auto i = expected.begin(); i != expected.end(); i++){
        std::cout << (*i) << std::endl;
    }*/
    CHECK_EQUAL(expected.size(), paths.size());

    std::sort(expected.begin(), expected.end());
    std::sort(paths.begin(), paths.end());

    if (expected != paths) {
        std::cerr << "Error from " << file << " " << line << std::endl;

        std::vector<std::string> diff;
        for (auto &path : expected)
            if (std::find(paths.begin(), paths.end(), path) == paths.end())
                diff.push_back(path);

        if (!diff.empty()) {
            std::cerr << " Files in expected but not in paths:" << std::endl;
            for (auto &path : diff)
                std::cerr << "  " << path << std::endl;
        }

        diff.clear();
        for (auto &path : paths)
            if (std::find(expected.begin(), expected.end(), path) == expected.end())
                diff.push_back(path);

        if (!diff.empty()) {
            std::cerr << " Files in paths but not in expected:" << std::endl;
            for (auto &path : diff)
                std::cerr << "  " << path << std::endl;
        }
    }

    CHECK(expected == paths);
}

TEST(SetupAddOns)
{
    char buf[128];
    sprintf(buf, "/tmp/unison_plugin_test_%d", getpid());
    rootPath = buf;

    // set addOn environment var
    static char addOnPath[256];
    snprintf(addOnPath, 256, "UNISON_ADDON_DEV=%s", buf);
    putenv(addOnPath);
}

TEST(UnisonPlugin)
{
    // create addOn paths for all files under plugins path
    pluginPath = fs::path(LTXC::Cosmos::Silo::Manager::getPluginsRootPath());
    createAllAddOnPaths();
    {
    auto paths = UTL::Plugin::GetSystemConfiguratorPaths();
    auto expected = buildExpected("config/required");
    Compare(expected, paths);
    }
    {
    auto paths = UTL::Plugin::GetSystemConfiguratorPaths("PHX");
    auto expected = buildExpected("config/required/PHX");
    Compare(expected, paths);
    }

    {
    auto paths = UTL::Plugin::GetInstrumentConfiguratorPaths();
    auto expected = buildExpected("config/optional");
    Compare(expected, paths);
    }
    {
    auto paths = UTL::Plugin::GetInstrumentConfiguratorPaths("DMD");
    auto expected = buildExpected("config/optional/DMD");
    Compare(expected, paths);
    }
    {
    auto paths = UTL::Plugin::GetInstrumentConfiguratorPaths("DMD", "dd1096");
    auto expected = buildExpected("config/optional/DMD/dd1096");
    Compare(expected, paths);
    }

    {
    auto paths    = getLibPaths(UTL::Plugin::GetRequiredInstrumentDriverPaths());
    auto expected = buildExpected("idrivers/required");
    Compare(expected, paths);
    }
    {
    auto paths    = getLibPaths(UTL::Plugin::GetRequiredInstrumentDriverPaths("cbit"));
    auto expected = buildExpected("idrivers/required/cbit");
    Compare(expected, paths);
    }
    {
    auto pathInfos = UTL::Plugin::GetRequiredInstrumentDriverPaths("cbit", "diag");
    auto expected  = buildExpected("idrivers/required/cbit/diag");
    CHECK_EQUAL(1,           pathInfos.size());
    CHECK_EQUAL("cbit",      pathInfos[0].family);
    CHECK_EQUAL("diag",      pathInfos[0].instrument);
    CHECK_EQUAL(expected[0], pathInfos[0].libPath);
    }

    auto allPaths = UTL::Plugin::GetAllPaths();
    Compare(expectedAll, allPaths);
}

TEST(TPRA)
{
    // build TPRA paths
    std::vector<std::string> tpraList;
    appendPath(tpraList, configRequired[0]);
    appendPath(tpraList, configRequired[1]);
    appendPath(tpraList, configRequired[2]);
    appendPath(tpraList, configRequired[4]);
    appendPath(tpraList, configRequired[5]);

    UTL::Plugin::SetPaths(tpraList);

    auto paths = UTL::Plugin::GetSystemConfiguratorPaths();
    Compare(tpraList, paths);
    UTL::Plugin::SetPaths(std::vector<std::string>()); // clear
}

TEST(GetPathFiles)
{
    // create paths to test
    fs::path path1 = rootPath / "pathfiles/1";
    fs::path path2 = rootPath / "pathfiles/2";
    fs::path path3 = path1 / "sub1";
    fs::create_directories(path1);
    fs::create_directories(path2);
    fs::create_directories(path3);
    std::vector<std::string> expected;
    std::vector<std::string> extExpected;
    { fs::path file = path1 / "libTest1.so"; fs::ofstream ofs(file);
      expected.push_back(file.string()); extExpected.push_back(file.string()); }
    { fs::path file = path1 / "test1.txt";   fs::ofstream ofs(file);
      expected.push_back(file.string()); }
    { fs::path file = path2 / "libTest2.so"; fs::ofstream ofs(file);
      expected.push_back(file.string()); extExpected.push_back(file.string()); }
    { fs::path file = path2 / "test2.txt";   fs::ofstream ofs(file);
      expected.push_back(file.string()); }
    { fs::path file = path2 / "libSub1.so";  fs::ofstream ofs(file);
      expected.push_back(file.string()); extExpected.push_back(file.string()); }

    std::vector<std::string> paths = { path1.string(), path2.string() };
    auto files = UTL::Plugin::GetPathFiles(paths);
    CHECK_EQUAL(expected.size(), files.size());
    std::sort(expected.begin(), expected.end());
    std::sort(files.begin(), files.end());
    for (int idx = 0; idx < expected.size(); ++idx)
        CHECK_EQUAL(expected[idx], files[idx]);

    auto extFiles = UTL::Plugin::GetPathFiles(paths, ".so");
    CHECK_EQUAL(extExpected.size(), extFiles.size());
    std::sort(extExpected.begin(), extExpected.end());
    std::sort(extFiles.begin(), extFiles.end());
    for (int idx = 0; idx < extExpected.size(); ++idx)
        CHECK_EQUAL(expected[idx], files[idx]);

    // this is to test GetPathFiles() includes symbolic links
     // unset addOn environment var
    static char addOnPath[256];
    snprintf(addOnPath, 256, "UNISON_ADDON_DEV= ");
    putenv(addOnPath);
    auto ddfiles = UTL::Plugin::GetPathFiles(UTL::Plugin::GetInstrumentConfiguratorPaths("DMD","dd1096"), ".so");
    std::sort(ddfiles.begin(), ddfiles.end());
    CHECK_EQUAL(3, ddfiles.size());
    CHECK_EQUAL("libLTXC_DMD_DD1096_16.so", fs::path(ddfiles[0]).filename().string());
    CHECK_EQUAL("libLTXC_DMD_DD1096_32.so", fs::path(ddfiles[1]).filename().string());
    CHECK_EQUAL("libLTXC_DMD_DD1096_64.so", fs::path(ddfiles[2]).filename().string());

    // test FindPathFile
    CHECK_EQUAL((rootPath / "pathfiles/2/test2.txt").string(), UTL::Plugin::FindPathFile(expected, "test2.txt"));
}

TEST(Cleanup)
{
    // remove created paths
    fs::remove_all(rootPath);
}

TEST(GetDirListing)
{
    // create sub directories to test
    fs::path top = "./dir";
    fs::create_directories(top / "dir1");
    fs::create_directories(top / "dir2");
    fs::create_directories(top / "dir3");
    fs::create_directories(top / "dir1/dir11");
    fs::create_directories(top / "dir2/dir21");

    std::vector<std::string> paths = UTL::Plugin::GetDirListing(top.string());
    std::sort(paths.begin(), paths.end());  // make sure order is not dependent on kernel luck
    CHECK_EQUAL(3,      paths.size());
    CHECK_EQUAL("dir1", paths[0]);
    CHECK_EQUAL("dir2", paths[1]);
    CHECK_EQUAL("dir3", paths[2]);

    fs::remove_all(top); // remove created directories
}

TEST(SplitPluginRevision)
{
    int century, year, dayofyear;
    std::tie(century, year, dayofyear) = LTXC::Cosmos::SplitPluginRevision("1.19.196");
    CHECK_EQUAL(1,   century);
    CHECK_EQUAL(19,  year);
    CHECK_EQUAL(196, dayofyear);

    // century is always 0 for the old rev form
    std::tie(century, year, dayofyear) = LTXC::Cosmos::SplitPluginRevision("5.2");
    CHECK_EQUAL(0, century);
    CHECK_EQUAL(5, year);
    CHECK_EQUAL(2, dayofyear);

    // invalid rev
    std::tie(century, year, dayofyear) = LTXC::Cosmos::SplitPluginRevision(".1");
    CHECK_EQUAL(-1, century);
    CHECK_EQUAL(-1, year);
    CHECK_EQUAL(-1, dayofyear);
}

bool MyPreSetup()
{
    UTOverrideDriverLoad();
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_SETUP(MyPreSetup);
