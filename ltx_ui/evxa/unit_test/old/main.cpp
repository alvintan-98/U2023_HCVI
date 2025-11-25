#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE DatalogTest

#include <boost/test/unit_test.hpp>
#include "uxi/Uxi.h"
#include "Simulator.h"
#include "algorithm"
#include "unistd.h"
#include <fcntl.h>
#include <iostream>
#include <limits>
#include "uxi/UxiInternal.h"
#include "uxi/UxiIf.h"
#include "uxi/TesterHost.h"
#include <fstream>
#include <stdlib.h>
#include "globals.h"
#include "StateCallback.h"

BOOST_AUTO_TEST_SUITE(DatalogTest)

using namespace std;
using namespace LTXC;

static const int   DL_EXP_COL  = 0;
static const int   DL_IMM_COL  = 1;
static const int   DL_BUFF_COL = 2;
static const string releaseName = getenv("TARGET_NAME");
static const string archName    = getenv("ARCH_NAME");

Simulator* simulator;

std::string exec(const std::string cmd) 
{
    std::array<char, 128> buffer;
    std::string result;
    std::shared_ptr<FILE> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe) throw std::runtime_error("popen() failed!");
    while (!feof(pipe.get())) {
        if (fgets(buffer.data(), 128, pipe.get()) != nullptr)
            result += buffer.data();
    }
    return result;
}

//Use uni to setup sim, utlrt, and load the program.
bool setup(Uii::TesterHost &tester, StateCallback *stateCallback)
{
    Uipc::LocalServer callbackServer;

    std::cout << "Setup started" << std::endl;
    std::cout << "Making sim" << std::endl;
    simulator = new Simulator(tester, releaseName);
    std::string testerName = simulator->getName();
    std::cout << "Sim name: " << testerName << std::endl;
    std::cout << "Start utlrt" << std::endl;
    tester.Restart(releaseName, testerName, "", "/dev/null");
    tester.Connect(simulator->getName(), 60);

    Uipc::RemoteServer   testerServer(tester.LookupService("UtlTesterServer"));
    Uxi::StatePublisher  statePublisher(testerServer, "StatePublisher");

    callbackServer.serve(stateCallback);
    statePublisher.Subscribe(*stateCallback);

    Uxi::TesterSession testerSession(testerServer, "TesterSession");
     while (!testerSession.IsReady())
        sleep(1);

    stateCallback->clear();
    testerSession.LoadProgram(std::string("/opt/ltx/releases/" + releaseName + "/common/test_programs/BinChecker/Program/BinChecker.una"), vector<string>());

    stateCallback->waitFor(&StateCallback::isProgramLoading);
    stateCallback->waitFor(&StateCallback::isProgramLoadContinuing);
    stateCallback->waitFor(&StateCallback::isProgramLoaded);

    std::cout << "Make connection" << std::endl;
    testerConnection = new TesterConnection(testerName.c_str());
    while (testerConnection->getStatus() != EVXA::OK)
    {
        delete testerConnection;
        sleep(1);
        std::cout << "Try again to make connection" << std::endl;
        testerConnection = new TesterConnection(testerName.c_str());
    }

    std::cout << "Make test head connection" << std::endl;
    testheadConnection = new TestheadConnection(*testerConnection, 1);
    if (testheadConnection->getStatus() != EVXA::OK)
    {
        delete testheadConnection;
        sleep(1);
        std::cout << "Try again to make test head connection" << std::endl;
        testheadConnection = new TestheadConnection(*testerConnection, 1);
    }

    while (!testheadConnection->isTesterReady())
        sleep(1);
 
    std::cout << "Get programControl" << std::endl;
    programControl = new ProgramControl(*testheadConnection);
    if (programControl->getStatus() != EVXA::OK)
        return false;

    std::cout << "Checking program load status" << std::endl;
    BOOST_REQUIRE(programControl->isProgramLoaded());

    std::cout << "Setup completed" << std::endl;
    return true;
 }   

void evxaDatalogTesting(const std::string &type, int numOfAttributes = 0)
{
    std::cout << "Running evxa's " << type << std::endl;
    int num = 0;
    //Clear out the datalog
    BOOST_CHECK(programControl->setDatalogString(num, DL_BUFF_COL, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogString(num, DL_IMM_COL, NULL) == EVXA::OK);
    //BOOST_CHECK(programControl->setDatalogString(num, DL_EXP_COL, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setSampleFreqForStream(num, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setTestIdForStream(num, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogFileFreq(num, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogFileDestination(num, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogType(num, "Production") == EVXA::OK);

    //Check that the datalog was cleared
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_BUFF_COL , 0)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_IMM_COL , 0)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogType(num)?:"") == "Production");
    BOOST_CHECK(std::string(programControl->getSampleFreqForStream(num)?:"") == "1");
    BOOST_CHECK(std::string(programControl->getTestIdForStream(num, 1)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogFileFreq(num,EVX_SHOW_VALUE)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogFileDestination(num, 0)?:"") == "#");
    BOOST_CHECK(programControl->getNumDatalogAttributes(num) == 0);    

    //Setup datalog
    BOOST_CHECK(programControl->setDatalogString(num, DL_BUFF_COL, type.c_str()) == EVXA::OK);
    BOOST_CHECK(programControl->setSampleFreqForStream(num, "2") == EVXA::OK);
    BOOST_CHECK(programControl->setTestIdForStream(num, "0") == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogFileFreq(num, "DlogFreq:Wafer") == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogFileDestination(num, "/tmp/file.txt") == EVXA::OK);

    //Checking for the correct the selected datalog has the excpeted number of attributes
    BOOST_CHECK(programControl->getNumDatalogAttributes(num) == numOfAttributes);
    for(int i = 0; i < numOfAttributes; ++i)
    {
        //Make sure they are not empty
        BOOST_CHECK(!std::string(programControl->getDlogAttributeString(num, i)).empty());
        //Test that they can be toggled between enabled and disabled
        programControl->setDlogAttribute(num, i, true);
        BOOST_CHECK(std::string(programControl->getDlogAttributeString(num, i)).find(":Enabled") != std::string::npos);
        programControl->setDlogAttribute(num, i, false);
        BOOST_CHECK(std::string(programControl->getDlogAttributeString(num, i)).find(":Disabled") != std::string::npos);
    }

    //Check datalog
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_BUFF_COL , 0)?:"") == type);
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_IMM_COL , 0)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogType(num)?:"") == "Production");
    BOOST_CHECK(std::string(programControl->getSampleFreqForStream(num)?:"") == "2");
    BOOST_CHECK(std::string(programControl->getTestIdForStream(num, EVX_SHOW_VALUE)?:"") == "0");
    BOOST_CHECK(std::string(programControl->getDatalogFileFreq(num,EVX_SHOW_VALUE)?:"") == "DlogFreq:Wafer");
    BOOST_CHECK(std::string(programControl->getDatalogFileDestination(num, EVX_SHOW_VALUE)?:"") == "/tmp/file.txt");

    //Test other values
    BOOST_CHECK(programControl->setDatalogFileFreq(num, "DlogFreq:Session") == EVXA::OK);
    BOOST_CHECK(std::string(programControl->getDatalogFileFreq(num,EVX_SHOW_VALUE)?:"") == "DlogFreq:Session");
    BOOST_CHECK(programControl->setDatalogFileFreq(num, "DlogFreq:SubLot") == EVXA::OK);
    BOOST_CHECK(std::string(programControl->getDatalogFileFreq(num,EVX_SHOW_VALUE)?:"") == "DlogFreq:SubLot");
    BOOST_CHECK(programControl->setDatalogFileFreq(num, "DlogFreq:Lot") == EVXA::OK);
    BOOST_CHECK(std::string(programControl->getDatalogFileFreq(num,EVX_SHOW_VALUE)?:"") == "DlogFreq:Lot");

    BOOST_CHECK(programControl->setDatalogType(num, "ILQA") == EVXA::OK);
    BOOST_CHECK(std::string(programControl->getDatalogType(num)?:"").find("QA") != std::string::npos);

    BOOST_CHECK(programControl->setDatalogString(num, DL_BUFF_COL, NULL) == EVXA::OK);
    BOOST_CHECK(programControl->setDatalogString(num, DL_IMM_COL, type.c_str()) == EVXA::OK);
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_BUFF_COL , 0)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_IMM_COL , 0)?:"") == type);

    BOOST_CHECK(programControl->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE") == EVXA::OK);
    std::cout << "Done with evxa's  " << type << std::endl;
}

void cexDatalogTesting(const std::string &type, int num = 0)
{
    std::cout << "Running cex's " << type << std::endl;
    //cex executable
    static const std::string cex = "/opt/ltx/releases/" + releaseName + "/" + archName + "/com/cex ";

    //Clears all datalogs
    exec((cex + "-c evx_dlog_clear_methods").c_str());

    //Make sure datalog was cleared
    std::string cmdDlogMethods = cex + "-c evx_dlog_methods " + std::to_string(num);
    BOOST_CHECK(exec(cmdDlogMethods.c_str()).find("No evx datalog method associated with dlog") != std::string::npos);
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_BUFF_COL , 0)?:"").empty());
    BOOST_CHECK(std::string(programControl->getDatalogString(num, DL_IMM_COL  , 0)?:"").empty());
    BOOST_CHECK(programControl->getNumDatalogAttributes(num) == 0);

    std::string cmd = cex +"-c evx_dlog_file_destination "+ type + " /tmp/"+type+"test.txt";
    BOOST_CHECK(exec(cmd.c_str()).find("Added "+type+" dlog client to FileDestination") != std::string::npos);
    BOOST_CHECK(std::string(programControl->getDatalogFileDestination(num, 1)?:"") == "/tmp/"+type+"test.txt");

    //Test type
    cmd = cex + "-c evx_dlog_type -n "+std::to_string(num)+" ILQA";
    BOOST_CHECK(exec(cmd.c_str()).find("set to Inline QA") != std::string::npos);
    BOOST_CHECK(std::string(programControl->getDatalogType(num)?:"").find("QA") != std::string::npos);

    cmd = cex + "-c evx_dlog_type -n "+std::to_string(num)+" Production";
    BOOST_CHECK(exec(cmd.c_str()).find("Production") != std::string::npos);
    BOOST_CHECK(std::string(programControl->getDatalogType(num)?:"").find("Production") != std::string::npos);

    //Test file freq
    cmd = cex + "-c evx_dlog_file_freq -n "+std::to_string(num)+" Wafer";
    BOOST_CHECK(exec(cmd.c_str()).find("Wafer") != std::string::npos);

    cmd = cex + "-c evx_dlog_file_freq -n "+std::to_string(num)+" Session";
    BOOST_CHECK(exec(cmd.c_str()).find("Session") != std::string::npos);

    cmd = cex + "-c evx_dlog_file_freq -n "+std::to_string(num)+" SubLot";
    BOOST_CHECK(exec(cmd.c_str()).find("SubLot") != std::string::npos);

    cmd = cex + "-c evx_dlog_file_freq -n "+std::to_string(num)+" Lot";
    BOOST_CHECK(exec(cmd.c_str()).find(":Lot") != std::string::npos);

    //Test sample rate
    cmd = cex + "-c evx_dlog_sample_rate -n "+std::to_string(num)+" 2";
    BOOST_CHECK(exec(cmd.c_str()).find("set to 2") != std::string::npos);

    cmd = cex + "-c evx_dlog_sample_rate -n "+std::to_string(num)+" 1";
    BOOST_CHECK(exec(cmd.c_str()).find("set to 1") != std::string::npos);
    
    //Test testID
    cmd = cex + "-c evx_dlog_testID -n "+std::to_string(num)+" 2";
    BOOST_CHECK(exec(cmd.c_str()).find("2") != std::string::npos);
    BOOST_CHECK(std::string(programControl->getTestIdForStream(0,1)) == "2");

    cmd = cex + "-c evx_dlog_testID -n "+std::to_string(num)+" 1";
    BOOST_CHECK(exec(cmd.c_str()).find("1") != std::string::npos);
    BOOST_CHECK(std::string(programControl->getTestIdForStream(0,1)) == "1");
    
    BOOST_CHECK(exec(cmdDlogMethods.c_str()).find(type) != std::string::npos);
    std::cout << "Done with cex's  " << type << std::endl;
}

void cleanUp(Uii::TesterHost &tester, StateCallback *stateCallback)
{
    std::cout << "Cleanup started" << std::endl;
    Uipc::RemoteServer programServer(tester.LookupService("UtlProgramServer"));
    Uxi::ProgramSession programSession(programServer, "ProgramSession");
    tester.Kill(releaseName, simulator->getName(), "", "/dev/null", true);
    delete simulator;
    std::cout << "Cleanup completed" << std::endl;
}

BOOST_AUTO_TEST_CASE(Test)
{
    int error = 0;
    try
    {
        Uipc::LocalServer callbackServer;
        StateCallback *stateCallback = new StateCallback;
        Uipc::RemoteServer launcherServer(Uxi::StartUtlLauncher("", "", ""));
        Uii::TesterHost tester(launcherServer, "TesterHost");

        BOOST_REQUIRE(setup(tester, stateCallback));

        BOOST_CHECK(programControl->getNumDatalogs() == 10);
        BOOST_REQUIRE(programControl->getNumDatalogFormats() == 4);
        BOOST_CHECK(std::string(programControl->getDatalogFormat(0)) == "UnisonDatalog:ASCII");
        BOOST_CHECK(std::string(programControl->getDatalogFormat(1)) == "UnisonDatalog:STDFV4");
        BOOST_CHECK(std::string(programControl->getDatalogFormat(2)) == "UnisonRITdb:File");
        BOOST_CHECK(std::string(programControl->getDatalogFormat(3)) == "UnisonRITdb:Stream");
        
        BOOST_CHECK(programControl->getDefaultDatalog() == 0);
        BOOST_CHECK(programControl->setDefaultDatalog(2, 2) == EVXA::OK);
        BOOST_CHECK(programControl->getDefaultDatalog() == 2);
        
        evxaDatalogTesting("UnisonDatalog:ASCII", 12);
        evxaDatalogTesting("UnisonDatalog:STDFV4", 12);
        evxaDatalogTesting("UnisonRITdb:File", 3);
        evxaDatalogTesting("UnisonRITdb:Stream", 3);

        cexDatalogTesting("UnisonDatalog:ASCII");
        cexDatalogTesting("UnisonDatalog:STDFV4");
        cexDatalogTesting("UnisonRITdb:File");
        cexDatalogTesting("UnisonRITdb:Stream");

        cleanUp(tester, stateCallback);
    }
    catch (exception &exp)
    {
        ++error;
        cerr << "Error: exception: " << exp.what() << endl;
    }
    BOOST_REQUIRE(error == 0);
}

BOOST_AUTO_TEST_SUITE_END()
