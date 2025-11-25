#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include "cosmlib/file/FileUtil.h"
#include "Fixtures.h"
#include <iostream>

using namespace std;
std::string programName = "SimpleTestProg";

void beforeLoadTest()
{
    BOOST_TEST(StartUnisonFixture::Program->isProgramLoaded() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isCadenceLoaded() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isEnvisionLoaded() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isTesterLoaded() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isLedRunning() == 0);
}

void loadProgramTest(const std::string& programPath, const std::string& tpraFile)
{
    BOOST_REQUIRE(StartUnisonFixture::cxnPtr->isTesterReady());
    cout << "loading program " << programPath << endl
         << flush;
    static const char* args[10] = {"-noGUI", "-noErrorTool", NULL};
    if (!tpraFile.empty())
    {
        args[2] = "-tpra";
        args[3] = tpraFile.c_str();
        args[4] = NULL;
    }
    StartUnisonFixture::stateNotification->clear();
    BOOST_REQUIRE(StartUnisonFixture::Program->load(programPath.c_str(), EVXA::NO_WAIT, EVXA::NO_DISPLAY, args) == EVXA::OK);
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_LOADING, 30000));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_LOAD_CONT));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_LOADED, 60000));

    int  timeout        = 60;
    bool program_loaded = false;
    while (--timeout && !program_loaded)
    {
        StartUnisonFixture::Program->clearStatus();
        program_loaded = StartUnisonFixture::Program->isProgramLoadDone();
        sleep(1);
    }
    BOOST_TEST(StartUnisonFixture::checkStatus());
    BOOST_REQUIRE(program_loaded);
    cout << "program loaded successfully" << endl;


    // Reconnect TesterConnection
    StartUnisonFixture::cxnPtr->reconnect(20, 5);
    BOOST_TEST(StartUnisonFixture::Program->isProgramLoaded());
    BOOST_TEST(StartUnisonFixture::Program->isProgramLoadDone());
    BOOST_TEST(StartUnisonFixture::checkStatus());

    std::string ProgramPath = StartUnisonFixture::Program->getProgramPath() ?: "<NULL>";
    BOOST_TEST(ProgramPath == StartUnisonFixture::unitTestProgramPath);
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setProgramPath(StartUnisonFixture::unitTestProgramPath.c_str())));

    // Note: abortLoad is too unstable for nightly testing
    //     EVXAStatus abortLoad(WAIT_MODE waitMode = EVXA::NO_WAIT, int waitTime = 0);
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus());
}

void unloadProgramTest()
{
    StartUnisonFixture::Program->clearStatus();
    // Some misc stuff before we unload

    // This takes too long to test and popping up a tool is problematic for unit test
    // stability
    // BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->startTool(EVX_break)));
    // BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->RemoveEngrTools(EVXA::WAIT)));

    StartUnisonFixture::stateNotification->clear();
    boolean dontSave = TRUE;
    BOOST_TEST(StartUnisonFixture::Program->unload(EVXA::NO_WAIT, 0, dontSave) == EVXA::OK);
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_UNLOADING));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_UNLOADED, 20000));

    bool program_unloaded = false;
    int  timeout          = 60;
    while (--timeout && !program_unloaded)
    {
        program_unloaded = !StartUnisonFixture::Program->isProgramLoaded();
        sleep(1);
    }
    BOOST_REQUIRE(program_unloaded == true);
    cout << "program unloaded successfully" << endl;
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus());
}

void programControlTest()
{
    StartUnisonFixture::Program->clearStatus();
    BOOST_TEST(StartUnisonFixture::Program->isProgramLoaded() == 1);
    BOOST_TEST(StartUnisonFixture::Program->isCadenceLoaded() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isEnvisionLoaded() == 1);
    BOOST_TEST(StartUnisonFixture::Program->isTesterLoaded() == 1);
    BOOST_TEST(StartUnisonFixture::Program->isProgramRunning() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isLedRunning() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isGemRunning() == 0);
    BOOST_TEST(StartUnisonFixture::Program->getGemControlMode() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isEnvisionProgramChanged() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isCadenceProgramChanged() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isSessionTypeCadence() == 0);
    BOOST_TEST(StartUnisonFixture::Program->isSessionTypeUnison() == 1);
    BOOST_TEST(StartUnisonFixture::Program->getProtectedProgram() == 0);
    ostringstream expectUserInfo;
    expectUserInfo << "Program Name:	" << programName << endl;
    expectUserInfo << "Program Path:	" << StartUnisonFixture::unitTestProgramPath << endl;
    expectUserInfo << "Time Started:	" << StartUnisonFixture::Program->getStartTime() << endl;
    expectUserInfo << "Username:	" << (getenv("USER") ?: "") << endl;
    expectUserInfo << "Display:	" << (getenv("DISPLAY") ?: "") << endl;
    std::string UserInfo = StartUnisonFixture::Program->getUserInfo() ?: "<NULL>";
    // The following test does not work in a build environment.
    // BOOST_TEST(UserInfo == expectUserInfo.str());
    std::string ProgramName = StartUnisonFixture::Program->getProgramName() ?: "<NULL>";
    BOOST_TEST(ProgramName == programName);
    char newProgramName[80];
    // TODO: Seems to be bugged, returns an error
    // sprintf (newProgramName, "%s", "NewProgramName");
    // BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setProgramName(newProgramName)));
    // BOOST_TEST(StartUnisonFixture::Program->getProgramName() == "NewProgramName");

    std::string UserName = StartUnisonFixture::Program->getUserName() ?: "<NULL>";
    // The following test does not work in a build environment
    // BOOST_TEST(UserName == string(getenv("USER") ?: ""));
    // BUG: This returns a value from utlmon that's never set.
    std::string UserId = StartUnisonFixture::Program->getUserId() ?: "<NULL>";
    BOOST_TEST(UserId == string("0"));
    const char* startTimeChar = StartUnisonFixture::Program->getStartTime();
    double      startTime     = startTimeChar ? atol(startTimeChar) : -1;
    BOOST_TEST(startTime > 0);
    std::string Display = StartUnisonFixture::Program->getDisplay() ?: "";
    BOOST_TEST(Display == (getenv("DISPLAY") ?: ""));

    BOOST_TEST(StartUnisonFixture::Program->getSessionConfig() == EVX_UNISON_SESSION_TYPE);
    //     EVXAStatus setFailLimitOpVar(const char *failLimit = "128");
    // BOOST_TEST(StartUnisonFixture::Program->getFailLimitOpVar() == string("128"));
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setFailLimitOpVar("127")));
    //     const char *getFailLimitOpVar();
    std::string FailLimitOpVar = StartUnisonFixture::Program->getFailLimitOpVar() ?: "<NULL>";
    BOOST_TEST(FailLimitOpVar == "127");
    //     EVXAStatus setMaxLineOpVar(const char *maxLine = "128");
    // BOOST_TEST(StartUnisonFixture::Program->getMaxLineOpVar() == string("128"));
    //     const char *getMaxLineOpVar();
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setMaxLineOpVar("127")));
    std::string MaxLineOpVar = StartUnisonFixture::Program->getMaxLineOpVar() ?: "<NULL>";
    BOOST_TEST(MaxLineOpVar == "127");

    //     int getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type);
    BOOST_TEST(StartUnisonFixture::Program->getNumActiveObjects(EVX_ActiveFlow) == 1);
    //     const char *returnActiveObjects(EVX_ACTIVEOBJECT_TYPE type, int activeObject);
    std::string ActiveObjects = StartUnisonFixture::Program->returnActiveObjects(EVX_ActiveFlow, 0) ?: "<NULL>";
    BOOST_TEST(ActiveObjects == "Flow1", ActiveObjects);
    //     const char *getActiveObject(EVX_ACTIVEOBJECT_TYPE type);
    std::string ActiveObject = StartUnisonFixture::Program->getActiveObject(EVX_ActiveFlow) ?: "<NULL>";
    BOOST_TEST(ActiveObject == "Flow1", ActiveObject);
    //     EVXAStatus setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char *objectName);
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setActiveObject(EVX_ActiveFlow, "")));

    //     // Misc methods.
    BOOST_TEST(StartUnisonFixture::Program->getToolName(EVX_axis) == "axisTool");

    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setOperationMode(EVX_ENGINEERING_MODE)));
    StartUnisonFixture::Program->setWindowId(1234);
    BOOST_TEST(StartUnisonFixture::Program->getWindowId() == 1234);
    BOOST_TEST(StartUnisonFixture::StartUnisonFixture::checkStatus());
}

void programExecuteTest()
{
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->start()));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_START));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_RUNNING));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_READY));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::programRunDone, ""));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->restart()));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_START));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_RUNNING));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_READY));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::programRunDone, ""));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->executeFlow(EVOF_ON_START, EVXA::WAIT)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_RUNNING));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_READY));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::programChange, "Program Ready"));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->executeTestFlow(EVOF_ON_START, EVXA::WAIT)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::programRunDone, ""));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->executeFlowWithReset(EVOF_ON_START, EVXA::WAIT)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::programChange, "Program Ready"));
    StartUnisonFixture::stateNotification->clear();


    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->reset()));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->pause()));
    StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::testerStateChange);
    // TODO: This is intermittently returning false even though we got the testerStateChange notification
    // BOOST_TEST(StartUnisonFixture::Program->isTesterPaused() == true);
    StartUnisonFixture::stateNotification->clear();
    // TODO: resume returns an error because the pause state is intermittent.
    // BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->resume()));
    StartUnisonFixture::Program->resume();
    // StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::testerStateChange);
    // BOOST_TEST(StartUnisonFixture::stateNotification->haveFlag(StateCallbackFlag::testerStateChange));
    // StartUnisonFixture::stateNotification->printFlags();
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::Program->isTesterPaused() == false);
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

// FOR DEBUG
// void dumpOpvarList()
// {
//     int          numOpVars = StartUnisonFixture::Program->getNumOpVars();
//     OpVarStruct* opvarList = StartUnisonFixture::Program->getOpVarList();
//     for (int index = 0; index < numOpVars; index++)
//         cout << opvarList[index].name << " " << opvarList[index].value_expression << endl;
// }

void programOpvarTest()
{
    StartUnisonFixture::stateNotification->clear();
    int numOpVars = -1;
    numOpVars     = StartUnisonFixture::Program->getNumOpVars();
    BOOST_TEST(numOpVars == 4);
    OpVarStruct* struct1 = StartUnisonFixture::Program->getOpVar("OpVar1");
    BOOST_TEST(string("OpVar1") == struct1->name);
    BOOST_TEST(string("TRUE") == struct1->value_expression);
    OpVarStruct* struct2 = StartUnisonFixture::Program->getOpVar(3);
    BOOST_TEST(string("OpVar2") == struct2->name);
    BOOST_TEST(string("FALSE") == struct2->value_expression);

    // insert empty opvar row before the named opvar. This is non-intuitive and not
    // documented, but that's what it does
    BOOST_CHECK(StartUnisonFixture::Program->insertOpVar("OpVar1") == EVXAStatus::OK);
    // Our new opvar was inserted at row 2. Give it a name and set it to TRUE
    // This can only be done as a set by index because it doesn't have a name yet
    OpVarStruct* new_struct = StartUnisonFixture::Program->getOpVar(2);
    new_struct->name = strdup("NewOpVar");
    new_struct->value_expression = strdup("TRUE");
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setOpVar(2, new_struct)));
    // Now validate our new OpVar value
    OpVarStruct* newopvar_struct = StartUnisonFixture::Program->getOpVar("NewOpVar");
    BOOST_REQUIRE(newopvar_struct != nullptr);
    BOOST_TEST(string("TRUE") == newopvar_struct->value_expression);
    // Check the count
    BOOST_TEST(StartUnisonFixture::Program->getNumOpVars() == 5);
    // Insert a new opvar at location 0, not going to bother setting it this time
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->insertOpVar(0)));
    BOOST_TEST(StartUnisonFixture::Program->getNumOpVars() == 6);
    // Now delete the opvar we just added
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->deleteOpVar(0)));
    BOOST_TEST(StartUnisonFixture::Program->getNumOpVars() == 5);
    // Now delete the opvar we named NewOpVar
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->deleteOpVar("NewOpVar")));
    BOOST_TEST(StartUnisonFixture::Program->getNumOpVars() == 4);
    // Overwrite the value of one of our existing opvars
    struct1->value_expression = strdup("FALSE");
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setOpVar("OpVar1", struct1)));
    free(struct1->value_expression);
    struct1->value_expression = NULL;
    OpVarStruct* struct1_actual = StartUnisonFixture::Program->getOpVar("OpVar1");
    BOOST_TEST(string("FALSE") == struct1_actual->value_expression);
    // Overwrite the value of another of our existing opvars
    struct2->value_expression = strdup("TRUE");
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setOpVar(3, struct2)));
    free(struct2->value_expression);
    struct2->value_expression = NULL;
    OpVarStruct* struct2_actual = StartUnisonFixture::Program->getOpVar("OpVar2");
    BOOST_TEST(string("TRUE") == struct2_actual->value_expression);

    int length = StartUnisonFixture::Program->getNumOpVars();
    BOOST_TEST(numOpVars == 4);
    // validate the getOpVarList API
    OpVarStruct* ovlist = StartUnisonFixture::Program->getOpVarList();
    BOOST_TEST(ovlist[0].name == string("PrintMaxFails"));
    BOOST_TEST(ovlist[0].value_expression == string("127"));
    // validate the setOpVarList API
    string new_value           = "128";
    ovlist[0].value_expression = (char*)&new_value.front();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setOpVarList(ovlist, length)));
    OpVarStruct* ovlist2 = StartUnisonFixture::Program->getOpVarList();
    BOOST_TEST(ovlist2[0].value_expression == string("128"));
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void programSitesTest()
{
    const int expectedMaxSite  = 4;
    int       numLoadedSites   = StartUnisonFixture::Program->getNumberOfLoadedSites();
    int       numSelectedSites = StartUnisonFixture::Program->getNumberOfSelectedSites();
    BOOST_TEST(numLoadedSites == expectedMaxSite);
    BOOST_TEST(numSelectedSites == expectedMaxSite);
    int* loadedSites = StartUnisonFixture::Program->getLoadedSites();
    for (int index = 1; index < expectedMaxSite; index++)
        BOOST_TEST(loadedSites[index] == TRUE);
    int* selectedSites = StartUnisonFixture::Program->getSelectedSites();
    for (int index = 1; index < expectedMaxSite; index++)
        BOOST_TEST(selectedSites[index] == TRUE);
    int newSelectedSites[] = {0, TRUE, FALSE, FALSE};
    int newLoadedSites[]   = {0, TRUE, TRUE, FALSE};
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setSelectedSites(numLoadedSites, newSelectedSites)));
    StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::selectedSitesChange);
    int* selectedSites2 = StartUnisonFixture::Program->getSelectedSites();
    // TODO: Changing selected site does not work, but it does change number of selected sites
    // for (int index = 1; index < expectedMaxSite; index++)
    //     BOOST_TEST(selectedSites2[index] == newSelectedSites[index]);
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setLoadedSites(numLoadedSites, newLoadedSites)));
    // TODO: Not getting update notification for loaded sites change
    // StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::loadedSitesChange);
    int* loadedSites2 = StartUnisonFixture::Program->getLoadedSites();
    // TODO: Changing loaded site does not work, but it does change number of loaded sites
    // for (int index = 1; index < expectedMaxSite; index++)
    //     BOOST_TEST(loadedSites2[index] == newLoadedSites[index]);
    numLoadedSites   = StartUnisonFixture::Program->getNumberOfLoadedSites();
    numSelectedSites = StartUnisonFixture::Program->getNumberOfSelectedSites();
    BOOST_TEST(numLoadedSites == 3);
    BOOST_TEST(numSelectedSites == 2);
    // StartUnisonFixture::stateNotification->printFlags();
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void programExpressionTest()
{
    BOOST_TEST(string("0") == StartUnisonFixture::Program->getExpression("GoodDUT.Count", EVX_SHOW_VALUE));
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setExpression("GoodDUT.Count", "1234")));
    BOOST_TEST(string("1234") == StartUnisonFixture::Program->getExpression("GoodDUT.Count", EVX_SHOW_VALUE));

    // TODO: Not working, probably need a certain expression that can be set to multiple values
    std::vector<std::string> values = {"-1", "0", "1", "2", "3", "4"};
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(StartUnisonFixture::Program->setExpression("BadDUT.ExecResult", values) == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setExpression multisite is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    else
    {
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setExpression("BadDUT.ExecResult", values)));
        // BOOST_TEST(string("0,0,1,2,3,4") == StartUnisonFixture::Program->getExpression("BadDUT.ExecResult", EVX_SHOW_MULTI_VALUE));
    }
    char buffer[80];
    sprintf(buffer, "${TARGET_NAME}");
    BOOST_TEST(string(getenv("TARGET_NAME") ?: "") == StartUnisonFixture::Program->translate_expr_string(buffer));
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void programFailCountTest()
{
    BOOST_TEST(string("5") == StartUnisonFixture::Program->getFunctionFailcount()); // 5 is set in the una file
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setFunctionFailcount("1")));
    BOOST_TEST(string("1") == StartUnisonFixture::Program->getFunctionFailcount());
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(string("") == StartUnisonFixture::Program->getScanFailcount());
        BOOST_TEST(StartUnisonFixture::Program->getStatus() == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::getScanFailcount is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
        BOOST_TEST(StartUnisonFixture::Program->setScanFailcount("2") == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setScanFailcount is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    else
    {
        BOOST_TEST(string("1") == StartUnisonFixture::Program->getScanFailcount());
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setScanFailcount("2")));
        BOOST_TEST(string("2") == StartUnisonFixture::Program->getScanFailcount());
    }
    BOOST_TEST(string("0") == StartUnisonFixture::Program->getBeforeFailcount());
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setBeforeFailcount("3")));
    BOOST_TEST(string("3") == StartUnisonFixture::Program->getBeforeFailcount());
    BOOST_TEST(string("0") == StartUnisonFixture::Program->getAfterFailcount());
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setAfterFailcount("4")));
    BOOST_TEST(string("4") == StartUnisonFixture::Program->getAfterFailcount());

    BOOST_TEST(0 == StartUnisonFixture::Program->getNumberCounters());
    BOOST_TEST(StartUnisonFixture::Program->getCounterValue(0) == 0);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setCounterValue(0, 5)));
    BOOST_TEST(StartUnisonFixture::Program->getCounterValue(0) == 5);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->resetAllCounters()));
    BOOST_TEST(StartUnisonFixture::Program->getCounterValue(0) == 0);
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void programFlowPolicyTest()
{
    BOOST_TEST(EVX_FlowPolicyFastBin == StartUnisonFixture::Program->getFlowPolicy());
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setFlowPolicy(EVX_FlowPolicyOverrideFails)));
    BOOST_TEST(EVX_FlowPolicyOverrideFails == StartUnisonFixture::Program->getFlowPolicy());
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(EVX_FilterOff == StartUnisonFixture::Program->getBreak());
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setBreak(EVX_FilterOn)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_BREAK_CHANGE));
    BOOST_TEST(EVX_FilterOn == StartUnisonFixture::Program->getBreak());

    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(EVX_FilterOff == StartUnisonFixture::Program->getTrace());
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setTrace(EVX_FilterOn)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_TRACE_CHANGE));
    BOOST_TEST(EVX_FilterOn == StartUnisonFixture::Program->getTrace());

    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(EVX_FilterOn == StartUnisonFixture::Program->getOverride());
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setOverride(EVX_FilterOff)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_OVERRIDE_CHANGE));
    BOOST_TEST(EVX_FilterOff == StartUnisonFixture::Program->getOverride());

    EVX_BREAKPOINT_LIST breakpointList = StartUnisonFixture::Program->getBreakpointList();
    BOOST_TEST(breakpointList.size() == 1);
    if (breakpointList.size() > 0)
    {
        BOOST_TEST(breakpointList.front().name == "OnFail");
        BOOST_TEST(breakpointList.front().selected == FALSE);
    }
    BOOST_TEST(StartUnisonFixture::Program->getBreakpointStatus("OnFail") == FALSE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setBreakpointStatus("OnFail", TRUE)));
    BOOST_TEST(StartUnisonFixture::Program->getBreakpointStatus("OnFail") == TRUE);
    BOOST_TEST("All" == StartUnisonFixture::Program->getBreakpointState());
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void programGetSetTest()
{
    std::map<EVX_COMMENT_TYPE, std::string> commentTypes = {
        {EVX_CommentProgramHeader, "EVX_CommentProgramHeader"},
        {EVX_CommentProgramComment, "EVX_CommentProgramComment"},
        {EVX_CommentDatalogHeader, "EVX_CommentDatalogHeader"},
        {EVX_CommentDatalogComment, "EVX_CommentDatalogComment"},
        {EVX_CommentSummaryHeader, "EVX_CommentSummaryHeader"},
        {EVX_CommentSummaryComment, "EVX_CommentSummaryComment"},
        {EVX_CommentInitializationHeader, "EVX_CommentInitializationHeader"},
        {EVX_CommentInitializationComment, "EVX_CommentInitializationComment"}};
    for (auto commentType : commentTypes)
    {
        BOOST_TEST_CONTEXT(commentType.second)
        {
            BOOST_TEST(StartUnisonFixture::Program->getComments(commentType.first) == "");
            BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setComments(commentType.first, ("this is a comment for " + commentType.second).c_str())));
            BOOST_TEST(StartUnisonFixture::Program->getComments(commentType.first) == "this is a comment for " + commentType.second);
        }
    }
    StartUnisonFixture::Program->clearStatus();

    std::map<EVX_PERFORMANCE_STATE, string> performanceStates = {
        {EVX_PerformanceParameter, "EVX_PerformanceParameter"},
        {EVX_PerformanceOverrideConfiguration, "EVX_PerformanceOverrideConfiguration"},
        {EVX_PerformanceFlownodeSpecs, "EVX_PerformanceFlownodeSpecs"},
        {EVX_PerformanceUseStoredStates, "EVX_PerformanceUseStoredStates"},
        // {EVX_PerformancePseqCache, "EVX_PerformancePseqCache"}, // TODO: doesn't seem to work
        {EVX_PerformanceTpaLoadFlag, "EVX_PerformanceTpaLoadFlag"}};
    for (auto performanceState : performanceStates)
    {
        BOOST_TEST_CONTEXT(performanceState.second)
        {
            bool expectState = (performanceState.first == EVX_PerformanceTpaLoadFlag) ? TRUE : FALSE;
            BOOST_TEST(StartUnisonFixture::Program->getPerformanceState(performanceState.first) == expectState);
            BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setPerformanceState(performanceState.first, TRUE)));
            BOOST_TEST(StartUnisonFixture::Program->getPerformanceState(performanceState.first) == TRUE);
            BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setPerformanceState(performanceState.first, FALSE)));
            BOOST_TEST(StartUnisonFixture::Program->getPerformanceState(performanceState.first) == FALSE);
        }
    }
    BOOST_TEST(StartUnisonFixture::checkStatus());

    std::map<EVX_PERFORMANCE_TYPE, string> performanceTypes = {
        {EVX_PerformanceSMSize, "EVX_PerformanceSMSize"},
        {EVX_PerformanceVMSize, "EVX_PerformanceVMSize"},
        {EVX_PerformanceProgramSize, "EVX_PerformanceProgramSize"},
        {EVX_PerformanceStoredStates, "EVX_PerformanceStoredStates"},
        {EVX_PerformanceProgramLoad, "EVX_PerformanceProgramLoad"},
        {EVX_PerformancePatternLoad, "EVX_PerformancePatternLoad"},
        {EVX_PerformanceTimingResolve, "EVX_PerformanceTimingResolve"},
        {EVX_PerformanceFocusCalibration, "EVX_PerformanceFocusCalibration"},
        {EVX_Performance1stExecution, "EVX_Performance1stExecution"},
        {EVX_PerformanceExecution, "EVX_PerformanceExecution"}};
    for (auto type : performanceTypes)
    {
        BOOST_TEST_CONTEXT(type.second)
        BOOST_TEST(StartUnisonFixture::Program->getPerformanceString(type.first) != "");
    }
    BOOST_TEST(StartUnisonFixture::checkStatus());

    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->updatePerformance()));
    BOOST_TEST(StartUnisonFixture::Program->getMainBackgroundResults() == TRUE);
    StartUnisonFixture::Program->disableMainBackgroundResults();
    BOOST_TEST(StartUnisonFixture::Program->getMainBackgroundResults() == FALSE);
    StartUnisonFixture::Program->enableMainBackgroundResults();
    BOOST_TEST(StartUnisonFixture::Program->getMainBackgroundResults() == TRUE);
    BOOST_TEST(StartUnisonFixture::checkStatus());

    BOOST_TEST(StartUnisonFixture::Program->getShowAllExecTime() == false);
    // TODO: Seems to be bugged, returns EVXA error
    // BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setShowAllExecTime(true)));
    // BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "");
    // BOOST_TEST(StartUnisonFixture::Program->getShowAllExecTime() == true);

    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(StartUnisonFixture::Program->getTransientDetect("VoltageEnable") == false);
        BOOST_TEST(StartUnisonFixture::Program->getTransientDetect("VoltageEnable") == false);
        BOOST_TEST(StartUnisonFixture::Program->getStatus() == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::getTransientDetect is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
        BOOST_TEST(StartUnisonFixture::Program->setTransientDetect("VoltageEnable", true) == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setTransientDetect is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    else
    {
        BOOST_TEST(StartUnisonFixture::Program->getTransientDetect("VoltageEnable") == false);
        BOOST_TEST(StartUnisonFixture::Program->setTransientDetect("VoltageEnable", true) == EVXAStatus::OK);
        BOOST_TEST(StartUnisonFixture::Program->getTransientDetect("VoltageEnable") == true);
    }
    StartUnisonFixture::Program->clearStatus();

    std::map<EVX_QA_MODE, std::string> qaModes = {
        {EVX_QA_OFF, "EVX_QA_OFF"},
        {EVX_QA_INLINE, "EVX_QA_INLINE"},
        {EVX_QA_100PCT, "EVX_QA_100PCT"}};
    for (auto qaMode : qaModes)
        BOOST_TEST_CONTEXT(qaMode.second)
        {
            BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setQAMode(qaMode.first)));
            BOOST_TEST(StartUnisonFixture::Program->getQAMode() == qaMode.first);
        }

    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setQARetestCount(5)));
    BOOST_TEST(StartUnisonFixture::Program->getQARetestCount() == 5);
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void programBinTest()
{
    struct binExpect
    {
        std::string name;
        int         count;
        int         hwbin;
        int         swbin;
        std::string type;
    } binExpect[] = {
        {"BadDUT", 0, 2, 2000, "FAIL"},
        {"GoodDUT", 0, 1, 1000, "PASS"},
        {"NullBin", 0, -1, -1, "FAIL"},
        {"evDefaultBin", 0, 0, -1, "FAIL"},
        {"evResetBin", 0, 0, -1, "FAIL"}};
    int                          binCountExpect[] = {0, 0, 0, 0, 0};
    ProgramControlBinInfoStruct* binInfo          = NULL;
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->GetBinInfo(binInfo)));
    BOOST_REQUIRE(binInfo->d_no_bin_objs == 5);
    for (int binIndex = 0; binIndex < binInfo->d_no_bin_objs; ++binIndex)
    {
        BOOST_TEST_CONTEXT(binExpect[binIndex].name)
        {
            BOOST_TEST(binInfo->d_bin_name[binIndex] == binExpect[binIndex].name);
            BOOST_TEST(binInfo->d_bin_count[binIndex] == binExpect[binIndex].count);
            BOOST_TEST(binInfo->d_hwbin[binIndex] == binExpect[binIndex].hwbin);
            BOOST_TEST(binInfo->d_swbin[binIndex] == binExpect[binIndex].swbin);
            BOOST_TEST(binInfo->d_bin_type[binIndex] == binExpect[binIndex].type);
            int        site = 1;
            EVXA_ULONG count;
            EVXA_ULONG totalCount;
            BOOST_TEST(StartUnisonFixture::Program->getBinCounts(binInfo->d_bin_name[binIndex], site, count, totalCount));
            BOOST_TEST(count == binCountExpect[binIndex]);
            BOOST_TEST(totalCount == binCountExpect[binIndex]);
        }
    }

    BOOST_TEST(StartUnisonFixture::Program->GetMaxBinObjects() == 5);
    BOOST_TEST(StartUnisonFixture::checkStatus());

    BOOST_TEST(StartUnisonFixture::Program->GetBinName(1000) == "GoodDUT");
    BOOST_TEST(StartUnisonFixture::Program->GetBinName(2000) == "BadDUT");
}

void lotInfoTest()
{
    struct lotInfoData
    {
        EVX_LOTINFO_TYPE type;
        std::string      name;
        std::string      expect;
    };
    std::vector<lotInfoData> lotInfoTypes = {
        {EVX_LotDevice, "EVX_LotDevice", ""},
        {EVX_LotNextSerial, "EVX_LotNextSerial", "1"},
        {EVX_LotLotID, "EVX_LotLotID", ""},
        {EVX_LotSublotID, "EVX_LotSublotID", ""},
        {EVX_LotLotState, "EVX_LotLotState", "NewTest"},
        {EVX_LotLotStatus, "EVX_LotLotStatus", "PreBurn"},
        {EVX_LotLotDescription, "EVX_LotLotDescription", ""},
        {EVX_LotProductID, "EVX_LotProductID", ""},
        {EVX_LotFabricationID, "EVX_LotFabricationID", ""},
        {EVX_LotWaferID, "EVX_LotWaferID", ""},
        {EVX_LotProberHandlerID, "EVX_LotProberHandlerID", ""},
        {EVX_LotUser, "EVX_LotUser", "<skip>"},
        {EVX_LotStartTime, "EVX_LotStartTime", "<skip>"},
        {EVX_LotOperator, "EVX_LotOperator", "<skip>"},
        {EVX_LotShift, "EVX_LotShift", ""},
        {EVX_LotHead, "EVX_LotHead", "0"},
        {EVX_LotTestMode, "EVX_LotTestMode", ""},
        {EVX_LotProtectionCode, "EVX_LotProtectionCode", ""},
        {EVX_LotCommandMode, "EVX_LotCommandMode", ""},
        {EVX_LotTcName, "EVX_LotTcName", "<skip>"},
        {EVX_LotTesterType, "EVX_LotTesterType", StartUnisonFixture::isU4Release() ? "Fusion_EX" : "DxV"},
        {EVX_LotFileName, "EVX_LotFileName", StartUnisonFixture::unitTestProgramPath},
        {EVX_LotFileNameRev, "EVX_LotFileNameRev", ""},
        {EVX_LotSystemName, "EVX_LotSystemName", (StartUnisonFixture::isU1909Release() || StartUnisonFixture::isU2023Release()) ? "Unison" : "enVision"},
        {EVX_LotTargetName, "EVX_LotTargetName", "<skip>"},
        {EVX_LotTestPhase, "EVX_LotTestPhase", ""},
        {EVX_LotTestTemp, "EVX_LotTestTemp", ""},
        {EVX_LotUserText, "EVX_LotUserText", ""},
        {EVX_LotAuxDataFile, "EVX_LotAuxDataFile", ""},
        {EVX_LotPackage, "EVX_LotPackage", ""},
        {EVX_LotDateCode, "EVX_LotDateCode", ""},
        {EVX_LotTestFacility, "EVX_LotTestFacility", ""},
        {EVX_LotTestFloor, "EVX_LotTestFloor", ""},
        {EVX_LotOperFreq, "EVX_LotOperFreq", ""},
        {EVX_LotTestSpecName, "EVX_LotTestSpecName", ""},
        {EVX_LotTestSpecRev, "EVX_LotTestSpecRev", ""},
        {EVX_LotActiveFlowName, "EVX_LotActiveFlowName", "Flow1"},
        {EVX_LotTestSetup, "EVX_LotTestSetup", ""},
        {EVX_LotDesignRev, "EVX_LotDesignRev", ""},
        {EVX_LotEngrLotId, "EVX_LotEngrLotId", ""},
        {EVX_LotRomCode, "EVX_LotRomCode", ""},
        {EVX_LotTesterSerNum, "EVX_LotTesterSerNum", ""},
        {EVX_LotSupervisor, "EVX_LotSupervisor", ""},
        {EVX_LotDispCode, "EVX_LotDispCode", ""},
        {EVX_LotExecDesc, "EVX_LotExecDesc", ""},
        {EVX_LotHandlerType, "EVX_LotHandlerType", ""},
        {EVX_LotCardType, "EVX_LotCardType", ""},
        {EVX_LotCardId, "EVX_LotCardId", ""},
        {EVX_LotLoadBrdType, "EVX_LotLoadBrdType", ""},
        {EVX_LotLoadBrdId, "EVX_LotLoadBrdId", ""},
        {EVX_LotDIBType, "EVX_LotDIBType", ""},
        {EVX_LotActiveLoadBrdName, "EVX_LotActiveLoadBrdName", "Null_lb"},
        {EVX_LotIfCableType, "EVX_LotIfCableType", ""},
        {EVX_LotIfCableId, "EVX_LotIfCableId", ""},
        {EVX_LotContactorType, "EVX_LotContactorType", ""},
        {EVX_LotContactorId, "EVX_LotContactorId", ""},
        {EVX_LotLaserType, "EVX_LotLaserType", ""},
        {EVX_LotLaserId, "EVX_LotLaserId", ""},
        {EVX_LotExtEquipType, "EVX_LotExtEquipType", ""},
        {EVX_LotExtEquipId, "EVX_LotExtEquipId", ""},
        {EVX_LotFabWaferId, "EVX_LotFabWaferId", ""},
        {EVX_LotFabWaferFrame, "EVX_LotFabWaferFrame", ""},
        {EVX_LotWaferMask, "EVX_LotWaferMask", ""},
        {EVX_LotWaferUserDesc, "EVX_LotWaferUserDesc", ""},
        {EVX_LotActiveWaferMapName, "EVX_LotActiveWaferMapName", ""}};

    for (auto type : lotInfoTypes)
    {
        BOOST_TEST_CONTEXT(type.name)
        {
            if (type.expect != "<skip>")
                BOOST_TEST(StartUnisonFixture::Program->getLotInformation(type.type) == type.expect);
        }
    }
    sleep(.1);
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setStartOfLot("newLot1")));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::lotChange));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_LOT_ID_CHANGE));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_LOT_START));
    BOOST_TEST(StartUnisonFixture::Program->getLotInformation(EVX_LotLotID) == "newLot1");

    StartUnisonFixture::stateNotification->clear();
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(StartUnisonFixture::Program->setEndOfLot(EVXA::WAIT, false) == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setEndOfLot is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    else
    {
        bool passed = false;
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setEndOfLot(EVXA::WAIT, false)));
        BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::lotChange));
    }
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setEndOfLot(false)));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_LOT_END));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setLotInformation(EVX_LotOperator, "joeOperator")));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_OPERATOR_CHANGE));
    BOOST_TEST(StartUnisonFixture::Program->getLotInformation(EVX_LotOperator) == "joeOperator");
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::Program->setLotInformation(EVX_LotSublotID, "sublot1") == EVXAStatus::OK);
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_SUBLOT_ID_CHANGE));
    BOOST_TEST(StartUnisonFixture::stateNotification->getLastMessage(StateCallbackFlag::programChange) == (StartUnisonFixture::isU4Release() ? "SubLotID change" : "sublot1"));
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->resetAllLotInformation()));

    bool             expect_is_retest_lot = true;
    bool             act_is_retest_lot;
    std::vector<int> expect_retest_hwbins = {1, 2};
    std::vector<int> act_retest_hwbins;
    expect_is_retest_lot                                 = false;
    std::vector<std::string> expect_retest_hwbins_string = {"GoodDUT", "BadDUT"};
    std::vector<std::string> act_retest_hwbins_string;
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(StartUnisonFixture::Program->getLotRetest(act_is_retest_lot, act_retest_hwbins) == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::getLotRetest is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
        BOOST_TEST(StartUnisonFixture::Program->setLotRetest(expect_is_retest_lot, expect_retest_hwbins) == EVXAStatus::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setLotRetest is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    else
    {
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setLotRetest(expect_is_retest_lot, expect_retest_hwbins)));
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->getLotRetest(act_is_retest_lot, act_retest_hwbins)));
        BOOST_TEST(act_is_retest_lot == expect_is_retest_lot);
        BOOST_TEST(expect_retest_hwbins == act_retest_hwbins);
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setLotRetest(expect_is_retest_lot, expect_retest_hwbins_string)));
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->getLotRetest(act_is_retest_lot, act_retest_hwbins_string)));
        BOOST_TEST(act_is_retest_lot == expect_is_retest_lot);
        BOOST_TEST(expect_retest_hwbins_string == act_retest_hwbins_string);
    }
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void saveTest()
{
    StartUnisonFixture::stateNotification->clear();
    string unaFile = boost::filesystem::unique_path("/tmp/%%%%%%%%%%%%").string() + ".una";
    BOOST_TEST(StartUnisonFixture::Program->save(unaFile.c_str()) == EVXA::OK);
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_SAVING));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_SAVE_CONT));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_SAVED));
    BOOST_TEST(StartUnisonFixture::stateNotification->getLastMessage(StateCallbackFlag::programChange) == unaFile);
    unlink(unaFile.c_str());
}

void miscTest()
{
    StartUnisonFixture::Program->clearStatus();
    BOOST_TEST(StartUnisonFixture::Program->checkReset() == FALSE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->recalibrateTester()));
    BOOST_TEST(StartUnisonFixture::checkStatus());
    BOOST_TEST(StartUnisonFixture::Program->getFaultCheck() == FALSE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setFaultCheck(TRUE)));
    BOOST_TEST(StartUnisonFixture::checkStatus());
    BOOST_TEST(StartUnisonFixture::Program->getFaultCheck() == TRUE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setFaultCheck(FALSE)));
    BOOST_TEST(StartUnisonFixture::checkStatus());

    std::string defaultFilter;
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->getDefaultFileFilter("load", defaultFilter)));
    BOOST_TEST(defaultFilter == "*.un[ao]");
    BOOST_TEST(StartUnisonFixture::checkStatus());

    std::string errMsg;
    BOOST_TEST(StartUnisonFixture::Program->isProgramUnison(StartUnisonFixture::unitTestProgramPath.c_str(), errMsg));
    BOOST_TEST(errMsg.empty());
    BOOST_TEST(StartUnisonFixture::Program->isUnisonFileExt(StartUnisonFixture::unitTestProgramPath.c_str()));
    BOOST_TEST(StartUnisonFixture::Program->isUnisonHeader("Unison:"));
    BOOST_TEST(StartUnisonFixture::Program->isUnisonNoRevHeader("Unison;"));
    BOOST_TEST(StartUnisonFixture::checkStatus());

    BOOST_TEST(StartUnisonFixture::Program->GetForcePatternReload() == EVP_OverrideNotDefined);
    BOOST_TEST(StartUnisonFixture::Program->SetForcePatternReload(EVP_OverrideDefined) == EVXA::OK);
    BOOST_TEST(StartUnisonFixture::Program->GetForcePatternReload() == EVP_OverrideNotDefined);

    BOOST_TEST(StartUnisonFixture::Program->GetSkipPatternLoad() == 0);
    BOOST_TEST(StartUnisonFixture::Program->SetSkipPatternLoad(true) == EVXA::OK);
    BOOST_TEST(StartUnisonFixture::Program->GetSkipPatternLoad() == 1);

    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::Program->VerifyPatterns() == (StartUnisonFixture::isU4Release() ? 2 : 0));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_WAIT_DATA));
    BOOST_TEST(StartUnisonFixture::Program->GetNumLoadedPatterns() == 0);

    // add the HWT stream used by the validation report
    auto cxnPtr = StartUnisonFixture::cxnPtr.get();
    StartUnisonFixture::streamsClient->addStreams(cxnPtr, HWT);
    StartUnisonFixture::streamsClient->clear(); // clear log
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::Program->ProgramValidate(EVC_LEVELS_VALIDATE, EVC_HEADER_ON) == 1);
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_WAIT_DATA));
    auto log = StartUnisonFixture::streamsClient->getLog();
    BOOST_TEST(log.find("Levels Validation PASSED") != log.npos, log);
    StartUnisonFixture::streamsClient->deleteStreams(cxnPtr, HWT);
}

void waferMethodsTest()
{
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setStartOfWafer("NewWafer")));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_WAFER_START));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::waferChange, "NewWafer"));
    StartUnisonFixture::stateNotification->clear();
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setEndOfWafer()));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(EVX_PROGRAM_WAFER_END));
    BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::waferChange));
    int array_size              = 4;
    int expect_site_array[4]    = {0, 1, 2, 3};
    int expect_x_coord_array[4] = {0, 0, 1, 1};
    int expect_y_coord_array[4] = {0, 1, 0, 1};
    int actual_site_array[4];
    int actual_x_coord_array[4];
    int actual_y_coord_array[4];
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setWaferCoords(array_size, expect_site_array, expect_x_coord_array, expect_y_coord_array)));
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->getWaferCoords(array_size, actual_site_array, actual_x_coord_array, actual_y_coord_array)));
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setWaferInformation(EVX_InchUnits, 4, 2, 2, 0, 4))); // substrate_type will be "Wafer"

    if (StartUnisonFixture::isU1909Release() || StartUnisonFixture::isU2023Release())
    {
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setSubstrateInformation("Wafer", EVX_InchUnits, 4, 2, 2, 2, 2, 0, 4, EVX_LowerLeft)));
    }
    else
    {
        BOOST_TEST(StartUnisonFixture::Program->setSubstrateInformation("Wafer", EVX_InchUnits, 4, 2, 2, 2, 2, 0, 4, EVX_LowerLeft) == EVXA::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setSubstrateInformation is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setWaferCenterDie(0, 1)));
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setWaferCoordDirection(true, true))); // true is going left or up.
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setWaferFirstDie(0, 1)));
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setWaferReferenceDie(0, 1)));

    StartUnisonFixture::stateNotification->clear();
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(StartUnisonFixture::Program->setEndOfWafer(EVXA::WAIT) == EVXA::NOT_EXIST);
        BOOST_TEST(StartUnisonFixture::Program->getStatusBuffer() == "ProgramControl::setEndOfWafer is not supported under this version of Unison");
        StartUnisonFixture::Program->clearStatus();
    }
    else
    {
        BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setEndOfWafer(EVXA::WAIT)));
        BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::waferChange));
    }
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void testIdTest()
{
    EVX_TESTID_TYPE type = EVX_MajorID;
    BOOST_TEST(StartUnisonFixture::Program->getTestId(type) == "2000000");
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setTestId(type, "2000001:0")));
    BOOST_TEST(StartUnisonFixture::Program->getTestId(type) == "2000001:0");

    EVX_TESTID_INT_TYPE intType = EVX_IntMajorID;
    BOOST_TEST(StartUnisonFixture::Program->getTestIdInt(intType) == 0);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setTestIdInt(intType, 2000002)));
    BOOST_TEST(StartUnisonFixture::Program->getTestIdInt(intType) == 2000002);
    // TODO: Not sure what this is supposed to do
    char buffer[80];
    buffer[0] = '\0';
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->formatNextMajorIdDefault(buffer, 80)));
    BOOST_TEST(buffer == "");
    BOOST_TEST(StartUnisonFixture::Program->getMajorIdType() == EVX_Integer);
    BOOST_TEST(StartUnisonFixture::Program->getMinorIdType() == EVX_Integer);
    BOOST_TEST(StartUnisonFixture::Program->getTestIdMode() == EVX_Concat);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setTestIdMode(EVX_Add)));
    BOOST_TEST(StartUnisonFixture::Program->getTestIdMode() == EVX_Add);

    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void samplingTest()
{
    int test_number = 10;
    BOOST_TEST(StartUnisonFixture::Program->getSamplingEnable() == TRUE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setSamplingEnable(FALSE)));
    BOOST_TEST(StartUnisonFixture::Program->getSamplingEnable() == FALSE);
    int start_after = 10;
    int interval    = 2;
    BOOST_TEST(StartUnisonFixture::Program->getSamplingEnable(test_number) == FALSE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setSamplingEnable(test_number, TRUE, start_after, interval)));
    BOOST_TEST(StartUnisonFixture::Program->getSamplingEnable(test_number) == TRUE);
    BOOST_TEST(StartUnisonFixture::Program->getSamplingStartAfter(test_number) == start_after);
    BOOST_TEST(StartUnisonFixture::Program->getSamplingInterval(test_number) == interval);

    BOOST_TEST(StartUnisonFixture::Program->getSkippingEnable() == TRUE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setSkippingEnable(FALSE)));
    BOOST_TEST(StartUnisonFixture::Program->getSkippingEnable() == FALSE);

    BOOST_TEST(StartUnisonFixture::Program->getSkipping(test_number) == FALSE);
    BOOST_TEST(StartUnisonFixture::checkStatus(StartUnisonFixture::Program->setSkipping(test_number, TRUE)));
    BOOST_TEST(StartUnisonFixture::Program->getSkipping(test_number) == TRUE);

    std::vector<int> testNumbers       = StartUnisonFixture::Program->getTestNumbers();
    std::vector<int> expectTestNumbers = {2, 3, 4, 5, 6, 7, 10};
    BOOST_TEST(testNumbers == expectTestNumbers);
    BOOST_TEST(StartUnisonFixture::checkStatus());
}

void InternalSessionHistoryTest()
{
    BOOST_TEST(StartUnisonFixture::streamsClient->GetLastModuleNumber() == -1);
}
