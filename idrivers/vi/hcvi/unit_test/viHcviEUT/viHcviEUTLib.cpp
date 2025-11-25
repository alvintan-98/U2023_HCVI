/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "../viHcviUT.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include <functional>

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG0::CPIN;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace LTXC::UT_DEBUG;
using namespace HCVI_VI_UT;

#define USE_AUTO_RAILS 1 // set to 1 to enable auto rails during ForceV tests

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

  // false = skip test      true = run test
  bool DEF_TEST_OPTION(true);
  bool IsAdapterboard(DEF_TEST_OPTION);
  bool IsTestSystem(DEF_TEST_OPTION);
  bool IsTestNoop(DEF_TEST_OPTION);
  bool IsNegative(DEF_TEST_OPTION);
  bool IsInitialize(DEF_TEST_OPTION);
  bool IsConnectGate(DEF_TEST_OPTION);
  bool IsForceClamp(DEF_TEST_OPTION);
  bool IsForceV(DEF_TEST_OPTION);
  bool IsForceI(DEF_TEST_OPTION);
  bool IsVClamps(DEF_TEST_OPTION);
  bool IsIClamps(DEF_TEST_OPTION);
  bool IsAmmeterAndLoadCompensation(DEF_TEST_OPTION);
  bool IsMeasure(DEF_TEST_OPTION);
  bool IsWaveformTrigger(DEF_TEST_OPTION);
  bool IsTriggers(DEF_TEST_OPTION);
  bool IsMiscellaneous(DEF_TEST_OPTION);
  bool IsSYSConnect(DEF_TEST_OPTION);
  bool IsRailCoolDownDelay(DEF_TEST_OPTION);
  bool IsGangingConfiguration(DEF_TEST_OPTION);
  bool IsNegativePinTypeAndStaticGanging(DEF_TEST_OPTION);

  //Pins
  PinM  const pinMvoid (UTL_VOID);
  PinML const pinMempty;
  PinML const pinMLempty;
  PinML const pinMLvoid(UTL_VOID  );
  PinM  const pin1a    ("pin1a"   );
  PinM  const pin1b    ("pin1b"   );
  PinML const vi1      ("vi1"     );
  PinML const vi2      ("vi2"     );
  PinML const vi3      ("vi3"     );
  PinML const vi4      ("vi4"     );
  PinML const allViA   ("allViA"  );
  PinML const allViB   ("allViB"  );
  PinML const allVi    ("allVi"   );
  PinML const dmmPins  ("dmm_pin1");
  PinML const allViAB  ("allViAB" );
}

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
  PrintTestName(IsAdapterboard);
}

//------------------------------------------------------------------------------
// Test the SYS API's that return information specific to this instrument
//------------------------------------------------------------------------------
TEST(SysBoardInfo)
{
  PrintTestName(IsTestSystem);

  struct Test_SysInfo {
    int     slot;
    int     prefix;
    int     partNumber;
    StringS revision;
    int     variation;
  };

  // Test_SysInfo needs to match the unison_config
  std::vector<Test_SysInfo> const hcviSysInfo {
    {  3, 979, 2046, "GA", 0},
    {  4, 979, 2046, "AZ", 1},
    { 34, 979, 2046, "AZ", 0},
  };

  subTestHeader("GetHardwareType");
  for (auto const &info : hcviSysInfo) {
    BoolS slotValid(false);
    StringS1D hwTypeS1D;
    VERBOSE(hwTypeS1D = SYS.GetHardwareType(info.slot, slotValid));
    VERBOSE_CHECK_TRUE(slotValid);
    for (RStringS1DIter instr = hwTypeS1D.Begin(); ! instr.End(); ++instr) { // RStringS1DIter for read-only
      VERBOSE_CHECK_EQUAL(UTL_HWTYPE_HCVI, *instr);
    }
    VERBOSE_CHECK_EQUAL(1, hwTypeS1D.GetSize());
  }

  subTestHeader("TesterBoardInfo");
  for (auto const &info : hcviSysInfo) {
    BoolS slotValid(false);
    BoardInfoStruct boardInfo;
    VERBOSE(boardInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, info.slot, slotValid));
    VERBOSE_CHECK_TRUE(slotValid);
    VERBOSE_CHECK_EQUAL(UTL_BOARD_NAME_HCVI, boardInfo.PartName);
    VERBOSE_CHECK_EQUAL(info.partNumber, boardInfo.PartNumber);
    VERBOSE_CHECK_EQUAL(info.prefix, boardInfo.Prefix);
    VERBOSE_CHECK_EQUAL(info.revision, boardInfo.Revision);
    VERBOSE_CHECK_EQUAL("0", boardInfo.SerialNumber);
    VERBOSE_CHECK_EQUAL(info.variation, boardInfo.Variation);
  }
}

TEST(TestNoop)
{
  PrintTestName(IsTestNoop);

  // Wait API call to verify and ensure no crashes happen
  //PinM
  VERBOSE(VI.Wait(pinMvoid)); // noop
  VERBOSE(VI.Wait(pinMempty)); // noop
  VERBOSE(VI.SetRailsV(pin1a, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
  VERBOSE(VI.SetRailsV(pin1a, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  VERBOSE(VI.Wait(pin1a));
  //PinML
  VERBOSE(VI.SetRailsV(allVi, 0.0, 0.0, VI_RAILS_BALANCED));
  VERBOSE(VI.Wait(allVi));

  // ReadDutyCycleCredit API call to verify and ensure no crashes happen
  VERBOSE(VI.ReadDutyCycleCredit(pinMvoid)); // noop
  VERBOSE(VI.ReadDutyCycleCredit(pinMempty)); // noop
  VERBOSE(VI.ReadDutyCycleCredit(pin1a)); // single pin
  VERBOSE(VI.ReadDutyCycleCredit(allVi)); // multiple pins

  // SetConfig API call to verify and ensure no crashes happen
  VERBOSE(VI.SetConfig(pinMvoid, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // noop
  VERBOSE(VI.SetConfig(pinMempty, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // noop
  VERBOSE(VI.GetDynamicGangingEnable(pinMvoid)); // noop
  VERBOSE(VI.GetDynamicGangingEnable(pinMempty)); // noop
  VERBOSE(VI.GetDynamicGangingEnable(pin1a)); // single pin
  VERBOSE(VI.GetDynamicGangingEnable(allVi)); // multiple pins

  // GetMeasureTriggerDelay API call to verify and ensure no crashes happen
  VERBOSE_CHECK_CLOSE(pin1a, UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(allVi), 0.0);

  // Test Get API for Miscellaneous to verify and ensure no crashes happen
  VERBOSE(VI.GetChargeWaitThreshold(pinMvoid)); // noop
  VERBOSE(VI.GetChargeWaitThreshold(pinMempty)); // noop
  VERBOSE_CHECK_CLOSE(pin1a, UTL_VOID_VALUE, VI.GetChargeWaitThreshold(pin1a), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, UTL_VOID_VALUE, VI.GetChargeWaitThreshold(allVi), 0.0);
  VERBOSE(VI.GetKelvinAlarmThreshold(pinMvoid)); // noop
  VERBOSE(VI.GetKelvinAlarmThreshold(pinMempty)); // noop
  VERBOSE_CHECK_CLOSE(pin1a, UTL_VOID_VALUE, VI.GetKelvinAlarmThreshold(pin1a), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, UTL_VOID_VALUE, VI.GetKelvinAlarmThreshold(allVi), 0.0);
  VERBOSE(VI.GetSource(pinMvoid)); // noop
  VERBOSE(VI.GetSource(pinMempty)); // noop
  VERBOSE_CHECK_EQUAL(pin1a, UTL_VOID_VALUE, VI.GetSource(pin1a));
  VERBOSE_CHECK_EQUAL(allVi, UTL_VOID_VALUE, VI.GetSource(allVi));

  // ReadAlarms API call to verify and ensure no crashes happen
  VERBOSE(VI.ReadAlarms(pinMvoid)); // noop
  VERBOSE(VI.ReadAlarms(pinMempty)); // noop
  VERBOSE(VI.ReadAlarms(pinMLvoid)); // noop
  VERBOSE(VI.ReadAlarms(pinMLempty)); // noop
  VERBOSE(VI.ReadAlarms(pinMvoid, UTL_VOID)); // noop
  VERBOSE(VI.ReadAlarms(pinMempty, UTL_VOID)); // noop
  VERBOSE(VI.ReadAlarms(pinMLvoid, UTL_VOID)); // noop
  VERBOSE(VI.ReadAlarms(pinMLempty, UTL_VOID)); // noop
  VERBOSE(VI.ReadAlarms(pin1a, UTL_VOID)); // noop
  VERBOSE(VI.ReadAlarms(allVi, UTL_VOID)); // noop
  VERBOSE(VI.ReadAlarms(pin1a)); // single pin
  VERBOSE(VI.ReadAlarms(allVi)); // multiple pins
  VERBOSE(VI.ReadAlarms(pin1a, VI_ALARM_NONE)); // single pin
  VERBOSE(VI.ReadAlarms(allVi, VI_ALARM_NONE)); // multiple pins
}

TEST(Negative)
{
  PrintTestName(IsNegative);
  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());
  const StringS syncRef("SyncRefTrigOutShared1ToallVi");
  FloatM1D const floatM1Dvoid(UTL_VOID);
  StringS SeqName ("MySequence");
  const PinM dmmPin("dmm_pin1");
  StringS FocusCalName("MyCalibrationContext");
  IntS const intSvoid(UTL_VOID);

  subTestHeader("Test supported API's with illegal parameters to verify the generated error messages");
  {
    subTestHeader("GangingConfigurationNegative");
    {
      NEGATIVE(VI.EnableDynamicGanging(allViA));
      NEGATIVE(VI.DisableDynamicGanging(allViA));
      NEGATIVE(VI.SetConfig(allViA, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Regarding HCVI with VI.SetConfig(),  Config, MaxI, and MaxV are required parameters.
      NEGATIVE(VI.SetConfig(allViA, UTL_VOID, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX)); // Regarding HCVI with VI.SetConfig(),  Config, MaxI, and MaxV are required parameters.
      NEGATIVE(VI.SetConfig(allViA, VIConfigModeS(VI_CONFIG_PULSED), UTL_VOID, HCVI_VOLTAGE_MAX)); // Regarding HCVI with VI.SetConfig(),  Config, MaxI, and MaxV are required parameters.
      NEGATIVE(VI.SetConfig(allViA, VIConfigModeS(VI_CONFIG_PULSED), HCVI_CURRENT_MAX, UTL_VOID)); // Regarding HCVI with VI.SetConfig(),  Config, MaxI, and MaxV are required parameters.

      VERBOSE(VI.Connect(allViA, VI_TO_DUT, VI_MODE_REMOTE));
      NEGATIVE(VI.SetConfig(pin1a, VI_CONFIG_PULSED, HCVI_CURRENT_MAX * 2, HCVI_VOLTAGE_MAX)); // It is not allowed to do dynamic ganging while the pin is not disconnected.
      NEGATIVE(VI.SetConfigIndependent(allViA)); // It is not allowed to set pins independent while the pin is not disconnected.
      VERBOSE(VI.Disconnect(allViA));
      VERBOSE(VI.Gate(allViA, VI_GATE_ON));
      NEGATIVE(VI.SetConfig(pin1a, VI_CONFIG_PULSED, HCVI_CURRENT_MAX * 2, HCVI_VOLTAGE_MAX)); // It is not allowed to do dynamic ganging while the pin is not in gate off state.
      NEGATIVE(VI.SetConfigIndependent(allViA)); // It is not allowed to set pins independent while the pin is not in gate off state.
      VERBOSE(VI.Gate(allViA, VI_GATE_OFF_LOZ));

      //TODO: Verify SetConfig is not allowed to set to continuous mode while the pin is in high current rail mode
    }

    subTestHeader("Connect Gate Negative");
    {
      const VIConnectPathM pathVoidM(UTL_VOID);
      const VIConnectPathM pathInvalidM(static_cast<VI_CONNECT_PATH>(-1));
      const VIConnectPathM pathToDutM(VI_TO_DUT);
      const VIConnectModeM modeVoidM(UTL_VOID);
      const VIConnectModeM modeInvalidM(static_cast<VI_CONNECT_MODE>(-1));
      const VIConnectModeM modeLocalM(VI_MODE_LOCAL);
      const VIConnectModeM modeRemoveM(VI_MODE_REMOTE);
      const unsigned numPinsA(allViA.GetNumPins());

      NEGATIVE(VI.SetSwitchMode(allVi, VI_SWITCH_HOT));
      NEGATIVE(VI.Connect(allViA, pathVoidM, modeLocalM)); // Inconsistent pin and data sizes
      NEGATIVE(VI.Connect(allViA, pathInvalidM, modeLocalM)); // Inconsistent pin and data sizes
      NEGATIVE(VI.Connect(allViA, pathToDutM, modeVoidM)); // Inconsistent pin and data sizes
      NEGATIVE(VI.Connect(allViA, pathToDutM, modeInvalidM)); // Inconsistent pin and data sizes
      NEGATIVE(VI.Connect(allViA, VIConnectPathM(VI_TO_ABUS) , modeLocalM)); // Value out of range
      NEGATIVE(VI.Connect(allViA, VIConnectPathM(VI_LOOPBACK), modeRemoveM)); // Value out of range
      NEGATIVE(VI.Connect(allViA, pathToDutM, VIConnectModeM(VI_MODE_REMOTE_HIZ))); // Value out of range
      NEGATIVE(VI.Connect(allViA, pathToDutM, VIConnectModeM(VI_MODE_THROUGH))); // Value out of range
      NEGATIVE(VI.Connect(allViA, pathToDutM, VIConnectModeM(VI_MODE_DISCHARGE))); // Value out of range
      NEGATIVE(VI.Connect(allViA, VIConnectPathM1D(numPinsA, UTL_VOID), VIConnectModeM1D(numPinsA, VI_MODE_LOCAL))); // Inconsistent pin and data sizes
      NEGATIVE(VI.Connect(allViA, VIConnectPathM1D(numPinsA, VI_TO_DUT), VIConnectModeM1D(numPinsA, UTL_VOID))); // Inconsistent pin and data sizes
      NEGATIVE(VI.ConnectDZ(allViA, pathVoidM)); // Inconsistent pin and data sizes

      NEGATIVE(VI.Connect(allVi, VI_TO_DUT, VI_MODE_REMOTE)); // can't connect multiple ports at the same time

      VERBOSE(VI.SetMeasureVRange(allViA, 0.0)); // Setup the MeasureVrange
      NEGATIVE(VI.Connect(allViA, VI_TO_DUT, VI_MODE_VM)); // VClamp values should be within the MeasureVrange
      VERBOSE(VI.SetMeasureVRange(allViA, HCVI_MEASURE_VRANGE_DEF)); // Restore default MeasureVrange

      VERBOSE(VI.Connect(allViA, VI_TO_DUT, VI_MODE_VM));
      NEGATIVE(VI.Connect((allViAB+allViA), VI_TO_DUT, VI_MODE_REMOTE)); // Can't connect multiple ports at the same time
      NEGATIVE(VI.GetRemoteSenseMode(allViAB)); // Can't get RemoteSenseMode on portAB
      VERBOSE(VI.SetRemoteSenseMode(allViAB, VI_REMOTE_SENSE_NONE));
      NEGATIVE(VI.Connect(allViAB, VI_TO_DUT, VI_MODE_REMOTE)); // Can't connect VI_MODE_REMOTE unless at least one HS and one LS are closed
      NEGATIVE(VI.ConnectDZ(allViA, VI_MODE_LOCAL)); // In VM mode, the zero line should stay VI_MODE_REMOTE
      NEGATIVE(VI.Gate(allViA, VI_GATE_ON)); // It's not allowed to gate on in VI_MODE_VM
      //restore
      VERBOSE(VI.Disconnect(allViA));
      VERBOSE(VI.SetRemoteSenseMode(allViAB, VI_REMOTE_SENSE_DEFAULT));

      VERBOSE(VI.SetMeasureVRange(pin1a, 0.0)); //Setup the MeasureVrange
      NEGATIVE(VI.Gate(pin1a, VI_GATE_OFF_HIZ)); //VClamp values should be within the MeasureVrange
    }

    subTestHeader("Trigger Negative");
    {
      // Invalid Trigger Type
      const VI_TRIGGER_TYPE trigTypeInvalid(static_cast<VI_TRIGGER_TYPE>(-1));
      NEGATIVE(VI.ConnectMeasureTrigger(allVi, trigTypeInvalid, syncRef));
      NEGATIVE(VI.DisconnectMeasureTrigger(allVi, trigTypeInvalid));
      NEGATIVE(VI.ConnectSourceTrigger(allVi, trigTypeInvalid, syncRef));
      NEGATIVE(VI.DisconnectSourceTrigger(allVi, trigTypeInvalid));
      NEGATIVE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_GATE, syncRef));
      NEGATIVE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_GATE));
    }

    NEGATIVE(VI.Force(allVi, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, 0.0, 0.0, VI_FORCE_REMOVE)); // Max clamp must be greater than Min clamp

    VERBOSE(VI.Force(allVi, VI_FORCE_I, 0.0, 0.0, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE)); // Setup the measure IRange
    NEGATIVE(VI.Force(allVi, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, 0.0, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE)); // The measure IRange must be equal to or greater than IClamps
    VERBOSE(VI.Force(allVi, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE)); // recover the meausre IRange

    NEGATIVE(VI.Force(allVi, VI_FORCE_V, HCVI_VOLTAGE_MAX, HCVI_VOLTAGE_MAX, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE)); // The force V must be less than the rails V
    NEGATIVE(VI.Force(allVi, VI_FORCE_V, 2.5 + EPSILON, 2.5, HCVI_MEASURE_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE)); // The force V out of range

    NEGATIVE(VI.Force(allVi, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, 0.0, 0.0, VI_FORCE_REMOVE)); // Max clamp must be greater than Min clamp

    NEGATIVE(VI.Force(allVi, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_BAL_MAX + EPSILON, HCVI_RAILSV_BAL_MIN - EPSILON, VI_FORCE_REMOVE)); // The clamps V must be less than the rails V
    NEGATIVE(VI.Force(allVi, VI_FORCE_I, 500e-3 + EPSILON, 500e-3, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE)); // The force I out of range
    NEGATIVE(VI.Force(allVi, VI_FORCE_I, 500e-3, 500e-3, 10.0, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE));

    //VI.ForceV
    subTestHeader("ForceV Negative");
    {
      NEGATIVE(VI.ForceV(allVi, HCVI_VOLTAGE_MAX + 1.0)); //set invalid force voltage
      NEGATIVE(VI.ForceV(allVi, HCVI_VOLTAGE_MAX + 1.0, HCVI_VOLTAGE_MAX)); //set invalid force voltage
      NEGATIVE(VI.ForceV(allVi, 10.0, HCVI_VOLTAGE_MAX + 1.0)); //set invalid force range
      NEGATIVE(VI.ForceV(allVi, 10.0, 5.0)); //set force voltage out of force range
      NEGATIVE(VI.ForceV(allVi, HCVI_VOLTAGE_MAX)); //set force voltage out of rails range (manual rails)
      NEGATIVE(VI.ForceV(allVi, HCVI_VOLTAGE_MAX, HCVI_VOLTAGE_MAX)); //set force voltage out of rails range (manual rails)

      VERBOSE(VI.SetBandwidth(allVi, HCVI_BANDWIDTHV_MAX + 1.0)); //setup for invalid bandwidth
      NEGATIVE(VI.ForceV(allVi, 10.0)); //set invalid bandwidth for forceV
      NEGATIVE(VI.ForceV(allVi, 10.0, 10.0)); //set invalid bandwidth for forceV
      VERBOSE(VI.SetBandwidth(allVi, HCVI_BANDWIDTHV_MAX)); //restore to valid bandwidth
    }

    subTestHeader("ForceI Negative");
    {
      // TODO: enable if VI.SetConfig is available
      // VERBOSE(VI.SetConfig(testPins, HCVI_VOLTAGE_MAX, HCVI_CURRENT_MAX, VI_CONFIG_CONTINUOUS));
      // NEGATIVE(VI.ForceI(allVi, 0.5));      //test invalid config mode
      // NEGATIVE(VI.ForceI(allVi, 0.5, 0.5)); //test invalid config mode

      NEGATIVE(VI.ForceI(allVi, 40.0)); //test both invalid force, invalid range and 30A is available
      NEGATIVE(VI.ForceI(allVi, 40.0, 40.0)); //test both invalid force, invalid range and 30A is available
      NEGATIVE(VI.ForceI(allVi, 0.5, 0.005)); //test force current out of range

      //check clamps within measureVRange
      VERBOSE(VI.ForceV(allVi, 2.5, 2.5));       //setup to forceV so that we can change measureVrange below without triggering measureVrange error 
      VERBOSE(VI.SetMeasureVRange(allVi, 2.5));  //setup measureVrange
      VERBOSE(VI.SetClampsV(allVi, 5.0, -5.0));  //setup clamps
      NEGATIVE(VI.ForceI(allVi, 5.0));           //test voltage clamps out of measure V range
      NEGATIVE(VI.ForceI(allVi, 5.0, 5.0));      //test voltage clamps out of measure V range
      VERBOSE(VI.SetMeasureVRange(allVi, HCVI_MEASURE_VRANGE_DEF)); //restore measureVrange

      //check clamps with rail
      VERBOSE(VI.SetClampsV(allVi, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF)); // set to default clamps
      VERBOSE(VI.SetRailsV(allVi, 10.0, -10.0));  // setup rails
      NEGATIVE(VI.ForceI(allVi, 5.0));            // test voltage clamps out of rails range
      NEGATIVE(VI.ForceI(allVi, 5.0, 5.0));       // test voltage clamps out of rails range
      VERBOSE(VI.SetRailsV(allVi, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN)); // restore default rails
    }

    NEGATIVE(VI.ForceI(allVi, HCVI_CURRENT_MAX + LSB_FDAC_30A));
    NEGATIVE(VI.ForceI(allVi, HCVI_FI_DEF, HCVI_CURRENT_MAX + LSB_FDAC_30A));

    //VERBOSE(VI.SetConfig(allViA, VI_CONFIG_CONTINUOUS, HCVI_CON_CURRENT_DEF, HCVI_VOLTAGE_MAX)); // TODO enable when ganging is implemented
    //NEGATIVE(VI.Force(allViA, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE)); // Can't force I in continuous mode
    //VERBOSE(VI.SetConfig(allViA, VI_CONFIG_PULSED, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX));

    subTestHeader("ClampsI Negative");
    {
      VERBOSE(VI.ForceI(allVi, HCVI_FI_DEF, HCVI_IRANGE_DEF)); // Set ForceType to FI
      NEGATIVE(VI.SetClampsI(allVi,    0, -1000)); // ClampImin exceed pin type constraints range
      NEGATIVE(VI.SetClampsI(allVi, 1000,     0)); // ClampImax exceed pin type constraints range

      VERBOSE(VI.ForceV(allVi, HCVI_FV_DEF, HCVI_FVRANGE_DEF)); // Set ForceType to FV
      VERBOSE_CHECK_EQUAL(allVi, VI_FORCE_V, VI.GetForceType(allVi));

      NEGATIVE(VI.SetClampsI(allVi, 0.0, 0.0)); // Max clamp must be greater than Min clamp

      VERBOSE(VI.SetMeasureIRange(allVi, HCVI_IRANGE_DEF)); // using default MI range
      // 30A mode availability check for IClamps
      // current clamps out of MI range
      NEGATIVE(VI.SetClampsI(allViA, 6.0, -6.0));
    }

    subTestHeader("ClampsV Negative");
    {
      NEGATIVE(VI.SetClampsV(allVi,    0, -1000)); // ClampVmin exceed pin type constraints range
      NEGATIVE(VI.SetClampsV(allVi, 1000,     0)); // ClampVmax exceed pin type constraints range

      // VERBOSE(VI.SetConfig(allViA, HCVI_VOLTAGE_MAX, HCVI_CURRENT_MAX, VI_CONFIG_CONTINUOUS)); // TODO enable when ganging is implemented
      // NEGATIVE(VI.SetClampsV(allViA, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF)); // Can't set V clamps in continuous mode
      // VERBOSE(VI.SetConfig(allViA, HCVI_VOLTAGE_MAX, HCVI_CURRENT_MAX, VI_CONFIG_PULSED));

      VERBOSE(VI.ForceI(allVi, HCVI_FI_DEF, HCVI_IRANGE_DEF)); // Set ForceType to FI
      VERBOSE_CHECK_EQUAL(allVi, VI_FORCE_I, VI.GetForceType(allVi));

      NEGATIVE(VI.SetClampsV(allVi, 0.0, 0.0)); // Max clamp must be greater than Min clamp

      VERBOSE(VI.SetClampsV(allVi, 0.5, -0.5)); // set valid VClamps values
      VERBOSE(VI.SetMeasureVRange(allVi, 5.0));
      NEGATIVE(VI.SetClampsV(allVi, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF)); // voltage clamps out of MV range
      VERBOSE(VI.SetMeasureVRange(allVi, HCVI_MVRANGE_DEF)); // restore default MeasureVRange

      VERBOSE(VI.SetRailsV(allVi, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED)); // using default rails
      NEGATIVE(VI.SetClampsV(allVi, 30, -30)); // The voltage clamps are out of rails range

      VERBOSE(VI.ForceV(allVi, HCVI_FV_DEF, HCVI_FVRANGE_DEF)); // restore to default force type
      VERBOSE(VI.SetClampsV(allVi, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF)); // restore to default clamps
    }

    subTestHeader("RailsV Negative");
    {
      NEGATIVE(VI.SetRailsV(allVi, HCVI_VOLTAGE_MAX + 1, 0.0)); // Value out of range [0, 60]
      NEGATIVE(VI.SetRailsV(allVi, 0.0, HCVI_VOLTAGE_MIN - 1)); // Value out of range [-60, 0]

      NEGATIVE(VI.SetRailsV(allVi, 0.0, 0.0)); // The rails setting is invalid, Vmin >= Vmax
      NEGATIVE(VI.SetRailsV(allVi, 30, -30)); // The rails setting is invalid, the rails setting shall be in the range.

      // TODO : test slave pins when ganging is implemented
    }

    subTestHeader("Measure Negative");
    {
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_RAIL_MAX, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_RAIL_MIN, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_MS_DIFF, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_GROUND, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_THEVENIN, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_VCHARGE, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_V_SEQUENTIAL_LEAKAGE, VI_MEASURE_AVERAGE));
      NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE));

      NEGATIVE(VI.SetInvalidMeasureValue(allVi, UTL_FAIL_VALUE));
      NEGATIVE(VI.SetMeasureDelay(allVi, Higher(HCVI_MEASURE_DELAY_MAX)));
      NEGATIVE(VI.SetMeasureDelay(allVi, Lower (HCVI_MEASURE_DELAY_MIN)));

      NEGATIVE(VI.SetMeasureSamples(allVi, (HCVI_MEASURE_SAMPLES_MAX+1)));
      NEGATIVE(VI.SetMeasureSamples(allVi, (HCVI_MEASURE_SAMPLES_MIN-1) ));

      NEGATIVE(VI.SetMeasureVRange(allVi, Higher(HCVI_MVRANGE_MAX)));
      NEGATIVE(VI.SetMeasureVRange(allVi, Lower (HCVI_MVRANGE_MIN)));

      NEGATIVE(VI.SetSamplesAverageCount(allVi, (HCVI_SAMPLES_AVG_COUNT_MAX+1)));
      NEGATIVE(VI.SetSamplesAverageCount(allVi, (HCVI_SAMPLES_AVG_COUNT_MIN-1)));

      NEGATIVE(VI.SetMeasureIRange(allVi, Higher(HCVI_MEASURE_IRANGE_MAX)));
      NEGATIVE(VI.SetMeasureIRange(allVi, Lower (HCVI_MEASURE_IRANGE_MIN)));
      
      subTestHeader("ExtendedValidation Warning Test");
      {
        setExtendedValidation(true);
        // TODO:Enable when it need ExtendedValidation test
        // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
        //   VERBOSE(VI.ForceI(allVi, HCVI_FI_DEF, HCVI_IRANGE_DEF));
        //   NEGATIVE(VI.SetMeasureIRange(allVi, 0.0));
        VERBOSE(VI.SetSamplesAverageCount(allVi, 10)); // set more than 1 sample average count to trigger measure delay promotion
        FloatM1D resultM1D;
        NEGATIVE(VI.MeasureIAverage(allVi, resultM1D, FloatM(UTL_VOID))); // measure without gate on and measure delay has been promoted
        NEGATIVE(VI.MeasureVAverage(allVi, resultM1D, FloatM(UTL_VOID))); // measure without gate on and measure delay has been promoted
        FloatM2D resultM2D;
        NEGATIVE(VI.MeasureISamples(allVi, resultM2D, FloatM(UTL_VOID))); // measure without gate on and measure delay has been promoted
        NEGATIVE(VI.MeasureVSamples(allVi, resultM2D, FloatM(UTL_VOID))); // measure without gate on and measure delay has been promoted

        VERBOSE(VI.ClearMeasurements(allVi)); // clear should be called before StartMeasure
        NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE)); // measure delay has been promoted

        VERBOSE(VI.ClearMeasurements(allVi)); // clear should be called before StartMeasure
        NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_MEASURE_IRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF)); // measure delay has been promoted

        VERBOSE(VI.ClearMeasurements(allVi)); // clear should be called before StartMeasure
        NEGATIVE(VI.StartMeasure(allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF, 9)); // measure delay has been promoted
        
        VERBOSE(VI.ClearMeasurements(allVi));
        VERBOSE(VI.SetSamplesAverageCount(allVi, HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_DEF)); // restore the sample average count
        setExtendedValidation(false);
      }
    }

    subTestHeader("Bandwidth Negative");
    {
      // Inconsistent pin and data sizes
      NEGATIVE(VI.SetBandwidth(allVi, floatM1Dvoid));

      // Bandwidth frequency out of range
      // Bandwidth depends on force type, so set force type first
      VERBOSE(VI.ForceI(allVi, HCVI_FI_DEF, HCVI_IRANGE_DEF)); // FI
      NEGATIVE(VI.SetBandwidth(allVi, FloatM(HCVI_BANDWIDTH_MIN - 1)));
      NEGATIVE(VI.SetBandwidth(allVi, FloatM(HCVI_BANDWIDTHI_MAX + 1)));

      VERBOSE(VI.ForceV(allVi, HCVI_FV_DEF, HCVI_FVRANGE_DEF)); // FV
      NEGATIVE(VI.SetBandwidth(allVi, FloatM(HCVI_BANDWIDTH_MIN - 1)));
      NEGATIVE(VI.SetBandwidth(allVi, FloatM(HCVI_BANDWIDTHV_MAX + 1)));

      VERBOSE(VI.SetBandwidthV(allVi, VI_COMP_MIN_SETTLING_TIME, 100.0)); // Not supported api but should not cause any error
      NEGATIVE(VI.SetBandwidthFactors(allVi, 1.0, 1.0, 1.0));
    }

    subTestHeader("SysConnect Negative");
    {
      const Sites savedSites(ActiveSites); // save active sites
      RunTime.SetActiveSites(SITE_1); // use the 1st slot only
      NEGATIVE(SYS.Connect(allVi, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // multiple pins in same slot
      PinML pin2Slot = "pin1a+pin1a_shared";
      NEGATIVE(SYS.Connect(pin2Slot, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // multiple pins in different slo t

      NEGATIVE(SYS.Connect(pin1a, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_LOCAL,  dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // invalid mode: SYS_VI_MODE_LOCAL
      NEGATIVE(SYS.Connect(pin1a, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_REMOTE, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // invalid mode: SYS_VI_MODE_REMOTE
      NEGATIVE(SYS.Connect(pin1a, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_VM,     dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // invalid mode: SYS_VI_MODE_VM
      NEGATIVE(SYS.Connect(pin1a, SYS_PATH_INSTRUMENT,         SYS_VI_MODE_SE,     dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // invalid path: SYS_PATH_INSTR  UMENT

      VERBOSE(SYS.Connect(pin1b, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // set connection using 1st slot
      VERBOSE_CHECK_EQUAL(pin1b, CONNECT_ON, SYS.GetConnectState(pin1b)); // connection should be established
      RunTime.SetActiveSites(SITE_2); // swap to different slot 
      NEGATIVE(SYS.Connect(pin1b, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V)); // try to replace the previous connection using diff pin slot
      VERBOSE_CHECK_EQUAL(pin1b, CONNECT_OFF, SYS.GetConnectState(pin1b)); // no connection should be established
      RunTime.SetActiveSites(SITE_1); // swap to 1st slot
      VERBOSE_CHECK_EQUAL(pin1b, CONNECT_ON, SYS.GetConnectState(pin1b)); // verify previous connection is maintained

      RunTime.SetActiveSites(savedSites); // restore active sites
      VERBOSE(SYS.DisconnectAll()); // disconnect all connections
      VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, SYS.GetConnectState(allVi)); // verify all connections are cleared
    }
  }

  subTestHeader("EnableAutomaticRails(PinML)", 3);
  {
    VERBOSE(VI.EnableAutomaticRails(pinMLvoid)); // noop
    VERBOSE(VI.EnableAutomaticRails(pinMLempty)); // noop

    // set to high current 
    VERBOSE(VI.SetRailsV(pin1a, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
    NEGATIVE(VI.EnableAutomaticRails(pin1a)); // Auto rail enabling is not supported in High Current rail mode
    //restore
    VERBOSE(VI.SetRailsV(pin1a, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));

    // set to continuous
    VERBOSE(VI.SetConfig(pin1a, VI_CONFIG_CONTINUOUS, HCVI_CON_CURRENT_DEF, HCVI_VOLTAGE_MAX));
    NEGATIVE(VI.EnableAutomaticRails(pin1a)); // Auto rail enabling is not supported in continuous mode
    //restore
    VERBOSE(VI.SetConfigIndependent(pin1a));

    // TODO: enable below negative tests when ganging is implemented
    // VERBOSE(VI.SetConfig(pin1a, 60_V, 60_A)); // gang x2
    // NEGATIVE(VI.EnableAutomaticRails(testPins)); // It is not allowed to enable auto rails on non-master pin
    // // restore
    // VERBOSE(VI.SetConfigIndependent(pin1a));
  }

  // TODO: enable below tests when ReadAlarms is implemented
  // subTestHeader("ReadAlarms(PinM)", 3);
  // {
  //   VERBOSE(VI.ReadAlarms(pinMvoid)); // noop
  //   VERBOSE(VI.ReadAlarms(pinMempty)); // noop
  // }

  // TODO: enable below tests when ReadAlarms is implemented
  // subTestHeader("ReadAlarms(PinML)", 3);
  // {
  //   VERBOSE(VI.ReadAlarms(pinMLvoid)); // noop
  //   VERBOSE(VI.ReadAlarms(pinMLempty)); // noop
  // }

  // TODO: enable below tests when ReadAlarms is implemented
  // subTestHeader("ReadAlarms(PinM, IntS)", 3);
  // {
  //   VERBOSE(VI.ReadAlarms(pinMvoid, intSvoid)); // noop
  //   VERBOSE(VI.ReadAlarms(pinMempty, intSvoid)); // noop
  //   VERBOSE(VI.ReadAlarms(pin1a, intSvoid)); // noop
  // }

  // TODO: enable below tests when ReadAlarms is implemented
  // subTestHeader("ReadAlarms(PinML, IntS)", 3);
  // {
  //   VERBOSE(VI.ReadAlarms(pinMLvoid, intSvoid)); // noop
  //   VERBOSE(VI.ReadAlarms(pinMLempty, intSvoid)); // noop
  //   VERBOSE(VI.ReadAlarms(PinML(pin1a), intSvoid)); // noop
  // }

  // TODO: enable below tests when SetSource is implemented
  // subTestHeader("SetSource(PinML, VISourceS)", 3);
  // {
  //   // TODO: enable below tests when SetSource is implemented
  //   VISourceS const sourceSvoid(UTL_VOID);
  //   VERBOSE(VI.SetSource(pinMLvoid, sourceSvoid)); // noop
  //   VERBOSE(VI.SetSource(pinMLempty, sourceSvoid)); // noop
  //   NEGATIVE(VI.SetSource(pin1a, sourceSvoid)); // 
  //   NEGATIVE(VI.SetSource(pin1a, VI_SOURCE_VIS)); // 
  // }

  subTestHeader("Wait(PinM)", 3);
  {
    VIRailsModeM1D railsModeM1Dvoid(UTL_VOID);
    VERBOSE(VI.Wait(pinMvoid)); // noop
    VERBOSE(VI.Wait(pinMempty)); // noop
  }

  subTestHeader("Wait(PinML)", 3);
  {
    VIRailsModeM1D railsModeM1Dvoid(UTL_VOID);
    VERBOSE(VI.Wait(pinMLvoid)); // noop
    VERBOSE(VI.Wait(pinMLempty)); // noop
    // TODO: enable below negative tests when ganging is implemented
    // VERBOSE(VI.SetConfig(pin1a, HCVI_VOLTAGE_MAX, HCVI_CURRENT_MAX * 2, VI_CONFIG_PULSED)); // gang x2
    // NEGATIVE(VI.Wait(PinML("pin2a"))); // Unable to Wait for a non-master pin, pins contains non-master pin. 
    // VERBOSE(VI.SetConfigIndependent(pin1a));
  }

  subTestHeader("WaitForCharge(PinM)", 3);
  {
    VERBOSE(VI.WaitForCharge(pinMvoid)); // noop
    VERBOSE(VI.WaitForCharge(pinMempty)); // noop
    // TODO: enable below negative tests when ganging is implemented
    // VERBOSE(VI.SetConfig(pin1a, HCVI_VOLTAGE_MAX, HCVI_CURRENT_MAX * 2));
    // NEGATIVE(VI.WaitForCharge(PinM("pin2a"))); // including non-master pins
    // VERBOSE(VI.SetConfigIndependent(pin1a));
  }

  subTestHeader("WaitForCharge(PinML)", 3);
  {
    VERBOSE(VI.WaitForCharge(pinMLvoid)); // noop
    VERBOSE(VI.WaitForCharge(pinMLempty)); // noop
    // TODO: enable below negative tests when ganging is implemented
    // VERBOSE(VI.SetConfig(pin1a, HCVI_VOLTAGE_MAX, HCVI_CURRENT_MAX * 2));
    // NEGATIVE(VI.WaitForCharge(PinML("pin2a"))); // including non-master pins
    // VERBOSE(VI.SetConfigIndependent(pin1a));
  }

  // TODO: enable below negative tests when ganging is implemented
  // subTestHeader("Continuous mode, clamp limitations", 3);
  // {
  //   // A table illustrates above rules as below:
  //   // | continuous mode | FV < -0.1V | -0.1V <= FV <= 0.1V | FV > 0.1V |
  //   // | --------------- | ---------- | ------------------- | --------- |
  //   // | clampImax (A)   | 0 ~ 0.75   | 0 ~ 2.5             | 0 ~ 2.5   |
  //   // | clampImin (A)   | -2.5 ~ 0   | -2.5 ~ 0            | -0.75 ~ 0 |
  //   constexpr double vForceN1V (-1.0);
  //   constexpr double vForceP05V( 0.05);
  //   constexpr double vForce1V  ( 1.0);
  //   constexpr double clampMaxP75A(0.75);
  //   constexpr double clampMax2P5A(2.5);
  //   constexpr double clampMinNP75A(-0.75);
  //   constexpr double clampMinN2P5A(-2.5);
  //   constexpr double clampDelta(0.01); // to create out of range clamps
  //   VERBOSE(VI.SetConfig(allViA, VI_CONFIG_CONTINUOUS, HCVI_CON_CURRENT_MAX, HCVI_VOLTAGE_MAX));
  //   NEGATIVE(VI.Force(pins, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A + clampDelta, clampMinN2P5A)); // clampMax > 0.75A when FV < -0.1V
  //   NEGATIVE(VI.Force(pins, VI_FORCE_V, vForceN1V, vForceN1V, clampMax2P5A, clampMinN2P5A - clampDelta)); // clampMin < -2.5A when FV < -0.1V
  //   NEGATIVE(VI.Force(pins, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A + clampDelta, clampMinN2P5A)); // clampMax > 2.5A when -0.1V <= FV <= 0.1V
  //   NEGATIVE(VI.Force(pins, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A - clampDelta)); // clampMin < -2.5A when -0.1V <= FV <= 0.1V
  //   NEGATIVE(VI.Force(pins, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A + clampDelta, clampMinN2P5A)); // clampMax > 2.5A when FV > 0.1V
  //   NEGATIVE(VI.Force(pins, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A - clampDelta)); // clampMin < -0.75A when FV > 0.1V
  //   // restore
  //   VERBOSE(VI.SetConfig(allViA, VI_CONFIG_PULSED, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX));
  // }

  subTestHeader("Switch between 30A Rails mode and pos/neg/balanced Rails mode", 3);
  {
    struct RailsConst {
      double railsVmax;
      double railsVmin;
      VIRailsModeS railsMode;
    };
    const std::vector<RailsConst> railsConsts {
      // railsVmax         | railsVmin          | railsMode
      { HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE },
      { HCVI_RAILSV_NEG_MAX, HCVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE },
      { HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED },
    };
    const PinML testPinsA(allViA);
    const PinML testPinsB(allViB);
    const PinML testPinsAB(allViAB);

    auto restoreRails = [&](const PinML &pins, const double railMax, const double railMin) {
      VERBOSE(VI.SetRailsV(pins, railMax, railMin));
      VERBOSE(VI.Force(pins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, railMax, railMin));
      VERBOSE(VI.SetClampsI(pins, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF));
      VERBOSE(VI.SetMeasureIRange(pins, HCVI_MEASURE_IRANGE_DEF));
      VERBOSE(VI.ForceV(pins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
      VERBOSE(VI.SetMeasureVRange(pins, HCVI_MEASURE_VRANGE_DEF));
    };

    // pos/neg/bal Rails mode to 30A Rails mode
    //   1. must be pulse mode
    //   2. FV: value <= 4.5V range
    //   3. AWG busy = 0

    // from 30A Rails mode to pos/neg/bal Rails mode
    //   1. FI: value <= 5.0A, clampV within Rails mode range
    //   2. FV: clampI within 5A, value within Rails mode range
    //   3. AWG busy = 0
    for (const RailsConst &railsConst : railsConsts) {
      const double railsVmax(railsConst.railsVmax);
      const double railsVmin(railsConst.railsVmin);
      const VIRailsModeS railsMode(railsConst.railsMode);
      for (const PinML &testPins : { allViA, allViB } ) {
        const utl_IPinML iPins = UTL_GetInternalPinML(testPins);

        VERBOSE(VI.SetRailsV(testPins, railsConst.railsVmax, railsConst.railsVmin, railsConst.railsMode));
        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE)); // connect before switch to 30A Rails mode

        // pre-condition : pulse mode is the default

        VERBOSE(VI.SetConfig(testPins, VI_CONFIG_CONTINUOUS, HCVI_CON_CURRENT_DEF, HCVI_VOLTAGE_MAX));
        NEGATIVE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // High current rails mode is only available in pulse mode
        VERBOSE(VI.SetConfig(testPins, VI_CONFIG_PULSED, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX));

        VERBOSE(VI.SetRailsV(testPins, railsConst.railsVmax, railsConst.railsVmin, railsConst.railsMode));
        VERBOSE(VI.ForceV(testPins, railsConst.railsVmax));
        if (railsConst.railsVmax > HCVI_RAILSV_HC_MAX) {
          NEGATIVE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // force voltage value out of high current rail voltage range
        }

        VERBOSE(VI.ForceV(testPins, HCVI_RAILSV_HC_MAX));
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
        // cannot FV > HCVI_RAILSV_HC_MAX after 30A Rails mode
        NEGATIVE(VI.ForceV(testPins, HCVI_RAILSV_HC_MAX + 1.0)); // Force voltage out of rails range.
        restoreRails(testPins, railsVmax, railsVmin);

        // move AWG negative tests to HUT

        // If portA and portB are not simultaneously connected, an error is issued for any following conditions:
        //   - Config mode is not VI_CONFIG_PULSE
        //   - Directly force current over 15A or  below -15A using VI.Force() or VI.ForceI().
        //   - Directly force current with specified range of 30A using VI.Force() or VI.ForceI().
        //   - VI.PrepareWaveform() of a waveform with a value greater than 15A or less than -15A.
        //   - Force voltage with current clamp over 15A or  below -15A at execution time.
        //   - Measure with 30A range as specified in VI.SetMeasureIRange() or VI.StartMeasure().
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));

        VERBOSE(VI.SetClampsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        // VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
        NEGATIVE(VI.ForceI(testPins, HCVI_CURRENT_MAX)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.ForceI(testPins, HCVI_CURRENT_MIN)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF, HCVI_CURRENT_MAX)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_APPLY)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_APPLY)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_CONNECT)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_CONNECT)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        // gate on
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_ENABLE)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        // gate on
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_ENABLE)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_REMOVE)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE)); // restore
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_REMOVE)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE)); // restore
        // gate off Loz
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_DISABLE)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        // gate off Loz
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_DISABLE)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, UTL_VOID)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
        NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_MEASURE_VRANGE_DEF, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, UTL_VOID)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected

        // ramp wf with curve FI=[0,-30]
        const StringS wf1("wf1");
        const StringS wf2("wf2");
        VERBOSE(VI.Disconnect(testPins));
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // set 30A Rails mode
        VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF, HCVI_CURRENT_MAX)); // change force type to VI_FORCE_I
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN)); // set balanced rail, still FIRange=30A but any change will cause errors
        NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF)); // 30A mode setup is invalid, HighCurrent Rail is required
        VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF, 5.0));
        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.DefineRampWaveform(wf1, testPins, 0.0,  5.1, 10, VI_FORCE_I));
        VERBOSE(VI.DefineRampWaveform(wf2, testPins, 0.0, -5.1, 10, VI_FORCE_I));
        VERBOSE(VI.LoadWaveform(wf1));
        VERBOSE(VI.SetWaveformLoopCount(wf1, 0));
        VERBOSE(VI.SelectWaveform(wf1, testPins));
        NEGATIVE(VI.PrepareWaveform()); // 30A mode setup is invalid, HighCurrent Rail is required
        VERBOSE(VI.DeleteAllWaveforms()); // restore

        // measure IRange 30A
        NEGATIVE(VI.SetMeasureIRange(testPins, HCVI_CURRENT_MAX)); // 30A mode setup is invalid, HighCurrent Rail is required
        NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, HCVI_CURRENT_MAX, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF, UTL_VOID)); // 30A mode setup is invalid, HighCurrent Rail is required

        // restore
        VERBOSE(VI.Initialize(testPins));
      }
    }

    {
      VERBOSE(VI.SetClampsV(testPinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
      VERBOSE(VI.Connect(testPinsAB, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.SetRailsV(testPinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // set 30A Rails mode
      VERBOSE(VI.ForceI(testPinsAB, HCVI_CURRENT_MAX));
      VERBOSE(VI.Gate(testPinsAB, VI_GATE_ON));
      NEGATIVE(VI.Connect(testPinsA, VI_TO_DUT, VI_MODE_REMOTE)); // Cannot only connect portA or portB when high current mode is setup
      VERBOSE(VI.Disconnect(testPinsAB));
      VERBOSE(VI.Connect(testPinsAB, VI_TO_DUT, VI_MODE_REMOTE));
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      utl_IPinML const ipins(UTL_GetInternalPinML(testPinsAB));
      Core::Resource allRsrc;
      for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        const Core::ResourceItem& rsrcItem(pinItr->GetTesterBusResourceItem());
        allRsrc += rsrcItem;
      }
      Core::HWContext::ResourcePusher push(hwc, allRsrc);
      CalConnect::connectBoardCalBusToBackplane(hwc, CalConnect::CAL_HF | CalConnect::CAL_LF);
      NEGATIVE(VI.Disconnect(testPinsAB)); // 30A mode setup is invalid, either connect portAB and set rails to HighCurrent or disconnect DUT and open calHF and calLF

      // switch to pos/neg/balanced from HC Rails mode
      VERBOSE(VI.Connect(testPinsAB, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.SetRailsV(testPinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // set 30A Rails mode
      VERBOSE(VI.ForceI(testPinsAB, HCVI_CURRENT_MAX));
      NEGATIVE(VI.SetRailsV(testPinsAB, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED)); //force current value out of valid current range of VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, and VI_RAILS_BALANCED

      VERBOSE(VI.Force(testPinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_CURRENT_MAX, HCVI_CURRENT_MIN)); // set clampI > 5A in HC mode
      NEGATIVE(VI.SetRailsV(testPinsAB, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED)); //IClamp value out of valid current range of VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, and VI_RAILS_BALANCED

      //restore
      CalConnect::disconnectBoardCalBusToBackplane(hwc, CalConnect::CAL_HF | CalConnect::CAL_LF);
      VERBOSE(VI.ForceI(testPinsAB, HCVI_FI_DEF));
      VERBOSE(VI.Force(testPinsAB, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_IRANGE_DEF, VI_FORCE_REMOVE));
      VERBOSE(VI.SetRailsV(testPinsAB, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.ForceV(testPinsAB, HCVI_FV_DEF, HCVI_FV_DEF));
      VERBOSE(VI.Gate(testPinsAB, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPinsAB));
    }
  }

  subTestHeader("Negative tests within 30A Rails mode", 3);
  {
    // negative tests for relative APIs when in 30A Rails mode
    const PinML pinsA(allViA);
    const PinML pinsB(allViB);
    const PinML pinsAB(allViAB);

    VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_REMOTE));
    // default: FV=0V, FVRange=2.5V
    VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
    VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MAX, VI.GetRailVmax(pinsAB), 0.0);
    VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MIN, VI.GetRailVmin(pinsAB), 0.0);
    VERBOSE_CHECK_EQUAL(pinsAB, VI_RAILS_HIGH_CURRENT, VI.GetRailsMode(pinsAB));

    VERBOSE(VI.ForceI(pinsAB, HCVI_CURRENT_MAX));
    VERBOSE(VI.Gate(pinsAB, VI_GATE_ON)); // FI=30A
    NEGATIVE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE)); // Cannot only connect portA or portB when high current mode is setup
    NEGATIVE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_REMOTE)); // Cannot only connect portA or portB when high current mode is setup
    VERBOSE_CHECK_EQUAL(pinsAB, VI_TO_DUT, VI.GetConnectPath(pinsAB));
    VERBOSE_CHECK_EQUAL(pinsA, VI_DISCONNECTED, VI.GetConnectPath(pinsA));
    VERBOSE_CHECK_EQUAL(pinsB, VI_DISCONNECTED, VI.GetConnectPath(pinsB));

    VERBOSE(VI.Gate(pinsAB, VI_GATE_OFF_LOZ)); // gate off Loz
    VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
    NEGATIVE(VI.ForceI(pinsA, HCVI_CURRENT_MAX)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
    VERBOSE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_LOCAL));
    NEGATIVE(VI.ForceI(pinsB, HCVI_CURRENT_MAX)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected

    VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
    NEGATIVE(VI.Gate(pinsA, VI_GATE_ON)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected
    VERBOSE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_LOCAL));
    NEGATIVE(VI.Gate(pinsB, VI_GATE_ON)); // 30A mode setup is invalid, portAB must be connected or all ports must be disconnected

    // restore, FV=0V, FVRange=2.5V, clampI=5mA
    VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
    VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE(VI.Initialize(pinsAB));
  }

  subTestHeader("Waveform Negative");
  {
    StringS wf1("wf1");
    StringS wf2("wf2");
    // Extended validation
    {
      RestoreExtendedValidation restoreExtendedValidation;
      setExtendedValidation(true);

      PinML pins("vi1");
      VERBOSE(VI.DefineRampWaveform(wf1, pins, 0, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
      // passing multiple ports within a channel
      NEGATIVE(VI.GetWaveformSampleRate(wf1, pins));
      NEGATIVE(VI.GetWaveformRange(wf1, pins));
      NEGATIVE(VI.LoadWaveform(wf1));
      VERBOSE(VI.SelectWaveform(wf1, pins));
      NEGATIVE(VI.PrepareWaveform());
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      NEGATIVE(VI.StartWaveform(pins));
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.DeleteAllWaveforms());

      // source trigger status/sync ref line has changed since prepare
      PinML pins1_2A("pin1a+pin2a");
      const StringS SYNC_REF1 ("SyncRefTrigOutShared1ToallVi");
      const StringS SYNC_REF2 ("SyncRefTrigOutShared5ToallVi");
      VERBOSE(VI.ConnectSourceTrigger(pins1_2A, VI_TRIGGER_START, SYNC_REF1));
      VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.LoadWaveform(wf1));
      VERBOSE(VI.SetWaveformLoopCount(wf1, 0));
      VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
      VERBOSE(VI.PrepareWaveform());
      VERBOSE(VI.Gate(pins1_2A, VI_GATE_ON));
      VERBOSE(VI.DisconnectSourceTrigger(pins1_2A, VI_TRIGGER_START));
      NEGATIVE(VI.StartWaveform(pins1_2A)); // trigger status and sync ref line has changed since prepare
      VERBOSE(VI.ConnectSourceTrigger(pins1_2A, VI_TRIGGER_START, SYNC_REF2));
      NEGATIVE(VI.StartWaveform(pins1_2A)); // sync ref line has changed since prepare
      VERBOSE(VI.DisconnectSourceTrigger(pins1_2A, VI_TRIGGER_START));
      VERBOSE(VI.Gate(pins1_2A, VI_GATE_OFF_LOZ));
      VERBOSE(VI.DeleteAllWaveforms());

      //rails has changed since prepare
      VERBOSE(VI.SetRailsV          (pins1_2A, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.DefineWaveform     (wf2, pins1_2A));
      VERBOSE(VI.LoadWaveform       (wf2, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, 10.0)));
      VERBOSE(VI.SelectWaveform     (wf2, pins1_2A));
      VERBOSE(VI.PrepareWaveform    ());
      VERBOSE(VI.SetRailsV          (pins1_2A, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN)); //change to new rails
      VERBOSE(VI.Gate               (pins1_2A, VI_GATE_ON));
      NEGATIVE(VI.StartWaveform     (pins1_2A)); //report error cannot start waveform when the rails has changed since prepare
      VERBOSE(VI.Gate               (pins1_2A, VI_GATE_OFF_LOZ));
      VERBOSE(VI.SetRailsV          (pins1_2A, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED)); //restore rails
      VERBOSE (VI.DeleteAllWaveforms());
    }

    PinML pins1_2A("pin1a+pin2a");
    PinML pins3_4A("pin3a+pin4a");
    
    // Invalid waveform range
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE(VI.DefineRampWaveform(wf2, pins3_4A, 0, -HCVI_IRANGE_DEF , HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE (VI.SetWaveformRange (wf1, Higher(HCVI_VOLTAGE_MAX)));
    NEGATIVE(VI.LoadWaveform     (wf1));
    VERBOSE (VI.SetWaveformRange (wf1, Lower (HCVI_VOLTAGE_MIN)));
    NEGATIVE(VI.LoadWaveform     (wf1));
    VERBOSE (VI.SetWaveformRange (wf2, Higher(HCVI_CURRENT_MAX)));
    NEGATIVE(VI.LoadWaveform     (wf2));
    VERBOSE (VI.SetWaveformRange (wf2, Lower (HCVI_CURRENT_MIN)));
    NEGATIVE(VI.LoadWaveform     (wf2));
    VERBOSE (VI.ForceV           (pins1_2A, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE (VI.DeleteAllWaveforms());

    // Defined waveform data exceed hardware capability & out of pinType constraints/config range
    VERBOSE(VI.DefineRampWaveform (wf1, pins1_2A, 0, HCVI_VOLTAGE_MIN - 1, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE(VI.DefineRampWaveform (wf2, pins3_4A, 0, HCVI_CURRENT_MIN - 1, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    NEGATIVE(VI.LoadWaveform      (wf1));
    NEGATIVE(VI.LoadWaveform      (wf2));
    VERBOSE (VI.DeleteAllWaveforms());

    // Waveform data exceed range
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0, -5, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.SetWaveformRange (wf1, HCVI_FVRANGE_DEF));
    NEGATIVE(VI.LoadWaveform     (wf1));
    VERBOSE(VI.DefineRampWaveform(wf2, pins3_4A, 10e-3, 0 , HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE (VI.SetWaveformRange (wf2, HCVI_IRANGE_DEF));
    NEGATIVE(VI.LoadWaveform     (wf2));
    VERBOSE (VI.DeleteAllWaveforms());

    // Invalid sample rate
    VERBOSE (VI.DefineRampWaveform   (wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.SetWaveformSampleRate(wf1, HCVI_WAVEFORM_SAMPLE_RATE_MAX + 1));
    NEGATIVE(VI.LoadWaveform         (wf1));
    VERBOSE (VI.DeleteAllWaveforms   ());

    // Invalid loop count
    VERBOSE (VI.DefineRampWaveform  (wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.SetWaveformLoopCount(wf1, HCVI_WAVEFORM_LOOP_COUNT_MAX + 1));
    NEGATIVE(VI.LoadWaveform        (wf1));
    VERBOSE (VI.DeleteAllWaveforms  ());

    // Invalid waveform sample points
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MAX, VI_FORCE_V));
    NEGATIVE(VI.LoadWaveform      (wf1));
    VERBOSE (VI.DeleteAllWaveforms());

    // prepare waveform without load
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MAX, VI_FORCE_V));
    VERBOSE (VI.SelectWaveform    (wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform());
    VERBOSE (VI.DeleteAllWaveforms());

    // waveform force type is different from the pin force type
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_IRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE (VI.LoadWaveform      (wf1));
    VERBOSE (VI.SelectWaveform    (wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform());
    VERBOSE (VI.DeleteAllWaveforms());

    // waveform range is different from the pin force range
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.SetWaveformRange  (wf1, HCVI_FVRANGE_DEF));
    VERBOSE (VI.LoadWaveform      (wf1));
    VERBOSE (VI.SelectWaveform    (wf1, pins1_2A));
    VERBOSE (VI.ForceV            (pins1_2A, HCVI_FV_DEF, 5));
    NEGATIVE(VI.PrepareWaveform   ());
    VERBOSE (VI.ForceV            (pins1_2A, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE (VI.DeleteAllWaveforms());

    // waveform data out of measureVRange
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -5, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.SetWaveformRange  (wf1, 5));
    VERBOSE (VI.LoadWaveform      (wf1));
    VERBOSE (VI.SelectWaveform    (wf1, pins1_2A));
    VERBOSE (VI.ForceV            (pins1_2A, HCVI_FV_DEF, 5));
    VERBOSE (VI.SetMeasureVRange  (pins1_2A, 2.5));
    NEGATIVE(VI.PrepareWaveform   ());
    VERBOSE (VI.ForceV            (pins1_2A, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE (VI.SetMeasureVRange  (pins1_2A, HCVI_MVRANGE_DEF));
    VERBOSE (VI.DeleteAllWaveforms());

    // start waveform without prepare
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -5, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.LoadWaveform      (wf1));
    VERBOSE (VI.SelectWaveform    (wf1, pins1_2A));
    NEGATIVE(VI.StartWaveform     (pins1_2A));
    VERBOSE (VI.DeleteAllWaveforms());
    
    // start waveform but gated off/connected VM mode
    VERBOSE (VI.DefineRampWaveform(wf1, pins1_2A, 0, -HCVI_FVRANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE (VI.LoadWaveform      (wf1));
    VERBOSE (VI.SelectWaveform    (wf1, pins1_2A));
    VERBOSE (VI.PrepareWaveform   ());    
    NEGATIVE(VI.StartWaveform     (pins1_2A)); // report gated off
    VERBOSE (VI.Connect           (pins1_2A, VI_TO_DUT, VI_MODE_VM));
    NEGATIVE(VI.StartWaveform     (pins1_2A)); // report gated off and connected VM mode
    VERBOSE (VI.Gate              (pins1_2A, VI_GATE_OFF_LOZ));
    VERBOSE (VI.Disconnect        (pins1_2A));
    VERBOSE (VI.DeleteAllWaveforms());

    // waveform sample out of rails range
    VERBOSE(VI.SetRailsV          (pins1_2A, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE(VI.DefineWaveform     (wf2, pins1_2A));
    VERBOSE(VI.LoadWaveform       (wf2, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, -30.0)));
    VERBOSE(VI.SelectWaveform     (wf2, pins1_2A));
    NEGATIVE(VI.PrepareWaveform   ()); //Error: Sample out of rails range (manual rails)
    VERBOSE (VI.DeleteAllWaveforms());

    // waveform sample out of rails range
    VERBOSE(VI.EnableAutomaticRails(pins1_2A));
    VERBOSE(VI.SetClampsV          (pins1_2A, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
    VERBOSE(VI.ForceI              (pins1_2A, 1.0, 5.0));
    VERBOSE(VI.DefineWaveform      (wf2, pins1_2A, VI_FORCE_I));
    VERBOSE(VI.LoadWaveform        (wf2, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, 6.0)));
    VERBOSE(VI.SelectWaveform      (wf2, pins1_2A));
    NEGATIVE(VI.PrepareWaveform    ());  //Error: Sample value required HighCurrent Rail (auto rails)
    VERBOSE (VI.DeleteAllWaveforms ());
  }

  subTestHeader("Waveform Ramp Negative");
  {
    StringS wf1("wf1");
    PinML pins1_2A("pin1a+pin2a");

    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 5.0, UTL_VOID, HCVI_WF_SAMPLE_POINTS_MIN));
    NEGATIVE(VI.LoadWaveform(wf1)); //Error: Invalid start or end level value

    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 5.0, 5.0, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    NEGATIVE(VI.LoadWaveform(wf1)); //Error: Start and end levels cannot be the same

    VERBOSE(VI.ForceI(pins1_2A, 0.5, 0.5));
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0.0, 0.5, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    VERBOSE(VI.SetWaveformRange(wf1, FloatM(5.0)));
    NEGATIVE(VI.PrepareWaveform()); //Error: Waveform range is different from the force current range
    
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0.0, 0.55, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform()); //Error: The magnitude of the waveform data is out of force current range

    VERBOSE(VI.ForceV(pins1_2A, 2.5, 2.5));
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0.0, 2.5, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    VERBOSE(VI.SetWaveformRange(wf1, FloatM(5.0)));
    NEGATIVE(VI.PrepareWaveform()); //Error: Waveform range is different from the force voltage range

    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0.0, 2.51, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform()); //Error: The magnitude of the waveform data is out of force voltage range
    
    VERBOSE(VI.SetMeasureVRange(pins1_2A, 1.0));
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 0.0, 2.5, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform()); //Error: The magnitude of the waveform data is out of measure voltage range
    VERBOSE(VI.SetMeasureVRange(pins1_2A, HCVI_MVRANGE_DEF));

    VERBOSE(VI.ForceI(pins1_2A, 1.0, 5.0));
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, -5.0, 5.0, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform()); //Error: Defined waveform step size exceeds hardware capability

    VERBOSE(VI.ForceI(pins1_2A, 0.5, 5.0));
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 2.5, 2.5001, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_I));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform()); //Error: The difference between start level and stop(or peak) level cannot be less than 1 lsb (current)

    VERBOSE(VI.ForceV(pins1_2A, 5.0, 5.0));
    VERBOSE(VI.DefineRampWaveform(wf1, pins1_2A, 2.5, 2.5001, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.SelectWaveform(wf1, pins1_2A));
    NEGATIVE(VI.PrepareWaveform()); //Error: The difference between start level and stop(or peak) level cannot be less than 1 lsb (voltage)
    VERBOSE(VI.DeleteWaveform(wf1));
  }

  subTestHeader("Waveform Arbitrary Negative");
  {
    StringS wf2("wf2");
    PinML pins1_2A("pin1a+pin2a");

    VERBOSE(VI.DefineWaveform(wf2, pins1_2A));
    NEGATIVE(VI.LoadWaveform(wf2, FloatS1D(1, 5.0))); //Error: Arbitrary waveform number of samples is invalid
    
    VERBOSE(VI.DefineWaveform(wf2, pins1_2A));
    NEGATIVE(VI.LoadWaveform(wf2, FloatS1D(5000, 5.0))); //Error: Memory is not enough to load the arbitrary waveform. Please delete unused waveforms to free memory

    VERBOSE(VI.LoadWaveform(wf2, FloatS1D(10, 5.0))); //load arbitrary waveform with 10 point
    VERBOSE(VI.SelectWaveform(wf2, pins1_2A, 8, 4));
    NEGATIVE(VI.PrepareWaveform()); //Error: Waveform Select Start Offset + Select Count is larger than the Waveform Data Size
    
    VERBOSE(VI.SelectWaveform(wf2, pins1_2A, 0, 10));
    VERBOSE(VI.SetWaveformRange(wf2, FloatM(7.0)));
    NEGATIVE(VI.PrepareWaveform()); //Error: For arbitrary waveform, range must not change between VI.LoadWaveform() and VI.Prepare
    VERBOSE(VI.DeleteWaveform(wf2));
  }

  subTestHeader("Test unsupported API's");
  {
    // Ripple (Modulation)
    NEGATIVE(VI.SetGuardDisconnectMode(allVi, VI_GUARD_GROUNDED));
    NEGATIVE(VI.ConnectRipple(allVi, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    NEGATIVE(VI.DisconnectRipple(allVi));
    NEGATIVE(VI.SetRippleGain(allVi, 1.0));
    // Measure Trigger Delay
    NEGATIVE(VI.SetMeasureTriggerDelay(allVi, 0));
    // Measure
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_V_I, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_RAIL_MAX, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_RAIL_MIN, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_MS_DIFF, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_GROUND, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_THEVENIN, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_VCHARGE, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff(allVi, allVi, VI_MEASURE_V_SEQUENTIAL_LEAKAGE, VI_MEASURE_AVERAGE));
    FloatM1D resultM1D;
    FloatM2D resultM2D;
    NEGATIVE(VI.MeasureVdiffAverage(allVi, allVi, resultM1D, FloatM(UTL_VOID)));
    NEGATIVE(VI.MeasureVdiffSamples(allVi, allVi, resultM2D, FloatM(UTL_VOID)));
    // The following read APIs are not supported in HCVI but shouldn't cause any errors
    VILeakageResultStruct leakageResults;
    VILeakageResultStruct leakageResultSimulatedValue(allVi.GetNumPins(), UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 1e-3, UTL_VOID, UTL_VOID);
    VERBOSE(VI.ReadLeakageResults(allVi, leakageResults, leakageResultSimulatedValue));
    FloatM Itotal;
    VERBOSE(VI.ReadMeasureGanged(allVi, Itotal, 20e-6));
    FloatS WFDataSampleRate;
    FloatM2D WFData;
    FloatM2D simWFData;
    UnsignedM1D WFCount;
    VERBOSE(VI.ReadMeasureWaveform(allVi, WFDataSampleRate, WFData, simWFData));
    VERBOSE(VI.ReadMeasureWaveformCount(allVi, WFCount, 100));

    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_LOW_PASS, FloatM(1000)));
    VERBOSE_CHECK(checkClose(allVi, HCVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(allVi), PRECISION));
    VERBOSE_CHECK(checkEqual(allVi, 	VI_FILTER_BYPASS,                VI.GetMeasureFilterType(allVi)                ));
    VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));
    VERBOSE_CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));

    // Transient Detect
    NEGATIVE(VI.EnableTransientDetect(allVi));
    NEGATIVE(VI.SetTransientLimits(allVi, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, HCVI_VOLTAGE_MAX, HCVI_VOLTAGE_MIN));
    NEGATIVE(VI.DisableTransientDetect(allVi));
    // Sequence Definition
    VILeakageWavelet Settings;
    NEGATIVE(VI.AddWavelet(SeqName, VILeakageWavelet(30_V, 10_ms, UTL_VOID, false, 0))); // Failed to find VI sequence name
    NEGATIVE(VI.GetWaveletSettings(SeqName, 0, Settings));
    VERBOSE(VI.DefineSequence(SeqName, allVi)); // The following Seq APIs are not supported in HCVI but shouldn't cause any errors
    VERBOSE(VI.AddWavelet(SeqName, VILeakageWavelet(30_V, 10_ms, UTL_VOID, false, 0)));
    VERBOSE(VI.GetWaveletSettings(SeqName, 0, Settings));
    VERBOSE(VI.EndSequence(SeqName));
    VERBOSE(VI.DeleteAllSequences());
    NEGATIVE(VI.DeleteSequence(SeqName));
    NEGATIVE(VI.EndSequence(SeqName)); // Failed to find VI sequence name
    // Sequence Control
    NEGATIVE(VI.StartSequence(SeqName, allVi));
    NEGATIVE(VI.StopSequence(allVi));
    // Miscellaneous
    // These commented APIs are currently not supported in HCVI and will be removed once they are implemented.
    // UnsignedM1D alarmMask, alarmUnmask;
    // NEGATIVE(VI.ManageAlarms(allVi, VI_ALARM_ACTION_GET_MASKING, alarmMask, alarmUnmask));
    // alarmMask = VI_ALARM_TEMP;
    // alarmUnmask = UTL_VOID;
    // NEGATIVE(VI.ManageAlarms(allVi, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask));
    // NEGATIVE(VI.ManageAlarms(allVi, VI_ALARM_ACTION_DISPLAY_REPORT));
    const FloatM chargeWaitThreshold(0.75);
    const FloatM kelvinAlarmThreshold(1.0);
    VITestKelvinResultStruct results;
    NEGATIVE(VI.TestKelvin(allVi, results));
    NEGATIVE(VI.SetChargeWaitThreshold(allVi, chargeWaitThreshold));
    NEGATIVE(VI.SetKelvinAlarmThreshold(allVi, kelvinAlarmThreshold));
    VERBOSE(VI.ReadOutputResistance(allVi)); // This API is not supported in HCVI but shouldn't cause any errors
    VERBOSE_CHECK(checkClose(allVi, 0.0, VI.ReadOutputResistance(allVi), PRECISION));
    NEGATIVE(VI.SetSource(allVi, VI_SOURCE_VIS));
    // Focus Calibration
    StringS const stringSvoid(UTL_VOID);
    NEGATIVE(VI.DefineCalibration(stringSvoid, pinMvoid)); // Invalid CalibrationContext void
    VERBOSE(VI.DefineCalibration(FocusCalName, dmmPin));  // Not supported api but should not cause any error
    NEGATIVE(VI.DefineCalibration(FocusCalName, dmmPin)); // Invalid CalibrationContext already defined
    VERBOSE(VI.AddCalibrationRow(FocusCalName, allVi, VI_CALIBRATION_MODE_FV, 2.98, 3.02, UTL_VOID, UTL_VOID, UTL_VOID, 100e-3));
    NEGATIVE(VI.EndCalibration(FocusCalName)); // Not supported api, property not found
    NEGATIVE(VI.SetActiveCalibration(FocusCalName)); // Since VI.EndCalibration is not supported, the calibration cannot be set active
    VERBOSE(VI.SetStandardCalibration());
    VERBOSE(VI.DeleteCalibration(FocusCalName));
    VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(FocusCalName)));
  }

  subTestHeader("Slave pin negative tests");
  {
    //TODO: verify error msg while ganging is ready
    VERBOSE(VI.SetConfig(pin1a, VI_CONFIG_PULSED, HCVI_CURRENT_MAX * 2, HCVI_VOLTAGE_MAX));
    NEGATIVE(VI.Connect(allViA, VI_TO_DUT, VI_MODE_LOCAL)); // It is not allowed to connect while the pin is a slave pin.
    NEGATIVE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_START, syncRef)); // Slave pin is illegal (HCVI/VI_PR_TRIGGER_CONNECT)
    NEGATIVE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_START, syncRef)); // Slave pin is illegal (HCVI/VI_PR_TRIGGER_CONNECT)
    // TODO: Enable when ganging is available
    // NEGATIVE(VI.ClearMeasurements(allVi)); // It is not allowed to clear measurement while the pin is a slave pin.
    // NEGATIVE(VI.InitializeMeasure(allVi)); // It is not allowed to initializemeasure while the pin is a slave pin.
    VERBOSE(VI.SetConfigIndependent(pin1a));
  }
}

TEST(Initialize)
{
  PrintTestName(IsInitialize);

  auto setNonDefaultsFuncs = [&](const PinML& pins, const StringS& nonDefSyncRef, const StringS& waveform) {
    // SetNonDefaultsConnection(pinsList);
    SetNonDefaultsTrigger(pins, nonDefSyncRef);
    SetNonDefaultsForce(pins);
    SetNonDefaultsClamp(pins);
    SetNonDefaultsAmmeterAndLoadCompensation(pins);
    SetNonDefaultsMeasurement(pins);
    SetNonDefaultsMiscellaneous(pins);
    SetNonDefaultsWaveform(pins, waveform);
  };

  auto checkNonDefaultsFuncs = [&](const PinML& pins, const StringS& waveform) {
    // CheckNonDefaultsConnection(pinsList);
    CheckNonDefaultsTrigger(pins);
    CheckNonDefaultsForce(pins);
    CheckNonDefaultsClamp(pins);
    CheckNonDefaultsAmmeterAndLoadCompensation(pins);
    CheckNonDefaultsMeasurement(pins);
    CheckNonDefaultsMiscellaneous(pins);
    CheckNonDefaultsWaveform(pins, waveform);
  };

  auto checkDefaultsFuncs = [&](const PinML& pins, const StringS& waveform) {
    CheckDefaultsConnection(pins);
    CheckDefaultsTrigger(pins);
    CheckDefaultsForce(pins);
    CheckDefaultsClamp(pins);
    CheckDefaultsAmmeterAndLoadCompensation(pins);
    CheckDefaultsMeasurement(pins);
    CheckDefaultsMiscellaneous(pins);
    CheckDefaultsWaveform(pins, waveform);
  };

  const PinML pinsA_1_2("pin1a+pin2a");
  const PinML pinsB_1_2("pin1b+pin2b");
  const PinML pinAB_1_2("pin1ab+pin2ab");
  const PinML pins_1_2 (pinsA_1_2+pinsB_1_2+pinAB_1_2);
  const PinML pinsA_3_4("pin3a+pin4a");
  const PinML pinsB_3_4("pin3b+pin4b");
  const PinML pinAB_3_4("pin3ab+pin4ab");
  const PinML pins_3_4 (pinsA_3_4+pinsB_3_4+pinAB_3_4);
  const PinML pinsA(pinsA_1_2+pinsA_3_4);
  const PinML pinsB(pinsB_1_2+pinsB_3_4);
  const PinML pinAB(pinAB_1_2+pinAB_3_4);
  const PinML pins (pinsA+pinsB+pinAB);

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());
  const StringS notDefSyncRef("SyncRefTrigOutShared1ToallVi");

  // Using pins.GetText() as the waveform name so that each pin group will have a specific waveform name.
  const StringS& waveform(pins.GetText());

  subTestHeader("Write properties to non-default value and then verify the property values of the main testing pins written correctly");
  {
    SetNonDefaultsConnection(pinsA, pinsB, pinAB);
    setNonDefaultsFuncs(pins, notDefSyncRef, waveform);

    CheckNonDefaultsConnection(pinsA, pinsB, pinAB);
    checkNonDefaultsFuncs(pins, waveform);
  }

  subTestHeader("Verify the pin1 & pin2 property values changed to default values after calling VI.Initialize");
  {
    VERBOSE(VI.Initialize(pins_1_2));
    checkDefaultsFuncs(pins_1_2, waveform);
    checkNonDefaultsFuncs(pins_3_4, waveform);
  }

  subTestHeader("Verify the pin3 & pin4 property values changed to default values after calling VI.Initialize");
  {
    VERBOSE(VI.Initialize(pins_3_4));
    checkDefaultsFuncs(pins, waveform);
  }

  subTestHeader("Restore Defaults");
  {
    VERBOSE(VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START));
    VERBOSE(VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP));
    VERBOSE(VI.StopWaveform(pins));
    VERBOSE(VI.DeleteWaveform(waveform));
  }
}

TEST(ConnectGate)
{
  PrintTestName(IsConnectGate);
  std::ostringstream ss;

  //This struct will store the expected value for cache and register
  //Only HS_RLY, GC and LLS register bit is per channel, the rest is per resource
  struct ExpConnectValue {
    const VI_CONNECT_PATH connectPath;
    const VI_CONNECT_MODE connectMode;
    const unsigned RHS1;
    const unsigned RLS1;
    const unsigned FH1;
    const unsigned FL1;
    const unsigned LLS;
    const unsigned HS_RLY;
    const unsigned GC;
  };

  //This is the only possible expected value for Connect API. define and reuse this
  //                                          ConnectPath,        ConnectMode,      RHS,  RLS1,   FH1,  FL1,  LLS,  HS_RLY, GC |
  const ExpConnectValue expConnectLocal  =   {VI_TO_DUT,          VI_MODE_LOCAL,    0,    0,      1,    1,    1,    1,      0 };
  const ExpConnectValue expConnectRemote =   {VI_TO_DUT,          VI_MODE_REMOTE,   1,    1,      1,    1,    0,    0,      0 };
  const ExpConnectValue expConnectVm     =   {VI_TO_DUT,          VI_MODE_VM,       1,    1,      0,    0,    0,    0,      0 };
  const ExpConnectValue expDisconnect    =   {VI_DISCONNECTED,    VI_MODE_LOCAL,    0,    0,      0,    0,    1,    1,      1 };

  subTestHeader("Scalar test of VI.Connect and VI.Disconnect()");
  {
    struct TestStructConnect {
      const char* id;
      //input
      const PinML testPins;
      const PinML nonTestPins;
      const VI_CONNECT_MODE connectMode;
      const bool checkDiffChannel; //set this to true when testPins and nonTestPins is on different channels for extra validation
      //expected
      ExpConnectValue expected;
    };

    const PinML pinsA("pin1a+pin2a+pin3a+pin4a");
    const PinML pinsB("pin1b+pin2b+pin3b+pin4b");
    const PinML pins1A("pin1a");
    const PinML nonTestPins1A("pin2a+pin2b+pin3a+pin3b+pin4a+pin4b");
    const PinML pins3B("pin3b");
    const PinML nonTestPins3B("pin1a+pin1b+pin2a+pin2b+pin4a+pin4b");

    std::vector<TestStructConnect> const connectTests {
      // id                                         testPins  nonTestPins,  connectMode     checkDiffChannel, expectedResult
      { "Connect A Local",                          pinsA,    pinsB,          VI_MODE_LOCAL,    false,          expConnectLocal },
      { "Connect A Remote",                         pinsA,    pinsB,          VI_MODE_REMOTE,   false,          expConnectRemote},
      { "Connect A VM",                             pinsA,    pinsB,          VI_MODE_VM,       false,          expConnectVm    },
      { "Connect B VM",                             pinsB,    pinsA,          VI_MODE_VM,       false,          expConnectVm    },
      { "Connect B Remote",                         pinsB,    pinsA,          VI_MODE_REMOTE,   false,          expConnectRemote},
      { "Connect B Local",                          pinsB,    pinsA,          VI_MODE_LOCAL,    false,          expConnectLocal },
      { "Connect 1A Local and check diff channel",  pins1A,   nonTestPins1A,  VI_MODE_LOCAL,    true,           expConnectLocal },
      { "Connect 3B VM and check diff channel",     pins3B,   nonTestPins3B,  VI_MODE_VM,       true,           expConnectVm    }
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins with specified connect mode
      VERBOSE(VI.Connect(test.testPins, VI_TO_DUT, test.connectMode));

      //check testPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins, test.expected.connectPath, VI.GetConnectPath(test.testPins));
      VERBOSE_CHECK_EQUAL(test.testPins, test.expected.connectMode, VI.GetConnectMode(test.testPins));
      VERBOSE_CHECK(checkRegister(test.testPins, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expected.LLS     },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expected.HS_RLY  }
      }));
      VERBOSE_CHECK(checkRegister(test.testPins, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    test.expected.GC   },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expected.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expected.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   test.expected.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   test.expected.FL1  }
      }));

      //check nonTestPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectPath, VI.GetConnectPath(test.nonTestPins));
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectMode, VI.GetConnectMode(test.nonTestPins));
      VERBOSE_CHECK(checkRegister(test.nonTestPins, RLY_REG_NAME, RLY, {
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));

      if(test.checkDiffChannel) { //for checking disconnect on different channel, need to verify HS_RLY, GC and LLS
        CHECK_REGISTER(test.nonTestPins, RLY, RLY_GC, RLY_GC_OFFSET, expDisconnect.GC);
        VERBOSE_CHECK(checkRegister(test.testPins, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expected.LLS     },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expected.HS_RLY  }
        }));
      }

      //call the disconnect API on testPins
      VERBOSE(VI.Disconnect(test.testPins));

      //check testPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins, expDisconnect.connectPath, VI.GetConnectPath(test.testPins));
      VERBOSE_CHECK_EQUAL(test.testPins, expDisconnect.connectMode, VI.GetConnectMode(test.testPins));
      VERBOSE_CHECK(checkRegister(test.testPins, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     expDisconnect.LLS   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  expDisconnect.HS_RLY}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    expDisconnect.GC   },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));

      //check non-test pin expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectPath, VI.GetConnectPath(test.nonTestPins));
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectMode, VI.GetConnectMode(test.nonTestPins));
      VERBOSE_CHECK(checkRegister(test.nonTestPins, RLY_REG_NAME, RLY, {
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));
    }
  }

  subTestHeader("Non-scalar test of VI.Connect and VI.Disconnect()");
  {
    struct TestStructConnectNonScalar {
      const char* id;
      //input
      const PinML testPins;
      const PinML nonTestPins;
      VIConnectModeM1D connectModeM1D;
      //expected
      const std::vector<ExpConnectValue> expected; //the size depends on pins's size

      // Constructor for two connect modes, fills connectModeM1D using FillArrayWith2Values
      TestStructConnectNonScalar(const char* id, const PinML& testPins,  const PinML& nonTestPins,  VI_CONNECT_MODE connectMode1,  VI_CONNECT_MODE connectMode2,  std::initializer_list<ExpConnectValue> expected)
          : id(id), testPins(testPins), nonTestPins(nonTestPins), connectModeM1D(testPins.GetNumPins())
          , expected(expected)
      {
          fillArrayWith2Values(connectModeM1D, 0, testPins.GetNumPins(), connectMode1, connectMode2);
      }

      //the three getter below is used to convert the value from the vector into *M1D
      //it is not possible to use template for the function due to this class is defined in a local function
      VIConnectPathM1D getExpectedValues(const VI_CONNECT_PATH ExpConnectValue::*member) const {
        VIConnectPathM1D exp(testPins.GetNumPins());
        for (int i = 0; i < static_cast<int>(expected.size()); ++i) {
          exp.SetValue(i, expected[i].*member);
        }
        return exp;
      }

      VIConnectModeM1D getExpectedValues(const VI_CONNECT_MODE ExpConnectValue::*member) const {
        VIConnectModeM1D exp(testPins.GetNumPins());
        for (int i = 0; i < static_cast<int>(expected.size()); ++i) {
          exp.SetValue(i, expected[i].*member);
        }
        return exp;
      }

      UnsignedM1D getExpectedValues(const unsigned ExpConnectValue::*member) const {
        UnsignedM1D exp(testPins.GetNumPins());
        for (int i = 0; i < static_cast<int>(expected.size()); ++i) {
            exp.SetValue(i, expected[i].*member);
        }
        return exp;
      }
    };

    const PinML testPinsSeg1("pin1a+pin2b");
    const PinML testPinsSeg2("pin3b+pin4a");
    const PinML nonTestPinsSeg1("pin1b+pin2a");
    const PinML nonTestPinsSeg2("pin3a+pin4b");

    std::vector<TestStructConnectNonScalar> const connectTests {
      // id                             testPins,     nonTestPins       connectMode1      connectMode2              expectedResult
      { "Connect 1A Local 2B Remote", testPinsSeg1, nonTestPinsSeg1,  VI_MODE_LOCAL,    VI_MODE_REMOTE,  {expConnectLocal,   expConnectRemote}},
      { "Connect 1A Remote 2B VM",    testPinsSeg1, nonTestPinsSeg1,  VI_MODE_REMOTE,   VI_MODE_VM,      {expConnectRemote,  expConnectVm}    },
      { "Connect 3B VM 4A Local",     testPinsSeg2, nonTestPinsSeg2,  VI_MODE_VM,       VI_MODE_LOCAL,   {expConnectVm,      expConnectLocal} },
      { "Connect 3B LOCAL 4A VM",     testPinsSeg2, nonTestPinsSeg2,  VI_MODE_LOCAL,    VI_MODE_VM,      {expConnectLocal,   expConnectVm}    }
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins with specified connect mode (non-scalar)
      VERBOSE(VI.Connect(test.testPins, VIConnectPathM1D(test.testPins.GetNumPins(), VI_TO_DUT), test.connectModeM1D));

      //check testPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins, test.getExpectedValues(&ExpConnectValue::connectPath), VI.GetConnectPath(test.testPins));
      VERBOSE_CHECK_EQUAL(test.testPins, test.getExpectedValues(&ExpConnectValue::connectMode), VI.GetConnectMode(test.testPins));
      VERBOSE_CHECK(checkRegister(test.testPins, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.getExpectedValues(&ExpConnectValue::LLS)   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.getExpectedValues(&ExpConnectValue::HS_RLY)}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    test.getExpectedValues(&ExpConnectValue::GC)  },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  test.getExpectedValues(&ExpConnectValue::RHS1)},
         { RLY_RLS1,  RLY_RLS1_OFFSET,  test.getExpectedValues(&ExpConnectValue::RLS1)},
         { RLY_FH1,   RLY_FH1_OFFSET,   test.getExpectedValues(&ExpConnectValue::FH1) },
         { RLY_FL1,   RLY_FL1_OFFSET,   test.getExpectedValues(&ExpConnectValue::FL1) }
      }));

      //check nonTestPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectPath, VI.GetConnectPath(test.nonTestPins));
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectMode, VI.GetConnectMode(test.nonTestPins));
      VERBOSE_CHECK(checkRegister(test.nonTestPins, RLY_REG_NAME, RLY, {
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1},
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1},
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1 },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1 }
      }));

      //call the disconnect API on testPins
      VERBOSE(VI.Disconnect(test.testPins, true));

      //check testPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins, expDisconnect.connectPath, VI.GetConnectPath(test.testPins));
      VERBOSE_CHECK_EQUAL(test.testPins, expDisconnect.connectMode, VI.GetConnectMode(test.testPins));
      VERBOSE_CHECK(checkRegister(test.testPins, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     expDisconnect.LLS   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  expDisconnect.HS_RLY}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    expDisconnect.GC   },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));

      //check nonTestPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectPath, VI.GetConnectPath(test.nonTestPins));
      VERBOSE_CHECK_EQUAL(test.nonTestPins, expDisconnect.connectMode, VI.GetConnectMode(test.nonTestPins));
      VERBOSE_CHECK(checkRegister(test.nonTestPins, RLY_REG_NAME, RLY, {
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));
    }
  }

  subTestHeader("Test Connect A or B and then Connect B or A");
  {
    struct TestStructMultipleConnect {
      const char* id;
      //input
      const PinML testPins1;
      const PinML testPins2;
      const VI_CONNECT_MODE connectMode1;
      const VI_CONNECT_MODE connectMode2;
      //expected
      ExpConnectValue expected;
    };

    const PinML testPinsSeg1A("pin1a+pin2a");
    const PinML testPinsSeg1B("pin1b+pin2b");
    const PinML testPinsSeg2A("pin3a+pin4a");
    const PinML testPinsSeg2B("pin3b+pin4b");

    std::vector<TestStructMultipleConnect> const connectTests {
      // id                                       testPins1,      testPins2,      connectMode1,     connectMode2,     expectedResult
      { "Connect A Local then Connect B Local",   testPinsSeg1A,  testPinsSeg1B,  VI_MODE_LOCAL,    VI_MODE_LOCAL,    expConnectLocal },
      { "Connect A Local then Connect B Remote",  testPinsSeg1A,  testPinsSeg1B,  VI_MODE_LOCAL,    VI_MODE_REMOTE,   expConnectRemote},
      { "Connect A Remote then Connect B VM",     testPinsSeg1A,  testPinsSeg1B,  VI_MODE_REMOTE,   VI_MODE_VM,       expConnectVm    },
      { "Connect B Remote then Connect A Local",  testPinsSeg2B,  testPinsSeg2A,  VI_MODE_REMOTE,   VI_MODE_LOCAL,    expConnectLocal },
      { "Connect B Local then Connect A VM",      testPinsSeg2B,  testPinsSeg2A,  VI_MODE_LOCAL,    VI_MODE_VM,       expConnectVm    },
      { "Connect B Remote then Connect A Remote", testPinsSeg2B,  testPinsSeg2A,  VI_MODE_REMOTE,   VI_MODE_REMOTE,   expConnectRemote}
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins1 with specified connect mode
      VERBOSE(VI.Connect(test.testPins1, VI_TO_DUT, test.connectMode1));

      //call the connect API on testPins2 with specified connect mode
      VERBOSE(VI.Connect(test.testPins2, VI_TO_DUT, test.connectMode2));

      //check testPins1 should be disconnected
      VERBOSE_CHECK_EQUAL(test.testPins1, expDisconnect.connectPath, VI.GetConnectPath(test.testPins1));
      VERBOSE_CHECK_EQUAL(test.testPins1, expDisconnect.connectMode, VI.GetConnectMode(test.testPins1));
      VERBOSE_CHECK(checkRegister(test.testPins1, RLY_REG_NAME, RLY, {
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));

      //check testPins2 expected value should be connected with the specified mode and register value
      VERBOSE_CHECK_EQUAL(test.testPins2, test.expected.connectPath, VI.GetConnectPath(test.testPins2));
      VERBOSE_CHECK_EQUAL(test.testPins2, test.expected.connectMode, VI.GetConnectMode(test.testPins2));
      VERBOSE_CHECK(checkRegister(test.testPins2, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expected.LLS   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expected.HS_RLY}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins2, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    test.expected.GC  },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expected.RHS1},
         { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expected.RLS1},
         { RLY_FH1,   RLY_FH1_OFFSET,   test.expected.FH1 },
         { RLY_FL1,   RLY_FL1_OFFSET,   test.expected.FL1 }
      }));

      //call the disconnect API on testPins2
      VERBOSE(VI.Disconnect(test.testPins2));

      //check testPins2 should be disconnected
      VERBOSE_CHECK_EQUAL(test.testPins2, expDisconnect.connectPath, VI.GetConnectPath(test.testPins2));
      VERBOSE_CHECK_EQUAL(test.testPins2, expDisconnect.connectMode, VI.GetConnectMode(test.testPins2));
      VERBOSE_CHECK(checkRegister(test.testPins2, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     expDisconnect.LLS   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  expDisconnect.HS_RLY}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins2, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    expDisconnect.GC   },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  expDisconnect.RHS1 },
         { RLY_RLS1,  RLY_RLS1_OFFSET,  expDisconnect.RLS1 },
         { RLY_FH1,   RLY_FH1_OFFSET,   expDisconnect.FH1  },
         { RLY_FL1,   RLY_FL1_OFFSET,   expDisconnect.FL1  }
      }));
    }
  }

  subTestHeader("Test Connect A or B and then Disconnect B or A");
  {
    struct TestStructConnectDisconnect {
      const char* id;
      //input
      const PinML testPins1;
      const PinML testPins2;
      const VI_CONNECT_MODE connectMode;
      //expected
      ExpConnectValue expected;
    };


    std::vector<TestStructConnectDisconnect> const connectTests {
      // id                                             testPins1,        testPins2         connectMode       expectedResult
      { "Connect 1A Local then Disconnect 1B",          ("pin1a"),        ("pin1b"),        VI_MODE_LOCAL,    expDisconnect},
      { "Connect 1B 2A Remote then Disconnect 1A 2B",   ("pin1b+pin2a"),  ("pin1a+pin2b"),  VI_MODE_REMOTE,   expDisconnect},
      { "Connect 3A 4B VM then Disconnect 3B 4A",       ("pin3a+pin4b"),  ("pin3b+pin4a"),  VI_MODE_VM,       expDisconnect},
      { "Connect 3A 4A Local then Disconnect 3B 4B",    ("pin3a+pin4a"),  ("pin3b+pin4b"),  VI_MODE_LOCAL,    expDisconnect}
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins1 with specified connect mode
      VERBOSE(VI.Connect(test.testPins1, VI_TO_DUT, test.connectMode));

      //call the disconnect API on testPins2
      VERBOSE(VI.Disconnect(test.testPins2));

      //check testPins1 should be disconnected
      VERBOSE_CHECK_EQUAL(test.testPins1, test.expected.connectPath, VI.GetConnectPath(test.testPins1));
      VERBOSE_CHECK_EQUAL(test.testPins1, test.expected.connectMode, VI.GetConnectMode(test.testPins1));
      VERBOSE_CHECK(checkRegister(test.testPins1, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expected.LLS   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expected.HS_RLY}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins1, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    test.expected.GC  },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expected.RHS1},
         { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expected.RLS1},
         { RLY_FH1,   RLY_FH1_OFFSET,   test.expected.FH1 },
         { RLY_FL1,   RLY_FL1_OFFSET,   test.expected.FL1 }
      }));

      //check testPins2 expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins2, test.expected.connectPath, VI.GetConnectPath(test.testPins2));
      VERBOSE_CHECK_EQUAL(test.testPins2, test.expected.connectMode, VI.GetConnectMode(test.testPins2));
      VERBOSE_CHECK(checkRegister(test.testPins2, CH_CSR2_REG_NAME, CH_CSR2, {
         { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expected.LLS   },
         { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expected.HS_RLY}
      }));
      VERBOSE_CHECK(checkRegister(test.testPins2, RLY_REG_NAME, RLY, {
         { RLY_GC,    RLY_GC_OFFSET,    test.expected.GC  },
         { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expected.RHS1},
         { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expected.RLS1},
         { RLY_FH1,   RLY_FH1_OFFSET,   test.expected.FH1 },
         { RLY_FL1,   RLY_FL1_OFFSET,   test.expected.FL1 }
      }));
    }
  }

  // Restore to default state
  subTestHeader("Restore Defaults");
  VERBOSE(VI.Disconnect(allVi));

  subTestHeader("Test FI Range Behaviors When Entering/Exiting VI_MODE_VM", 3);
  {
    // Check the FI range register value is set as default
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, CH_FMODE_I_RANGE_RESET));
    VERBOSE(VI.Connect(allViAB, VI_TO_DUT, VI_MODE_VM));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 0)); // reg 0 = 5uA

    VERBOSE(VI.InitializeMeasure(allVi));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 0));
    VERBOSE_CHECK_CLOSE(allVi, HCVI_IRANGE_DEF, VI.GetForceIRange(allVi), 0.0);

    VERBOSE(VI.SetMeasureIRange(allViAB, 5.0)); //non-default MI Range
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 0));
    VERBOSE_CHECK_CLOSE(allVi, 5.0, VI.GetForceIRange(allVi), 0.0);

    VERBOSE(VI.Connect(allViA, VI_TO_DUT, VI_MODE_VM));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 0));
    VERBOSE_CHECK_CLOSE(allVi, 5.0, VI.GetForceIRange(allVi), 0.0);

    VERBOSE(VI.Connect(allViB, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 6)); // reg 6 = 5A
    VERBOSE_CHECK_CLOSE(allVi, 5.0, VI.GetForceIRange(allVi), 0.0);

    VERBOSE(VI.Connect(allViB, VI_TO_DUT, VI_MODE_VM));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 0)); // reg 0 = 5uA

    VERBOSE(VI.SetClampsI(allVi, 500e-6));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 0));
    VERBOSE_CHECK_CLOSE(allVi, 5.0, VI.GetForceIRange(allVi), 0.0);

    VERBOSE(VI.Disconnect(allViAB));
    VERBOSE_CHECK(checkRegister(allVi, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, 6)); // reg 6 = 5A
    VERBOSE_CHECK_CLOSE(allVi, 5.0, VI.GetForceIRange(allVi), 0.0);

    //restore to default
    VERBOSE(VI.SetMeasureIRange(allVi, HCVI_IRANGE_DEF)); // Reset IRange value to default
    VERBOSE(VI.SetClampsI(allVi, HCVI_IRANGE_DEF)); // Reset clamp value to default
    VERBOSE(VI.SetMeasureVRange(allVi, HCVI_MVRANGE_DEF)); // Reset measureVRange value to default
    VERBOSE(VI.SetClampsV(allVi, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
  }

  subTestHeader("Test: Connect and Disconnect A&B");
  {
    struct ExpConnectABReg {
      const uint32_t RHS1;
      const uint32_t RLS1;
      const uint32_t FH1;
      const uint32_t FL1;
      const uint32_t LLS;
      const uint32_t HS_RLY;
      const uint32_t GC;
    };
    // The following ExpConnectABReg values are expected register states using the default RemoteSenseMode(A=BOTH, B=NONE)
    const ExpConnectABReg connectABLocal   = { 0,   0,   1,   1,   1,   1,   0 };
    const ExpConnectABReg connectABRemoteA = { 1,   1,   1,   1,   0,   0,   0 };
    const ExpConnectABReg connectABRemoteB = { 0,   0,   1,   1,   0,   0,   0 };
    const ExpConnectABReg connectABVmA     = { 1,   1,   0,   0,   0,   0,   0 };
    const ExpConnectABReg connectABVmB     = { 0,   0,   0,   0,   0,   0,   0 };
    const ExpConnectABReg disconnectAB     = { 0,   0,   0,   0,   1,   1,   1 };

    struct RemoteSenseHSLSReg {
      const uint32_t RHS1;
      const uint32_t RLS1;
    };
    const RemoteSenseHSLSReg remoteSenseHS   = { 1,   0 };
    const RemoteSenseHSLSReg remoteSenseLS   = { 0,   1 };
    const RemoteSenseHSLSReg remoteSenseBOTH = { 1,   1 };
    const RemoteSenseHSLSReg remoteSenseNONE = { 0,   0 };

    const PinML pinsA("pin1a+pin2a+pin3a+pin4a");
    const PinML pinsB("pin1b+pin2b+pin3b+pin4b");
    const PinML pinsAB("pin1ab+pin2ab+pin3ab+pin4ab");
    const PinML pins1A("pin1a");
    const PinML pins1B("pin1b");
    const PinML pins1AB("pin1ab");
    const PinML nonCh1A("pin2a+pin3a+pin4a");
    const PinML nonCh1B("pin2b+pin3b+pin4b");
    const PinML nonCh1AB("pin2ab+pin3ab+pin4ab");
    const PinML pins2A("pin2a");
    const PinML pins2B("pin2b");
    const PinML pins2AB("pin2ab");
    const PinML nonCh2AB("pin1ab+pin3ab+pin4ab");
    const PinML pins3A("pin3a");
    const PinML pins3B("pin3b");
    const PinML pins3AB("pin3ab");
    const PinML nonCh3AB("pin1ab+pin2ab+pin4ab");
    const int   numPinsAB(pinsAB.GetNumPins());
    const int   numPinsA(pinsA.GetNumPins());
    const int   numPinsB(pinsB.GetNumPins());
    const int   numPins1A(pins1A.GetNumPins());
    const int   numPins1B(pins1B.GetNumPins());

    subTestHeader("Scalar test of VI.Connect and VI.Disconnect() for AB");
    {
      struct TestStructConnectAB {
        const char* id;
        const PinML testPins;
        const VI_CONNECT_MODE connectMode;
        ExpConnectABReg expectedA;
        ExpConnectABReg expectedB;
      };
      
      struct TestStructConnectABbyChannel {
        const char* id;
        const PinML testPins;
        const PinML nonTestPins;
        const VI_CONNECT_MODE connectMode;
        const PinML expectedPinsA;
        const PinML expectedPinsB;
        ExpConnectABReg expectedA;
        ExpConnectABReg expectedB;
        ExpConnectABReg expectedNonCh;
      };

      std::vector<TestStructConnectAB> const connectABTests {
        // id                    testPins    connectMode         expectedA          expectedB
        { "Connect AB Local",     pinsAB,   VI_MODE_LOCAL,    connectABLocal,     connectABLocal   },
        { "Connect AB Remote",    pinsAB,   VI_MODE_REMOTE,   connectABRemoteA,   connectABRemoteB },
        { "Connect AB VM",        pinsAB,   VI_MODE_VM,       connectABVmA,       connectABVmB     },
      };

      std::vector<TestStructConnectABbyChannel> const connectABTestsbyChannel {
        // id                       testPins    nonTestPins,     connectMode      expectedPinsA,   expectedPinsB,      expectedA           expectedB         expectedNonCh
        { "Connect ch1AB Local",     pins1AB,    nonCh1AB,     VI_MODE_LOCAL,       pins1A,          pins1B,        connectABLocal,      connectABLocal,     disconnectAB },
        { "Connect ch2AB Remote",    pins2AB,    nonCh2AB,     VI_MODE_REMOTE,      pins2A,          pins2B,        connectABRemoteA,    connectABRemoteB,   disconnectAB },
        { "Connect ch3AB VM",        pins3AB,    nonCh3AB,     VI_MODE_VM,          pins3A,          pins3B,        connectABVmA,        connectABVmB,       disconnectAB },
      };

      unsigned idx(0);
      for (auto test : connectABTests) {
        ss.str(""); ss.clear();
        ss << "Subtest " << (++idx) << " of " << (connectABTests.size()+connectABTestsbyChannel.size()) << ", " << test.id;
        subTestHeader(ss.str(), 3);
        
        VERBOSE(VI.Connect(test.testPins, VI_TO_DUT, test.connectMode));
        VERBOSE_CHECK_EQUAL(test.testPins, test.connectMode, VI.GetConnectMode(test.testPins));
        VERBOSE_CHECK_EQUAL(test.testPins, VI_TO_DUT,        VI.GetConnectPath(test.testPins));
        VERBOSE_CHECK(checkRegister(pinsA, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedA.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedA.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   test.expectedA.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   test.expectedA.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    test.expectedA.GC   },
        }));
        VERBOSE_CHECK(checkRegister(pinsA, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expectedA.LLS     },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expectedA.HS_RLY  }
        }));

        VERBOSE_CHECK(checkRegister(pinsB, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedB.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedB.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   test.expectedB.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   test.expectedB.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    test.expectedB.GC   },
        }));
        VERBOSE_CHECK(checkRegister(pinsB, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expectedB.LLS     },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expectedB.HS_RLY  }
        }));

        VERBOSE(VI.Disconnect(test.testPins));
        VERBOSE_CHECK_EQUAL(test.testPins, VI_MODE_LOCAL,  VI.GetConnectMode(test.testPins));
        VERBOSE_CHECK_EQUAL(test.testPins, VI_DISCONNECTED, VI.GetConnectPath(test.testPins));
        VERBOSE_CHECK(checkRegister(pinsA, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  disconnectAB.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  disconnectAB.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   disconnectAB.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   disconnectAB.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    disconnectAB.GC   },
        }));
        VERBOSE_CHECK(checkRegister(pinsA, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     disconnectAB.LLS    },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  disconnectAB.HS_RLY }
        }));
        VERBOSE_CHECK(checkRegister(pinsB, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  disconnectAB.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  disconnectAB.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   disconnectAB.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   disconnectAB.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    disconnectAB.GC   },
        }));
        VERBOSE_CHECK(checkRegister(pinsB, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     disconnectAB.LLS    },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  disconnectAB.HS_RLY }
        }));
      }

      const int testSize(connectABTests.size()+connectABTestsbyChannel.size());
      for (auto test : connectABTestsbyChannel) {
        ss.str(""); ss.clear();
        ss << "Subtest " << (++idx) << " of " << testSize << ", " << test.id;
        subTestHeader(ss.str(), 3);

        VERBOSE(VI.Connect(test.testPins, VI_TO_DUT, test.connectMode));
        VERBOSE_CHECK_EQUAL(test.testPins,    test.connectMode, VI.GetConnectMode(test.testPins));
        VERBOSE_CHECK_EQUAL(test.nonTestPins, VI_MODE_LOCAL,    VI.GetConnectMode(test.nonTestPins));
        VERBOSE_CHECK_EQUAL(test.testPins,    VI_TO_DUT,        VI.GetConnectPath(test.testPins));
        VERBOSE_CHECK_EQUAL(test.nonTestPins, VI_DISCONNECTED,  VI.GetConnectPath(test.nonTestPins));
        VERBOSE_CHECK(checkRegister(test.expectedPinsA, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedA.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedA.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   test.expectedA.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   test.expectedA.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    test.expectedA.GC   },
        }));
        VERBOSE_CHECK(checkRegister(test.expectedPinsA, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expectedA.LLS     },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expectedA.HS_RLY  }
        }));

        VERBOSE_CHECK(checkRegister(test.expectedPinsB, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedB.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedB.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   test.expectedB.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   test.expectedB.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    test.expectedB.GC   },
        }));
        VERBOSE_CHECK(checkRegister(test.expectedPinsB, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expectedB.LLS     },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expectedB.HS_RLY  }
        }));

        VERBOSE_CHECK(checkRegister(test.nonTestPins, RLY_REG_NAME, RLY, {
          { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedNonCh.RHS1 },
          { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedNonCh.RLS1 },
          { RLY_FH1,   RLY_FH1_OFFSET,   test.expectedNonCh.FH1  },
          { RLY_FL1,   RLY_FL1_OFFSET,   test.expectedNonCh.FL1  },
          { RLY_GC,    RLY_GC_OFFSET,    test.expectedNonCh.GC   },
        }));
        VERBOSE_CHECK(checkRegister(test.nonTestPins, CH_CSR2_REG_NAME, CH_CSR2, {
          { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     test.expectedNonCh.LLS     },
          { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  test.expectedNonCh.HS_RLY  }
        }));

        VERBOSE(VI.Disconnect(test.testPins));
      }
    }

    subTestHeader("Non-Scalar test of VI.Connect and VI.Disconnect() for AB");
    {
      struct NonScalarConnectTest {
        std::vector<VI_CONNECT_MODE> connectModes;
        std::vector<ExpConnectABReg> expectedAReg;
        std::vector<ExpConnectABReg> expectedBReg;
      };

      NonScalarConnectTest testCase {
        { VI_MODE_LOCAL,      VI_MODE_REMOTE,       VI_MODE_VM   },
        { connectABLocal,     connectABRemoteA,     connectABVmA },
        { connectABLocal,     connectABRemoteB,     connectABVmB }
      };

      VIConnectModeM1D connectModeM1D   (numPinsAB);
      VIConnectModeM1D expectedModeM1D  (numPinsAB);
      UnsignedM1D      expectedARHS1M1D (numPinsA);
      UnsignedM1D      expectedARLS1M1D (numPinsA);
      UnsignedM1D      expectedAFL1M1D  (numPinsA);
      UnsignedM1D      expectedAFH1M1D  (numPinsA);
      UnsignedM1D      expectedAGCM1D   (numPinsA);
      UnsignedM1D      expectedALLSM1D  (numPinsA);
      UnsignedM1D      expectedAHSRLYM1D(numPinsA);
      UnsignedM1D      expectedBRHS1M1D (numPinsB);
      UnsignedM1D      expectedBRLS1M1D (numPinsB);
      UnsignedM1D      expectedBFL1M1D  (numPinsB);
      UnsignedM1D      expectedBFH1M1D  (numPinsB);
      UnsignedM1D      expectedBGCM1D   (numPinsB);
      UnsignedM1D      expectedBLLSM1D  (numPinsB);
      UnsignedM1D      expectedBHSRLYM1D(numPinsB);

      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPinsAB; ++idxPin) {
          const size_t caseSize = testCase.connectModes.size();
          const size_t caseIdx = idxPin % caseSize;

          connectModeM1D   [site][idxPin] = testCase.connectModes[caseIdx];
          expectedModeM1D  [site][idxPin] = testCase.connectModes[caseIdx];
          expectedARHS1M1D [site][idxPin] = testCase.expectedAReg[caseIdx].RHS1;
          expectedARLS1M1D [site][idxPin] = testCase.expectedAReg[caseIdx].RLS1;
          expectedAFH1M1D  [site][idxPin] = testCase.expectedAReg[caseIdx].FH1;
          expectedAFL1M1D  [site][idxPin] = testCase.expectedAReg[caseIdx].FL1;
          expectedAGCM1D   [site][idxPin] = testCase.expectedAReg[caseIdx].GC;
          expectedALLSM1D  [site][idxPin] = testCase.expectedAReg[caseIdx].LLS;
          expectedAHSRLYM1D[site][idxPin] = testCase.expectedAReg[caseIdx].HS_RLY;
          expectedBRHS1M1D [site][idxPin] = testCase.expectedBReg[caseIdx].RHS1;
          expectedBRLS1M1D [site][idxPin] = testCase.expectedBReg[caseIdx].RLS1;
          expectedBFL1M1D  [site][idxPin] = testCase.expectedBReg[caseIdx].FL1;
          expectedBFH1M1D  [site][idxPin] = testCase.expectedBReg[caseIdx].FH1;
          expectedBGCM1D   [site][idxPin] = testCase.expectedBReg[caseIdx].GC;
          expectedBLLSM1D  [site][idxPin] = testCase.expectedBReg[caseIdx].LLS;
          expectedBHSRLYM1D[site][idxPin] = testCase.expectedBReg[caseIdx].HS_RLY;
        }
      }

      VERBOSE(VI.Connect(pinsAB, VIConnectPathM1D(numPinsAB, VI_TO_DUT), connectModeM1D));
      VERBOSE_CHECK_EQUAL(pinsAB, expectedModeM1D, VI.GetConnectMode(pinsAB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_TO_DUT,       VI.GetConnectPath(pinsAB));
      VERBOSE_CHECK(checkRegister(pinsA, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  expectedARHS1M1D },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  expectedARLS1M1D },
        { RLY_FH1,   RLY_FH1_OFFSET,   expectedAFH1M1D  },
        { RLY_FL1,   RLY_FL1_OFFSET,   expectedAFL1M1D  },
        { RLY_GC,    RLY_GC_OFFSET,    expectedAGCM1D   },
      }));
      VERBOSE_CHECK(checkRegister(pinsA, CH_CSR2_REG_NAME, CH_CSR2, {
        { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     expectedALLSM1D   },
        { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  expectedAHSRLYM1D }
      }));
      VERBOSE_CHECK(checkRegister(pinsB, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  expectedBRHS1M1D },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  expectedBRLS1M1D },
        { RLY_FH1,   RLY_FH1_OFFSET,   expectedBFH1M1D  },
        { RLY_FL1,   RLY_FL1_OFFSET,   expectedBFL1M1D  },
        { RLY_GC,    RLY_GC_OFFSET,    expectedBGCM1D   },
      }));
      VERBOSE_CHECK(checkRegister(pinsA, CH_CSR2_REG_NAME, CH_CSR2, {
        { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     expectedBLLSM1D   },
        { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  expectedBHSRLYM1D }
      }));

      VERBOSE(VI.Disconnect(pinsAB));
    }

    subTestHeader("Scalar test of VI.SetRemoteSenseMode with different remote sense");
    {
      struct TestStructRemoteSense {
        const char* id;
        const PinML testPins;
        const VI_REMOTE_SENSE_MODE remoteSense;
        const VI_REMOTE_SENSE_MODE expRemoteSenseA;
        const VI_REMOTE_SENSE_MODE expRemoteSenseB;
      };

      std::vector<TestStructRemoteSense> const testCase {
        // id                                          testPins          remoteSense            expRemoteSenseA           expRemoteSenseB
        { "Set RemoteSenseMode to NONE with pinsA",     pinsA,      VI_REMOTE_SENSE_NONE,     VI_REMOTE_SENSE_NONE,     VI_REMOTE_SENSE_NONE },
        { "Set RemoteSenseMode to NONE with pinsB",     pinsB,      VI_REMOTE_SENSE_NONE,     VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_NONE },
        { "Set RemoteSenseMode to NONE with pinsAB",    pinsAB,     VI_REMOTE_SENSE_NONE,     VI_REMOTE_SENSE_NONE,     VI_REMOTE_SENSE_NONE },
        { "Set RemoteSenseMode to BOTH with pinsA",     pinsA,      VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_NONE },
        { "Set RemoteSenseMode to BOTH with pinsB",     pinsB,      VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_BOTH },
        { "Set RemoteSenseMode to BOTH with pinsAB",    pinsAB,     VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_BOTH },
        { "Set RemoteSenseMode to HS with pinsA",       pinsA,      VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_NONE },
        { "Set RemoteSenseMode to HS with pinsB",       pinsB,      VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_HS   },
        { "Set RemoteSenseMode to HS with pinsAB",      pinsAB,     VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_HS   },
        { "Set RemoteSenseMode to LS with pinsA",       pinsA,      VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_NONE },
        { "Set RemoteSenseMode to LS with pinsB",       pinsB,      VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_LS   },
        { "Set RemoteSenseMode to LS with pinsAB",      pinsAB,     VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_LS   },
      };

      unsigned idx(0);
      for (auto test : testCase) {
        ss.str(""); ss.clear();
        ss << "Subtest " << (++idx) << " of " << testCase.size() << ", " << test.id;
        subTestHeader(ss.str(), 3);

        VERBOSE(VI.SetRemoteSenseMode(test.testPins, VI_REMOTE_SENSE_DEFAULT));
        VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_BOTH, VI.GetRemoteSenseMode(pinsA));
        VERBOSE_CHECK_EQUAL(pinsB, VI_REMOTE_SENSE_NONE, VI.GetRemoteSenseMode(pinsB));

        VERBOSE(VI.SetRemoteSenseMode(test.testPins, test.remoteSense));
        VERBOSE_CHECK_EQUAL(pinsA, test.expRemoteSenseA, VI.GetRemoteSenseMode(pinsA));
        VERBOSE_CHECK_EQUAL(pinsB, test.expRemoteSenseB, VI.GetRemoteSenseMode(pinsB));
      }
    }

    subTestHeader("Non-scalar test of VI.SetRemoteSenseMode with different remote sense");
    {
      const std::vector<VI_REMOTE_SENSE_MODE> remoteSense     = { VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_BOTH, VI_REMOTE_SENSE_LS, VI_REMOTE_SENSE_HS, VI_REMOTE_SENSE_DEFAULT };
      const std::vector<VI_REMOTE_SENSE_MODE> expRemoteSenseA = { VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_BOTH, VI_REMOTE_SENSE_LS, VI_REMOTE_SENSE_HS, VI_REMOTE_SENSE_BOTH    };
      const std::vector<VI_REMOTE_SENSE_MODE> expRemoteSenseB = { VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_BOTH, VI_REMOTE_SENSE_LS, VI_REMOTE_SENSE_HS, VI_REMOTE_SENSE_NONE    };


      VIRemoteSenseModeM1D remoteSenseM1D    (numPinsAB);
      VIRemoteSenseModeM1D expRemoteSenseAM1D(numPinsA);
      VIRemoteSenseModeM1D expRemoteSenseBM1D(numPinsB);

      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPinsAB; ++idxPin) {
          const size_t caseSize = remoteSense.size();
          const size_t caseIdx = idxPin % caseSize;

          remoteSenseM1D [site][idxPin] = remoteSense[caseIdx];
          expRemoteSenseAM1D[site][idxPin] = expRemoteSenseA[caseIdx];
          expRemoteSenseBM1D[site][idxPin] = expRemoteSenseB[caseIdx];
        }
      }

      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default

      VERBOSE(VI.SetRemoteSenseMode(pinsAB, remoteSenseM1D));
      VERBOSE_CHECK_EQUAL(pinsA, expRemoteSenseAM1D, VI.GetRemoteSenseMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, expRemoteSenseBM1D, VI.GetRemoteSenseMode(pinsB));
    }

    subTestHeader("Test of VI.SetRemoteSenseMode last one wins");
    {
      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default

      VIRemoteSenseModeM1D remoteSenseM1D((numPinsAB+numPinsA));

      FillArray(remoteSenseM1D, {{ numPinsAB, VI_REMOTE_SENSE_DEFAULT }, { numPinsA, VI_REMOTE_SENSE_HS }});
      VERBOSE(VI.SetRemoteSenseMode((pinsAB+pinsA), remoteSenseM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_HS, VI.GetRemoteSenseMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_REMOTE_SENSE_NONE, VI.GetRemoteSenseMode(pinsB));

      FillArray(remoteSenseM1D, {{ numPinsAB, VI_REMOTE_SENSE_LS }, { numPinsB, VI_REMOTE_SENSE_BOTH }});
      VERBOSE(VI.SetRemoteSenseMode((pinsAB+pinsB), remoteSenseM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_LS, VI.GetRemoteSenseMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_REMOTE_SENSE_BOTH, VI.GetRemoteSenseMode(pinsB));

      FillArray(remoteSenseM1D, {{ numPinsA, VI_REMOTE_SENSE_NONE }, { numPinsAB, VI_REMOTE_SENSE_HS }});
      VERBOSE(VI.SetRemoteSenseMode((pinsA+pinsAB), remoteSenseM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_HS, VI.GetRemoteSenseMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_REMOTE_SENSE_HS, VI.GetRemoteSenseMode(pinsB));

      FillArray(remoteSenseM1D, {{ numPinsB, VI_REMOTE_SENSE_LS }, { numPinsAB, VI_REMOTE_SENSE_DEFAULT }});
      VERBOSE(VI.SetRemoteSenseMode((pinsB+pinsAB), remoteSenseM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_BOTH, VI.GetRemoteSenseMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_REMOTE_SENSE_NONE, VI.GetRemoteSenseMode(pinsB));
    }

    subTestHeader("Test of VI.SetRemoteSenseMode Integration test");
    {
      VIRemoteSenseModeM1D remoteSenseM1D((numPinsA+numPinsB));

      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default

      VERBOSE(VI.SetRemoteSenseMode(pinsA, VI_REMOTE_SENSE_NONE));
      VERBOSE(VI.SetRemoteSenseMode(pinsB, VI_REMOTE_SENSE_BOTH));
      VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_NONE, VI.GetRemoteSenseMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_REMOTE_SENSE_BOTH, VI.GetRemoteSenseMode(pinsB));

      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_HS));
      VERBOSE_CHECK_EQUAL((pinsA+pinsB), VI_REMOTE_SENSE_HS, VI.GetRemoteSenseMode(pinsA+pinsB));

      FillArray(remoteSenseM1D, {{ numPinsA, VI_REMOTE_SENSE_HS }, { numPinsB, VI_REMOTE_SENSE_LS }});
      VERBOSE(VI.SetRemoteSenseMode(pinsB, VI_REMOTE_SENSE_LS));
      VERBOSE_CHECK_EQUAL((pinsA+pinsB), remoteSenseM1D, VI.GetRemoteSenseMode(pinsA+pinsB));

      FillArray(remoteSenseM1D, {{ numPinsA, VI_REMOTE_SENSE_NONE }, { numPinsB, VI_REMOTE_SENSE_BOTH }});
      VERBOSE(VI.SetRemoteSenseMode((pinsA+pinsB), remoteSenseM1D));
      VERBOSE_CHECK_EQUAL((pinsA+pinsB), remoteSenseM1D, VI.GetRemoteSenseMode(pinsA+pinsB));

      FillArray(remoteSenseM1D, {{ numPinsA, VI_REMOTE_SENSE_BOTH }, { numPinsB, VI_REMOTE_SENSE_NONE }});
      VERBOSE(VI.SetRemoteSenseMode(pinsA, VI_REMOTE_SENSE_DEFAULT));
      VERBOSE_CHECK_EQUAL((pinsA+pinsB), remoteSenseM1D, VI.GetRemoteSenseMode(pinsA+pinsB));
    }

    subTestHeader("Test of VI.Connect and VI.SetRemoteSenseMode");
    {
      constexpr VI_CONNECT_MODE connectModes[] = { VI_MODE_REMOTE, VI_MODE_VM };

      struct TestStructRemoteSense {
        const VI_REMOTE_SENSE_MODE remoteSenseA;
        const VI_REMOTE_SENSE_MODE remoteSenseB;
        const RemoteSenseHSLSReg expectedA;
        const RemoteSenseHSLSReg expectedB;
      };

      std::vector<TestStructRemoteSense> const testCase {
        //    remoteSenseA              remoteSenseB             expectedA            expectedB
        { VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_NONE,     remoteSenseBOTH,     remoteSenseNONE },
        { VI_REMOTE_SENSE_NONE,     VI_REMOTE_SENSE_BOTH,     remoteSenseNONE,     remoteSenseBOTH },
        { VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_LS,       remoteSenseHS,       remoteSenseLS   },
        { VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_HS,       remoteSenseLS,       remoteSenseHS   },
        { VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_HS,       remoteSenseBOTH,     remoteSenseHS   },
        { VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_LS,       remoteSenseBOTH,     remoteSenseLS   },
        { VI_REMOTE_SENSE_HS,       VI_REMOTE_SENSE_BOTH,     remoteSenseHS,       remoteSenseBOTH },
        { VI_REMOTE_SENSE_LS,       VI_REMOTE_SENSE_BOTH,     remoteSenseLS,       remoteSenseBOTH },
        { VI_REMOTE_SENSE_BOTH,     VI_REMOTE_SENSE_BOTH,     remoteSenseBOTH,     remoteSenseBOTH },
      };

      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default

      unsigned idx(0);
      for (const VI_CONNECT_MODE& mode : connectModes) {
        for (auto test : testCase) {
          ss.str(""); ss.clear();
          ss << "Subtest " << (++idx) << " of " << testCase.size()
             << ", VI_CONNECT_MODE: " << mode << ", RemoteSenseMode on pinsA: " << test.remoteSenseA << ", RemoteSenseMode on pinsB: " << test.remoteSenseB;
          subTestHeader(ss.str(), 3);

          VERBOSE(VI.SetRemoteSenseMode(pinsA, test.remoteSenseA));
          VERBOSE(VI.SetRemoteSenseMode(pinsB, test.remoteSenseB));
          VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, mode));
          VERBOSE_CHECK(checkRegister(pinsA, RLY_REG_NAME, RLY, {
            { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedA.RHS1 },
            { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedA.RLS1 },
          }));
          VERBOSE_CHECK(checkRegister(pinsB, RLY_REG_NAME, RLY, {
            { RLY_RHS1,  RLY_RHS1_OFFSET,  test.expectedB.RHS1 },
            { RLY_RLS1,  RLY_RLS1_OFFSET,  test.expectedB.RLS1 },
          }));

          VERBOSE(VI.Disconnect(pinsAB));
          VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default
        }
      }
    }

    subTestHeader("Test ConnectA&B, ConnectA/B combination behaviors");
    {
      VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_MODE_REMOTE,  VI.GetConnectMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_MODE_LOCAL,   VI.GetConnectMode(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_MODE_LOCAL,   VI.GetConnectMode(pinsAB));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_TO_DUT,       VI.GetConnectPath(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_DISCONNECTED, VI.GetConnectPath(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_DISCONNECTED, VI.GetConnectPath(pinsAB));

      VERBOSE(VI.Connect(pinsAB,  VI_TO_DUT, VI_MODE_VM));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_MODE_LOCAL,   VI.GetConnectMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_MODE_LOCAL,   VI.GetConnectMode(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_MODE_VM,      VI.GetConnectMode(pinsAB));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_DISCONNECTED, VI.GetConnectPath(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_DISCONNECTED, VI.GetConnectPath(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_TO_DUT,       VI.GetConnectPath(pinsAB));

      VERBOSE(VI.Connect(pinsAB,  VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.Connect(pinsB,   VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_MODE_LOCAL,   VI.GetConnectMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_MODE_REMOTE,  VI.GetConnectMode(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_MODE_LOCAL,   VI.GetConnectMode(pinsAB));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_DISCONNECTED, VI.GetConnectPath(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_TO_DUT,       VI.GetConnectPath(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_DISCONNECTED, VI.GetConnectPath(pinsAB));

      VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_VM));
      VERBOSE(VI.Disconnect(pinsA));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_MODE_LOCAL,   VI.GetConnectMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_MODE_LOCAL,   VI.GetConnectMode(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_MODE_LOCAL,   VI.GetConnectMode(pinsAB));
      VERBOSE_CHECK_EQUAL(pinsA,  VI_DISCONNECTED, VI.GetConnectPath(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB,  VI_DISCONNECTED, VI.GetConnectPath(pinsB));
      VERBOSE_CHECK_EQUAL(pinsAB, VI_DISCONNECTED, VI.GetConnectPath(pinsAB));

      subTestHeader("Combination Test of RemoteSenseMode and Connect/Disconnect Operations for Ports AB, A, and B");
      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default

      VIRemoteSenseModeM1D remoteSenseM1D(numPins1A+numPins1B);
      FillArray(remoteSenseM1D, {{ numPins1A, VI_REMOTE_SENSE_HS }, { numPins1B, VI_REMOTE_SENSE_LS }});

      VERBOSE(VI.SetRemoteSenseMode((pins1A+pins1B), remoteSenseM1D));
      VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE_CHECK(checkRegister(pins1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseHS.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseHS.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(pins1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseLS.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseLS.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseBOTH.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseBOTH.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseNONE.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseNONE.RLS1 },
      }));

      VERBOSE(VI.SetRemoteSenseMode(pins1A, VI_REMOTE_SENSE_DEFAULT));
      VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE_CHECK(checkRegister(pins1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseBOTH.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseBOTH.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(pins1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseNONE.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseNONE.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseBOTH.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseBOTH.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseNONE.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseNONE.RLS1 },
      }));

      VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM)); // connectA/B not influenced by SetRemoteSenseMode
      VERBOSE_CHECK(checkRegister(pins1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABVmA.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABVmA.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(pins1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABVmB.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABVmB.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABVmA.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABVmA.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABVmB.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABVmB.RLS1 },
      }));

      VERBOSE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_LOCAL)); // VI_MODE_LOCAL not influenced by SetRemoteSenseMode
      VERBOSE_CHECK(checkRegister(pins1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(pins1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));

      VERBOSE(VI.SetRemoteSenseMode((pins1A+pins1B), VI_REMOTE_SENSE_BOTH));
      VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_VM));
      VERBOSE_CHECK(checkRegister(pins1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseBOTH.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseBOTH.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(pins1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseBOTH.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseBOTH.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseBOTH.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseBOTH.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  remoteSenseNONE.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  remoteSenseNONE.RLS1 },
      }));

      VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_LOCAL)); // VI_MODE_LOCAL not influenced by SetRemoteSenseMode
      VERBOSE_CHECK(checkRegister(pins1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(pins1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1A, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));
      VERBOSE_CHECK(checkRegister(nonCh1B, RLY_REG_NAME, RLY, {
        { RLY_RHS1,  RLY_RHS1_OFFSET,  connectABLocal.RHS1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  connectABLocal.RLS1 },
      }));

      VERBOSE(VI.Disconnect(pinsAB));
      VERBOSE(VI.SetRemoteSenseMode(pinsAB, VI_REMOTE_SENSE_DEFAULT)); // restore to default
    }
  }


  //This struct will store the expected value for cache and register
  struct ExpGateValue {
    const VI_GATE_STATE gateState;
    const unsigned gateON;
    const unsigned chGateOff;
  };

  //This is the only possible expected value for Gate API. define and reuse this
  //                                     gateState          gateON    chGateOff
  const ExpGateValue expGateOn      =   {VI_GATE_ON,          1,        0 };
  const ExpGateValue expGateOffLoz  =   {VI_GATE_OFF_LOZ,     0,        0 };
  const ExpGateValue expGateOffHiz  =   {VI_GATE_OFF_HIZ,     0,        1 };

  subTestHeader("Scalar test of VI.Gate()");
  {
    struct TestStructGate {
      const char* id;
      //input
      const PinML testPins;
      const VI_GATE_STATE gateState;
      //expected
      ExpGateValue expected;
    };

    std::vector<TestStructGate> const gateTests {
      // id                     testPins          gateState         expected
      { "Gate 1AB On",          ("pin1ab"),       VI_GATE_ON,       expGateOn       },
      { "Gate 1A 2B Off Loz",   ("pin1a+pin2b"),  VI_GATE_OFF_LOZ,  expGateOffLoz   },
      { "Gate 3A 4A off Hiz",   ("pin3a+pin4a"),  VI_GATE_OFF_HIZ,  expGateOffHiz   },
      { "Gate 3B 4B On",        ("pin3b+pin4b"),  VI_GATE_ON,       expGateOn       },
    };

    unsigned idx(0);
    for (auto test : gateTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << gateTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the gate API on testPins with specified gateState
      VERBOSE(VI.Gate(test.testPins, test.gateState));

      //check testPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins, test.expected.gateState, VI.GetGateState(test.testPins));
      CHECK_REGISTER(test.testPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, test.expected.gateON);

      if(!test.expected.gateON) { //if gateOn is true, CH_GATE_OFF check can be skipped
        CHECK_REGISTER(test.testPins, CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE, CH_GATE_OFF_G_OFF_MODE_OFFSET, test.expected.chGateOff);
      }
    }
  }

  subTestHeader("Non-scalar test of VI.Gate()");
  {
    struct TestStructGateNonScalar {
      const char* id;
      //input
      const PinML testPins;
      VIGateStateM1D gateStateM1D;
      //expected
      const std::vector<ExpGateValue> expected; //the size depends on pins's size

      // Constructor for two gate state modes, fills gateState using FillArrayWith2Values
      TestStructGateNonScalar(const char* id, const PinML& testPins,  VI_GATE_STATE gateState1,  VI_GATE_STATE gateState2,  std::initializer_list<ExpGateValue> expected)
          : id(id), testPins(testPins), gateStateM1D(testPins.GetNumPins())
          , expected(expected)
      {
          fillArrayWith2Values(gateStateM1D, 0, testPins.GetNumPins(), gateState1, gateState2);
      }

      //the two getter below is used to convert the value from the vector into *M1D
      //it is not possible to use template for the function due to this class is defined in a local function
      VIGateStateM1D getExpectedValues(const VI_GATE_STATE ExpGateValue::*member) const {
        VIGateStateM1D exp(testPins.GetNumPins());
        for (int i = 0; i < static_cast<int>(expected.size()); ++i) {
          exp.SetValue(i, expected[i].*member);
        }
        return exp;
      }

      UnsignedM1D getExpectedValues(const unsigned ExpGateValue::*member) const {
        UnsignedM1D exp(testPins.GetNumPins());
        for (int i = 0; i < static_cast<int>(expected.size()); ++i) {
            exp.SetValue(i, expected[i].*member);
        }
        return exp;
      }
    };

    const PinML testPinsSeg1("pin1a+pin2b");
    const PinML testPinsSeg2("pin3b+pin4a");

    std::vector<TestStructGateNonScalar> const gateTests {
      // id                             testPins,     connectMode1      connectMode2              expectedResult
      { "Gate 1A On Gate 2B LoZ",   testPinsSeg1, VI_GATE_ON,       VI_GATE_OFF_LOZ,    {expGateOn,       expGateOffLoz}},
      { "Gate 1A LoZ Gate 2B HiZ",  testPinsSeg1, VI_GATE_OFF_LOZ,  VI_GATE_OFF_HIZ,    {expGateOffLoz,   expGateOffHiz}},
      { "Gate 3B HiZ Gate 4A On",   testPinsSeg2, VI_GATE_OFF_HIZ,  VI_GATE_ON,         {expGateOffHiz,   expGateOn    }},
      { "Gate 3B HiZ Gate 4A HiZ",  testPinsSeg2, VI_GATE_OFF_HIZ,  VI_GATE_OFF_HIZ,    {expGateOffHiz,   expGateOffHiz}}
    };

    unsigned idx(0);
    for (auto test : gateTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << gateTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the gate API on testPins with specified gateState
      VERBOSE(VI.Gate(test.testPins, test.gateStateM1D));

      //check testPins expected value for cache and register
      VERBOSE_CHECK_EQUAL(test.testPins, test.getExpectedValues(&ExpGateValue::gateState) , VI.GetGateState(test.testPins));
      CHECK_REGISTER(test.testPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, test.getExpectedValues(&ExpGateValue::gateON));

      for(int i=0; i < test.testPins.GetNumPins(); i++) {
        if( !test.expected[i].gateON ) { //if gateOn is true, CH_GATE_OFF check can be skipped
          CHECK_REGISTER((PinML) test.testPins[i], CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE, CH_GATE_OFF_G_OFF_MODE_OFFSET, test.expected[i].chGateOff);
        }
      }
    }
  }

  subTestHeader("Test Clamps behavior during GateOff");
  {
    struct TestStructGateClamps {
      const char* id;
      const VI_FORCE_TYPE forceType;
      const VI_GATE_STATE gateState;
      const uint32_t expRegValue;
    };

    const uint32_t expRegCV = 0x1570; // Expected CH_CDAC value with default VClamps
    const uint32_t expRegCI = 0x32AB; // Expected CH_CDAC value with default IClamps

    std::vector<TestStructGateClamps> const gateClampTests {
      //                id   forceType        gateState  expRegValue
      { "FV -> GateOffHiZ", VI_FORCE_V, VI_GATE_OFF_HIZ,    expRegCV },
      { "FI -> GateOffHiZ", VI_FORCE_I, VI_GATE_OFF_HIZ,    expRegCV },
      { "FI -> GateOffLoZ", VI_FORCE_I, VI_GATE_OFF_LOZ,    expRegCI },
      { "FV -> GateOffLoZ", VI_FORCE_V, VI_GATE_OFF_LOZ,    expRegCI }
    };

    const PinML testPins("pin1a+pin2a+pin3a+pin4a");

    VERBOSE(VI.Gate(testPins, VI_GATE_ON)); // pre-setup to GateOn

    unsigned idx(0);
    for (auto test : gateClampTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << gateClampTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      if (test.forceType == VI_FORCE_V) {
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
      } else {
        VERBOSE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
      }

      VERBOSE(VI.Gate(testPins, test.gateState));
      CHECK_REGISTER(testPins, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, test.expRegValue);

      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      CHECK_REGISTER(testPins, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, 
                      VI.GetForceType(testPins) == VI_FORCE_V ? expRegCI : expRegCV);
    }

    // Restore defaults
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("test of VI.SetSwitchMode, VI.ConnectDZ, and VI.ConnectMS");
  {
    const PinML pinsA("pin1a+pin2a+pin3a+pin4a");
    const PinML pinsB("pin1b+pin2b+pin3b+pin4b");
    const PinML pinsAB("pin1ab+pin2ab+pin3ab+pin4ab");

    // Connect switch mode, which can only be VI_SWITCH_AUTO. Setting switch mode to VI_SWITCH_AUTO is a no-op
    VERBOSE_CHECK_EQUAL(pinsA, VI_SWITCH_AUTO, VI.GetSwitchMode(pinsA));
    VERBOSE_CHECK_EQUAL(pinsB, VI_SWITCH_AUTO, VI.GetSwitchMode(pinsB));
    VERBOSE_CHECK_EQUAL(pinsAB, VI_SWITCH_AUTO, VI.GetSwitchMode(pinsAB));
    VERBOSE(VI.SetSwitchMode(pinsA, VI_SWITCH_AUTO));
    VERBOSE(VI.SetSwitchMode(pinsB, VI_SWITCH_AUTO));
    VERBOSE(VI.SetSwitchMode(pinsAB, VI_SWITCH_AUTO));

    // Connect DZ
    VERBOSE(VI.ConnectDZ(pinsA, VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pinsA, VI_MODE_LOCAL, VI.GetConnectDZMode(pinsA));
    VERBOSE_CHECK_EQUAL(pinsB, VI_MODE_LOCAL, VI.GetConnectDZMode(pinsB));
    VERBOSE_CHECK_EQUAL(pinsAB, VI_MODE_LOCAL, VI.GetConnectDZMode(pinsAB));
    VERBOSE(VI.ConnectDZ(pinsA, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pinsA, VI_MODE_REMOTE, VI.GetConnectDZMode(pinsA));
    VERBOSE_CHECK_EQUAL(pinsB, VI_MODE_REMOTE, VI.GetConnectDZMode(pinsB));
    VERBOSE_CHECK_EQUAL(pinsAB, VI_MODE_REMOTE, VI.GetConnectDZMode(pinsAB));

    // TODO: ConnectMS could be used for Hex sense. And this property might not be cache-only
  }

  // Restore to default state
  subTestHeader("Restore Defaults");
  VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
}

TEST(ForceClamp)
{
  PrintTestName(IsForceClamp);
  const PinM pin1a("pin1a");
  const PinML pins("pin1a+pin2a+pin3a+pin4a");
  const PinML &pinsA(allViA);
  const PinML &pinsB(allViB);
  const PinML  pinAB(allViAB);

  const unsigned numPins(pins.GetNumPins());
  const FloatM1D clampISrcM1D(numPins, 1_A);
  const FloatM1D clampISnkM1D(numPins, 0_A);
  const FloatM1D &measureIRange = clampISrcM1D;
  const FloatM1D clampVMaxM1D(numPins, 5_V);
  const FloatM1D clampVMinM1D(numPins, 0_V);
  const FloatM1D forceVM1D(numPins, 1.0);
  const FloatM1D forceVRangeM1D(numPins, 1.0);
  const FloatM1D forceIM1D(numPins, 1.0);
  const FloatM1D forceIRangeM1D(numPins, 1.0);
  constexpr unsigned CH_CSR2_PULSE_MODE_CONTINUOUS(0);

  subTestHeader("ClampI");
  {
    VERBOSE(VI.SetMeasureIRange(pins, measureIRange));
    VERBOSE(VI.SetClampsI(pin1a, 1_A));
    VERBOSE(VI.SetClampsI(pin1a, 1_A, 0_A));
    VERBOSE(VI.SetClampsI(pins, 1_A));
    VERBOSE(VI.SetClampsI(pins, clampISrcM1D));
    VERBOSE(VI.SetClampsI(pins, 1_A, 0_A));
    VERBOSE(VI.SetClampsI(pins, clampISrcM1D, clampISnkM1D));
  }

  subTestHeader("ClampV");
  {
    VERBOSE(VI.SetClampsV(pin1a, 5_V, 0_V));
    VERBOSE(VI.SetClampsV(pins, 5_V, 0_V));
    VERBOSE(VI.SetClampsV(pins, clampVMaxM1D, clampVMinM1D));
  }

  subTestHeader("ForceI simple");
  {
    struct TestStructForceI {
      const char* id;
      const PinML pins;
      const VI_FORCE_TYPE forceType;
      const double forceI;
      const double forceIRange;
      const double measureVRange;
      const double clampVmax;
      const double clampVmin;
      const unsigned expectedFdacReg;
      const unsigned expectedCdacReg;
      const unsigned expectedIRangeReg;
    };

    std::vector<TestStructForceI> const forceItests {
      // id                    | pin | forceType | forceI | forceIRange | measureVRange | clampVmax | clampVmin | FdacReg | CdacReg | IRangeReg |
      { "ForceI in 5uA range",   pins, VI_FORCE_I, 5e-6,    5e-6,         5.0,            5.0,         0.0,       0xF1AB,    0x497,    0 },
      { "ForceI in 50uA range",  pins, VI_FORCE_I, 50e-6,   50e-6,        5.0,            5.0,         0.0,       0xF1A8,    0x497,    1 },
      { "ForceI in 500uA range", pins, VI_FORCE_I, 500e-6,  500e-6,       5.0,            5.0,         0.0,       0xF18B,    0x497,    2 },
      { "ForceI in 5mA range",   pins, VI_FORCE_I, 5e-3,    5e-3,         5.0,            5.0,         0.0,       0xF06E,    0x497,    3 },
      { "ForceI in 50mA range",  pins, VI_FORCE_I, 50e-3,   50e-3,        5.0,            5.0,         0.0,       0xF085,    0x497,    4 },
      { "ForceI in 500mA range", pins, VI_FORCE_I, 500e-3,  500e-3,       5.0,            5.0,         0.0,       0xF06B,    0x497,    5 },
      { "ForceI in 5A range",    pins, VI_FORCE_I, 5.0,     5.0,          5.0,            5.0,         0.0,       0xF06B,    0x497,    6 },
      { "ForceI in 30A range",   pins, VI_FORCE_I, 30.0,    30.0,         5.0,            4.5 ,        0.0,       0xF06B,    0x42b,    7 }
    };

    const unsigned CH_FMODE_F_RANGE_FORCE_CURRENT_MODE(6);
    unsigned idx(0);
    std::ostringstream stmTitle;
    stmTitle << " of " << forceItests.size() << ", simple test for ForceI.";
    VERBOSE(VI.SetRailsV(allVi, 0.0, 0.0, VI_RAILS_BALANCED)); //This can't be removed when auto rails is implemented
    for (auto test : forceItests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << stmTitle.str() << " " << test.id;
      subTestHeader(stm.str(), 3);

      const bool isHCMode(test.forceI > 5.0);
      const PinML& testPins(isHCMode ? allViAB : test.pins);
      if (isHCMode) { // set 30A Rails mode
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
        VERBOSE(VI.SetRemoteSenseMode(testPins, VI_REMOTE_SENSE_DEFAULT));
        VERBOSE_CHECK_EQUAL(pinsA, VI_REMOTE_SENSE_BOTH, VI.GetRemoteSenseMode(pinsA));
      }
      VERBOSE(VI.Force(testPins, test.forceType, test.forceI, test.forceIRange, test.measureVRange, test.clampVmax, test.clampVmin, VI_FORCE_APPLY));

      VERBOSE_CHECK_EQUAL(testPins, test.forceType, VI.GetForceType(test.pins));
      VERBOSE_CHECK_CLOSE(testPins, test.forceI, VI.GetForceI(test.pins), 0.0);
      VERBOSE_CHECK_CLOSE(testPins, test.forceIRange, VI.GetForceIRange(test.pins), 0.0);
      VERBOSE_CHECK_CLOSE(testPins, test.measureVRange, VI.GetMeasureVRange(test.pins), 0.0);
      VERBOSE_CHECK_CLOSE(testPins, test.clampVmax, VI.GetClampVmax(test.pins), 0.0);
      VERBOSE_CHECK_CLOSE(testPins, test.clampVmin, VI.GetClampVmin(test.pins), 0.0);
      CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expectedFdacReg);
      CHECK_REGISTER(testPins, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, test.expectedCdacReg);
      CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, CH_FMODE_F_RANGE_FORCE_CURRENT_MODE);
      CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, test.expectedIRangeReg);
      if (isHCMode) { // restore to default rails mode
        VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_IRANGE_DEF, VI_FORCE_REMOVE));
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      }
    }
  }

  subTestHeader("ForceI with force control, scalar");
  {
    struct ForceITestStruct {
      const char* id;
      double forceIValue;
      double iRange; // force/meaure range
      double clampVmax;
      double clampVmin;
      uint32_t expRegFdac;
      uint32_t expRegIRange;
      uint32_t expRegCdac;
      VI_FORCE_CONTROL forceControl;
      VI_GATE_STATE expGateState;
      VI_CONNECT_PATH expConnectPath;
      VI_CONNECT_MODE expConnectMode;
    };
    constexpr double clampVmax25V       (25.0);
    constexpr double clampVmax25VHalfLsb(25.0 - LSB_CDAC_60V / 2.0);
    constexpr double clampVmin25V       (-25.0);
    constexpr double clampVmin25VHalfLsb(-25.0 + LSB_CDAC_60V / 2.0);
    constexpr double clampVmax4P5V       (4.5);
    constexpr double clampVmax4P5VHalfLsb(4.5 - LSB_CDAC_60V / 2.0);
    constexpr double clampVmin4P5V       (-4.5);
    constexpr double clampVmin4P5VHalfLsb(-4.5 + LSB_CDAC_60V / 2.0);

    const std::vector<ForceITestStruct> tests = {
      // id                    | forceIValue                      | iRange      | clampVmax           | clampVmin           | expRegFdac | expRegIRange | expRegCdac | forceControl    | expGateState   | expConnectPath | expConnectMode |
      { "FI within 5uA, max"   , 5.0e-6 - (LSB_FDAC_5UA / 2.0)    ,       5.0e-6, clampVmax25V        , clampVmin25V        , 0xF1AA     , 0x0          , 0x1570      , VI_FORCE_APPLY  , VI_GATE_ON     , VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 5uA, half"  , (5.0e-6 + LSB_FDAC_5UA) / 2.0    ,       5.0e-6, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB8D6     , 0x0          , 0x156F      , VI_FORCE_REMOVE , VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 5uA, neg"   , -5.0e-6                          ,       5.0e-6, clampVmax25V        , clampVmin25V        , 0xE55      , 0x0          , 0x1570      , VI_FORCE_CONNECT, VI_GATE_OFF_LOZ, VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 50uA, max"  , 50.0e-6 - (LSB_FDAC_50UA / 2.0)  ,      50.0e-6, clampVmax25V        , clampVmin25V        , 0xF1A8     , 0x1          , 0x1570      , VI_FORCE_ENABLE , VI_GATE_ON     , VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 50uA, half" , (50.0e-6 + LSB_FDAC_50UA) / 2.0  ,      50.0e-6, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB8D5     , 0x1          , 0x156F      , VI_FORCE_DISABLE, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 50uA, neg"  , -50.0e-6                         ,      50.0e-6, clampVmax25V        , clampVmin25V        , 0xE58      , 0x1          , 0x1570      , VI_FORCE_APPLY  , VI_GATE_ON     , VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 500uA, max" , 500.0e-6 - (LSB_FDAC_500UA / 2.0),     500.0e-6, clampVmax25V        , clampVmin25V        , 0xF18B     , 0x2          , 0x1570      , VI_FORCE_REMOVE , VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 500uA, half", (500.0e-6 + LSB_FDAC_500UA) / 2.0,     500.0e-6, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB8C6     , 0x2          , 0x156F      , VI_FORCE_CONNECT, VI_GATE_OFF_LOZ, VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 500uA, neg" , -500.0e-6                        ,     500.0e-6, clampVmax25V        , clampVmin25V        , 0xE75      , 0x2          , 0x1570      , VI_FORCE_ENABLE , VI_GATE_ON     , VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 5mA, max"   , 5.0e-3 - (LSB_FDAC_5MA / 2.0)    ,       5.0e-3, clampVmax25V        , clampVmin25V        , 0xF06D     , 0x3          , 0x1570      , VI_FORCE_DISABLE, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 5mA, half"  , (5.0e-3 + LSB_FDAC_5MA) / 2.0    ,       5.0e-3, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB837     , 0x3          , 0x156F      , VI_FORCE_APPLY  , VI_GATE_ON     , VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 5mA, neg"   , -5.0e-3                          ,       5.0e-3, clampVmax25V        , clampVmin25V        , 0xF92      , 0x3          , 0x1570      , VI_FORCE_REMOVE , VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 50mA, max"  , 50.0e-3 - (LSB_FDAC_50MA / 2.0)  ,      50.0e-3, clampVmax25V        , clampVmin25V        , 0xF085     , 0x4          , 0x1570      , VI_FORCE_CONNECT, VI_GATE_OFF_LOZ, VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 50mA, half" , (50.0e-3 + LSB_FDAC_50MA) / 2.0  ,      50.0e-3, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB843     , 0x4          , 0x156F      , VI_FORCE_ENABLE , VI_GATE_ON     , VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 50mA, neg"  , -50.0e-3                         ,      50.0e-3, clampVmax25V        , clampVmin25V        , 0xF7B      , 0x4          , 0x1570      , VI_FORCE_DISABLE, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 500mA, max" , 500.0e-3 - (LSB_FDAC_500MA / 2.0),     500.0e-3, clampVmax25V        , clampVmin25V        , 0xF06B     , 0x5          , 0x1570      , VI_FORCE_APPLY  , VI_GATE_ON     , VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 500mA, half", (500.0e-3 + LSB_FDAC_500MA) / 2.0,     500.0e-3, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB836     , 0x5          , 0x156F      , VI_FORCE_REMOVE , VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 500mA, neg" , -500.0e-3                        ,     500.0e-3, clampVmax25V        , clampVmin25V        , 0xF95      , 0x5          , 0x1570      , VI_FORCE_CONNECT, VI_GATE_OFF_LOZ, VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 5A, max"    , 5.0 - (LSB_FDAC_5A / 2.0)        ,          5.0, clampVmax25V        , clampVmin25V        , 0xF06B     , 0x6          , 0x1570      , VI_FORCE_ENABLE , VI_GATE_ON     , VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 5A, half"   , (5.0 + LSB_FDAC_5A) / 2.0        ,          5.0, clampVmax25VHalfLsb , clampVmin25VHalfLsb , 0xB836     , 0x6          , 0x156F      , VI_FORCE_DISABLE, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 5A, neg"    , -5.0                             ,          5.0, clampVmax25V        , clampVmin25V        , 0xF95      , 0x6          , 0x1570      , VI_FORCE_APPLY  , VI_GATE_ON     , VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 30A, max"   , 30.0 - (LSB_FDAC_30A / 2.0)      ,         30.0, clampVmax4P5V       , clampVmin4P5V       , 0xF06B     , 0x7          , 0x042b      , VI_FORCE_REMOVE , VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FI within 30A, half"  , (30.0 + LSB_FDAC_30A) / 2.0      ,         30.0, clampVmax4P5VHalfLsb, clampVmin4P5VHalfLsb, 0xB836     , 0x7          , 0x042b      , VI_FORCE_CONNECT, VI_GATE_OFF_LOZ, VI_TO_DUT      , VI_MODE_REMOTE },
      { "FI within 30A, neg"   , -30.0                            ,         30.0, clampVmax4P5V       , clampVmin4P5V       , 0xF95      , 0x7          , 0x042b      , VI_FORCE_ENABLE , VI_GATE_ON     , VI_DISCONNECTED, VI_MODE_LOCAL  },
    };

    unsigned idx(0);
    bool isPortA(true);
    std::ostringstream ss;
    for (const auto &test : tests) {
      ss.str("");
      ss.clear();
      ss << "Subtest " << (++idx) << " of " << tests.size() << ", FI with force control scalar." << " " << test.id << ", pin: " << (isPortA ? "pinsA" : "pinsB") << ", ForceIValue: " << test.forceIValue << ", iRange: " << test.iRange << ", clampVmax: " << test.clampVmax << ", clampVmin: " << test.clampVmin << ", forceControl: " << test.forceControl;
      subTestHeader(ss.str(), 3);

      const bool isHCMode(std::fabs(test.forceIValue) > 5.0);
      const PinML testPins(isHCMode ? allViAB : (isPortA ? pinsA : pinsB));
      const PinML nonTestPins(isPortA ? pinsB : pinsA);
      isPortA = !isPortA; // toggle between port A and B

      if (isHCMode) { // set 30A Rails mode
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
      }
      VERBOSE(VI.Force(testPins, VI_FORCE_I, test.forceIValue, test.iRange, test.clampVmax, test.clampVmax, test.clampVmin, test.forceControl));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_I, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_I, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, test.forceIValue, VI.GetForceI(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceIValue, VI.GetForceI(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.iRange, VI.GetForceIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.iRange, VI.GetForceIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.iRange, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.iRange, VI.GetMeasureIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.clampVmax, VI.GetClampVmax(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.clampVmax, VI.GetClampVmax(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.clampVmin, VI.GetClampVmin(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.clampVmin, VI.GetClampVmin(pinsB), 0.0);
      VERBOSE_CHECK_EQUAL(testPins, test.expGateState, VI.GetGateState(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, test.expGateState, VI.GetGateState(nonTestPins));
      VERBOSE_CHECK_EQUAL(testPins, test.expConnectPath, VI.GetConnectPath(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_DISCONNECTED, VI.GetConnectPath(nonTestPins));
      VERBOSE_CHECK_EQUAL(testPins, test.expConnectMode, VI.GetConnectMode(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_MODE_LOCAL, VI.GetConnectMode(nonTestPins));
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expRegFdac);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, test.expRegIRange);
      CHECK_REGISTER(pinsA, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, test.expRegCdac);
      CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET);
      // restore to defaults
      if (isHCMode) { // restore to default rails mode
        VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_IRANGE_DEF, VI_FORCE_REMOVE));
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      }
      else {
        VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FV_DEF));
        VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(testPins));
      }
    }
  }

  subTestHeader("Continuous mode, clamp limitations", 3);
  {
    // A table illustrates above rules as below:
    // | continuous mode | FV < -0.1V | -0.1V <= FV <= 0.1V | FV > 0.1V |
    // | --------------- | ---------- | ------------------- | --------- |
    // | clampImax (A)   | 0 ~ 0.75   | 0 ~ 2.5             | 0 ~ 2.5   |
    // | clampImin (A)   | -2.5 ~ 0   | -2.5 ~ 0            | -0.75 ~ 0 |
    constexpr double vForceN1V (-1.0);
    constexpr double vForceP05V( 0.05);
    constexpr double vForce1V  ( 1.0);
    constexpr double clampMaxP75A(0.75);
    constexpr double clampMax2P5A(2.5);
    constexpr double clampMinNP75A(-0.75);
    constexpr double clampMinN2P5A(-2.5);
    auto checkForceVInputs = [&] (const PinML &pins, const double value, const double range, const double clampImax, const double clampImin) {
      VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
      VERBOSE_CHECK_CLOSE(pins, value, VI.GetForceV(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, range, VI.GetForceVRange(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, HCVI_CV_MAX_DEF, VI.GetClampVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, HCVI_CV_MIN_DEF, VI.GetClampVmin(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, clampImax, VI.GetClampImax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, clampImin, VI.GetClampImin(pins), 0.0);
      // TODO: enable when ganging is supported in continuous mode
      // CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_CONTINUOUS);
    };
    // pre-conditions
    VERBOSE(VI.SetClampsV(allViA, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
    VERBOSE(VI.SetConfig(allViA, VI_CONFIG_CONTINUOUS, HCVI_CON_CURRENT_DEF, HCVI_VOLTAGE_MAX));
    VERBOSE(VI.SetMeasureIRange(allViA, clampMax2P5A));
    VERBOSE(VI.SetMeasureVRange(allViA, HCVI_MEASURE_VRANGE_DEF));

    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A));
    checkForceVInputs(pinsA, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A));
    checkForceVInputs(pinsB, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A));
    checkForceVInputs(pinsA, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A, clampMaxP75A, clampMinN2P5A, VI_FORCE_APPLY));
    checkForceVInputs(pinsB, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A, clampMaxP75A, clampMinN2P5A, VI_FORCE_REMOVE));
    checkForceVInputs(pinsA, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A, clampMaxP75A, clampMinN2P5A, VI_FORCE_CONNECT));
    checkForceVInputs(pinsB, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A, clampMaxP75A, clampMinN2P5A, VI_FORCE_ENABLE));
    checkForceVInputs(pinsA, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForceN1V, vForceN1V, clampMaxP75A, clampMaxP75A, clampMinN2P5A, VI_FORCE_DISABLE));
    checkForceVInputs(pinsB, vForceN1V, vForceN1V, clampMaxP75A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMax2P5A, clampMinN2P5A, VI_FORCE_APPLY));
    checkForceVInputs(pinsA, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMax2P5A, clampMinN2P5A, VI_FORCE_REMOVE));
    checkForceVInputs(pinsB, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMax2P5A, clampMinN2P5A, VI_FORCE_CONNECT));
    checkForceVInputs(pinsA, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMax2P5A, clampMinN2P5A, VI_FORCE_ENABLE));
    checkForceVInputs(pinsB, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForceP05V, vForceP05V, clampMax2P5A, clampMax2P5A, clampMinN2P5A, VI_FORCE_DISABLE));
    checkForceVInputs(pinsA, vForceP05V, vForceP05V, clampMax2P5A, clampMinN2P5A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMax2P5A, clampMinNP75A, VI_FORCE_APPLY));
    checkForceVInputs(pinsB, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMax2P5A, clampMinNP75A, VI_FORCE_REMOVE));
    checkForceVInputs(pinsA, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMax2P5A, clampMinNP75A, VI_FORCE_CONNECT));
    checkForceVInputs(pinsB, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A);
    VERBOSE(VI.Force(pinsA, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMax2P5A, clampMinNP75A, VI_FORCE_ENABLE));
    checkForceVInputs(pinsA, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A);
    VERBOSE(VI.Force(pinsB, VI_FORCE_V, vForce1V, vForce1V, clampMax2P5A, clampMax2P5A, clampMinNP75A, VI_FORCE_DISABLE));
    checkForceVInputs(pinsB, vForce1V, vForce1V, clampMax2P5A, clampMinNP75A);
    // restore
    VERBOSE(VI.ForceV(allViA, HCVI_FV_DEF, HCVI_FV_DEF));
    VERBOSE(VI.SetConfig(allViA, VI_CONFIG_PULSED, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX));
  }

  subTestHeader("ForceI with force control, non-scalar");
  {
    struct ForceITestStruct {
      const char* id;
      double forceIValue;
      double iRange; // force/meaure range
      double clampVmax;
      double clampVmin;
      uint32_t expRegFdac;
      uint32_t expRegIRange;
      uint32_t expRegCdac;
    };
    constexpr double clampVmax25V       (25.0);
    constexpr double clampVmax25VHalfLsb(25.0 - LSB_CDAC_60V / 2.0);
    constexpr double clampVmin25V       (-25.0);
    constexpr double clampVmin25VHalfLsb(-25.0 + LSB_CDAC_60V / 2.0);

    const std::vector<ForceITestStruct> tests = {
      // id                    | forceIValue                      | iRange      | clampVmax          | clampVmin          | expRegFdac | expRegIRange | expRegCdac |
      { "FI within 5uA, max"   , 5.0e-6 - (LSB_FDAC_5UA / 2.0)    ,       5.0e-6, clampVmax25V       , clampVmin25V       , 0xF1AA     , 0x0          , 0x1570      },
      { "FI within 5uA, half"  , (5.0e-6 + LSB_FDAC_5UA) / 2.0    ,       5.0e-6, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB8D6     , 0x0          , 0x156F      },
      { "FI within 5uA, neg"   , -5.0e-6                          ,       5.0e-6, clampVmax25V       , clampVmin25V       , 0xE55      , 0x0          , 0x1570      },
      { "FI within 50uA, max"  , 50.0e-6 - (LSB_FDAC_50UA / 2.0)  ,      50.0e-6, clampVmax25V       , clampVmin25V       , 0xF1A8     , 0x1          , 0x1570      },
      { "FI within 50uA, half" , (50.0e-6 + LSB_FDAC_50UA) / 2.0  ,      50.0e-6, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB8D5     , 0x1          , 0x156F      },
      { "FI within 50uA, neg"  , -50.0e-6                         ,      50.0e-6, clampVmax25V       , clampVmin25V       , 0xE58      , 0x1          , 0x1570      },
      { "FI within 500uA, max" , 500.0e-6 - (LSB_FDAC_500UA / 2.0),     500.0e-6, clampVmax25V       , clampVmin25V       , 0xF18B     , 0x2          , 0x1570      },
      { "FI within 500uA, half", (500.0e-6 + LSB_FDAC_500UA) / 2.0,     500.0e-6, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB8C6     , 0x2          , 0x156F      },
      { "FI within 500uA, neg" , -500.0e-6                        ,     500.0e-6, clampVmax25V       , clampVmin25V       , 0xE75      , 0x2          , 0x1570      },
      { "FI within 5mA, max"   , 5.0e-3 - (LSB_FDAC_5MA / 2.0)    ,       5.0e-3, clampVmax25V       , clampVmin25V       , 0xF06D     , 0x3          , 0x1570      },
      { "FI within 5mA, half"  , (5.0e-3 + LSB_FDAC_5MA) / 2.0    ,       5.0e-3, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB837     , 0x3          , 0x156F      },
      { "FI within 5mA, neg"   , -5.0e-3                          ,       5.0e-3, clampVmax25V       , clampVmin25V       , 0xF92      , 0x3          , 0x1570      },
      { "FI within 50mA, max"  , 50.0e-3 - (LSB_FDAC_50MA / 2.0)  ,      50.0e-3, clampVmax25V       , clampVmin25V       , 0xF085     , 0x4          , 0x1570      },
      { "FI within 50mA, half" , (50.0e-3 + LSB_FDAC_50MA) / 2.0  ,      50.0e-3, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB843     , 0x4          , 0x156F      },
      { "FI within 50mA, neg"  , -50.0e-3                         ,      50.0e-3, clampVmax25V       , clampVmin25V       , 0xF7B      , 0x4          , 0x1570      },
      { "FI within 500mA, max" , 500.0e-3 - (LSB_FDAC_500MA / 2.0),     500.0e-3, clampVmax25V       , clampVmin25V       , 0xF06B     , 0x5          , 0x1570      },
      { "FI within 500mA, half", (500.0e-3 + LSB_FDAC_500MA) / 2.0,     500.0e-3, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB836     , 0x5          , 0x156F      },
      { "FI within 500mA, neg" , -500.0e-3                        ,     500.0e-3, clampVmax25V       , clampVmin25V       , 0xF95      , 0x5          , 0x1570      },
      { "FI within 5A, max"    , 5.0 - (LSB_FDAC_5A / 2.0)        ,          5.0, clampVmax25V       , clampVmin25V       , 0xF06B     , 0x6          , 0x1570      },
      { "FI within 5A, half"   , (5.0 + LSB_FDAC_5A) / 2.0        ,          5.0, clampVmax25VHalfLsb, clampVmin25VHalfLsb, 0xB836     , 0x6          , 0x156F      },
      { "FI within 5A, neg"    , -5.0                             ,          5.0, clampVmax25V       , clampVmin25V       , 0xF95      , 0x6          , 0x1570      },
    };
    // iterate siteless parameter independently
    struct ForceControlTestStruct {
      VI_FORCE_CONTROL forceControl;
      VI_GATE_STATE expGateState;
      VI_CONNECT_PATH expConnectPath;
      VI_CONNECT_MODE expConnectMode;
    };
    const std::vector<ForceControlTestStruct> forceControls = {
      //forceControl    | expGateState   | expConnectPath | expConnectMode |
      { VI_FORCE_APPLY  , VI_GATE_ON     , VI_TO_DUT      , VI_MODE_REMOTE },
      { VI_FORCE_REMOVE , VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { VI_FORCE_CONNECT, VI_GATE_OFF_LOZ, VI_TO_DUT      , VI_MODE_REMOTE },
      { VI_FORCE_ENABLE , VI_GATE_ON     , VI_DISCONNECTED, VI_MODE_LOCAL  },
      { VI_FORCE_DISABLE, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
    };

    const int numTests(tests.size());
    const int numForceControls(forceControls.size());
    bool isPortA(true);
    int idxTest(0);
    int idxForceControl(0);
    std::ostringstream ss;
    while ((idxTest / numTests) == 0) {
      ss.str("");
      ss.clear();
      ss << "Subtest FI with force control non-scalar";
      subTestHeader(ss.str(), 3);

      const PinML testPins(isPortA ? pinsA : pinsB);
      const PinML nonTestPins(isPortA ? pinsB : pinsA);
      isPortA = !isPortA; // toggle between port A and B
      const int numPins(testPins.GetNumPins());
      FloatM1D forceValueM1D(numPins);
      FloatM1D iRangeM1D(numPins);
      FloatM1D clampVmaxM1D(numPins);
      FloatM1D clampVminM1D(numPins);
      UnsignedM1D expRegFdacM1D(numPins);
      UnsignedM1D expRegIRangeM1D(numPins);
      UnsignedM1D expRegCdacM1D(numPins);
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPins; ++idxPin) {
          const auto &test = tests[idxTest % numTests]; // loop through test case repeatedly in sequence
          ss.str("");
          ss.clear();
          ss << "  " << test.id << ", forceIValue: " << test.forceIValue << ", iRange: " << test.iRange << ", clampVmax: " << test.clampVmax << ", clampVmin: " << test.clampVmin;
          subTestHeader(ss.str(), 3);

          forceValueM1D    [site][idxPin] = test.forceIValue;
          iRangeM1D        [site][idxPin] = test.iRange;
          clampVmaxM1D     [site][idxPin] = test.clampVmax;
          clampVminM1D     [site][idxPin] = test.clampVmin;
          expRegFdacM1D    [site][idxPin] = test.expRegFdac;
          expRegIRangeM1D  [site][idxPin] = test.expRegIRange;
          expRegCdacM1D    [site][idxPin] = test.expRegCdac;
          ++idxTest;
        }
      }

      const auto &forceControl = forceControls[idxForceControl % numForceControls]; // loop through force control case repeatedly in sequence
      ++idxForceControl;
      ss.str("");
      ss.clear();
      ss << "  forceControl: " << forceControl.forceControl;
      subTestHeader(ss.str(), 3);

      VERBOSE(VI.Force(testPins, VI_FORCE_I, forceValueM1D, iRangeM1D, clampVmaxM1D, clampVmaxM1D, clampVminM1D, forceControl.forceControl));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_I, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_I, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, forceValueM1D, VI.GetForceI(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceValueM1D, VI.GetForceI(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, iRangeM1D, VI.GetForceIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, iRangeM1D, VI.GetForceIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, iRangeM1D, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, iRangeM1D, VI.GetMeasureIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, clampVmaxM1D, VI.GetClampVmax(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, clampVmaxM1D, VI.GetClampVmax(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, clampVminM1D, VI.GetClampVmin(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, clampVminM1D, VI.GetClampVmin(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(testPins, clampVminM1D, VI.GetClampVmin(pinsB), 0.0);
      VERBOSE_CHECK_EQUAL(testPins, forceControl.expGateState, VI.GetGateState(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, forceControl.expGateState, VI.GetGateState(nonTestPins));
      VERBOSE_CHECK_EQUAL(testPins, forceControl.expConnectPath, VI.GetConnectPath(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_DISCONNECTED, VI.GetConnectPath(nonTestPins));
      VERBOSE_CHECK_EQUAL(testPins, forceControl.expConnectMode, VI.GetConnectMode(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_MODE_LOCAL, VI.GetConnectMode(nonTestPins));
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expRegIRangeM1D);
      CHECK_REGISTER(pinsA, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, expRegCdacM1D);
      // restore to defaults
      VERBOSE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_APPLY));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
  }

  subTestHeader("Force");
  {
    VERBOSE(VI.SetMeasureIRange(pins, 1.0)); // To ensure that the measure I range is equal or greater than the clampI.
    VERBOSE(VI.Force(pin1a, VI_FORCE_V, 1.0, 1.0, 1.0));
    VERBOSE(VI.Force(pins, VI_FORCE_V, 1.0, 1.0, 1.0));
    VERBOSE(VI.Force(pins, VI_FORCE_V, forceVM1D, forceVRangeM1D, clampISrcM1D));
    VERBOSE(VI.Force(pin1a, VI_FORCE_V, 1.0, 1.0, 1.0, 0.0));
    VERBOSE(VI.Force(pin1a, VI_FORCE_V, 1.0, 1.0, 1.0, 1.0, -1.0, VI_FORCE_APPLY));

    VERBOSE(VI.Force(pin1a, VI_FORCE_I, 1.0, 1.0, 1.0));
    VERBOSE(VI.Force(pins, VI_FORCE_I, 1.0, 1.0, 1.0));
    VERBOSE(VI.Force(pins, VI_FORCE_I, forceIM1D, forceIRangeM1D, clampISrcM1D));
    VERBOSE(VI.Force(pin1a, VI_FORCE_I, 1.0, 1.0, 5.0, 0.0));
    VERBOSE(VI.Force(pin1a, VI_FORCE_I, 1.0, 1.0, 5.0, 5.0, 0.0, VI_FORCE_REMOVE));
  }

  subTestHeader("ForceV");
  {
    VERBOSE(VI.ForceV(pins, 1.0));
    VERBOSE(VI.ForceV(pin1a, 1.0));
    VERBOSE(VI.ForceV(pin1a, forceVM1D));
    VERBOSE(VI.ForceV(pins, 1.0, 1.0));
    VERBOSE(VI.ForceV(pins, forceVM1D, forceVRangeM1D));
  }

  struct TestStructForceV {
    const char* id;
    const PinML testPin;
    const PinML nonTestPin;
    const VI_FORCE_CONTROL forceControl;
    const double forceValue;
    const double forceRange;
    const double measureIRange;
    const double clampImax;
    const double clampImin;
    const unsigned expectedFdacReg;
    const unsigned expectedFmodeReg;
    const unsigned expectedCdacReg;
    const VI_GATE_STATE gateState;
    const VI_CONNECT_PATH connectPath;
    const VI_CONNECT_MODE connectMode;
  };
  std::vector<TestStructForceV> const forceVtests {
    // id                       | testPin | nonTestPin  |   forceControl       | forceValue         | fRange | IRange | clampImax           | clampImin          | CH_FDAC | CH_FMODE | CH_CDAC   | GateState      | ConnectPath    | ConnectMode |
    { "FV with VI_FORCE_APPLY",   pinsA,   pinsB+pinAB,   VI_FORCE_APPLY,    2.5-LSB_FDAC_2P5V/2,  2.5,    5.0,     5.0,                 -5.0,                 0xFCFF,   0x1,       0x3237,    VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE },
    { "FV with VI_FORCE_REMOVE",  pinsB,   pinsA+pinAB,   VI_FORCE_REMOVE,   2.5+LSB_FDAC_2P5V/2,  5.0,    5.0,     50e-3,               -50e-3,               0xBD8A,   0x2,        0x117,    VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
    { "FV with VI_FORCE_CONNECT", pinAB,   pinsA+pinsB,   VI_FORCE_CONNECT,  2.5,                  5.1,    5.0,     50e-3+LSB_CDAC_5A/2, -50e-3,               0x9E78,   0x3,        0x118,    VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE },
    { "FV with VI_FORCE_ENABLE",  pinsA,   pinsB+pinAB,   VI_FORCE_ENABLE,   2.5,                 24.9,    5.0,     50e-3,               -50e-3+LSB_CDAC_5A/2, 0x8C80,   0x4,        0x117,    VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL  },
    { "FV with VI_FORCE_DISABLE", pinsB,   pinsA+pinAB,   VI_FORCE_DISABLE, -2.5,                 60.0,    5.0,     50e-3+LSB_CDAC_5A/2, -50e-3-LSB_CDAC_5A/2, 0x7ACB,   0x5,        0x118,    VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  }
  };
  subTestHeader("ForceV with force control scalar");
  {
    unsigned idx(0);
    for (auto test : forceVtests) {
      std::ostringstream stm;
      PinML testPins(test.testPin);
      stm << "Subtest " << (++idx) << " of " << forceVtests.size() << ", " << test.id
          << ", pins: " << testPins
          << ", fv: " << test.forceValue
          << ", fvRange: " << test.forceRange
          << ", ciMax: " << test.clampImax
          << ", ciMin: " << test.clampImin;
      subTestHeader(stm.str(), 3);
      PinML nonTestPins(test.nonTestPin);
      VERBOSE(VI.Force(testPins, VI_FORCE_V, test.forceValue, test.forceRange, test.measureIRange, test.clampImax, test.clampImin, test.forceControl));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_V, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_V, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, test.forceValue, VI.GetForceV(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceValue, VI.GetForceV(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.forceRange, VI.GetForceVRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceRange, VI.GetForceVRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.measureIRange, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.measureIRange, VI.GetMeasureIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.clampImax, VI.GetClampImax(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.clampImax, VI.GetClampImax(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.clampImin, VI.GetClampImin(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.clampImin, VI.GetClampImin(pinsB), 0.0);
      VERBOSE_CHECK_EQUAL(pinsA, test.gateState, VI.GetGateState(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, test.gateState, VI.GetGateState(pinsB));
      VERBOSE_CHECK_EQUAL(testPins, test.connectPath, VI.GetConnectPath(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_DISCONNECTED, VI.GetConnectPath(nonTestPins));
      VERBOSE_CHECK_EQUAL(testPins, test.connectMode, VI.GetConnectMode(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_MODE_LOCAL, VI.GetConnectMode(nonTestPins));
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expectedFdacReg);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, test.expectedFmodeReg);
      CHECK_REGISTER(pinsA, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, test.expectedCdacReg);
      VERBOSE(VI.Force(testPins, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
    }
  }

  subTestHeader("ForceV with force control non-scalar");
  {
    struct TestStructForceV {
      const char* id;
      const PinML testPin;
      const PinML nonTestPin;
      const VI_FORCE_CONTROL forceControl;
      const std::vector<double> forceValue;
      const std::vector<double> forceRange;
      const double measureIRange;
      const std::vector<double> clampImax;
      const std::vector<double> clampImin;
      const std::vector<unsigned> expectedFdacReg;
      const std::vector<unsigned> expectedFmodeReg;
      const std::vector<unsigned> expectedCdacReg;
      const VI_GATE_STATE gateState;
      const VI_CONNECT_PATH connectPath;
      const VI_CONNECT_MODE connectMode;
    };
    std::vector<TestStructForceV> const forceVtests {
      // id                       | testPin | nonTestPin | forceControl    | forceValue                 | fRange      | IRange    | clampImax                   | clampImin                     | CH_FDAC       | CH_FMODE      | CH_CDAC        | GateState      | ConnectPath    | ConnectMode |
      { "FV with VI_FORCE_APPLY",    pinsA,  pinsB+pinAB,   VI_FORCE_APPLY,   {2.5-LSB_FDAC_2P5V/2, 2.5},  { 2.5,  5},   5.0,     {5.0, 5.0-LSB_CDAC_5A/2},     {-5.0, -5.0+LSB_CDAC_5A/2},     {0xFCFF, 0xBD8A}, {0x1, 0x2},   {0x3237, 0x3237},  VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE },
      { "FV with VI_FORCE_REMOVE",   pinsB,  pinsA+pinAB,   VI_FORCE_REMOVE,  {2.5+LSB_FDAC_2P5V/2, 2.5},  { 5.0, 10},   5.0,     {50e-3, 50e-3-LSB_CDAC_5A/2}, {-50e-3, -50e-3+LSB_CDAC_5A/2}, {0xBD8A, 0x9E78}, {0x2, 0x3},     {0x117, 0x117},  VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FV with VI_FORCE_CONNECT",  pinAB,  pinsA+pinsB,   VI_FORCE_CONNECT, {2.5, -2.5},                 { 5.1, -25},  5.0,     {50e-3+LSB_CDAC_5A/2, 50e-3}, {-50e-3, -50e-3+LSB_CDAC_5A/2}, {0x9E78, 0x7380}, {0x3, 0x4},     {0x118, 0x117},  VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE },
      { "FV with VI_FORCE_ENABLE",   pinsA,  pinsB+pinAB,   VI_FORCE_ENABLE,  {2.5, -2.5},                 {24.9, -60},  5.0,     {50e-3, 50e-3-LSB_CDAC_5A/2}, {-50e-3+LSB_CDAC_5A/2, -50e-3}, {0x8C80, 0x7ACB}, {0x4, 0x5},     {0x117, 0x117},  VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL  },
      { "FV with VI_FORCE_DISABLE",  pinsB,  pinsA+pinAB,   VI_FORCE_DISABLE, {-2.5, 2.5},                 {-60.0, 2.5}, 5.0,     {50e-3+LSB_CDAC_5A/2, 50e-3}, {-50e-3-LSB_CDAC_5A/2, -50e-3}, {0x7ACB, 0xFd00}, {0x5, 0x1},     {0x118, 0x117},  VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL  }
    };

    unsigned idx(0);
    for (auto test : forceVtests) {
      PinML testPins(test.testPin);
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << forceVtests.size() << ", " << test.id
          << ", pins: " << testPins
          << ", fv: " << test.forceValue
          << ", fvRange: " << test.forceRange
          << ", ciMax: " << test.clampImax
          << ", ciMin: " << test.clampImin;
      subTestHeader(stm.str(), 3);
      PinML nonTestPins(test.nonTestPin);
      FloatM1D forceValueM1D(testPins.GetNumPins());
      FloatM1D forceRangeM1D(testPins.GetNumPins());
      FloatM1D clampImaxM1D(testPins.GetNumPins());
      FloatM1D clampIminM1D(testPins.GetNumPins());
      UnsignedM1D expectedFdacReg(testPins.GetNumPins());
      UnsignedM1D expectedFmodeReg(testPins.GetNumPins());
      UnsignedM1D expectedCdacReg(testPins.GetNumPins());
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE siteNum(siteItr.GetValue());
        for (int numPin(0); numPin < testPins.GetNumPins(); ++numPin) {
          forceValueM1D[siteNum][numPin] = test.forceValue[numPin % test.forceValue.size()];
          forceRangeM1D[siteNum][numPin] = test.forceRange[numPin % test.forceRange.size()];
          clampImaxM1D[siteNum][numPin] = test.clampImax[numPin % test.clampImax.size()];
          clampIminM1D[siteNum][numPin] = test.clampImin[numPin % test.clampImin.size()];
          expectedFdacReg[siteNum][numPin] = test.expectedFdacReg[numPin % test.expectedFdacReg.size()];
          expectedFmodeReg[siteNum][numPin] = test.expectedFmodeReg[numPin % test.expectedFmodeReg.size()];
          expectedCdacReg[siteNum][numPin] = test.expectedCdacReg[numPin % test.expectedCdacReg.size()];
        }
      }

      VERBOSE(VI.Force(testPins, VI_FORCE_V, forceValueM1D, forceRangeM1D, FloatM1D(testPins.GetNumPins(), test.measureIRange), clampImaxM1D, clampIminM1D, test.forceControl));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_V, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_V, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, forceValueM1D, VI.GetForceV(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceValueM1D, VI.GetForceV(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, forceRangeM1D, VI.GetForceVRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceRangeM1D, VI.GetForceVRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.measureIRange, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.measureIRange, VI.GetMeasureIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, clampImaxM1D, VI.GetClampImax(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, clampImaxM1D, VI.GetClampImax(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, clampIminM1D, VI.GetClampImin(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, clampIminM1D, VI.GetClampImin(pinsB), 0.0);
      VERBOSE_CHECK_EQUAL(pinsA, test.gateState, VI.GetGateState(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, test.gateState, VI.GetGateState(pinsB));
      VERBOSE_CHECK_EQUAL(testPins, test.connectPath, VI.GetConnectPath(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_DISCONNECTED, VI.GetConnectPath(nonTestPins));
      VERBOSE_CHECK_EQUAL(testPins, test.connectMode, VI.GetConnectMode(testPins));
      VERBOSE_CHECK_EQUAL(nonTestPins, VI_MODE_LOCAL, VI.GetConnectMode(nonTestPins));
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expectedFdacReg);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, expectedFmodeReg);
      CHECK_REGISTER(pinsA, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, expectedCdacReg);
      VERBOSE(VI.Force(testPins, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
    }
  }
  subTestHeader("ForceV with force control with site loop");
  {
    unsigned idx(0);
    Sites savedSites(ActiveSites);
    unsigned const numTests(savedSites.GetNumSites() * forceVtests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);
      for (auto test : forceVtests) {
        std::ostringstream stm;
        const PinML &testPins(test.testPin);
        stm << "Subtest " << (++idx) << " of " << numTests << ", " << test.id
            << ", site: " << site
            << ", isPortA: " << test.testPin
            << ", pins: " << testPins
            << ", fv: " << test.forceValue
            << ", fvRange: " << test.forceRange
            << ", ciMax: " << test.clampImax
            << ", ciMin: " << test.clampImin;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        FloatM1D vForceM1D(testPins.GetNumPins(), 0.0);
        FloatM1D fvRangeM1D(testPins.GetNumPins(), HCVI_FVRANGE_DEF);
        FloatM1D iMinClampM1D(testPins.GetNumPins(), HCVI_CI_MIN_DEF);
        FloatM1D iMaxClampM1D(testPins.GetNumPins(), -HCVI_CI_MIN_DEF);
        FloatM1D iRangeM1D(testPins.GetNumPins(), HCVI_IRANGE_DEF);
        VIGateStateM1D gateStateM1D(testPins.GetNumPins(), VI_GATE_OFF_LOZ);
        VIConnectPathM1D connectPathM1D(testPins.GetNumPins(), VI_DISCONNECTED);
        VIConnectModeM1D connectModeM1D(testPins.GetNumPins(), VI_MODE_LOCAL);
        UnsignedM1D expectedFdacReg(testPins.GetNumPins(), 0x8000); // default fv=0
        UnsignedM1D expectedFmodeReg(testPins.GetNumPins(), HCVI_FVRANGE_DEF_REG); // default fvRange=2.5V
        UnsignedM1D expectedCdacReg(testPins.GetNumPins(), 0x32ab); // default clamps=+-5mA with default iRange=5mA
        vForceM1D[site] = test.forceValue;
        fvRangeM1D[site] = test.forceRange;
        iMinClampM1D[site] = test.clampImin;
        iMaxClampM1D[site] = test.clampImax;
        iRangeM1D[site] = test.measureIRange;
        gateStateM1D[site] = test.gateState;
        connectPathM1D[site] = test.connectPath;
        connectModeM1D[site] = test.connectMode;
        expectedFdacReg[site] = test.expectedFdacReg;
        expectedFmodeReg[site] = test.expectedFmodeReg;
        expectedCdacReg[site] = test.expectedCdacReg;
        const PinML &nonTestPins(test.nonTestPin);
        VERBOSE(VI.Force(testPins, VI_FORCE_V, test.forceValue, test.forceRange, test.measureIRange, test.clampImax, test.clampImin, test.forceControl));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_EQUAL(testPins, VI_FORCE_V, VI.GetForceType(testPins));
        VERBOSE_CHECK_CLOSE(testPins, vForceM1D, VI.GetForceV(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, fvRangeM1D, VI.GetForceVRange(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, iRangeM1D, VI.GetMeasureIRange(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, iMaxClampM1D, VI.GetClampImax(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, iMinClampM1D, VI.GetClampImin(testPins), 0.0);
        VERBOSE_CHECK_EQUAL(testPins, gateStateM1D, VI.GetGateState(testPins));
        VERBOSE_CHECK_EQUAL(testPins, connectPathM1D, VI.GetConnectPath(testPins));
        VERBOSE_CHECK_EQUAL(nonTestPins, VI_DISCONNECTED, VI.GetConnectPath(nonTestPins));
        VERBOSE_CHECK_EQUAL(testPins, connectModeM1D, VI.GetConnectMode(testPins));
        VERBOSE_CHECK_EQUAL(nonTestPins, VI_MODE_LOCAL, VI.GetConnectMode(nonTestPins));
        CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expectedFdacReg);
        CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, expectedFmodeReg);
        CHECK_REGISTER(testPins, CH_CDAC, CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, expectedCdacReg);
        VERBOSE(VI.Force(testPins, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
        VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(testPins));
      }
    }
  }

  // TODO: enable when ganging is working
  // subTestHeader("ForceV with force control and ganging");
  // {
  //   const PinML masterPin(pin1a);
  //   double forceI(HCVI_CURRENT_MAX);
  //   const bool disableCurrentSharingReg(0);
  //   const bool enableCurrentSharingReg(1); // masterChan = 1

  //   for (int gangMultiplier(2); gangMultiplier <= 4; ++gangMultiplier) {
  //     subTestHeader("test ForceV from ForceI in Gang");

  //     VERBOSE(VI.SetConfig(masterPin, VI_CONFIG_PULSED, HCVI_CURRENT_MAX * gangMultiplier, HCVI_VOLTAGE_MAX));
  //     VERBOSE(VI.SetClampsV(masterPin, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
  //     VERBOSE(VI.SetRailsV(masterPin, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
  //     VERBOSE(VI.SetMeasureIRange(masterPin, HCVI_CURRENT_MAX /* * gangMultiplier */));
  //     VERBOSE(VI.Force(masterPin, VI_FORCE_V, HCVI_RAILSV_HC_MAX / gangMultiplier, HCVI_RAILSV_HC_MAX / gangMultiplier, HCVI_CURRENT_MAX, HCVI_CURRENT_MIN));

  //     // ch3/4 resides in seg2
  //     constexpr int RLY_I_SHARE_CH3MSTR = LTXC::PHX_HCVI::SEG2::HCVI::RLY_I_SHARE_CH1MSTR;
  //     constexpr int RLY_I_SHARE_CH4MSTR = LTXC::PHX_HCVI::SEG2::HCVI::RLY_I_SHARE_CH2MSTR;
  //     constexpr int RLY_I_SHARE_CH3MSTR_OFFSET = LTXC::PHX_HCVI::SEG2::HCVI::RLY_I_SHARE_CH1MSTR_OFFSET;
  //     constexpr int RLY_I_SHARE_CH4MSTR_OFFSET = LTXC::PHX_HCVI::SEG2::HCVI::RLY_I_SHARE_CH2MSTR_OFFSET;
  //     if (gangMultiplier == 2) {
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
  //     } else if (gangMultiplier == 3) {
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, enableCurrentSharingReg);
  //     } else if (gangMultiplier == 4) {
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, enableCurrentSharingReg);
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH4MSTR, RLY_I_SHARE_CH4MSTR_OFFSET, enableCurrentSharingReg);
  //     }

  //     subTestHeader("test ForceI from ForceV in Gang");
  //     VERBOSE(VI.SetClampsV(masterPin, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
  //     VERBOSE(VI.ForceI(masterPin, HCVI_CURRENT_MAX /* * gangMultiplier */)); // TODO: enable if ganging is working
  //     if (gangMultiplier == 2) {
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, disableCurrentSharingReg);
  //     } else if (gangMultiplier == 3) {
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, disableCurrentSharingReg);
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, disableCurrentSharingReg);
  //     } else if (gangMultiplier == 4) {
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, disableCurrentSharingReg);
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, disableCurrentSharingReg);
  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH4MSTR, RLY_I_SHARE_CH4MSTR_OFFSET, disableCurrentSharingReg);
  //     }

  //     if (gangMultiplier == 2) {
  //       subTestHeader("test ForceI in Gang");
  //       VERBOSE(VI.SetConfig(masterPin, VI_CONFIG_PULSED, HCVI_CURRENT_MAX * gangMultiplier, HCVI_VOLTAGE_MAX));
  //       VERBOSE(VI.SetClampsV(masterPin, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
  //       // TODO: enable if ganging is working
  //       VERBOSE(VI.ForceI(masterPin, HCVI_CURRENT_MAX /* * gangMultiplier */ - 0.1)); // force different value to avoid redundant

  //       CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
  //     }

  //     // restore
  //     VERBOSE(VI.Force(masterPin, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
  //     VERBOSE(VI.Force(masterPin, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
  //     VERBOSE(VI.SetRailsV(masterPin, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  //     VERBOSE(VI.SetConfigIndependent(masterPin));
  //   }
  // }

  subTestHeader("Calibration data usage in FDAC calculation");
  {
    LTXC::Core::Instrument *instrSlot3(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(3));
    LTXC::Core::Instrument *instrSlot4(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(4));
    HCVICalData &calDataSlot3(HCVICalData::reference(instrSlot3->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
    HCVICalData &calDataSlot4(HCVICalData::reference(instrSlot4->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
    struct Nodes2DArray {
      LTXC::Core::InstrCal::DArray &dArray;
      int const index1;
      int const index2;
    } nodes2DArray[] = {
      // cal data darray,     FV range,      channel
      {calDataSlot3.dac.fv,   FV_RANGE_2P5V, 0},
      {calDataSlot3.dac.fv,   FV_RANGE_2P5V, 1},
      {calDataSlot3.dac.fv,   FV_RANGE_2P5V, 2},
      {calDataSlot3.dac.fv,   FV_RANGE_2P5V, 3},
      {calDataSlot3.dac.fv,   FV_RANGE_5V,   0},
      {calDataSlot3.dac.fv,   FV_RANGE_5V,   1},
      {calDataSlot3.dac.fv,   FV_RANGE_5V,   2},
      {calDataSlot3.dac.fv,   FV_RANGE_5V,   3},
      {calDataSlot3.dac.fv,   FV_RANGE_10V,  0},
      {calDataSlot3.dac.fv,   FV_RANGE_10V,  1},
      {calDataSlot3.dac.fv,   FV_RANGE_10V,  2},
      {calDataSlot3.dac.fv,   FV_RANGE_10V,  3},
      {calDataSlot3.dac.fv,   FV_RANGE_25V,  0},
      {calDataSlot3.dac.fv,   FV_RANGE_25V,  1},
      {calDataSlot3.dac.fv,   FV_RANGE_25V,  2},
      {calDataSlot3.dac.fv,   FV_RANGE_25V,  3},
      {calDataSlot3.dac.fv,   FV_RANGE_60V,  0},
      {calDataSlot3.dac.fv,   FV_RANGE_60V,  1},
      {calDataSlot3.dac.fv,   FV_RANGE_60V,  2},
      {calDataSlot3.dac.fv,   FV_RANGE_60V,  3},
      {calDataSlot4.dac.fv,   FV_RANGE_2P5V, 0},
      {calDataSlot4.dac.fv,   FV_RANGE_2P5V, 1},
      {calDataSlot4.dac.fv,   FV_RANGE_2P5V, 2},
      {calDataSlot4.dac.fv,   FV_RANGE_2P5V, 3},
      {calDataSlot4.dac.fv,   FV_RANGE_5V,   0},
      {calDataSlot4.dac.fv,   FV_RANGE_5V,   1},
      {calDataSlot4.dac.fv,   FV_RANGE_5V,   2},
      {calDataSlot4.dac.fv,   FV_RANGE_5V,   3},
      {calDataSlot4.dac.fv,   FV_RANGE_10V,  0},
      {calDataSlot4.dac.fv,   FV_RANGE_10V,  1},
      {calDataSlot4.dac.fv,   FV_RANGE_10V,  2},
      {calDataSlot4.dac.fv,   FV_RANGE_10V,  3},
      {calDataSlot4.dac.fv,   FV_RANGE_25V,  0},
      {calDataSlot4.dac.fv,   FV_RANGE_25V,  1},
      {calDataSlot4.dac.fv,   FV_RANGE_25V,  2},
      {calDataSlot4.dac.fv,   FV_RANGE_25V,  3},
      {calDataSlot4.dac.fv,   FV_RANGE_60V,  0},
      {calDataSlot4.dac.fv,   FV_RANGE_60V,  1},
      {calDataSlot4.dac.fv,   FV_RANGE_60V,  2},
      {calDataSlot4.dac.fv,   FV_RANGE_60V,  3},
    };
    int maxNdx(sizeof(nodes2DArray) / sizeof(Nodes2DArray));
    double gain(1.0);
    double offset(0.0);
    double step(0.01);
    for (int ndx = 0; ndx < maxNdx; ++ndx) {
      Nodes2DArray &node(nodes2DArray[ndx]);
      std::vector<double> coeffs1D;
      gain += step;
      offset += step;
      coeffs1D.push_back(offset);
      coeffs1D.push_back(gain);
      coeffs1D.push_back(0);
      coeffs1D.push_back(0);
      Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); // take ownership of existing array
      node.dArray.accessElement()[node.index1][node.index2].setDArray(coeffs); // Change testpoint to non-default values for fv
    }
    calDataSlot3.save();
    calDataSlot4.save();

    struct TestStructForceV {
      const char* id;
      const double forceValue;
      const double forceRange;
      const std::vector<unsigned> expectedFdacReg;
    };
    std::vector<TestStructForceV> const forceVtests {
      // id                     | forceValue        | fRange | CH_FDAC(slot3:channel 0/1/2/3, slot4:channel 0/1/2/3) |
      { "FV with 2.5V",           1.25,                2.5,    {0xbfa0, 0xc0c0, 0xc1e0, 0xc300, 0xd620, 0xd740, 0xd860, 0xd980} },
      { "FV with 5V",              2.5,                5.0,    {0xc1d8, 0xc2b5, 0xc391, 0xc46e, 0xd313, 0xd3f0, 0xd4cc, 0xd5a9} },
      { "FV with 10V",             5.0,               10.0,    {0xc385, 0xc441, 0xc4fc, 0xc5b7, 0xd226, 0xd2e1, 0xd39c, 0xd457} },
      { "FV with 25V",            12.5,               25.0,    {0xc746, 0xc7f3, 0xc8a0, 0xc94d, 0xd4c6, 0xd573, 0xd620, 0xd6cc} },
      { "FV with 60V",            30.0,               60.0,    {0xc97a, 0xca20, 0xcac5, 0xcb6a, 0xd665, 0xd70a, 0xd7b0, 0xd855} }
    };
    unsigned idx(0);
    for (auto test : forceVtests) {
      std::ostringstream stm;
      PinML testPins(pinsA);
      stm << "Subtest " << (++idx) << " of " << forceVtests.size() << ", " << test.id
          << ", pins: " << testPins
          << ", fv: " << test.forceValue
          << ", fvRange: " << test.forceRange;
      subTestHeader(stm.str(), 3);
      UnsignedM1D expectedFdacRegs(testPins.GetNumPins());
      int numSite(0), numPins(testPins.GetNumPins());
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr, ++numSite) {
        UnsignedS1DRef fdacRegs(expectedFdacRegs[siteItr.GetValue()]);
        for (int numPin(0); numPin < numPins; ++numPin) {
          fdacRegs[numPin] = test.expectedFdacReg[numPin + numSite * numPins];
        }
      }
      VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN));
      VERBOSE(VI.Force(testPins, VI_FORCE_V, test.forceValue, test.forceRange, 5.0, 5.0, -5.0, VI_FORCE_APPLY));
      CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expectedFdacRegs);
      VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
    }

    // restore the calibration data
    std::remove(calDataSlot3.getFilePath().c_str());
    std::remove(calDataSlot4.getFilePath().c_str());
    // force update of calibration data
    HCVICalData::reference(instrSlot3->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL, true); // // force update of calibration data
    HCVICalData::reference(instrSlot4->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL, true); // // force update of calibration data
  }

  subTestHeader("Force");
  {
    VERBOSE(VI.ForceI(pins, 1.0));
    VERBOSE(VI.ForceI(pin1a, 1.0));
    VERBOSE(VI.ForceI(pin1a, forceIM1D));
    VERBOSE(VI.ForceI(pins, 1.0, 1.0));
    VERBOSE(VI.ForceI(pins, forceIM1D, forceVRangeM1D));
  }
}

TEST(ForceV)
{
  PrintTestName(IsForceV);
  const PinML& pinsA(allViA);
  const PinML& pinsB(allViB);
  const PinML& pins(allVi);
  const PinML  pinAB(allViAB);

  const unsigned numPins(pins.GetNumPins());

  struct TestStructForceV {
    const char* id;
    const PinML testPin;
    double forceValue;
    double expForceRange;
    uint32_t expRegFdac; // CH_FDAC
    uint32_t expRegFmode; // CH_FMODE_F_RANGE
  };
  std::vector<TestStructForceV> const forceValueTests {
    // id                    | pins | forceValue | expForceRange | expRegFdac | expRegFmode |
    { "FV with 60V"       ,    pinsA,          60,          60,    0xFD00     ,     5       },
    { "FV with 25V"       ,    pinsB,          25,          25,    0xFD00     ,     4       },
    { "FV with 10V"       ,    pinAB,          10,          10,    0xF9E1     ,     3       },
    { "FV with 5V"        ,    pinsA,           5,           5,    0xFB13     ,     2       },
    { "FV with 2.5V"      ,    pinsB,         2.5,         2.5,    0xFD00     ,     1       },

    { "FV with -60V"      ,    pinAB,         -60,          60,    0x0300     ,     5       },
    { "FV with -25V"      ,    pinsA,         -25,          25,    0x0300     ,     4       },
    { "FV with -10V"      ,    pinsB,         -10,          10,    0x061F     ,     3       },
    { "FV with -5V"       ,    pinAB,          -5,           5,    0x04ED     ,     2       },
    { "FV with -2.5V"     ,    pinsA,        -2.5,         2.5,    0x0300     ,     1       },

    { "FV with 59V"       ,    pinsB,          59,          60,    0xFAEA     ,     5       },
    { "FV with 24V"       ,    pinAB,          24,          25,    0xF800     ,     4       },
    { "FV with 9V"        ,    pinsA,           9,          10,    0xEDB1     ,     3       },
    { "FV with 4V"        ,    pinsB,           4,           5,    0xE276     ,     2       },
    { "FV with 2.4V"      ,    pinAB,         2.4,         2.5,    0xF800     ,     1       },

    { "FV with -59V"      ,    pinsA,         -59,          60,    0x0516     ,     5       },
    { "FV with -24V"      ,    pinsB,         -24,          25,    0x0800     ,     4       },
    { "FV with -9V"       ,    pinAB,          -9,          10,    0x124F     ,     3       },
    { "FV with -4V"       ,    pinsA,          -4,           5,    0x1D8A     ,     2       },
    { "FV with -2.4V"     ,    pinsB,        -2.4,         2.5,    0x0800     ,     1       },
  };

  struct TestStructForceVWithRange {
    const char* id;
    const PinML testPin;
    double forceValue;
    double forceRange;
    double expForceRange;
    uint32_t expRegFdac; // CH_FDAC
    uint32_t expRegFmode; // CH_FMODE_F_RANGE
  };
  std::vector<TestStructForceVWithRange> const rangeTests {
    // id                                       | pins | forceValue | forceRange | expForceRange | expRegFdac | expRegFmode |
    { "01 FV with Vforce 25V, Vrange 60V"    ,    pinsA,          25,          60,         60,     0xB415     ,     5       },
    { "02 FV with Vforce -10V, Vrange 25V"   ,    pinsB,         -10,          25,         25,     0x4E00     ,     4       },
    { "03 FV with Vforce 5V, Vrange 10V"     ,    pinAB,           5,          10,         10,     0xBCF1     ,     3       },
    { "04 FV with Vforce -2.5V, Vrange 5V"   ,    pinsA,        -2.5,           5,          5,     0x4276     ,     2       },
    { "05 FV with Vforce 2.5V, Vrange 2.5V"  ,    pinsB,         2.5,         2.5,        2.5,     0xFD00     ,     1       },

    { "06 FV with Vforce -24V, Vrange 59V"   ,    pinAB,         -24,          59,         60,     0x4E00     ,     5       },
    { "07 FV with Vforce -9V, Vrange -24V"   ,    pinsA,          -9,         -24,         25,     0x5300     ,     4       },
    { "08 FV with Vforce -4V, Vrange 9V"     ,    pinsB,          -4,           9,         10,     0x4F40     ,     3       },
    { "09 FV with Vforce -2.4V, Vrange -4V"  ,    pinAB,        -2.4,          -4,          5,     0x44ED     ,     2       },
    { "10 FV with Vforce -0.5V, Vrange 2.4V" ,    pinsA,        -0.5,        -2.4,        2.5,     0x6700     ,     1       },
  };

#if USE_AUTO_RAILS
  {
    VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE(VI.EnableAutomaticRails(pins));
  }
#endif

  subTestHeader("VI.ForceV(Pins, Vforce) Scalar Test");
  {
    unsigned idx(0);
    std::ostringstream ss;
    for (const auto &test : forceValueTests) {
      const PinML testPins(test.testPin);

      ss.str("");
      ss.clear();
      ss << "Subtest " << (++idx) << " of " << forceValueTests.size() << ", VI.ForceV(Pins, Vforce) Scalar Test." << " " << test.id << ", pin: " << testPins << ", Vforce: " << test.forceValue;
      subTestHeader(ss.str(), 3);

#if !USE_AUTO_RAILS
      if (test.forceValue >= 0) {
        VERBOSE(VI.SetRailsV(testPins, test.forceValue, -1.0));
      }
      else {
        VERBOSE(VI.SetRailsV(testPins, 1.0, test.forceValue));
      }
      VERBOSE(VI.Force(pins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_VOLTAGE_MAX, 1.0, -1.0, UTL_VOID));
#else
      VERBOSE(VI.ForceI(pins, 0));
#endif
      VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType(pins));

      VERBOSE(VI.ForceV(testPins, test.forceValue));
      VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
      VERBOSE_CHECK_CLOSE(pins, test.forceValue, VI.GetForceV(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, test.expForceRange, VI.GetForceVRange(pins), 0.0);
      CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expRegFdac);
      CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, test.expRegFmode);
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
  }

  subTestHeader("VI.ForceV(Pins, Vforce) Non-Scalar Test");
  {
    const int numTests(forceValueTests.size());
    bool isPortA(true);
    int idxTest(0);
    std::ostringstream ss;
    while ((idxTest / numTests) == 0) {
      ss.str("");
      ss.clear();
      ss << "Subtest VI.ForceV(Pins, Vforce) Non-Scalar";
      subTestHeader(ss.str(), 3);

      const PinML testPins(isPortA ? pinsA : pinsB);
      isPortA = !isPortA; // toggle between port A and B
      const int numPins(testPins.GetNumPins());
#if !USE_AUTO_RAILS
      FloatM1D railVmaxM1D(numPins);
      FloatM1D railVminM1D(numPins);
#endif
      FloatM1D forceValueM1D(numPins);
      FloatM1D expForceRangeM1D(numPins);
      UnsignedM1D expRegFdacM1D(numPins);
      UnsignedM1D expRegFmodeM1D(numPins);
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPins; ++idxPin) {
          const auto &test = forceValueTests[idxTest % numTests]; // loop through test case repeatedly in sequence
          ss.str("");
          ss.clear();
          ss << "  " << test.id << ", forceValue: " << test.forceValue;
          subTestHeader(ss.str(), 3);
#if !USE_AUTO_RAILS
          if (test.forceValue >= 0) {
            railVmaxM1D[site][idxPin] = test.forceValue;
            railVminM1D[site][idxPin] = -1.0;
          }
          else {
            railVmaxM1D[site][idxPin] = 1.0;
            railVminM1D[site][idxPin] = test.forceValue;
          }
#endif
          forceValueM1D   [site][idxPin] = test.forceValue;
          expForceRangeM1D[site][idxPin] = test.expForceRange;
          expRegFdacM1D   [site][idxPin] = test.expRegFdac;
          expRegFmodeM1D  [site][idxPin] = test.expRegFmode;
          ++idxTest;
        }
      }
#if !USE_AUTO_RAILS
      VERBOSE(VI.SetRailsV(testPins, railVmaxM1D, railVminM1D));
#endif
      VERBOSE(VI.Force(pins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_VOLTAGE_MAX, 1.0, -1.0, UTL_VOID));
      VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType(pins));

      VERBOSE(VI.ForceV(testPins, forceValueM1D));
      VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
      VERBOSE_CHECK_CLOSE(pinsA, forceValueM1D, VI.GetForceV(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceValueM1D, VI.GetForceV(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, expForceRangeM1D, VI.GetForceVRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, expForceRangeM1D, VI.GetForceVRange(pinsB), 0.0);
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, expRegFmodeM1D);
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
  }

  subTestHeader("VI.ForceV(Pins, Vforce) Site Loop Test");
  {
    unsigned idx(0);
    Sites savedSites(ActiveSites);
    unsigned const numTests(savedSites.GetNumSites() * forceValueTests.size());
    const int numPins(pinsA.GetNumPins());
#if !USE_AUTO_RAILS
    FloatM1D railVmaxM1D(numPins, HCVI_RAILSV_BAL_MAX);
    FloatM1D railVminM1D(numPins, HCVI_RAILSV_BAL_MIN);
#endif
    FloatM1D forceValueM1D(numPins, HCVI_FV_DEF);
    FloatM1D expForceRangeM1D(numPins, HCVI_FVRANGE_DEF);
    UnsignedM1D expRegFdacM1D(numPins, 0x8000); // default vforce=0
    UnsignedM1D expRegFmodeM1D(numPins, HCVI_FVRANGE_DEF_REG); // default vrange=2.5V
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);
      for (const auto &test : forceValueTests) {
        std::ostringstream stm;
        const PinML &testPins(test.testPin);
        stm << "Subtest " << (++idx) << " of " << numTests << ", " << test.id
            << ", site: " << site
            << ", testPins: " << test.testPin
            << ", pins: " << testPins
            << ", forceValue: " << test.forceValue;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
#if !USE_AUTO_RAILS
        if (test.forceValue >= 0) {
          railVmaxM1D[site] = test.forceValue;
          railVminM1D[site] = -1.0;
        }
        else {
          railVmaxM1D[site] = 1.0;
          railVminM1D[site] = test.forceValue;
        }
        VERBOSE(VI.SetRailsV(testPins, railVmaxM1D, railVminM1D));
#endif
        forceValueM1D   [site] = test.forceValue;
        expForceRangeM1D[site] = test.expForceRange;
        expRegFdacM1D   [site] = test.expRegFdac;
        expRegFmodeM1D  [site] = test.expRegFmode;
        VERBOSE(VI.ForceV(testPins, test.forceValue));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_EQUAL(testPins, VI_FORCE_V, VI.GetForceType(testPins));
        VERBOSE_CHECK_CLOSE(testPins, forceValueM1D, VI.GetForceV(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, expForceRangeM1D, VI.GetForceVRange(testPins), 0.0);
        CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
        CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, expRegFmodeM1D);
      }
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
  }

  subTestHeader("VI.ForceV(Pins, Vforce, Vrange) Scalar Test");
  {
    unsigned idx(0);
    bool isPortA(true);
    std::ostringstream ss;
    for (const auto &test : rangeTests) {
      const PinML testPins(test.testPin);
      isPortA = !isPortA; // toggle between port A and B

      ss.str("");
      ss.clear();
      ss << "Subtest " << (++idx) << " of " << rangeTests.size() << ", VI.ForceV(Pins, Vforce, Vrange) Scalar Test." << " " << test.id << ", pin: " << testPins << ", Vforce: " << test.forceValue << ", Vrange: " << test.forceRange;
      subTestHeader(ss.str(), 3);

#if !USE_AUTO_RAILS
      if (test.forceValue > 0) {
        VERBOSE(VI.SetRailsV(testPins, test.forceValue, -1.0));
      }
      else {
        VERBOSE(VI.SetRailsV(testPins, 1.0, test.forceValue));
      }
#endif

      VERBOSE(VI.ForceV(testPins, test.forceValue, test.forceRange));
      VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
      VERBOSE_CHECK_CLOSE(pins, test.forceValue, VI.GetForceV(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, test.expForceRange, VI.GetForceVRange(pins), 0.0);
      CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expRegFdac);
      CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, test.expRegFmode);
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
  }

  subTestHeader("VI.ForceV(Pins, Vforce, Vrange) Non-Scalar Test");
  {
    const int numTests(rangeTests.size());
    bool isPortA(true);
    int idxTest(0);
    std::ostringstream ss;
    while ((idxTest / numTests) == 0) {
      ss.str("");
      ss.clear();
      ss << "Subtest VI.ForceV(Pins, Vforce, Vrange) Non-Scalar";
      subTestHeader(ss.str(), 3);

      const PinML testPins(isPortA ? pinsA : pinsB);
      isPortA = !isPortA; // toggle between port A and B
      const int numPins(testPins.GetNumPins());
#if !USE_AUTO_RAILS
      FloatM1D railVmaxM1D(numPins);
      FloatM1D railVminM1D(numPins);
#endif
      FloatM1D forceValueM1D(numPins);
      FloatM1D forceRangeM1D(numPins);
      FloatM1D expForceRangeM1D(numPins);
      UnsignedM1D expRegFdacM1D(numPins);
      UnsignedM1D expRegFmodeM1D(numPins);
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPins; ++idxPin) {
          const auto &test = rangeTests[idxTest % numTests]; // loop through test case repeatedly in sequence
          ss.str("");
          ss.clear();
          ss << "  " << test.id << ", Vforce: " << test.forceValue << ", Vrange: " << test.forceRange;
          subTestHeader(ss.str(), 3);
#if !USE_AUTO_RAILS
          if (test.forceValue >= 0) {
            railVmaxM1D[site][idxPin] = test.forceValue;
            railVminM1D[site][idxPin] = -1.0;
          }
          else {
            railVmaxM1D[site][idxPin] = 1.0;
            railVminM1D[site][idxPin] = test.forceValue;
          }
#endif
          forceValueM1D[site][idxPin] = test.forceValue;
          forceRangeM1D[site][idxPin] = test.forceRange;
          expForceRangeM1D[site][idxPin] = test.expForceRange;
          expRegFdacM1D[site][idxPin] = test.expRegFdac;
          expRegFmodeM1D[site][idxPin] = test.expRegFmode;
          ++idxTest;
        }
      }
#if !USE_AUTO_RAILS
      VERBOSE(VI.SetRailsV(testPins, railVmaxM1D, railVminM1D));
#endif

      VERBOSE(VI.ForceV(testPins, forceValueM1D, forceRangeM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_V, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_V, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, forceValueM1D, VI.GetForceV(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceValueM1D, VI.GetForceV(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, expForceRangeM1D, VI.GetForceVRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, expForceRangeM1D, VI.GetForceVRange(pinsB), 0.0);
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, expRegFmodeM1D);
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
  }

  subTestHeader("VI.ForceV(Pins, Vforce, Vrange) Site Loop Test");
  {
    unsigned idx(0);
    Sites savedSites(ActiveSites);
    unsigned const numTests(savedSites.GetNumSites() * rangeTests.size());
    const int numPins(pinsA.GetNumPins());
#if !USE_AUTO_RAILS
    FloatM1D railVmaxM1D(numPins, HCVI_RAILSV_BAL_MAX);
    FloatM1D railVminM1D(numPins, HCVI_RAILSV_BAL_MIN);
#endif
    FloatM1D forceValueM1D(numPins, 0.0);
    FloatM1D expForceRangeM1D(numPins, HCVI_FVRANGE_DEF);
    UnsignedM1D expRegFdacM1D(numPins, 0x8000); // default vforce=0
    UnsignedM1D expRegFmodeM1D(numPins, HCVI_FVRANGE_DEF_REG); // default vrange=2.5V
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);
      for (const auto &test : rangeTests) {
        std::ostringstream stm;
        const PinML &testPins(test.testPin);
        const int numPins(testPins.GetNumPins());
        stm << "Subtest " << (++idx) << " of " << numTests << ", " << test.id
            << ", site: " << site
            << ", testPins: " << test.testPin
            << ", pins: " << testPins
            << ", forceValue: " << test.forceValue
            << ", forceRange: " << test.forceRange;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
#if !USE_AUTO_RAILS
        if (test.forceValue >= 0) {
          railVmaxM1D[site] = test.forceValue;
          railVminM1D[site] = -1.0;
        }
        else {
          railVmaxM1D[site] = 1.0;
          railVminM1D[site] = test.forceValue;
        }
        VERBOSE(VI.SetRailsV(testPins, railVmaxM1D, railVminM1D));
#endif
        forceValueM1D[site] = test.forceValue;
        expForceRangeM1D[site] = test.expForceRange;
        expRegFdacM1D[site] = test.expRegFdac;
        expRegFmodeM1D[site] = test.expRegFmode;

        VERBOSE(VI.ForceV(testPins, test.forceValue, test.forceRange));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_EQUAL(testPins, VI_FORCE_V, VI.GetForceType(testPins));
        VERBOSE_CHECK_CLOSE(testPins, forceValueM1D, VI.GetForceV(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, expForceRangeM1D, VI.GetForceVRange(testPins), 0.0);
        CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
        CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, expRegFmodeM1D);
      }
    }
    // restore to defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
  }

  // restore rails to default
  VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  VERBOSE(VI.EnableAutomaticRails(pins));
}

TEST(ForceI)
{
  PrintTestName(IsForceI);
  const PinM pin1a("pin1a");
  const PinML pins("pin1a+pin2a+pin3a+pin4a");
  const PinML &pinsA(allViA);
  const PinML &pinsB(allViB);

  const unsigned numPins(pins.GetNumPins());

  struct TestStructForceI {
    const char* id;
    bool isPortA;
    double forceValue;
    double forceRange;
    uint32_t expRegFdac;
    uint32_t expRegFmode;
  };
  std::vector<TestStructForceI> const valueTests {
    // id                 | isPortA | forceValue | forceRange | expRegFdac | expRegFmode |
    { "FI with 0A"        ,     true,         0.0,      5.0e-6, 0x8000     , 0           },
    { "FI with 5.0e-6A"   ,    false,      5.0e-6,      5.0e-6, 0xF1AB     , 0           },
    { "FI with 50.0e-6A"  ,     true,     50.0e-6,     50.0e-6, 0xF1A8     , 1           },
    { "FI with 500.0e-6A" ,    false,    500.0e-6,    500.0e-6, 0xF18B     , 2           },
    { "FI with 5.0e-3A"   ,     true,      5.0e-3,      5.0e-3, 0xF06E     , 3           },
    { "FI with 50.0e-3A"  ,    false,     50.0e-3,     50.0e-3, 0xF085     , 4           },
    { "FI with 500.0e-3A" ,     true,    500.0e-3,    500.0e-3, 0xF06B     , 5           },
    { "FI with 5A"        ,    false,         5.0,         5.0, 0xF06B     , 6           },
    { "FI with 30A"       ,     true,        30.0,        30.0, 0xF06B     , 7           },
    { "FI with -5.0e-6A"  ,    false,     -5.0e-6,      5.0e-6, 0x0E55     , 0           },
    { "FI with -50.0e-6A" ,     true,    -50.0e-6,     50.0e-6, 0x0E58     , 1           },
    { "FI with -500.0e-6A",    false,   -500.0e-6,    500.0e-6, 0x0E75     , 2           },
    { "FI with -5.0e-3A"  ,     true,     -5.0e-3,      5.0e-3, 0x0F92     , 3           },
    { "FI with -50.0e-3A" ,    false,    -50.0e-3,     50.0e-3, 0x0F7B     , 4           },
    { "FI with -500.0e-3A",     true,   -500.0e-3,    500.0e-3, 0x0F95     , 5           },
    { "FI with -5A"       ,    false,        -5.0,         5.0, 0x0F95     , 6           },
    { "FI with -30A"      ,     true,       -30.0,        30.0, 0x0F95     , 7           },
  };

  struct TestStructForceIWithRange {
    const char* id;
    bool isPortA;
    double forceValue;
    double forceRange;
    double expIRange;
    uint32_t expRegFdac;
    uint32_t expRegFmode;
  };
  std::vector<TestStructForceIWithRange> const rangeTests {
    // id                                 | isPortA | forceValue | forceRange | expIRange | expRegFdac | expRegFmode |
    { "01 FI with 0A, Range 5.0e-6A"         ,    false,         0.0,      5.0e-6,     5.0e-6, 0x8000     , 0           },
    { "02 FI with 0A, Range 50.0e-6A"        ,     true,         0.0,     50.0e-6,     5.0e-6, 0x8000     , 1           },
    { "03 FI with 0A, Range 500.0e-6A"       ,    false,         0.0,    500.0e-6,     5.0e-6, 0x8000     , 2           },
    { "04 FI with 0A, Range 5.0e-3A"         ,     true,         0.0,      5.0e-3,     5.0e-6, 0x8000     , 3           },
    { "05 FI with 0A, Range 50.0e-3A"        ,    false,         0.0,     50.0e-3,     5.0e-6, 0x8000     , 4           },
    { "06 FI with 0A, Range 500.0e-3A"       ,     true,         0.0,    500.0e-3,     5.0e-6, 0x8000     , 5           },
    { "07 FI with 0A, Range 5A"              ,    false,         0.0,         5.0,     5.0e-6, 0x8000     , 6           },
    { "08 FI with 0A, Range 30A"             ,     true,         0.0,        30.0,     5.0e-6, 0x8000     , 7           },
    { "09 FI with 5.0e-6A, Range 5.0e-6A"    ,    false,      5.0e-6,      5.0e-6,     5.0e-6, 0xF1AB     , 0           },
    { "10 FI with 5.0e-6A, Range 50.0e-6A"   ,     true,      5.0e-6,     50.0e-6,     5.0e-6, 0x8B5E     , 1           },
    { "11 FI with 5.0e-6A, Range 500.0e-6A"  ,    false,      5.0e-6,    500.0e-6,     5.0e-6, 0x8123     , 2           },
    { "12 FI with 5.0e-6A, Range 5.0e-3A"    ,     true,      5.0e-6,      5.0e-3,     5.0e-6, 0x801D     , 3           },
    { "13 FI with 5.0e-6A, Range 50.0e-3A"   ,    false,      5.0e-6,     50.0e-3,     5.0e-6, 0x8003     , 4           },
    { "14 FI with 5.0e-6A, Range 500.0e-3A"  ,     true,      5.0e-6,    500.0e-3,     5.0e-6, 0x8000     , 5           },
    { "15 FI with 5.0e-6A, Range 5A"         ,    false,      5.0e-6,         5.0,     5.0e-6, 0x8000     , 6           },
    { "16 FI with 5.0e-6A, Range 30A"        ,     true,      5.0e-6,        30.0,     5.0e-6, 0x8000     , 7           },
    { "17 FI with 50.0e-6A, Range 50.0e-6A"  ,    false,     50.0e-6,     50.0e-6,    50.0e-6, 0xF1A8     , 1           },
    { "18 FI with 50.0e-6A, Range 500.0e-6A" ,     true,     50.0e-6,    500.0e-6,    50.0e-6, 0x8B5B     , 2           },
    { "19 FI with 50.0e-6A, Range 5.0e-3A"   ,    false,     50.0e-6,      5.0e-3,    50.0e-6, 0x8120     , 3           },
    { "20 FI with 50.0e-6A, Range 50.0e-3A"  ,     true,     50.0e-6,     50.0e-3,    50.0e-6, 0x801D     , 4           },
    { "21 FI with 50.0e-6A, Range 500.0e-3A" ,    false,     50.0e-6,    500.0e-3,    50.0e-6, 0x8003     , 5           },
    { "22 FI with 50.0e-6A, Range 5A"        ,     true,     50.0e-6,         5.0,    50.0e-6, 0x8000     , 6           },
    { "23 FI with 50.0e-6A, Range 30A"       ,    false,     50.0e-6,        30.0,    50.0e-6, 0x8000     , 7           },
    { "24 FI with 500.0e-6A, Range 500.0e-6A",     true,    500.0e-6,    500.0e-6,   500.0e-6, 0xF18B     , 2           },
    { "25 FI with 500.0e-6A, Range 5.0e-3A"  ,    false,    500.0e-6,      5.0e-3,   500.0e-6, 0x8B3E     , 3           },
    { "26 FI with 500.0e-6A, Range 50.0e-3A" ,     true,    500.0e-6,     50.0e-3,   500.0e-6, 0x8120     , 4           },
    { "27 FI with 500.0e-6A, Range 500.0e-3A",    false,    500.0e-6,    500.0e-3,   500.0e-6, 0x801D     , 5           },
    { "28 FI with 500.0e-6A, Range 5A"       ,     true,    500.0e-6,         5.0,   500.0e-6, 0x8003     , 6           },
    { "29 FI with 500.0e-6A, Range 30A"      ,    false,    500.0e-6,        30.0,   500.0e-6, 0x8000     , 7           },
    { "30 FI with 5.0e-3A, Range 5.0e-3A"    ,     true,      5.0e-3,      5.0e-3,     5.0e-3, 0xF06E     , 3           },
    { "31 FI with 5.0e-3A, Range 50.0e-3A"   ,    false,      5.0e-3,     50.0e-3,     5.0e-3, 0x8B41     , 4           },
    { "32 FI with 5.0e-3A, Range 500.0e-3A"  ,     true,      5.0e-3,    500.0e-3,     5.0e-3, 0x8120     , 5           },
    { "33 FI with 5.0e-3A, Range 5A"         ,    false,      5.0e-3,         5.0,     5.0e-3, 0x801D     , 6           },
    { "34 FI with 5.0e-3A, Range 30A"        ,     true,      5.0e-3,        30.0,     5.0e-3, 0x8005     , 7           },
    { "35 FI with 50.0e-3A, Range 50.0e-3A"  ,    false,     50.0e-3,     50.0e-3,    50.0e-3, 0xF085     , 4           },
    { "36 FI with 50.0e-3A, Range 500.0e-3A" ,     true,     50.0e-3,    500.0e-3,    50.0e-3, 0x8B3E     , 5           },
    { "37 FI with 50.0e-3A, Range 5A"        ,    false,     50.0e-3,         5.0,    50.0e-3, 0x8120     , 6           },
    { "38 FI with 50.0e-3A, Range 30A"       ,     true,     50.0e-3,        30.0,    50.0e-3, 0x8030     , 7           },
    { "39 FI with 500.0e-3A, Range 500.0e-3A",    false,    500.0e-3,    500.0e-3,   500.0e-3, 0xF06B     , 5           },
    { "40 FI with 500.0e-3A, Range 5A"       ,     true,    500.0e-3,         5.0,   500.0e-3, 0x8B3E     , 6           },
    { "41 FI with 500.0e-3A, Range 30A"      ,    false,    500.0e-3,        30.0,   500.0e-3, 0x81E0     , 7           },
    { "42 FI with 5A, Range 5A"              ,     true,         5.0,         5.0,        5.0, 0xF06B     , 6           },
    { "43 FI with 5A, Range 30A"             ,    false,         5.0,        30.0,        5.0, 0x92BD     , 7           },
    { "44 FI with 30A, Range 30A"            ,     true,        30.0,        30.0,       30.0, 0xF06B     , 7           },
  };

  // reset rails man/min to defaults from 0.
  VERBOSE(VI.SetRailsV(pinsA, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));

  subTestHeader("VI.ForceI(Pins, Iforce) Scalar Test");
  {
    unsigned idx(0);
    bool isPortA(true);
    std::ostringstream ss;

    VERBOSE(VI.Disconnect(allVi));
    for (const auto &test : valueTests) {
      const bool isHCMode(std::fabs(test.forceValue) > 5.0);
      const PinML testPins(isHCMode ? allViAB : (isPortA ? pinsA : pinsB));
      isPortA = !isPortA; // toggle between port A and B

      ss.str("");
      ss.clear();
      ss << "Subtest " << (++idx) << " of " << valueTests.size() << ", VI.ForceI(Pins, Iforce) Scalar Test." << " " << test.id << ", pin: " << testPins << ", ForceValue: " << test.forceValue;
      subTestHeader(ss.str(), 3);

      if (isHCMode) { // set 30A Rails mode
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
        VERBOSE(VI.SetClampsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
      }
      VERBOSE(VI.ForceI(testPins, test.forceValue));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_I, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_I, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, test.forceValue, VI.GetForceI(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceValue, VI.GetForceI(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.forceRange, VI.GetForceIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceRange, VI.GetForceIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.forceRange, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceRange, VI.GetMeasureIRange(pinsB), 0.0);
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expRegFdac);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, test.expRegFmode);
      // restore to defaults
      if (isHCMode) { // restore to default rails mode
        VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_IRANGE_DEF, VI_FORCE_REMOVE));
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      }
      else {
        VERBOSE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
      }
    }
  }

  subTestHeader("VI.ForceI(Pins, Iforce) Non-Scalar Test");
  {
    const int numTests(valueTests.size());
    bool isPortA(true);
    int idxTest(0);
    std::ostringstream ss;
    while ((idxTest / numTests) == 0) {
      ss.str("");
      ss.clear();
      ss << "Subtest VI.ForceI(Pins, Iforce) Non-Scalar";
      subTestHeader(ss.str(), 3);

      const PinML testPins(isPortA ? pinsA : pinsB);
      isPortA = !isPortA; // toggle between port A and B
      const int numPins(testPins.GetNumPins());
      FloatM1D forceValueM1D(numPins);
      FloatM1D forceRangeM1D(numPins);
      UnsignedM1D expRegFdacM1D(numPins);
      UnsignedM1D expRegFmodeM1D(numPins);
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPins;) {
          const auto &test = valueTests[idxTest % numTests]; // loop through test case repeatedly in sequence
          if (std::fabs(test.forceValue) > 5.0) { // skip 30A mode cases to simplify complexity of non-scalar test
            ++idxTest;
            continue;
          }

          ss.str("");
          ss.clear();
          ss << "  " << test.id << ", forceValue: " << test.forceValue;
          subTestHeader(ss.str(), 3);

          forceValueM1D [site][idxPin] = test.forceValue;
          forceRangeM1D [site][idxPin] = test.forceRange;
          expRegFdacM1D [site][idxPin] = test.expRegFdac;
          expRegFmodeM1D[site][idxPin] = test.expRegFmode;
          ++idxTest;
          ++idxPin;
        }
      }

      VERBOSE(VI.ForceI(testPins, forceValueM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_I, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_I, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, forceValueM1D, VI.GetForceI(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceValueM1D, VI.GetForceI(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, forceRangeM1D, VI.GetForceIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceRangeM1D, VI.GetForceIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, forceRangeM1D, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceRangeM1D, VI.GetMeasureIRange(pinsB), 0.0);
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expRegFmodeM1D);
      // restore to defaults
      VERBOSE(VI.Force(testPins, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
    }
  }

  subTestHeader("VI.ForceI(Pins, Iforce) Site Loop Test");
  {
    unsigned idx(0);
    Sites savedSites(ActiveSites);
    unsigned const numTests(savedSites.GetNumSites() * valueTests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);
      for (const auto &test : valueTests) {
        if (std::fabs(test.forceValue) > 5.0) { // skip 30A mode cases to simplify complexity of site loop test
          continue;
        }

        std::ostringstream stm;
        const PinML &testPins(test.isPortA ? pinsA : pinsB);
        stm << "Subtest " << (++idx) << " of " << numTests << ", " << test.id
            << ", site: " << site
            << ", isPortA: " << test.isPortA
            << ", pins: " << testPins
            << ", forceValue: " << test.forceValue;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        FloatM1D forceValueM1D(testPins.GetNumPins(), 0.0);
        FloatM1D forceRangeM1D(testPins.GetNumPins(), HCVI_IRANGE_DEF);
        UnsignedM1D expRegFdacM1D(testPins.GetNumPins(), 0x8000); // default fi=0
        UnsignedM1D expRegFmodeM1D(testPins.GetNumPins(), HCVI_IRANGE_DEF_REG); // default iRange=5mA
        forceValueM1D[site] = test.forceValue;
        forceRangeM1D[site] = test.forceRange;
        expRegFdacM1D[site] = test.expRegFdac;
        expRegFmodeM1D[site] = test.expRegFmode;
        VERBOSE(VI.ForceI(testPins, test.forceValue));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_EQUAL(testPins, VI_FORCE_I, VI.GetForceType(testPins));
        VERBOSE_CHECK_CLOSE(testPins, forceValueM1D, VI.GetForceI(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, forceRangeM1D, VI.GetForceIRange(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, forceRangeM1D, VI.GetMeasureIRange(testPins), 0.0);
        CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
        CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expRegFmodeM1D);
        VERBOSE(VI.Force(testPins, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
      }
    }
  }

  subTestHeader("VI.ForceI(Pins, Iforce, Irange) Scalar Test");
  {
    unsigned idx(0);
    bool isPortA(true);
    std::ostringstream ss;
    for (const auto &test : rangeTests) {
      const bool isHCMode(std::fabs(test.forceRange) > 5.0);
      const PinML testPins(isHCMode ? allViAB : (isPortA ? pinsA : pinsB));
      isPortA = !isPortA; // toggle between port A and B

      ss.str("");
      ss.clear();
      ss << "Subtest " << (++idx) << " of " << rangeTests.size() << ", VI.ForceI(Pins, Iforce, Irange) Scalar Test." << " " << test.id << ", pin: " << testPins << ", ForceValue: " << test.forceValue << ", ForceRange: " << test.forceRange;
      subTestHeader(ss.str(), 3);

      if (isHCMode) { // set 30A Rails mode
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
        VERBOSE(VI.SetClampsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
      }
      VERBOSE(VI.ForceI(testPins, test.forceValue, test.forceRange));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_I, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_I, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, test.forceValue, VI.GetForceI(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceValue, VI.GetForceI(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.forceRange, VI.GetForceIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceRange, VI.GetForceIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, test.forceRange, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, test.forceRange, VI.GetMeasureIRange(pinsB), 0.0);
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, test.expRegFdac);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, test.expRegFmode);
      // restore to defaults
      if (isHCMode) { // restore to default rails mode
        VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_IRANGE_DEF, VI_FORCE_REMOVE));
        VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      }
      else {
        VERBOSE(VI.Force(testPins, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
      }
    }
  }

  subTestHeader("VI.ForceI(Pins, Iforce, Irange) Non-Scalar Test");
  {
    const int numTests(rangeTests.size());
    bool isPortA(true);
    int idxTest(0);
    std::ostringstream ss;
    while ((idxTest / numTests) == 0) {
      ss.str("");
      ss.clear();
      ss << "Subtest VI.ForceI(Pins, Iforce, Irange) Non-Scalar";
      subTestHeader(ss.str(), 3);

      const PinML testPins(isPortA ? pinsA : pinsB);
      isPortA = !isPortA; // toggle between port A and B
      const int numPins(testPins.GetNumPins());
      FloatM1D forceValueM1D(numPins);
      FloatM1D forceRangeM1D(numPins);
      UnsignedM1D expRegFdacM1D(numPins);
      UnsignedM1D expRegFmodeM1D(numPins);
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int idxPin(0); idxPin < numPins;) {
          const auto &test = rangeTests[idxTest % numTests]; // loop through test case repeatedly in sequence
          if (std::fabs(test.forceRange) > 5.0) { // skip 30A mode cases to simplify complexity of non-scalar test
           ++idxTest;
            continue;
          }
          ss.str("");
          ss.clear();
          ss << "  " << test.id << ", forceValue: " << test.forceValue << ", forceRange: " << test.forceRange;
          subTestHeader(ss.str(), 3);

          forceValueM1D[site][idxPin] = test.forceValue;
          forceRangeM1D[site][idxPin] = test.forceRange;
          expRegFdacM1D[site][idxPin] = test.expRegFdac;
          expRegFmodeM1D[site][idxPin] = test.expRegFmode;
          ++idxTest;
          ++idxPin;
        }
      }

      VERBOSE(VI.ForceI(testPins, forceValueM1D, forceRangeM1D));
      VERBOSE_CHECK_EQUAL(pinsA, VI_FORCE_I, VI.GetForceType(pinsA));
      VERBOSE_CHECK_EQUAL(pinsB, VI_FORCE_I, VI.GetForceType(pinsB));
      VERBOSE_CHECK_CLOSE(pinsA, forceValueM1D, VI.GetForceI(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceValueM1D, VI.GetForceI(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, forceRangeM1D, VI.GetForceIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceRangeM1D, VI.GetForceIRange(pinsB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, forceRangeM1D, VI.GetMeasureIRange(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsB, forceRangeM1D, VI.GetMeasureIRange(pinsB), 0.0);
      CHECK_REGISTER(pinsA, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
      CHECK_REGISTER(pinsA, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expRegFmodeM1D);
      // restore to defaults
      VERBOSE(VI.Force(testPins, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
    }
  }

  subTestHeader("VI.ForceI(Pins, Iforce, Irange) Site Loop Test");
  {
    unsigned idx(0);
    Sites savedSites(ActiveSites);
    unsigned const numTests(savedSites.GetNumSites() * rangeTests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);
      for (const auto &test : rangeTests) {
        if (std::fabs(test.forceRange) > 5.0) { // skip 30A mode cases to simplify complexity of site loop test
          continue;
        }
        std::ostringstream stm;
        const PinML &testPins(test.isPortA ? pinsA : pinsB);
        stm << "Subtest " << (++idx) << " of " << numTests << ", " << test.id
            << ", site: " << site
            << ", isPortA: " << test.isPortA
            << ", pins: " << testPins
            << ", forceValue: " << test.forceValue
            << ", forceRange: " << test.forceRange;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        FloatM1D forceValueM1D(testPins.GetNumPins(), 0.0);
        FloatM1D forceRangeM1D(testPins.GetNumPins(), HCVI_IRANGE_DEF);
        UnsignedM1D expRegFdacM1D(testPins.GetNumPins(), 0x8000); // default fi=0
        UnsignedM1D expRegFmodeM1D(testPins.GetNumPins(), HCVI_IRANGE_DEF_REG); // default iRange=5mA
        forceValueM1D[site] = test.forceValue;
        forceRangeM1D[site] = test.forceRange;
        expRegFdacM1D[site] = test.expRegFdac;
        expRegFmodeM1D[site] = test.expRegFmode;

        VERBOSE(VI.ForceI(testPins, test.forceValue, test.forceRange));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_EQUAL(testPins, VI_FORCE_I, VI.GetForceType(testPins));
        VERBOSE_CHECK_CLOSE(testPins, forceValueM1D, VI.GetForceI(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, forceRangeM1D, VI.GetForceIRange(testPins), 0.0);
        VERBOSE_CHECK_CLOSE(testPins, forceRangeM1D, VI.GetMeasureIRange(testPins), 0.0);
        CHECK_REGISTER(testPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, expRegFdacM1D);
        CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expRegFmodeM1D);
        VERBOSE(VI.Force(testPins, VI_FORCE_I, 0.0, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
      }
    }
  }
}

//------------------------------------------------------------------------------
// Test VClamps API's
//------------------------------------------------------------------------------
TEST(VClamps)
{
  PrintTestName(IsVClamps);

  std::ostringstream stm;
  const     uint32_t regMinHwClampV(0xCD); // Expected hardcoded reg values for 0.5
  constexpr double   force0I(0.0);
  constexpr double   force0V(0.0);
  constexpr double   setClampV0(0.0);
  const     double   lsb60V = 77.115176 / CH_CDAC_C_DATA / 2;

  struct VClampsTestStruct
  {
    const PinML testPin;
    double setClampVmax;
    double setClampVmin;
    double expClampVmax;
    double expClampVmin;
    const uint32_t expRegHI;

    VClampsTestStruct(const PinML testPin, double setClampVmax, double setClampVmin, double expClampVmax, double expClampVmin, const uint32_t expRegHI) :
      testPin(testPin), setClampVmax(setClampVmax), setClampVmin(setClampVmin), expClampVmax(expClampVmax), expClampVmin(expClampVmin), expRegHI(expRegHI) {}
  };

  {
    const PinML    pins(allVi);
    const PinML    pinsA(allViA);
    const PinML    pinsB(allViB);
    const PinML    pinAB(allViAB);
    const int      numPins(pins.GetNumPins());
    const int      numPinsA(pinsA.GetNumPins());
    const int      numPinsB(pinsB.GetNumPins());
    const double&  defClampVmax(HCVI_CV_MAX_DEF);
    const double&  defClampVmin(HCVI_CV_MIN_DEF);
    const double&  defFIRNG(HCVI_IRANGE_DEF);
    const double&  maxClampVmax(HCVI_CV_MAX_DEF);
    const double&  minClampVmin(HCVI_CV_MIN_DEF);
    const double   lowerMaxClampVmax(maxClampVmax - lsb60V);
    const double   higherMinClampVmin(minClampVmin + lsb60V);
    const double   lowerMaxClampVmaxEps(maxClampVmax - EPSILON);
    const double   higherMinClampVminEps(minClampVmin + EPSILON);
    // EXP.Register hardcoded values
    const uint32_t regMaxClampVmax(0x1570); // 25.0V
    const uint32_t regLowerMaxClampVmax(0x156F); // 25.0V - lsb60V

    //TODO: Constants for ganging and slave

    std::vector<VClampsTestStruct> vClampsScalarTestStructs =
    {
      // testPin        setClampVmax           setClampVmin            expClampVmax            expClampVmin           expRegHI
      {  pinsA,                   0.5,                      0,                    0.5,                       0,    regMinHwClampV},
      {  pinsB,     lowerMaxClampVmax,     higherMinClampVmin,      lowerMaxClampVmax,      higherMinClampVmin,             0x156F}, // expected 1 value difference due to lsb
      {  pinAB,          maxClampVmax,           minClampVmin,           maxClampVmax,            minClampVmin,             0x1570},
      {  pinsA,  lowerMaxClampVmaxEps,  higherMinClampVminEps,   lowerMaxClampVmaxEps,   higherMinClampVminEps,             0x1570}, // expected same value
    };

    //ClampV
    // Scalar test
    subTestHeader("Scalar test for VClamps");
    subTestHeader("Set force type to FI mode");
    VERBOSE(VI.Force(pins, VI_FORCE_I, 500e-3, 500e-3, HCVI_VOLTAGE_MAX, 5.0, 0.0, UTL_VOID));
    VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));

    // Test clampV of no offseted value
    subTestHeader("Test clampV of no offseted value");
    for (VClampsTestStruct vclampTest : vClampsScalarTestStructs) {
      const PinML& testPins(vclampTest.testPin);

      stm.str(""); stm.clear();
      stm << "pins: " << testPins
          << ", setClampVMax: " << vclampTest.setClampVmax
          << ", setClampVMin: " << vclampTest.setClampVmin;
      subTestHeader(stm.str());
      VERBOSE(VI.SetClampsV(testPins, vclampTest.setClampVmax, vclampTest.setClampVmin));
      VERBOSE_CHECK(checkClose(pins, vclampTest.expClampVmax, VI.GetClampVmax(pins), lsb60V));
      VERBOSE_CHECK(checkClose(pins, vclampTest.setClampVmin, VI.GetClampVmin(pins), lsb60V));

      VERBOSE_CHECK(checkRegister(testPins, CH_CDAC_REG_NAME, CH_CDAC, {
          { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, vclampTest.expRegHI }
          }));
      //TODO: Slave Register
    }

    // Non-scalar test
    subTestHeader("Non-scalar test");
    FloatM1D    clampVmaxPortSet(numPinsA);
    FloatM1D    clampVminPortSet(numPinsA);
    FloatM1D    clampVmaxPinSet(numPins);
    FloatM1D    clampVminPinSet(numPins);
    UnsignedM1D regClampVmaxSet(numPinsA);

    // Test clampV of no offseted value
    subTestHeader("Test clampV of no offseted value  (Non-scalar)");
    stm.str(""); stm.clear();
    stm << "pins: " << pinsA
        << ", clampVMax: [ " << maxClampVmax << ", " << lowerMaxClampVmax << " ]"
        << ", clampVMin: [ " << minClampVmin << ", " << higherMinClampVmin << " ]";
    subTestHeader(stm.str());
    fillArrayWith2Values(clampVmaxPortSet, 0, numPinsA, maxClampVmax, lowerMaxClampVmax);
    fillArrayWith2Values(clampVminPortSet, 0, numPinsA, minClampVmin, higherMinClampVmin);
    fillArrayWith2Values(clampVmaxPinSet, 0, numPins, maxClampVmax, lowerMaxClampVmax);
    fillArrayWith2Values(clampVminPinSet, 0, numPins, minClampVmin, higherMinClampVmin);
    fillArrayWith2Values(regClampVmaxSet, 0, numPinsA, regMaxClampVmax, regLowerMaxClampVmax);
    VERBOSE(VI.SetClampsV(pinsA, clampVmaxPortSet, clampVminPortSet));
    VERBOSE_CHECK(checkClose(pins, clampVmaxPinSet, VI.GetClampVmax(pins), lsb60V));
    VERBOSE_CHECK(checkClose(pins, clampVminPinSet, VI.GetClampVmin(pins), lsb60V));

    VERBOSE_CHECK(checkRegister(pinsA, CH_CDAC_REG_NAME, CH_CDAC, {
        { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, regClampVmaxSet }
        }));
    //TODO: Slave Register

    // Test 0 will be offseted
    subTestHeader("Test 0 will be offseted (Non-scalar)");
    stm.str(""); stm.clear();
    stm << "pins: " << pinsA
        << ", clampVMax: [ " << 0.5 << ", " << maxClampVmax << " ]"
        << ", clampVMin: [ " << 0.0 << ", " << minClampVmin << " ]";
    subTestHeader(stm.str());
    fillArrayWith2Values(clampVmaxPortSet, 0, numPinsA, 0.5, maxClampVmax);
    fillArrayWith2Values(clampVminPortSet, 0, numPinsA, 0.0, minClampVmin);
    fillArrayWith2Values(clampVmaxPinSet, 0, numPins, 0.5, maxClampVmax);
    fillArrayWith2Values(clampVminPinSet, 0, numPins, 0.0, minClampVmin);
    fillArrayWith2Values(regClampVmaxSet, 0, numPinsA, regMinHwClampV, regMaxClampVmax);
    VERBOSE(VI.SetClampsV(pinsA, clampVmaxPortSet, clampVminPortSet));
    VERBOSE_CHECK(checkClose(pins, clampVmaxPinSet, VI.GetClampVmax(pins), lsb60V));
    VERBOSE_CHECK(checkClose(pins, clampVminPinSet, VI.GetClampVmin(pins), lsb60V));

    VERBOSE_CHECK(checkRegister(pinsA, CH_CDAC_REG_NAME, CH_CDAC, {
        { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, regClampVmaxSet }
        }));
    //TODO: Slave Register

    subTestHeader("Voltmeter Mode Test");
    {
      const uint32_t expRegValCI(0x32AB); // CH_CDAC reg value for default ClampI
      const uint32_t expRegValCV(0x1570); // CH_CDAC reg value for default ClampV

      // Set to FV mode
      VERBOSE(VI.Force(pinsA, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
      VERBOSE(VI.SetClampsV(pinsA, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF)); // Set ClampV in FV mode

      // Verify cached ClampV values
      VERBOSE_CHECK(checkClose(pinsA, HCVI_CV_MAX_DEF, VI.GetClampVmax(pinsA), lsb60V));
      VERBOSE_CHECK(checkClose(pinsA, HCVI_CV_MIN_DEF, VI.GetClampVmin(pinsA), lsb60V));

      // Verify register still contains ClampI values
      VERBOSE_CHECK(checkRegister(pinsA, CH_CDAC_REG_NAME, CH_CDAC, {
          { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, expRegValCI }
          }));

      // Switch to VM mode
      VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM));

      // Verify connect mode and gate state
      VERBOSE_CHECK_EQUAL(pinsA, VI_MODE_VM, VI.GetConnectMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsA, VI_GATE_OFF_HIZ, VI.GetGateState(pinsA));

      // Verify cached ClampV values are written to registers
      VERBOSE_CHECK(checkRegister(pinsA, CH_CDAC_REG_NAME, CH_CDAC, {
          { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, expRegValCV }
          }));

      VERBOSE(VI.Disconnect(pinsA));

      // Verify connect mode and gate state after disconnect
      VERBOSE_CHECK_EQUAL(pinsA, VI_MODE_LOCAL, VI.GetConnectMode(pinsA));
      VERBOSE_CHECK_EQUAL(pinsA, VI_GATE_OFF_HIZ, VI.GetGateState(pinsA));
    }

    // Restore to default state
    subTestHeader("Restore Defaults");
    VERBOSE(VI.SetClampsV(pins, defClampVmax, defClampVmin));
    VERBOSE(VI.Force(pins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  }
}

//------------------------------------------------------------------------------
// Test IClamps API's
//------------------------------------------------------------------------------
TEST(IClamps)
{
  PrintTestName(IsIClamps);

  std::ostringstream stm;
  constexpr double   setFV   (1.5);
  constexpr uint32_t regFIMODE (0);
  const double IRNGtestList[] = { 5.0e-6, 5.0e-5, 5.0e-4, 0.005, 0.05, 0.5, 5, 30 };

  const double lsb5UA = 6.5283e-6 / CH_CDAC_C_DATA / 2;
  const double lsb50UA = 65.284e-6 / CH_CDAC_C_DATA / 2;
  const double lsb500UA = 652.89e-6 / CH_CDAC_C_DATA / 2;
  const double lsb5MA = 6.5348e-3 / CH_CDAC_C_DATA / 2;
  const double lsb50MA = 65.936e-3 / CH_CDAC_C_DATA / 2;
  const double lsb500MA = 659.36e-3 / CH_CDAC_C_DATA / 2;
  const double lsb5A = 6.5935744 / CH_CDAC_C_DATA / 2;
  const double lsb30A = 39.482481 / CH_CDAC_C_DATA / 2;

  const double LsbList[] = { lsb5UA, lsb50UA, lsb500UA, lsb5MA, lsb50MA, lsb500MA, lsb5A, lsb30A };

  // EXP.Register hardcoded values
  const uint32_t regClampImaxList[][4] = {
    {0x32B8, 0x32B7, 0x32B8, 0x32B7}, // 5uA
    {0x32B8, 0x32B7, 0x32B8, 0x32B7}, // 50uA
    {0x32B6, 0x32B5, 0x32B6, 0x32B5}, // 500uA
    {0x32AB, 0x32AA, 0x32AB, 0x32AA}, // 5mA
    {0x3237, 0x3237, 0x3237, 0x3237}, // 50mA
    {0x3237, 0x3236, 0x3237, 0x3236}, // 500mA
    {0x3237, 0x3237, 0x3237, 0x3237}, // 5A
    {0x32B7, 0x32B6, 0x32B7, 0x32B6}  // 30A
    };

  struct IClampsTestStruct
  {
    PinML  pins;
    bool   isSymmetric;
    double expClampImax;
    double expClampImin;
    uint32_t regClampImax;

    IClampsTestStruct(PinML pins, bool isSymmetric, double expClampImax, double expClampImin, uint32_t regClampImax) :
      pins(pins), isSymmetric(isSymmetric), expClampImax(expClampImax), expClampImin(expClampImin), regClampImax(regClampImax){}
  };

    struct ICLampTestRegStruct
    {
      double precision1;
      double precision2;
      const uint32_t expRegImax1;
      const uint32_t expRegImax2;

      ICLampTestRegStruct(double precision1, double precision2, uint32_t expRegImax1, uint32_t expRegImax2) :
        precision1(precision1), precision2(precision2), expRegImax1(expRegImax1), expRegImax2(expRegImax2) {}
    };
  {
    const PinML&  pinsA       (allViA            );
    const PinML&  pinsB       (allViB            );
    const PinML&  allPins     (pinsA+pinsB       );
    const int     numPinsA    (pinsA.GetNumPins());
    const int     numPinsB    (pinsB.GetNumPins());
    const double  defClampImax(HCVI_CI_MAX_DEF   );
    const double  defClampImin(HCVI_CI_MIN_DEF   );
    //TODO: Constants for ganging and slave

    VERBOSE(VI.SetClampsI(allVi, 5.0e-6)); // Set minimum clamp value to IRange 5uA

    int idx = 0;
    for (double IRNG : IRNGtestList) {
      const bool isHCMode(IRNG > 5.0); // Use portAB for high current mode
      const PinML &pins(isHCMode ? allViAB : allPins);
      const int numPins(pins.GetNumPins());
      std::vector<IClampsTestStruct> IClampsTestStructs =
      {
        // pins    isSymmetric       expClampImax              expClampImin                regClampImax
        {pinsA,       false,       IRNG,                    -IRNG,                   regClampImaxList[idx][0]},
        {pinsA,       true,        IRNG - LsbList[idx],     -IRNG,                   regClampImaxList[idx][1]},
        {pinsB,       true,        IRNG,                    -IRNG + LsbList[idx],    regClampImaxList[idx][2]},
        {pinsB,       false,       IRNG - LsbList[idx],     -IRNG + LsbList[idx],    regClampImaxList[idx][3]},
      };

      // Scalar test for symmetric and asymmetric Iclamps
      subTestHeader("Test Scalar values of IClamps API");
      {
        if (isHCMode) {
          VERBOSE(VI.Disconnect(pins));
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
        }

        //Set measure IRange
        VERBOSE(VI.SetMeasureIRange(pins, IRNG));
        VERBOSE(checkClose(pins, IRNG, VI.GetMeasureIRange(pins), PRECISION));

        // Set FV = 1.5 (FV type);
        VERBOSE(VI.ForceV(pins, setFV));
        VERBOSE_CHECK(checkClose(pins, setFV, VI.GetForceV(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)   ));

        for (IClampsTestStruct IClampsTest : IClampsTestStructs) {
          const PinML& testPins(isHCMode ? pins : IClampsTest.pins);
          stm.str(""); stm.clear();
          stm << "pins " << testPins
              << " IRNG " << IRNG
              << " ClampImax " << IClampsTest.expClampImax
              << " ClampImin " << IClampsTest.expClampImin;
          subTestHeader(stm.str());

          if (IClampsTest.isSymmetric)
          {
            VERBOSE(VI.SetClampsI(testPins, IClampsTest.expClampImax));
          }
          else
          {
            VERBOSE(VI.SetClampsI(testPins, IClampsTest.expClampImax, IClampsTest.expClampImin));
          }
          VERBOSE_CHECK(checkClose(pins, IClampsTest.expClampImax, VI.GetClampImax(pins), LsbList[idx]));
          VERBOSE_CHECK(checkClose(pins, IClampsTest.expClampImin, VI.GetClampImin(pins), LsbList[idx]));

          VERBOSE_CHECK(checkRegister(pinsA, CH_CDAC_REG_NAME, CH_CDAC, {
              { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, IClampsTest.regClampImax }
              }));
        }

        if (isHCMode) { // restore, balanced rails
          VERBOSE(VI.SetClampsI(pins, 5.0e-6));
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
        }
      }
      idx++; // Increment index for LsbList
    }

    // Non-scalar test for the last one wins style of Iclamps
    subTestHeader("Test non-scalar values of IClamps API");

    VERBOSE(VI.SetClampsI(allVi, 5.0e-6)); // Set minimum clamp value to IRange 5uA
    idx = 0; // Reset index for LsbList
    //Test for diffrent IRNG values
    const double IRNG1(30.0); // 30A, idx = 7
    const double IRNG2(0.5); // 0.5A, idx = 5

    std::vector<ICLampTestRegStruct> IClampTestRegStructs =
    { //                                  30A            0.5A
      //   precision1    precision2   expRegImax1   expRegImax2
      {          0.0,          0.0,      0x32B7,        0x3237 },
      {      EPSILON,      EPSILON,      0x32B7,        0x3237 },
      {   LsbList[7],   LsbList[5],      0x32B6,        0x3236 }   //Reg value will be changed by 1 to +/- the half lsb
    };

    const PinML pins30A("pin1ab+pin2ab"); // channel 1,2: 30A
    const PinML pinsP5A("pin3a+pin4b");   // channel 3,4: 0.5A
    const PinML pins(pins30A + pinsP5A); // channel 1,2: 30A, channel 3,4: 0.5A
    const unsigned numPins30A(pins30A.GetNumPins());
    const unsigned numPinsP5A(pinsP5A.GetNumPins());
    const unsigned numPins(pins.GetNumPins());
    // set 30A Rails mode for channel 1,2
    VERBOSE(VI.Disconnect(pins));
    VERBOSE(VI.SetRailsV(pins30A, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));

    for (ICLampTestRegStruct IClampTestReg : IClampTestRegStructs) {
      const double precision1(IClampTestReg.precision1);
      const double precision2(IClampTestReg.precision2);

      // set for val range1
      const double maxClampI1 (IRNG1 - precision1);
      const double minClampI1 (-IRNG1 + precision1);
      // set for val range2
      const double maxClampI2 (IRNG2 - precision2);
      const double minClampI2 (-IRNG2 + precision2);

      // EXP.Register hardcoded values
      const uint32_t maxClampI1reg(IClampTestReg.expRegImax1);
      const uint32_t maxClampI2reg(IClampTestReg.expRegImax2);
      std::stringstream ss;
      stm.str(""); stm.clear();
      stm << "pins " << pins
          << " IRNG1 " << IRNG1
          << " IRNG2 " << IRNG2
          << " ClampImax [" << maxClampI1 << "," << maxClampI2 << "]"
          << " ClampImin [" << minClampI1 << "," << minClampI2 << "]";
          subTestHeader(stm.str());

      FloatM1D    clampIrangeSet  (numPins , IRNG2);
      FloatM1D    clampImaxSet    (numPins , maxClampI2);
      FloatM1D    clampIminSet    (numPins , minClampI2);
      FloatM1D    clampImaxPortSet(numPinsA, maxClampI2);
      FloatM1D    clampIminPortSet(numPinsA, minClampI2);
      UnsignedM1D regClampImaxSet (numPins , maxClampI2reg);
      for (int idx(0); idx < numPins30A; ++idx) {
        clampIrangeSet.SetValue(idx, IRNG1);
        clampImaxSet.SetValue(idx,   maxClampI1);
        clampIminSet.SetValue(idx,   minClampI1);
        clampImaxPortSet.SetValue(idx, maxClampI1);
        clampIminPortSet.SetValue(idx, minClampI1);
        regClampImaxSet.SetValue(idx,  maxClampI1reg);
      }

      //Set measure IRange
      VERBOSE(VI.SetMeasureIRange(pins, clampIrangeSet));
      VERBOSE_CHECK(checkClose(pins, clampIrangeSet, VI.GetMeasureIRange(pins), PRECISION));
      VERBOSE(VI.SetClampsI(pins, clampImaxPortSet, clampIminPortSet));
      VERBOSE_CHECK(checkClose(pins, clampImaxSet, VI.GetClampImax(pins), PRECISION));
      VERBOSE_CHECK(checkClose(pins, clampIminSet, VI.GetClampImin(pins), PRECISION));

      VERBOSE_CHECK(checkRegister(pins, CH_CDAC_REG_NAME, CH_CDAC, {
        { CH_CDAC_C_DATA, CH_CDAC_C_DATA_OFFSET, regClampImaxSet }
        }));
      //TODO: Slave Register
    }
    // restore to balanced rails for channel 1,2
    VERBOSE(VI.SetClampsI(pins30A, 5.0e-6)); // Set minimum clamp value to IRange 5uA
    VERBOSE(VI.SetRailsV(pins30A, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));

    //TODO: configType test implementation

    // Set to default clampI
    subTestHeader("Restore Defaults");
    VERBOSE(VI.Initialize(allVi));
    // VERBOSE(VI.SetClampsI   (pins, defClampImax, defClampImin));
    // VERBOSE(VI.SetMeasureIRange (pins, HCVI_IRANGE_DEF)); // Set to default IRange
    // VERBOSE(VI.ForceV   (pins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
  }
}

TEST(AmmeterAndLoadCompensation)
{
  PrintTestName(IsAmmeterAndLoadCompensation);

  const PinML pinsA(allViA);
  const PinML pinsB(allViB);
  const PinML pinAB(allViAB);
  const PinML testPinSet[] = {pinsA, pinsB, pinAB};

  subTestHeader("Ammeter compensation");
  {
    VIForceTypeS forceType = VI_FORCE_I;
    for (const auto& pins : testPinSet) {
      // Check default state
      VERBOSE_CHECK(checkEqual(pins, false, VI.GetAmmeterCompensationState(pins)));

      forceType = forceType == VI_FORCE_V ? VI_FORCE_I : VI_FORCE_V;
      VERBOSE(VI.SetAmmeterCompensation(pins, true));
      VERBOSE_CHECK(checkEqual(pins, true, VI.GetAmmeterCompensationState(pins)));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_RESET));
      if (forceType == VI_FORCE_V)
        VERBOSE(VI.ForceV(pins, HCVI_FV_DEF));
      else
        VERBOSE(VI.ForceI(pins, HCVI_FI_DEF));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, 1));

      // Restore to default
      VERBOSE(VI.SetAmmeterCompensation(pins, false));
      VERBOSE(VI.ForceV(pins, HCVI_FV_DEF));
      VERBOSE_CHECK(checkEqual(pins, false, VI.GetAmmeterCompensationState(pins)));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_RESET));
    }
  }

  subTestHeader("Bandwidth");
  {
    // Valid frequencies to program.
    static double const freq5000(5.0e3);
    static double const freq10000(10.0e3);
    static double const freq20000(20.0e3);
    static double const freq40000(40.0e3);
    static double const freq80000(80.0e3);
    static double const freq160000(160.0e3);
    static double const freq320000(320.0e3);  // FI mode only
    static double const freq640000(640.0e3);  // FI mode only

    static const unsigned reg5k  (0);
    static const unsigned reg10k (1);
    static const unsigned reg20k (2);
    static const unsigned reg40k (3);
    static const unsigned reg80k (4);
    static const unsigned reg160k(5);
    static const unsigned reg320k(6);
    static const unsigned reg640k(7);

    struct BandwidthTestStruct
    {
      const PinML testPin;
      VI_FORCE_TYPE forceType;
      double bandwidthFreq;
      double expBandwidthFreq;
      const unsigned expRegValue;

      BandwidthTestStruct(const PinML testPin, VI_FORCE_TYPE forceType, double bandwidthFreq, double expBandwidthFreq, const unsigned expRegValue) :
          testPin(testPin), forceType(forceType), bandwidthFreq(bandwidthFreq), expBandwidthFreq(expBandwidthFreq), expRegValue(expRegValue) {}
    };

    static double delta(1.0e-10);

    std::vector<BandwidthTestStruct> bandwidthTestStruct = {
      // The ordering is so we force bandwidth frequency changes for each row.
      // testPin  forceType    bandwidthFreq       expBandwidthFreq    expRegValue
      {  pinsA,    VI_FORCE_V,  5.0e3          ,      freq5000  ,         reg5k   },
      {  pinsB,    VI_FORCE_I,  5.0e3   + delta,      freq10000 ,         reg10k  },
      {  pinAB,    VI_FORCE_V,  10.0e3  - delta,      freq10000 ,         reg10k  },
      {  pinsA,    VI_FORCE_I,  10.0e3  + delta,      freq20000 ,         reg20k  },
      {  pinsB,    VI_FORCE_V,  20.0e3  - delta,      freq20000 ,         reg20k  },
      {  pinAB,    VI_FORCE_I,  20.0e3  + delta,      freq40000 ,         reg40k  },
      {  pinsA,    VI_FORCE_V,  40.0e3  - delta,      freq40000 ,         reg40k  },
      {  pinsB,    VI_FORCE_I,  40.0e3  + delta,      freq80000 ,         reg80k  },
      {  pinAB,    VI_FORCE_V,  80.0e3  - delta,      freq80000 ,         reg80k  },
      {  pinsA,    VI_FORCE_I,  80.0e3  + delta,      freq160000,         reg160k },
      {  pinsB,    VI_FORCE_V,  160.0e3 - delta,      freq160000,         reg160k },
      {  pinAB,    VI_FORCE_I,  160.0e3 + delta,      freq320000,         reg320k },
      {  pinsA,    VI_FORCE_I,  320.0e3 - delta,      freq320000,         reg320k },
      {  pinsB,    VI_FORCE_I,  320.0e3 + delta,      freq640000,         reg640k },
      {  pinAB,    VI_FORCE_I,  640.0e3 - delta,      freq640000,         reg640k },
    };

    // scalar test
    for (auto test : bandwidthTestStruct) {
      const PinML& pins(test.testPin);
      VI_FORCE_TYPE forceType(test.forceType);
      double bandwidthFreq(test.bandwidthFreq);
      double expBandwidthFreq(test.expBandwidthFreq);
      unsigned expRegValue(test.expRegValue);
      int numbPins(pins.GetNumPins());

      // Check default state
      VERBOSE_CHECK(checkClose(pins, HCVI_BANDWIDTH_DEF, VI.GetBandwidth(pins), PRECISION));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, reg5k));

      if (forceType == VI_FORCE_V)
        VERBOSE(VI.ForceV(pins, 0));
      else
        VERBOSE(VI.ForceI(pins, 0));
      VERBOSE(VI.SetBandwidth(pins, bandwidthFreq));
      VERBOSE_CHECK(checkClose(pins, expBandwidthFreq, VI.GetBandwidth(pins), PRECISION));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, expRegValue));

      VERBOSE(VI.SetDefaultBandwidth(pins));
      VERBOSE_CHECK(checkClose(pins, HCVI_BANDWIDTH_DEF, VI.GetBandwidth(pins), PRECISION));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, reg5k));

      // restore to default
      VERBOSE(VI.ForceV(pins, 0));
    }

    // non-scalar test
    for (const auto& pins : testPinSet) {
      int numbPins(pins.GetNumPins());
      utl_IPinML const ipins(UTL_GetInternalPinML(pins));
      double freq = freq5000;
      int regVal = reg5k;
      FloatM1D expFreqM1D(numbPins);
      UnsignedM1D expRegValue(numbPins);
      for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        SITE site = pinItr->GetSite();
        int pinIdx = pinItr->GetPinIndex();
        expFreqM1D[site][pinIdx] = freq;
        expRegValue[site][pinIdx] = regVal;
        if (freq == freq640000) {
          freq = freq5000;
          regVal = reg5k;
        }
        else {
          freq *= 2;
          regVal++;
        }
      } // end of pins loop

      VERBOSE(VI.ForceI(pins, HCVI_FI_DEF));
      VERBOSE(VI.SetBandwidth(pins, expFreqM1D));
      VERBOSE_CHECK(checkClose(pins, expFreqM1D, VI.GetBandwidth(pins), PRECISION));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, expRegValue));

      VERBOSE(VI.SetDefaultBandwidth(pins));
      VERBOSE_CHECK(checkClose(pins, HCVI_BANDWIDTH_DEF, VI.GetBandwidth(pins), PRECISION));
      VERBOSE_CHECK(checkRegister(pins, CH_FMODE_REG_NAME, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, reg5k));

      // restore to default
      VERBOSE(VI.ForceV(pins, HCVI_FV_DEF));
    } // end of loop port A/B
  }
}

TEST(Measure)
{
  PrintTestName(IsMeasure);

  const PinML pinsA(allViA);
  const PinML pinsB(allViB);
  const PinML pinAB(allViAB);

  for (const PinML &testPins : { pinsA, pinsB, pinAB }) {
    const PinML pins(testPins);
    const FloatM1D floatM1Dvoid(UTL_VOID);
    const int numPins(pins.GetNumPins());
    FloatM1D resultM1D;
    FloatM2D resultM2D(numPins, 100);

    subTestHeader("Test scalar values of SetInvalidMeasureValue API");
    VERBOSE(VI.SetInvalidMeasureValue(pins, FloatM(DBL_MAX))); // set to max
    VERBOSE_CHECK_CLOSE(pins, DBL_MAX, VI.GetInvalidMeasureValue(pins), 0.0);
    VERBOSE(VI.SetInvalidMeasureValue(pins, -9999));
    VERBOSE_CHECK_CLOSE(pins, -9999, VI.GetInvalidMeasureValue(pins), 0.0);

    subTestHeader("Test non-scalar values of SetInvalidMeasureValue API");
    FloatM1D invalidValueSet(numPins);
    fillArrayWith2Values(invalidValueSet, 0, numPins, -9999.0, -1.0);
    VERBOSE(VI.SetInvalidMeasureValue(pins, invalidValueSet));
    VERBOSE_CHECK_CLOSE(pins, invalidValueSet, VI.GetInvalidMeasureValue(pins), 0.0);

    subTestHeader("Test scalar values of SetMeasureDelay API");
    VERBOSE(VI.SetMeasureDelay(pins, FloatM(10e-6)));
    VERBOSE_CHECK_CLOSE(pins, 10e-6, VI.GetMeasureDelay(pins), 0.0);
    VERBOSE(VI.SetMeasureDelay(pins, 10e-6));
    VERBOSE_CHECK_CLOSE(pins, 10e-6, VI.GetMeasureDelay(pins), 0.0);

    subTestHeader("Test non-scalar values of SetMeasureDelay API");
    FloatM1D measureDelaySet(numPins);
    fillArrayWith2Values(measureDelaySet, 0, numPins, 1e-3, 1e-6);
    VERBOSE(VI.SetMeasureDelay(pins, measureDelaySet));
    VERBOSE_CHECK_CLOSE(pins, measureDelaySet, VI.GetMeasureDelay(pins), 0.0);

    {
      subTestHeader("Test SetMeasureIRange API");
      std::vector<double> miRanges = { 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 500e-3, 5.0, 30.0 };
      std::vector<double> epsilons = { 1e-6, 10e-6, 100e-6, 1e-3, 10e-3, 100e-3, 1.0, 1.0 };
      VERBOSE(VI.SetClampsI(pins, 5.0e-6)); // Set minimum clamp value to IRange 5uA
      for (size_t i = 0; i < miRanges.size(); ++i) {
        const double range = miRanges[i];
        const double epsilon = epsilons[i];
        const bool isHCMode(range > 5.0);

        if (isHCMode) { // set to 30A Rails mode
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
        }
        VERBOSE(VI.SetMeasureIRange(pins, range));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureIRange(pins), 0.0);

        VERBOSE(VI.SetMeasureIRange(pins, range - epsilon));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureIRange(pins), 0.0);

        VERBOSE(VI.SetMeasureIRange(pins, -range));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureIRange(pins), 0.0);

        VERBOSE(VI.SetMeasureIRange(pins, -range + epsilon));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureIRange(pins), 0.0);
        if (isHCMode) { // restore, balanced rails
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
        }
      }
    }

    subTestHeader("Test non-scalar values of SetMeasureIRange API");
    FloatM1D miRangeSet(numPins);
    fillArrayWith2Values(miRangeSet, 0, numPins, 5.0e-6, 5.0e-3);
    VERBOSE(VI.SetMeasureIRange(pins, miRangeSet));
    VERBOSE_CHECK_CLOSE(pins, miRangeSet, VI.GetMeasureIRange(pins), 0.0);

    subTestHeader("Test scalar values of SetMeasureSamples API");
    VERBOSE(VI.SetMeasureSamples(pins, 10));
    VERBOSE_CHECK(checkEqual(pins, 10,  VI.GetMeasureSamples(pins)));
    VERBOSE(VI.SetMeasureSamples(pins, 100));
    VERBOSE_CHECK(checkEqual(pins, 100,  VI.GetMeasureSamples(pins)));

    subTestHeader("Test non-scalar values of SetMeasureSamples API");
    FloatM1D measureSamplesSet(numPins);
    fillArrayWith2Values(measureSamplesSet, 0, numPins, 10.0, 100.0);
    VERBOSE(VI.SetMeasureSamples(pins, measureSamplesSet));
    VERBOSE_CHECK_EQUAL(pins, measureSamplesSet, VI.GetMeasureSamples(pins));

    {
      subTestHeader("Test SetMeasureVRange API");
      std::vector<double> mvRanges = { 100e-3, 1.0, 2.5, 5.0, 10.0, 25.0, 60.0 };
      std::vector<double> epsilons = { 1e-3,   0.1, 0.1, 0.1,  0.1,  1.0,  1.0 };
      for (size_t i = 0; i < mvRanges.size(); ++i) {
        const double range = mvRanges[i];
        const double epsilon = epsilons[i];

        VERBOSE(VI.SetMeasureVRange(pins, range));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureVRange(pins), 0.0);

        VERBOSE(VI.SetMeasureVRange(pins, range - epsilon));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureVRange(pins), 0.0);

        VERBOSE(VI.SetMeasureVRange(pins, -range));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureVRange(pins), 0.0);

        VERBOSE(VI.SetMeasureVRange(pins, -range + epsilon));
        VERBOSE_CHECK_CLOSE(pins, range, VI.GetMeasureVRange(pins), 0.0);
      }
    }

    subTestHeader("Test non-scalar values of SetMeasureVRange API");
    FloatM1D mvRangeSet(numPins);
    fillArrayWith2Values(mvRangeSet, 0, numPins, 100e-3, 2.5);
    VERBOSE(VI.SetMeasureVRange(pins, mvRangeSet));
    VERBOSE_CHECK_CLOSE(pins, mvRangeSet, VI.GetMeasureVRange(pins), 0.0);

    subTestHeader("Test scalar values of SetSamplesAverageCount API");
    VERBOSE(VI.SetSamplesAverageCount(pins, 10));
    VERBOSE_CHECK_EQUAL(pins, 10, VI.GetSamplesAverageCount(pins));
    VERBOSE(VI.SetSamplesAverageCount(pins, 100));
    VERBOSE_CHECK_EQUAL(pins, 100, VI.GetSamplesAverageCount(pins));

    subTestHeader("Test non-scalar values of SetSamplesAverageCount API");
    FloatM1D avgCountSet(numPins);
    fillArrayWith2Values(avgCountSet, 0, numPins, 10.0, 100.0);
    VERBOSE(VI.SetSamplesAverageCount(pins, avgCountSet));
    VERBOSE_CHECK_EQUAL(pins, avgCountSet, VI.GetSamplesAverageCount(pins));

    struct MeasureVTestCase {
      unsigned samples;
      unsigned avgCount;
      double delay;
      double mvRange;

      unsigned expSample;
      unsigned expAvgCount;
      double expDelay;
      double expMVRange;

      unsigned expDIG_CSR_COUNT;
      unsigned expDIG_AVG_COUNT;
      unsigned expDIG_STEP_DLY;
      unsigned expCH_MMODE_MEAS_GAIN;
    };

    struct MeasureITestCase {
      unsigned samples;
      unsigned avgCount;
      double delay;
      double miRange;

      double  expSample;
      double  expAvgCount;
      double  expDelay;
      double  expMIRange;

      unsigned expDIG_CSR_COUNT;
      unsigned expDIG_AVG_COUNT;
      unsigned expDIG_STEP_DLY;
      unsigned expCH_FMODE_IRANGE;
    };

    subTestHeader("Test scalar values of MeasureVAverage API");
    {
      std::vector<MeasureVTestCase> testCases = {
      // samples, ........., mvRange,  expSample, ........., expMVRange,  expDIG_CSR_COUNT,.., exp_MMODE_MEAS_GAIN

        { 1,    1,    0.5e-6,  0.1,      1,    1,    0.5e-6,   0.1,        1,    0,     0,     5 },
        { 20,   300,  150e-6,  1.0,     20,   300,   150e-6,   1.0,        20,   299,   14950, 6 },
        { 50,   600,  300e-6,  2.5,     50,   600,   300e-6,   2.5,        50,   599,   29950, 7 },
        { 100,  900,  450e-6,  5.0,     100,  900,   450e-6,   5.0,        100,  899,   44950, 3 },
        { 200,  1200, 600e-6,  10.0,    200,  1200,  600e-6,   10.0,       200,  1199,  59950, 2 },
        { 300,  1500, 750e-6,  25.0,    300,  1500,  750e-6,   25.0,       300,  1499,  74950, 1 },
        { 400,  1800, 900e-6,  60.0,    400,  1800,  900e-6,   60.0,       400,  1799,  89950, 0 },
      };

      const double invalidMeasureValue(888.77e-3);
      const double expDIG_CSR_ARM = 1;
      const double expDIG_CSR_EN = 2; // capture just voltage
      const double expDIG_CSR_TRE = 0; // start trigger (not use trigger TR)

      for (const auto& testCase : testCases) {
        VERBOSE(VI.SetInvalidMeasureValue(pins, FloatM(invalidMeasureValue)));
        VERBOSE(VI.SetMeasureSamples(pins, testCase.samples));
        VERBOSE(VI.SetSamplesAverageCount(pins, testCase.avgCount));
        VERBOSE(VI.SetMeasureDelay(pins, testCase.delay));
        VERBOSE(VI.SetMeasureVRange(pins, testCase.mvRange));

        VERBOSE(VI.MeasureVAverage(pins, resultM1D, FloatM1D(UTL_VOID)));

        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetMeasureType(pins));
        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, testCase.expMVRange, VI.GetMeasureVRange(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
        VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
        CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
        CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
        CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testCase.expCH_MMODE_MEAS_GAIN);
      }
    }

    subTestHeader("Test scalar values of MeasureVSamples API");
    {
      std::vector<MeasureVTestCase> testCases = {
      // samples, ........., mvRange,  expSample, ........., expMVRange,  expDIG_CSR_COUNT,.., exp_MMODE_MEAS_GAIN

        { 1,    1,    0.5e-6,  0.1,      1,    1,    0.5e-6,   0.1,        1,    0,     0,     5 },
        { 20,   300,  150e-6,  1.0,     20,   300,   150e-6,   1.0,        20,   299,   14950, 6 },
        { 50,   600,  300e-6,  2.5,     50,   600,   300e-6,   2.5,        50,   599,   29950, 7 },
        { 100,  900,  450e-6,  5.0,     100,  900,   450e-6,   5.0,        100,  899,   44950, 3 },
        { 200,  1200, 600e-6,  10.0,    200,  1200,  600e-6,   10.0,       200,  1199,  59950, 2 },
        { 300,  1500, 750e-6,  25.0,    300,  1500,  750e-6,   25.0,       300,  1499,  74950, 1 },
        { 400,  1800, 900e-6,  60.0,    400,  1800,  900e-6,   60.0,       400,  1799,  89950, 0 },
      };

      const double invalidMeasureValue(888.77e-3);
      const double expDIG_CSR_ARM = 1;
      const double expDIG_CSR_EN = 2; // capture just voltage
      const double expDIG_CSR_TRE = 0; // start trigger (not use trigger TR)

      for (const auto& testCase : testCases) {
        VERBOSE(VI.SetInvalidMeasureValue(pins, FloatM(invalidMeasureValue)));
        VERBOSE(VI.SetMeasureSamples(pins, testCase.samples));
        VERBOSE(VI.SetSamplesAverageCount(pins, testCase.avgCount));
        VERBOSE(VI.SetMeasureDelay(pins, testCase.delay));
        VERBOSE(VI.SetMeasureVRange(pins, testCase.mvRange));

        VERBOSE(VI.MeasureVSamples(pins, resultM2D, floatM1Dvoid));

        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetMeasureType(pins));
        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, testCase.expMVRange, VI.GetMeasureVRange(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
        VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
        CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
        CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
        CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testCase.expCH_MMODE_MEAS_GAIN);
      }
    }

    subTestHeader("Test scalar values of MeasureIAverage API");
    {
      std::vector<MeasureITestCase> testCases = {
      // samples, .........,    miRange, expSample, .........,   expMIRange, expDIG_CSR_COUNT,., expCH_FMODE_IRANGE
        { 1,    1,     0.5e-6,   5e-6,     1,    1,     0.5e-6,   5e-6,       1,    0,     0,     0 },
        { 20,   300,   150e-6,   50e-6,    20,   300,   150e-6,   50e-6,      20,   299,   14950, 1 },
        { 50,   600,   300e-6,   500e-6,   50,   600,   300e-6,   500e-6,     50,   599,   29950, 2 },
        { 100,  900,   450e-6,   5e-3,     100,  900,   450e-6,   5e-3,       100,  899,   44950, 3 },
        { 200,  1200,  600e-6,   50e-3,    200,  1200,  600e-6,   50e-3,      200,  1199,  59950, 4 },
        { 300,  1500,  750e-6,   500e-3,   300,  1500,  750e-6,   500e-3,     300,  1499,  74950, 5 },
        { 400,  1800,  900e-6,   5.0,      400,  1800,  900e-6,   5.0,        400,  1799,  89950, 6 },
        // { 500,  2048, 1100e-6,   30.0,     500,  2048, 1100e-6,   30.0,       500,  2047, 109950, 7 },
      };

      const double invalidMeasureValue(888.77e-3);
      const double expDIG_CSR_ARM = 1;
      const double expDIG_CSR_EN = 1; // capture just current
      const double expDIG_CSR_TRE = 0; // start trigger (not use trigger TR)

      for (const auto& testCase : testCases) {
        VERBOSE(VI.SetInvalidMeasureValue(pins, FloatM(invalidMeasureValue)));
        VERBOSE(VI.SetMeasureSamples(pins, testCase.samples));
        VERBOSE(VI.SetSamplesAverageCount(pins, testCase.avgCount));
        VERBOSE(VI.SetMeasureDelay(pins, testCase.delay));
        VERBOSE(VI.SetMeasureIRange(pins, testCase.miRange));

        VERBOSE(VI.MeasureIAverage(pins, resultM1D, floatM1Dvoid));

        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_I, VI.GetMeasureType(pins));
        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, testCase.expMIRange, VI.GetMeasureIRange(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
        VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
        CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
        CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
        CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, testCase.expCH_FMODE_IRANGE);
      }
    }

    subTestHeader("Test scalar values of MeasureISamples API");
    {
      std::vector<MeasureITestCase> testCases = {
      // samples, .........,    miRange, expSample, .........,   expMIRange, expDIG_CSR_COUNT,., expCH_FMODE_IRANGE
        { 1,    1,     0.5e-6,   5e-6,     1,    1,     0.5e-6,   5e-6,       1,    0,     0,     0 },
        { 20,   300,   150e-6,   50e-6,    20,   300,   150e-6,   50e-6,      20,   299,   14950, 1 },
        { 50,   600,   300e-6,   500e-6,   50,   600,   300e-6,   500e-6,     50,   599,   29950, 2 },
        { 100,  900,   450e-6,   5e-3,     100,  900,   450e-6,   5e-3,       100,  899,   44950, 3 },
        { 200,  1200,  600e-6,   50e-3,    200,  1200,  600e-6,   50e-3,      200,  1199,  59950, 4 },
        { 300,  1500,  750e-6,   500e-3,   300,  1500,  750e-6,   500e-3,     300,  1499,  74950, 5 },
        { 400,  1800,  900e-6,   5.0,      400,  1800,  900e-6,   5.0,        400,  1799,  89950, 6 },
        // { 500,  2048, 1100e-6,   30.0,     500,  2048, 1100e-6,   30.0,       500,  2047, 109950, 7 },
      };

      const double invalidMeasureValue(888.77e-3);
      const double expDIG_CSR_ARM = 1;
      const double expDIG_CSR_EN = 1; // capture just current
      const double expDIG_CSR_TRE = 0; // start trigger ( not use trigger TR)

      for (const auto& testCase : testCases) {
        VERBOSE(VI.SetInvalidMeasureValue(pins, FloatM(invalidMeasureValue)));
        VERBOSE(VI.SetMeasureSamples(pins, testCase.samples));
        VERBOSE(VI.SetSamplesAverageCount(pins, testCase.avgCount));
        VERBOSE(VI.SetMeasureDelay(pins, testCase.delay));
        VERBOSE(VI.SetMeasureIRange(pins, testCase.miRange));

        VERBOSE(VI.MeasureISamples(pins, resultM2D, floatM1Dvoid));

        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_I, VI.GetMeasureType(pins));
        VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, testCase.expMIRange, VI.GetMeasureIRange(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
        VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
        CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
        CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
        CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
        CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, testCase.expCH_FMODE_IRANGE);
      }
    }

    // VI.StartMeasure tests
    {
      std::vector<MeasureVTestCase> mvTestCases = {
      // samples, ........., mvRange,  expSample, ........., expMVRange,  expDIG_CSR_COUNT,.., exp_MMODE_MEAS_GAIN
        { 1,    1,    0.5e-6,  0.1,     1,    1,     0.5e-6,   0.1,        1,    0,     0,      5 },
        { 100,  300,  150e-6,  1.0,     100,  300,   150e-6,   1.0,        100,  299,   14950,  6 },
        { 1000, 600,  300e-6,  2.5,     1000, 600,   300e-6,   2.5,        1000, 599,   29950,  7 },
        { 3500, 900,  450e-6,  5.0,     3500, 900,   450e-6,   5.0,        3500, 899,   44950,  3 },
        { 5000, 1200, 600e-6,  10.0,    5000, 1200,  600e-6,   10.0,       5000, 1199,  59950,  2 },
        { 7500, 1800, 900e-6,  25.0,    7500, 1800,  900e-6,   25.0,       7500, 1799,  89950,  1 },
        { 8192, 2048, 1e-3,    60.0,    8192, 2048,  1e-3,     60.0,       8192, 2047,  99950, 0 },
      };

      std::vector<MeasureITestCase> miTestCases = {
      // samples, .........,   miRange, expSample, ........., expMIRange,   expDIG_CSR_COUNT,.., expCH_FMODE_IRANGE
        { 1,    1,    0.5e-6,   5e-6,     1,    1,    0.5e-6,   5e-6,       1,    0,     0,     0 },
        { 100,  300,  150e-6,   50e-6,    100,  300,  150e-6,   50e-6,      100,  299,   14950, 1 },
        { 500,  500,  250e-6,   500e-6,   500,  500,  250e-6,   500e-6,     500,  499,   24950, 2 },
        { 1000, 600,  300e-6,   5e-3,     1000, 600,  300e-6,   5e-3,       1000, 599,   29950, 3 },
        { 3500, 900,  450e-6,   50e-3,    3500, 900,  450e-6,   50e-3,      3500, 899,   44950, 4 },
        { 5000, 1200, 600e-6,   500e-3,   5000, 1200, 600e-6,   500e-3,     5000, 1199,  59950, 5 },
        { 7500, 1800, 900e-6,   5.0,      7500, 1800, 900e-6,   5.0,        7500, 1799,  89950, 6 },
        // { 8192, 2048, 1.1e-3,   30.0,     8192, 2048, 1.1e-3,   30.0,       8192, 2047, 109950, 7 },
      };

      const double invalidMeasureValue(888.77e-3);
      const unsigned expDIG_CSR_ARM = 1;
      const unsigned expDIG_CSR_EN_for_MV = 2; // capture just voltage
      const unsigned expDIG_CSR_EN_for_MI = 1; // capture just current
      const unsigned expDIG_CSR_EN_for_MVI = 3; // capture voltage and current
      const unsigned expDIG_CSR_TRE = 0; // start trigger ( not use trigger TR)
      std::ostringstream ss;

      VERBOSE(VI.SetClampsI(pins, 1e-9, -1e-9));
      VERBOSE(VI.ClearMeasurements(pins)); // Clear previous measurement data

      subTestHeader("Test VI.StartMeasure when Delay or SamplesAverageCount is UTL_VOID");
      {
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, UTL_VOID, HCVI_SAMPLES_AVG_COUNT_DEF));
        VERBOSE_CHECK_CLOSE(pins, HCVI_MEASURE_DELAY_DEF, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, HCVI_SAMPLES_AVG_COUNT_DEF, VI.GetSamplesAverageCount(pins));
        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF, UTL_VOID));
        VERBOSE_CHECK_CLOSE(pins, HCVI_MEASURE_DELAY_DEF, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, HCVI_SAMPLES_AVG_COUNT_DEF, VI.GetSamplesAverageCount(pins));
        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, UTL_VOID, UTL_VOID));
        VERBOSE_CHECK_CLOSE(pins, HCVI_MEASURE_DELAY_DEF, VI.GetMeasureDelay(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, HCVI_SAMPLES_AVG_COUNT_DEF, VI.GetSamplesAverageCount(pins));
        VERBOSE(VI.ClearMeasurements(pins));
      }

      subTestHeader("Test scalar values of VI.StartMeasure, type VI_MEASURE_V, mode VI_MEASURE_AVERAGE");
      {
        for (const auto& testCase : mvTestCases) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_V, Scalar"
            << ", Range:" << testCase.mvRange
            << ", Samples:" << testCase.samples
            << ", Delay:" << testCase.delay
            << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(ss.str(), 3);
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, testCase.mvRange, testCase.samples, testCase.delay, testCase.avgCount));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, testCase.expMVRange, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MV);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testCase.expCH_MMODE_MEAS_GAIN);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test scalar values of VI.StartMeasure, type:VI_MEASURE_I, mode:VI_MEASURE_AVERAGE");
      {
        for (const auto& testCase : miTestCases) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_I, Scalar"
            << ", Range:" << testCase.miRange
            << ", Samples:" << testCase.samples
            << ", Delay:" << testCase.delay
            << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(ss.str(), 3);
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, testCase.miRange, testCase.samples, testCase.delay, testCase.avgCount));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_I, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, testCase.expMIRange, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MI);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, testCase.expCH_FMODE_IRANGE);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test scalar values of VI.StartMeasure, type:VI_MEASURE_V, mode:VI_MEASURE_SAMPLES");
      {
        for (const auto& testCase : mvTestCases) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_V, Scalar"
            << ", Range:" << testCase.mvRange
            << ", Samples:" << testCase.samples
            << ", Delay:" << testCase.delay
            << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(ss.str(), 3);
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, testCase.mvRange, testCase.samples, testCase.delay, testCase.avgCount));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, testCase.expMVRange, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MV);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testCase.expCH_MMODE_MEAS_GAIN);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test scalar values of VI.StartMeasure, type:VI_MEASURE_I, mode:VI_MEASURE_SAMPLES");
      {
        for (const auto& testCase : miTestCases) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_I, Scalar"
            << ", Range:" << testCase.miRange
            << ", Samples:" << testCase.samples
            << ", Delay:" << testCase.delay
            << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(ss.str(), 3);
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, testCase.miRange, testCase.samples, testCase.delay, testCase.avgCount));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_I, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, testCase.expMIRange, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MI);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, testCase.expCH_FMODE_IRANGE);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test scalar values of VI.StartMeasure, type:VI_MEASURE_V_I, mode:VI_MEASURE_SAMPLES");
      {
        const int numMiTests(miTestCases.size());
        int idxMiTestCase(0);
        for (const MeasureVTestCase& testCase : mvTestCases) {
          const MeasureITestCase& miTestCase(miTestCases[(idxMiTestCase++) % numMiTests]);
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_V_I, Scalar"
            << ", MVRange:" << testCase.mvRange
            << ", MIRange:" << miTestCase.miRange
            << ", Samples:" << testCase.samples
            << ", Delay:" << testCase.delay
            << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(ss.str(), 3);
          VERBOSE(VI.SetMeasureIRange(pins, miTestCase.miRange));
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, testCase.mvRange, testCase.samples, testCase.delay, testCase.avgCount));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V_I, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, testCase.expDelay, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, testCase.expMVRange, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, miTestCase.expMIRange, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, testCase.expSample, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, testCase.expAvgCount, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MVI);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, testCase.expDIG_CSR_COUNT);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, testCase.expDIG_AVG_COUNT);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, testCase.expDIG_STEP_DLY);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testCase.expCH_MMODE_MEAS_GAIN);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, miTestCase.expCH_FMODE_IRANGE);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test non-scalar values of VI.StartMeasure, type:VI_MEASURE_V, mode:VI_MEASURE_AVERAGE and VI_MEASURE_SAMPLES");
      {
        const int numTests(mvTestCases.size());
        const int numPins(pins.GetNumPins());
        int idxTest(0);
        std::ostringstream ss;
        while (idxTest <= numTests) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_V, Non-Scalar";
          subTestHeader(ss.str(), 3);

          VIMeasureModeM1D measModeM1D(numPins);
          FloatM1D measRangeM1D(numPins);
          FloatM1D delayM1D(numPins);
          UnsignedM1D samplesM1D(numPins);
          UnsignedM1D avgCountM1D(numPins);
          UnsignedM1D expDigCsrCountM1D(numPins);
          UnsignedM1D expDigAvgCountM1D(numPins);
          UnsignedM1D expDigStepDlyM1D(numPins);
          UnsignedM1D expMmodeMeasGainM1D(numPins);
          for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            SITE site(siteItr.GetValue());
            for (int idxPin(0); idxPin < numPins; ++idxPin) {
              const auto& testCase(mvTestCases[idxTest % numTests]); // loop through test case repeatedly in sequence
              ss.str("");
              ss.clear();
              ss << "  " << (++idxTest)<<"pins:" << pins[idxPin]
                << ", Range:" << testCase.mvRange
                << ", Samples:" << testCase.samples
                << ", Delay:" << testCase.delay
                << ", SamplesAverageCount:" << testCase.avgCount;
              subTestHeader(ss.str(), 3);
              measModeM1D        [site][idxPin] = ((idxPin % 2 == 0) ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES);
              measRangeM1D       [site][idxPin] = testCase.mvRange;
              delayM1D           [site][idxPin] = testCase.delay;
              samplesM1D         [site][idxPin] = testCase.samples;
              avgCountM1D        [site][idxPin] = testCase.avgCount;
              expDigCsrCountM1D  [site][idxPin] = testCase.expDIG_CSR_COUNT;
              expDigAvgCountM1D  [site][idxPin] = testCase.expDIG_AVG_COUNT;
              expDigStepDlyM1D   [site][idxPin] = testCase.expDIG_STEP_DLY;
              expMmodeMeasGainM1D[site][idxPin] = testCase.expCH_MMODE_MEAS_GAIN;
            }
          }

          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, measModeM1D, measRangeM1D, samplesM1D, delayM1D, avgCountM1D));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, measModeM1D, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, delayM1D, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measRangeM1D, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, samplesM1D, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, avgCountM1D, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MV);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, expDigCsrCountM1D);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, expDigStepDlyM1D);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expMmodeMeasGainM1D);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test non-scalar values of VI.StartMeasure, type:VI_MEASURE_I, mode:VI_MEASURE_AVERAGE and VI_MEASURE_SAMPLES");
      {
        const int numTests(miTestCases.size());
        const int numPins(pins.GetNumPins());
        int idxTest(0);
        std::ostringstream ss;
        while (idxTest <= numTests) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_I, Non-Scalar";
          subTestHeader(ss.str(), 3);

          VIMeasureModeM1D measModeM1D(numPins);
          FloatM1D measRangeM1D(numPins);
          FloatM1D delayM1D(numPins);
          UnsignedM1D samplesM1D(numPins);
          UnsignedM1D avgCountM1D(numPins);
          UnsignedM1D expDigCsrCountM1D(numPins);
          UnsignedM1D expDigAvgCountM1D(numPins);
          UnsignedM1D expDigStepDlyM1D(numPins);
          UnsignedM1D expFmodeIrangeM1D(numPins);
          for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            SITE site(siteItr.GetValue());
            for (int idxPin(0); idxPin < numPins; ++idxPin) {
              const auto& testCase(miTestCases[idxTest % numTests]); // loop through test case repeatedly in sequence
              ss.str("");
              ss.clear();
              ss << "  " << (++idxTest)
                << ", Range:" << testCase.miRange
                << ", Samples:" << testCase.samples
                << ", Delay:" << testCase.delay
                << ", SamplesAverageCount:" << testCase.avgCount;
              subTestHeader(ss.str(), 3);
              measModeM1D      [site][idxPin] = ((idxPin % 2 == 0) ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE);
              measRangeM1D     [site][idxPin] = testCase.miRange;
              delayM1D         [site][idxPin] = testCase.delay;
              samplesM1D       [site][idxPin] = testCase.samples;
              avgCountM1D      [site][idxPin] = testCase.avgCount;
              expDigCsrCountM1D[site][idxPin] = testCase.expDIG_CSR_COUNT;
              expDigAvgCountM1D[site][idxPin] = testCase.expDIG_AVG_COUNT;
              expDigStepDlyM1D [site][idxPin] = testCase.expDIG_STEP_DLY;
              expFmodeIrangeM1D[site][idxPin] = testCase.expCH_FMODE_IRANGE;
            }
          }

          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, measModeM1D, measRangeM1D, samplesM1D, delayM1D, avgCountM1D));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_I, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, measModeM1D, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, delayM1D, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measRangeM1D, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, samplesM1D, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, avgCountM1D, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MI);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, expDigCsrCountM1D);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, expDigStepDlyM1D);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expFmodeIrangeM1D);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test non-scalar values of VI.StartMeasure, type:VI_MEASURE_V_I, mode:VI_MEASURE_AVERAGE and VI_MEASURE_SAMPLES");
      {
        const unsigned numMvTests(mvTestCases.size());
        const unsigned numMiTests(miTestCases.size());
        const int numPins(pins.GetNumPins());
        int idxTest(0);
        std::ostringstream ss;
        while (idxTest <= numMvTests) {
          ss.str("");
          ss.clear();
          ss << "Subtest VI.StartMeasure, VI_MEASURE_V, Non-Scalar";
          subTestHeader(ss.str(), 3);

          VIMeasureModeM1D measModeM1D(numPins);
          FloatM1D measVRangeM1D(numPins);
          FloatM1D measIRangeM1D(numPins);
          FloatM1D delayM1D(numPins);
          UnsignedM1D samplesM1D(numPins);
          UnsignedM1D avgCountM1D(numPins);
          UnsignedM1D expDigCsrCountM1D(numPins);
          UnsignedM1D expDigAvgCountM1D(numPins);
          UnsignedM1D expDigStepDlyM1D(numPins);
          UnsignedM1D expMmodeMeasGainM1D(numPins);
          UnsignedM1D expFmodeIrangeM1D(numPins);
          for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            SITE site(siteItr.GetValue());
            for (int idxPin(0); idxPin < numPins; ++idxPin) {
              const auto& testCase(mvTestCases[idxTest % numMvTests]); // loop through test case repeatedly in sequence
              const auto& miTestCase(miTestCases[idxTest % numMiTests]);
              ss.str("");
              ss.clear();
              ss << "  " << (++idxTest)
                << ", Range:" << testCase.mvRange
                << ", Samples:" << testCase.samples
                << ", Delay:" << testCase.delay
                << ", SamplesAverageCount:" << testCase.avgCount;
              subTestHeader(ss.str(), 3);
              measModeM1D        [site][idxPin] = ((idxPin % 2 == 0) ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES);
              measVRangeM1D      [site][idxPin] = testCase.mvRange;
              measIRangeM1D      [site][idxPin] = miTestCase.miRange;
              delayM1D           [site][idxPin] = testCase.delay;
              samplesM1D         [site][idxPin] = testCase.samples;
              avgCountM1D        [site][idxPin] = testCase.avgCount;
              expDigCsrCountM1D  [site][idxPin] = testCase.expDIG_CSR_COUNT;
              expDigAvgCountM1D  [site][idxPin] = testCase.expDIG_AVG_COUNT;
              expDigStepDlyM1D   [site][idxPin] = testCase.expDIG_STEP_DLY;
              expMmodeMeasGainM1D[site][idxPin] = testCase.expCH_MMODE_MEAS_GAIN;
              expFmodeIrangeM1D  [site][idxPin] = miTestCase.expCH_FMODE_IRANGE;
            }
          }

          VERBOSE(VI.SetMeasureIRange(pins, measIRangeM1D));
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V_I, measModeM1D, measVRangeM1D, samplesM1D, delayM1D, avgCountM1D));

          VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V_I, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, measModeM1D, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, delayM1D, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measVRangeM1D, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measIRangeM1D, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, samplesM1D, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, avgCountM1D, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDIG_CSR_ARM);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDIG_CSR_EN_for_MVI);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, expDigCsrCountM1D);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, expDigStepDlyM1D);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expMmodeMeasGainM1D);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expFmodeIrangeM1D);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Site loop test of VI.StartMeasure, type:VI_MEASURE_V, mode:VI_MEASURE_AVERAGE and VI_MEASURE_SAMPLES");
      {
        Sites savedSites(ActiveSites);
        const int numPins(pins.GetNumPins());
        VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_AVERAGE);
        FloatM1D measRangeM1D(numPins, HCVI_MEASURE_VRANGE_DEF);
        FloatM1D delayM1D(numPins, HCVI_MEASURE_DELAY_DEF);
        UnsignedM1D samplesM1D(numPins, HCVI_MEASURE_SAMPLES_DEF);
        UnsignedM1D avgCountM1D(numPins, HCVI_SAMPLES_AVG_COUNT_DEF);
        VIMeasureTypeM1D expMeasTypeM1D(numPins, VI_MEASURE_V);
        UnsignedM1D expDigCsrArmM1D(numPins, DIG_CSR_ARM_RESET);
        UnsignedM1D expDigCsrEnM1D(numPins, DIG_CSR_EN_RESET);
        UnsignedM1D expDigCsrCountM1D(numPins, DIG_CSR_COUNT_RESET);
        UnsignedM1D expDigAvgCountM1D(numPins, DIG_AVG_COUNT_RESET);
        UnsignedM1D expDigStepDlyM1D(numPins, DIG_STEP_DLY_RESET);
        UnsignedM1D expMmodeMeasGainM1D(numPins, CH_MMODE_MEAS_GAIN_RESET);

        // Set up measurement for all pins using the default parameters
        subTestHeader("Set up measurement for all pins using the default parameters", 3);
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF, HCVI_SAMPLES_AVG_COUNT_DEF));
        VERBOSE(VI.ClearMeasurements(pins));
        if (isSim()) {
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::Register &reg(hwc.getRegister());
          const utl_IPinML ipins(UTL_GetInternalPinML(pins));
          for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) {
            const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
            reg.setResource(rsrcItem);
            reg.write(DIG_CSR, DIG_CSR_ARM_WE | DIG_CSR_EN_WE | DIG_CSR_TR_WE);
          }
        }

        unsigned idx(0);
        const unsigned numTests(mvTestCases.size());
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr, ++idx) {
          SITE site(*sItr);
          const auto& testCase(mvTestCases[idx % numTests]);
          std::ostringstream stm;
          stm << "Site:" << site
              << ", mode:" << VI_MEASURE_SAMPLES
              << ", Range:" << testCase.mvRange
              << ", Samples:" << testCase.samples
              << ", Delay:" << testCase.delay
              << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(stm.str(), 3);

          // Set this site only
          RunTime.SetActiveSites(site);
          expMeasTypeM1D     [site] = VI_MEASURE_V;
          measModeM1D        [site] = VI_MEASURE_SAMPLES;
          measRangeM1D       [site] = testCase.mvRange;
          delayM1D           [site] = testCase.delay;
          samplesM1D         [site] = testCase.samples;
          avgCountM1D        [site] = testCase.avgCount;
          expDigCsrArmM1D    [site] = expDIG_CSR_ARM;
          expDigCsrEnM1D     [site] = expDIG_CSR_EN_for_MV;
          expDigCsrCountM1D  [site] = testCase.expDIG_CSR_COUNT;
          expDigAvgCountM1D  [site] = testCase.expDIG_AVG_COUNT;
          expDigStepDlyM1D   [site] = testCase.expDIG_STEP_DLY;
          expMmodeMeasGainM1D[site] = testCase.expCH_MMODE_MEAS_GAIN;
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, measModeM1D, measRangeM1D, samplesM1D, delayM1D, avgCountM1D));

          // Check all sites
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_EQUAL(pins, expMeasTypeM1D, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, measModeM1D, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, delayM1D, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measRangeM1D, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, samplesM1D, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, avgCountM1D, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDigCsrArmM1D);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDigCsrEnM1D);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, expDigCsrCountM1D);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, expDigStepDlyM1D);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expMmodeMeasGainM1D);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Site loop test of VI.StartMeasure, type:VI_MEASURE_I, mode:VI_MEASURE_AVERAGE and VI_MEASURE_SAMPLES");
      {
        Sites savedSites(ActiveSites);
        const int numPins(pins.GetNumPins());
        VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_AVERAGE);
        FloatM1D measRangeM1D(numPins, HCVI_MEASURE_IRANGE_DEF);
        FloatM1D delayM1D(numPins, HCVI_MEASURE_DELAY_DEF);
        UnsignedM1D samplesM1D(numPins, HCVI_MEASURE_SAMPLES_DEF);
        UnsignedM1D avgCountM1D(numPins, HCVI_SAMPLES_AVG_COUNT_DEF);
        VIMeasureTypeM1D expMeasTypeM1D(numPins, VI_MEASURE_V);
        UnsignedM1D expDigCsrArmM1D(numPins, DIG_CSR_ARM_RESET);
        UnsignedM1D expDigCsrEnM1D(numPins, DIG_CSR_EN_RESET);
        UnsignedM1D expDigCsrCountM1D(numPins, DIG_CSR_COUNT_RESET);
        UnsignedM1D expDigAvgCountM1D(numPins, DIG_AVG_COUNT_RESET);
        UnsignedM1D expDigStepDlyM1D(numPins, DIG_STEP_DLY_RESET);
        UnsignedM1D expFmodeIrangeM1D(numPins, CH_FMODE_I_RANGE_RESET);

        // Set up measurement for all pins using the default parameters
        subTestHeader("Set up measurement for all pins using the default parameters", 3);
        VERBOSE(VI.SetMeasureIRange(pins, HCVI_MEASURE_IRANGE_DEF));
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF, HCVI_SAMPLES_AVG_COUNT_DEF));
        VERBOSE(VI.ClearMeasurements(pins));
        if (isSim()) {
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::Register &reg(hwc.getRegister());
          const utl_IPinML ipins(UTL_GetInternalPinML(pins));
          for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) {
            const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
            reg.setResource(rsrcItem);
            reg.write(DIG_CSR, DIG_CSR_ARM_WE | DIG_CSR_EN_WE | DIG_CSR_TR_WE);
          }
        }

        unsigned idx(0);
        const unsigned numTests(miTestCases.size());
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr, ++idx) {
          SITE site(*sItr);
          const auto& testCase(miTestCases[idx % numTests]);
          const VI_MEASURE_MODE measMode((idx % 2 == 0) ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE);
          std::ostringstream stm;
          stm << "Site:" << site
              << ", mode:" << VI_MEASURE_SAMPLES
              << ", Range:" << testCase.miRange
              << ", Samples:" << testCase.samples
              << ", Delay:" << testCase.delay
              << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(stm.str(), 3);

          // Set this site only
          RunTime.SetActiveSites(site);
          expMeasTypeM1D   [site] = VI_MEASURE_I;
          measModeM1D      [site] = VI_MEASURE_SAMPLES;
          measRangeM1D     [site] = testCase.miRange;
          delayM1D         [site] = testCase.delay;
          samplesM1D       [site] = testCase.samples;
          avgCountM1D      [site] = testCase.avgCount;
          expDigCsrArmM1D  [site] = expDIG_CSR_ARM;
          expDigCsrEnM1D   [site] = expDIG_CSR_EN_for_MI;
          expDigCsrCountM1D[site] = testCase.expDIG_CSR_COUNT;
          expDigAvgCountM1D[site] = testCase.expDIG_AVG_COUNT;
          expDigStepDlyM1D [site] = testCase.expDIG_STEP_DLY;
          expFmodeIrangeM1D[site] = testCase.expCH_FMODE_IRANGE;
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, measModeM1D, measRangeM1D, samplesM1D, delayM1D, avgCountM1D));

          // Check all sites
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_EQUAL(pins, expMeasTypeM1D, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, measModeM1D, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, delayM1D, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measRangeM1D, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, samplesM1D, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, avgCountM1D, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDigCsrArmM1D);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDigCsrEnM1D);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, expDigCsrCountM1D);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, expDigStepDlyM1D);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expFmodeIrangeM1D);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Site loop test of VI.StartMeasure, type:VI_MEASURE_V_I, mode:VI_MEASURE_AVERAGE and VI_MEASURE_SAMPLES");
      {
        Sites savedSites(ActiveSites);
        const int numPins(pins.GetNumPins());
        VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_AVERAGE);
        FloatM1D measVRangeM1D(numPins, HCVI_MEASURE_VRANGE_DEF);
        FloatM1D measIRangeM1D(numPins, HCVI_MEASURE_IRANGE_DEF);
        FloatM1D delayM1D(numPins, HCVI_MEASURE_DELAY_DEF);
        UnsignedM1D samplesM1D(numPins, HCVI_MEASURE_SAMPLES_DEF);
        UnsignedM1D avgCountM1D(numPins, HCVI_SAMPLES_AVG_COUNT_DEF);
        VIMeasureTypeM1D expMeasTypeM1D(numPins, VI_MEASURE_V);
        UnsignedM1D expDigCsrArmM1D(numPins, DIG_CSR_ARM_RESET);
        UnsignedM1D expDigCsrEnM1D(numPins, DIG_CSR_EN_RESET);
        UnsignedM1D expDigCsrCountM1D(numPins, DIG_CSR_COUNT_RESET);
        UnsignedM1D expDigAvgCountM1D(numPins, DIG_AVG_COUNT_RESET);
        UnsignedM1D expDigStepDlyM1D(numPins, DIG_STEP_DLY_RESET);
        UnsignedM1D expMmodeMeasGainM1D(numPins, CH_MMODE_MEAS_GAIN_RESET);
        UnsignedM1D expFmodeIrangeM1D(numPins, CH_FMODE_I_RANGE_RESET);

        // Set up measurement for all pins using the default parameters
        subTestHeader("Set up measurement for all pins using the default parameters", 3);
        VERBOSE(VI.SetMeasureIRange(pins, HCVI_MEASURE_IRANGE_DEF));
        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_DEF, HCVI_MEASURE_DELAY_DEF, HCVI_SAMPLES_AVG_COUNT_DEF));
        VERBOSE(VI.ClearMeasurements(pins));
        if (isSim()) {
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::Register &reg(hwc.getRegister());
          const utl_IPinML ipins(UTL_GetInternalPinML(pins));
          for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) {
            const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
            reg.setResource(rsrcItem);
            reg.write(DIG_CSR, DIG_CSR_ARM_WE | DIG_CSR_EN_WE | DIG_CSR_TR_WE);
          }
        }

        unsigned idx(0);
        const unsigned numMvTests(mvTestCases.size());
        const unsigned numMiTests(miTestCases.size());
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr, ++idx) {
          SITE site(*sItr);
          const auto& testCase(mvTestCases[idx % numMvTests]);
          const auto& miTestCase(miTestCases[idx % numMiTests]);
          std::ostringstream stm;
          stm << "Site:" << site
              << ", mode:" << VI_MEASURE_SAMPLES
              << ", Range:" << testCase.mvRange
              << ", Samples:" << testCase.samples
              << ", Delay:" << testCase.delay
              << ", SamplesAverageCount:" << testCase.avgCount;
          subTestHeader(stm.str(), 3);

          // Set this site only
          RunTime.SetActiveSites(site);
          expMeasTypeM1D     [site] = VI_MEASURE_V_I;
          measModeM1D        [site] = VI_MEASURE_SAMPLES;
          measVRangeM1D      [site] = testCase.mvRange;
          measIRangeM1D      [site] = miTestCase.miRange;
          delayM1D           [site] = testCase.delay;
          samplesM1D         [site] = testCase.samples;
          avgCountM1D        [site] = testCase.avgCount;
          expDigCsrArmM1D    [site] = expDIG_CSR_ARM;
          expDigCsrEnM1D     [site] = expDIG_CSR_EN_for_MVI;
          expDigCsrCountM1D  [site] = testCase.expDIG_CSR_COUNT;
          expDigAvgCountM1D  [site] = testCase.expDIG_AVG_COUNT;
          expDigStepDlyM1D   [site] = testCase.expDIG_STEP_DLY;
          expMmodeMeasGainM1D[site] = testCase.expCH_MMODE_MEAS_GAIN;
          expFmodeIrangeM1D  [site] = miTestCase.expCH_FMODE_IRANGE;
          VERBOSE(VI.SetMeasureIRange(pins, measIRangeM1D));
          VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V_I, measModeM1D, measVRangeM1D, samplesM1D, delayM1D, avgCountM1D));

          // Check all sites
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_EQUAL(pins, expMeasTypeM1D, VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, measModeM1D, VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, delayM1D, VI.GetMeasureDelay(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measVRangeM1D, VI.GetMeasureVRange(pins), 0.0);
          VERBOSE_CHECK_CLOSE(pins, measIRangeM1D, VI.GetMeasureIRange(pins), 0.0);
          VERBOSE_CHECK_EQUAL(pins, samplesM1D, VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, avgCountM1D, VI.GetSamplesAverageCount(pins));

          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDigCsrArmM1D);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_EN, DIG_CSR_EN_OFFSET, expDigCsrEnM1D);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDIG_CSR_TRE);
          CHECK_REGISTER(pins, DIG_CSR, DIG_CSR_COUNT, DIG_CSR_COUNT_OFFSET, expDigCsrCountM1D);
          CHECK_REGISTER(pins, DIG_AVG, DIG_AVG_COUNT, DIG_AVG_COUNT_OFFSET, expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_STEP, DIG_STEP_DLY, DIG_STEP_DLY_OFFSET, expDigStepDlyM1D);
          CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expMmodeMeasGainM1D);
          CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, expFmodeIrangeM1D);

          FloatM1D resultM1D;
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureAverage(pins, resultM1D, invalidMeasureValue));
          VERBOSE(VI.ReadMeasureSamples(pins, resultM2D, invalidMeasureValue));
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM1D, 0.0);
          VERBOSE_CHECK_CLOSE(pins, invalidMeasureValue, resultM2D, 0.0);
          VERBOSE(VI.ClearMeasurements(pins));
        }
      }

      subTestHeader("Test InitializeMeasure");
      {
        Sites savedSites(ActiveSites);
        const int numPins(pins.GetNumPins());

        const VI_MEASURE_TYPE userMeasType(VI_MEASURE_I);
        const VI_MEASURE_MODE userMeasMode(VI_MEASURE_SAMPLES);
        const VI_ACCURACY_MODE userMeasAccuracyMode(VI_ACCURACY_LOW);
        constexpr double userInvalidMeasValue(999.0);
        constexpr double userFVRange(10.0);
        constexpr double userFIRange(50.0e-3);
        constexpr double userMVRange(25.0);
        constexpr double userMIRange(50.0e-3);
        constexpr unsigned userMeasSamples(3);
        constexpr unsigned userSamplesAvgCount(100);
        constexpr double userMeasDelay(66.6e-6);
        constexpr unsigned userMmodeMeasGain(1);  // 25V
        constexpr unsigned userFmodeIRange(4);    // 50mA
        constexpr unsigned expMmodeMeasGain(2);   // 10V
        constexpr unsigned expFmodeIRange(4);     // 50mA

        // Setup for non-default measurement values
        VERBOSE(VI.SetInvalidMeasureValue(pins, userInvalidMeasValue));
        VERBOSE(VI.SetAccuracy(pins, userMeasAccuracyMode));
        VERBOSE(VI.ForceV(pins, userFVRange));
        VERBOSE(VI.SetMeasureVRange(pins, userMVRange));
        VERBOSE(VI.StartMeasure(pins, userMeasType, userMeasMode, userMIRange, userMeasSamples, userMeasDelay, userSamplesAvgCount));

        // Expected cache values before InitMeasure (non-default)
        VIMeasureTypeM1D expMeasType(numPins, userMeasType);
        VIMeasureModeM1D expMeasMode(numPins, userMeasMode);
        FloatM1D expMVRange(numPins, userMVRange);
        FloatM1D expMIRange(numPins, userMIRange);
        FloatM1D expMeasDelay(numPins, userMeasDelay);
        FloatM1D expInvalidMeasValue(numPins, userInvalidMeasValue);
        UnsignedM1D expMeasSamples(numPins, userMeasSamples);
        UnsignedM1D expSamplesAvgCount(numPins, userSamplesAvgCount);
        EnumM1D<VI_ACCURACY_MODE> expAccuracy(numPins, userMeasAccuracyMode);

        // Expected register values before InitMeasure (non-default)
        UnsignedM1D expDigStepDlyM1D   (numPins, 6610);
        UnsignedM1D expDigAvgCountM1D  (numPins, userSamplesAvgCount - 1);
        UnsignedM1D expDigCsrCountM1D  (numPins, userMeasSamples);
        UnsignedM1D expMmodeMeasGainM1D(numPins, userMmodeMeasGain);
        UnsignedM1D expFmodeIrangeM1D  (numPins, userFmodeIRange);

        // Check cache values before InitMeasure
        VERBOSE_CHECK_EQUAL(pins, expMeasType,         VI.GetMeasureType(pins));
        VERBOSE_CHECK_EQUAL(pins, expMeasMode,         VI.GetMeasureMode(pins));
        VERBOSE_CHECK_CLOSE(pins, expMVRange,          VI.GetMeasureVRange(pins),       PRECISION);
        VERBOSE_CHECK_CLOSE(pins, expMIRange,          VI.GetMeasureIRange(pins),       PRECISION);
        VERBOSE_CHECK_CLOSE(pins, expMeasDelay,        VI.GetMeasureDelay(pins),        PRECISION);
        VERBOSE_CHECK_CLOSE(pins, expInvalidMeasValue, VI.GetInvalidMeasureValue(pins), PRECISION);
        VERBOSE_CHECK_EQUAL(pins, expMeasSamples,      VI.GetMeasureSamples(pins));
        VERBOSE_CHECK_EQUAL(pins, expSamplesAvgCount,  VI.GetSamplesAverageCount(pins));
        VERBOSE_CHECK_EQUAL(pins, expAccuracy,         VI.GetAccuracy(pins));
        // TODO: Check for LastMeasureVValue and LastMeasureIValue

        // Check register values before InitMeasure
        CHECK_REGISTER(pins, DIG_STEP,  DIG_STEP_DLY,       DIG_STEP_DLY_OFFSET,       expDigStepDlyM1D);
        CHECK_REGISTER(pins, DIG_AVG,   DIG_AVG_COUNT,      DIG_AVG_COUNT_OFFSET,      expDigAvgCountM1D);
        CHECK_REGISTER(pins, DIG_CSR,   DIG_CSR_COUNT,      DIG_CSR_COUNT_OFFSET,      expDigCsrCountM1D);
        CHECK_REGISTER(pins, CH_MMODE,  CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expMmodeMeasGainM1D);
        CHECK_REGISTER(pins, CH_FMODE,  CH_FMODE_I_RANGE,   CH_FMODE_I_RANGE_OFFSET,   expFmodeIrangeM1D);

        // Site-loop
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(*sItr);

          // Enable this site only
          RunTime.SetActiveSites(site);

          // Expected cache values after InitMeasure
          expMeasType         [site] = HCVI_MEASURE_TYPE_DEF;
          expMeasMode         [site] = HCVI_MEASURE_MODE_DEF;
          expMVRange          [site] = userFVRange;
          expMIRange          [site] = userFIRange;
          expMeasDelay        [site] = HCVI_MEASURE_DELAY_DEF;
          expInvalidMeasValue [site] = UTL_FAIL_VALUE;
          expMeasSamples      [site] = HCVI_MEASURE_SAMPLES_DEF;
          expSamplesAvgCount  [site] = HCVI_SAMPLES_AVG_COUNT_DEF;
          expAccuracy         [site] = HCVI_ACCURACY_MODE_DEF;

          // Expected register values after InitMeasure
          expDigStepDlyM1D   [site] = DIG_STEP_DLY_RESET;
          expDigAvgCountM1D  [site] = DIG_AVG_COUNT_RESET;
          expDigCsrCountM1D  [site] = DIG_CSR_COUNT_RESET;
          expMmodeMeasGainM1D[site] = expMmodeMeasGain;
          expFmodeIrangeM1D  [site] = expFmodeIRange;

          VERBOSE(VI.InitializeMeasure(pins));

          // Enable all sites
          RunTime.SetActiveSites(savedSites);

          // Check cache values for all sites
          VERBOSE_CHECK_EQUAL(pins, expMeasType,         VI.GetMeasureType(pins));
          VERBOSE_CHECK_EQUAL(pins, expMeasMode,         VI.GetMeasureMode(pins));
          VERBOSE_CHECK_CLOSE(pins, expMVRange,          VI.GetMeasureVRange(pins),       PRECISION);
          VERBOSE_CHECK_CLOSE(pins, expMIRange,          VI.GetMeasureIRange(pins),       PRECISION);
          VERBOSE_CHECK_CLOSE(pins, expMeasDelay,        VI.GetMeasureDelay(pins),        PRECISION);
          VERBOSE_CHECK_CLOSE(pins, expInvalidMeasValue, VI.GetInvalidMeasureValue(pins), PRECISION);
          VERBOSE_CHECK_EQUAL(pins, expMeasSamples,      VI.GetMeasureSamples(pins));
          VERBOSE_CHECK_EQUAL(pins, expSamplesAvgCount,  VI.GetSamplesAverageCount(pins));
          VERBOSE_CHECK_EQUAL(pins, expAccuracy,         VI.GetAccuracy(pins));
          // TODO: Check for LastMeasureVValue and LastMeasureIValue

          // Check register values for all sites
          CHECK_REGISTER(pins, DIG_STEP,  DIG_STEP_DLY,       DIG_STEP_DLY_OFFSET,       expDigStepDlyM1D);
          CHECK_REGISTER(pins, DIG_AVG,   DIG_AVG_COUNT,      DIG_AVG_COUNT_OFFSET,      expDigAvgCountM1D);
          CHECK_REGISTER(pins, DIG_CSR,   DIG_CSR_COUNT,      DIG_CSR_COUNT_OFFSET,      expDigCsrCountM1D);
          CHECK_REGISTER(pins, CH_MMODE,  CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expMmodeMeasGainM1D);
          CHECK_REGISTER(pins, CH_FMODE,  CH_FMODE_I_RANGE,   CH_FMODE_I_RANGE_OFFSET,   expFmodeIrangeM1D);
        }
      }

      subTestHeader("Restore Defaults");
      {
        VERBOSE(VI.ForceV(pins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
        VERBOSE(VI.SetMeasureVRange(pins, HCVI_MVRANGE_DEF)); // Reset measureVRange value to default
        VERBOSE(VI.SetClampsV(pins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
        VERBOSE(VI.SetMeasureIRange(pins, HCVI_IRANGE_DEF)); // Reset IRange value to default
        VERBOSE(VI.SetClampsI(pins, HCVI_IRANGE_DEF)); // Reset clamp value to default
      }
    }
  }
}

TEST(WaveformTrigger)
{
  PrintTestName(IsWaveformTrigger);

  constexpr double PI(M_PI);
  subTestHeader("Define and delete waveforms");
  {
    const StringS wf1("wf1");
    const StringS wf2("wf2");
    const StringS wf3("wf3");
    const StringS wf4("wf4");
    const StringS wf5("wf5");
    const StringS wf6("wf6");
    const StringS wf7("wf7");
    const StringS wf8("wf8");

    // VI.DefineRampWaveform(Waveform, Pins, StartLevel, StopLevel, Samples);
    // VI.DefineRampWaveform(Waveform, Pins, StartLevel, StopLevel, Samples, ForceType);
    // VI.DefineSineWaveform(Waveform, Pins, Amplitude, Offset, Frequency, Phase, Samples);
    // VI.DefineSineWaveform(Waveform, Pins, Amplitude, Offset, Frequency, Phase, Samples, ForceType);
    // VI.DefineTriangleWaveform(Waveform, Pins, StartLevel, PeakLevel, Samples);
    // VI.DefineTriangleWaveform(Waveform, Pins, StartLevel, PeakLevel, Samples, ForceType);
    // VI.DefineWaveform(Waveform, Pins);
    // VI.DefineWaveform(Waveform, Pins, ForceType);
    const PinM testPin1A("pin1a");
    const PinM testPin2A("pin2a");
    const PinM testPin3A("pin3a");
    const PinM testPin4A("pin4a");
    const PinM testPin1B("pin1b");
    const PinM testPin2B("pin2b");
    const PinM testPin3B("pin3b");
    const PinM testPin4B("pin4b");
    const PinML testPins(testPin1A + testPin2A + testPin3A + testPin4A + testPin1B + testPin2B + testPin3B + testPin4B);

    subTestHeader("Define and delete waveforms one by one");
    {
      VERBOSE(VI.DefineRampWaveform(wf1, testPins, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.DefineRampWaveform(wf2, testPins, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
      VERBOSE(VI.DefineSineWaveform(wf3, testPins, HCVI_WAVEFORM_RANGE_DEF, 0.0, 1000.0, 0.0, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.DefineSineWaveform(wf4, testPins, HCVI_WAVEFORM_RANGE_DEF, 0.0, 1000.0, 0.0, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
      VERBOSE(VI.DefineTriangleWaveform(wf5, testPins, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.DefineTriangleWaveform(wf6, testPins, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
      VERBOSE(VI.DefineWaveform(wf7, testPins));
      VERBOSE(VI.DefineWaveform(wf8, testPins, VI_FORCE_V));

      auto checkWaveformNames = [&] (const int expectedSize) {
        for (int pinIndex(0); pinIndex < testPins.GetNumPins(); pinIndex++) {
          const PinM &testPin(testPins[pinIndex]);
          const StringS1D wfNames(VI.GetWaveformNames(testPin));
          const int numWfNames = wfNames.GetSize();

          VERBOSE_CHECK(expectedSize == numWfNames);
          switch (numWfNames) {
            case 8 : VERBOSE_CHECK_EQUAL(testPin, wf1, wfNames[7]);
            case 7 : VERBOSE_CHECK_EQUAL(testPin, wf2, wfNames[6]);
            case 6 : VERBOSE_CHECK_EQUAL(testPin, wf3, wfNames[5]);
            case 5 : VERBOSE_CHECK_EQUAL(testPin, wf4, wfNames[4]);
            case 4 : VERBOSE_CHECK_EQUAL(testPin, wf5, wfNames[3]);
            case 3 : VERBOSE_CHECK_EQUAL(testPin, wf6, wfNames[2]);
            case 2 : VERBOSE_CHECK_EQUAL(testPin, wf7, wfNames[1]);
            case 1 : VERBOSE_CHECK_EQUAL(testPin, wf8, wfNames[0]);
            default: break;
          }
        }
      };

      checkWaveformNames(8);
      VERBOSE(VI.LoadWaveform(wf1));
      VERBOSE(VI.DeleteWaveform(wf1));
      checkWaveformNames(7);
      VERBOSE(VI.LoadWaveform(wf2));
      VERBOSE(VI.DeleteWaveform(wf2));
      checkWaveformNames(6);
      VERBOSE(VI.LoadWaveform(wf3));
      VERBOSE(VI.DeleteWaveform(wf3));
      checkWaveformNames(5);
      VERBOSE(VI.LoadWaveform(wf4));
      VERBOSE(VI.DeleteWaveform(wf4));
      checkWaveformNames(4);
      VERBOSE(VI.LoadWaveform(wf5));
      VERBOSE(VI.DeleteWaveform(wf5));
      checkWaveformNames(3);
      VERBOSE(VI.LoadWaveform(wf6));
      VERBOSE(VI.DeleteWaveform(wf6));
      checkWaveformNames(2);
      VERBOSE(VI.LoadWaveform(wf7, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, 0)));
      VERBOSE(VI.DeleteWaveform(wf7));
      checkWaveformNames(1);
      VERBOSE(VI.LoadWaveform(wf8, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, 0)));
      VERBOSE(VI.DeleteWaveform(wf8));
      checkWaveformNames(0);
    }

    subTestHeader("Define waveforms on different pin groups and then delete all");
    {
      VERBOSE(VI.DefineRampWaveform(wf1, testPin1A, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.DefineRampWaveform(wf2, testPin2A, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
      VERBOSE(VI.DefineSineWaveform(wf3, testPin3A, HCVI_WAVEFORM_RANGE_DEF, 0.0, 1000.0, 0.0, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.DefineSineWaveform(wf4, testPin4A, HCVI_WAVEFORM_RANGE_DEF, 0.0, 1000.0, 0.0, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
      VERBOSE(VI.DefineTriangleWaveform(wf5, testPin1B, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
      VERBOSE(VI.DefineTriangleWaveform(wf6, testPin2B, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN, VI_FORCE_V));
      VERBOSE(VI.DefineWaveform(wf7, testPin3B));
      VERBOSE(VI.DefineWaveform(wf8, testPin4B, VI_FORCE_V));

      VERBOSE_CHECK_EQUAL(testPins[0], wf1, VI.GetWaveformNames(testPins[0])[0]);
      VERBOSE_CHECK_EQUAL(testPins[1], wf2, VI.GetWaveformNames(testPins[1])[0]);
      VERBOSE_CHECK_EQUAL(testPins[2], wf3, VI.GetWaveformNames(testPins[2])[0]);
      VERBOSE_CHECK_EQUAL(testPins[3], wf4, VI.GetWaveformNames(testPins[3])[0]);
      VERBOSE_CHECK_EQUAL(testPins[4], wf5, VI.GetWaveformNames(testPins[4])[0]);
      VERBOSE_CHECK_EQUAL(testPins[5], wf6, VI.GetWaveformNames(testPins[5])[0]);
      VERBOSE_CHECK_EQUAL(testPins[6], wf7, VI.GetWaveformNames(testPins[6])[0]);
      VERBOSE_CHECK_EQUAL(testPins[7], wf8, VI.GetWaveformNames(testPins[7])[0]);
      VERBOSE(VI.LoadWaveform(wf1));
      VERBOSE(VI.LoadWaveform(wf2));
      VERBOSE(VI.LoadWaveform(wf3));
      VERBOSE(VI.LoadWaveform(wf4));
      VERBOSE(VI.LoadWaveform(wf5));
      VERBOSE(VI.LoadWaveform(wf6));
      VERBOSE(VI.LoadWaveform(wf7, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, 0)));
      VERBOSE(VI.LoadWaveform(wf8, FloatS1D(HCVI_WF_SAMPLE_POINTS_MIN, 0)));
      VERBOSE(VI.DeleteAllWaveforms());
      for (int pinIndex(0); pinIndex < testPins.GetNumPins(); pinIndex++) {
        VERBOSE_CHECK_EQUAL(testPins[pinIndex], UnsignedM(0), VI.GetWaveformNames(testPins[pinIndex]).GetSize());
      }
    }
  }

  const StringS SyncRefTrigOutShared1ToallVi("SyncRefTrigOutShared1ToallVi");
  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());

  const StringS DEFAULT_SYNC_REF("");
  const StringS SYNC_REF_START("SyncRefTrigOutShared1ToallVi");
  const StringS SYNC_REF_STEP("SyncRefTrigOutShared1ToallVi");

  typedef ArbitraryWaveform::WFData WFData;
  auto genData = [] (double start, double end, unsigned size) -> WFData {
    std::vector<double> vals(1, start);
    const double minVal(std::min(start, end));
    const double maxVal(std::max(start, end));

    const double step = (end - start) / (size - 1);
    double val = start;
    for (unsigned i(1); i < size; ++i) {
      val += step;
      vals.push_back(val);
    }
    return WFData{vals, minVal, maxVal};
  };

  //for FV, rails depend on the sample value
  WFData wfDataFV1 = genData(0.0, 3.0, 10);     // VI_RAILS_BALANCED
  WFData wfDataFV2 = genData(-2.5, 2.5, 50);    // VI_RAILS_BALANCED
  WFData wfDataFV3 = genData(5.0, -5.0, 100);   // VI_RAILS_BALANCED
  WFData wfDataFV4 = genData(-20.0, 20.0, 200); // VI_RAILS_BALANCED
  WFData wfDataFV5 = genData(-30.0, 1.0, 1000); // VI_RAILS_NEGATIVE
  WFData wfDataFV6 = genData(2.0, 50.0, 1000);  // VI_RAILS_POSITIVE
  WFData wfDataFV7 = genData(-50.0, -30.0, 10); // VI_RAILS_NEGATIVE
  WFData wfDataFI1 = genData(-4e-6, 4e-6, 100);
  WFData wfDataFI2 = genData(0, 25e-6, 50);
  WFData wfDataFI3 = genData(100e-6, 300e-6, 100);
  WFData wfDataFI4 = genData(-20e-3, 20e-3, 200);
  WFData wfDataFI5 = genData(-20, 20, 1000); // VI_RAILS_HIGH_CURRENT

  struct RuntimeTest {
    PinML pins;
    VITriggerTypeS triggerType;
    StringS syncRef;
    int gangFactor;

    RuntimeTest(const PinML &pins)
      : pins(pins), triggerType(UTL_VOID_VALUE), syncRef(""), gangFactor(1) {}

    RuntimeTest(const PinML &pins, int gangFactor)
      : pins(pins), triggerType(UTL_VOID_VALUE), syncRef(""), gangFactor(gangFactor) {}

    RuntimeTest(const PinML &pins, VITriggerTypeS triggerType, const StringS &syncRef, int gangFactor = 1)
      : pins(pins), triggerType(triggerType), syncRef(syncRef), gangFactor(gangFactor) {}

    std::string print() const {
      std::ostringstream stm;
      stm << "pins," << pins;
      if (triggerType == VI_TRIGGER_START || triggerType == VI_TRIGGER_STEP) {
        stm << ", triggerType," << triggerType << ", syncRef," << syncRef;
      }
      if (gangFactor != 1) {
        stm << ", gangFactor," << gangFactor;
      }
      return stm.str();
    }
  };

  struct WaveformTest {
    VIWaveformTypeS type;
    StringS name;
    VIForceTypeS forceType;
    double forceValue;
    double range;
    unsigned samples;
    unsigned loopCount;
    double sampleRate;
    double startLevel;

    WaveformTest(VIWaveformTypeS type, const StringS &name, VIForceTypeS forceType, double forceValue, double range, unsigned samples, unsigned loopCount, double sampleRate, double startLevel)
      : type(type), name(name), forceType(forceType), forceValue(forceValue), range(range), samples(samples), loopCount(loopCount), sampleRate(sampleRate), startLevel(startLevel) {}

    virtual Waveform *create(const RuntimeTest &runtimeTest) const = 0;
  };
  struct RampWaveformTest : public WaveformTest {
    double endLevel;

    RampWaveformTest(const StringS &name, VIForceTypeS forceType, double forceValue, double range, unsigned samples, unsigned loopCount, double sampleRate, double startLevel, double endLevel)
      : WaveformTest(VI_WAVEFORM_RAMP, name, forceType, forceValue, range, samples, loopCount, sampleRate, startLevel), endLevel(endLevel) {}

    virtual Waveform *create(const RuntimeTest &runtimeTest) const override {
      const int multiplier((forceType == VI_FORCE_I) ? runtimeTest.gangFactor : 1);
      return new RampWaveform(name, runtimeTest.pins, startLevel, endLevel, samples, loopCount, forceValue, range, sampleRate, forceType, runtimeTest.triggerType, runtimeTest.syncRef, multiplier);
    }
  };
  struct TriangleWaveformTest : public WaveformTest {
    double peakLevel;

    TriangleWaveformTest(const StringS &name, VIForceTypeS forceType, double forceValue, double range, unsigned samples, unsigned loopCount, double sampleRate, double startLevel, double peakLevel)
      : WaveformTest(VI_WAVEFORM_TRIANGLE, name, forceType, forceValue, range, samples, loopCount, sampleRate, startLevel), peakLevel(peakLevel) {}

    virtual Waveform *create(const RuntimeTest &runtimeTest) const override {
      const int multiplier((forceType == VI_FORCE_I) ? runtimeTest.gangFactor : 1);
      return new TriangleWaveform(name, runtimeTest.pins, startLevel, peakLevel, samples, loopCount, forceValue, range, sampleRate, forceType, runtimeTest.triggerType, runtimeTest.syncRef, multiplier);
    }
  };
  struct ArbitraryWaveformTest : public WaveformTest {
    WFData data;

    ArbitraryWaveformTest(const StringS &name, VIForceTypeS forceType, double forceValue, double range, unsigned samples, unsigned loopCount, double sampleRate, const WFData &data)
      : WaveformTest(VI_WAVEFORM_ARBITRARY, name, forceType, forceValue, range, samples, loopCount, sampleRate, 0.0), data(data) {}

    virtual Waveform *create(const RuntimeTest &runtimeTest) const override {
      const int multiplier((forceType == VI_FORCE_I) ? runtimeTest.gangFactor : 1);
      return new ArbitraryWaveform(name, runtimeTest.pins, data, samples, loopCount, forceValue, range, sampleRate, forceType, runtimeTest.triggerType, runtimeTest.syncRef, multiplier);
    }
  };
  struct SineWaveformTest : public WaveformTest {
    double amplitude;
    double offset;
    double frequency;
    double phase;

    SineWaveformTest(const StringS &name, VIForceTypeS forceType, double forceValue, double range, unsigned samples, unsigned loopCount, double amplitude, double offset, double frequency, double phase)
      : WaveformTest(VI_WAVEFORM_SINE, name, forceType, forceValue, range, samples, loopCount, 0.0, 0.0), amplitude(amplitude), offset(offset), frequency(frequency), phase(phase) {}

    virtual Waveform *create(const RuntimeTest &runtimeTest) const override {
      const int multiplier((forceType == VI_FORCE_I) ? runtimeTest.gangFactor : 1);
      return new SineWaveform(name, runtimeTest.pins, amplitude, offset, frequency, phase, samples, loopCount, forceValue, range, forceType, runtimeTest.triggerType, runtimeTest.syncRef, multiplier);
    }
  };

  auto createRampWf = [] (const StringS &name, const VIForceTypeS forceType, double forceValue, double range, double startLevel, double stopLevel, const unsigned samples, const unsigned loopCount, const double sampleRate) -> shared_ptr<WaveformTest> {
    return std::make_shared<RampWaveformTest>(RampWaveformTest(name, forceType, forceValue, range, samples, loopCount, sampleRate, startLevel, stopLevel));
  };
  auto createTriangleWf = [] (const StringS &name, const VIForceTypeS forceType, const double forceValue, const double range, const double startLevel, const double peakLevel, const unsigned samples, const unsigned loopCount, const double sampleRate) -> shared_ptr<WaveformTest> {
    return std::make_shared<TriangleWaveformTest>(TriangleWaveformTest(name, forceType, forceValue, range, samples, loopCount, sampleRate, startLevel, peakLevel));
  };
  auto createArbitraryWf = [] (const StringS &name, const VIForceTypeS forceType, double forceValue, double range, const WFData &data, const unsigned samples, const unsigned loopCount, const double sampleRate) -> shared_ptr<WaveformTest> {
    return std::make_shared<ArbitraryWaveformTest>(ArbitraryWaveformTest(name, forceType, forceValue, range, samples, loopCount, sampleRate, data));
  };
  auto createSineWf = [] (const StringS &name, const VIForceTypeS forceType, double forceValue, double range, const double amplitude, const double offset, const double frequency, const double phase, const unsigned samples, const unsigned loopCount) -> shared_ptr<WaveformTest> {
    return std::make_shared<SineWaveformTest>(SineWaveformTest(name, forceType, forceValue, range, samples, loopCount, amplitude, offset, frequency, phase));
  };

  std::vector<std::shared_ptr<WaveformTest>> const testWaveforms = {
    // RampWaveform:  name |  forceType | forceValue |  range | start |   stop | samples | loopCount | sampleRate |
    createRampWf( "rampFV1",  VI_FORCE_V,         2.5,     2.5,    1.0,    -0.5,        2,          0,      250000),
    createRampWf( "rampFV2",  VI_FORCE_V,         5.0,     5.0,   -5.0,     5.0,    65535,       8191,        4000),
    createRampWf( "rampFV3",  VI_FORCE_V,        10.0,    10.0,    9.0,     3.0,      100,       2000,      250000),
    createRampWf( "rampFV4",  VI_FORCE_V,        25.0,    25.0,   25.0,     2.0,     5000,     262144,       10000),
    createRampWf( "rampFV5",  VI_FORCE_V,        60.0,    60.0,   48.0,     2.0,     5000,     262144,       10000),
    createRampWf( "rampFI1",  VI_FORCE_I,         0.0,    5e-6,  -5e-6,    5e-6,    65535,       8191,        4000),
    createRampWf( "rampFI2",  VI_FORCE_I,         0.0,   50e-6,  40e-6,   10e-6,      100,       2000,      250000),
    createRampWf( "rampFI3",  VI_FORCE_I,         0.0,  500e-6, 450e-6, -100e-6,     2500,       5000,      5.9604),
    createRampWf( "rampFI4",  VI_FORCE_I,         0.0,    5e-3,   1e-3,   -1e-3,    65535,     262144,       10000),
    createRampWf( "rampFI5",  VI_FORCE_I,         0.0,   50e-3,  20e-3,   40e-3,    10000,      13500,       40000),
    createRampWf( "rampFI6",  VI_FORCE_I,         0.0,  500e-3, 450e-3, -250e-3,     1000,          0,        2500),
    createRampWf( "rampFI7",  VI_FORCE_I,         0.0,     5.0,   -3.0,     2.0,        2,          0,           0),
    createRampWf( "rampFI8",  VI_FORCE_I,         0.0,    30.0,  -30.0,    30.0,       20,         10,           0), // VI_RAILS_HIGH_CURRENT
    // TriangleWaveform:     name | forceType | forceValue | range | start |   peak | samples | loopCount | sampleRate |
    createTriangleWf("triangleFV1", VI_FORCE_V,         2.5,    2.5,    1.0,    -0.5,        2,          0,      250000),
    createTriangleWf("triangleFV2", VI_FORCE_V,         5.0,    5.0,   -5.0,     5.0,    65536,       8191,        4000),
    createTriangleWf("triangleFV3", VI_FORCE_V,        10.0,   10.0,    9.0,     3.0,      100,       2000,      250000),
    createTriangleWf("triangleFV4", VI_FORCE_V,        25.0,   25.0,   25.0,    20.0,    65534,       5000,      5.9604),
    createTriangleWf("triangleFV5", VI_FORCE_V,        60.0,   60.0,   48.0,     2.0,     5000,     262144,       10000),
    createTriangleWf("triangleFI1", VI_FORCE_I,         0.0,   5e-6,  -5e-6,    5e-6,    65536,       8191,        4000),
    createTriangleWf("triangleFI2", VI_FORCE_I,         0.0,  50e-6,  40e-6,   10e-6,      100,       2000,      250000),
    createTriangleWf("triangleFI3", VI_FORCE_I,         0.0, 500e-6, 450e-6, -100e-6,     2500,       5000,      5.9604),
    createTriangleWf("triangleFI4", VI_FORCE_I,         0.0,   5e-3,   1e-3,   -1e-3,    65534,     262144,       10000),
    createTriangleWf("triangleFI5", VI_FORCE_I,         0.0,  50e-3,  20e-3,   40e-3,    10000,      13500,       40000),
    createTriangleWf("triangleFI6", VI_FORCE_I,         0.0, 500e-3, 450e-3, -250e-3,     1000,          0,        2500),
    createTriangleWf("triangleFI7", VI_FORCE_I,         0.0,    5.0,   -3.0,     2.0,        2,          0,           0),
    createTriangleWf("triangleFI8", VI_FORCE_I,       -30.0,   30.0,  -30.0,    30.0,       20,          0,           0), // VI_RAILS_HIGH_CURRENT
    // ArbitraryWaveform:      name | forceType | forceValue | range |     data | samples | loopCount | sampleRate |
    createArbitraryWf("arbitraryFV1", VI_FORCE_V,           0,   10.0, wfDataFV1,       10,          0,          10),
    createArbitraryWf("arbitraryFV2", VI_FORCE_V,          -1,    2.5, wfDataFV2,       50,          5,         100),
    createArbitraryWf("arbitraryFV3", VI_FORCE_V,           0,    5.0, wfDataFV3,      100,         10,        1000),
    createArbitraryWf("arbitraryFV4", VI_FORCE_V,           0,   25.0, wfDataFV4,      200,        100,         100),
    createArbitraryWf("arbitraryFV5", VI_FORCE_V,           0,   60.0, wfDataFV5,     1000,       1000,         500),
    createArbitraryWf("arbitraryFI1", VI_FORCE_I,           0,   5e-6, wfDataFI1,      100,      10000,          10),
    createArbitraryWf("arbitraryFI2", VI_FORCE_I,           0,  25e-6, wfDataFI2,       50,     200000,         100),
    createArbitraryWf("arbitraryFI3", VI_FORCE_I,           0, 500e-6, wfDataFI3,      100,        100,        1000),
    createArbitraryWf("arbitraryFI4", VI_FORCE_I,           0,  50e-3, wfDataFI4,      200,       1000,       10000),
    createArbitraryWf("arbitraryFI5", VI_FORCE_I,           0,   30.0, wfDataFI5,     1000,      10000,      100000), // VI_RAILS_HIGH_CURRENT
    // SineWaveform: name |  forceType | forceValue | range | amplitude | offset | frequency | phase | samples | loopCount |
    createSineWf("sineFV1",  VI_FORCE_V,           0,    2.5,        1.5,       0,          2,      0,        4,          0),
    createSineWf("sineFV2",  VI_FORCE_V,           0,    2.5,        1.5,       1,          2,      0,      256,          0),
    createSineWf("sineFV3",  VI_FORCE_V,           0,    5.0,        3.5,       0,          7,     PI,      512,          0),
    createSineWf("sineFV4",  VI_FORCE_V,           0,   25.0,       15.0,       0,          2,   PI/2,     1024,          3),
    createSineWf("sineFV5",  VI_FORCE_V,           0,   25.0,       15.0,       0,          2,   PI/2,      700,          3),
    createSineWf("sineFV6",  VI_FORCE_V,           0,   60.0,       30.0,    30.0,       1950,   PI/2,      128,          3),
    createSineWf("sineFI1",  VI_FORCE_I,           0,   5e-6,     2.5e-6,       0,          2,      0,        4,          0),
    createSineWf("sineFI2",  VI_FORCE_I,           0,  50e-6,      20e-6,   10e-6,          2,      0,      256,          0),
    createSineWf("sineFI3",  VI_FORCE_I,           0, 500e-6,     300e-6,       0,          7,     PI,      512,          0),
    createSineWf("sineFI4",  VI_FORCE_I,           0,   5e-3,       1e-3,       0,          2,   PI/2,     1024,          3),
    createSineWf("sineFI5",  VI_FORCE_I,           0,  50e-3,      10e-3,       0,          2,   PI/2,      700,          3),
    createSineWf("sineFI6",  VI_FORCE_I,           0, 500e-3,        0.4,       0,       1950,   PI/2,      128,          3),
    createSineWf("sineFI7",  VI_FORCE_I,           0,   20.0,       15.0,     2.0,       1950,   PI/2,      128,          3), // VI_RAILS_HIGH_CURRENT
  };
  const unsigned numTestWaveforms = testWaveforms.size();

  subTestHeader("WaveformTrigger");
  {
    const PinML pins1("pin1a");
    const PinML pins2("pin2b");
    const PinML pins3("pin3ab");
    const PinML pins4("pin4a");
    const PinML testPins(pins1 + pins2 + pins3 + pins4);
    std::vector<RuntimeTest> runtimeTests = {
      { pins1            },
      { pins2            },
      { pins3            },
      { pins4            },
      { pins1+pins2      },
      { pins1+pins3      },
      { pins1+pins4      },
      { pins2+pins3      },
      { pins2+pins4      },
      { pins3+pins4      },
      { pins1+pins2+pins3},
      { pins2+pins3+pins4},
      { pins2+pins3+pins4},
    };
    const unsigned numRuntimeTests = runtimeTests.size();
    unsigned idxRuntimeTest = 0;

    VERBOSE(VI.EnableAutomaticRails(testPins));
    for (const auto &testWaveform : testWaveforms) {
      const RuntimeTest &runtimeTest = runtimeTests[idxRuntimeTest % numRuntimeTests];
      ++idxRuntimeTest;

      std::shared_ptr<Waveform> waveform(testWaveform->create(runtimeTest));
      std::ostringstream stm;
      stm << "Subtest of WaveformTrigger: " << waveform->print() << ", " << runtimeTest.print() << std::endl;
      subTestHeader(stm.str(), 3);

      waveform->setup();
      waveform->checkCache();
      waveform->select();
      VERBOSE(VI.PrepareWaveform());
      waveform->checkRegisterAfterPrepare();
      waveform->start();
      waveform->checkRegisterAfterStart();
      waveform->stop();
      waveform->checkRegisterAfterStop();
      waveform->deleteWf();
      VERBOSE(VI.Gate(waveform->getPins(), VI_GATE_OFF_LOZ));
      VERBOSE(VI.Initialize(waveform->getPins()));
    }
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
  }

  subTestHeader("WaveformTrigger, ganging configuration");
  {
    const PinML pins1("pin1a");
    const PinML pins2("pin2b");
    const PinML pins3("pin3ab");
    const PinML pins4("pin4a");
    const PinML testPins(pins1 + pins2 + pins3 + pins4);
    std::vector<RuntimeTest> runtimeTests = {
      { pins1, 2 },
      { pins3, 2 },
      { pins1, 3 },
      { pins1, 4 },
    };
    const unsigned numRuntimeTests = runtimeTests.size();
    unsigned idxRuntimeTest = 0;

    VI.EnableAutomaticRails(testPins);
    for (const auto &testWaveform : testWaveforms) {
      const RuntimeTest &runtimeTest = runtimeTests[idxRuntimeTest % numRuntimeTests];
      ++idxRuntimeTest;

      std::shared_ptr<Waveform> waveform(testWaveform->create(runtimeTest));
      std::ostringstream stm;
      stm << "Subtest of WaveformTrigger: " << waveform->print() << ", " << runtimeTest.print() << std::endl;
      subTestHeader(stm.str(), 3);

      const int multiplier = runtimeTest.gangFactor;
      if (multiplier > 1) {
        VERBOSE(VI.SetConfig(waveform->getPins(), VI_CONFIG_PULSED, HCVI_CURRENT_MAX * multiplier, HCVI_VOLTAGE_MAX));
      }
      waveform->setup();
      waveform->checkCache();
      waveform->select();
      VERBOSE(VI.PrepareWaveform());
      waveform->checkRegisterAfterPrepare();
      waveform->start();
      waveform->checkRegisterAfterStart();
      waveform->stop();
      waveform->checkRegisterAfterStop();
      waveform->deleteWf();
      VERBOSE(VI.Gate(waveform->getPins(), VI_GATE_OFF_LOZ));
      if (multiplier > 1) {
        VERBOSE(VI.SetConfigIndependent(waveform->getPins()));
      }
      VERBOSE(VI.Initialize(waveform->getPins()));
    }
    // VERBOSE(VI.SetMeasureIRange(testPins, HCVI_CI_MAX_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF));
  }

  subTestHeader("WaveformTrigger, start different waveforms on different pins at the same time");
  {
    const PinML pins1("pin1a");
    const PinML pins2("pin2b");
    const PinML pins3("pin3ab");
    const PinML pins4("pin4a");
    const PinML testPins(pins1 + pins2 + pins3 + pins4);
    std::vector<RuntimeTest> runtimeTests = {
      { pins1 },
      { pins2 },
      { pins3 },
      { pins4 },
    };

    VI.EnableAutomaticRails(testPins);
    for (unsigned idxWaveformTest = 0; idxWaveformTest < numTestWaveforms; ) {
      const auto &testWaveform1 = testWaveforms[(idxWaveformTest + 0) % numTestWaveforms];
      const auto &testWaveform2 = testWaveforms[(idxWaveformTest + 1) % numTestWaveforms];
      const auto &testWaveform3 = testWaveforms[(idxWaveformTest + 2) % numTestWaveforms];
      const auto &testWaveform4 = testWaveforms[(idxWaveformTest + 3) % numTestWaveforms];
      idxWaveformTest += 4;
      std::shared_ptr<Waveform> waveform1(testWaveform1->create(runtimeTests[0]));
      std::shared_ptr<Waveform> waveform2(testWaveform2->create(runtimeTests[1]));
      std::shared_ptr<Waveform> waveform3(testWaveform3->create(runtimeTests[2]));
      std::shared_ptr<Waveform> waveform4(testWaveform4->create(runtimeTests[3]));

      std::ostringstream stm;
      stm << "Subtest of WaveformTrigger, start different waveforms on different pins at the same time"
          << ", waveform1: " << waveform1->print() << ", " << runtimeTests[0].print()
          << ", waveform2: " << waveform2->print() << ", " << runtimeTests[1].print()
          << ", waveform3: " << waveform3->print() << ", " << runtimeTests[2].print()
          << ", waveform4: " << waveform4->print() << ", " << runtimeTests[3].print();
      subTestHeader(stm.str(), 3);

      waveform1->setup();
      waveform2->setup();
      waveform3->setup();
      waveform4->setup();
      waveform1->checkCache();
      waveform2->checkCache();
      waveform3->checkCache();
      waveform4->checkCache();
      waveform1->select();
      waveform2->select();
      waveform3->select();
      waveform4->select();
      VERBOSE(VI.PrepareWaveform());
      waveform1->checkRegisterAfterPrepare();
      waveform2->checkRegisterAfterPrepare();
      waveform3->checkRegisterAfterPrepare();
      waveform4->checkRegisterAfterPrepare();
      waveform1->start();
      waveform2->start();
      waveform3->start();
      waveform4->start();
      waveform1->checkRegisterAfterStart();
      waveform2->checkRegisterAfterStart();
      waveform3->checkRegisterAfterStart();
      waveform4->checkRegisterAfterStart();
      waveform1->stop();
      waveform2->stop();
      waveform3->stop();
      waveform4->stop();
      waveform1->checkRegisterAfterStop();
      waveform2->checkRegisterAfterStop();
      waveform3->checkRegisterAfterStop();
      waveform4->checkRegisterAfterStop();
      waveform1->deleteWf();
      waveform2->deleteWf();
      waveform3->deleteWf();
      waveform4->deleteWf();
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
  }

  subTestHeader("WaveformTrigger, start different waveforms on different sites at the same time");
  {
    const PinML pins1("pin1ab");
    const PinML pins2("pin2a");
    const PinML pins3("pin3b");
    const PinML pins4("pin4ab");
    const PinML testPins(pins1 + pins2 + pins3 + pins4);
    const Sites savedSites(ActiveSites);
    unsigned const numSites(savedSites.GetNumSites());
    const RuntimeTest runtimeTest(testPins);

    unsigned idxWaveformTest(0);
    VI.EnableAutomaticRails(testPins);
    for (unsigned idxWaveformTest = 0; idxWaveformTest < numTestWaveforms; idxWaveformTest += numSites) {
      std::vector<std::shared_ptr<Waveform>> waveforms;

      // select more than one arbitrary waveforms need to consider waveform data beginning location in memory when testing AWG_START values
      for (unsigned idxSite = 0; idxSite < numSites; ++idxSite) {
        const auto &testWaveform = testWaveforms[(idxWaveformTest + idxSite) % numTestWaveforms];
        std::shared_ptr<Waveform> waveform(testWaveform->create(runtimeTest));
        waveforms.push_back(waveform);
      }

      std::ostringstream stm;
      stm << "Subtest of WaveformTrigger, start different waveforms on different sites at the same time";
      for (unsigned idxSite = 0; idxSite < numSites; ++idxSite) {
        stm << ", Site_" << idxSite + 1 << ": " << waveforms[idxSite]->print();
      }
      subTestHeader(stm.str(), 3);

      // consider multiple waveforms are loaded to one channel, need to accumulate loaded size for proper AWG_START values
      unsigned loadedSize(0);
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        const unsigned idxSite = site - SITE_1;
        SiteSetRestore siteSetRestore(site);
        waveforms[idxSite]->setup();
        waveforms[idxSite]->checkCache();
        waveforms[idxSite]->select();
        VERBOSE(VI.PrepareWaveform());
        waveforms[idxSite]->checkRegisterAfterPrepare(loadedSize);
        loadedSize += waveforms[idxSite]->getLoadedSize();
      }

      // start()
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.StartWaveform(testPins));
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        const unsigned idxSite = site - SITE_1;
        SiteSetRestore siteSetRestore(site);
        waveforms[idxSite]->checkRegisterAfterStart();
      }

      // stop()
      VERBOSE(VI.StopWaveform(testPins));
      for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        const unsigned idxSite = site - SITE_1;
        SiteSetRestore siteSetRestore(site);
        waveforms[idxSite]->checkRegisterAfterStop();
      }

      VERBOSE(VI.DeleteAllWaveforms());
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

      // restore to default
      VERBOSE(VI.Initialize(testPins));
    }
  }

  // restore to default
  VERBOSE(VI.Force(allViA, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF));
  VERBOSE(VI.Force(allViA, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
  VERBOSE(VI.SetRailsV(allViA, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  VERBOSE(VI.EnableAutomaticRails(allViA));
}

TEST(Triggers)
{
  PrintTestName(IsTriggers);

  const StringS SyncRefTrigOutShared1ToallVi("SyncRefTrigOutShared1ToallVi");
  const PinML pinsA(allViA);
  const PinML pinsB(allViB);
  const PinML pinAB(allViAB);

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());

  const StringS  DEFAULT_SYNC_REF            ("");
  const unsigned SYNC_REF_START_DIG_CSR_TRE  (1);
  const unsigned SYNC_REF_START_DIG_STEP_STEP(0);
  const StringS  SYNC_REF_START              ("SyncRefTrigOutShared1ToallVi");
  const unsigned SYNC_REF_STEP_DIG_CSR_TRE   (1);
  const unsigned SYNC_REF_STEP_DIG_STEP_STEP (1);
  const StringS  SYNC_REF_STEP               ("SyncRefTrigOutShared1ToallVi");
  const PinML testPinSet[] = {pinsA, pinsB, pinAB};
  const VITriggerTypeS testTrigTypeSet[] = {VI_TRIGGER_START, VI_TRIGGER_STEP};

  subTestHeader("Measure triggers");
  {
    for (const auto& pins : testPinSet) {
      IntM1D digCsrTrStartIntM1D(pins.GetNumPins());
      UTL_GetSyncRefDestinationLine(SYNC_REF_START, pins, digCsrTrStartIntM1D);
      IntM1D digCsrTrStepIntM1D(pins.GetNumPins());
      UTL_GetSyncRefDestinationLine(SYNC_REF_STEP, pins, digCsrTrStepIntM1D);
      UnsignedM1D digCsrTrStartUnsignedM1D(pins.GetNumPins());
      UnsignedM1D digCsrTrStepUnsignedM1D(pins.GetNumPins());

      utl_IPinML iPins(UTL_GetInternalPinML(pins));
      utl_IPinMLIter pinItr(iPins.Begin());
      utl_IRIntM1DIter digCsrTrStartIntM1DItr(digCsrTrStartIntM1D, pinItr);
      utl_IRIntM1DIter digCsrTrStepIntM1DItr (digCsrTrStepIntM1D , pinItr);
      utl_IRWUnsignedM1DIter digCsrTrStartUnsignedM1DItr(digCsrTrStartUnsignedM1D, pinItr);
      utl_IRWUnsignedM1DIter digCsrTrStepUnsignedM1DItr (digCsrTrStepUnsignedM1D , pinItr);
      for (; !pinItr.End(); ++pinItr) {
          *digCsrTrStartUnsignedM1DItr = *digCsrTrStartIntM1DItr;
          *digCsrTrStepUnsignedM1DItr  = *digCsrTrStepIntM1DItr;
      }

      for (const auto& trigType : testTrigTypeSet) {
        const VITriggerTypeS otherTrigType(trigType == VI_TRIGGER_STEP ? VI_TRIGGER_START : VI_TRIGGER_STEP);
        const unsigned    EXPECTED_DIG_CSR_TRE  (trigType == VI_TRIGGER_STEP ? SYNC_REF_STEP_DIG_CSR_TRE   : SYNC_REF_START_DIG_CSR_TRE);
        const unsigned    EXPECTED_DIG_STEP_STEP(trigType == VI_TRIGGER_STEP ? SYNC_REF_STEP_DIG_STEP_STEP : SYNC_REF_START_DIG_STEP_STEP);
        const StringS     EXPECTED_SYNC_REF     (trigType == VI_TRIGGER_STEP ? SYNC_REF_STEP               : SYNC_REF_START);
        const UnsignedM1D EXPECTED_DIG_CSR_TR   (trigType == VI_TRIGGER_STEP ? digCsrTrStepUnsignedM1D     : digCsrTrStartUnsignedM1D );

        // checking the default state
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,      VI.GetMeasureTriggerConnectState(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,      VI.GetMeasureTriggerConnectState(pins, otherTrigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetMeasureTriggerSyncRef(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetMeasureTriggerSyncRef(pins, otherTrigType)));

        VERBOSE(VI.ConnectMeasureTrigger(pins, trigType, EXPECTED_SYNC_REF));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON       , VI.GetMeasureTriggerConnectState(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF      , VI.GetMeasureTriggerConnectState(pins, otherTrigType)));
        VERBOSE_CHECK(checkEqual(pins, EXPECTED_SYNC_REF, VI.GetMeasureTriggerSyncRef(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF , VI.GetMeasureTriggerSyncRef(pins, otherTrigType)));

        auto TestMeasureFunctionCalls = [&](const PinML& testPins, std::function<void()> measureFunction, bool isStartMeasure=true) {
          if (isStartMeasure) {
              VERBOSE(VI.ClearMeasurements(testPins));
              measureFunction();
              VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, EXPECTED_DIG_CSR_TRE));
              VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR , DIG_CSR_TR_OFFSET , EXPECTED_DIG_CSR_TR));
              VERBOSE_CHECK(checkRegister(testPins, DIG_STEP_REG_NAME, DIG_STEP, DIG_STEP_STEP, DIG_STEP_STEP_OFFSET, EXPECTED_DIG_STEP_STEP));
          }
          else {
              measureFunction();
              VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, {
                  {DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, 0},
                  {DIG_CSR_TR , DIG_CSR_TR_OFFSET , 0}
              }));
          }
        };

        FloatM1D resultM1D;
        FloatM2D resultM2D;
        FloatM1D simResultM1D(UTL_VOID);
        FloatM2D simResultM2D(UTL_VOID);
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.MeasureVAverage(pins, resultM1D, simResultM1D)); }, false);
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.MeasureIAverage(pins, resultM1D, simResultM1D)); }, false);
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.MeasureVSamples(pins, resultM2D, simResultM2D)); }, false);
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.MeasureISamples(pins, resultM2D, simResultM2D)); }, false);
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V  , VI_MEASURE_AVERAGE)); });
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V  , VI_MEASURE_SAMPLES)); });
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I  , VI_MEASURE_AVERAGE)); });
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I  , VI_MEASURE_SAMPLES)); });
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE)); });
        TestMeasureFunctionCalls(pins, [&]() { VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES)); });

        VERBOSE(VI.DisconnectMeasureTrigger(pins, trigType));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF     , VI.GetMeasureTriggerConnectState(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetMeasureTriggerSyncRef     (pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF     , VI.GetMeasureTriggerConnectState(pins, otherTrigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetMeasureTriggerSyncRef     (pins, otherTrigType)));
        VERBOSE_CHECK(checkRegister(pins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, DIG_CSR_TRE_RESET));
      } // end of loop trigger type start/step
    } // end of loop pinsA/B
  } // end of Measure triggers

  subTestHeader("Source triggers");
  {
    for (const auto& pins : testPinSet) {
      for (const auto& trigType : testTrigTypeSet) {
        const VITriggerTypeS otherTrigType    (trigType == VI_TRIGGER_STEP ? VI_TRIGGER_START : VI_TRIGGER_STEP);
        const StringS        expSyncRef(trigType == VI_TRIGGER_STEP ? SYNC_REF_STEP    : SYNC_REF_START);
        const unsigned       expTrigVal(trigType == VI_TRIGGER_STEP ? 2 : 1);

        // checking the default state
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,      VI.GetSourceTriggerConnectState(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,      VI.GetSourceTriggerConnectState(pins, otherTrigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetSourceTriggerSyncRef(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetSourceTriggerSyncRef(pins, otherTrigType)));

        VERBOSE(VI.ConnectSourceTrigger(pins, trigType, expSyncRef));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON       , VI.GetSourceTriggerConnectState(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF      , VI.GetSourceTriggerConnectState(pins, otherTrigType)));
        VERBOSE_CHECK(checkEqual(pins, expSyncRef       , VI.GetSourceTriggerSyncRef(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF , VI.GetSourceTriggerSyncRef(pins, otherTrigType)));

        VERBOSE(VI.DefineRampWaveform("rampWf", pins, 0, HCVI_WAVEFORM_RANGE_DEF, HCVI_WF_SAMPLE_POINTS_MIN));
        VERBOSE(VI.LoadWaveform("rampWf"));
        VERBOSE(VI.SetWaveformLoopCount("rampWf", 0));
        VERBOSE(VI.SelectWaveform("rampWf", pins));
        VERBOSE(VI.PrepareWaveform());
        VERBOSE(VI.Gate(pins, VI_GATE_ON));
        VERBOSE(VI.StartWaveform(pins));

        VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, expTrigVal));

        VERBOSE(VI.StopWaveform(pins));
        VERBOSE(VI.DeleteAllWaveforms());

        VERBOSE(VI.DisconnectSourceTrigger(pins, trigType));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF     , VI.GetSourceTriggerConnectState(pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetSourceTriggerSyncRef     (pins, trigType)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF     , VI.GetSourceTriggerConnectState(pins, otherTrigType)));
        VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetSourceTriggerSyncRef     (pins, otherTrigType)));
        VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      } // end of loop trigger type start/step
    } // end of loop pinsA/B
  } // end of Source triggers
}

//------------------------------------------------------------------------------
// Check Miscellaneous
//------------------------------------------------------------------------------
TEST(Miscellaneous)
{
  PrintTestName(IsMiscellaneous);

  const PinM pin1a("pin1a");
  const PinML pinsA(allViA);
  const PinML pinsB(allViB);
  const PinML pinAB(allViAB);
  const PinML pins(allVi);
  const unsigned numPins(pins.GetNumPins());

  auto calculateRDac = [] (double value, const VI_RAILS_MODE railsMode, const double irange = 5.0, const double gain = 1.0, const double offset = 0) -> unsigned int {
    constexpr double HCVI_RAILS_VOLTAGE_SHIFT(9.0);
    constexpr double RAILSV_BAL_SEPARATION_MIN(20.0);
    double hwRailsVal(0.0);
    if (value < 0) {
      value *= -1.0;
    }
    switch (railsMode) {
    case VI_RAILS_BALANCED:
    case VI_RAILS_HIGH_CURRENT:
      hwRailsVal = value + HCVI_RAILS_VOLTAGE_SHIFT;

      // maintain rails separation for IRange 5uA to 50mA
      if (irange <= 50e-3 && hwRailsVal < RAILSV_BAL_SEPARATION_MIN)
        hwRailsVal = RAILSV_BAL_SEPARATION_MIN;

      break;
    case VI_RAILS_POSITIVE:
    case VI_RAILS_NEGATIVE:
      hwRailsVal = (value + HCVI_RAILS_VOLTAGE_SHIFT) / 2;
      break;
    }

      hwRailsVal = (hwRailsVal - offset) * gain;

    unsigned int regVal((RDAC_DATA_POS + 1) * (45.9 - hwRailsVal) / 37.7);
    return (regVal & RDAC_DATA_POS) == regVal ? regVal : RDAC_DATA_POS;
  };

  subTestHeader("GetConstraints");
  {
    // TODO: modify this and related tests when the ganging support is ready
    const double gang(1.0);

    FloatS1D fmin, fmax;
    UnsignedS1D umin, umax;

    // Config
    // TODO: enable when ConfigV and ConfigI are implemented
    // subTestHeader("Config", 3);
    // VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin));
    // VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MIN, fmin, 0.0);
    // VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MAX, fmax, 0.0);

    // VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin));
    // VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MIN * gang, fmin, 0.0);
    // VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MAX * gang, fmax, 0.0);

    // Connect
    // TODO: enable when Gate Time is implemented
    // subTestHeader("Connect", 3);
    // VERBOSE(VI.GetConstraints(pins, VI_CONSTR_GATE_TIME, fmax, fmin));
    // VERBOSE_CHECK_CLOSE(pins, HCVI_GATE_TIME_MIN, fmin, 0.0);
    // VERBOSE_CHECK_CLOSE(pins, HCVI_GATE_TIME_MAX, fmax, 0.0);

    // Clamps
    subTestHeader("Clamps", 3);
    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MIN, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, 0.0, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, 0.0, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MAX, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MIN * gang, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, 0.0, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, 0.0, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MAX * gang, fmax, 0.0);

    // Force
    subTestHeader("Force", 3);
    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MIN, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MAX, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MIN * gang, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MAX * gang, fmax, 0.0);

    // Measure
    subTestHeader("Measure", 3);
    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MIN, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_VOLTAGE_MAX, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MIN * gang, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_CURRENT_MAX * gang, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin));
    VERBOSE_CHECK_EQUAL(pins, HCVI_MEASURE_SAMPLES_MIN, umin);
    VERBOSE_CHECK_EQUAL(pins, HCVI_MEASURE_SAMPLES_MAX, umax);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_MEASURE_DELAY_MIN, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_MEASURE_DELAY_MAX, fmax, 0.0);

    // Ammeter and Load Compensation
    subTestHeader("Ammeter and Load Compensation", 3);
    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_BANDWIDTH_FREQUENCY, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_BANDWIDTH_MIN, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_BANDWIDTHI_MAX, fmax, 0.0);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CLOAD, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, 0.0, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, DBL_MAX, fmax, 0.0);

    // Waveform
    subTestHeader("Waveform", 3);
    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, umax, umin));
    VERBOSE_CHECK_EQUAL(pins, HCVI_WAVEFORM_LOOP_COUNT_MIN, umin);
    VERBOSE_CHECK_EQUAL(pins, HCVI_WAVEFORM_LOOP_COUNT_MAX, umax);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, umax, umin));
    VERBOSE_CHECK_EQUAL(pins, HCVI_WF_SAMPLE_POINTS_MIN, umin);
    VERBOSE_CHECK_EQUAL(pins, HCVI_WF_SAMPLE_POINTS_MAX, umax);

    VERBOSE(VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin));
    VERBOSE_CHECK_CLOSE(pins, HCVI_WF_SRATE_MIN, fmin, 0.0);
    VERBOSE_CHECK_CLOSE(pins, HCVI_WF_SRATE_MAX, fmax, 0.0);
  }

  subTestHeader("Rails");
  {
    static constexpr unsigned int RAIL_MISC_RAIL_SW_A_SPLIT(0);
    static constexpr unsigned int RAIL_MISC_RAIL_SW_A_POS(1);
    static constexpr unsigned int RAIL_MISC_RAIL_SW_A_NEG(2);

    subTestHeader("Rails test of balanced with auto mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_BALANCED);
      const double railsVmax(HCVI_RAILSV_BAL_MAX - 0.1);
      const double railsVmin(HCVI_RAILSV_BAL_MIN + 0.1);
      const double expRailsVmax(HCVI_RAILSV_BAL_MAX - 0.1);
      const double expRailsVmin(HCVI_RAILSV_BAL_MIN + 0.1);
      const unsigned int expRdacDataPos(calculateRDac(expRailsVmax, railsMode));
      const unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, railsMode));
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_SPLIT));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of balanced maximum rails with auto mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_BALANCED);
      const double railsVmax(HCVI_RAILSV_BAL_MAX);
      const double railsVmin(HCVI_RAILSV_BAL_MIN);
      const double expRailsVmax(HCVI_RAILSV_BAL_MAX);
      const double expRailsVmin(HCVI_RAILSV_BAL_MIN);
      const unsigned int expRdacDataPos(calculateRDac(expRailsVmax, railsMode));
      const unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, railsMode));
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_SPLIT));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of positive with auto mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_POSITIVE);
      const double railsVmax(HCVI_RAILSV_POS_MAX - 0.1);
      const double railsVmin(HCVI_RAILSV_POS_MIN + 0.1);
      const double expRailsVmax(HCVI_RAILSV_POS_MAX - 0.1);
      const double expRailsVmin(HCVI_RAILSV_POS_MIN + 0.1);
      const unsigned int expRdacDataPos(calculateRDac(expRailsVmax, railsMode));
      const unsigned int expRdacDataNeg(expRdacDataPos);
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_POS));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of positive maximum rails with auto mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_POSITIVE);
      const double railsVmax(HCVI_RAILSV_POS_MAX);
      const double railsVmin(HCVI_RAILSV_POS_MIN);
      const double expRailsVmax(HCVI_RAILSV_POS_MAX);
      const double expRailsVmin(HCVI_RAILSV_POS_MIN);
      const unsigned int expRdacDataPos(calculateRDac(expRailsVmax, railsMode));
      const unsigned int expRdacDataNeg(expRdacDataPos);
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_POS));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of negative with auto mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_NEGATIVE);
      const double railsVmax(HCVI_RAILSV_NEG_MAX - 0.1);
      const double railsVmin(HCVI_RAILSV_NEG_MIN + 0.1);
      const double expRailsVmax(HCVI_RAILSV_NEG_MAX - 0.1);
      const double expRailsVmin(HCVI_RAILSV_NEG_MIN + 0.1);
      const unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, railsMode));
      const unsigned int expRdacDataPos(expRdacDataNeg);
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_NEG));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of negative maximum rails with auto mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_NEGATIVE);
      const double railsVmax(HCVI_RAILSV_NEG_MAX);
      const double railsVmin(HCVI_RAILSV_NEG_MIN);
      const double expRailsVmax(HCVI_RAILSV_NEG_MAX);
      const double expRailsVmin(HCVI_RAILSV_NEG_MIN);
      const unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, railsMode));
      const unsigned int expRdacDataPos(expRdacDataNeg);
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_NEG));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of balanced with manual mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_BALANCED);
      const double railsVmax(HCVI_RAILSV_POS_MAX);
      const double railsVmin(HCVI_RAILSV_NEG_MIN);
      const double expRailsVmax(HCVI_RAILSV_BAL_MAX);
      const double expRailsVmin(HCVI_RAILSV_BAL_MIN);
      const unsigned int expRdacDataPos(calculateRDac(expRailsVmax, railsMode));
      const unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, railsMode));
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin, railsMode));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_SPLIT));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of positive with manual mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_POSITIVE);
      const double railsVmax(HCVI_RAILSV_BAL_MAX);
      const double railsVmin(HCVI_RAILSV_BAL_MIN);
      const double expRailsVmax(HCVI_RAILSV_POS_MAX);
      const double expRailsVmin(HCVI_RAILSV_POS_MIN);
      const unsigned int expRdacDataPos(calculateRDac(expRailsVmax, railsMode));
      const unsigned int expRdacDataNeg(expRdacDataPos);
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin, railsMode));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_POS));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("Rails test of negative with manual mode", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_NEGATIVE);
      const double railsVmax(HCVI_RAILSV_BAL_MAX);
      const double railsVmin(HCVI_RAILSV_BAL_MIN);
      const double expRailsVmax(HCVI_RAILSV_NEG_MAX);
      const double expRailsVmin(HCVI_RAILSV_NEG_MIN);
      const unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, railsMode));
      const unsigned int expRdacDataPos(expRdacDataNeg);
      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin, railsMode));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_NEG));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataNeg));
      VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));
    }

    subTestHeader("EnableAutomaticRails", 3);
    {
      struct TestStruct {
        double railsVmax;
        double railsVmin;
        double expRailsVmax;
        double expRailsVmin;
        VI_RAILS_MODE railsMode;
        unsigned expRailMiscSwA;
      };
      const std::vector<TestStruct> tests = {
        {HCVI_RAILSV_POS_MAX - 0.1, HCVI_RAILSV_POS_MIN + 0.1, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE, RAIL_MISC_RAIL_SW_A_POS},
        {HCVI_RAILSV_NEG_MAX - 0.1, HCVI_RAILSV_NEG_MIN + 0.1, HCVI_RAILSV_NEG_MAX, HCVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE, RAIL_MISC_RAIL_SW_A_NEG},
        {HCVI_RAILSV_BAL_MAX - 0.1, HCVI_RAILSV_BAL_MIN + 0.1, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED, RAIL_MISC_RAIL_SW_A_SPLIT}
      };

      for (const TestStruct &test : tests) {
        const VI_RAILS_MODE railsMode(test.railsMode);
        const double railsVmax(test.railsVmax);
        const double railsVmin(test.railsVmin);
        const double expRailsVmax(test.expRailsVmax);
        const double expRailsVmin(test.expRailsVmin);
        const unsigned int expRailMiscSwA(test.expRailMiscSwA);
        const unsigned int expRdacDataPos(calculateRDac(railsMode == VI_RAILS_NEGATIVE ? expRailsVmin : expRailsVmax, railsMode));
        const unsigned int expRdacDataNeg(calculateRDac(railsMode == VI_RAILS_POSITIVE ? expRailsVmax : expRailsVmin, railsMode));
        VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin, railsMode)); // disable auto rails and manual set to specific rails
        VERBOSE(VI.EnableAutomaticRails(pinsA)); // enable auto rails
        VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
        VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, expRailMiscSwA));
        VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
        VERBOSE_CHECK(checkRegister(pins, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));

        constexpr double posForceV(40.0);
        constexpr double negForceV(-40.0);
        constexpr double balForceV(10.0);
        const double expAutoPosMaxV = [&railsMode, &posForceV]() -> double {
          if (railsMode == VI_RAILS_POSITIVE) {
            return (posForceV < 0.0) ? 0.0 : std::max(posForceV, HCVI_RAILSV_POS_MAX); // grow rails range from current value if not enough
          }
          return (posForceV < 0.0) ? 0.0 : std::min(posForceV, HCVI_RAILSV_POS_MAX); // narrow rails range from limitations if possible
        } ();
        const double expAutoPosMinV = [&railsMode, &posForceV]() -> double {
          if (railsMode == VI_RAILS_POSITIVE) {
            return (posForceV > 0.0) ? 0.0 : std::min(posForceV, HCVI_RAILSV_POS_MIN); // grow rails range from current value if not enough
          }
          return (posForceV > 0.0) ? 0.0 : std::max(posForceV, HCVI_RAILSV_POS_MIN); // narrow rails range from limitations if possible
        } ();
        const double expAutoNegMaxV((negForceV < 0.0) ? 0.0 : std::min(negForceV, HCVI_RAILSV_NEG_MAX));
        const double expAutoNegMinV((negForceV > 0.0) ? 0.0 : std::max(negForceV, HCVI_RAILSV_NEG_MIN));
        const double expAutoBalMaxV((balForceV < 0.0) ? 0.0 : std::min(balForceV, HCVI_RAILSV_BAL_MAX));
        const double expAutoBalMinV((balForceV > 0.0) ? 0.0 : std::max(balForceV, HCVI_RAILSV_BAL_MIN));
        VERBOSE(VI.ForceV(pinsA, posForceV)); // positive rails
        VERBOSE_CHECK_EQUAL(pins, VI_RAILS_POSITIVE, VI.GetRailsMode(pins));
        VERBOSE_CHECK_CLOSE(pins, expAutoPosMaxV, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, expAutoPosMinV, VI.GetRailVmin(pins), 0.0);
        VERBOSE(VI.ForceV(pinsA, negForceV)); // negative rails
        VERBOSE_CHECK_EQUAL(pins, VI_RAILS_NEGATIVE, VI.GetRailsMode(pins));
        VERBOSE_CHECK_CLOSE(pins, expAutoNegMaxV, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, expAutoNegMinV, VI.GetRailVmin(pins), 0.0);
        VERBOSE(VI.ForceV(pinsA, balForceV)); // balanced rails
        VERBOSE_CHECK_EQUAL(pins, VI_RAILS_BALANCED, VI.GetRailsMode(pins));
        VERBOSE_CHECK_CLOSE(pins, expAutoBalMaxV, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, expAutoBalMinV, VI.GetRailVmin(pins), 0.0);
      }
      // restore, FV=0V, FVRange=2.5V, clampI=5mA
      VERBOSE(VI.Force(pinsA, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
      VERBOSE(VI.SetRailsV(pinsA, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(pinsA));
    }

    subTestHeader("Rails test of 30A Rails mode", 3);
    {
      // pos/neg/bal Rails mode to 30A Rails mode
      //   1. must be pulse mode
      //   2. FV: value <= 4.5V range
      //   3. AWG busy = 0

      // from 30A Rails mode to pos/neg/bal Rails mode
      //   1. FI: value <= 5.0A, clampV within Rails mode range
      //   2. FV: clampI within 5A, value within Rails mode range
      //   3. AWG busy = 0
      const std::vector<double> iRanges = {5.0e-6, 50.0e-6, 500.0e-6, 5.0e-3, 50.0e-3, 500.0e-3, 5.0, 30.0};
      unsigned idx(0);
      std::ostringstream stm;
      constexpr double expRailsVmax(HCVI_RAILSV_HC_MAX);
      constexpr double expRailsVmin(HCVI_RAILSV_HC_MIN);
      constexpr unsigned int expRdacDataPos(calculateRDac(expRailsVmax, VI_RAILS_BALANCED)); // using balanced mode for calculation
      constexpr unsigned int expRdacDataNeg(calculateRDac(expRailsVmin, VI_RAILS_BALANCED)); // using balanced mode for calculation
      const PinML pinsAB(allViAB);

      // all ports disconnected
      VERBOSE(VI.Disconnect(pinsAB));
      VERBOSE(VI.SetConfig(pinsAB, VI_CONFIG_PULSED, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX));
      // default: FV=0V, FVRange=2.5V
      VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN)); // VI_RAILS_BALANCED is selected
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MAX, VI.GetRailVmax(pinsAB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MIN, VI.GetRailVmin(pinsAB), 0.0);
      VERBOSE_CHECK_EQUAL(pinsAB, VI_RAILS_BALANCED, VI.GetRailsMode(pinsAB));
      VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // the only way to manual switch to 30A Rails mode
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MAX, VI.GetRailVmax(pinsAB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MIN, VI.GetRailVmin(pinsAB), 0.0);
      VERBOSE_CHECK_EQUAL(pinsAB, VI_RAILS_HIGH_CURRENT, VI.GetRailsMode(pinsAB));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_SPLIT));
      VERBOSE_CHECK(checkRegister(pinsAB, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pinsAB, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));

      idx = 0;
      for (const double iRange : iRanges) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++idx) << " of " << iRanges.size() << ", iRange: " << iRange << ", portAB disconnected";
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.SetClampsV(pinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.ForceV(pinsAB, HCVI_RAILSV_HC_MAX));
        VERBOSE(VI.ForceV(pinsAB, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.SetMeasureIRange(pinsAB, HCVI_CURRENT_MAX));
        VERBOSE(VI.SetClampsI(pinsAB, iRange));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, -iRange));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MIN, HCVI_RAILSV_HC_MAX, iRange, -iRange));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_APPLY));
        VERBOSE(VI.Disconnect(pinsAB)); // restore
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_CONNECT));
        VERBOSE(VI.Disconnect(pinsAB)); // restore
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_ENABLE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_REMOVE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_DISABLE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, UTL_VOID));
        VERBOSE(VI.ForceI(pinsAB, iRange));
        VERBOSE(VI.ForceI(pinsAB, -iRange));
        VERBOSE(VI.ForceI(pinsAB, iRange, iRange));
        VERBOSE(VI.ForceI(pinsAB, -iRange, iRange));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, -iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_APPLY));
        VERBOSE(VI.Disconnect(pinsAB)); // restore
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_CONNECT));
        VERBOSE(VI.Disconnect(pinsAB)); // restore
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_ENABLE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_REMOVE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_DISABLE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, UTL_VOID));
      }
      // restore, FV=0V, FVRange=2.5V, clampI=5mA
      VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
      VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));

      struct TestStruct {
        PinML pins;
        double iRange;
      };
      const std::vector<TestStruct> tests = {
        {pinsA, 5.0e-6 }, {pinsA, 50.0e-6}, {pinsA, 500.0e-6}, {pinsA, 5.0e-3}, {pinsA, 50.0e-3}, {pinsA, 500.0e-3}, {pinsA, 5.0},
        {pinsB, 5.0e-6 }, {pinsB, 50.0e-6}, {pinsB, 500.0e-6}, {pinsB, 5.0e-3}, {pinsB, 50.0e-3}, {pinsB, 500.0e-3}, {pinsB, 5.0},
        {pinsAB, 30.0}
      };

      // portAB connected
      VERBOSE(VI.SetConfig(pinsAB, VI_CONFIG_PULSED, HCVI_CURRENT_MAX, HCVI_VOLTAGE_MAX));
      VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_REMOTE));
      // default: FV=0V, FVRange=2.5V
      VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN)); // VI_RAILS_BALANCED is selected
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MAX, VI.GetRailVmax(pinsAB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MIN, VI.GetRailVmin(pinsAB), 0.0);
      VERBOSE_CHECK_EQUAL(pinsAB, VI_RAILS_BALANCED, VI.GetRailsMode(pinsAB));
      VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT)); // the only way to manual switch to 30A Rails mode
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MAX, VI.GetRailVmax(pinsAB), 0.0);
      VERBOSE_CHECK_CLOSE(pinsAB, HCVI_RAILSV_HC_MIN, VI.GetRailVmin(pinsAB), 0.0);
      VERBOSE_CHECK_EQUAL(pinsAB, VI_RAILS_HIGH_CURRENT, VI.GetRailsMode(pinsAB));
      VERBOSE_CHECK(checkRegister(pins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_SPLIT));
      VERBOSE_CHECK(checkRegister(pinsAB, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPos));
      VERBOSE_CHECK(checkRegister(pinsAB, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNeg));

      idx = 0;
      for (const TestStruct &test : tests) {
        const PinML &testPins(test.pins);
        const double iRange(test.iRange);
        stm.str(""); stm.clear();
        stm << "Subtest " << (++idx) << " of " << iRanges.size() << ", iRange: " << iRange << ", testPins: " << testPins << " connected";
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.SetClampsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.ForceV(testPins, HCVI_RAILSV_HC_MAX));
        VERBOSE(VI.ForceV(testPins, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.SetMeasureIRange(testPins, HCVI_CURRENT_MAX));
        VERBOSE(VI.SetClampsI(testPins, iRange));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, -iRange));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MIN, HCVI_RAILSV_HC_MAX, iRange, -iRange));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_APPLY));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_CONNECT));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_ENABLE));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_REMOVE));
        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE)); // restore
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, VI_FORCE_DISABLE));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, iRange, iRange, -iRange, UTL_VOID));
        VERBOSE(VI.ForceI(testPins, iRange));
        VERBOSE(VI.ForceI(testPins, -iRange));
        VERBOSE(VI.ForceI(testPins, iRange, iRange));
        VERBOSE(VI.ForceI(testPins, -iRange, iRange));
        VERBOSE(VI.Force(testPins, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.Force(testPins, VI_FORCE_I, -iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        VERBOSE(VI.Force(testPins, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_APPLY));
        VERBOSE(VI.Force(testPins, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_CONNECT));
        VERBOSE(VI.Force(testPins, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_ENABLE));
        VERBOSE(VI.Force(testPins, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_REMOVE));
        // restore
        VERBOSE(VI.Connect(pinsAB, VI_TO_DUT, VI_MODE_REMOTE)); // disconnect testPins and connect pinsAB
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_FORCE_DISABLE));
        VERBOSE(VI.Force(pinsAB, VI_FORCE_I, iRange, iRange, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, UTL_VOID));
      }
      // restore, FV=0V, FVRange=2.5V, clampI=5mA
      VERBOSE(VI.Force(pinsAB, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_MEASURE_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, UTL_VOID));
      VERBOSE(VI.SetRailsV(pinsAB, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));

      VERBOSE(VI.Initialize(pinsAB));
    }

    subTestHeader("Non-Scalar Rails test with auto mode", 3);
    {
      const unsigned numPinsA(pinsA.GetNumPins());
      FloatM1D railsVmaxM1D(numPinsA, HCVI_RAILSV_BAL_MAX - 0.1);
      FloatM1D railsVminM1D(numPinsA, HCVI_RAILSV_BAL_MIN + 0.1);
      VIRailsModeM1D railsModeM1D(numPinsA, VI_RAILS_BALANCED);
      UnsignedM1D railSwAValM1D(numPinsA, RAIL_MISC_RAIL_SW_A_SPLIT);
      UnsignedM1D expRdacDataPosM1D(numPinsA, calculateRDac(HCVI_RAILSV_BAL_MAX - 0.1, VI_RAILS_BALANCED));
      UnsignedM1D expRdacDataNegM1D(numPinsA, calculateRDac(HCVI_RAILSV_BAL_MIN + 0.1, VI_RAILS_BALANCED));
      if (numPinsA > 1) {
        railsVmaxM1D.SetValue(1, HCVI_RAILSV_POS_MAX - 0.1);
        railsVminM1D.SetValue(1, HCVI_RAILSV_POS_MIN + 0.1);
        railsModeM1D.SetValue(1, VI_RAILS_POSITIVE);
        railSwAValM1D.SetValue(1, RAIL_MISC_RAIL_SW_A_POS);
        const unsigned int expRdacDataPos(calculateRDac(HCVI_RAILSV_POS_MAX - 0.1, VI_RAILS_POSITIVE));
        const unsigned int expRdacDataNeg(expRdacDataPos);
        expRdacDataPosM1D.SetValue(1, expRdacDataPos);
        expRdacDataNegM1D.SetValue(1, expRdacDataNeg);
      }
      if (numPinsA > 2) {
        railsVmaxM1D.SetValue(2, HCVI_RAILSV_NEG_MAX - 0.1);
        railsVminM1D.SetValue(2, HCVI_RAILSV_NEG_MIN + 0.1);
        railsModeM1D.SetValue(2, VI_RAILS_NEGATIVE);
        railSwAValM1D.SetValue(2, RAIL_MISC_RAIL_SW_A_NEG);
        const unsigned int expRdacDataNeg(calculateRDac(HCVI_RAILSV_NEG_MIN + 0.1, VI_RAILS_NEGATIVE));
        const unsigned int expRdacDataPos(expRdacDataNeg);
        expRdacDataPosM1D.SetValue(2, expRdacDataPos);
        expRdacDataNegM1D.SetValue(2, expRdacDataNeg);
      }

      VERBOSE(VI.SetRailsV(pinsA, railsVmaxM1D, railsVminM1D));
      VERBOSE_CHECK_CLOSE(pinsA, railsVmaxM1D, VI.GetRailVmax(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, railsVminM1D, VI.GetRailVmin(pinsA), 0.0);
      VERBOSE_CHECK_EQUAL(pinsA, railsModeM1D, VI.GetRailsMode(pinsA));
      VERBOSE_CHECK(checkRegister(pinsA, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, railSwAValM1D));
      VERBOSE_CHECK(checkRegister(pinsA, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPosM1D));
      VERBOSE_CHECK(checkRegister(pinsA, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNegM1D));
    }

    subTestHeader("Non-Scalar Rails test with manual mode", 3);
    {
      const unsigned numPinsA(pinsA.GetNumPins());
      FloatM1D railsVmaxM1D(numPinsA, HCVI_RAILSV_POS_MAX);
      FloatM1D railsVminM1D(numPinsA, HCVI_RAILSV_NEG_MIN);
      FloatM1D expRailsVmaxM1D(numPinsA, HCVI_RAILSV_BAL_MAX);
      FloatM1D expRailsVminM1D(numPinsA, HCVI_RAILSV_BAL_MIN);
      VIRailsModeM1D railsModeM1D(numPinsA, VI_RAILS_BALANCED);
      UnsignedM1D railSwAValM1D(numPinsA, RAIL_MISC_RAIL_SW_A_SPLIT);
      UnsignedM1D expRdacDataPosM1D(numPinsA, calculateRDac(HCVI_RAILSV_BAL_MAX, VI_RAILS_BALANCED));
      UnsignedM1D expRdacDataNegM1D(numPinsA, calculateRDac(HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      if (numPinsA > 1) {
        railsVmaxM1D.SetValue(1, HCVI_RAILSV_BAL_MAX);
        railsVminM1D.SetValue(1, HCVI_RAILSV_BAL_MIN);
        expRailsVmaxM1D.SetValue(1, HCVI_RAILSV_POS_MAX);
        expRailsVminM1D.SetValue(1, HCVI_RAILSV_POS_MIN);
        railsModeM1D.SetValue(1, VI_RAILS_POSITIVE);
        railSwAValM1D.SetValue(1, RAIL_MISC_RAIL_SW_A_POS);
        const unsigned int expRdacDataPos(calculateRDac(HCVI_RAILSV_POS_MAX, VI_RAILS_POSITIVE));
        const unsigned int expRdacDataNeg(expRdacDataPos);
        expRdacDataPosM1D.SetValue(1, expRdacDataPos);
        expRdacDataNegM1D.SetValue(1, expRdacDataNeg);
      }
      if (numPinsA > 2) {
        railsVmaxM1D.SetValue(2, HCVI_RAILSV_BAL_MAX);
        railsVminM1D.SetValue(2, HCVI_RAILSV_BAL_MIN);
        expRailsVmaxM1D.SetValue(2, HCVI_RAILSV_NEG_MAX);
        expRailsVminM1D.SetValue(2, HCVI_RAILSV_NEG_MIN);
        railsModeM1D.SetValue(2, VI_RAILS_NEGATIVE);
        railSwAValM1D.SetValue(2, RAIL_MISC_RAIL_SW_A_NEG);
        const unsigned int expRdacDataNeg(calculateRDac(HCVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE));
        const unsigned int expRdacDataPos(expRdacDataNeg);
        expRdacDataPosM1D.SetValue(2, expRdacDataPos);
        expRdacDataNegM1D.SetValue(2, expRdacDataNeg);
      }

      VERBOSE(VI.SetRailsV(pinsA, railsVmaxM1D, railsVminM1D, railsModeM1D));
      VERBOSE_CHECK_CLOSE(pinsA, expRailsVmaxM1D, VI.GetRailVmax(pinsA), 0.0);
      VERBOSE_CHECK_CLOSE(pinsA, expRailsVminM1D, VI.GetRailVmin(pinsA), 0.0);
      VERBOSE_CHECK_EQUAL(pinsA, railsModeM1D, VI.GetRailsMode(pinsA));
      VERBOSE_CHECK(checkRegister(pinsA, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, railSwAValM1D));
      VERBOSE_CHECK(checkRegister(pinsA, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPosM1D));
      VERBOSE_CHECK(checkRegister(pinsA, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNegM1D));
    }

    subTestHeader("Rails test with calibration", 3);
    {
      const VI_RAILS_MODE railsMode(VI_RAILS_BALANCED);
      const double railsVmax(HCVI_RAILSV_BAL_MAX * 0.5);
      const double railsVmin(HCVI_RAILSV_BAL_MIN * 0.5);
      const double& expRailsVmax(railsVmax);
      const double& expRailsVmin(railsVmin);

      UnsignedM1D expRdacDataPosM1D(pinsA.GetNumPins(), 0);
      UnsignedM1D expRdacDataNegM1D(pinsA.GetNumPins(), 0);
      double gain(1.0);
      double offset(0.0);
      double step(0.01);
      std::map<int, std::reference_wrapper<HCVICalData>> slotId2CalData;
      const utl_IPinML ipinsA(UTL_GetInternalPinML(pinsA));
      for (utl_IPinMLIter pinIter(ipinsA.Begin()); !pinIter.End(); ++pinIter) {
        const utl_PinSRec& pinSRec(*pinIter);
        const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
        const SITE site(pinSRec.GetSite());
        const int pinIndex(pinSRec.GetPinIndex());
        const int slotId(rsrcItem.getSlotId());
        const int chan(LTXC::PHX_HCVI::rsrcItem2RelativeChannel(rsrcItem)); // 0-based channel index
        HCVICalData& calData(HCVICalData::reference(rsrcItem.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        slotId2CalData.insert(std::make_pair(slotId, std::ref(calData)));
        const double irange = 5.0; // the value is not important as long as >= 50e-3. Need to pass this value to use calculateRDac
        LTXC::Core::InstrCal::DArray& dArray(calData.rail);
        {
          // cal POS_RAIL
          std::vector<double> coeffs1D;
          gain += step;
          offset += step;
          coeffs1D.push_back(offset);
          coeffs1D.push_back(gain);
          coeffs1D.push_back(0);
          coeffs1D.push_back(0);
          Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); // take ownership of existing array
          dArray.accessElement()[POS_RAIL][chan].setDArray(coeffs); // Change testpoint to non-default values
          expRdacDataPosM1D[site][pinIndex] = calculateRDac(expRailsVmax, railsMode, irange, gain, offset);
        }
        {
          // cal NEG_RAIL
          std::vector<double> coeffs1D;
          gain += step;
          offset += step;
          coeffs1D.push_back(offset);
          coeffs1D.push_back(gain);
          coeffs1D.push_back(0);
          coeffs1D.push_back(0);
          Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); // take ownership of existing array
          dArray.accessElement()[NEG_RAIL][chan].setDArray(coeffs); // Change testpoint to non-default values
          expRdacDataNegM1D[site][pinIndex] = calculateRDac(expRailsVmin, railsMode, irange, gain, offset);
        }
      }

      for (const auto& pair : slotId2CalData) {
        HCVICalData& calData(pair.second);
        calData.save();
      }

      VERBOSE(VI.SetRailsV(pinsA, railsVmax, railsVmin));
      VERBOSE_CHECK_CLOSE(pins, expRailsVmax, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, expRailsVmin, VI.GetRailVmin(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, railsMode, VI.GetRailsMode(pins));
      VERBOSE_CHECK(checkRegister(pinsA, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_SPLIT));
      VERBOSE_CHECK(checkRegister(pinsA, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_POS, RDAC_DATA_POS_OFFSET, expRdacDataPosM1D));
      VERBOSE_CHECK(checkRegister(pinsA, RDAC_DATA_NAME, RDAC_DATA, RDAC_DATA_NEG, RDAC_DATA_NEG_OFFSET, expRdacDataNegM1D));

      // restore the calibration data
      for (const auto& pair : slotId2CalData) {
        HCVICalData& calData(pair.second);
        std::remove(calData.getFilePath().c_str());
        // force update of calibration data
        HCVICalData::reference(calData.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL, true);
      }
    }

    subTestHeader("Restore to default", 3);
    {
      VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(pins));

      //forcing the cal data reload
      LTXC::Core::Instrument *instrSlot3(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(3));
      HCVICalData::reference(instrSlot3->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL, true);
      LTXC::Core::Instrument *instrSlot4(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(4));
      HCVICalData::reference(instrSlot4->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL, true);
    }
  }

  subTestHeader("Auto Rails");
  {
    subTestHeader("Automatic Rails with VI.ForceV scalar test");
    {
      struct TestStructAutoRailsForceV {
        const char* id;
        //input
        const PinML testPins;
        const double forceV;
        //expected
        const VI_RAILS_MODE expRailMode;
        const double expRailMax;
        const double expRailMin;
        const unsigned expRegSWA;
        const double expRegRailMax;
        const double expRegRailMin;
      };

      std::vector<TestStructAutoRailsForceV> const connectAutoRail {
        // id                                               testPins  forceV      expRailMode           expRailMax  expRailMin  expRegSWA   expRegRailMax   expRegRailMin
        { "ForceV balance",                                 pins,     15.0,       VI_RAILS_BALANCED,      15.0,         0.0,       0,         15.0,           0.0,  },
        { "ForceV balance less than previous",              pins,      8.0,       VI_RAILS_BALANCED,      15.0,         0.0,       0,         15.0,           0.0,  },
        { "ForceV balance greater than previous",           pins,     20.0,       VI_RAILS_BALANCED,      20.0,         0.0,       0,         20.0,           0.0,  },
        { "ForceV positive",                                pins,     30.0,       VI_RAILS_POSITIVE,      30.0,         0.0,       1,         30.0,          30.0,  },
        { "ForceV balance within previous positive value",  pins,      1.0,       VI_RAILS_POSITIVE,      30.0,         0.0,       1,         30.0,          30.0,  },
        { "ForceV negative",                                pins,    -40.0,       VI_RAILS_NEGATIVE,       0.0,       -40.0,       2,        -40.0,         -40.0,  },
        { "ForceV balance within previous negative value",  pins,     -1.0,       VI_RAILS_NEGATIVE,       0.0,       -40.0,       2,        -40.0,         -40.0,  },
      };

      //Set subtest precondition
      VERBOSE(VI.SetRailsV(pins, 1.0, -1.0)); //Set a default low rails value so the new test case rail falls outside this value

      unsigned idx(0);
      for (auto test : connectAutoRail) {
        std::ostringstream stm;
        stm << "Subtest " << (++idx) << " of " << connectAutoRail.size() << ", " << test.id;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.EnableAutomaticRails(test.testPins));
        VERBOSE(VI.ForceV(test.testPins, test.forceV));

        //check expected cache value
        VERBOSE_CHECK_EQUAL(test.testPins, true, VI.GetAutoRailsState(test.testPins));
        VERBOSE_CHECK_CLOSE(test.testPins, test.expRailMin, VI.GetRailVmin(test.testPins), 0.0);
        VERBOSE_CHECK_CLOSE(test.testPins, test.expRailMax, VI.GetRailVmax(test.testPins), 0.0);
        VERBOSE_CHECK_EQUAL(test.testPins, test.expRailMode, VI.GetRailsMode(test.testPins));

        //check expected register value
        VERBOSE_CHECK(checkRegister(test.testPins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, test.expRegSWA));
        VERBOSE_CHECK(checkRegister(test.testPins, RDAC_DATA_NAME, RDAC_DATA, {
          { RDAC_DATA_NEG,  RDAC_DATA_NEG_OFFSET,  calculateRDac(test.expRegRailMin, test.expRailMode) },
          { RDAC_DATA_POS,  RDAC_DATA_POS_OFFSET,  calculateRDac(test.expRegRailMax, test.expRailMode) }
        }));
      }
    }


    subTestHeader("Automatic Rails with VI.SetClampsV and VI.ForceI scalar test");
    {
      struct TestStructAutoRailsClampsForce {
        const char* id;
        //precondition
        const VI_FORCE_TYPE forceType;
        //input
        const PinML testPins;
        const double clampMax;
        const double clampMin;
        //expected
        const VI_RAILS_MODE expRailMode;
        const double expRailMax;
        const double expRailMin;
        const unsigned expRegSWA;
        const double expRegRailMax;
        const double expRegRailMin;
      };

      std::vector<TestStructAutoRailsClampsForce> const connectAutoRail {
        // id                                   precondition    testPins  clampMax clampMin     expRailMode     expRailMax   expRailMin   expRegSWA   expRegRailMax   expRegRailMin
        { "ClampsV without ForceI balance",     VI_FORCE_I,     pinsA,      5.0,   -5.0,      VI_RAILS_BALANCED,    5.0,     -5.0,          0,          5.0,          -5.0    },
        { "ClampsV without ForceI positive",    VI_FORCE_I,     pinsB,     30.0,    0.0,      VI_RAILS_POSITIVE,   30.0,      0.0,          1,         30.0,          30.0    },
        { "ClampsV without ForceI negative",    VI_FORCE_I,     pinsA,      0.0,  -45.0,      VI_RAILS_NEGATIVE,    0.0,    -45.0,          2,        -45.0,         -45.0    },
        { "ClampsV with ForceI positive",       VI_FORCE_V,     pinsA,     40.0,    0.0,      VI_RAILS_POSITIVE,   40.0,      0.0,          1,         40.0,          40.0    },
        { "ClampsV with ForceI negative",       VI_FORCE_V,     pinsB,      0.0,  -40.0,      VI_RAILS_NEGATIVE,    0.0,    -40.0,          2,        -40.0,         -40.0    },
        { "ClampsV with ForceI balance",        VI_FORCE_V,     pinsB,      5.0,    0.0,      VI_RAILS_BALANCED,    5.0,      0.0,          0,          5.0,           0.0    }
      };

      //Set subtest precondition
      VERBOSE(VI.SetRailsV(pins, 1.0, -1.0)); //Set a default low rails value so the new test case rail falls outside this value
      VERBOSE(VI.SetClampsV(pins, 1.0, -1.0)); //Required before calling the VI.ForceI in the test precondition below

      unsigned idx(0);
      for (auto test : connectAutoRail) {
        std::ostringstream stm;
        stm << "Subtest " << (++idx) << " of " << connectAutoRail.size() << ", " << test.id;
        subTestHeader(stm.str(), 3);

        //set test precondition
        if(test.forceType == VI_FORCE_I) {
          VERBOSE(VI.ForceI(test.testPins, 0.0));
        }
        else {
          VERBOSE(VI.ForceV(test.testPins, 0.0));
        }

        VERBOSE(VI.EnableAutomaticRails(test.testPins));
        VERBOSE(VI.SetClampsV(test.testPins, test.clampMax, test.clampMin));

        if(test.forceType == VI_FORCE_V) {
          VERBOSE(VI.ForceI(test.testPins, 1.0));
        }

        //check expected cache value
        VERBOSE_CHECK_EQUAL(test.testPins, true, VI.GetAutoRailsState(test.testPins));
        VERBOSE_CHECK_CLOSE(test.testPins, test.expRailMin, VI.GetRailVmin(test.testPins), 0.0);
        VERBOSE_CHECK_CLOSE(test.testPins, test.expRailMax, VI.GetRailVmax(test.testPins), 0.0);
        VERBOSE_CHECK_EQUAL(test.testPins, test.expRailMode, VI.GetRailsMode(test.testPins));

        //check expected register value
        double range = VI.GetForceIRange(test.testPins)[ActiveSites.Begin().GetValue()][0];
        VERBOSE_CHECK(checkRegister(test.testPins, RDAC_DATA_NAME, RDAC_DATA, {
          { RDAC_DATA_NEG,  RDAC_DATA_NEG_OFFSET,  calculateRDac(test.expRegRailMin, test.expRailMode, range)},
          { RDAC_DATA_POS,  RDAC_DATA_POS_OFFSET,  calculateRDac(test.expRegRailMax, test.expRailMode, range) }
        }));
        VERBOSE_CHECK(checkRegister(test.testPins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, test.expRegSWA));
      }
    }

    subTestHeader("Automatic Rails with VI.Force scalar test");
    {
      struct TestStructAutoRailsForce {
        const char* id;
        //input
        const PinML testPins;
        const VI_FORCE_TYPE forceType;
        const double forceV;
        const double clampMax;
        const double clampMin;
        //expected
        const VI_RAILS_MODE expRailMode;
        const double expRailMax;
        const double expRailMin;
        const unsigned expRegSWA;
        const double expRegRailMax;
        const double expRegRailMin;
      };

      //This value can be any number (e.g., 1, 10, -1), but it must be provided because VI.Force requires it
      const double force = 5.0; // FI value
      const double clampMin = -1.0;
      const double clampMax =  1.0;

      std::vector<TestStructAutoRailsForce> const connectAutoRail {
        // id                         testPins  forceType     forceV    clampMax    clampMin    expRailMode       expRailMax  expRailMin  expRegSWA expRegRailMax expRegRailMin
        { "Force Current balance",    pin1a,    VI_FORCE_I,     force,       5.0,      -5.0,  VI_RAILS_BALANCED,     5.0,      -5.0,        0,          5.0,        -5.0  },
        { "Force Current positive",   pin1a,    VI_FORCE_I,     force,      40.0,       0.0,  VI_RAILS_POSITIVE,    40.0,       0.0,        1,         40.0,        40.0  },
        { "Force Current negative",   pinsA,    VI_FORCE_I,     force,       0.0,     -35.0,  VI_RAILS_NEGATIVE,     0.0,     -35.0,        2,        -35.0,       -35.0  },
        { "Force Voltage balance",    pinsB,    VI_FORCE_V,       8.0,  clampMax,   clampMin, VI_RAILS_BALANCED,     8.0,       0.0,        0,          8.0,         0.0, },
        { "Force Voltage positive",   pinsB,    VI_FORCE_V,      40.0,  clampMax,   clampMin, VI_RAILS_POSITIVE,    40.0,       0.0,        1,         40.0,        40.0  },
        { "Force Voltage negative",   pinsB,    VI_FORCE_V,     -50.0,  clampMax,   clampMin, VI_RAILS_NEGATIVE,     0.0,     -50.0,        2,        -50.0,       -50.0  },
      };

      //Set subtest precondition
      VERBOSE(VI.SetRailsV(pins, 1.0, -1.0)); //Set a default low rails value so the new test case rail falls outside this value

      unsigned idx(0);
      for (auto test : connectAutoRail) {
        std::ostringstream stm;
        stm << "Subtest " << (++idx) << " of " << connectAutoRail.size() << ", " << test.id;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.EnableAutomaticRails(test.testPins));
        VERBOSE(VI.Force(test.testPins, test.forceType,  test.forceV, test.forceV, test.clampMax, test.clampMin));

         //check expected cache value
        VERBOSE_CHECK_EQUAL(test.testPins, true, VI.GetAutoRailsState(test.testPins));
        VERBOSE_CHECK_CLOSE(test.testPins, test.expRailMin, VI.GetRailVmin(test.testPins), 0.0);
        VERBOSE_CHECK_CLOSE(test.testPins, test.expRailMax, VI.GetRailVmax(test.testPins), 0.0);
        VERBOSE_CHECK_EQUAL(test.testPins, test.expRailMode, VI.GetRailsMode(test.testPins));

        //check expected register value
        VERBOSE_CHECK(checkRegister(test.testPins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, test.expRegSWA));
        VERBOSE_CHECK(checkRegister(test.testPins, RDAC_DATA_NAME, RDAC_DATA, {
          { RDAC_DATA_NEG,  RDAC_DATA_NEG_OFFSET,  calculateRDac(test.expRegRailMin, test.expRailMode) },
          { RDAC_DATA_POS,  RDAC_DATA_POS_OFFSET,  calculateRDac(test.expRegRailMax, test.expRailMode) }
        }));
      }
    }

    subTestHeader("Automatic Rails non-scalar test");
    {
      enum TestAPI {
        ForceV,
        ForceI,
        Force,
      };

      struct TestStructAutoRailsNonScalar {
        const char* id;
        //input
        const TestAPI testAPI;
        const PinML testPins;
        const VI_FORCE_TYPE forceType;
        const std::vector<double> forceV;
        const std::vector<double> clampMax;
        const std::vector<double> clampMin;
        //expected
        const std::vector<VI_RAILS_MODE> expRailMode;
        const std::vector<double> expRailMax;
        const std::vector<double> expRailMin;
        const std::vector<unsigned> expRegSWA;
        const std::vector<double> expRegRailMax;
        const std::vector<double> expRegRailMin;
      };

      //This value can be any number (e.g., 1, 10, -1), but it must be provided because VI.Force requires it
      const VI_FORCE_TYPE forceTypeIgn = VI_FORCE_V; //Ign = ignored
      const vector<double> valueIgn  = {  0.0,  0.0};
      const vector<double> clampIMax = {  1.0,  1.0};

      std::vector<TestStructAutoRailsNonScalar> const connectAutoRail {
        // id                           TestAPI testPins  forceType       forceV            clampMax        clampMin                      expRailMode               expRailMax      expRailMin    expRegSWA     expRegRailMax       expRegRailMin
        { "ForceV : balance and pos",   ForceV, pinsA,    forceTypeIgn, {  5.0, 30.0},        valueIgn,      valueIgn,    {VI_RAILS_BALANCED, VI_RAILS_POSITIVE}, {  5.0, 30.0},  {  0.0,  0.0},    {0,1},      {  5.0, 30.0},    {  0.0, 30.0}},
        { "ForceV : pos and neg",       ForceV, pinsA,    forceTypeIgn, { 40.0,-30.0},        valueIgn,      valueIgn,    {VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE}, { 40.0,  0.0},  {  0.0,-30.0},    {1,2},      { 40.0,-30.0},    { 40.0,-30.0}},
        { "ForceI : neg and balance",   ForceI, pinsA,    forceTypeIgn,      valueIgn,   {  0.0, 10.0}, {-35.0,-10.0},    {VI_RAILS_NEGATIVE, VI_RAILS_BALANCED}, {  0.0, 10.0},  {-35.0,-10.0},    {2,0},      {-35.0, 10.0},    {-35.0,-10.0}},
        { "ForceI : balance and neg",   ForceI, pinsA,    forceTypeIgn,      valueIgn,   { 10.0,  0.0}, {  0.0,-45.0},    {VI_RAILS_BALANCED, VI_RAILS_NEGATIVE}, { 10.0,  0.0},  {  0.0,-45.0},    {0,2},      { 10.0,-45.0},    {  0.0,-45.0}},
        { "Force : neg and pos",        Force,  pinsA,    VI_FORCE_V,   {-30.0, 40.0},       clampIMax,      valueIgn,    {VI_RAILS_NEGATIVE, VI_RAILS_POSITIVE}, {  0.0, 40.0},  {-30.0,  0.0},    {2,1},      {-30.0, 40.0},    {-30.0, 40.0}},
        { "Force : pos and balance",    Force,  pinsA,    VI_FORCE_I,        valueIgn,   { 40.0, 10.0}, {  0.0,-10.0},    {VI_RAILS_POSITIVE, VI_RAILS_BALANCED}, { 40.0, 10.0},  {  0.0,-10.0},    {1,0},      { 40.0, 10.0},    { 40.0,-10.0}},
      };

      //Set subtest precondition
      VERBOSE(VI.SetRailsV(pinsA, 1.0, -1.0)); //Set a default low rails value so the new test case rail falls outside this value

      unsigned idx(0);
      for (auto test : connectAutoRail) {
        std::ostringstream stm;
        stm << "Subtest " << (++idx) << " of " << connectAutoRail.size() << ", " << test.id;
        subTestHeader(stm.str(), 3);

        FloatM1D forceVM1D(test.testPins.GetNumPins());
        FloatM1D clampMinM1D(test.testPins.GetNumPins());
        FloatM1D clampMaxM1D(test.testPins.GetNumPins());
        FloatM1D expRailMinM1D(test.testPins.GetNumPins());
        FloatM1D expRailMaxM1D(test.testPins.GetNumPins());
        VIRailsModeM1D expRailModeM1D(test.testPins.GetNumPins());
        UnsignedM1D expRegSWAM1D(test.testPins.GetNumPins());
        UnsignedM1D expRdacDataPosM1D(test.testPins.GetNumPins());
        UnsignedM1D expRdacDataNegM1D(test.testPins.GetNumPins());

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
          SITE siteNum(siteItr.GetValue());
          for (int numPin(0); numPin < test.testPins.GetNumPins(); ++numPin) {
            forceVM1D        [siteNum][numPin] = test.forceV[numPin % test.forceV.size()];
            clampMinM1D      [siteNum][numPin] = test.clampMin[numPin % test.clampMin.size()];
            clampMaxM1D      [siteNum][numPin] = test.clampMax[numPin % test.clampMax.size()];
            expRailMinM1D    [siteNum][numPin] = test.expRailMin[numPin % test.expRailMin.size()];
            expRailMaxM1D    [siteNum][numPin] = test.expRailMax[numPin % test.expRailMax.size()];
            expRailModeM1D   [siteNum][numPin] = test.expRailMode[numPin % test.expRailMode.size()];
            expRegSWAM1D     [siteNum][numPin] = test.expRegSWA[numPin % test.expRegSWA.size()];
            expRdacDataPosM1D[siteNum][numPin] = calculateRDac(test.expRegRailMax[numPin % test.expRegRailMax.size()], test.expRailMode[numPin % test.expRailMode.size()]);
            expRdacDataNegM1D[siteNum][numPin] = calculateRDac(test.expRegRailMin[numPin % test.expRegRailMin.size()], test.expRailMode[numPin % test.expRailMode.size()]);
          }
        }

        VERBOSE(VI.EnableAutomaticRails(test.testPins));

        if(test.testAPI == ForceV) {
          VERBOSE(VI.ForceV(test.testPins, forceVM1D));
        }
        else if(test.testAPI == ForceI) {
          VERBOSE(VI.SetClampsV(test.testPins, clampMaxM1D, clampMinM1D));
          VERBOSE(VI.ForceI(test.testPins, 1.0));
        }
        else {
          VERBOSE(VI.Force(test.testPins, test.forceType,  forceVM1D, forceVM1D, clampMaxM1D, clampMinM1D));
        }

         //check expected cache value
        VERBOSE_CHECK_EQUAL(test.testPins, true, VI.GetAutoRailsState(test.testPins));
        VERBOSE_CHECK_CLOSE(test.testPins, expRailMinM1D, VI.GetRailVmin(test.testPins), 0.0);
        VERBOSE_CHECK_CLOSE(test.testPins, expRailMaxM1D, VI.GetRailVmax(test.testPins), 0.0);
        VERBOSE_CHECK_EQUAL(test.testPins, expRailModeM1D, VI.GetRailsMode(test.testPins));

         //check expected register value
        VERBOSE_CHECK(checkRegister(test.testPins, RAIL_MISC_NAME, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, expRegSWAM1D));
         VERBOSE_CHECK(checkRegister(test.testPins, RDAC_DATA_NAME, RDAC_DATA, {
          { RDAC_DATA_NEG,  RDAC_DATA_NEG_OFFSET,  expRdacDataNegM1D},
          { RDAC_DATA_POS,  RDAC_DATA_POS_OFFSET,  expRdacDataPosM1D }
        }));
      }
    }

    subTestHeader("Restore to default");
    {
      VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(pins));
    }
  }

  subTestHeader("Timeout");
  {
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_MIN));
    VERBOSE_CHECK_CLOSE(HCVI_TIMEOUT_MIN, VI.GetTimeout(), 0.0);
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_MAX));
    VERBOSE_CHECK_CLOSE(HCVI_TIMEOUT_MAX, VI.GetTimeout(), 0.0);
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
    VERBOSE_CHECK_CLOSE(HCVI_TIMEOUT_DEF, VI.GetTimeout(), 0.0);
  }

  VERBOSE(VI.Wait(pin1a));
  VERBOSE(VI.Wait(pins));
}

TEST(SysConnect)
{
  PrintTestName(IsSYSConnect);
  const Sites savedSites(ActiveSites);
  RunTime.SetActiveSites(SITE_1);

  const PinM pins1("pin1b");
  const PinM pins2("pin2b");
  const PinM pins3("pin3b");
  const PinM pins4("pin4b");
  const PinM pins1DiffSlot("pin1a_shared");
  const PinML allTestPins  = pins1 + pins2 + pins3 + pins4;
  const PinML nonTestPins1 = pins2 + pins3 + pins4;

  //This struct will store the expected value for cache and register
  //Only HS_RLY, GC and LLS register bit is per channel, the rest is per resource
  struct ExpSysConnectValue {
    const unsigned perBoardHF;
    const unsigned perBoardLF;
    const unsigned perBoardHS;
    const unsigned perBoardLS;
    const unsigned perChHF;
    const unsigned perChLF;
    const unsigned perChHS;
    const unsigned perChLS;
    const unsigned perChHSRLY;
    const unsigned perChLLS;
  };

  //This is the only possible expected value for SysConnect API. define and reuse this
  //                                             perBoardHF,  perBoardLF, perBoardHS,  perBoardLS,   perChHF,  perChLF,  perChHS,  perChLS, perChHSRLY, perChLLS
  const ExpSysConnectValue expConnectLocal    =   {   1,           1,         0,            0,            1,        1,        0,        0,        1,        1};
  const ExpSysConnectValue expConnectRemote   =   {   1,           1,         1,            1,            1,        1,        1,        1,        0,        0};
  const ExpSysConnectValue expConnectSE       =   {   0,           0,         1,            1,            0,        0,        1,        1,        0,        0};
  const ExpSysConnectValue expConnectVM       =   {   0,           0,         1,            1,            0,        0,        1,        1,        0,        0};
  const ExpSysConnectValue expDisconnect      =   {   0,           0,         0,            0,            0,        0,        0,        0,        0,        0};

  // The expected behavior below applies to VI.Connect and is used to test the interaction with SYS.Connect. Only the perChHSRLY and perChLLS values are required.
  const ExpSysConnectValue expConnectLocalVI  =   {   0,           0,         0,            0,            0,        0,        0,        0,        1,        1};
  const ExpSysConnectValue expConnectRemoteVI =   {   0,           0,         0,            0,            0,        0,        0,        0,        0,        0};
  const ExpSysConnectValue expConnectVMVI     =   {   0,           0,         0,            0,            0,        0,        0,        0,        0,        0};

  auto checkCalbus = [this, &testResults_](const unsigned int slot, const ExpSysConnectValue expected) {
    VERBOSE_CHECK(checkRegister(slot, 0, "CALBUS", CALBUS, { //segment = 0
      { CALBUS_LS, CALBUS_LS_OFFSET, expected.perBoardLS  },
      { CALBUS_HS, CALBUS_HS_OFFSET, expected.perBoardHS  },
      { CALBUS_LF, CALBUS_LF_OFFSET, expected.perBoardLF  },
      { CALBUS_HF, CALBUS_HF_OFFSET, expected.perBoardHF  }
    }));
  };

  auto checkInternalCalRly = [this, &testResults_](const PinML pin, const ExpSysConnectValue expected){
    VERBOSE_CHECK(checkRegister(pin, "DBG_IO_HSLS", DBG_IO_HSLS, {
      { DBG_IO_HSLS_LS_CAL,  DBG_IO_HSLS_LS_CAL_OFFSET,  expected.perChLS },
      { DBG_IO_HSLS_HS_CAL,  DBG_IO_HSLS_HS_CAL_OFFSET,  expected.perChHS },
    }));
    VERBOSE_CHECK(checkRegister(pin, RLY_REG_NAME, RLY, {
      { RLY_HFC,  RLY_HFC_OFFSET,  expected.perChHF },
      { RLY_LFC,  RLY_LFC_OFFSET,  expected.perChLF },
    }));
    //TODO: enable below check when SYS.Connect Local is implemented
    /*
    VERBOSE_CHECK(checkRegister(pin, CH_CSR2_REG_NAME, CH_CSR2, {
      { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     expected.perChLLS    },
      { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  expected.perChHSRLY  }
    }));
    */
  };

  subTestHeader("SYS.Connect and SYS.Disconnect test");
  {
    struct TestStructConnect {
      const char* id;
      //input
      const PinM testPins;
      const PinML nonTestPins;
      const SYS_CONNECT_MODE connectMode;
      //expected
      ExpSysConnectValue expected;
    };

    //TODO:: Enable the test for Local, Remote, VM when it is implemented
    std::vector<TestStructConnect> const connectTests {
    //  id                      testPins  nonTestPins,    connectMode           expectedResult
    //{ "SYS.Connect Local",    pins1,    nonTestPins1,   SYS_VI_MODE_LOCAL,    expConnectLocal },
    //{ "SYS.Connect Remote",   pins1,    nonTestPins1,   SYS_VI_MODE_REMOTE,   expConnectRemote},
    //{ "SYS.Connect VM",       pins1,    nonTestPins1,   SYS_VI_MODE_VM,       expConnectVM    },
      { "SYS.Connect SE",       pins1,    nonTestPins1,   SYS_VI_MODE_SE,       expConnectSE    },

    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins with specified connect mode
      VERBOSE(SYS.Connect(test.testPins, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));

      //check calbus relay register (per board)
      checkCalbus(test.testPins.GetSlotNumber()[SITE_1], test.expected);

      //check internal cal relay register for the test pin (per channel)
      checkInternalCalRly(test.testPins, test.expected);

      //check internal cal relay register for the non-test pin (per channel)
      //it should not be affected by the Sys.Connect call from test pin
      checkInternalCalRly(test.nonTestPins, expDisconnect);

      //call the disconnect API on testPins
      VERBOSE(SYS.Disconnect(test.testPins, dmmPins));

      //check calbus relay register (per board) after disconnected
      checkCalbus(test.testPins.GetSlotNumber()[SITE_1], expDisconnect);

      //check internal cal relay register for the test pin (per channel) after disconnected
      checkInternalCalRly(test.testPins, expDisconnect);

      //check internal cal relay register for the non-test pin (per channel)
      //it should not be affected by the Sys.Disconnect call from test pin
      checkInternalCalRly(test.nonTestPins, expDisconnect);
    }
  }

  subTestHeader("SYS.Connect multiple calls (Same Instrument, Different Mode and Channel)");
  {
    struct TestStructConnect {
      const char* id;
      //input
      const PinM testPins1;
      const SYS_CONNECT_MODE connectMode1;
      const PinM testPins2;
      const SYS_CONNECT_MODE connectMode2;
      //expected
      ExpSysConnectValue expected;
    };

    //TODO:: Enable the test for Local, Remote, VM when it is implemented
    std::vector<TestStructConnect> const connectTests {
    //   id                                                           testPins1   connectMode1        testPins2   connectMode2          expectedResult
    //{ "SYS.Connect Local then SYS.Connect Remote - Same Channel",   pins1,      SYS_VI_MODE_LOCAL,  pins1,      SYS_VI_MODE_REMOTE,   expConnectLocal },
    //{ "SYS.Connect SE then SYS.Connect Local - Same Channel",       pins1,      SYS_VI_MODE_SE,     pins1,      SYS_VI_MODE_LOCAL,    expConnectRemote},
    //{ "SYS.Connect Remote then SYS.Connect Local - Same Channel",   pins2,      SYS_VI_MODE_REMOTE, pins2,      SYS_VI_MODE_LOCAL,    expConnectLocal },
    //{ "SYS.Connect VM then SYS.Connect Remote - Diff Channel",      pins2,      SYS_VI_MODE_VM,     pins3,      SYS_VI_MODE_REMOTE,   expConnectRemote},
    //{ "SYS.Connect Remote then SYS.Connect Remote - Diff Channel",  pins1,      SYS_VI_MODE_REMOTE, pins4,      SYS_VI_MODE_REMOTE,   expConnectRemote},
    //{ "SYS.Connect VM then SYS.Connect Local - Diff Channel",       pins2,      SYS_VI_MODE_VM,     pins1,      SYS_VI_MODE_LOCAL,    expConnectVM    },
      { "SYS.Connect SE then SYS.Connect SE - Diff Channel",          pins1,      SYS_VI_MODE_SE,     pins2,      SYS_VI_MODE_SE,       expConnectSE    },
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins with specified connect mode
      VERBOSE(SYS.Connect(test.testPins1, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode1, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, UTL_VOID));
      VERBOSE(SYS.Connect(test.testPins2, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode2, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, UTL_VOID));

      //check calbus relay register (per board)
      checkCalbus(test.testPins1.GetSlotNumber()[SITE_1], test.expected);

      //check internal cal relay register for the testPins1 is disconnected if testPins1 and testPins2 are different)
      if(test.testPins1 != test.testPins2) {
        checkInternalCalRly(test.testPins1, expDisconnect);
      }

      //check internal cal relay register for the testPins2 is as expected
      checkInternalCalRly(test.testPins2, test.expected);

      //disconnect the pins
      VERBOSE(SYS.Disconnect(test.testPins2, dmmPins));
    }
  }

  subTestHeader("SYS.Connect between 2 HCVI - Bug (Error)");
  {
    struct TestStructConnect {
      const char* id;
      //input
      const PinM testPins1;
      const SYS_CONNECT_MODE connectMode1;
      const PinM testPins2;
      const SYS_CONNECT_MODE connectMode2;
      //expected
      ExpSysConnectValue expected1;
      ExpSysConnectValue expected2;
    };

    //TODO:: Enable the test for Local, Remote, VM when it is implemented
    std::vector<TestStructConnect> const connectTests {
    //  id                                                  testPins1   connectMode1        testPins2         connectMode2          expected1         expected2
    //{ "SYS.Connect PinX=Slo1,Local to PinY=Slot2,Remote", pins1,      SYS_VI_MODE_LOCAL,  pins1DiffSlot,    SYS_VI_MODE_REMOTE,   expConnectLocal,  expConnectRemote},
    //{ "SYS.Connect PinX=Slot1,Remote to PinY=Slot2,SE",   pins1,      SYS_VI_MODE_REMOTE, pins1DiffSlot,    SYS_VI_MODE_SE,       expConnectRemote, expConnectSE    },
      { "SYS.Connect PinX=Slot1,SE to PinY=Slot2,SE",       pins1,      SYS_VI_MODE_SE,     pins1DiffSlot,    SYS_VI_MODE_SE,       expConnectSE,     expConnectSE    },
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins with specified connect mode
      VERBOSE(SYS.Connect(test.testPins1, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode1, test.testPins2, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode2, UTL_VOID));

      //check calbus relay register (per board)
      checkCalbus(test.testPins1.GetSlotNumber()[SITE_1], test.expected1);
      //check calbus relay register (per board)
      checkCalbus(test.testPins2.GetSlotNumber()[SITE_1], test.expected2);

      //check internal cal relay register for the testPins1 is as expected1
      checkInternalCalRly(test.testPins1, test.expected1);

      //check internal cal relay register for the testPins2 is as expected2
      checkInternalCalRly(test.testPins2, test.expected2);

      //disconnect the pins
      VERBOSE(SYS.Disconnect(test.testPins1, test.testPins2));
    }
  }

  subTestHeader("SYS.Connect between multiple channel in Single HCVI (bug - VI100 behavior) ");
  {
    struct TestStructConnect {
      const char* id;
      //input
      const PinM testPins1;
      const SYS_CONNECT_MODE connectMode1;
      const PinM testPins2;
      const SYS_CONNECT_MODE connectMode2;
      //expected
      ExpSysConnectValue expected;
    };

    //TODO:: Enable the test for Local, Remote, VM when it is implemented
    std::vector<TestStructConnect> const connectTests {
      // id                                         testPins1   connectMode1        testPins2   connectMode2          expectedResult
      //{ "SYS.Connect PinX=Local to PinY=Remote",  pins1,      SYS_VI_MODE_LOCAL,  pins2,      SYS_VI_MODE_REMOTE,   expConnectRemote},
      //{ "SYS.Connect PinX=VM to PinY=Local",      pins2,      SYS_VI_MODE_SE,     pins3,      SYS_VI_MODE_LOCAL,    expConnectLocal },
        { "SYS.Connect PinX=SE to PinY=SE",         pins1,      SYS_VI_MODE_SE,     pins2,      SYS_VI_MODE_SE,       expConnectSE    },
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the connect API on testPins with specified connect mode
      VERBOSE(SYS.Connect(test.testPins1, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode1, test.testPins2, SYS_PATH_INSTRUMENT_REPLACE, test.connectMode2, UTL_VOID));

      //check calbus relay register (per board)
      checkCalbus(test.testPins1.GetSlotNumber()[SITE_1], test.expected);

      //check internal cal relay register for the testPins1 is disconnected
      checkInternalCalRly(test.testPins1, expDisconnect);

      //check internal cal relay register for the testPins2 is as expected
      checkInternalCalRly(test.testPins2, test.expected);

      //disconnect the pins
      VERBOSE(SYS.Disconnect(test.testPins1, test.testPins2));
    }
  }

  subTestHeader("SYS.Connect with VI.Connect test (Last setup wins) ");
  {
    enum TestFlow {
      VI_SYS,
      SYS_VI,
    };

    struct TestStructConnect {
      const char* id;
      //input
      const TestFlow testFlow;
      const PinM testPins;
      const SYS_CONNECT_MODE connectModeSYS;
      const VI_CONNECT_MODE connectModeVI;
      //expected
      ExpSysConnectValue expectedSYS;
      ExpSysConnectValue expectedVI;
    };

    //TODO:: Enable the test for Local, Remote, VM when it is implemented
    std::vector<TestStructConnect> const connectTests {
      // id                                           testFlow  testPins  connectModeSYS      connectModeVI   expectedSYS           expectedVI
    //{ "SYS.Connect Local then VI.Connect Local",    SYS_VI,   pins1,    SYS_VI_MODE_LOCAL,  VI_MODE_LOCAL,  expConnectLocal,      expConnectLocalVI },
    //{ "SYS.Connect Remote then VI.Connect Local",   SYS_VI,   pins1,    SYS_VI_MODE_REMOTE, VI_MODE_LOCAL,  expConnectRemote,     expConnectLocalVI },
    //{ "Sys.Connect SE then VI.Connect Local",       SYS_VI,   pins1,    SYS_VI_MODE_SE,     VI_MODE_LOCAL,  expConnectSE,         expConnectLocalVI },
    //{ "Sys.Connect SE then VI.Connect Remote",      SYS_VI,   pins1,    SYS_VI_MODE_SE,     VI_MODE_REMOTE, expConnectSE,         expConnectRemoteVI},
    //{ "VI.Connect VM  then Sys.Connect SE",         VI_SYS,   pins1,    SYS_VI_MODE_SE,     VI_MODE_VM,     expConnectSE,         expConnectVMVI    },
    //{ "VI.Connect Remote  then Sys.Connect Local",  VI_SYS,   pins1,    SYS_VI_MODE_LOCAL,  VI_MODE_REMOTE, expConnectLocal,      expConnectRemoteVI},
    //{ "VI.Connect Local  then Sys.Connect Remote",  VI_SYS,   pins1,    SYS_VI_MODE_REMOTE, VI_MODE_LOCAL,  expConnectRemote,     expConnectLocalVI },
    //{ "VI.Connect VM  then Sys.Connect SE",         VI_SYS,   pins1,    SYS_VI_MODE_SE,     VI_MODE_VM,     expConnectSE,         expConnectVMVI    },
    //{ "VI.Connect VM  then Sys.Connect VM",         VI_SYS,   pins1,    SYS_VI_MODE_VM,     VI_MODE_VM,     expConnectVM,         expConnectVMVI    }
    };

    unsigned idx(0);
    for (auto test : connectTests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << connectTests.size() << ", " << test.id;
      subTestHeader(stm.str(), 3);

      //call the sys.connect and vi.connect API based on the specified order
      if(test.testFlow == VI_SYS){
        VERBOSE(VI.Connect(test.testPins, VI_TO_DUT, test.connectModeVI));
        VERBOSE(SYS.Connect(test.testPins, SYS_PATH_INSTRUMENT_REPLACE, test.connectModeSYS, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, UTL_VOID));
      }
      else{
        VERBOSE(SYS.Connect(test.testPins, SYS_PATH_INSTRUMENT_REPLACE, test.connectModeSYS, dmmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, UTL_VOID));
        VERBOSE(VI.Connect(test.testPins, VI_TO_DUT, test.connectModeVI));
      }

      //check calbus relay register (per board)
      checkCalbus(test.testPins.GetSlotNumber()[SITE_1], test.expectedSYS);

      //check internal cal relay register for the testPins1 is disconnected
      checkInternalCalRly(test.testPins, test.expectedSYS);

      // TODO: Add checks for the shared registers (CH_CSR2_LLS and CH_CSR2_HS_RLY) when SYS.Connect Local is finalized, if it affects these registers.

      //call the disconnect API on testPins
      VERBOSE(VI.Disconnect(test.testPins));
      VERBOSE(SYS.Disconnect(test.testPins,dmmPins ));
    }
  }

  // restore to defaults
  RunTime.SetActiveSites(savedSites);
}

TEST(IsRailCoolDownDelay)
{
  PrintTestName(IsRailCoolDownDelay);
  // SPR188025 describes an diodes verheating issue on FPVIx,
  // root cause is found that each rail switching causes extra energy on diodes,
  // if accumulated energy is larger than threshold the diodes will be burned out.
  // To avoid burning dioes issue, we have to perform forced delay to wait for dioes cooling down.
  // 
  // let Enew  = [J]oules, new energy each time rail switching
  //     Ecool = [J]oules, cooling energy between rail switching
  //     Eheat = [J]oules, threshold energy
  // so that we know after N runs, accumulated energy will over threshold:
  //   Enew * N - Ecool * (N - 1) > Eheat
  // we can calculate N by below equation:
  //   N > (Eheat - Ecool) / (Enew - Ecool)
  //
  // Now we have two tests:
  //   1. switch rails more than N times so that forced delay will be triggered expectedly.
  //   2. switch rails less than N time, then perform forced wait manually so that we will not 
  //      overheat and avoid driver forced wait.
  PinML pins("pin1a");

  // enery costs, (B for balanced, P for positive, N for negative, H for 30A Rails mode)
  //   1. ENERGY_BALANCED
  //      (B or H) to P
  //      (B or H) to N
  //      P to (B or H)
  //      N to (B or H)
  //   2. ENERGY_POS_NEG
  //      P to N
  //      N to P
  // p.s. switching between B and H does not cost extra energy
  constexpr double ENERGY_BALANCED(0.128); // in [J]oules
  constexpr double ENERGY_POS_NEG(0.328);  // in [J]oules
  constexpr double ENERGY_COOLING_RATE(3.0);   // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);     // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.
  constexpr double US_TIME_RESET(ENERGY_LIMITATION / ENERGY_COOLING_RATE * 1.0e6); // required time (us) to wait for diode cooling down from energy threshold to zero (the longest waiting time)
  constexpr unsigned NUM_TOTAL_RUNS(70); // enough runs to have forced wait in driver expectedly
  constexpr double RUNTIME_NODELAY_LIMITATION(30000.0); // in us, if estimated time is larger than this value, we will have forced wait in driver

  struct ExecutionTime { // keep beginning and ending time tags for each stable runs
    Cosmos::CpuTickTime begin;
    Cosmos::CpuTickTime end;

    double diff() const { return end.time(begin); } // return second difference between begin to end
  };

  struct UserRail {
    const char* id;
    double vMax;
    double vMin;
    VIRailsModeS mode;
  };
  // user rails:                     | id           | vMax | vMin | mode                  |
  const UserRail userRailBalanced    { "Balanced"   , 25.0 , -25.0, VI_RAILS_BALANCED     };
  const UserRail userRailPositive    { "Positive"   , 60.0 ,  -1.0, VI_RAILS_POSITIVE     };
  const UserRail userRailNegative    { "Negative"   , -1.0 ,  60.0, VI_RAILS_NEGATIVE     };
  const UserRail userRailHighCurrent { "HighCurrent",  4.5 ,  -4.5, VI_RAILS_HIGH_CURRENT };

  // execute and save timestamp before/after VI.SetRailsV()
  auto runSetRailsV = [] (const PinML &pins, const UserRail &userRail, ExecutionTime &time) {
    time.begin.tag();
    VI.SetRailsV(pins, userRail.vMax, userRail.vMin, userRail.mode);
    time.end.tag();
  };

  // switching between defaultRail and switchRail, collect execution times for each switching
  auto collectExecutionTimes = [&] (const PinML &pins, const UserRail &defaultRail, const UserRail &switchRail) -> std::vector<ExecutionTime> {
    std::vector<ExecutionTime> timeRuns(NUM_TOTAL_RUNS);
    // pre-condition, set to defaultRail, wait for a long time to reset energy
    ExecutionTime defaultTime;
    runSetRailsV(pins, defaultRail, defaultTime);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET * 2); // wait enough time to reset energy

    // assume current rail state is defaultRail:
    // iteration 0: switch to switchRail
    // iteration 1: switch to defaultRail
    // iteration 2: switch to switchRail
    // continue ...
    bool isDefaultRail(true); // current rail state is defaultRail or not
    for (unsigned idx(0); idx < NUM_TOTAL_RUNS; ++idx) {
      ExecutionTime &timeRun(timeRuns[idx]);
      VERBOSE(runSetRailsV(pins, isDefaultRail ? switchRail : defaultRail, timeRun));
      isDefaultRail = !isDefaultRail;
    }
    return timeRuns;
  };

  auto validateRailsSwitchingTimes = [&] (const std::vector<ExecutionTime> &timeRuns, const bool isRailsModeUpdated) {
    std::vector<double> timeValues; // unit: us
    bool isDelayed(false); // if any switching has forced wait in driver
    for (const ExecutionTime &timeRun : timeRuns) {
      const double timeUs(timeRun.diff() * 1.0e6); // convert to us

      if (!isRailsModeUpdated) {
        // if rails mode is not updated, then switching time should be similar for each switching
        VERBOSE_CHECK(timeUs < RUNTIME_NODELAY_LIMITATION);
      }
      else {
        const bool isDelayedRun(timeUs > RUNTIME_NODELAY_LIMITATION);
        if (!isDelayed && isDelayedRun) {
          // first time to have forced wait in driver, any further switching will have forced wait
          isDelayed = true;
        }

        if (isRailsModeUpdated) {
          // how to validate:
          // consider release/debug/gcov/valgrind builds may have different execution times,
          //   1. with rails switching between two rails modes, there must be two stable sequences only (one without delay and the other with delay).
          //   2. there is a runtime limitation without delay (RUNTIME_NODELAY_LIMITATION) and first stable sequence should be below this limitation, and second sequence should be above this limitation.
          VERBOSE_CHECK(isDelayedRun == isDelayed);
        }
      }
    }
  };

  std::ostringstream stm;
  stm.str(""); stm.clear();
  stm << "Subtest " << "Rails switching between " << userRailPositive.id << " and " << userRailNegative.id;
  subTestHeader(stm.str(), 3);
  {
    const std::vector<ExecutionTime> timeRuns(collectExecutionTimes(pins, userRailPositive, userRailNegative));
    validateRailsSwitchingTimes(timeRuns, true);
  }

  stm.str(""); stm.clear();
  stm << "Subtest " << "Rails switching between " << userRailPositive.id << " and " << userRailBalanced.id;
  subTestHeader(stm.str(), 3);
  {
    const std::vector<ExecutionTime> timeRuns(collectExecutionTimes(pins, userRailPositive, userRailBalanced));
    validateRailsSwitchingTimes(timeRuns, true);
  }

  stm.str(""); stm.clear();
  stm << "Subtest " << "Rails switching between " << userRailNegative.id << " and " << userRailBalanced.id;
  subTestHeader(stm.str(), 3);
  {
    const std::vector<ExecutionTime> timeRuns(collectExecutionTimes(pins, userRailNegative, userRailBalanced));
    validateRailsSwitchingTimes(timeRuns, true);
  }

  stm.str(""); stm.clear();
  stm << "Subtest " << "Rails switching between " << userRailHighCurrent.id << " and " << userRailBalanced.id;
  subTestHeader(stm.str(), 3);
  {
    const std::vector<ExecutionTime> timeRuns(collectExecutionTimes(pins, userRailHighCurrent, userRailBalanced));
    validateRailsSwitchingTimes(timeRuns, false);
  }
}

TEST(GangingConfiguration)
{
  PrintTestName(IsGangingConfiguration);
  struct TestStructGangingConfig {
    const char* id;
    const unsigned gangFactor;
    //input
    const PinML testPins;
    const PinML affectedPins;
    const PinML nonAffectedPins;
    const FloatS maxCurrent;
    const FloatS minCurrent;
    const FloatS channelLimitI;
    const VI_CONFIG_MODE configMode;
    const double expConfigIMax;
    const double expConfigIMin;
    const double expChannelLimitI;
  };
  std::vector<TestStructGangingConfig> const tests {
    // id                                     | gangFactor | testPins       | affectedPins                 | nonAffectedPins | maxI    | minI    | channelLimitI | configMode          | expConfigIMax | expConfigIMin | expChannelLimitI
    { "Gang by 1(port A) with UTL_VOID"             ,   1,   allViA         , allViA                       , PinML()         ,      5.0, UTL_VOID, UTL_VOID     , VI_CONFIG_PULSED    , 5.0           , -5.0             , 5.0  },
    { "Gang by 2(port AB) without MinI"             ,   2,   "pin1ab"       , "pin1ab+pin2ab"              , "pin3ab+pin4ab" ,     50.0, UTL_VOID,     30.0     , VI_CONFIG_PULSED    , 50.0          , -60.0            , 30.0 },  
    { "Gang by 2(port A) with continuous mode"      ,   2,   "pin3a"        , "pin3a+pin4a"                , "pin1a+pin2a"   ,      2.5,     -5.0, UTL_VOID     , VI_CONFIG_CONTINUOUS,  2.5          ,  -5.0            , 2.5  },
    { "Gang by 3(port B) without MaxI"              ,   3,   "pin1b"        , "pin1b+pin2b+pin3b"          , "pin4b"         ,     15.0, UTL_VOID,      5.0     , VI_CONFIG_PULSED    , 15.0          , -15.0            , 5.0  },
    { "Gang by 4(port AB)"                          ,   4,   "pin1ab"       , "pin1ab+pin2ab+pin3ab+pin4ab", PinML()         ,     30.0,    -30.0,      7.5     , VI_CONFIG_PULSED    , 30.0          , -30.0            , 7.5  },
  };
  std::vector<double> const configV = { 60.0, 4.5 };
  unsigned idx(0);
  for (auto test : tests) {
    std::ostringstream stm;
    stm << "Subtest " << (++idx) << " of " << tests.size() << ", " << test.id << ", testPins:" << test.testPins << ", maxI:" << test.maxCurrent << ", minI:" << test.minCurrent << ", channelLimitI:" << test.channelLimitI << ", configMode:" << VIConfigModeS(test.configMode);
    subTestHeader(stm.str(), 3);

    const double configVMax(configV[idx % configV.size()]);
    VERBOSE(VI.SetConfig(test.testPins, test.configMode, test.maxCurrent, configVMax, test.minCurrent, UTL_VOID, test.channelLimitI));
    VERBOSE_CHECK_EQUAL(test.testPins, test.configMode, VI.GetConfigMode(test.testPins));
    VERBOSE_CHECK_EQUAL(test.nonAffectedPins, VI_CONFIG_PULSED, VI.GetConfigMode(test.nonAffectedPins));

    FloatM1D expMaxI, expMinI, expChannelLimitI;
    VERBOSE(VI.GetConfigI(test.testPins, expMaxI, expMinI, expChannelLimitI));
    VERBOSE_CHECK_CLOSE(test.testPins, test.expConfigIMax, expMaxI, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, test.expConfigIMin, expMinI, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, test.expChannelLimitI, expChannelLimitI, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, test.expConfigIMax, VI.GetConfigI(test.testPins), 0.0);
    VERBOSE(VI.GetConfigI(test.nonAffectedPins, expMaxI, expMinI, expChannelLimitI));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MAX, expMaxI, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MIN, expMinI, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MAX, expChannelLimitI, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MAX, VI.GetConfigI(test.nonAffectedPins), 0.0);

    FloatM1D expMaxV, expMinV, expChannelLimitV;
    VERBOSE(VI.GetConfigV(test.testPins, expMaxV, expMinV, expChannelLimitV));
    VERBOSE_CHECK_CLOSE(test.testPins, configVMax, expMaxV, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MIN, expMinV, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MAX, expChannelLimitV, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, configVMax, VI.GetConfigV(test.testPins), 0.0);
    VERBOSE(VI.GetConfigV(test.nonAffectedPins, expMaxV, expMinV, expChannelLimitV));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MAX, expMaxV, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MIN, expMinV, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MAX, expChannelLimitV, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MAX, VI.GetConfigV(test.nonAffectedPins), 0.0);

    FloatS1D maxConstraints, minConstraints;
    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_VFORCE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_VFORCE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_IFORCE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_CURRENT_MAX * test.gangFactor, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_CURRENT_MIN * test.gangFactor, minConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_IFORCE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MAX, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MIN, minConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_VCLAMP_MAX, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, configVMax, maxConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_VCLAMP_MAX, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_VCLAMP_MIN, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_VCLAMP_MIN, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_ICLAMP_MAX, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, test.expConfigIMax, maxConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_ICLAMP_MAX, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MAX, maxConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_ICLAMP_MIN, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, test.expConfigIMin, minConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_ICLAMP_MIN, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MIN, minConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_VMEASURE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_VMEASURE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);

    VERBOSE(VI.GetConstraints(test.testPins, VI_CONSTR_IMEASURE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_CURRENT_MAX * test.gangFactor, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.testPins, HCVI_CURRENT_MIN * test.gangFactor, minConstraints, 0.0);
    VERBOSE(VI.GetConstraints(test.nonAffectedPins, VI_CONSTR_IMEASURE, maxConstraints, minConstraints));
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MAX, maxConstraints, 0.0);
    VERBOSE_CHECK_CLOSE(test.nonAffectedPins, HCVI_CURRENT_MIN, minConstraints, 0.0);

    VERBOSE(VI.Connect(test.testPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK(checkRegister(test.affectedPins, CH_CSR2_REG_NAME, CH_CSR2, {
        { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     0     },
        { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  0     }
    }));
    VERBOSE_CHECK(checkRegister(test.affectedPins, RLY_REG_NAME, RLY, {
        { RLY_GC,    RLY_GC_OFFSET,    0 },
        { RLY_RHS1,  RLY_RHS1_OFFSET,  1 },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  1 },
        { RLY_FH1,   RLY_FH1_OFFSET,   1 },
        { RLY_FL1,   RLY_FL1_OFFSET,   1 }
    }));
    VERBOSE_CHECK(checkRegister(test.nonAffectedPins, CH_CSR2_REG_NAME, CH_CSR2, {
        { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     1  },
        { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  1  }
    }));
    VERBOSE_CHECK(checkRegister(test.nonAffectedPins, RLY_REG_NAME, RLY, {
        { RLY_GC,    RLY_GC_OFFSET,    1  },
        { RLY_RHS1,  RLY_RHS1_OFFSET,  0  },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  0  },
        { RLY_FH1,   RLY_FH1_OFFSET,   0  },
        { RLY_FL1,   RLY_FL1_OFFSET,   0  }
    }));

    VERBOSE(VI.Disconnect(test.testPins));
    VERBOSE_CHECK(checkRegister(test.affectedPins, CH_CSR2_REG_NAME, CH_CSR2, {
        { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     1  },
        { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  1  }
    }));
    VERBOSE_CHECK(checkRegister(test.affectedPins, RLY_REG_NAME, RLY, {
        { RLY_GC,    RLY_GC_OFFSET,    1  },
        { RLY_RHS1,  RLY_RHS1_OFFSET,  0  },
        { RLY_RLS1,  RLY_RLS1_OFFSET,  0  },
        { RLY_FH1,   RLY_FH1_OFFSET,   0  },
        { RLY_FL1,   RLY_FL1_OFFSET,   0  }
    }));
    VERBOSE(VI.SetConfigIndependent(test.testPins));
  }
}

TEST(NegativePinTypeAndStaticGanging)
{
  PrintTestName(IsNegativePinTypeAndStaticGanging);

  SetActiveAdapterboard("badAdapterBoard");
  SetActiveAdapterboard("badSharedPinsAdapterBoard");
}
