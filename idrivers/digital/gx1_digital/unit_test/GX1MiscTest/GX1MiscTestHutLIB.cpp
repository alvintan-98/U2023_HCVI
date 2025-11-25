//-----------------------------------------------------------------------------
// digital GX1MiscTestLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <limits>
#include "support_lib/gx_digital/waveform_compile/GX_WFCompiler.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "PHX_GX1.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace std;
using namespace GX;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;

extern void EV_BreakPoint(const char *);

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();


  FloatM1D& VarigateFloatM1D(FloatM1D& v) {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      SITE site = (*siter);
      for (int i = 0; i < v.GetSize(); ++i)
        v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
    }
    return v;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  //  const char *pinGroup= "DataPins";
  // const char *pinGroup= "PG1a";  // adapter AutoConfig_SlotNSeg1Site1_SlotNSeg2Site2_SlotNSeg3Site3
  const char *pinGroup= "pinGroup1"; // adapter my_lb
  const char *pinGroup1a= "pinGroup1a"; // adapter my_lb
  const char *pinGroup1b= "pinGroup1b"; // adapter my_lb

} // namespace

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

#if 0
TEST(Defaults)
{
  // run both on simulator and tester
  cout << "----------- TEST(Defaults) ------" << endl;
  PinML pins(pinGroup);

  CHECK(pins.Valid());

  //Connect
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

  // Pin Modes
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));
  CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

  //Drive State
  CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

  // Levels
  CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}
#endif


TEST(Connect)
{
  cout << "----------- TEST(Connect) ------" << endl;
  PinML pins(pinGroup);

  DigitalDrvModeM1D drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.SetDriveMode(pins, drvMode);
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

  DigitalDrvModeM1D driveMode(pins.GetNumPins());
  driveMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
  driveMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
  driveMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
  driveMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

  DigitalLoadModeM1D loadMode(pins.GetNumPins());
  loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
  loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);

  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

  /*    Connect/Disconnetct set LoadMode for all pins to OFF state
   call to DriverMode set LoadMode to OFF and vice-versa
   It is temporally  restriction in implementation (gx1_digital_pin_mode.cpp)
   */
  //CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

  DIGITAL.SetDriveMode(pins, driveMode);
  CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));

  // make sure previous mode should be restored.
  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));

  // Disconnect all
  DIGITAL.Disconnect(pins, DIGITAL_ALL_PATHS);
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

  // Check connected state on a per pin basis
  PinM p1 = pins[0];
  DIGITAL.Connect(p1, DIGITAL_DCL_TO_DUT);
  PinM p2 = pins[1];
  DIGITAL.Disconnect(p2, DIGITAL_DCL_TO_DUT);
  PinM p3 = pins[2];
  DIGITAL.Connect(p3, DIGITAL_DCL_TO_DUT);
  PinM p4 = pins[3];
  DIGITAL.Disconnect(p4, DIGITAL_ALL_PATHS);

  CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p1, DIGITAL_DCL_TO_DUT));
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p2, DIGITAL_DCL_TO_DUT));
  CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p3, DIGITAL_DCL_TO_DUT));
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p4, DIGITAL_DCL_TO_DUT));

  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(Pin_Modes)
{
  cout << "----------- TEST(Pin_Modes) ------" << endl;

  PinML pins(pinGroup);
  CHECK(pins.Valid());

  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

  DigitalDrvModeM1D drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.SetDriveMode(pins, drvMode);
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

  drvMode[SITE_1] = DIGITAL_DRV_MODE_LOW;
  drvMode[SITE_2] = DIGITAL_DRV_MODE_HIGH;
  drvMode[SITE_3] = DIGITAL_DRV_MODE_OFF;

  DIGITAL.SetDriveMode(pins, drvMode);
  CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));

  DigitalCmpModeM1D cmpMode(pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
  DIGITAL.SetCompareMode(pins, cmpMode);
  CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));

  cmpMode[SITE_1] = DIGITAL_CMP_MODE_MASK;
  DIGITAL.SetCompareMode(pins, cmpMode);
  CHECK_EQUAL(cmpMode, DIGITAL.GetCompareMode(pins));

  DigitalLoadModeM1D loadMode(pins.GetNumPins(), DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

  loadMode[SITE_1] = DIGITAL_LD_MODE_VTT;
  loadMode[SITE_3] = DIGITAL_LD_MODE_VTT;
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

  drvMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
  drvMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
  drvMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
  drvMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

  loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
  loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
  loadMode.SetValue(3, DIGITAL_LD_MODE_VTT);

  DIGITAL.SetDriveMode(pins, drvMode);
  DIGITAL.SetLoadMode(pins, loadMode);

  CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

  DIGITAL.SetLoadMode(pins, loadMode);
  DIGITAL.SetDriveMode(pins, drvMode);

  CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

  drvMode.SetValue(0 ,DIGITAL_DRV_MODE_ON);        //SPR 186294 
  drvMode.SetValue(1 ,DIGITAL_DRV_MODE_ON);
  drvMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
  drvMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

  DIGITAL.SetDriveMode(pins, drvMode);

  CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));

  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
}


TEST(DrvMode_ComparState)
{

  cout <<  "----------- TEST(DrvMode_ComparState) ------" << endl;

  DigitalCmpStateM1D ExpectedCmpState;
  DigitalCmpStateM1D CmpState;
  TMResultM resultM;

  PinML pins (pinGroup);
  int size = pins.GetNumPins();

  double lvl[] = {2.5, 0.4, 2.2, 0.5};
  enum  {VIH=0,VIL,VOH,VOL};

  FloatM1D vih(size, lvl[VIH]),vil(size, lvl[VIL]);
  FloatM1D voh(size, lvl[VOH]), vol(size,lvl[VOL]);

  DIGITAL.SetVihVil(pins,vih, vil);
  DIGITAL.SetVohVol(pins,voh, vol);

  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

  DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);

  ExpectedCmpState.Resize(pins.GetNumPins());

  // Check _CMP_STATE_HIGH ;
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
  ExpectedCmpState = DIGITAL_CMP_STATE_HIGH;

  DIGITAL.ReadCompareState (pins, CmpState, ExpectedCmpState);
  CHECK_EQUAL(ExpectedCmpState,CmpState);
  Breakpoint("After_ReadCompareState");

  resultM = DIGITAL.TestCompareState (pins, ExpectedCmpState, TM_PASS);
  CHECK_EQUAL (TM_PASS, resultM );


  // Check Float state:  signal>vol and  signal< voh
  DIGITAL.SetVih(pins,voh-0.1); //change vih = 2.1; vil=0.4, Voh= 2.2 Vol= 0.5
  ExpectedCmpState = DIGITAL_CMP_STATE_FLOAT;
  DIGITAL.ReadCompareState (pins, CmpState, ExpectedCmpState);
  CHECK_EQUAL(ExpectedCmpState,CmpState);
  resultM = DIGITAL.TestCompareState (pins, ExpectedCmpState, TM_PASS);
  CHECK_EQUAL (TM_PASS, resultM );

  DIGITAL.SetVih(pins,vih); //restore vih

  //Check Reverse state: signal>voh and signal<vol
  DIGITAL.SetVol(pins,vih+0.1);  //vih = 2.5; vil=0.4, voh= 2.2 change vol= 2.6
  ExpectedCmpState = DIGITAL_CMP_STATE_REVERSE;
  DIGITAL.ReadCompareState (pins, CmpState, ExpectedCmpState);
  CHECK_EQUAL(ExpectedCmpState,CmpState);
  resultM = DIGITAL.TestCompareState (pins, ExpectedCmpState, TM_PASS);
  CHECK_EQUAL (TM_PASS, resultM );

  DIGITAL.SetVol(pins,vol); // restore vol

  // Check _CMP_STATE_LOW;
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
  ExpectedCmpState = DIGITAL_CMP_STATE_LOW;

  DIGITAL.ReadCompareState (pins, CmpState, ExpectedCmpState);
  CHECK_EQUAL(ExpectedCmpState,CmpState);

  resultM = DIGITAL.TestCompareState (pins, ExpectedCmpState, TM_PASS);
  CHECK_EQUAL (TM_PASS, resultM );

  // Check Mixed states -   all pins are low, but pin[1] is High
  DIGITAL.SetDriveMode(pins[1], DIGITAL_DRV_MODE_HIGH);

  for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    ExpectedCmpState[*si1][1] = DIGITAL_CMP_STATE_HIGH;

  DIGITAL.ReadCompareState (pins, CmpState, ExpectedCmpState);
  CHECK_EQUAL(ExpectedCmpState,CmpState);

  resultM = DIGITAL.TestCompareState (pins, ExpectedCmpState, TM_PASS);
  CHECK_EQUAL (TM_PASS, resultM );

/*
  // Generating TM_FAIL for Pin[Site_2][1]
  ExpectedCmpState[SITE_2][1] = DIGITAL_CMP_STATE_LOW;
  resultM = DIGITAL.TestCompareState (outPins, ExpectedCmpState, TM_PASS);
  CHECK_EQUAL (TM_PASS, resultM[SITE_1] );
  CHECK_EQUAL (TM_FAIL, resultM[SITE_2] );
*/

  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

}



// Test Load Mode, including serialization iterators and "current clamp" settings using IRange
TEST(LoadMode)
{
  PinML pins(pinGroup);
  cout << "----------- TEST(LoadMode) ------" << endl;
//  cout << "The pin group is " << pins << endl;
  DigitalLoadModeM1D loadMode(pins.GetNumPins());

  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

//  cout << "Test 1, all 4 pins parallel" << endl;
  loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
  CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins));

//  cout << "Test 2, turn off 2 pins" << endl;
  loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

//  cout << "Test 3, turn off other 2 pins" << endl;
  loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

//  cout << "Test 4, serialize 2 pins by site, 2 pins parallel" << endl;
  loadMode[SITE_1][0] = DIGITAL_LD_MODE_RLOAD;
  loadMode[SITE_1][1] = DIGITAL_LD_MODE_RLOAD;
  loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

//  cout << "Test 5, turn them all off, should serialize 2 pins due to cached values, other 2 pins should not change" << endl;
  loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

//  cout << "Test 6, all 4 pins on. Should be parallel again" << endl;
  FloatM1D rlv(pins.GetNumPins(), 950.00);
  FloatM1D exp_rlv(pins.GetNumPins(),1000.00);

  DIGITAL.SetRlv (pins, rlv);
  loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
  CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), 1e-9);

//  cout << "Test 7, turn them all off, should be parallel" << endl;
  loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

//  cout << "Test 8, all 4 pins on. Should be parallel writes - min Value" << endl;
  rlv = 80.0;
  exp_rlv = 680.00;
  DIGITAL.SetRlv (pins, rlv);
  loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
  CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

//  cout << "Test 9, all 4 pins on. Should be multiple writes due to rlv being different" << endl;
  rlv.SetValue(0, 780.0);
  exp_rlv.SetValue(0, 820.0);
  DIGITAL.SetRlv (pins, rlv);
  loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
  CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

//  cout << "Test 10, turn them all off, should still serialize" << endl;
  loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
  loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

//  cout << "Test 11, all 4 pins on. Should be parallel again" << endl;
  rlv = 910.0;
  exp_rlv = 1000.0;

  DIGITAL.SetRlv (pins, rlv);
  loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
  loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetLoadMode(pins, loadMode);
  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
  CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

//  cout << "Test 12, all 4 pins on. Should be parallel again" << endl;
  rlv = 4500.0;
  exp_rlv = 4200.0;

  DIGITAL.SetRlv (pins, rlv);
  DIGITAL.SetLoadMode(pins, loadMode);

  CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
  CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());
  
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

}


TEST(Levels)
{

  PinML pins(pinGroup);
  cout << "----------- TEST(Levels) ------" << endl;

  FloatM1D high(pins.GetNumPins(), 2 V);
  FloatM1D low(pins.GetNumPins(), 1 V);

  DIGITAL.SetVihVil(pins, high, low);
  CHECK_CLOSE(high, DIGITAL.GetVih(pins), 0.01);
  CHECK_CLOSE(low, DIGITAL.GetVil(pins), 0.01);

  VarigateFloatM1D(high);
  VarigateFloatM1D(low);

  high[SITE_1] = 1.5;
  DIGITAL.SetVihVil(pins, high, low);
  CHECK_CLOSE(high, DIGITAL.GetVih(pins), 0.01);
  CHECK_CLOSE(low, DIGITAL.GetVil(pins), 0.01);

  high = 1.5;
  low = 1;

  DIGITAL.SetVohVol(pins, high, low);
  CHECK_CLOSE(high, DIGITAL.GetVoh(pins), 0.01);
  CHECK_CLOSE(low, DIGITAL.GetVol(pins), 0.01);

  VarigateFloatM1D(high);
  VarigateFloatM1D(low);

  DIGITAL.SetVohVol(pins, high, low);
  CHECK_CLOSE(high, DIGITAL.GetVoh(pins), 0.01);
  CHECK_CLOSE(low, DIGITAL.GetVol(pins), 0.01);

  FloatM1D vref(pins.GetNumPins(), 2.5 V);

  DIGITAL.SetVref(pins, vref);
  CHECK_CLOSE(vref, DIGITAL.GetVref(pins), 0.01);

  VarigateFloatM1D(vref);
  DIGITAL.SetVref(pins, vref);
  CHECK_CLOSE(vref, DIGITAL.GetVref(pins), 0.01);

  // Change instument mode: HISPEED
  DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HISPEED");

  // Make sure there is no error for setting the VIL at the lower limit
  DIGITAL.SetVil(pins, 0.0 V);
  // Make sure VIL read back value is within single LSB
  FloatM1D pinVilLevels_0V = DIGITAL.GetVil(pins);
  FloatM1D VilLowLimit(pins.GetNumPins(), (0.0 - DRL_REF_VAL_LSB));
  FloatM1D VilHighLimit(pins.GetNumPins(), (0.0 + DRL_REF_VAL_LSB));
  TMResultM VilTMResultLocal = DLOG.Value(pins, pinVilLevels_0V, VilLowLimit, VilHighLimit, "V", "TEST(Levels) - HS Vil 0V", UTL_VOID, UTL_VOID, 1000);
  CHECK_EQUAL(TM_PASS, VilTMResultLocal);
  if (RunTime.BreakpointActive("OnFail") && (VilTMResultLocal != TM_PASS))
    EV_BreakPoint("TEST(Levels) - HS Vil 0V - VilTMResultLocal");

  // Make sure there is no error for setting the VIH at the higher limit
  DIGITAL.SetVih(pins, 3.0 V);
  // Make sure VIH read back value is within single LSB
  FloatM1D pinVihLevels_3V = DIGITAL.GetVih(pins);
  FloatM1D VihLowLimit(pins.GetNumPins(), (3.0 - DRH_REF_VAL_LSB));
  FloatM1D VihHighLimit(pins.GetNumPins(), (3.0 + DRH_REF_VAL_LSB));
  TMResultM VihTMResultLocal = DLOG.Value(pins, pinVihLevels_3V, VihLowLimit, VihHighLimit, "V", "TEST(Levels) - HS Vih 3V", UTL_VOID, UTL_VOID, 2000);
  CHECK_EQUAL(TM_PASS, VihTMResultLocal);
  if (RunTime.BreakpointActive("OnFail") && (VihTMResultLocal != TM_PASS))
    EV_BreakPoint("TEST(Levels) - HS Vih 0V - VihTMResultLocal");

  // New iterate in a loop for 1000 time doing Save / Restore to ensrue there is no rounding error
  for (int ii = 0; ii < 1000; ++ii) {
    // Save the Vil value
    pinVilLevels_0V = DIGITAL.GetVil(pins);
    VilTMResultLocal = DLOG.Value(pins, pinVilLevels_0V, VilLowLimit, VilHighLimit, "V", "TEST(Levels) - HS Vil 0V (inside loop)", UTL_VOID, UTL_VOID, 3000);
    CHECK_EQUAL(TM_PASS, VilTMResultLocal);
    if (RunTime.BreakpointActive("OnFail") && (VilTMResultLocal != TM_PASS))
      EV_BreakPoint("TEST(Levels) - HS Vil 0V - VilTMResultLocal (inside loop)");
    // Restore the Vil value (should not result in HS/HV error due to rounding)
    DIGITAL.SetVil(pins, pinVilLevels_0V);

    // Save the Vih value
    pinVihLevels_3V = DIGITAL.GetVih(pins);
    VihTMResultLocal = DLOG.Value(pins, pinVihLevels_3V, VihLowLimit, VihHighLimit, "V", "TEST(Levels) - HS Vih 3V (inside loop)", UTL_VOID, UTL_VOID, 4000);
    CHECK_EQUAL(TM_PASS, VihTMResultLocal);
    if (RunTime.BreakpointActive("OnFail") && (VihTMResultLocal != TM_PASS))
      EV_BreakPoint("TEST(Levels) - HS Vih 0V - VihTMResultLocal (inside loop)");
  }
}

TEST(Pin_States)
{
  cout << "----------- TEST(Pin_States) ------" << endl;

  PinML pins(pinGroup);
  CHECK(pins.Valid());

  // Test Drive States
  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
  CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
  CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
  CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
  CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
  CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
  CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
  CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
  CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
  CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

  // Test Compare States
  DIGITAL.SetVihVil(pins, 2.5 V, 0.6 V);
  DIGITAL.SetVoh(pins, 2.0 V);
  DIGITAL.SetVref(pins, 1.5 V);
  CHECK_CLOSE( 1.5 V , DIGITAL.GetVref(pins), 0.01);

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);

  DigitalCmpStateM1D cmpState(pins.GetNumPins());
  DigitalCmpStateM1D expState(pins.GetNumPins());

  // DriveMode Pattern - DriveState Low - CompareState Low
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
  CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
  expState = DIGITAL_CMP_STATE_LOW;
  DIGITAL.ReadCompareState(pins, cmpState, expState);
  CHECK_EQUAL(expState, cmpState);

  TMResultM result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
  CHECK_EQUAL(TMResultM(TM_PASS), result);
  result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
  CHECK_EQUAL(TMResultM(TM_FAIL), result);

  // CompareStateSequential test
  FloatM1D delay(pins.GetNumPins(), 0.01);
  DigitalDrvStateM1D seqDrvState(pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
  result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
  CHECK_EQUAL(TMResultM(TM_PASS), result);

  // DriveMode Pattern - DriveState High - CompareState High
  DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
  CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
  expState = DIGITAL_CMP_STATE_HIGH;
  DIGITAL.ReadCompareState(pins, cmpState, expState);
  CHECK_EQUAL(expState, cmpState);

  result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
  CHECK_EQUAL(TMResultM(TM_FAIL), result);
  result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
  CHECK_EQUAL(TMResultM(TM_PASS), result);

  // CompareStateSequential test
  seqDrvState = DIGITAL_DRV_STATE_HIGH;
  result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
  CHECK_EQUAL(TMResultM(TM_PASS), result);

  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);

}


TEST(SetGetVref)
{
  cout << "----------- TEST(SetGetVref) ------" << endl;

  PinML pins(pinGroup);
  CHECK(pins.Valid());

  // Test SetVref

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetCompareMode(pins,DIGITAL_CMP_MODE_PATTERN);
  DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_VTT);
  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

  // Test Compare States with SetVref
  DIGITAL.SetVref(pins, 1.7 V);
  DIGITAL.SetVoh(pins, 1.5 V);
  DIGITAL.SetVol(pins, 0.4 V);
  CHECK_CLOSE( 1.7 V , DIGITAL.GetVref(pins), 0.01);

  DigitalCmpStateM1D cmpState(pins.GetNumPins());
  DigitalCmpStateM1D expState(pins.GetNumPins());

  expState = DIGITAL_CMP_STATE_HIGH;
  DIGITAL.ReadCompareState(pins, cmpState, expState);
  CHECK_EQUAL(expState, cmpState);

  DIGITAL.SetVref(pins, 0.2 V);
  CHECK_CLOSE( 0.2 V , DIGITAL.GetVref(pins), 0.01);

  expState = DIGITAL_CMP_STATE_LOW;
  DIGITAL.ReadCompareState(pins, cmpState, expState);
  CHECK_EQUAL(expState, cmpState);
  //Disconnect all -  end of tes
  DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_OFF);
  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
  TIME.Wait(0.05);


}

TEST(DrvConnectDisconnect)
{
  cout << "----------- TEST(DrvConnectDisconnect) ------" << endl;

  if (UTL_PROPERTY_MANAGER::GetSimulation()) {
    cout << "    Skipped. Only valid when run on hardware." << endl;
    return;
  }

  // Check Connect/Disconnect Driver
  PinML   pins(pinGroup);
  int pinsNum = pins.GetNumPins();
  FloatM voh = 2.5 V;
  FloatM1D Results(pinsNum);
  DIGITAL.SetVihVil(pins, voh, 0.4 V);

  // Test Digital Connect
  // Setting DIGITAL_DRV_MODE_HIGH
  DIGITAL.SetDriveMode(pins,DIGITAL_DRV_MODE_HIGH);
  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,Results,0.0);
  CHECK_CLOSE(voh, Results, 0.1);

//   Could not tested Disconnect of DUT of Driver
//   because the when DUT pin is disconnected it in HiZ state,
//   and measured voltage value could be any value
//   This test will work if pin is connected to ground trough resistor
//   VI connect/Disconnect will be removed then
  // Checking Digital Disconnect
  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
  VI.ForceV(pins,0.0);
//  DIGITAL.SetDriveMode(pins,DIGITAL_DRV_MODE_OFF);
//  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
  VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,Results,0.0);
  CHECK_CLOSE(0.0 V, Results, 0.1);
  VI.Disconnect(pins);

  // Checking Digital Connect
  DIGITAL.Connect(pins,DIGITAL_DCL_TO_DUT);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,Results,0.0);
  CHECK_CLOSE(voh, Results,  0.1);

  //Disconnect all -  end of test
  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
}


TEST(Instrument_Modes)
{
  // Testing that calibration for instrument mode setting is activated correctly
  // Set by HS_MODE register
  // In this case, the tolerance must be <= 0.01 for measured voltages, e.g. after SetVih
  // in other case the measured values will differ from given values ~ 0.07,
  // but this could not be checked by the test

  cout << "----------- TEST(Instrument_Modes) ------" << endl;

  if (UTL_PROPERTY_MANAGER::GetSimulation()) {
    cout << "    Skipped. Only valid when run on hardware." << endl;
    return;
  }

  PinML pins("pinGroup1");
  FloatM1D results(pins.GetNumPins());
  FloatM1D resultsNoCorrecteLevels(pins.GetNumPins());
  FloatM1D vih(pins.GetNumPins(), 2.5 V);

  // Note: the user must rewrite VIH.VIL and VREF
  // after changing the power mode to have correct levels

  DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetVih(pins,vih);

  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  // 1 change instument mode: HISPEED
  DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HISPEED");
  // measure incorrect levels
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,resultsNoCorrecteLevels,0.0);
  // rewrite VIH to measure the correct levels - see note above
  DIGITAL.SetVih(pins,vih);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,results,0.0);
  CHECK_CLOSE(vih,results, 0.03);
  CHECK(MATH.Abs(results-resultsNoCorrecteLevels) > 0.05);
  //  cout << "Measured voltages" << results << endl;

  // 2 change instument mode: HIVOLTAGE
  DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HIVOLTAGE");
  // measure incorrect levels
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,resultsNoCorrecteLevels,0.0);
  // rewrite VIH to measure the correct levels - see note above
  DIGITAL.SetVih(pins,vih);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,results,0.0);
  CHECK_CLOSE(vih,results, 0.03);
  // checking the difference between the corect and incorrect levels
  CHECK(MATH.Abs(results-resultsNoCorrecteLevels) > 0.05);

  // set to HISPEED mode for below TESTs
  DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HISPEED");
  DIGITAL.SetVih(pins,0);

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
}

TEST(Driver_Mode_HIGH_LOW)
{
  cout <<  "----------- TEST(Driver_Mode_HIGH_LOW) ------" << endl;

  if (UTL_PROPERTY_MANAGER::GetSimulation()) {
    cout << "    Skipped. Only valid when run on hardware." << endl;
    return;
  }

  PinML pins (pinGroup);
  int arrSize = pins.GetNumPins();

  FloatM1D results(arrSize);

  DigitalDrvModeM1D drvModeM1D(arrSize,DIGITAL_DRV_MODE_OFF);
  drvModeM1D[SITE_1][0]=DIGITAL_DRV_MODE_LOW;
  drvModeM1D[SITE_1][1]=DIGITAL_DRV_MODE_HIGH;
  drvModeM1D[SITE_1][2]=DIGITAL_DRV_MODE_HIGH;
  drvModeM1D[SITE_1][3]=DIGITAL_DRV_MODE_LOW;
  drvModeM1D[SITE_2][0]=DIGITAL_DRV_MODE_LOW;
  drvModeM1D[SITE_2][1]=DIGITAL_DRV_MODE_HIGH;
  drvModeM1D[SITE_2][2]=DIGITAL_DRV_MODE_OFF;
  drvModeM1D[SITE_2][3]=DIGITAL_DRV_MODE_LOW;
  drvModeM1D[SITE_3][0]=DIGITAL_DRV_MODE_HIGH;
  drvModeM1D[SITE_3][1]=DIGITAL_DRV_MODE_LOW;
  drvModeM1D[SITE_3][2]=DIGITAL_DRV_MODE_HIGH;
  drvModeM1D[SITE_3][3]=DIGITAL_DRV_MODE_OFF;

  double vih = 2.5;
  double vil = 0.5;

  double off_exp = 1;

  DIGITAL.SetVihVil(pins, vih, vil);
  DIGITAL.SetVref(pins, off_exp);                 // Applies to only pins which will be DRV_MODE_OFF
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT); // Applies to only pins which will be DRV_MODE_OFF

  DIGITAL.SetDriveMode(pins,drvModeM1D);
  DIGITAL.Connect(pins,DIGITAL_DCL_TO_DUT);

  VI.Disconnect(pins);

  FloatS timeout(0.1);
  VI.SetTimeout(timeout);
  VI.SetMeasureSamples(pins,10);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,results,0.0);
  DLOG.Value(pins, results, UTL_VOID, UTL_VOID, "V", "TEST(Driver_Mode_HIGH_LOW)) - Low, High, Off levels", UTL_VOID, UTL_VOID, 5000);
/*
  cout << "Measure Voltages :\n";
  for (int i = 0 ; i < results.GetSize(); i++) {
    cout << i << ":" << results[i] << "\n";
  }
*/
  for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
  {
    for (int i = 0; i < results[*si1].GetSize(); ++i )  {
      FloatS result = results[*si1][i];
      if ( drvModeM1D[*si1][i] == DIGITAL_DRV_MODE_LOW)
        CHECK_CLOSE(vil, result, 0.1);
      else if ( drvModeM1D[*si1][i] == DIGITAL_DRV_MODE_HIGH)
        CHECK_CLOSE(vih, result, 0.1);
      else if ( drvModeM1D[*si1][i] == DIGITAL_DRV_MODE_OFF)
        CHECK_CLOSE(off_exp, result, 0.1);
    }
  }

  FloatM1D answLow  (arrSize,vil);
  FloatM1D answHigh (arrSize,vih);
  FloatM1D answOff  (arrSize,off_exp);

  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);

  // Checking DIGITAL_DRV_MODE_LOW
  DIGITAL.SetDriveMode(pins,DIGITAL_DRV_MODE_LOW);
  DIGITAL.Connect(pins,DIGITAL_DCL_TO_DUT);

  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,results,0.0);
  DLOG.Value(pins, results, answLow - 0.1, answLow + 0.1, "V", "TEST(Driver_Mode_HIGH_LOW)) - Low levels", UTL_VOID, UTL_VOID, 6000);
  CHECK_ARRAY_CLOSE(answLow, results, arrSize, 0.1);
  Breakpoint("After_DIGITAL_DRV_MODE_LOW");

  // Checking DIGITAL_DRV_MODE_HIGH
  DIGITAL.SetDriveMode(pins,DIGITAL_DRV_MODE_HIGH);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,results,0.0);
  DLOG.Value(pins, results, answHigh - 0.1, answHigh + 0.1, "V", "TEST(Driver_Mode_HIGH_LOW)) - High levels", UTL_VOID, UTL_VOID, 7000);
  CHECK_ARRAY_CLOSE(answHigh, results, arrSize, 0.1);

  // Checking DIGITAL_DRV_MODE_OFF
  DIGITAL.SetDriveMode(pins,DIGITAL_DRV_MODE_OFF);
  VI.StartMeasure(pins,VI_MEASURE_V,VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins,results,0.0);
  DLOG.Value(pins, results, answOff - 0.1, answOff + 0.1, "V", "TEST(Driver_Mode_HIGH_LOW)) - Off levels", UTL_VOID, UTL_VOID, 8000);
  CHECK_ARRAY_CLOSE(answOff, results, arrSize, 0.1);

  // end of test  - disconnecting all
  DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
}

unsigned int TG_MODE_STB_ALL_WE = TG_MODE_STB_STB_WE | TG_MODE_STB_PRE_WE | TG_MODE_STB_STB_SEL_WE | TG_MODE_STB_DDS_STB_WE | TG_MODE_STB_FRCPTR_WE;
unsigned int PSR_MODE_STB_ALL_WE = PSR_MODE_STB_WFCAP_WE | PSR_MODE_STB_SYNC_WE | PSR_MODE_STB_TSU_WE | PSR_MODE_STB_MASK_WE;
unsigned int SET_MASK_PSR_MODE_STB = PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK;
unsigned int CLR_MASK_PSR_MODE_STB = PSR_MODE_STB_MASK_WE;
unsigned int SET_TSU_PSR_MODE_STB = PSR_MODE_STB_TSU_WE | PSR_MODE_STB_TSU;
unsigned int CLR_TSU_PSR_MODE_STB = PSR_MODE_STB_TSU_WE;
unsigned int SET_SYNC_PSR_MODE_STB = PSR_MODE_STB_SYNC_WE | PSR_MODE_STB_SYNC;
unsigned int CLR_SYNC_PSR_MODE_STB = PSR_MODE_STB_SYNC_WE;
unsigned int SET_WFCAP_PSR_MODE_STB = PSR_MODE_STB_WFCAP_WE | PSR_MODE_STB_WFCAP;
unsigned int CLR_WFCAP_PSR_MODE_STB = PSR_MODE_STB_WFCAP_WE;

static bool waitStatus(Core::Register &reg, const std::string &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    Cosmos::MicroSecDelay lvlDly;
    Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
    Core::HwStatus::TagPtr resetTag = reg.getTag(0).get();
    resetTag->append(Core::HwStatus::Event(reset, cmplStat), timeout); 
    lvlDly |= resetTag.get();
    lvlDly.wait();
    return reset->isClear();
}

static void SetLS(const UTL::PinML &pins, unsigned int psr_mode_stb)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(GX::GXDigitalSupport::GetGXHWAttrFilter());
    const LTXC::Core::Resource& iPinsRsrc = iPins.GetFilteredTesterBusResource();
    for (Core::SegmentRsrcIter segItr(iPinsRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(PSR_MODE_STB, psr_mode_stb);
    }
}

static bool CheckLS(const UTL::PinML &pins, unsigned int tg_mode_stb, unsigned int psr_mode_stb, int site_mask = 0xFFFF)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        if ((site_mask & (1 << (*it1).GetSite())) == 0)
            continue;
        reg.setResource((*it1).GetTesterBusResourceItem());
        if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
            status = false;
            fprintf(stdout, "Pin %4s, Channel %4d: Levels subsystem busy\n",
                    (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetInstance());
        }
        unsigned int tg_mode_stb_val = reg.read(TG_MODE_STB);
        unsigned int psr_mode_stb_val = reg.read(PSR_MODE_STB);
        bool local_status = true;
        if (tg_mode_stb_val != (tg_mode_stb & ~TG_MODE_STB_ALL_WE))
            local_status = false;
        if (psr_mode_stb_val != (psr_mode_stb & ~PSR_MODE_STB_ALL_WE))
            local_status = false;
        if (local_status == false) {
            status = false;
            fprintf(stdout, "Pin %4s, Channel %4d: TG_MODE_STB = 0x%08X (0x%08X), PSR_MODE_STB = 0x%08x (0x%08x)\n",
                    (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetInstance(),
                    tg_mode_stb_val, tg_mode_stb & ~TG_MODE_STB_ALL_WE,
                    psr_mode_stb_val, psr_mode_stb & ~PSR_MODE_STB_ALL_WE);
        }
    }
    return status;
}

TEST(PSR_MODE_STB)
{
    PinML pinsA(pinGroup1a);
    PinML pinsB(pinGroup1b);
    PinML pinsAB(pinGroup);
    cout << "----------- TEST(PSR_MODE_STB) ------" << endl;

    if (UTL_PROPERTY_MANAGER::GetSimulation()) {
        cout << "    Skipped. Only valid when run on hardware." << endl;
        return;
    }

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinML iPins = UTL_GetInternalPinML(pinsAB);
    iPins.SetFilter(GX::GXDigitalSupport::GetGXHWAttrFilter());
    const LTXC::Core::Resource& iPinsRsrc = iPins.GetFilteredTesterBusResource();

    // Test: Clear of all mode bits
    cout << "    Test: Clear of all mode bits ..." << endl;
    // Preset all the pins to an initial state
    for (Core::SegmentRsrcIter segItr(iPinsRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(TG_MODE_STB, TG_MODE_STB_ALL_WE);
        reg.write(PSR_MODE_STB, PSR_MODE_STB_ALL_WE);
    }
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: Individual Set/Clear
    cout << "    Test: Individual Set/Clear ..." << endl;
    SetLS(pinsA, SET_MASK_PSR_MODE_STB);                // Set MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is set for pinsA
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is set for pinsA
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is set for pinsA
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is set for pinsA
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check MASK is clear for pinsA

    SetLS(pinsA, SET_TSU_PSR_MODE_STB);                 // Set TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check TSU is clear for pinsA

    SetLS(pinsA, SET_SYNC_PSR_MODE_STB);                // Set SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check SYNC is clear for pinsA

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA (clearing already clear bit = NOP)
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check WFCAP is clear for pinsA

    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: MASK overwrite with other control (TSU, SYNC, WFCAP)
    cout << "    Test: MASK overwrite with other control (TSU, SYNC, WFCAP) ..." << endl;
    SetLS(pinsAB, SET_MASK_PSR_MODE_STB);               // Set MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is set for pinsAB

    SetLS(pinsA, SET_TSU_PSR_MODE_STB);                 // Set TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAF));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, SET_SYNC_PSR_MODE_STB);                // Set SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBB));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEB));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsAB, CLR_MASK_PSR_MODE_STB);               // Clear MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: TSU overwrite with other control (WFCAP)
    cout << "    Test: TSU overwrite with other control (WFCAP) ..." << endl;
    SetLS(pinsAB, SET_TSU_PSR_MODE_STB);                // Set TSU for pinsAB
    CHECK(CheckLS(pinsAB, 0x4926, 0xAE));               // Check TSU is set for pinsAB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEE));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB

    SetLS(pinsAB, CLR_TSU_PSR_MODE_STB);                // Clear TSU for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: SYNC overwrite with other control (WFCAP)
    cout << "    Test: SYNC overwrite with other control (WFCAP) ..." << endl;
    SetLS(pinsAB, SET_SYNC_PSR_MODE_STB);               // Set SYNC for pinsAB
    CHECK(CheckLS(pinsAB, 0x4926, 0xBA));               // Check SYNC is set for pinsAB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xFA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsAB, 0x4926, 0xBA));               // Check SYNC is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB

    SetLS(pinsAB, CLR_SYNC_PSR_MODE_STB);               // Clear SYNC for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: MASK overwrite with TSU which is overwritten by WFCAP
    cout << "    Test: MASK overwrite with TSU which is overwritten by WFCAP ..." << endl;
    SetLS(pinsAB, SET_MASK_PSR_MODE_STB);               // Set MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is set for pinsAB

    SetLS(pinsA, SET_TSU_PSR_MODE_STB);                 // Set TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAF));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEF));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAF));                // Check TSU is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4927, 0xAB));                // Check MASK is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsB, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsB
    CHECK(CheckLS(pinsB, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsB

    // Test: MASK overwrite with SYNC which is overwritten by WFCAP
    cout << "    Test: MASK overwrite with SYNC which is overwritten by WFCAP ..." << endl;
    SetLS(pinsAB, SET_MASK_PSR_MODE_STB);               // Set MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is set for pinsAB

    SetLS(pinsA, SET_SYNC_PSR_MODE_STB);                // Set SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBB));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xFB));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBB));                // Check SYNC is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is restored for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB
    SetLS(pinsB, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsB
    CHECK(CheckLS(pinsB, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsB

    // Test: TSU not overwritten by MASK, SYNC
    cout << "    Test: TSU not overwritten by MASK, SYNC ..." << endl;
    SetLS(pinsAB, SET_TSU_PSR_MODE_STB);                // Set TSU for pinsAB
    CHECK(CheckLS(pinsAB, 0x4926, 0xAE));               // Check TSU is set for pinsAB

    SetLS(pinsA, SET_MASK_PSR_MODE_STB);                // Set MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAF));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB

    SetLS(pinsA, SET_SYNC_PSR_MODE_STB);                // Set SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBE));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB

    SetLS(pinsAB, CLR_TSU_PSR_MODE_STB);                        // Clear TSU for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: SYNC not overwritten by MASK, TSU
    cout << "    Test: SYNC not overwritten by MASK, TSU ..." << endl;
    SetLS(pinsAB, SET_SYNC_PSR_MODE_STB);               // Set SYNC for pinsAB
    CHECK(CheckLS(pinsAB, 0x4926, 0xBA));               // Check SYNC is set for pinsAB

    SetLS(pinsA, SET_MASK_PSR_MODE_STB);                // Set MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBB));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB

    SetLS(pinsA, SET_TSU_PSR_MODE_STB);                 // Set TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBE));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB

    SetLS(pinsAB, CLR_SYNC_PSR_MODE_STB);               // Clear SYNC for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: WFCAP not overwritten by MASK, TSU, SYNC
    cout << "    Test: WFCAP not overwritten by MASK, TSU, SYNC ..." << endl;
    SetLS(pinsAB, SET_WFCAP_PSR_MODE_STB);              // Set WFCAP for pinsAB
    CHECK(CheckLS(pinsAB, 0x4925, 0xEA));               // Check WFCAP is set for pinsAB

    SetLS(pinsA, SET_MASK_PSR_MODE_STB);                // Set MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEB));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4925, 0xEA));                // Check WFCAP is still present for pinsB
    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4925, 0xEA));                // Check WFCAP is still present for pinsB

    SetLS(pinsA, SET_TSU_PSR_MODE_STB);                 // Set TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEE));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4925, 0xEA));                // Check WFCAP is still present for pinsB
    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4925, 0xEA));                // Check WFCAP is still present for pinsB

    SetLS(pinsA, SET_SYNC_PSR_MODE_STB);                // Set SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xFA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4925, 0xEA));                // Check WFCAP is still present for pinsB
    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4925, 0xEA));                // Check WFCAP is still present for pinsB

    SetLS(pinsAB, CLR_WFCAP_PSR_MODE_STB);              // Clear WFCAP for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    // Test: Out of order Set / Clear
    cout << "    Test: Out of order Set / Clear ..." << endl;
    SetLS(pinsAB, SET_MASK_PSR_MODE_STB);               // Set MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is set for pinsAB

    SetLS(pinsA, SET_TSU_PSR_MODE_STB);                 // Set TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAF));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xAE));                // Check TSU is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is set for pinsB

    SetLS(pinsAB, CLR_MASK_PSR_MODE_STB);               // Clear MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    SetLS(pinsAB, SET_MASK_PSR_MODE_STB);               // Set MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is set for pinsAB

    SetLS(pinsA, SET_SYNC_PSR_MODE_STB);                // Set SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBB));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4926, 0xBA));                // Check SYNC is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is set for pinsB

    SetLS(pinsAB, CLR_MASK_PSR_MODE_STB);               // Clear MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    SetLS(pinsAB, SET_MASK_PSR_MODE_STB);               // Set MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4927, 0xAB));               // Check MASK is set for pinsAB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEB));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_MASK_PSR_MODE_STB);                // Clear MASK for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is still present for pinsB

    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4927, 0xAB));                // Check MASK is set for pinsB

    SetLS(pinsAB, CLR_MASK_PSR_MODE_STB);               // Clear MASK for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    SetLS(pinsAB, SET_TSU_PSR_MODE_STB);                // Set TSU for pinsAB
    CHECK(CheckLS(pinsAB, 0x4926, 0xAE));               // Check TSU is set for pinsAB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEE));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB

    SetLS(pinsA, CLR_TSU_PSR_MODE_STB);                 // Clear TSU for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is still present for pinsB

    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xAE));                // Check TSU is set for pinsB

    SetLS(pinsAB, CLR_TSU_PSR_MODE_STB);                // Clear TSU for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB

    SetLS(pinsAB, SET_SYNC_PSR_MODE_STB);               // Set SYNC for pinsAB
    CHECK(CheckLS(pinsAB, 0x4926, 0xBA));               // Check SYNC is set for pinsAB

    SetLS(pinsA, SET_WFCAP_PSR_MODE_STB);               // Set WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xFA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB

    SetLS(pinsA, CLR_SYNC_PSR_MODE_STB);                // Clear SYNC for pinsA
    CHECK(CheckLS(pinsA, 0x4925, 0xEA));                // Check WFCAP is set for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is still present for pinsB

    SetLS(pinsA, CLR_WFCAP_PSR_MODE_STB);               // Clear WFCAP for pinsA
    CHECK(CheckLS(pinsA, 0x4924, 0xAA));                // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsA
    CHECK(CheckLS(pinsB, 0x4926, 0xBA));                // Check SYNC is set for pinsB

    SetLS(pinsAB, CLR_SYNC_PSR_MODE_STB);               // Clear SYNC for pinsAB
    CHECK(CheckLS(pinsAB, 0x4924, 0xAA));               // Check clear setting of MASK, TSU, SYNC, WFCAP for pinsAB
}

TEST(SYSConnectDisconnect)
{
    cout << "----------- TEST(SYSConnectDisconnect) ------" << endl;

    PinM  dmmPin("PinDmm");
    PinML digPins("pin1+pin4");

    FloatS vForce(1.0);
    FloatS viRange(1.1*vForce);
    FloatM vMeas(0.0);
    FloatM vMeasTol(0.2*vForce);
    const FloatS    dmmRange      (10);
    const FloatS    dmmResolution (10e-6);
    const UnsignedS dmmSamples    (10);

    DMM.Initialize       (dmmPin);
    DMM.SetMeasureSamples(dmmPin, dmmSamples);
    DMM.SetMeasureMode   (dmmPin, DMM_MODE_MEASURE_V);

    Sites savedSites = ActiveSites;
    for(int idx(0); idx<digPins.GetNumPins(); ++ idx) 
    {
        PinM digPin(digPins[idx]);

        for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) 
        {
            RunTime.SetActiveSites (*siter);

            SYS.DisconnectAll();

            // Needs to be setup before the SYS.Connect
            VI.Force  (digPin, VI_FORCE_V, vForce, viRange, 1_mA, 1_mA, -1_mA, UTL_VOID);
            VI.Connect(digPin, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate   (digPin, VI_GATE_ON);

            SYS.Connect (dmmPin ,SYS_PATH_INSTRUMENT,SYS_DMM_MODE_MEASURE_V, digPin, SYS_PATH_INSTRUMENT,SYS_VI_MODE_LOCAL );
            TIME.Wait(10_ms);

            DMM.Measure(dmmPin, dmmRange, dmmResolution, vMeas, vForce);
            CHECK_CLOSE(vForce, vMeas, vMeasTol);

            std::cout << "    Test: DMM.Measure"
                      << " pin " << digPin
                      << " site " << (*siter)
                      << " vForce " << vForce
                      << " vMeas " << vMeas
                      << std::endl;

            VI.Gate       (digPin, VI_GATE_OFF_LOZ);
            VI.Disconnect (digPin);
            SYS.DisconnectAll();
        }
        RunTime.SetActiveSites(savedSites);
    }
}

TEST(Initialize)
{
  PinML pins(pinGroup);
  cout << "----------- TEST(Initialize) ------" << endl;

  DIGITAL.SetVih(pins, 2.5 V);
  DIGITAL.SetVil(pins, 0.9 V);
  DIGITAL.SetVoh(pins, 2.3 V);
  DIGITAL.SetVref(pins, 1.7 V);

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
  DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);

  DIGITAL.Initialize(pins);

  //Connect
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

  // Pin Modes
  CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
  CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));

  // Drive State
  CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

  // Levels
  CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}

#if 0
TEST(DefaultsAtEndOfTest)
{
  // run both on simulator and tester
  cout << "----------- TEST(DefaultsAtEndOfTest) ------" << endl;
  PinML pins(pinGroup);
  CHECK(pins.Valid());

  //Connect
  CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

  // Pin Modes
  CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
  CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));
  CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

  //Drive State
  CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

  // Levels
  CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
  CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}
#endif
