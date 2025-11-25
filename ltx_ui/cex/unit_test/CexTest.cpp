#include "comm_utils/TesterHost.h"
#include <unistd.h>
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE CexUnitTests
#include <boost/test/unit_test.hpp>
#include "uxi/UxiDefs.h"
#include "uxi/UxiManager.h"
#include <boost/filesystem.hpp>
#include <fstream>
#include <filesystem>
#include <iostream>
#include "ErrorCallback.h"
#include "StateCallback.h"
#include <boost/process.hpp>
#include <sstream>
#include "comm_utils/FileUtil.h"

namespace bp = boost::process;
namespace bfs = boost::filesystem;
using namespace LTXC::Uxi;
using namespace std;

namespace 
{
    string cexTester;

    struct ProcessOutput
    {
        string out, err;
    };

    string runCexCmd(const string& command, const vector<string>& args = {})
	{
        // build command
        std::stringstream cexCmd;
        cexCmd << stgcore::CommUtils::FileUtil::getLatestArchPath() << "/com/cex";
        cexCmd << " -tester " << cexTester;// << " -debug ";
        cexCmd << " -command " << command;
        for (auto arg: args)
            cexCmd << " " << arg;
        
        ProcessOutput result {};
        bp::opstream in;
        bp::ipstream out, err;
        bp::child child;

        try
        {
            child = bp::child(cexCmd.str(), bp::std_out > out, bp::std_err > err, bp::std_in < in);
        }
        catch (std::exception &e) // primarily in case isn't there or executable
        {
            result.err = e.what();
        }
        try
        {
            child.wait();
        }
        catch (std::exception &e)
        {
            // main sets SIGCHLD to SIG_IGN which causes ECHILD (no processes?)
            // errors upon wait if the process terminates
            // We don't want the false 'No child processes' error, though...
            if (errno != ECHILD)
                result.err = e.what();
        }
        if (result.err.empty())
        {
            std::array<char, 1048> buff;
            int count;
            do
            {
                out.read(buff.data(), buff.size());
                count = out.gcount();
                result.out.append(buff.data(), count);
            } while (count > 0);

            do {        
                err.read(buff.data(), buff.size());
                count = err.gcount();
                result.err.append(buff.data(), count);
            } while (count > 0);
        }
        if (!result.err.empty())
		{
            cerr << result.err << endl;
		}
        return result.out;
	}
}

BOOST_AUTO_TEST_CASE(CexTest)
{
    string cexOut;
    // //std::string MakeUnitTestSimulator(const std::string &unison_config, const std::string &directory, const std::string &name, const std::string &params);

    LTXC::Uxi::UxiManager uxiManager("", nullptr, nullptr, nullptr);
    shared_ptr<::ErrorCallback> errorCallback = shared_ptr<::ErrorCallback>(new ::ErrorCallback(uxiManager));
    uxiManager.setErrorCallback(errorCallback);
    shared_ptr<::StateCallback> stateCallback = shared_ptr<::StateCallback>(new ::StateCallback());
    uxiManager.setStateCallback(stateCallback);
    BOOST_TEST_REQUIRE(boost::unit_test::framework::master_test_suite().argc == 2);
    std::string release = boost::unit_test::framework::master_test_suite().argv[1];
    std::string simDir(getenv("LOG_DEST") ?: "");
    std::string simpath = uxiManager.workstationHost().MakeUnitTestSimulator("", simDir, "", "");
    cexTester = simpath.substr(simpath.find_last_of('/') + 1);
    uxiManager.setTesterName(cexTester);

    while (!uxiManager.hostServerUp())
        usleep(10000);

    std::cout << "host is up!" << std::endl;

    cexOut = runCexCmd("list", {}); // should be error about no server
    BOOST_TEST(cexOut.empty());

    uxiManager.testerHost().Restart(release, "", "", true, "-nfaproc", "");

    // wait so we don't get random UT errors because we tried to ping utlmon too soon
    cout << "Waiting for tester server";
    int count = 0;
    while (!uxiManager.testerServerUp())
    {
        if (++count > 10)
        {
            count = 1;
            cout <<  "\n                         .";
        }
        else
            cout << ".";
        usleep(100000);
    }
    cout << endl;

    // could use stateCallback, but lets test cex status to check
    cout << "\nWaiting for Tester Idle in cex status";
    int loop = 0;
    int maxLoop = 1200;
    while (cexOut.find("Tester Idle") == string::npos && (loop < maxLoop))
    {
        usleep(500000);
        cexOut = runCexCmd("status");
        if ((++loop % 10) == 0)
        {
            cout << "\n                                     .";
        }
        else 
            cout << ".";
    }
    cout << endl;
    BOOST_REQUIRE(loop<maxLoop);
    cout << "Restart took " << to_string(0.5*double(loop)) << "s" << endl;

    cexOut = runCexCmd("list", {});
    BOOST_TEST("CEX: There is no program loaded.\n\n" == cexOut);

    cexOut = runCexCmd("load", {"SimpleTest.una"});
    BOOST_TEST(cexOut.find("SimpleTest.una is loading without display") != string::npos);
    BOOST_TEST(cexOut.find("CEX: Loaded program SimpleTestProg") != string::npos);

    cexOut = runCexCmd("list", {});
    BOOST_TEST("  Loaded Program:\n      SimpleTestProg\n" == cexOut);

    stateCallback->clear();
    try
    {
        // due to a clearcase glitch, permissions can fail and throw an exception. If that happens,
        // skip the test without failing.
        using std::filesystem::perms;
        std::filesystem::permissions("SimpleTest.una", (perms::owner_all | perms::group_all | perms::others_all));
        cexOut = runCexCmd("save");
        BOOST_TEST("CEX: Program save complete.\n" == cexOut);
        stateCallback->waitFor(StateCallbackFlag::ProgramSaved);
        stateCallback->clear();
    }
    catch (std::exception&)
    {
        cout << "Failed to change permissions on SimpleTest.una" << endl;
    }
    cexOut = runCexCmd("list_active_objects");
    BOOST_TEST(cexOut.find("Adapter Board : Null_lb") != string::npos);
    BOOST_TEST(cexOut.find("Binmap        : SimpleBinMap") != string::npos);
    BOOST_TEST(cexOut.find("Flow          : Main") != string::npos);
    BOOST_TEST(cexOut.find("Wafer         : None.") != string::npos);
    BOOST_TEST(cexOut.find("extintf       : None.") != string::npos);
    cexOut = runCexCmd("set_active_object", {"AlternateBinMap", "map"});
    BOOST_TEST(cexOut.find("AlternateBinMap was set as the map active object") != string::npos);
    cexOut = runCexCmd("list_active_objects");
    BOOST_TEST(cexOut.find("SimpleBinMap") == string::npos);    
    BOOST_TEST(cexOut.find("AlternateBinMap") != string::npos);

    cexOut = runCexCmd("set_extintf_object");
    cexOut = runCexCmd("set_extintf_object", {"SIMULATOR", "SIMULATE_PROBE"});
    cexOut = runCexCmd("set_extintf_object", {"BadRobot"});
    BOOST_TEST("CEX Error: BadRobot is not a valid current extintf object.\n" == cexOut);
    cexOut = runCexCmd("set_extintf_object", {"SIMULATOR"});
    BOOST_TEST("CEX: Current extintf object is set to SIMULATOR.\n" == cexOut);

    cexOut = runCexCmd("get_lot_info", {"all"});
    BOOST_TEST(cexOut.find("User :") != string::npos);  
    BOOST_TEST(cexOut.find("Operator :") != string::npos);  
    BOOST_TEST(cexOut.find("StartTime :") != string::npos);  
    BOOST_TEST(cexOut.find("Shift :") != string::npos);  
    BOOST_TEST(cexOut.find("DeviceName :") != string::npos);  
    BOOST_TEST(cexOut.find("NextSerial : 1") != string::npos);  
    BOOST_TEST(cexOut.find("LotID : \n") != string::npos);  
    BOOST_TEST(cexOut.find("SublotID :") != string::npos);  
    BOOST_TEST(cexOut.find("ProductID :") != string::npos);  
    BOOST_TEST(cexOut.find("WaferID : \n") != string::npos);  
    BOOST_TEST(cexOut.find("FabricationID :") != string::npos);  
    BOOST_TEST(cexOut.find("ProberHandlerID :") != string::npos); 
    BOOST_TEST(cexOut.find("Status : NewTest") != string::npos);  
    BOOST_TEST(cexOut.find("BurnIn : PreBurn") != string::npos);  
    BOOST_TEST(cexOut.find("Description :") != string::npos);  

    char      username[128];
    getlogin_r(username, 127);
    cexOut = runCexCmd("get_username");
    
    BOOST_TEST(cexOut.find(username) != string::npos);
    cexOut = runCexCmd("get_name");
    stringstream ss;
    ss << "CEX: Name of Tester : " << cexTester << "\n";
    BOOST_TEST(ss.str() == cexOut);
    cexOut = runCexCmd("get_nic_ltxhome");
    ss.str(string());
    ss << "CEX: LTXHOME is set to " << stgcore::CommUtils::FileUtil::getArchPath() << ".\n";
    BOOST_TEST(ss.str() == cexOut);
    cexOut = runCexCmd("nic_build_version");
    ss.str(string());
    // cex nic build version is the OS (target name)
    ss << "CEX: The nic build version is: " << stgcore::CommUtils::FileUtil::getTargetName() << "\n";
    BOOST_TEST(ss.str() == cexOut);

    cexOut = runCexCmd("program_load_done");
    BOOST_TEST(cexOut.find("Program SimpleTestProg is done loading") != string::npos);  
    cexOut = runCexCmd("program_loaded");
    BOOST_TEST(cexOut.find("Program SimpleTestProg is currently loaded") != string::npos);

    cexOut = runCexCmd("list_boards");
    BOOST_CHECK_MESSAGE(cexOut.find("Null_lb") != std::string::npos, "list_boards check Null_lb");
    BOOST_CHECK_MESSAGE(cexOut.find("Null_lb2") != std::string::npos, "list_boards check Null_lb2");

    string expClients = 
"\n        Client Name         Io Type      Flush Type      Streams\n"
"--------------------------------------------------------------------------------\n"
"DataViewerDefault\n"
"                            Dataviewer   None            Test Method stdin   \n"
"                                                         Test Method stdout  \n"
"                                                         Test Method stderr  \n"
"                                                         Boot-up messages    \n"
"                                                         Summary             \n"
"                                                         WaferMap            \n"
"                                                         Characterization    \n"
"                                                         NULL                \n"
"                                                         Hardware Tool       \n"
"                                                         NULL                \n"
"                                                         User dlog 0         \n" 
"                                                         User dlog 1         \n\n";
    cexOut = runCexCmd("list_clients");
    BOOST_TEST(expClients == cexOut);
    cexOut = runCexCmd("list_extintf_objects");
    BOOST_CHECK_MESSAGE(cexOut.find("SIMULATOR") != std::string::npos, "list_extintf_objects check SIMULATOR");
    BOOST_CHECK_MESSAGE(cexOut.find("SIMULATE_PROBE") != std::string::npos, "list_extintf_objects check SIMULATE_PROBE");
    cexOut = runCexCmd("list_flows");
    BOOST_CHECK_MESSAGE(cexOut.find("Main") != std::string::npos, "list_flows check Main");
    for (int i = 1; i < 5; ++i)
    {
        string flowName("TestFlow");
        flowName += to_string(i);
        string message("list_flows check ");
        message += flowName;
        BOOST_CHECK_MESSAGE(cexOut.find(flowName) != std::string::npos, message);
    }
    cexOut = runCexCmd("list_maps");
    BOOST_CHECK_MESSAGE(cexOut.find("SimpleBinMap") != std::string::npos, "list_maps check SimpleBinMap");
    BOOST_CHECK_MESSAGE(cexOut.find("AlternateBinMap") != std::string::npos, "list_maps check AlternateBinMap");
    BOOST_CHECK_MESSAGE(cexOut.find("OverlayBinMap") == std::string::npos, "list_maps check OverlayBinMap");
    cexOut = runCexCmd("list_wafers");
    BOOST_TEST("CEX: There are currently no available Wafer's.\n" == cexOut);
    cexOut = runCexCmd("ltxenv");
    BOOST_CHECK_MESSAGE(!cexOut.empty(), "ltxenv"); // too many variations/vars

    cexOut = runCexCmd("override");
    BOOST_TEST("CEX: The override is currently set to Off.\n" == cexOut);
    cexOut = runCexCmd("override", {"on", "off"}); // error
    cexOut = runCexCmd("override", {"bad"}); // error
    cexOut = runCexCmd("override", {"on"});
    BOOST_TEST("CEX: The override was changed to on.\n" == cexOut);

    
    cexOut = runCexCmd("user_info");
    auto timeStartedIdx = cexOut.find("Time Started:");
    if (timeStartedIdx != string::npos)
    {
        auto eol = cexOut.find("\n", timeStartedIdx);
        cexOut.erase(timeStartedIdx+13, eol-(timeStartedIdx+13));
    }
    string expUserInfo = 
"\nProgram Name:	SimpleTestProg\n"
"Program Path:	";
    char currentDir[1024];
    getcwd(currentDir, 1023);
    expUserInfo.append(currentDir).append("/SimpleTest.una -justSave\n");
    expUserInfo.append("Time Started:\nUsername:	");
    expUserInfo.append(username).append("\nDisplay:	unknown\n\n");
    BOOST_TEST(expUserInfo == cexOut);

    cexOut = runCexCmd("stored_state");
    BOOST_TEST("CEX: Stored state disabled.\n" == cexOut);
    cexOut = runCexCmd("stored_state bad"); // error
    cexOut = runCexCmd("stored_state on");
    BOOST_TEST("CEX: Stored state enabled.\n" == cexOut);
    cexOut = runCexCmd("stored_state");
    BOOST_TEST("CEX: Stored state enabled.\n" == cexOut);
    cexOut = runCexCmd("stored_state off");
    BOOST_TEST("CEX: Stored state disabled.\n" == cexOut);

    ///////////////////////////////////////////////////////////////////////////
    // Start of Lot/Wafer
    cexOut = runCexCmd("set_start_of_lot", {"lota", "lotb"}); // error
    stateCallback->clear();
    cexOut = runCexCmd("set_start_of_lot");
    stateCallback->waitFor(StateCallbackFlag::LotStart);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::LotStart));
    BOOST_TEST("CEX: start of lot sent.\n" == cexOut);
    cexOut = runCexCmd("get_lot_info", {"LotID"});
    BOOST_TEST(cexOut.find("LotID : \n") != string::npos);
    stateCallback->clear();
    cexOut = runCexCmd("set_start_of_lot", {"lot_1"});
    stateCallback->waitFor(StateCallbackFlag::LotStart);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::LotStart));
    BOOST_TEST("CEX: start of lot sent. Lot ID is set to lot_1.\n" == cexOut);
    cexOut = runCexCmd("get_lot_info", {"LotID"});
    BOOST_TEST(cexOut.find("LotID : lot_1") != string::npos);
    cexOut = runCexCmd("set_start_of_wafer", {"wafa", "wafb"}); // error
    stateCallback->clear();
    cexOut = runCexCmd("set_start_of_wafer");
    stateCallback->waitFor(StateCallbackFlag::WaferStart);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::WaferStart));
    BOOST_TEST("CEX: start of wafer sent.\n" == cexOut);
    cexOut = runCexCmd("get_lot_info", {"WaferID"});
    BOOST_TEST(cexOut.find("WaferID : \n") != string::npos);
    stateCallback->clear();
    cexOut = runCexCmd("set_start_of_wafer", {"wafer_1"});
    stateCallback->waitFor(StateCallbackFlag::WaferStart);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::WaferStart));
    BOOST_TEST("CEX: start of wafer sent. Wafer ID is set to wafer_1.\n" == cexOut);
    cexOut = runCexCmd("get_lot_info", {"WaferID"});
    BOOST_TEST(cexOut.find("WaferID : wafer_1") != string::npos);

    stateCallback->clear();
    cexOut = runCexCmd("execute_flow", {"SubFlow_0"}); // not a proper entry
    cexOut = runCexCmd("execute_flow", {"OnStart"});
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramReady)); // waited
    stateCallback->clear();
    cexOut = runCexCmd("execute_flow", {"UserDef0", "-nowait"}); // UserDef0 fatal errors
    stateCallback->waitFor(StateCallbackFlag::ProgramRunning);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunning));
    errorCallback->waitMessage(); // SubFlow_0 throws fatal error
    errorCallback->respond();
    errorCallback->readyForNextMessage();
    
    cexOut = runCexCmd("reset_program");
    stateCallback->waitFor(StateCallbackFlag::ProgramResetDone);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramResetDone));
    // TODO regular version with no options hangs UT...from Xterm and Optool cex start works fine
    // so using '-nowait' for now
    stateCallback->clear();
    cexOut = runCexCmd("start", {"-nowait"});
    // need to wait for EOT due to using -nowait
    stateCallback->waitFor(StateCallbackFlag::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunDone));

    cexOut = runCexCmd("restart", {"-noop"});
    stateCallback->clear();
    cexOut = runCexCmd("restart");
    BOOST_TEST("" == cexOut);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramStarting));
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunDone));
    stateCallback->clear();
    cexOut = runCexCmd("restart", {"-nowait"});
    BOOST_TEST("" == cexOut);
    stateCallback->waitFor(StateCallbackFlag::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramStarting));
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunDone));


    ///////////////////////////////////////////////////////////////////////////
    // End of Lot/Wafer
    stateCallback->clear();
    cexOut = runCexCmd("set_end_of_wafer");
    stateCallback->waitFor(StateCallbackFlag::WaferEnd);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::WaferEnd));
    BOOST_TEST("CEX: end of wafer sent.\n" == cexOut);
    stateCallback->clear();
    cexOut = runCexCmd("set_end_of_lot");
    stateCallback->waitFor(StateCallbackFlag::LotEnd);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::LotEnd));
    BOOST_TEST("CEX: end of lot sent.\n" == cexOut);

    ///////////////////////////////////////////////////////////////////////////////////
    // get/set expressions
    string subFlow2_1_en = uxiManager.programSession().GetExpression("TestSubFlow2__1.Enable", ExpressionDisplayMode::Value);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "value"});
    BOOST_TEST(subFlow2_1_en + "\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "expression"}); // same thing
    BOOST_TEST(subFlow2_1_en + "\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "multi_value"}); // same thing
    BOOST_TEST(subFlow2_1_en + "\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "multi_range"}); // same thing
    BOOST_TEST(subFlow2_1_en + "\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "multi_range"}); // same thing
    BOOST_TEST(subFlow2_1_en + "\n" == cexOut);
    // Errors (no output, though)
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable"}); // no mode
    BOOST_TEST("" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "value", "expression"}); // >1 mode
    BOOST_TEST("" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "bad"}); // bad mode
    BOOST_TEST("CEX Error: Unknown display mode type.\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.MissingExpression", "value"}); // bad expr
    BOOST_TEST("" == cexOut);

    string subFlow3_1_en = uxiManager.programSession().GetExpression("TestSubFlow3__1.Enable", ExpressionDisplayMode::Value);
    cexOut = runCexCmd("get_exp", {"TestSubFlow3__1.Enable", "value"});
    BOOST_TEST(subFlow3_1_en + "\n" == cexOut);

    cexOut = runCexCmd("set_expr", {"TestSubFlow3__1.Enable", "FALSE"});
    BOOST_TEST("CEX: Expression 'TestSubFlow3__1.Enable' was set to the value of 'FALSE'.\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow3__1.Enable", "value"});
    BOOST_TEST("FALSE\n" == cexOut);
    cexOut = runCexCmd("set_expr", {}); // error
    cexOut = runCexCmd("set_exp", {"TestSubFlow2__1.Enable", "FALSE", "TestSubFlow3__1.Enable", "TRUE"});
    BOOST_TEST("CEX: Expression 'TestSubFlow2__1.Enable' was set to the value of 'FALSE'.\nCEX: Expression 'TestSubFlow3__1.Enable' was set to the value of 'TRUE'.\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "value"});
    BOOST_TEST("FALSE\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow3__1.Enable", "value"});
    BOOST_TEST("TRUE\n" == cexOut);
    cexOut = runCexCmd("set_exp", {"TestSubFlow2__1.Enable", "TRUE", "TestSubFlow3__1.Enable"}); // error
    BOOST_TEST("CEX: Expression 'TestSubFlow2__1.Enable' was set to the value of 'TRUE'.\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow2__1.Enable", "value"});
    BOOST_TEST("TRUE\n" == cexOut);
    cexOut = runCexCmd("get_exp", {"TestSubFlow3__1.Enable", "value"});
    BOOST_TEST("TRUE\n" == cexOut);

    /////////////////////////////////////////////////////////////////////////////////////////////////////
    // whole lotta datalog
    cexOut = runCexCmd("evx_dfilter");
    BOOST_TEST("CEX: Datalog is set to off.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"-n 11"});
    BOOST_TEST("CEX Error: Valid dlog indices are from 0-9.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"-n 1", "-m doesnotmatter"});
    BOOST_TEST("CEX Error: Cannot specify BOTH an existing method AND an index.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"on"});
    BOOST_TEST("CEX: Datalogging was turned on.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"error"}); // yes, have some
    cexOut = runCexCmd("evx_dfilter", {"-n 0"});
    BOOST_TEST("CEX: Datalog filter for index 0 is set to default.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"-m missing"});
    BOOST_TEST("CEX Error: The datalogging method missing is not active.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"-m UnisonDatalog:STDFV4"});
    BOOST_TEST("CEX: Datalog filter for method UnisonDatalog:STDFV4 is set to filter off.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"-n 0", "on"});
    BOOST_TEST("CEX: Datalog filter for index 0 was set to on.\n" == cexOut);
    cexOut = runCexCmd("evx_dfilter", {"-m UnisonDatalog:STDFV4", "on"});
    BOOST_TEST("CEX: Datalog filter for method UnisonDatalog:STDFV4 was set to on.\n" == cexOut);
    
    cexOut = runCexCmd("evx_dlog_after_failcount"); // error
    cexOut = runCexCmd("evx_dlog_after_failcount", {"q"}); // error
    cexOut = runCexCmd("evx_dlog_after_failcount", {"2"});
    BOOST_TEST("After Failcount is now set to 2.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_before_failcount", {"q"}); // error
    cexOut = runCexCmd("evx_dlog_before_failcount", {"3"});
    BOOST_TEST("Before Failcount is now set to 3.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_failcount", {"q"}); // error
    cexOut = runCexCmd("evx_dlog_failcount", {"4"});
    BOOST_TEST("Failcount is now set to 4.\n" == cexOut);
    
    cexOut = runCexCmd("evx_dlog_file_freq");
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"-n 11"});
    BOOST_TEST("CEX Error: Valid dlog indices are from 0-9.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"-n 1", "-m doesnotmatter"});
    BOOST_TEST("CEX Error: Must specify EITHER a valid method OR a dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"Lot", "SubLot"}); // error
    cexOut = runCexCmd("evx_dlog_file_freq", {"error"});
    BOOST_TEST("CEX Error: Frequency must be Lot, SubLot, Wafer, or Session.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"-n 0"});
    BOOST_TEST("CEX Error: Must include a valid file frequency (Lot,SubLot,Wafer,Session).\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"-m missing", "Lot"});
    BOOST_TEST("CEX Error: The datalogging method missing was not found.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"-m UnisonDatalog:STDFV4", "Lot"});
    BOOST_TEST("CEX: File Frequency for method UnisonDatalog:STDFV4 set to DlogFreq:Lot.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_file_freq", {"-n 0", "Session"});
    BOOST_TEST("CEX: File frequency for dlog0 set to DlogFreq:Session.\n" == cexOut);

    // next 3 lines error (no return val like some others return err via stdout)
    cexOut = runCexCmd("evx_dlog_file_destination");
    cexOut = runCexCmd("evx_dlog_file_destination", {"method"});
    cexOut = runCexCmd("evx_dlog_file_destination", {"missing", "${LTXHOME}/testers/${LTX_TESTER}/dlog/missing.txt"});
    cexOut = runCexCmd("evx_dlog_file_destination", {"UnisonDatalog:STDFV4", "${LTXHOME}/testers/${LTX_TESTER}/dlog/cextest.std"});
    BOOST_TEST("CEX: Added UnisonDatalog:STDFV4 dlog client to FileDestination[1]:\n  '${LTXHOME}/testers/${LTX_TESTER}/dlog/cextest.std'\n" == cexOut);

    // Check we actually get an STDF lot file
    cexOut = runCexCmd("set_start_of_lot", {"lot_file"});
    stateCallback->clear();
    cexOut = runCexCmd("start", {"-nowait"});
    // need to wait for EOT due to using -nowait
    stateCallback->waitFor(StateCallbackFlag::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunDone));
    cexOut = runCexCmd("set_end_of_lot");
    stateCallback->waitFor(StateCallbackFlag::LotEnd);
    stateCallback->waitFor(StateCallbackFlag::DatalogFileClosed);
    BOOST_TEST(stateCallback->getLastMessage(StateCallbackFlag::DatalogFileClosed).find("cextest.std\n") != string::npos);

    cexOut = runCexCmd("evx_dlog_clear_methods", {"10"});
    BOOST_TEST("CEX Error: valid dlog index is from 0 to 9.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_clear_methods", {"g"});
    BOOST_TEST("CEX Error: expect an positive integer number for dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_clear_methods", {"1"}); // clear STDF method
    BOOST_TEST("" == cexOut);
    stateCallback->clear();
    cexOut = runCexCmd("set_start_of_lot", {"lot_file"});
    cexOut = runCexCmd("start", {"-nowait"});
    // need to wait for EOT due to using -nowait
    stateCallback->waitFor(StateCallbackFlag::ProgramRunDone);
    cexOut = runCexCmd("set_end_of_lot");
    stateCallback->waitFor(StateCallbackFlag::LotEnd);
    BOOST_TEST(!stateCallback->haveFlag(StateCallbackFlag::DatalogFileOpened)); // we removed method, so effectively the dlog
    
    cexOut = runCexCmd("dlog_to_file");
    cexOut = runCexCmd("dlog_to_file", {"UnisonDatalog:STDFV4"});
    cexOut = runCexCmd("dlog_to_file", {"UnisonDatalog:STDFV4", "${LTXHOME}/testers/${LTX_TESTER}/dlog/dlog_to_file.std"});
    BOOST_TEST("CEX: File client ${LTXHOME}/testers/${LTX_TESTER}/dlog/dlog_to_file.std has been added.\n" == cexOut);
    // Check we actually get an STDF lot file
    cexOut = runCexCmd("set_start_of_lot", {"lot_file"});
    stateCallback->clear();
    cexOut = runCexCmd("start", {"-nowait"});
    // need to wait for EOT due to using -nowait
    stateCallback->waitFor(StateCallbackFlag::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunDone));
    cexOut = runCexCmd("set_end_of_lot");
    stateCallback->waitFor(StateCallbackFlag::LotEnd);
    stateCallback->waitFor(StateCallbackFlag::DatalogFileClosed);
    BOOST_TEST(stateCallback->getLastMessage(StateCallbackFlag::DatalogFileClosed).find("dlog_to_file.std\n") != string::npos);

    cexOut = runCexCmd("output_to_file");
    string testerPath = stgcore::CommUtils::TesterHost::getTesterPath(cexTester);
    cexOut = runCexCmd("output_to_file", {testerPath+"/dlog/output.txt", "badstream"});
    cexOut = runCexCmd("output_to_file", {testerPath+"/dlog/output.txt", "stderr stdout"});
    BOOST_TEST(cexOut.find("dlog/output.txt was added to the evxio routing table.\n") != string::npos);
    cexOut = runCexCmd("set_start_of_lot", {"lot_file"});

    string profilerPath = simpath+"/dlog/profiler";
    cexOut = runCexCmd("start_profiler");
    cexOut = runCexCmd("start_profiler", {"path", "path2"});
    cexOut = runCexCmd("start_profiler", {profilerPath});

    stateCallback->clear();
    cexOut = runCexCmd("start", {"-nowait"});
    // need to wait for EOT due to using -nowait
    stateCallback->waitFor(StateCallbackFlag::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramRunDone));
    cexOut = runCexCmd("close_output", {"-all_files"});
    BOOST_TEST(cexOut.find("dlog/output.txt was removed from the evxio routing table.\n") != string::npos);
    BOOST_TEST(cexOut.find("dlog/dlog_to_file.std_open was removed from the evxio routing table.\n") != string::npos);


    stateCallback->clear();
    cexOut = runCexCmd("evx_summary");
    BOOST_TEST("\nevx_summary status:\n    site     off\n    lot_type lot\n    partial  full on,  clear on\n    final    clear on\n\n" == cexOut);
    cexOut = runCexCmd("evx_summary", {"site"});
    cexOut = runCexCmd("evx_summary", {"site", "onf"});
    cexOut = runCexCmd("evx_summary", {"site", "on"});
    BOOST_TEST("CEX: evx_summary site option has been set to ON.\n" == cexOut);
    cexOut = runCexCmd("evx_summary", {"clearpartil"});
    stateCallback->clear();
    cexOut = runCexCmd("evx_summary", {"clearpartial"});
    BOOST_TEST("CEX: cleared partial summary.\n" == cexOut);
    stateCallback->waitFor(StateCallbackFlag::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::SummaryCompleted));
    stateCallback->clear();
    cexOut = runCexCmd("evx_summary", {"clearfinal"});
    BOOST_TEST("CEX: cleared final summary.\n" == cexOut);
    stateCallback->waitFor(StateCallbackFlag::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::SummaryCompleted));    
    cexOut = runCexCmd("evx_summary", {"details", "more"});
    cexOut = runCexCmd("evx_summary", {"details"});
    BOOST_TEST("" == cexOut); // no feedback
    stateCallback->waitFor(StateCallbackFlag::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::SummaryCompleted)); 
    cexOut = runCexCmd("evx_summary", {"partial", "clear on", "full off"});
    BOOST_TEST("CEX: evx_summary partial clear option has been set to ON.\nCEX: evx_summary partial full option has been set to OFF.\n" == cexOut); 
    cexOut = runCexCmd("evx_summary", {"final", "clear"});
    BOOST_TEST("CEX: evx_summary final clear option has been toggled to OFF.\n" == cexOut);
    cexOut = runCexCmd("evx_summary", {"final", "clear", "on"});
    BOOST_TEST("CEX: evx_summary final clear option has been set to ON.\n" == cexOut);
    stateCallback->clear();
    cexOut = runCexCmd("evx_summary", {"output"});
    BOOST_TEST("\nCEX: evx_summary output -- Partial/Lot/By Site\n\n" == cexOut);
    stateCallback->waitFor(StateCallbackFlag::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::SummaryCompleted)); 
    stateCallback->clear();
    cexOut = runCexCmd("evx_summary", {"output", "lot", "final"});
    BOOST_TEST("\nCEX: evx_summary output -- Final/Lot/By Site\n     Clearing results: Sublot, Lot\n     Reseting NextSerial to '1'.\n\n" == cexOut);
    stateCallback->waitFor(StateCallbackFlag::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::SummaryCompleted)); 
    stateCallback->clear();
    cexOut = runCexCmd("evx_summary", {"output", "lot"});
    BOOST_TEST("\nCEX: evx_summary output -- Final/Lot/By Site\n     Clearing results: Sublot, Lot\n     Reseting NextSerial to '1'.\n\n" == cexOut);
    stateCallback->waitFor(StateCallbackFlag::SummaryCompleted);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::SummaryCompleted)); 
    cexOut = runCexCmd("evx_summary", {"type"});
    BOOST_TEST("" == cexOut); // these give no feedback
    cexOut = runCexCmd("evx_summary", {"type", "ilqa"});
    BOOST_TEST("" == cexOut); // these give no feedback

    cexOut = runCexCmd("set_end_of_lot");
    stateCallback->waitFor(StateCallbackFlag::LotEnd);

    cexOut = runCexCmd("evx_dlog_sample_rate");
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"-n 11"});
    BOOST_TEST("CEX Error: Valid dlog indices are from 0-9.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"-n 1", "-m doesnotmatter"});
    BOOST_TEST("CEX Error: Must specify EITHER a valid method OR a dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"10", "5"}); // error
    cexOut = runCexCmd("evx_dlog_sample_rate", {"10"});
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"-n 0"});
    BOOST_TEST("CEX Error: Must include the rate (a positive integer value).\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"-m missing", "10"});
    BOOST_TEST("CEX Error: The datalogging method missing was not found.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"-m UnisonDatalog:STDFV4", "10"});
    BOOST_TEST("Sample rate for method UnisonDatalog:STDFV4 set to 10.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_sample_rate", {"-n 0", "5"});
    BOOST_TEST("Sample rate for dlog0 set to 5.\n" == cexOut);

    cexOut = runCexCmd("evx_dlog_testID");
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-n 11"});
    BOOST_TEST("CEX Error: Valid dlog indices are from 0-9.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-n 1", "-m doesnotmatter"});
    BOOST_TEST("CEX Error: Must specify EITHER a valid method OR a dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"10000", "5000"}); // error
    cexOut = runCexCmd("evx_dlog_testID", {"p"});
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-n 0"});
    BOOST_TEST("CEX Error: Must include the testID string or 'clear' to clear.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-m missing", "10000"});
    BOOST_TEST("CEX Error: The datalogging method missing was not found.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-m UnisonDatalog:STDFV4", "10000"});
    BOOST_TEST("TestID string for method UnisonDatalog:STDFV4 set to '10000'.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-m UnisonDatalog:STDFV4", "clear"});
    BOOST_TEST("TestID string for method UnisonDatalog:STDFV4 has been cleared.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-n 0", "5000,6000"});
    BOOST_TEST("TestID string for dlog0 set to '5000,6000'.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_testID", {"-n 0", "clear"});
    BOOST_TEST("TestID string for dlog0 has been cleared.\n" == cexOut);

    cexOut = runCexCmd("evx_dlog_type");
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"-n 11"});
    BOOST_TEST("CEX Error: Valid dlog indices are from 0-9.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"-n 1", "-m doesnotmatter"});
    BOOST_TEST("CEX Error: Must specify either a valid method OR a dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"ILQA", "Production"}); // error
    cexOut = runCexCmd("evx_dlog_type", {"ILQA"});
    BOOST_TEST("CEX Error: Must specify either a valid method or dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"-n 0"});
    BOOST_TEST("CEX Error: Must include a valid type (Production,ILQA).\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"-m missing", "Production"});
    BOOST_TEST("CEX Error: The datalogging method missing was not found.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"-m UnisonDatalog:STDFV4", "Production"});
    BOOST_TEST("CEX: Type for method UnisonDatalog:STDFV4 set to Production.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_type", {"-n 0", "Production"});
    BOOST_TEST("CEX: Type for dlog0 set to Production.\n" == cexOut);

    cexOut = runCexCmd("evx_dlog_methods", {"blah"});
    BOOST_TEST("CEX Error: expect an positive integer number for dlog index.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_methods", {"-1"});
    BOOST_TEST("CEX Error: valid dlog index is from 0 to 9.\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_methods", {"0", "1"}); // too many args
    cexOut = runCexCmd("evx_dlog_methods", {"8"});
    BOOST_TEST("No evx datalog method associated with dlog 8\n" == cexOut);
    cexOut = runCexCmd("evx_dlog_methods", {"0"});
    BOOST_TEST("Evx datalog 0 method: UnisonDatalog:ASCII\n" == cexOut);

    //////////////////////////////////////////////////////////////
    cexOut = runCexCmd("qa_mode", {"100pct"});
    BOOST_TEST("CEX: QA mode is set to 100pct.\n" == cexOut);
    cexOut = runCexCmd("qa_mode", {"whatisthis"}); // an error
    cexOut = runCexCmd("qa_mode", {"off"});
    BOOST_TEST("CEX: QA mode is set to off.\n" == cexOut);
    cexOut = runCexCmd("qa_retest_count");
    cexOut = runCexCmd("qa_retest_count", {"whatisthis"}); // an error
    cexOut = runCexCmd("qa_retest_count", {"-1"});
    cexOut = runCexCmd("qa_retest_count", {"2"});
    BOOST_TEST("CEX: QA RetestCount. is set to 2.\n" == cexOut);

    cexOut = runCexCmd("sampling");
    cexOut = runCexCmd("sampling", {"on"});
    BOOST_TEST("CEX: Sampling Enable is set to on.\n" == cexOut);
    cexOut = runCexCmd("sampling", {"on", "-tnum"});
    BOOST_TEST("CEX Error: Must specify a valid test number with '-tnum'.\n" == cexOut);
    cexOut = runCexCmd("sampling", {"on", "-tnum 1000", "-start_after"});
    BOOST_TEST("CEX Error: Must specify a valid integer with '-start_after'.\n" == cexOut);
    cexOut = runCexCmd("sampling", {"on", "-tnum 1000", "-start_after 2", "-interval"});
    BOOST_TEST("CEX Error: Must specify a valid integer with '-interval'.\n" == cexOut);
    cexOut = runCexCmd("sampling", {"on", "-tnum 1000", "-start_after 2", "-interval 3"});
    BOOST_TEST("CEX: Sampling Enable is set to on.\n" == cexOut);
    BOOST_TEST(3 == uxiManager.production().GetSamplingInterval(1000));
    BOOST_TEST(2 == uxiManager.production().GetSamplingStartAfter(1000));
    BOOST_TEST(true == uxiManager.production().IsTestSamplingEnabled(1000));
    BOOST_TEST(true == uxiManager.production().IsSamplingEnabled());

    cexOut = runCexCmd("skipping");
    cexOut = runCexCmd("skipping", {"-tnum 10", "on"}); // error out of order
    cexOut = runCexCmd("skipping", {"on"});
    BOOST_TEST("CEX: Skipping Enable is set to on.\n" == cexOut);
    cexOut = runCexCmd("skipping", {"on", "-tnum"});
    BOOST_TEST("CEX Error: Must specify a valid test number with '-tnum'.\n" == cexOut);
    cexOut = runCexCmd("skipping", {"on", "-tnum 1000"});
    BOOST_TEST("CEX: Skipping Enable is set to on.\n" == cexOut);
    cexOut = runCexCmd("skipping", {"off"});
    BOOST_TEST("CEX: Skipping Enable is set to off.\n" == cexOut);


    // stop session (can't test abort load version)
    cexOut = runCexCmd("stop_session");
    BOOST_TEST("CEX: Program SimpleTestProg is unloading. This may take a few moments....\nCEX: Unloaded program SimpleTestProg.\n" == cexOut);
    cexOut = runCexCmd("stop_session");
    BOOST_TEST("" == cexOut); // error though

    // NOTE: If you reload program after the stream stupidity below, you'll get an Advisory Error 
    // about DataViewerDefault already existing due to something in the UT mucking with something
    cexOut = runCexCmd("load", {"SimpleTest.una"});


    cexOut = runCexCmd("get_stream");
    cexOut = runCexCmd("get_stream", {"a", "b"});
    cexOut = runCexCmd("get_stream", {"nostream"});
    BOOST_TEST("CEX Error: Client nostream was not found.\n" == cexOut);
    cexOut = runCexCmd("get_stream", {"DataViewerDefault"});
    string expStr = "\nList of streams for the client DataViewerDefault.\n"
"-------------------------------------------------------\n"
"Test Method stdin\n"
"Test Method stdout\n"
"Test Method stderr\n"
"Boot-up messages\n"
"Summary\n"
"WaferMap\n"
"Characterization\n"
"NULL\n"
"Hardware Tool\n"
"NULL\n"
"User dlog 0\n"
"User dlog 1\n\n";
    BOOST_TEST(expStr == cexOut);
    cexOut = runCexCmd("add_stream");
    cexOut = runCexCmd("add_stream", {"DataViewerDefault"});
    cexOut = runCexCmd("add_stream", {"DataViewerDefault", "dluserx"});
    BOOST_TEST("CEX: Stream dluserx is not a valid type.\n" == cexOut);
    cexOut = runCexCmd("add_stream", {"DataViewDefault", "dluser3"});
    BOOST_TEST("CEX Error: Client DataViewDefault is nonexistent.\n" == cexOut);
    cexOut = runCexCmd("add_stream", {"DataViewerDefault", "dluser3"});
    BOOST_TEST("CEX: Stream dluser3 was added to the client DataViewerDefault.\n" == cexOut);
    cexOut = runCexCmd("get_stream", {"DataViewerDefault"});
    expStr.erase(expStr.length()-1); // erase last \n
    expStr += "User dlog 3\n\n";
    BOOST_TEST(expStr == cexOut);

    cexOut = runCexCmd("del_stream");
    cexOut = runCexCmd("del_stream", {"DataViewerDefault"});
    cexOut = runCexCmd("del_stream", {"DataViewerDefault", "dluserx"});
    cexOut = runCexCmd("del_stream", {"DataViewDefault", "dluser3"});
    BOOST_TEST("CEX Error: Client DataViewDefault is nonexistent.\n" == cexOut);
    cexOut = runCexCmd("del_stream", {"DataViewerDefault", "dluser1"});
    BOOST_TEST("CEX: Stream dluser1 was removed from the client DataViewerDefault.\n" == cexOut);
    cexOut = runCexCmd("get_stream", {"DataViewerDefault"});
    expStr.erase(expStr.find("User dlog 1\n"), 12);
    BOOST_TEST(expStr == cexOut);
    
    cexOut = runCexCmd("set_stream");
    cexOut = runCexCmd("set_stream", {"DataViewDefault"});
    BOOST_TEST("CEX Error: Client DataViewDefault was not found.\n" == cexOut);
    cexOut = runCexCmd("set_stream", {"DataViewerDefault", "stdout stdin stdstd"});
    cexOut = runCexCmd("set_stream", {"DataViewerDefault", "stdout stdin stderr"});
    BOOST_TEST("CEX: Client DataViewerDefault was updated with the new stream list.\n" == cexOut);
    expStr.erase(expStr.find("Boot")); // Erase all after the Std stuff (starts @ Boot)
    expStr += "\n";
    cexOut = runCexCmd("get_stream", {"DataViewerDefault"});
    BOOST_TEST(expStr == cexOut);
    cexOut = runCexCmd("set_stream", {"DataViewerDefault"});
    BOOST_TEST("CEX: Client DataViewerDefault was updated with the new stream list.\n" == cexOut);
    cexOut = runCexCmd("get_stream", {"DataViewerDefault"});
    BOOST_TEST("\nList of streams for the client DataViewerDefault.\n-------------------------------------------------------\nThere are currently no streams directed at client DataViewerDefault.\n\n" == cexOut);

    cexOut = runCexCmd("trace");
    BOOST_TEST("CEX: The trace is currently set to Off.\n" == cexOut);
    cexOut = runCexCmd("trace", {"a", "b"});
    cexOut = runCexCmd("trace", {"fil"});
    cexOut = runCexCmd("trace", {"fail"});
    BOOST_TEST("CEX: The trace was changed to fail.\n" == cexOut);
    cexOut = runCexCmd("trace");
    BOOST_TEST("CEX: The trace is currently set to Fail.\n" == cexOut);

    // clean any stale files from previous execs
    system("rm -f *.bak.*");
    system("rm -f SimpleSavedAs*");

    cexOut = runCexCmd("save_as");
    cexOut = runCexCmd("save_as", {"a.una", "b.una"});

    stateCallback->clear();
    string unaPath = "SimpleSavedAs.una";
    cexOut = runCexCmd("save_as", {unaPath});
    BOOST_TEST(cexOut.find("CEX: Program was saved as") != string::npos);
    stateCallback->waitFor(StateCallbackFlag::ProgramSaved);

    // cexOut = runCexCmd("save");
    // BOOST_TEST("CEX: Program save complete.\n" == cexOut);
    // stateCallback->waitFor(StateCallbackFlag::ProgramSaved);
    // string bakPath = "SimpleTest.una.bak.01";
    // bool bakExists = bfs::exists(bakPath);
    // BOOST_TEST(bakExists);

    cexOut = runCexCmd("overlay");
    cexOut = runCexCmd("overlay", {"a", "b"});
    cexOut = runCexCmd("overlay", {"Binmap.uno", "-badopt"});
    stateCallback->clear();
    cexOut = runCexCmd("overlay", {"Binmap.uno", "-compile", "-no_external_ref"});
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramOverlayContinuing));
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramReady));
    BOOST_TEST(cexOut.find("Binmap.uno was successfully overlayed.\n") != string::npos);
    cexOut = runCexCmd("list_maps");
    BOOST_CHECK_MESSAGE(cexOut.find("SimpleBinMap") != std::string::npos, "post overlay check SimpleBinMap");
    BOOST_CHECK_MESSAGE(cexOut.find("AlternateBinMap") != std::string::npos, "post overlay check AlternateBinMap");
    BOOST_CHECK_MESSAGE(cexOut.find("OverlayBinMap") != std::string::npos, "post overlay check OverlayBinMap");


    cexOut = runCexCmd("unload", {"-nowait", "-dontsave"});
    BOOST_TEST(cexOut.find("Program SimpleTestProg is unloading") != string::npos);  
    stateCallback->waitFor(StateCallbackFlag::ProgramUnloaded);
    BOOST_TEST(stateCallback->haveFlag(StateCallbackFlag::ProgramUnloaded));


    bool unaExists = bfs::exists(unaPath);
    BOOST_TEST(unaExists);

    // check for the profiler files
    std::map<string, bool> profilerFilesOfInterest = {
        {"AutoProfilerSummary.csv", false},
        {"Simple_Tests1.time.csv",  false},
        {"Simple_Tests1.name.csv",  false}, 
        {"Simple_Tests1.wfc",       false},
        {"Simple_Tests1.call.csv",  false}
    };

    bfs::recursive_directory_iterator rdi(profilerPath);
    while (rdi != bfs::recursive_directory_iterator {})
    {
        if (rdi->is_regular_file())
        {
            string filename = rdi->path().filename().string();
            if (profilerFilesOfInterest.find(filename) != profilerFilesOfInterest.end())
                profilerFilesOfInterest[filename] = true;
        }
        ++rdi;
    }

    for (auto &pf: profilerFilesOfInterest)
        BOOST_CHECK_MESSAGE(pf.second, string("found profiler file ") + pf.first);


    cexOut = runCexCmd("unload");
    uxiManager.testerHost().Kill("");
}
