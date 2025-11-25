#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE TPRALongTest

#include "Simulator.h"
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <boost/filesystem/path.hpp>
#include <iostream>
#include <boost/algorithm/string/predicate.hpp>
#include <set>
#include <fstream>
#include "/vobs/lc-comp/cosmos/cosmlib/file/PluginRevision.h"

BOOST_AUTO_TEST_SUITE(TpraTest)

namespace fs = boost::filesystem;


const bool firstAndLast        = true;
const std::string badBuild;			// If you think you have to use this, raise it up to the overall designers first.
// The skipBuilds hack was put in due to a TPRA regression that we are in process of correcting. Until that correction is installed into the
// U1909-UD builds, this unit test will not pass with any -UD build that contains the regression. That is because starting at the UD20201218
// update, the fix for compatibility to all the updates before the UD20200815 was put in. We are creating a patch to fix the updates between
// UD20200815 and UD20201016 inclusively which will then result in the update of the associated UD builds. When that happens, this can be remved
// by removing the initialization list.
const std::set<std::string> skipBuilds = { "U1909-UD20200815", "U1909-UD20200815P1", "U1909-UD20200904", "U1909-UD20200923", "U1909-UD20201016" };
const std::string releaseName = getenv("TARGET_NAME")?:"";
const std::string archName    = getenv("ARCH_NAME")?:"";
const std::string customerDir = getenv("CUSTOMER_DIR")?:"";
const std::string dt          = "/opt/ltx/releases/"+ releaseName +"/working/"+archName;
const std::string target_path( "/opt/ltx/releases/" );
const fs::path testDir = fs::read_symlink("/proc/self/exe").parent_path();
const std::vector<std::string> simTypes = { "DMDx","EX_FX2","DMD" };
const int UDBuildSize = strlen("UYYMM-UDYYYYMMDD");
std::string mainRelease;
std::string ucmBranch;

std::set<std::string> setupTpraFile(const std::string &release)
{
    std::set<std::string> pluginPaths;
    fs::path path = "/opt/ltx/releases/"+release+"/working/"+archName+"/Components";
    for (fs::directory_iterator itr(path); itr!=fs::directory_iterator(); ++itr)
    {
        std::string file = itr->path().filename().string();
        if(boost::starts_with(file, "plugin-") && boost::ends_with(file,".list"))
        {
            std::ifstream infile(itr->path().string());
            std::string line;
            while (std::getline(infile, line)) 
            {
                if(line.find("/unison_doc/") == std::string::npos && 
                    line.find("/ReleaseNotes/") == std::string::npos &&
                    line.find("/smcplus/") == std::string::npos)
                {
                    if(fs::path(line).filename().string().find(".") != std::string::npos)
                    {
                        fs::path fullPath = fs::path("/opt/ltx/releases/"+release+"/"+line);
                        if(boost::filesystem::exists(fullPath.parent_path()))
                            pluginPaths.insert(fullPath.parent_path().string());
                        else
                        {
                            fs::path versionPath = fullPath.parent_path().parent_path();
                            std::string version = "";
                            if (!fs::exists(versionPath)) continue;
                            for (fs::directory_iterator it{ versionPath }; it != fs::directory_iterator{}; ++it)
                            {
                                 if (version.empty()) version = it->path().filename().string();
                                 else if (LTXC::Cosmos::SplitPluginRevision(it->path().filename().string()) > LTXC::Cosmos::SplitPluginRevision(version))
                                     version = it->path().filename().string();
                            }
                            if(version.empty()) std::cerr << "TPRA file had issue processing " << versionPath.string() << std::endl;
                            pluginPaths.insert(versionPath.string() + "/" + version);
                        }
                    }
                }
            }
        }
    }
    std::string tpraFile = "<ReleaseAssociation>\n";
    tpraFile += "   <QualifiedRelease>\n";
    tpraFile += "        <Version>"+releaseName+"</Version>\n";
    tpraFile += "   </QualifiedRelease>\n";
    tpraFile += "   <Addons>\n";
    for (std::set<std::string>::iterator it = pluginPaths.begin(); it != pluginPaths.end(); ++it)
    {
        if(it->find("libprogram_events.so") != std::string::npos)
            continue;
        tpraFile+="     <Addon>\n";
        tpraFile+="         <Path>"+*it+"</Path>\n";
        tpraFile+="     </Addon>\n";
    }
    tpraFile += "   </Addons>\n";
    tpraFile += "</ReleaseAssociation>";
    std::ofstream out("tpra_test_program.tpra");
    out << tpraFile;
    out.close();
    return pluginPaths;
}

void runTest(const std::string &build)
{
    std::set<std::string> tpraPaths = setupTpraFile(build);
    for(int i = 0; i < simTypes.size(); ++i)
    {
        std::cout << "Tpra from: " << build << std::endl;
        std::cout << "Simulator: " << simTypes[i] << std::endl;
        Simulator simulator(releaseName, simTypes[i]+"_sim");
        BOOST_CHECK(simulator.start());
        std::cout << "Load program" << std::endl;
        BOOST_CHECK(simulator.load((testDir / "tpra_test_program.una").string()));
        std::cout << "Test" << std::endl;
        std::set<std::string> pluginPaths = simulator.getTpraList();
        //We must have plugins or the api is broken
        BOOST_CHECK(pluginPaths.size());
        //Verify the tpra equivalent to what test tool would make
        for (std::set<std::string>::iterator itr = pluginPaths.begin(); itr != pluginPaths.end(); ++itr)
        {
            if(!pluginPaths.count(*itr))
            {
                std::cerr << "TPRA file is missing: " + *itr << std::endl;
            }
        }
        for (std::set<std::string>::iterator itr = tpraPaths.begin(); itr != tpraPaths.end(); ++itr)
        {
            if(!pluginPaths.count(*itr))    
            {
                std::cerr << "TPRA should't contain: " + *itr << std::endl;
            }
        }
        //Check if loaded plugins are valid given the tpra file
        std::set<std::string> loadedPlugins = simulator.getLoadedPlugins();
        for (std::set<std::string>::iterator itr = loadedPlugins.begin(); itr != loadedPlugins.end(); ++itr)
        {
            //std::cout << *itr << std::endl;
        }
        
        //Check to make sure the error log is empty
        BOOST_CHECK(simulator.CheckError());
        simulator.Run(); 
        BOOST_CHECK(simulator.Stop());
        std::cout << "Done" << std::endl;
    }
}

BOOST_AUTO_TEST_CASE(Test)
{
    if(archName <"x86_64_linux_3.10.0")
    {
        std::cout << "This test cannot run on Centos6 due to LD_LIBRARY_PATH issues." << std::endl;
        return;
    }

    //Find out what UCM project his is from.
    BOOST_REQUIRE(fs::exists(dt+"/ViewInfo"));
    std::ifstream infile { dt+"/ViewInfo" };
    std::string file_contents((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
    auto bl_start = file_contents.find("U");
    BOOST_REQUIRE(bl_start != std::string::npos);
    mainRelease = file_contents.substr(bl_start ,5);
    auto bl_end = file_contents.find(" ", bl_start);
    if (bl_end != std::string::npos)
        ucmBranch = file_contents.substr(bl_start, bl_end-bl_start);
    else
        ucmBranch = mainRelease;

    //Get list of build we can make tpra files from
    std::set<std::string> udbuilds;
    fs::directory_iterator end_itr;
    for(boost::filesystem::directory_iterator i( target_path ); i != end_itr; ++i )
    {
        std::string build =  i->path().filename().string();
        if(!boost::algorithm::starts_with(build, mainRelease+"-UD")) continue;
        if(build.size() != UDBuildSize) continue;    // With back patching we have other -UD builds that we do not want to include
        udbuilds.insert(build);
        // std::cout << "Found release " + build << std::endl;
    }

    // get the last line of output from find_ud
    std::string lastline;
    std::array<char, 128> buffer;
    std::shared_ptr<FILE> pipe(popen("/user/tools/bld_utils/bin/find_ud", "r"), pclose);
    if (!pipe) throw std::runtime_error("popen( /user/tools/bld_utils/bin/find_ud ) failed!");
    while (!feof(pipe.get())) {
        if (fgets(buffer.data(), 128, pipe.get()) != NULL)
            lastline = buffer.data();
    }
    // std::cout << "FindUD:" + lastline;

    // Sort the list of -UD builds and fill the builds set with only those that we should use
    std::set<std::string> builds;
    for(std::set<std::string>::iterator it = udbuilds.begin(); it != udbuilds.end(); it++)
    {
        // std::cout << "UDsort release " + (*it) << std::endl;
        if (skipBuilds.find(*it) == skipBuilds.end())
            builds.insert((*it));
        if (lastline.find((*it)) != std::string::npos) break;
    }


    //No release found so we have nothing to test
    if(builds.empty()) return;

    //Set LD path so plugins find the correct lib64 libraries
    setenv("LD_LIBRARY_PATH", std::string(customerDir+"/lib64:"+customerDir+"/lib:/usr/openwin/lib").c_str(),1);
    setenv("LTXC_TPRA_FILE", "tpra_test_program.tpra", 1);
    //Test the builds we found
    for(std::set<std::string>::iterator itr = builds.begin(); itr != builds.end(); ++itr)
    {
        //We have issues with older build so we may need to skip some
        if(!badBuild.empty() && badBuild >= *itr)
        {
            std::cout << "Skipping: " + *itr << std::endl;
            continue;
        }
        runTest(*itr);
        //If we only want to test the earliest release and the latest
        if(firstAndLast)
        {
            std::string tested = *itr;
            int offs = builds.size() - (mainRelease == ucmBranch ? 1 : 2);
            if (offs < 0)
                offs = 0;
            std::advance(itr, offs);
            std::cout << tested << " " << *itr << std::endl;
            //Dont test the same build
            if(tested == *itr) break;
            runTest(*itr);
            break;
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
