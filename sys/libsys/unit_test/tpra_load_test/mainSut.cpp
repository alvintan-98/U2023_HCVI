#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE DatalogTest

#include "Simulator.h"
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <boost/filesystem/path.hpp>
#include <iostream>
#include <boost/algorithm/string/predicate.hpp>
#include <set>
#include <iostream>
#include <fstream>

BOOST_AUTO_TEST_SUITE(TpraTest)

namespace fs = boost::filesystem;
namespace bfs = boost::filesystem;


const bool fistAndLast = true;
const std::string releaseName = getenv("TARGET_NAME")?:"";
const std::string archName = getenv("ARCH_NAME")?:"";
const std::string customerDir = getenv("CUSTOMER_DIR")?:"";
const std::string dt = customerDir + "/../working/" + archName + "/plugins";
const std::vector<std::string> simTypes = {"DMDx"};
const fs::path testDir = fs::read_symlink("/proc/self/exe").parent_path();
fs::path cleanUp;
void setupTpraFile(std::set<std::string> pluginPaths, bool saveInBuild = false)
{
    std::string tpraFile = "<ReleaseAssociation>\n";
    tpraFile += "   <QualifiedRelease>\n";
    tpraFile += "        <Version>"+releaseName+"</Version>\n";
    tpraFile += "   </QualifiedRelease>\n";
    tpraFile += "   <Addons>\n";
    for (std::set<std::string>::iterator it = pluginPaths.begin(); it != pluginPaths.end(); ++it)
    {
        tpraFile+="     <Addon>\n";
        tpraFile+="         <Path>"+*it+"</Path>\n";
        tpraFile+="     </Addon>\n";
    }
    tpraFile += "   </Addons>\n";
    tpraFile += "</ReleaseAssociation>";
    if(saveInBuild)
    {
        std::string loc = customerDir+"/test_programs/BinChecker/Program/BinChecker.tpra.disabled";
        std::cout << "Save tpra file for SQA: " << loc << std::endl;
        std::ofstream file;
        file.open (loc);
        BOOST_CHECK(file.is_open());
        file << tpraFile;
        file.close();
    }
    else
    {
        std::ofstream out("tpra_test_program.tpra");
        out << tpraFile;
        out.close();
    }
}

std::set<std::string> setupTpraTest()
{
    Simulator simulator(releaseName, simTypes[0]+"_sim");
    BOOST_CHECK(simulator.start());
    std::cout << "Load program" << std::endl;
    BOOST_CHECK(simulator.load((testDir / "tpra_test_program.una").string()));
    std::cout << "Get tpra info" << std::endl;
    std::set<std::string> pluginPaths = simulator.getTpraList();
    std::set<std::string> newPluginPaths;
    std::set<std::string> oldPluginPaths;
    //We must have plugins or the api is broken
    BOOST_CHECK(pluginPaths.size());
    for(std::set<std::string>::iterator itr = pluginPaths.begin(); itr != pluginPaths.end(); ++itr)
    {
        oldPluginPaths .insert(*itr);
        fs::path tempPath(itr->substr(0,itr->rfind("/")) + "/0.0.0");
        std::string newPath = tempPath.string().substr(tempPath.string().find("/plugins/"));
        cleanUp = fs::weakly_canonical(customerDir + "/../working/" + archName + "/plugins");
        tempPath = fs::weakly_canonical(customerDir + "/../working/" + archName + newPath);
        newPluginPaths.insert(tempPath.string());
        if(!fs::exists(tempPath))
        {
            if (!fs::exists(tempPath.parent_path()))
                fs::create_directories(tempPath.parent_path());
            if (!fs::exists(tempPath))
            system(std::string("/bin/ln -s " + *itr + " " + tempPath.string()).c_str());
        }
        BOOST_CHECK(fs::exists(tempPath));
    }

    //Check to make sure the error log is empty
    BOOST_CHECK(simulator.CheckError());
    std::cout << "Done" << std::endl;
    setupTpraFile(oldPluginPaths, true);
    setupTpraFile(newPluginPaths);
    return newPluginPaths;
}

void runTpraTest()
{
    setenv("LD_LIBRARY_PATH", std::string(customerDir+"/lib64:"+customerDir+"/lib:/usr/openwin/lib").c_str(),1);
    BOOST_CHECK(setenv("LTXC_TPRA_FILE", "tpra_test_program.tpra", 1)==0);
    for(int i = 0; i < simTypes.size(); ++i)
    {
        Simulator simulator(releaseName, simTypes[i]+"_sim");
        BOOST_CHECK(simulator.start());
        std::cout << "Load program" << std::endl;
        BOOST_CHECK(simulator.load((testDir / "tpra_test_program.una").string()));
        std::cout << "Get tpra info" << std::endl;
        std::set<std::string> pluginPaths = simulator.getTpraList();
        //Check to make sure the error log is empty
        BOOST_CHECK(simulator.CheckError());
        //Check that all plugins are version 0.0.0
        for(std::set<std::string>::iterator itr = pluginPaths.begin(); itr != pluginPaths.end(); ++itr)
        {
            if (itr->find("/0.0.0") == std::string::npos)
                std::cout << *itr << std::endl;
            BOOST_CHECK(itr->find("/0.0.0") != std::string::npos);
        }
        std::cout << "Done" << std::endl;
    }
}

void cleanup(std::set<std::string> newPluginPaths)
{
    for(std::set<std::string>::iterator itr = newPluginPaths.begin(); itr != newPluginPaths.end(); ++itr)
    {
        if(fs::exists(*itr) && itr->find("/0.0.0") != std::string::npos)
        {
            if (fs::exists(*itr))
                fs::remove(*itr);
        BOOST_CHECK(!fs::exists(*itr));
    }
    }
   
    std::cout << cleanUp.string() << std::endl;
}

BOOST_AUTO_TEST_CASE(Test)
{
    if (fs::exists(dt))
        fs::remove_all(dt);
    //TPRA TEST
    std::set<std::string> newPluginPaths = setupTpraTest();
    runTpraTest();
    cleanup(newPluginPaths);
    //Calibration revisions test
}

BOOST_AUTO_TEST_SUITE_END()
