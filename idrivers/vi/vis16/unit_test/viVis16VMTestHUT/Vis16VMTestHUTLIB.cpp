//-----------------------------------------------------------------------------
// viVis16LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the vis16 driver when it is used to connect
// the vis16 in Volt Meter mode (DriveI 0, MeasureV). This test verifies the new properties
// to connect the vis16 pins which are not already connected into voltmeter mode, and disconnect
// the pins that were connected by the connect.
//
// This is a 1 site program.which uses the VIS16 PPMU loadboard. Only 2 pins are used which
// are connected to VI_1 and VI_2. These pins are wired together. We will drive on the even
// channel and measure the voitage on the odd channel.
//
//     Unison       Resistor
//     Channels     Values
//     ----------------------------------
//     1,             50  Ohms (2 channels are tied together for ganged by 2)
//     2              

//     Pins        Unison Channels
//     -------------------------------
//     pin1         1
//     pin2         2

//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <cmath>
// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "WFFid.hxx"

// debug tool
#include "unit_test/LtxUtso.h"
#include "TestProg.hxx"

extern  void    EV_BreakPoint (const char *name);

#define ENABLE_SEQ_TESTING
//#define DEBUGGING
//#define DEBUG_MEASURE_CURRENT_SCALAR

using namespace std;
using namespace LTXC;
using namespace Core;

#define TEST_VmMode 1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

extern bool LtxSoftwareUnitTest;

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  bool isPHX = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
                                const StringS ExtraMessage, const TMResultM result_break)
{
    StringS finalMessage = "  "+TestName+" "+MethodMessage+": At "+ExtraMessage;
    StringS eventString = " test ";
    IntS Zero = 0;
      
    if ( EventName.Find("OnFail") == Zero )
        eventString = " fail ";
    else if ( EventName.Find("AfterSetup") == Zero )
        eventString = " setup ";
    else if ( EventName.Find("AfterPreset") == Zero )
        eventString = " preset ";

    finalMessage = finalMessage+eventString;
      
    if ( result_break != UTL_VOID )
    {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            finalMessage = finalMessage + "Site" + (IntS)siteItr.GetValue() + ":" + result_break[*siteItr] + " ";
    }

    // For next line and extra information for test methods themselves.
    finalMessage = finalMessage+"\n"+"   ";

    return finalMessage;
}

  //--------------------------------------------------------------------------
  std::string TestName(const std::string& prettyFunction)
  {
      size_t colons = prettyFunction.find("::");
      if (colons == std::string::npos)
          return "::";
      size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
      size_t end = colons - begin;
      return prettyFunction.substr(begin, end);
  }



  class TestMsg 
  {
  private:
      const std::string _test;

  public:
      TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
          std::cout << "Start! TEST(" << _test << ")" << std::endl;
      }
  };


}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
}

//--------------------------------------------------------------------------------------


TMResultM MeasureVoltageVMMode(const PinML& VIS16VMPins, 
                               const PinML& VIS16DrivePins, 
                               const FloatS& ForceV1, 
                               const FloatS& IClamps, 
                               const FloatS& ForceV2,
                               const LimitStruct& VM1Limit, 
                               const LimitStruct& VM2Limit)
{
    IMPORT_UT_CONTEXT();
    TMResultM test_result = TM_PASS;
    TMResultM local_result = TM_PASS;
    PinML allPins = VIS16DrivePins+VIS16VMPins;
    int numPins = allPins.GetNumPins();

    // disconnect all pins to start
    VI.Disconnect(allPins);
    
    // connect the drive pins 
    VI.Connect(VIS16DrivePins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(VIS16DrivePins, VI_FORCE_V, ForceV1, ForceV1, IClamps);
    VI.SetMeasureIRange(VIS16DrivePins, IClamps);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(VIS16DrivePins));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(VIS16VMPins));
    
    // connect that pins to measure voltage in VoltMaeter mode
     {
         VI.Connect(VIS16VMPins, VI_TO_DUT, VI_MODE_LOCAL);
         VI.Force(VIS16VMPins, VI_FORCE_I, 0_uA, 1_uA, 5_V);
         VI.Gate(VIS16VMPins, VI_GATE_ON);
     }
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(VIS16VMPins));


    // turn the gate on for the drive pins
    VI.Gate(VIS16DrivePins, VI_GATE_ON);


    FloatM1D VMPinsResultRef1;
    FloatM1D VMPinsResultRef2;

    FloatM VMPinsSimulatedValue(0.0);
    VI.SetMeasureVRange(VIS16VMPins, ForceV1);
    VI.SetMeasureSamples(VIS16VMPins, 100);
    VI.MeasureVAverage(VIS16VMPins, VMPinsResultRef1, VMPinsSimulatedValue);
    LimitStruct NonConstVM1Limit(VM1Limit);
    local_result = DLOG.ValueLS(VIS16VMPins, VMPinsResultRef1, NonConstVM1Limit);
    test_result = DLOG.AccumulateResults(test_result, local_result);
    if (RunTime.BreakpointActive("AfterTest"))  {
        StringS eventStr = "AfterTest";
        RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,__FUNCTION__,"After VIS16VMPins Force1",local_result));
    }

    // modify the force voltage value
    VI.ForceV(VIS16DrivePins, ForceV2);
    VI.MeasureVAverage(VIS16VMPins, VMPinsResultRef2, VMPinsSimulatedValue);
    LimitStruct NonConstVM2Limit(VM2Limit);
    local_result = DLOG.ValueLS(VIS16VMPins, VMPinsResultRef2, NonConstVM2Limit);
    test_result = DLOG.AccumulateResults(test_result, local_result);
    if (RunTime.BreakpointActive("AfterTest"))  {
        StringS eventStr = "AfterTest";
        RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,__FUNCTION__,"After VIS16VMPins Force2",local_result));
    }


    // Turn off the drive pins
    VI.Gate(VIS16DrivePins, VI_GATE_OFF_LOZ);

    // disconnect measure pins 
    VI.Disconnect(VIS16VMPins);

    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(VIS16VMPins));


    // Mersure the values after connecting using the SureTest connect property

    // connect all the pins that were disconnect into Voltmeter mode
    UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");
    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, allPins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, FloatM1D(numPins,3), FloatM1D(numPins,-2)));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(VIS16VMPins));
    
    // turn the gate on for the drive pins
    VI.Gate(VIS16DrivePins, VI_GATE_ON);
    VI.Force(VIS16DrivePins, VI_FORCE_V, ForceV1, ForceV1, IClamps);


    FloatM1D VMPinsResult;
    VI.SetMeasureVRange(VIS16VMPins, ForceV1);
    VI.SetMeasureSamples(VIS16VMPins, 100);
    VI.MeasureVAverage(VIS16VMPins, VMPinsResult, VMPinsSimulatedValue);
    local_result = DLOG.ValueLS(VIS16VMPins, VMPinsResult, NonConstVM1Limit);
    test_result = DLOG.AccumulateResults(test_result, local_result);
    CHECK_CLOSE(VMPinsResultRef1,VMPinsResult, 1e-3);

    
    if (RunTime.BreakpointActive("AfterTest"))  {
        StringS eventStr = "AfterTest";
        RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,__FUNCTION__,"After VIS16VMPins Force1",local_result));
    }

    // nodify the force voltage value
    VI.ForceV(VIS16DrivePins, ForceV2);
    VI.MeasureVAverage(VIS16VMPins, VMPinsResult, VMPinsSimulatedValue);
    local_result = DLOG.ValueLS(VIS16VMPins, VMPinsResult, NonConstVM2Limit);
    test_result = DLOG.AccumulateResults(test_result, local_result);
    CHECK_CLOSE(VMPinsResultRef2, VMPinsResult, 1e-3);

    if (RunTime.BreakpointActive("AfterTest"))  {
        StringS eventStr = "AfterTest";
        RunTime.Breakpoint(eventStr,(StringS)FormatBreakpointMessage(RunTime.GetActiveTest().GetName(),eventStr,__FUNCTION__,"After VIS16VMPins Force2",local_result));
    }

    // Turn off the drive pins
    VI.Gate(VIS16DrivePins, VI_GATE_OFF_LOZ);

    // disconnect pins that we connected
    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, allPins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(VIS16VMPins));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(VIS16DrivePins));
    
    // disconnect the drive pins
    VI.Disconnect(VIS16DrivePins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(VIS16DrivePins));


    return (test_result);
    
}


// The test checks  implementation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect disconnected pins in VI_MODE_VM (VI1/VIS16 VI_FORCE_I with force value = 0)
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to disconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
#if TEST_VmMode
TEST(VmMode)
{

    TestMsg tm(__PRETTY_FUNCTION__);

    PinML VIS16VMPins("VIS16VMPins");
    PinML VIS16DrivePins("VIS16DrivePins");

    const LimitStruct VM1Limit("VIS16_VM_100mV");
    const LimitStruct VM2Limit("VIS16_VM_200mV"); 

    TMResultM test_result = TM_PASS;

    VI.Initialize(VIS16VMPins+VIS16DrivePins);
    
    test_result = MeasureVoltageVMMode(VIS16VMPins, VIS16DrivePins, 100_mV, 10_mA, 200_mV, VM1Limit, VM2Limit);
    CHECK_EQUAL(TM_PASS, test_result);

    const LimitStruct VM1Limit2("VIS16_VM_2V");
    const LimitStruct VM2Limit2("VIS16_VM_1V"); 

    test_result = MeasureVoltageVMMode(VIS16VMPins, VIS16DrivePins, 2_V, 100_mA, 1_V, VM1Limit2, VM2Limit2);
    CHECK_EQUAL(TM_PASS, test_result);
}
#endif
