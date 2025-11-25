#include <boost/test/unit_test.hpp>
#include "uxi/UxiManager.h"
#include "Fixtures.h"
#include <future>
#include <chrono>
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <filesystem>
#include "uipc/UipcPortsDir.h"
using namespace std;
using namespace LTXC;
using namespace std::chrono_literals;

// ProgramSession APIs to be tested
// std::string GetLoadTime();
// void AbortLoad();
// void Unload();
// void Overlay(const std::string &ProgramName, bool AutoCompile, bool AutoBins, bool Extref, bool Wait);
// void Save(const std::string &ProgramName, bool NoPrompt);
// void Reset();
// std::vector<bool> GetLoadedSites();
// void SetSelectedSites(const std::vector<bool> &Sites);
// std::vector<bool> GetSelectedSites();
// void ExecuteFocusCal(); TODO This may be an issue on the statecallback side in evxa
// void Start();
// void Restart(bool Wait);
// bool IsRunning();
// void ExecuteFlow(LTXC::Uxi::FlowEntryPoint Entry, bool Wait);
// int32_t OpenTool(const std::string &ToolName);
// int32_t OpenObject(const std::string &ObjectName);
// void Pause();
// void Resume();
// bool IsPaused();
// void SetExpression(const std::string &Name, const std::string &Value);
// std::string GetExpression(const std::string &Name, LTXC::Uxi::ExpressionDisplayMode DisplayMode);
// std::string TranslateExprString(const std::string &Name);
// void SetOpVars(const std::vector<LTXC::Uxi::OpVarStruct> &OpVars);
// std::vector<LTXC::Uxi::OpVarStruct> GetOpVars();
// void SetFunctionFailcount(const std::string &Failcount);
// std::string GetFunctionFailcount();
// void SetFlowPolicy(LTXC::Uxi::FlowPolicy Policy);
// LTXC::Uxi::FlowPolicy GetFlowPolicy();
// void SetBreak(LTXC::Uxi::DatalogFilter Filter);
// LTXC::Uxi::DatalogFilter GetBreak();
// void SetTrace(LTXC::Uxi::DatalogFilter Filter);
// LTXC::Uxi::DatalogFilter GetTrace();
// void SetOverride(LTXC::Uxi::DatalogFilter Filter);
// LTXC::Uxi::DatalogFilter GetOverride();
// std::vector<std::string> GetBreakpointNames();
// void EnableBreakpoint(const std::string &Name, bool Enabled);
// bool IsBreakpointEnabled(const std::string &Name);
// void SetComment(LTXC::Uxi::CommentType Type, const std::string &Comment);
// std::string GetComment(LTXC::Uxi::CommentType Type);
// void SetCounter(int32_t Counter, int32_t Value);
// std::vector<int32_t> GetCounters();
// void EnablePerformanceState(LTXC::Uxi::PerformanceState State, bool Enable);
// bool IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState State);
// std::string GetSystemInformation(LTXC::Uxi::InformationType Type);
// bool IsChanged();
// void Exit();


//Since the BOOST_FIXTURE_TEST_SUITE auto loads the program, a separate fixture will need to be created in order to accomodate for other test cases

class ProgramSessionLoadFixture : public StartUnisonFixture
{
public:
    ProgramSessionLoadFixture()
        : StartUnisonFixture("SimpleTest.una")
    {
    }
};


BOOST_FIXTURE_TEST_SUITE(ProgramSessionLoadTest, ProgramSessionLoadFixture)


/*
// TODO Have to wait for FocusCalibrationDone is working
BOOST_AUTO_TEST_CASE(ExecuteFocusCal)
{
    stateCallback->clear();
    auto programSession = manager().programSession();

    programSession.ExecuteFocusCal();

    //TODO Statecallback not returning for focus calibration
    //stateCallback->waitFor(LTXC::Uxi::StateNotification::FocusCalibrating);
    //BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::FocusCalibrating));

    stateCallback->waitFor(LTXC::Uxi::StateNotification::FocusCalibrationDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::FocusCalibrationDone));
}
*/

BOOST_AUTO_TEST_CASE(TestFunctions)
{
    stateCallback->clear();
    auto programSession = manager().programSession();

    // Start_Of_SetGetFlowPolicy_Test
    std::string originalProgramName = manager().testerSession().GetProgramName();
    BOOST_TEST(originalProgramName == "SimpleTestProg");

    stateCallback->clear();
    programSession.SetProgramName("NewProgramName");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ExpressionChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find("NewProgramName") != std::string::npos);    
    BOOST_TEST(programSession.GetExpression("TestProgData.ObjName", LTXC::Uxi::ExpressionDisplayMode::Value) == "NewProgramName");
    if (isUxiNative()) // not working for U1909 even though we got the expressionChanged notification
        BOOST_TEST(manager().testerSession().GetProgramName() == "NewProgramName");

    stateCallback->clear();
    programSession.SetProgramName(originalProgramName);
    BOOST_TEST(manager().testerSession().GetProgramName() == originalProgramName);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged); // wait for the message that program name is back to the original
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find(originalProgramName) != std::string::npos);    
    BOOST_TEST(programSession.GetExpression("TestProgData.ObjName", LTXC::Uxi::ExpressionDisplayMode::Value) == originalProgramName);

    programSession.SetFlowPolicy(LTXC::Uxi::FlowPolicy::FastBin);
    BOOST_CHECK(programSession.GetFlowPolicy() == LTXC::Uxi::FlowPolicy::FastBin);

    stateCallback->clear();
    programSession.SetFlowPolicy(LTXC::Uxi::FlowPolicy::RunToEnd);
    BOOST_CHECK(programSession.GetFlowPolicy() == LTXC::Uxi::FlowPolicy::RunToEnd);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ExpressionChanged));
    std::string lastMessage = stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_TEST(lastMessage.find("FastBinning") != std::string::npos, lastMessage << " did not contain FastBinning");
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find("FALSE") != std::string::npos);

    programSession.SetFlowPolicy(LTXC::Uxi::FlowPolicy::OverrideFails);
    BOOST_CHECK(programSession.GetFlowPolicy() == LTXC::Uxi::FlowPolicy::OverrideFails);

    programSession.SetFlowPolicy(LTXC::Uxi::FlowPolicy::OverrideTrigger);
    BOOST_CHECK(programSession.GetFlowPolicy() == LTXC::Uxi::FlowPolicy::OverrideTrigger);

    // End_Of_SetGetFlowPolicy_Test

    // Start_Of_GetSystemExpression_Test

    //For some reason, the GetSysteemInformation returns the string with an extra space at the beginning of the string
    BOOST_TEST(!programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationSMSize).empty());
    BOOST_TEST(!programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationProgramSize).empty());
    BOOST_TEST(programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationFirstExecution) == " 0S");
    BOOST_TEST(programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationFocusCalibration) == " 0S");
    BOOST_TEST(programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationTimingResolve) == " 0S");

    // Test for Program Load Time

    string programLoad = programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationProgramLoad);
    programLoad.pop_back();
    // stod will throw an exception if the string wasn't able to be converted to double
    double programLoadTime = stod(programLoad);
    BOOST_TEST(programLoadTime >= 0);

    // End of Program Load Test

    // End_Of_GetSystemExpression_Test

    // Start_Of_SetGetExpression_Test
    string test1 = "TestValue";
    string test2 = "OtherTestValue";

    // Pre-defined output expression
    stateCallback->clear();
    programSession.SetExpression("TestProgData.TestTemp", test1);
    BOOST_TEST(programSession.GetExpression("TestProgData.TestTemp", LTXC::Uxi::ExpressionDisplayMode::Value) == test1);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ExpressionChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find(test1) != std::string::npos);
    stateCallback->clear();
    programSession.SetExpression("TestProgData.TestTemp", test2);
    BOOST_TEST(programSession.GetExpression("TestProgData.TestTemp", LTXC::Uxi::ExpressionDisplayMode::Value) == test2);
    BOOST_TEST(programSession.GetExpression("TestProgData.TestTemp", LTXC::Uxi::ExpressionDisplayMode::MultiValue) == test2);
    BOOST_TEST(programSession.GetExpression("TestProgData.TestTemp", LTXC::Uxi::ExpressionDisplayMode::Expression) == "#");
    BOOST_TEST(programSession.GetExpression("TestProgData.TestTemp", LTXC::Uxi::ExpressionDisplayMode::MultiRange) == test2);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ExpressionChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find(test2) != std::string::npos);

    BOOST_TEST(programSession.TranslateExprString("${TestProgData.TestTemp}!=${TestProgData.TestTemp}") == (test2 + "!=" + test2));

    programSession.SetExpression("TestFlow1.Comment", "'LaterAlligator'");
    BOOST_TEST(programSession.GetExpression("TestFlow1.Comment", LTXC::Uxi::ExpressionDisplayMode::Value) == "LaterAlligator");

    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::Value) == "TRUE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::MultiValue) == "TRUE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::Expression) == "TRUE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::MultiRange) == "TRUE");
    programSession.SetExpression("Simple_Tests1.Block1.Enable", "FALSE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::Value) == "FALSE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::MultiValue) == "FALSE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::Expression) == "FALSE");
    BOOST_TEST(programSession.GetExpression("Simple_Tests1.Block1.Enable", LTXC::Uxi::ExpressionDisplayMode::MultiRange) == "FALSE");

    stateCallback->clear();
    std::vector<std::string> partText ({"", "Part1", "Part2", "Part3", "Part4"});
    programSession.SetExpressionMultisite("TestProgData.PartText", partText);
    BOOST_TEST(programSession.GetExpression("TestProgData.PartText", LTXC::Uxi::ExpressionDisplayMode::MultiValue) == "Part1,Part2,Part3,Part4");
    // This will actually trigger an expression changed notification per site
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ExpressionChanged));
    BOOST_TEST(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find("Part") != std::string::npos);

    stateCallback->clear();

    // End_Of_SetGetExpression_Test

    // Start_Of_OpVar_Save_Test
    stateCallback->clear();

    //Grab operator variables already in .una file
    auto opVars = programSession.GetOpVars();

    // una file contains one op var
    BOOST_TEST(opVars.size() == 1);

    //Construct new operator structure variable
    LTXC::Uxi::OpVarStruct newOpVar;
    newOpVar.name            = "testOpVarSave";
    newOpVar.valueExpression = "66";
    newOpVar.valueValue      = "66";
    newOpVar.valueMultivalue = "66";
    newOpVar.valueMultirange = "66";
    newOpVar.comment         = "Test Comment";
    newOpVar.direction       = LTXC::Uxi::OpVarDirection::Input;
    newOpVar.mode            = LTXC::Uxi::OpVarMode::Production;
    newOpVar.internal        = 0;

    // Push new operator variable in vector and call SetOpVars

    opVars.push_back(newOpVar);

    stateCallback->clear();

    programSession.SetOpVars(opVars);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::OpVarSet);

    // Retrieve the updated version of operator variable

    opVars = programSession.GetOpVars();

    // Verify that there are now two operator variables

    BOOST_TEST(opVars.size() == 2);

    //After verifying size, verify all values that were manually inputted utilizing BOOST

    BOOST_TEST(opVars[1].name == "testOpVarSave");
    BOOST_TEST(opVars[1].valueExpression == "66");
    BOOST_TEST(opVars[1].valueValue == "66");
    BOOST_TEST(opVars[1].valueMultivalue == "66");
    BOOST_TEST(opVars[1].valueMultirange == "66");
    BOOST_TEST(opVars[1].comment == "Test Comment");
    BOOST_CHECK(opVars[1].direction == LTXC::Uxi::OpVarDirection::Input);
    BOOST_CHECK(opVars[1].mode == LTXC::Uxi::OpVarMode::Production);
    BOOST_TEST(opVars[1].internal == 0);

    string saveFile = filesystem::current_path().string() + "/TestSave.una";
    error_code ec;
    filesystem::remove(saveFile, ec);
    //Test Save functionality
    programSession.Save(saveFile.c_str(), true);

    //Wait until Program has saved to continue forward
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramSaved);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramSaved));

    // Verify save functionality creates new file and added new operator variable

    std::ifstream ifs(saveFile);
    std::string   content((std::istreambuf_iterator<char>(ifs)),
                        (std::istreambuf_iterator<char>()));

    BOOST_TEST(ifs.good());
    // Find operator variable in __TestProg section
    BOOST_TEST(content.find(R"(__OperatorVariable[1] = testOpVarSave;)") != std::string::npos);
    // Find __Operatator variable and it's contents within the .una file
    BOOST_TEST(content.find(R"(__OperatorVariable testOpVarSave)") != std::string::npos);
    BOOST_TEST(content.find(R"(__Comment = "Test Comment";)") != std::string::npos);
    BOOST_TEST(content.find(R"(__Expression = __Expression { __String = "66"; })") != std::string::npos);
    BOOST_TEST(content.find(R"(__UserMode = Production;)") != std::string::npos);

    filesystem::remove(saveFile, ec);


    // End_Of_OpVar_Save_Test


    // Start_Of_Overlay_Test
    // FAPROCFIXME: Wait argument not implemented
    // programSession.Overlay("OverlayTest.uno", false, false, true, true);
    stateCallback->clear();
    programSession.Overlay("program_session/OverlayTest.uno", false, false, true, false);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramOverlayContinuing);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramOverlayContinuing));
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramReady));

    // End_Of_Overlay_Test

    // Start_Of_SetGetSelectedSites_Test

    stateCallback->clear();

    // First test portion: Grab selected sites and verify that site 1 is selected(true)
    auto siteSettings = programSession.GetSelectedSites();

    BOOST_TEST(siteSettings[1] == true);

    // Second test portion: Modify site 1 to false and update using ProgramSession::SetSelectedSites function.
    // Verify change is correct by grabbing the selected sites through the ProgramSession class and verify if false

    siteSettings[1] = false;

    programSession.SetSelectedSites(siteSettings);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::SelectedSitesChanged);

    siteSettings = programSession.GetSelectedSites();

    BOOST_TEST(siteSettings[1] == false);

    //Set site back to selected
    siteSettings[1] = true;
    programSession.SetSelectedSites(siteSettings);

    // End_Of_SetGetSelectedSites_Test

    // Start_Of_DatalogFilter_Test
    // ProgramSession::Set/GetBreak tests
    programSession.SetBreak(LTXC::Uxi::DatalogFilter::On);
    BOOST_CHECK(programSession.GetBreak() == LTXC::Uxi::DatalogFilter::On);
    programSession.SetBreak(LTXC::Uxi::DatalogFilter::Fail);
    BOOST_CHECK(programSession.GetBreak() == LTXC::Uxi::DatalogFilter::Fail);
    programSession.SetBreak(LTXC::Uxi::DatalogFilter::Off);
    BOOST_CHECK(programSession.GetBreak() == LTXC::Uxi::DatalogFilter::Off);


    programSession.SetTrace(LTXC::Uxi::DatalogFilter::On);
    BOOST_CHECK(programSession.GetTrace() == LTXC::Uxi::DatalogFilter::On);
    programSession.SetTrace(LTXC::Uxi::DatalogFilter::Fail);
    BOOST_CHECK(programSession.GetTrace() == LTXC::Uxi::DatalogFilter::Fail);
    programSession.SetTrace(LTXC::Uxi::DatalogFilter::Off);
    BOOST_CHECK(programSession.GetTrace() == LTXC::Uxi::DatalogFilter::Off);

    //LTXC::Uxi::DatalogFilter::Clear is not set to be used for SetOverride
    programSession.SetOverride(LTXC::Uxi::DatalogFilter::On);
    BOOST_CHECK(programSession.GetOverride() == LTXC::Uxi::DatalogFilter::On);
    programSession.SetOverride(LTXC::Uxi::DatalogFilter::Off);
    BOOST_CHECK(programSession.GetOverride() == LTXC::Uxi::DatalogFilter::Off);

    // Pre-defined Onfail in breakpoints
    auto breakpoints = programSession.GetBreakpointNames();
    BOOST_TEST(breakpoints.size() == 1);

    //Add another three breakpoints
    programSession.EnableBreakpoint("test", true);
    BOOST_TEST(programSession.IsBreakpointEnabled("test") == true);
    programSession.EnableBreakpoint("breakpoint", true);
    BOOST_TEST(programSession.IsBreakpointEnabled("breakpoint") == true);
    programSession.EnableBreakpoint("AnotherOne", true);
    BOOST_TEST(programSession.IsBreakpointEnabled("AnotherOne") == true);

    breakpoints = programSession.GetBreakpointNames();
    BOOST_TEST(breakpoints.size() == 4);

    BOOST_TEST(breakpoints[0] == "OnFail");
    BOOST_TEST(breakpoints[1] == "test");
    BOOST_TEST(breakpoints[2] == "breakpoint");
    BOOST_TEST(breakpoints[3] == "AnotherOne");

    // Unsets all the breakpoints
    programSession.SetBreak(LTXC::Uxi::DatalogFilter::Clear);

    BOOST_TEST(programSession.IsBreakpointEnabled("OnFail") == false);
    BOOST_TEST(programSession.IsBreakpointEnabled("test") == false);
    BOOST_TEST(programSession.IsBreakpointEnabled("breakpoint") == false);
    BOOST_TEST(programSession.IsBreakpointEnabled("AnotherOne") == false);

    // End_Of_DatalogFilter_Test

    // Start_Of_ExecuteFlow_Test
    stateCallback->clear();

    programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::OnStart, false);

    //Since ExecuteTestFlow on OnStart is like doing ProgramSession::Start(), see if we get a statecallback on ProgramRunDone
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramRunDone));

    // End_Of_ExecuteFlow_Test

    // Start_Of_Restart_Test

#ifdef FAPROCFIXME // Restart Wait argument not implemented
    stateCallback->clear();

    programSession.Start();
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);

    stateCallback->clear();

    programSession.Restart(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramStarting));

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramRunDone));
#endif

    //Another test but with wait bool to false
    stateCallback->clear();

    programSession.Start();
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramStarting));
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramRunDone));

    stateCallback->clear();
    programSession.Restart(false);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramStarting));
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramRunDone));

    // End_Of_Restart_Test

    // Rename program test
    stateCallback->clear();
    programSession.SetProgramName("NewProgramName");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
    BOOST_CHECK(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find("NewProgramName") != string::npos);

    // Start_Of_PerformanceState_Test

    // Verify all Performance State before making any changes
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceParameter) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceOverrideConfiguration) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceFlownodeSpecs) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceUseStoredStates) == false);
    if (isUxiNative()) // TODO: not working for U1909
        BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceShowAllExecTime) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformancePatternSequenceCache) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceTransientCurrentDetect) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceTransientVoltageDetect) == false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceTpaLoadFlag) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceBackgroundExecution) == true);

    //Set these to true
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceParameter, true);

    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTransientCurrentDetect, true);
    // Needs to be verified now since PerformanceTransientCurrentDetect and PerformanceTransientVoltageDetect cannot be set to true at the same time
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceTransientCurrentDetect) == true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTransientCurrentDetect, false);

    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceOverrideConfiguration, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceFlownodeSpecs, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceUseStoredStates, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceShowAllExecTime, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformancePatternSequenceCache, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTransientVoltageDetect, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTpaLoadFlag, true);

    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceBackgroundExecution, false);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceBackgroundExecution) == false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceBackgroundExecution, true);

    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceParameter) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceOverrideConfiguration) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceFlownodeSpecs) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceUseStoredStates) == true);
    if (isUxiNative()) // TODO: not working for U1909
        BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceShowAllExecTime) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformancePatternSequenceCache) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceTransientVoltageDetect) == true);
    BOOST_TEST(programSession.IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState::PerformanceTpaLoadFlag) == true);

    // restore performance states back to original values
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceParameter, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceOverrideConfiguration, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceFlownodeSpecs, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceUseStoredStates, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceShowAllExecTime, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformancePatternSequenceCache, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTransientCurrentDetect, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTransientVoltageDetect, false);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceTpaLoadFlag, true);
    programSession.EnablePerformanceState(LTXC::Uxi::PerformanceState::PerformanceBackgroundExecution, true);
    // End_Of_PerformanceState_Test

    // Start_Of_SetGetComment_Test
    programSession.SetComment(LTXC::Uxi::CommentType::CommentProgramComment, "Comment Program Comment");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentProgramComment) == "Comment Program Comment");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentSummaryComment, "Comment Summary Comment");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentSummaryComment) == "Comment Summary Comment");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentInitializationHeader, "Comment Initialize Header");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentInitializationHeader) == "Comment Initialize Header");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentProgramHeader, "Comment Program Header");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentProgramHeader) == "Comment Program Header");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentDatalogHeader, "Comment Datalog Header");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentDatalogHeader) == "Comment Datalog Header");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentDatalogComment, "Comment Datalog Comment");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentDatalogComment) == "Comment Datalog Comment");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentSummaryHeader, "Comment Summary Header");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentSummaryHeader) == "Comment Summary Header");

    programSession.SetComment(LTXC::Uxi::CommentType::CommentInitializationComment, "Comment Initialize Comment");
    BOOST_TEST(programSession.GetComment(LTXC::Uxi::CommentType::CommentInitializationComment) == "Comment Initialize Comment");

    // End_Of_SetGetComment_Test

    // Start_Of_GetLoadedSites_Test
    auto loadedSites = programSession.GetLoadedSites();
    //There are 4 sites in the program, indexed starting at one
    BOOST_TEST(loadedSites.size() == 5);

    // End_Of_GetLoadedSites_Test

    // Start_Of_SetGetFunctionFailcount_Test
    programSession.SetFunctionFailcount("12");
    BOOST_TEST(programSession.GetFunctionFailcount() == "12");

    // End_Of_SetGetFunctionFailcount_Test

    // Start_Of_SetGetCounter_Test

    int size = 3;
    for (int i = 0; i < size; ++i)
    {
        programSession.SetCounter(i, i * 2);
    }

    auto counters = programSession.GetCounters();

    for (int i = 0; i < size; ++i)
        BOOST_TEST(counters[i] == (i * 2));


    // End_Of_SetGetCounter_Test

    // Start_Of_Reset_Test

    stateCallback->clear();

    // TODO: We can't call Reset here without processing an error it causes
    // during program unload:
    // Warning: No hardware bin assigned.
    // Please return to Bin Spreadsheet to complete the assignments
    // SubFlowInstance: evDefaultReset__0
    // User file: 4gl/class/NewFlow/NewFlow_Stage3.cxx, Line: 1110, Statement: bin_tool
    // Internal file: 4gl/class/NewFlow/NewFlow_Stage3.cxx, Line: 1110

    //programSession.Reset();

    //isProgramResetting does not work. Would like to keep this here until it is up
    //stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramResetting);
    //BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramResetting));

    //stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramResetDone);
    //BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramResetDone));

    // End_Of_Reset_Test

    auto profiler = manager().profiler();
    BOOST_CHECK(profiler.GetMode() == LTXC::Uxi::ProfilerMode::ProfilerOff);
    profiler.SetMode(LTXC::Uxi::ProfilerMode::ProfilerTest);
    BOOST_CHECK(profiler.GetMode() == LTXC::Uxi::ProfilerMode::ProfilerTest);
    profiler.SetMode(LTXC::Uxi::ProfilerMode::ProfilerProgram);
    BOOST_CHECK(profiler.GetMode() == LTXC::Uxi::ProfilerMode::ProfilerProgram);

    std::string profilerPath = "/path/to/profiler/file.txt";
    profiler.SetPath(profilerPath);
    BOOST_CHECK(profiler.GetPath() == profilerPath);

    std::string profilerName = "profiler_instances_current";
    profiler.SetName(profilerName);
    BOOST_CHECK(profiler.GetName() == profilerName);

    bool statsEnabled = false;
    BOOST_CHECK(profiler.IsStatsEnabled() == statsEnabled);
    statsEnabled = true;
    profiler.EnableStats(statsEnabled);
    BOOST_CHECK(profiler.IsStatsEnabled() == statsEnabled);

    bool waveformEnabled = false;
    profiler.EnableAsciiWaveform(waveformEnabled);
    BOOST_CHECK(profiler.IsAsciWaveformEnabled() == waveformEnabled);
    waveformEnabled = true;
    profiler.EnableAsciiWaveform(waveformEnabled);
    BOOST_CHECK(profiler.IsAsciWaveformEnabled() == waveformEnabled);

    bool enableCSV = false;
    profiler.EnableCsv(enableCSV);
    BOOST_CHECK(profiler.IsCsvEnabled() == enableCSV);
    enableCSV = true;
    profiler.EnableCsv(enableCSV);
    BOOST_CHECK(profiler.IsCsvEnabled() == enableCSV);

    bool waveFormGeneration = false;
    BOOST_CHECK(profiler.IsWaveformObjectGenerationEnabled() == waveFormGeneration);
    waveFormGeneration = true;
    profiler.EnableWaveformObjectGeneration(waveFormGeneration);
    BOOST_CHECK(profiler.IsWaveformObjectGenerationEnabled() == waveFormGeneration);

    bool htmlSummaryEnabled = false;
    BOOST_CHECK(profiler.IsHtmlSummaryEnabled() == htmlSummaryEnabled);
    htmlSummaryEnabled = true;
    profiler.EnableHtmlSummary(htmlSummaryEnabled);
    BOOST_CHECK(profiler.IsHtmlSummaryEnabled() == htmlSummaryEnabled);

    int32_t sampleSize = 144;
    profiler.SetSampleSize(sampleSize);
    BOOST_CHECK(profiler.GetSampleSize() == sampleSize);

    uint32_t presentation = 0x12345678;
    profiler.SetPresentation(presentation);
    BOOST_CHECK(profiler.GetPresentation() == presentation);
}
// TODO !!! We need to somehow verify the tool actually opened and opened to the SimpleLevels object
// Right now, the tool opens briefly and is killed when utlrt unloads right afterward...
// This can cause a number of problems, crashes, etc from the tool or utlrt.
// Maybe we can override LTXPATH and open a UIPC tool we can monitor/kill on demand
/*
BOOST_AUTO_TEST_CASE(OpenToolTest)
{
    auto programSession = manager().programSession();

    //Verify IsChanged function returns false
    BOOST_TEST(programSession.IsChanged() == false);

    BOOST_TEST(programSession.OpenTool("levelsTool") == 0);
    BOOST_TEST(programSession.OpenObject("SimpleLevels") == 0);

    BOOST_TEST(programSession.IsChanged() == true);
}*/


BOOST_AUTO_TEST_SUITE_END()


class ProgramSessionFixture : public StartUnisonFixture
{
public:
    ProgramSessionFixture()
        : StartUnisonFixture("test_program/test.una")
    {
    }
};

BOOST_FIXTURE_TEST_SUITE(ProgramSessionRunningPausedTest, ProgramSessionFixture)

BOOST_AUTO_TEST_CASE(IsRunningPausedTest)
{
    stateCallback->clear();
 
    auto statePublisher = manager().statePublisher();
    auto programSession = manager().programSession();

    auto testerStateHistory = statePublisher.GetTesterStateHistory();

    BOOST_TEST(testerStateHistory.programName == "simple_flow");
    BOOST_TEST(testerStateHistory.isLoaded == true);
    BOOST_TEST(testerStateHistory.timestamp.seconds != 0);
    BOOST_TEST(testerStateHistory.timestamp.nanoseconds != 0);

    // grab old timestamp for later reference
    auto oldTimestamp = testerStateHistory.timestamp;

    // Start_Of_IsPaused_IsRunning_Test
    stateCallback->clear();

    //Verify that the program is currently not paused and not running
    programSession.Pause();

    // wait for callback
    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::TesterStateChanged));

    BOOST_TEST(programSession.IsPaused() == true);

    testerStateHistory = statePublisher.GetTesterStateHistory();
    BOOST_TEST(testerStateHistory.isRobotPaused == true);
    BOOST_TEST(testerStateHistory.isRobotPolling == false);

    stateCallback->clear();

    //Resume Program run
    programSession.Resume();

    // wait for callback
    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::TesterStateChanged));

    BOOST_TEST(programSession.IsPaused() == false);

    testerStateHistory = statePublisher.GetTesterStateHistory();
    BOOST_TEST(testerStateHistory.isRobotPaused == false);
    BOOST_TEST(testerStateHistory.isRobotPolling == false);

    //Run Program and Pause program
    //FlowEntryPoint::UserDef0 contains a critical error and will force the running program into a halt
    stateCallback->clear();

    BOOST_TEST(programSession.IsRunning() == false);

    testerStateHistory = statePublisher.GetTesterStateHistory();
    BOOST_TEST(testerStateHistory.isRunning == false);

    programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, false);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunning);

    //Verify that the program is running
    BOOST_TEST(programSession.IsRunning() == true);

    testerStateHistory = statePublisher.GetTesterStateHistory();
    BOOST_TEST(testerStateHistory.isRunning == true);

    stateCallback->clear();

    //wait for message to come through ProgramSessionCallback
    errorCallback->waitMessage();

    //Respond to button "click" so that the program run continues
    errorCallback->respond();

    //Wait until Program run is done to verify the program is no longer running
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);

    BOOST_TEST(programSession.IsRunning() == false);

    testerStateHistory = statePublisher.GetTesterStateHistory();
    BOOST_TEST(testerStateHistory.isRunning == false);

    // Test ExecuteFlow Wait parameter
    if (isUxiNative())
    {
        // Invalid params
        BOOST_CHECK_THROW(programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::NotEntryPoint, true), LTXC::Uipc::RemoteException);
        BOOST_CHECK_THROW(programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::NotEntryPoint, false), LTXC::Uipc::RemoteException);

        stateCallback->clear();
        errorCallback->readyForNextMessage();
        // Run the execute wait in a background thread
        auto runInThread = std::async([&](){
            programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, true);
        });
        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunning);
        BOOST_CHECK_THROW(programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::NotEntryPoint, true), LTXC::Uipc::RemoteException);
        BOOST_CHECK_THROW(programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, false), LTXC::Uipc::RemoteException);
        BOOST_CHECK_THROW(programSession.ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, true), LTXC::Uipc::RemoteException);
        errorCallback->waitMessage();
        // Make sure the async background thread did not exit before being done
        BOOST_CHECK(runInThread.wait_for(100ms) == std::future_status::timeout);
        errorCallback->respond();
        runInThread.get();
        BOOST_TEST(programSession.IsRunning() == false);
        stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
    }

    // Clear the main error log:
    errorCallback->clearLog();

    //Unload the test program using the fixture
    unloadProgram();

    //Wait for the statecallback for programunloaded and verify through statecallback.  Could also probably verify through TesterSession::IsLoaded()
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramUnloaded);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramUnloaded));

    bool done = false;
    while (!done)
    {
        if (manager().programServerUp())
            usleep(100000);
        else
            done = true;
    }

    // after program is finished unloading, verify data is defaulted in tester state history
    testerStateHistory = statePublisher.GetTesterStateHistory();
    BOOST_TEST(testerStateHistory.isLoaded == false);
    BOOST_TEST(testerStateHistory.programName == "");
    BOOST_TEST(testerStateHistory.timestamp.seconds != 0);
    BOOST_TEST(testerStateHistory.timestamp.nanoseconds != 0);

    // reference old timestamp to see if the values have changed
    BOOST_TEST(testerStateHistory.timestamp.seconds != oldTimestamp.seconds);
    BOOST_TEST(testerStateHistory.timestamp.nanoseconds != oldTimestamp.nanoseconds);
    // End_Of_IsPaused_IsRunning_Test
}

// BOOST_AUTO_TEST_CASE(ProgramAbortLoadTest)
// {
//     // TODO: Disabling this test for now. Unison sometimes crashes in abort load.
//     // There's nothing we can do to fix that and it's not a fault with this code.
//     return;

//     while (!manager().testerSession().IsReady())
//         usleep(100000);

//     BOOST_TEST(manager().testerSession().IsReady() == true);

//     stateCallback->clear();

//     loadProgram("SimpleTest.una");

//     //Instead of waiting for the program to finish loading, abort the program
//     //Cannot receive program session until the program has begun loading or runtime error will occur
//     bool done = false;
//     while (!done)
//     {
//         if (!manager().programServerUp())
//             usleep(100000);
//         else
//             done = true;
//     }

//     BOOST_TEST(manager().programServerUp() == true);

//     auto programSession = manager().programSession();

//     programSession.AbortLoad();

//     //Wait for the statecallback for programunloaded and verify through statecallback.  Could also probably verify through TesterSession::IsLoaded()
//     stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoadAborted);
//     BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoadAborted));
// }

BOOST_AUTO_TEST_SUITE_END()
