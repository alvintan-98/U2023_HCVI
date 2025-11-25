#undef TC

#include "ToolManager.h"
#include <iostream>
#include "InternalToolManager.h"
#include "boost/filesystem/config.hpp"
#include "boost/filesystem/convenience.hpp"
#include "boost/filesystem/string_file.hpp"
#include <string>
#include "boost/filesystem/operations.hpp"
#include "UnisonRelease.h"
#include "unit_test/BoostTestSut.h"
#include "LtxUnitTestUtils.h"
#include "file/FileUtil.h"

#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <signal.h>

#include <fstream>
#include <algorithm>

#include "pugixml.hpp"

#include <boost/scope_exit.hpp>
#include <boost/filesystem.hpp>
#include <boost/xpressive/xpressive.hpp>
#define BOOST_ASSIGN_MAX_PARAMS 6
#include <boost/assign.hpp>

namespace fs = boost::filesystem;
using namespace boost::assign;

fs::path TEMP_DIR = fs::temp_directory_path() / "unit_test_tempdirs";
fs::path ADDONS_DIR = TEMP_DIR / fs::unique_path();
fs::path LOG_DIR = ADDONS_DIR / "log";
fs::path LOG_FILE = LOG_DIR / "ConfigFiles.ut.txt";

bool SetupTracelog(fs::path const & path)
{
    setenv("LTXC_TRACELOG_DIR", path.string().c_str(),1);
    return true;
}
bool _dummy __attribute__((unused)) = SetupTracelog(LOG_DIR);

#define REQUIRE_EXCEPTION(stmt) \
    try { stmt; BOOST_CHECK(false); } catch(std::exception &) { }

void AddNodeValue(pugi::xml_node & node, std::string const & name, std::string const & value)
{
    if (!name.empty() && !value.empty())
    {
        pugi::xml_node newNode = node.append_child();
        newNode.set_name(name.c_str());

        newNode.append_child(pugi::node_pcdata).set_value(value.c_str());
    }
}

typedef std::map<std::string, std::vector<LTXC::GUI::ToolManager::LaunchPoint> > launchpoints_map_type;
void SaveLaunchPointsXML(launchpoints_map_type const & points, fs::path const & output)
{
    using namespace pugi;

    pugi::xml_document doc;
    xml_node parents = doc.append_child();
    parents.set_name("parents");

    for(launchpoints_map_type::value_type const & val : points)
    {
        xml_node tool = parents.append_child();
        tool.set_name(val.first.c_str());

        for(LTXC::GUI::ToolManager::LaunchPoint const & point : val.second)
        {
            xml_node lp = tool.append_child();
            lp.set_name("launch_point");

            AddNodeValue(lp, "tool_name",   point.GetToolName());
            AddNodeValue(lp, "menu_item",   point.GetMenuItem());
            AddNodeValue(lp, "command",     point.GetCommand());
            AddNodeValue(lp, "object_type", point.GetObjectType());
        }
    }
    if (!doc.save_file(output.string().c_str()))
    {
        throw std::runtime_error(std::string("Could not save XML file: ") + output.string());
    }
}

void AddToolFromBuild(const std::string & tool_name, fs::path const & output)
{
    std::string tool_path = fs::current_path().string() + "/../tools/${ARCH_NAME}";
#ifdef __x86_64__
    tool_path += "_64";
#endif
    tool_path += "/";

    // Add a link to the tool:
    std::string cmd = std::string("ln -s ") + tool_path + tool_name + " " +
        output.string() + "/" + tool_name;
    system (cmd.c_str());

    // Add a link to the config file:
    cmd = std::string("ln -s ") + tool_path + "config.xml " + output.string() + "/config.xml";
    system (cmd.c_str());
}

fs::path GetAddonPath(std::string const & name)
{
    return fs::path("tools") / name;
}

// Operators for comparing for testing
namespace LTXC { namespace GUI {
    bool operator==(const ToolManager::LaunchPoint & left, const ToolManager::LaunchPoint & right)
    {
        return
            left.GetParentToolName() == right.GetParentToolName() &&
            left.GetToolName() == right.GetToolName() &&
            left.GetExecutionPath() == right.GetExecutionPath() &&
            left.GetMenuItem() == right.GetMenuItem() &&
            left.GetCommand() == right.GetCommand() &&
            left.GetObjectType() == right.GetObjectType();
    }

    bool operator!=(const ToolManager::LaunchPoint & left, const ToolManager::LaunchPoint & right)
    {
        return !(left == right);
    }

    std::ostream & operator<<(std::ostream & strm, const ToolManager::LaunchPoint & point)
    {
        strm << "LaunchPoint(" << &point << "):" << std::endl
             << "    Parent Tool: " << point.GetParentToolName() << std::endl
             << "      Tool Name: " << point.GetToolName() << std::endl
             << "      Exec Path: " << point.GetExecutionPath() << std::endl
             << "      Menu Item: " << point.GetMenuItem() << std::endl
             << "        Command: " << point.GetCommand() << std::endl
             << "    Object Type: " << point.GetObjectType() << std::endl;
        return strm;
    }

    bool operator==(ToolManager::Plugin const & lh, ToolManager::Plugin const & rh)
    {
        return lh.GetName() == rh.GetName() &&
               lh.GetPath() == rh.GetPath() &&
               lh.GetFile() == rh.GetFile() &&
               lh.GetType() == rh.GetType();
    }

    std::ostream & operator<<(std::ostream & strm, const ToolManager::Plugin & plugin)
    {
        strm << "Plugin(" << &plugin << "):" << std::endl
             << "    Name: " << plugin.GetName() << std::endl
             << "    Path: " << plugin.GetPath() << std::endl
             << "    File: " << plugin.GetFile() << std::endl
             << "    Type: " << plugin.GetType() << std::endl;
        return strm;
    }

    std::ostream & operator<<(std::ostream & strm, const std::vector<ToolManager::Plugin> & plugins)
    {
        strm << "Plugins:" << std::endl;
        for(auto & plugin : plugins)
        {
            strm << plugin;
        }
        return strm;
    }
    extern const std::vector<pid_t> & GetToolManagerPids();
} }


std::ostream & operator<<(std::ostream & strm, const std::vector<LTXC::GUI::ToolManager::LaunchPoint> & points)
{
    strm << "Points(" << &points << "):" << std::endl;
    for(const LTXC::GUI::ToolManager::LaunchPoint & point : points)
    {
        strm << point;
    }
    return strm;
}
void unexpected()
{
    std::cerr << "Unexpected exception!" << std::endl;
}

BOOST_AUTO_TEST_SUITE(ToolManager)

BOOST_AUTO_TEST_CASE(Load)
{
    std::set_unexpected(unexpected);
    // Cleanup old dir if it exists:
    if (fs::is_directory(ADDONS_DIR))
    {
        fs::remove_all(ADDONS_DIR);
    }
    BOOST_REQUIRE(!fs::exists(ADDONS_DIR));


    using LTXC::GUI::ToolManager;
    typedef ToolManager::LaunchPoint LaunchPoint;
    typedef launchpoints_map_type lmt;

    fs::path configDir = ADDONS_DIR / GetAddonPath("MyAddon");
    fs::path pathDir = ADDONS_DIR / "bin";

    fs::path TESTER_DIR = ADDONS_DIR / "tester";

    fs::path configDirUxxx1 = ADDONS_DIR / GetAddonPath("MyAddon2");
    fs::path configDirUxxx2 = ADDONS_DIR / GetAddonPath("MyAddon2");
    fs::path configDirUxxx3 = ADDONS_DIR / GetAddonPath("MyAddon3");



    const char * PATH = getenv("PATH");
    std::string path = pathDir.string() + (PATH ? std::string(":") + PATH : std::string());
    setenv("PATH",path.c_str(), 1);

    fs::path path_tool = pathDir / "mytool_path";

    lmt cfg1 = map_list_of<lmt::key_type, lmt::mapped_type>
        ("OpTool", 
            list_of<LaunchPoint>
                ("OpTool","mytool",configDir.string(),"Tools|Development|MyTool","mytool1 $TOOLMANAGER_TEST_ENV_VAR")
                ("OpTool","echo1",configDir.string(),"Tools|Development|PATH","mytool_path TEST")
                ("OpTool","echo2",configDir.string(),"Tools|Development|PATH",path_tool.string() + " TEST")
                ("OpTool","PermFail",configDir.string(),"ExpectError","permissions_failure TEST")
                .convert_to_container<std::vector<LaunchPoint> >()
        )
        ("TestTool", 
            list_of<LaunchPoint>
                ("TestTool","my_margin_tool",configDir.string(),"MyTool","mytool2 #", "Margin")
                ("TestTool","my_axis_tool",configDir.string(),"MyTool","mytool3 # # #", "Axis")
                ("TestTool","invalid_ab_tool",configDir.string(),"ExpectError","/invalidtoolname #", "Adapterboard")
                ("TestTool","invalid_shmoo_tool",configDir.string(),"ExpectError","invalidtoolname # # #", "Shmoo")
                ("TestTool","sleep_tool",configDir.string(),"SleepTool","sleep_tool", "Sleep")
                .convert_to_container<std::vector<LaunchPoint> >()
        )
        ("BrokenPoints",
            list_of<LaunchPoint>
                ("BrokenPoints","PermFail",configDir.string(),"","bad_launch_point1")
                ("BrokenPoints","PermFail",configDir.string(),"bad_launch_point2","")
                .convert_to_container<std::vector<LaunchPoint> >()
        );

    // Almost empty config file:
    lmt cfgUxxx1 = map_list_of<lmt::key_type, lmt::mapped_type>("Tool1", lmt::mapped_type());
    lmt cfgUxxx2 = map_list_of<lmt::key_type, lmt::mapped_type>("Tool2", lmt::mapped_type());

    // CustomerDir test
    lmt cfgCD = map_list_of<lmt::key_type, lmt::mapped_type>
        ("CharTool", 
            list_of<LaunchPoint>
                ("CharTool","characterizationTool",configDir.string(),"Tools|Development|CHAR","characterizationTool")
                .convert_to_container<std::vector<LaunchPoint> >()
        );

    // Ensure the directory is cleaned up
    BOOST_SCOPE_EXIT(void) {
        if (fs::is_directory(ADDONS_DIR))
        {
            ToolManager::GetInstance()->TerminateToolInstances();
            fs::remove_all(ADDONS_DIR);
        }
    } BOOST_SCOPE_EXIT_END;

    fs::path brokenXML = ADDONS_DIR / GetAddonPath("BrokenAddon");
    fs::path CUSTOMER_DIR = ADDONS_DIR / LTXC::Cosmos::FileUtil::getArchName() / "CUSTOMER_DIR";
    fs::path CUSTOMER_DIR_TOOL = CUSTOMER_DIR / "plugins" / "tools" / "test";
    fs::path CUSTOMER_DIR_BIN = CUSTOMER_DIR / "bin";
    // Setup addons directory:
    try
    {
        std::cout << "Creating directories:" << std::endl
                  << "  " << configDir << std::endl
                  << "  " << configDirUxxx1 << std::endl
                  << "  " << configDirUxxx2 << std::endl
                  << "  " << configDirUxxx3 << std::endl
                  << "  " << brokenXML << std::endl
                  << "  " << pathDir << std::endl
                  << "  " << TESTER_DIR << std::endl
                  << "  " << CUSTOMER_DIR_TOOL << std::endl;
        fs::create_directories(configDir);
        fs::create_directories(configDirUxxx1);
        fs::create_directories(configDirUxxx2);
        fs::create_directories(configDirUxxx3);
        fs::create_directories(brokenXML);
        fs::create_directories(pathDir);
        fs::create_directories(TESTER_DIR);
        fs::create_directories(CUSTOMER_DIR_TOOL);
        fs::create_directories(CUSTOMER_DIR_BIN);

        BOOST_REQUIRE(fs::is_directory(configDir));

        SaveLaunchPointsXML(cfg1, configDir / "config.xml");
        //Uxxx empty configs:
        SaveLaunchPointsXML(cfgUxxx1, configDirUxxx1 / "config.xml");
        SaveLaunchPointsXML(cfgUxxx2, configDirUxxx2 / "config.xml");
        SaveLaunchPointsXML(cfgCD, CUSTOMER_DIR_TOOL / "config.xml");
        AddToolFromBuild("tool", configDirUxxx3);
        
        fs::perms permissions = fs::owner_all|fs::group_read|fs::group_exe|fs::others_read|fs::others_exe;
        // Tool 1:
        {
            fs::path mytool = configDir / "mytool1";
            std::ofstream tool(mytool.c_str());
            tool << "#!/bin/sh" << std::endl
                << "if [ \"$TOOLMANAGER_TEST_ENV_VAR\" != \"DummyValue\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "if [ \"$@\" != \"DummyValue\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "exit 0" << std::endl;
            fs::permissions(mytool, permissions);
        }
        // Tool 2:
        {
            fs::path mytool = configDir / "mytool2";
            std::ofstream tool(mytool.c_str());
            tool << "#!/bin/sh" << std::endl
                << "echo -- $TOOLMANAGER_TEST_ENV_VAR" << std::endl
                << "echo -- mytool2 $@" << std::endl
                << "if [ \"$TOOLMANAGER_TEST_ENV_VAR\" != \"DummyValue\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "if [ \"$@\" != \"TestObject\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "exit 0" << std::endl;
            fs::permissions(mytool, permissions);
        }
        // Tool 3:
        {
            fs::path mytool = configDir / "mytool3";
            std::ofstream tool(mytool.c_str());
            tool << "#!/bin/sh" << std::endl
                << "echo -- $TOOLMANAGER_TEST_ENV_VAR" << std::endl
                << "echo -- mytool3 $@" << std::endl
                << "if [ \"$TOOLMANAGER_TEST_ENV_VAR\" != \"DummyValue\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "if [ \"$#\" -ne 3 ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "exit 0" << std::endl;
            fs::permissions(mytool, permissions);
        }
        // sleep_tool
        {
            fs::path mytool = configDir / "sleep_tool";
            std::ofstream tool(mytool.c_str());
            tool 
                << "#!/bin/sh" << std::endl
                << "sleep 100" << std::endl
                << "exit 0" << std::endl;
            fs::permissions(mytool, permissions);
        }
        // permissions_failure
        {
            fs::path mytool = configDir / "permissions_failure";
            std::ofstream tool(mytool.c_str());
            tool 
                << "#!/bin/sh" << std::endl
                << "exit 0" << std::endl;
        }
        // mytool_path
        {
            std::ofstream tool(path_tool.c_str());
            tool 
                << "#!/bin/sh" << std::endl
                << "echo -- $TOOLMANAGER_TEST_ENV_VAR" << std::endl
                << "echo -- path_tool $@" << std::endl
                << "if [ \"$TOOLMANAGER_TEST_ENV_VAR\" != \"DummyValue\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "if [ \"$@\" != \"TEST\" ]; then" << std::endl
                << "  exit 1" << std::endl
                << "fi;" << std::endl
                << "exit 0" << std::endl;
            fs::permissions(path_tool, permissions);
        }

        // Broken XML:
        {
            fs::path path = brokenXML / "config.xml";
            std::ofstream file(path.c_str());
            file << "<this is an invalid tag";
        }
    }
    catch(std::exception & ex)
    {
        std::cerr << "Setup failed: " << ex.what() << std::endl;
        BOOST_REQUIRE(false);
    }
    // Setup 3rd party vars:
    setenv("TOOLMANAGER_TESTER_DIR", TESTER_DIR.string().c_str(), 1);
    setenv("TOOLMANAGER_TEST_ENV_VAR","DummyValue",1);
    setenv("UNISON_ADDON_DEV", ADDONS_DIR.string().c_str(), 1);

    // Setup fake customer dir
    setenv("CUSTOMER_DIR",CUSTOMER_DIR.string().c_str(), 1);

    // Load config.xml files
    ToolManager & instance = *ToolManager::GetInstance();
    instance.LoadConfigFiles();

    REQUIRE_EXCEPTION(instance.GetLaunchPoints("ThisDoesNotExist"));
    REQUIRE_EXCEPTION(instance.GetLaunchPoint("ThisDoesNotExist","InvalidObjectType"));

    //    BOOST_REQUIRE_EQUAL(1, instance.GetLaunchPoints("CharTool").size());
    //    BOOST_REQUIRE_EQUAL("characterizationTool", instance.GetLaunchPoints("CharTool")[0].GetCommand());

    // Track the number of LaunchPoints with ObjectTypes, should be 2 total (Margin and Axis)
    size_t countObjectTypePoints = 0;
    // Expects the data to be stored in the same order it was written to in the XML file:
    for(lmt::value_type const & data : cfg1)
    {
        if (data.first == "BrokenPoints")
        {
            continue;
        }

        std::vector<LaunchPoint> points = instance.GetLaunchPoints(data.first);
        lmt::mapped_type const & expectedPoints = data.second;

        BOOST_REQUIRE_EQUAL(expectedPoints.size(), points.size());
        BOOST_CHECK_EQUAL_COLLECTIONS(points.begin(), points.end(),
            expectedPoints.begin(), expectedPoints.end());

        for(const LaunchPoint & point : expectedPoints)
        {
            if (!point.GetObjectType().empty())
            {
                LaunchPoint const & testPoint = instance.GetLaunchPoint(point.GetParentToolName(), point.GetObjectType());
                BOOST_REQUIRE_EQUAL(testPoint, point);
                ++countObjectTypePoints;
            }

            if (point.GetMenuItem() == "ExpectError")
            {
                BOOST_REQUIRE(!point.LaunchTool().empty());
            }
            else if (!point.GetObjectType().empty())
            {
                std::cerr << point.LaunchTool("TestObject") << std::endl;
            }
            else
            {
                std::cerr << point.LaunchTool() << std::endl;
            }
        }
    }
    BOOST_REQUIRE_EQUAL(cfg1["TestTool"].size(), countObjectTypePoints);

    // Test the ParentCommunicator
    std::vector<LaunchPoint> points = instance.GetLaunchPoints("ParentTool");
    for(const LaunchPoint & point : points)
    {
        if (point.GetObjectType().empty())
        {
            // Try to send a message when the tool is not up:
            std::string retVal = point.Message("Message");
            BOOST_REQUIRE_EQUAL("Failed to send message \"Message\".", retVal);

            // Launch the tool:
            point.LaunchTool();
            // Raise it:
            point.LaunchTool();

            // Send a message:
            retVal = point.Message("Parent tool message");
            BOOST_REQUIRE_EQUAL(retVal, "");
        }
        if (point.GetObjectType() == "Type1")
        {
            // Raise it with an object:
            point.LaunchTool("Object1");
        }
        if (point.GetObjectType() == "Type2")
        {
            // Raise it with an object:
            point.LaunchTool("Object2");
        }
    }
    
    // Compare the ParentCommunicator output with a reference file.
    {
        std::ifstream strm1("Tool.out"), strm2("../tools/Tool.out.gold");
        std::string str1((std::istreambuf_iterator<char>(strm1)),
                          std::istreambuf_iterator<char>());
        
        std::string str2((std::istreambuf_iterator<char>(strm2)),
                          std::istreambuf_iterator<char>());

        BOOST_REQUIRE_EQUAL(str1, str2);
    }
    
    typedef std::vector<pid_t> pid_vtype;
    pid_vtype pids = LTXC::GUI::GetToolManagerPids();
    pid_vtype pidsCopy = pids;
    BOOST_REQUIRE_EQUAL(7, pids.size());

    while(pids.size() != 2)
    {
        pid_vtype::iterator it = pids.begin();
        for(; it != pids.end(); )
        {
            pid_t pid = *it;

            if (waitpid(pid, 0, WNOHANG) != 0)
            {
                it = pids.erase(it);
            }
            else
            {
                ++it;
            }
        }
        sched_yield();
    }
    std::cout << "Terminate called" << std::endl;
    instance.TerminateToolInstances();

    for(pid_t pid : pids)
    {
        while (TEMP_FAILURE_RETRY(waitpid(pid, 0, WNOHANG)) == 0)
        {
            struct timespec ts;
            ts.tv_sec = 1;
            ts.tv_nsec = 0;
            TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));
        }
        std::cout << "Wait for PID: " << pid << std::endl;
        while(TEMP_FAILURE_RETRY(waitpid(pid, 0, WNOHANG)) == 0)
    {
        struct timespec ts;
        ts.tv_sec = 1;
        ts.tv_nsec = 0;
        TEMP_FAILURE_RETRY (nanosleep (&ts, &ts));
    }

        BOOST_REQUIRE(waitpid(pid, 0, WNOHANG) != 0);
    }

    fs::path pidDir = ToolManagerHelpers::GetTesterSubdirPath("pid");
    for(pid_t pid : pidsCopy)
    {
        std::stringstream strm;
        strm << pid;

        if (fs::is_regular_file(pidDir / strm.str()))
        {
            std::cout << "PID left behind: " << pidDir / strm.str() << std::endl;
        }
        //BOOST_REQUIRE(!fs::is_regular_file(pidDir / strm.str()));
    }

    BOOST_REQUIRE (fs::is_regular_file(LOG_FILE));

    std::ifstream log(LOG_FILE.string());
    BOOST_REQUIRE(log);

    namespace rx = boost::xpressive;
    rx::sregex nonQuote = +~(rx::set='"'); // Matches any string that doesn't contain "
    rx::sregex rxTime = '[' >> nonQuote >> "]"; // Matches [.*]
    
    rx::sregex launchPointError = rxTime >> " LaunchPoint is missing menu_item or command text. XML Path: \"" >> nonQuote >> '"';

    rx::sregex match =
        (rxTime >> " Read XML file: \"" >> nonQuote >> "MyAddon" >> nonQuote >> '"') |
        (rxTime >> " Read XML file: \"" >> nonQuote >> "MyAddon2" >> nonQuote >> '"') |
        (rxTime >> " Read XML file: \"" >> nonQuote >> "MyAddon3" >> nonQuote >> '"') |
        (rxTime >> " Read XML file: \"" >> nonQuote >> "CUSTOMER_DIR/plugins/tools/test" >> nonQuote >> '"') |
        (launchPointError >> " at offset " >> +rx::_d) |
        (rxTime >> " XML [\"" >> nonQuote >> "\"] at offset [10] Parse errors: Error parsing element attribute");

    size_t count = 0;
    std::string line;
    while (std::getline(log, line))
    {
        if (rx::regex_match(line, match))
            count++;
    }
    BOOST_REQUIRE(count >= 6);
    
    BOOST_REQUIRE(fs::exists(instance.GetToolPath("MyAddon")));
    BOOST_REQUIRE(fs::exists(instance.GetToolPath("MyAddon2")));
    BOOST_REQUIRE(fs::exists(instance.GetToolPath("MyAddon3")));
    //    BOOST_REQUIRE(fs::exists(instance.GetToolPath("test")));

    auto dependencies = instance.GetToolDependencies("MyAddon3");

    BOOST_REQUIRE_EQUAL(2, dependencies.size());
    BOOST_REQUIRE_EQUAL("MyAddon", dependencies[0]);
    BOOST_REQUIRE_EQUAL("MyAddon2", dependencies[1]);
    
    fs::remove_all(ADDONS_DIR);
}

BOOST_AUTO_TEST_CASE(Plugins)
{
    using LTXC::GUI::ToolManager;
    ToolManager & instance = *ToolManager::GetInstance();
    std::vector<ToolManager::Plugin> plugins1 = instance.GetPlugins("PluginTool1");
    std::vector<ToolManager::Plugin> plugins2 = instance.GetPlugins("PluginTool2");
    std::vector<ToolManager::Plugin> plugins3 = instance.GetPlugins("PluginTool3");

    fs::path configDirUxxx3 = ADDONS_DIR / GetAddonPath("MyAddon3");

    BOOST_REQUIRE_EQUAL(2, plugins1.size());
    BOOST_REQUIRE_EQUAL(plugins1, plugins2);
    BOOST_REQUIRE_EQUAL(plugins2, plugins3);

    BOOST_REQUIRE_EQUAL("Tool1", plugins1[0].GetName());
    BOOST_REQUIRE_EQUAL("Tool2", plugins1[1].GetName());

    BOOST_REQUIRE_EQUAL(configDirUxxx3, plugins1[0].GetPath());
    BOOST_REQUIRE_EQUAL(configDirUxxx3, plugins1[1].GetPath());

    BOOST_REQUIRE_EQUAL(configDirUxxx3 / "libMyPlugin1.so", plugins1[0].GetFile());
    BOOST_REQUIRE_EQUAL(configDirUxxx3 / "libMyPlugin2.so", plugins1[1].GetFile());

    BOOST_REQUIRE_EQUAL("Viewer", plugins1[0].GetType());
    BOOST_REQUIRE_EQUAL("Editor", plugins1[1].GetType());
}

// TODO: Use a boost test fixture for this...
BOOST_AUTO_TEST_CASE(Cleanup)
{
}

BOOST_AUTO_TEST_SUITE_END()

bool MyPreSetup()
{
    UTOverrideDriverLoad();
    return true;    
}

RUN_TESTS_WITH_PRE_SETUP(MyPreSetup);
