// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
//   041306   Kasiecki    Fixed overrange test, some code cleanup
//   041706   Kasiecki    Some cleanup
//   083006   Kasiecki    Fixed cal bus relays test (driver change broke it)
//   032207   Kasiecki    Test enhancement: test path relays for being stuck closed
//   062707   CBrooks     Disabled stuck relay tests under SPR 114822
//   061511   Asawaya     moved the datalog to execute after a measurement is done. SPR 135806.
// --------------------------------------------------------------------------------------------------------------------
// Ensure the functionality of all relays on the HSB board, where practical.  Some relays cannot be checked due to lack 
// of feedback methods for the CPU to sense contact closure.
// 
// Implementation:  This test will sequence through each relay, comparing the results between open and closed.
// -------------------------------------------------------------------------

#include "TestExecApi.h"             
#include "DigHsbChecker.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const UINT WAVESIZE = 1000;
#define PMU_SETTLE 100


// Utility/ Subtest Function Prototypes
UINT Test_Abus_Relays   (UINT slot, BOOL factoryTestMode, BOOL verbosemode);
UINT Test_Cbus_Relays   (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode);
UINT Test_Path_Relays   (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode);
UINT Test_OverRange_Bit (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode);

static void SsbaAbus1Abus2(UINT slot, BOOL connect);           // SSBA relays K0, K8, K9
static void SsbaAbus3Abus4(UINT slot, BOOL connect);           // SSBA relays K1, K12, K13
static void SsbaAbus1Abus4(UINT slot, BOOL connect);           // SSBA relays K1, K10, K13
//static void SsbaAbus2Abus3(UINT slot, BOOL connect);           // SSBA relays K1, K11, K12
static void SsbaCalForceHiSenseHi(UINT slot, BOOL connect);    // SSBA relays K4, K8, K10, K14
static void SsbaCalForceLoSenseLo(UINT slot, BOOL connect);    // SSBA relays K3, K14
static void SsbaAbus2GND(UINT slot, BOOL connect);
void connectAna(UINT slot, bool Chan1Con);

// Global Variables

// Test Program Sequencer Entry Point
extern "C" TESTAPP_API CCV_STATE DIGHSB_RelayTest() 
{
  UINT      testPassed = 1;
  BOOL      testChan1,
            testChan2,
            factoryTestMode,
            verbosemode;

  UINT      slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");
  factoryTestMode = tester->GetGParmBool("FactoryTestMode");

  verbosemode = tester->GetGParmBool("VerboseMode");

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  // tests begin here - note that ABUS and CBUS tests do both channels together
  testPassed &= Test_Abus_Relays  (slot, factoryTestMode, verbosemode);
  testPassed &= Test_Cbus_Relays  (slot, DIGHSB_CHAN_DUAL, factoryTestMode, verbosemode);

  const char*   PathRelayTestName = "DIGHSB Path Relay Test";
  tester->DLogTestTitle(PathRelayTestName);
  if (testChan1)
    testPassed &= Test_Path_Relays  (slot, DIGHSB_CHAN_1, factoryTestMode, verbosemode);
  if (testChan2)
    testPassed &= Test_Path_Relays  (slot, DIGHSB_CHAN_2, factoryTestMode, verbosemode);

  const char*   OverrangeTestName = "DIGHSB Overrange Detect Test";
  tester->DLogTestTitle(OverrangeTestName);
  if (testChan1)
    testPassed &= Test_OverRange_Bit(slot, DIGHSB_CHAN_1, factoryTestMode, verbosemode);
  if (testChan2)
    testPassed &= Test_OverRange_Bit(slot, DIGHSB_CHAN_2, factoryTestMode, verbosemode);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}

// SSBA relays K0, K8, K9
// PHX thctl K39,K38,K26
static void SsbaAbus1Abus2(UINT slot, BOOL connect)
{  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x10000 );  //LO FORCE To Lo SENSE K26
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
	  else{
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x10000 );  //LO FORCE To Lo SENSE K26
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
  }
  else{
  int ssbaRelays = SBA_RELAY_LO_FORCE_ANA1;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K8
  ssbaRelays = SBA_RELAY_LO_SENSE_ANA2;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K9
  ssbaRelays = SBA_KELVIN_LO;
  sba->SetKelvinRelay(slot,(SBA_KELVIN_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);       // SSBA relay K0
  }
}

// SSBA relays K1, K12, K13
// PHX thctl K36,K37,K22
static void SsbaAbus3Abus4(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 3 );  //HI_FORCE_ANA2  K36
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 4 );  //HI_FORCE_ANA3  K37
	  }
	  else{
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 3 );  //HI_FORCE_ANA2  K36
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 4 );  //HI_FORCE_ANA3  K37
	  }
  }
  else{
  int ssbaRelays = SBA_RELAY_HI_FORCE_ANA3;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K12
  ssbaRelays = SBA_RELAY_HI_SENSE_ANA4;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K13
  ssbaRelays = SBA_KELVIN_HI;
  sba->SetKelvinRelay(slot,(SBA_KELVIN_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);       // SSBA relay K1
  }
}

// SSBA relays K1, K10, K13
// PHX thctl K34, K37, K22
static void SsbaAbus1Abus4(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 4 );  //HI_FORCE_ANA2  K37
	  }
	  else{
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 4 );  //HI_FORCE_ANA2  K37
	  }
  }
  else{
  int ssbaRelays = SBA_RELAY_HI_FORCE_ANA1;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K10
  ssbaRelays = SBA_RELAY_HI_SENSE_ANA4;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K13
  ssbaRelays = SBA_KELVIN_HI;
  sba->SetKelvinRelay(slot,(SBA_KELVIN_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);       // SSBA relay K1
  }
}

// SSBA relays K1, K11, K12
/*static void SsbaAbus2Abus3(UINT slot, BOOL connect)
{
  int ssbaRelays = SBA_RELAY_HI_SENSE_ANA2;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K11
  ssbaRelays = SBA_RELAY_HI_FORCE_ANA3;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K12
  ssbaRelays = SBA_KELVIN_HI;
  sba->SetKelvinRelay(slot,(SBA_KELVIN_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);       // SSBA relay K1
}
*/

// connect relays K9, K15 (Ana2 to GND)
static void SsbaAbus2GND(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if(connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_FORCE_ANA1  K38
		 
	  }
	  else {
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_FORCE_ANA1  K38
	  }
  }
  else{
	  int  ssbaRelays = SBA_RELAY_LO_SENSE_ANA2;
	  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K9
	  ssbaRelays = SBA_RELAY_LO_SENSE_GND;
	  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K15
	  
  }
}

// SSBA relays K4, K10 (Force Hi to ABUS1), K5, K9, K11, K15 (Sense Hi to GND)
static void SsbaCalForceHiSenseHi(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if(connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 2 );  //HI_SENSE_ANA2  K35
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_SENSE_ANA2  K38
	  }
	  else{
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 2 );  //HI_SENSE_ANA2  K35
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_SENSE_ANA2  K38
	  }
  }
  else{
  if(connect)
    sba->ConnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_HIGH);          // Connect SSBA relays K4, K10
  else
    sba->DisconnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_HIGH);       // Disconnect SSBA relays K4, K10
  int ssbaRelays = SBA_RELAY_HI_SENSE_CAL;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K5
  ssbaRelays = SBA_RELAY_LO_SENSE_ANA2;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K9
  ssbaRelays = SBA_RELAY_HI_SENSE_ANA2;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K11
  ssbaRelays = SBA_RELAY_LO_SENSE_GND;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K15
  }
}

// SSBA relays K3, K8 (Force Lo to ABUS1), K2, K15 (Sense Lo to GND)
static void SsbaCalForceLoSenseLo(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
	  else{
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
  }
  else{
  if(connect)
    sba->ConnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_LOW);           // Connect SSBA relays K3, K8
  else
    sba->DisconnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_LOW);        // Disconnect SSBA relays K3, K8
  int ssbaRelays = SBA_RELAY_LO_SENSE_CAL;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K2
  ssbaRelays = SBA_RELAY_LO_SENSE_GND;
  sba->SetCalBusRelay(slot,(SBA_CAL_RELAY_SET)ssbaRelays,connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // SSBA relay K15
  }
}



//---------------------------------------------------------------------------------------------
//
//  Test_Abus_Relays - This function tests all Analog bus connect relays
//
//---------------------------------------------------------------------------------------------

UINT Test_Abus_Relays(UINT slot, BOOL factoryTestMode, BOOL verbosemode) 
{
  UINT            testPassed=1;
  char		  buff[128];
  double          high_limit, low_limit;
  double          result, compliance;
  UINT            sbaSlot;

  tester->DLogTestTitle("DIGHSB ABUS Relay Path Test");

  sbaSlot = SbaSlotForCageSlot(slot);
  
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  testPassed = 0;
	  return testPassed;
  }
  dighsb->Connect(slot,DIGHSB_CHAN_DUAL,DIGHSB_CONN_ABUS_DIFF,DIGHSB_RANGE_1_25V,DIGHSB_FILTER_BYPASS);

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  dighsb->SetCalType(slot, DIGHSB_CHAN_DUAL, DIGHSB_NO_CAL);

  ////////// Bus tests //////////
  compliance = 5.7;
  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);

  // The following connection connects the Analog Force relay and disconnects the sense relay. 
  //It also enables the Differential mode enable which is already set by default. 
  //As long as we are keeping the modes at default we should be fine here.

  connectAna( slot, true);

  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->set_measure_mode_voltage(slot,g_pmuChan1, compliance);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus Bus test, ABUS1, PMU ch. 1");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  g_pmu->disconnect_channel(slot,g_pmuChan1);

  g_pmu->force(slot, g_pmuChan2, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);

  connectAna( slot, false);

  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->set_measure_mode_voltage(slot, g_pmuChan2, compliance);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus Bus test, ABUS3, PMU ch. 2");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  g_pmu->disconnect_channel(slot, g_pmuChan2);

  // Bus tests with Cal force/sense - SSBA relays involved here
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);

  connectAna( slot, true);

  // ABUS2 - SSBA relays K0, K8, K9 (analog bus 1 to analog bus 2)
  SsbaAbus1Abus2(sbaSlot,TRUE);
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus Bus test, ABUS2, PMU ch. 1");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  SsbaAbus1Abus2(sbaSlot,FALSE);
  g_pmu->disconnect_channel(slot,g_pmuChan1);
  g_pmu->force(slot, g_pmuChan2, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, false);

  // ABUS4 - SSBA relays K1, K12, K13 (analog bus 3 to analog bus 4)
  SsbaAbus3Abus4(sbaSlot,TRUE);
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus Bus test, ABUS4, PMU ch. 2");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  SsbaAbus3Abus4(sbaSlot,FALSE);
  g_pmu->disconnect_channel(slot, g_pmuChan2);
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, true);

  // Connect SSBA relays K4, K10 - Cal Force Hi via ABUS1
  if (!g_sysPhx)
  sba->ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);          // Connect SSBA relays K4, K10
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus Bus test, Cal Force Hi via ABUS1");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Connect SSBA relays K3, K8 - Cal Force Lo via ABUS1
  if (g_sysPhx){
	  g_pmu->open_relay_analog_bus_hi(slot,g_pmuChan1, 3 );  //Open k36
	  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
	  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
  }
  else{
  sba->DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);       // Disconnect SSBA relays K4, K10
  sba->ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);           // Connect SSBA relays K3, K8
  }
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus Bus test, Cal Force Lo via ABUS1");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  if (g_sysPhx){
	  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
	  g_pmu->open_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
  }
  else
  sba->DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);        // Disconnect SSBA relays K3, K8

  g_pmu->disconnect_channel(slot,g_pmuChan1);
  ////////// End Bus tests //////////


  ////////// ABUS1 to Channel 1+ - test relays K8, K9 //////////
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, true);

  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;

  dighsb->SetOffsetReference(slot, DIGHSB_CHAN_DUAL, DIGHSB_OFFSET_GND, 0.0f);
  // Set up the clock
  dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, 50e6);

  // Close K8, K9
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);            // Close K8
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS1_POS);  // Close K9
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1+ test, K8, K9 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K8
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);             // Open K8
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1+ test, K8 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  // Close K8 again, open K9
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);            // Close K8
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS1_POS);   // Open K9
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1+ test, K9 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  // Re-open K8
  g_pmu->disconnect_channel(slot,g_pmuChan1);
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);             // Open K8
  ////////// End ABUS1 to Channel 1+ test //////////


  ////////// ABUS3 to Channel 1- - test relays K35 and K36 //////////
  g_pmu->force(slot, g_pmuChan2, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, false);

  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;

  // Close K35, K36
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS3_NEG);  // Close K36
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 1- test, K35, K36 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K35
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);             // Open K35
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 1- test, K35 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  // Close K35 again, open K36
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS3_NEG);   // Open K36
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 1- test, K36 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  // Re-open K35
  g_pmu->disconnect_channel(slot, g_pmuChan2);
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);             // Open K35
  ////////// End ABUS3 to Channel 1- test //////////


  ////////// ABUS2 to Channel 2+ - test relays K92, K91 and K135 //////////
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, true);

  //SsbaAbus2Abus3(sbaSlot,TRUE);                                             // Close SSBA relays K1, K11, K12
  SsbaAbus2GND(sbaSlot, TRUE);  // Close SSBA relays K9, K15
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;

  // Close K92, K91
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);              // Close K92
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS1_POS);    // Close K91
  //dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1);  // Close K135
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2+ test, K92, K91 closed and K135 Open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K92
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);               // Open K92
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2+ test, K92 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
 
  //  open K91 close 92
   dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);               // Close K92
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS1_POS);     // Open K91
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2+ test, K91 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  // Open K91, open K92, close K135
  high_limit = 0.1;
  low_limit = -0.1;
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);               // Open K92
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS1_POS);     // Open K91
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1);  // Close K135
  g_pmu->gate_on(g_slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot,g_pmuChan1, &result);
  sprintf(buff, "GND Test , Open K91,K92 and close K135");
  testPassed &= tester -> DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(g_slot,g_pmuChan1);
  
  // Re-open K92, K135
  g_pmu->disconnect_channel(slot, g_pmuChan2);
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);               // Open K92
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1);   // Open K135
  //SsbaAbus2Abus3(sbaSlot,FALSE);                                              // Open SSBA relays K1, K11, K12
  SsbaAbus2GND(sbaSlot, FALSE);                                             // Close SSBA relays K1, K11, K12
  high_limit = (compliance + 0.5);
  low_limit = (compliance - 0.5);

  ////////// End ABUS2 to Channel 2+ test - test relays K92, K91 and K135 //////////


  ////////// ABUS4 to Channel 2- - test relays K120, K43 and K106; use SSBA relays K1, K12, K13 //////////
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, true);

  SsbaAbus1Abus4(sbaSlot,TRUE);                                             // Close SSBA relays K1, K10, K13
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  // Close K43, K120, K106
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3);  // Close K43
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS3_NEG);    // Close K106
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2- test, K120, K43, K106 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K120
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);               // Open K120
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2- test, K120 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  // Close K120 again, open K106
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS3_NEG);     // Open K106
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2- test, K106 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  // Close K106 again, open K43
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS3_NEG);    // Close K106
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3);   // Open K43
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 2- test, K43 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // All done - re-open K120, K106
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_ABUS3_NEG);     // Open K106
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);               // Open K120
  SsbaAbus1Abus4(sbaSlot,FALSE);                                             // Open SSBA relays K1, K10, K13
  g_pmu->disconnect_channel(slot,g_pmuChan1);
  ////////// End ABUS4 to Channel 2- - test relays K120, K43 and K106 //////////


  ////////// ABUS1 to Channel 1 Offset ref - test K47 //////////
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, true);

  high_limit = 0.1;
  low_limit = -0.1;

  // Close K47
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);   // Close K47
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1 Offset ref test, K47 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K47
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);    // Open K47
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1 Offset ref test, K47 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  ////////// End ABUS1 to Channel 1 Offset ref - test K47 //////////


  ////////// ABUS1 to Channel 1 Offset DAC relay - test K53 //////////
  high_limit = 1.2;
  low_limit = 0.8;
  // Close K53 by setting the offset DAC to output 1.0V - compliance is 2.0V
  dighsb->SetOffsetReference(slot, DIGHSB_CHAN_1, DIGHSB_OFFSET_DAC, 1.0f);
  // Close K47 again - need it closed for this test
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);   // Close K47
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1 Offset DAC relay test, K53 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = 0.1;
  low_limit = -0.1;
  // Reset offset to GND - open K53
  dighsb->SetOffsetReference(slot, DIGHSB_CHAN_1, DIGHSB_OFFSET_GND, 0.0f);
  // Close K47 again - it was opened by the SetOffsetReference() call
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);   // Close K47
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Abus to Channel 1 Offset DAC relay test, K53 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);    // Open K47
  g_pmu->disconnect_channel(slot,g_pmuChan1);
  ////////// End ABUS1 to Channel 1 Offset DAC relay - test K53 //////////


  ////////// ABUS3 to Channel 2 Offset ref - test K130 //////////
  g_pmu->force(slot, g_pmuChan2, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, false);

  high_limit = 0.1;
  low_limit = -0.1;

  // Close K130
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);   // Close K130
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 2 Offset ref test, K130 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K130
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);    // Open K130
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 2 Offset ref test, K130 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);
  ////////// End ABUS3 to Channel 2 Offset ref - test K130 //////////


  ////////// ABUS3 to Channel 2 Offset DAC relay - test K139 //////////
  high_limit = 1.2;
  low_limit = 0.8;
  // Close K139 by setting the offset DAC to output 1.0V - compliance is 2.0V
  dighsb->SetOffsetReference(slot, DIGHSB_CHAN_2, DIGHSB_OFFSET_DAC, 1.0f);
  // Close K130 again - need it closed for this test
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);   // Close K130
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 2 Offset DAC relay test, K139 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  high_limit = 0.1;
  low_limit = -0.1;
  // Reset offset to GND - open K139
  dighsb->SetOffsetReference(slot, DIGHSB_CHAN_2, DIGHSB_OFFSET_GND, 0.0f);
  // Close K130 again - it was opened by the SetOffsetReference() call
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);   // Close K130
  g_pmu->gate_on(slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot, g_pmuChan2, &result);
  sprintf(buff, "  Abus to Channel 2 Offset DAC relay test, K139 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot, g_pmuChan2);

  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_MEAS_OFFSET_RLY, DIGHSB_MEAS_OFFSET_RLY_ABUS);    // Open K130
  g_pmu->disconnect_channel(slot, g_pmuChan2);
  ////////// End ABUS3 to Channel 2 Offset DAC relay - test K136 //////////


  // Cleanup - Disconnect PMU Local Ground Sense, gate off, disconnect
  g_pmu->gate_off(slot,g_pmuChan1);
  g_pmu->gate_off(slot, g_pmuChan2);
  g_pmu->disconnect_channel(slot,g_pmuChan1);
  g_pmu->disconnect_channel(slot, g_pmuChan2);

  // Cleanup - disconnect DIGHSB
  dighsb->SetFilter(slot,DIGHSB_CHAN_DUAL,DIGHSB_FILTER_NONE);
  dighsb->Disconnect(slot,DIGHSB_CHAN_DUAL);

  return testPassed;
}


//---------------------------------------------------------------------------------------------
//
//  Test_Cbus_Relays - This is an update from the test in DIGHS.
//
//---------------------------------------------------------------------------------------------

UINT Test_Cbus_Relays(UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode) 
{
  // This function tests all Calibration bus connect relays

  UINT            testPassed = 1;

  char		buff[128];
  double	high_limit, low_limit;

  double	result;
  double	compliance;

  UINT		sbaSlot;
  
  tester->DLogTestTitle("DIGHSB CBUS Relay Path Test");

  sbaSlot = SbaSlotForCageSlot(slot);
 					  
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  testPassed = 0;
	  return testPassed;
  }
  
  
  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  dighsb->SetCalType(slot, channel, DIGHSB_NO_CAL);

  // ********Tests Begin Here ******************
  dighsb->SetOffsetReference(slot, DIGHSB_CHAN_DUAL, DIGHSB_OFFSET_GND, 0.0f);
  // Set up the clock
  dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, 50e6);

  ////////// Cal force Hi to Channel 1+ - test relay K18 (K8 tested earlier; if it failed as stuck open there, these tests will fail as well) //////////
  compliance = 5.7;
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  g_pmu->force(slot,g_pmuChan1, compliance, compliance, 0.004, 0.005, DcvPmu::ForceCurrent);
  connectAna( slot, true);


  // Connect SSBA relays K4, K10 - Cal Force Hi to ABUS1 - for the first four tests
  if (!g_sysPhx) // connectAna does connect ANA1 to Cal Force Hi
  sba->ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);          // Connect SSBA relays K4, K10

  // Close relays
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);            // Close K8
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_POS);     // Close K18
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->set_measure_mode_voltage(slot,g_pmuChan1, compliance);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 1+ test, K8, K18 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K18
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_POS);      // Open K18
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 1+ test, K18 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Re-open K8
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);             // Open K8
  ////////// End Cal Force Hi to Channel 1+ test //////////


  ////////// Cal force Hi to Channel 1- - test relay K26 (K35 already tested) //////////
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  // Close K35, K26
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_NEG);     // Close K26
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 1- test, K35, K26 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K26
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_NEG);      // Open K26
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 1- test, K26 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Re-open K35
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);             // Open K35
  ////////// End Cal Force Hi to Channel 1- test //////////


  ////////// Cal force Hi to Channel 2+ - test relay K101 (K92 already tested) //////////
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  // Close K92, K101 - K129 already closed
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);              // Close K92
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_POS);       // Close K101
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 2+ test, K92, K101 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K101
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_POS);        // Open K101
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 2+ test, K101 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Re-open K92; K129 needed for next test
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_POS);               // Open K92
  ////////// End Cal Force Hi to Channel 2+ test //////////


  ////////// Cal force Hi to Channel 2- - test relay K108 (K120, K129 already tested) //////////
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  // Close K120, K108 - K129 already closed
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_NEG);       // Close K108
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 2- test, K120, K108 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K108
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_NEG);        // Open K108
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Channel 2- test, K108 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Re-open all relays
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);               // Open K120
  ////////// End Cal force Hi to Channel 2- test //////////

  // New series of tests - open SBA/SSBA relays K4, K10, close SSBA relays K3, K8
  if (g_sysPhx){
	  g_pmu->open_relay_analog_bus_hi(slot,g_pmuChan1, 3 );  //Open k36
	  g_pmu->close_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
	  g_pmu->close_relay_analog_bus_hi(g_slot,g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
  }
  else{
  sba->DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);       // Disconnect SSBA relays K4, K10
  sba->ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);           // Connect SSBA relays K3, K8
  }
  ////////// Cal force Lo to Channel 1- - test relay K24 (K35 already tested elsewhere) //////////
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  // Close all relays
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  dighsb->CloseRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FL_NEG);     // Close K24
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to Channel 1- test, K35, K24 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K24
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FL_NEG);      // Open K24
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to Channel 1- test, K24 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Re-open K35
  dighsb->OpenRelay(slot, DIGHSB_CHAN_1, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);             // Open K35
  ////////// End Cal force Lo to Channel 1- test //////////


  ////////// Cal force Lo to Channel 2- - test relay K119 (K120 tested earlier) //////////
  high_limit = 0.6 + 0.2;
  low_limit = 0.6 - 0.2;
  // Close K119, K120
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FL_NEG);       // Close K119
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to Channel 2- test, K120, K119 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K119
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FL_NEG);        // Open K119
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to Channel 2- test, K119 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  // Re-open K120
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_DUT_RLY, DIGHSB_DUT_RLY_ACBUS_NEG);               // Open K120
  ////////// End Cal force Lo to Channel 2- test //////////


  ////////// Cal force Lo to GND - test K138 //////////
  high_limit = 0.1;
  low_limit = -0.1;
  // Close K138
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_FL_GND);   // Close K138
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to GND test, K138 closed");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K138
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_FL_GND);    // Open K138
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to GND test, K138 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);
  ////////// End Cal force Lo to GND test //////////
  if (g_sysPhx){
	  g_pmu->open_relay_analog_bus_hi(slot,g_pmuChan1, 3 );  //Open k36
	  g_pmu->open_relay_analog_bus_lo(g_slot,g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
  }
  else
  sba->DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);        // Disconnect SSBA relays K3, K8


  ////////// Cal Force Hi to Cal Sense Hi - test K129 //////////
  SsbaCalForceHiSenseHi(sbaSlot,TRUE);                                    // Connect SSBA relays K4, K8, K10, K14
  high_limit = 0.1;
  low_limit = -0.1;

// On Phx there is a load of a 100Ohm (on the adapter board) on the Cal Sense Low and High from the relay to the back plane (R15, R141).
  //Sinse the force Current is 4mA and the load is 100 Ohm. The expected measurement will be 400mV. 
  int testId = DIGHSBCK_AUTONUM;
  if (g_sysPhx){
     high_limit = 0.400 + 0.2;
     low_limit =  0.400 - 0.2;
     testId -=20; // different testId for different limits.
  }

  // Close K129
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SH_FH);    // Close K129
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Cal Sense Hi test, K129 closed");
  testPassed &= tester->DLog(testId, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K129
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SH_FH);     // Open K129
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Hi to Cal Sense Hi test, K129 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  SsbaCalForceHiSenseHi(sbaSlot,FALSE);                                   // Disconnect SSBA relays K4, K8, K10, K14
  ////////// End Cal Force Hi to Cal Sense Hi test //////////


  ////////// Cal Force Lo to Cal Sense Lo - test K52 //////////
  SsbaCalForceLoSenseLo(sbaSlot,TRUE);                                    // Connect SSBA relays K3, K14
  high_limit = 0.1;
  low_limit = -0.1;

// On Phx there is a load of a 100Ohm (on the adapter board) on the Cal Sense Low and High from the relay to the back plane (R15, R141).
  //Sinse the force Current is 4mA and the load is 100 Ohm. The expected measurement will be 400mV. 
  testId = DIGHSBCK_AUTONUM;
  if (g_sysPhx){
     high_limit = 0.400 + 0.2;
     low_limit =  0.400 - 0.2;
     testId -=20; // different testId for different limits.
  }

  // Close K52
  dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SL_FL);    // Close K52
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to Cal Sense Lo test, K52 closed");
  testPassed &= tester->DLog(testId, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  high_limit = compliance + 0.5;
  low_limit = compliance - 0.5;
  // Open K52
  dighsb->OpenRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SL_FL);     // Open K52
  g_pmu->gate_on(slot,g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(slot,g_pmuChan1, &result);
  sprintf(buff, "  Cal Force Lo to Cal Sense Lo test, K52 open");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, NULL, slot, 0);
  g_pmu->gate_off(slot,g_pmuChan1);

  SsbaCalForceLoSenseLo(sbaSlot,FALSE);                                   // Disconnect SSBA relays K3, K14
  ////////// End Cal Force Lo to Cal Sense Lo test //////////


  // Test complete - cleanup
  g_pmu->gate_off(slot,g_pmuChan1);
  g_pmu->disconnect_channel(slot,g_pmuChan1);

  // Cleanup - disconnect DIGHSB
  dighsb->SetFilter(slot,DIGHSB_CHAN_DUAL,DIGHSB_FILTER_NONE);
  dighsb->Disconnect(slot,DIGHSB_CHAN_DUAL);

  return testPassed;
}


//---------------------------------------------------------------------------------------------
//
//  Test_Path_Relays - This function is an update from what's in DIGHR (not DIGHS).  
//
//---------------------------------------------------------------------------------------------

#define NUM_ATTENS      5
#define NUM_GAINS       3
#define NUM_FILTERS     4

UINT Test_Path_Relays(UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode)
{
  short                 i;
  double                set_voltage;
  double                result;
  double                db0_x1_gain;
  double                db0_offset[3];
  UINT  		testPassed = 1;
  char			buff[128];
  const char			*waveform = "testwave";

  UINT                  startAddress = 0;
  float                 wave[WAVESIZE];
  double                current_limit = 25e-3;
  UINT pmuPin;

  //====== Attenuator ===========================================================================================

  // The code will rather mindlessly loop through each attenuation setting:

  const char*                 attenName[NUM_ATTENS]        = { "0 dB",          // 0
                                                         "3 dB",          // 1
                                                         "6 dB",          // 2
                                                         "9 dB",          // 3
                                                         "12 dB" };       // 4

  // DB attenuation calculation == 10 ^ db/20  
  // 


  double                attenExpected[NUM_ATTENS]    = { 1.0,             //  0 dB
                                                         .707,            //  3 dB
                                                         .501,            //  6 dB
                                                         .354,            //  9 dB
                                                         .251 };          // 12 dB

  DIGHSB_ATTEN_TYPE     attens[NUM_ATTENS]           = { DIGHSB_ATTEN_0DB,  
                                                         DIGHSB_ATTEN_3DB,
                                                         DIGHSB_ATTEN_6DB,
                                                         DIGHSB_ATTEN_9DB,
                                                         DIGHSB_ATTEN_12DB };

  //====== Gain ==========================================================================================================
  const char*                 gainName[NUM_GAINS]          = { "X1",
                                                         "X4",
                                                         "X16" };

  double                gainExpected[NUM_GAINS]      = { 1.0,
                                                         4.0,
                                                         16.0 };

  DIGHSB_GAIN_TYPE      gains[NUM_GAINS]             = { DIGHSB_GAIN_X1,
                                                         DIGHSB_GAIN_X4,
                                                         DIGHSB_GAIN_X16 };

  //====== Filter ==========================================================================================================
  const char*                 filterName[NUM_FILTERS]      = { "Bypass",
                                                         "40 MHz", 
                                                         "28 MHz",
                                                         "22 MHz" };


  DIGHSB_FILTER         filters[NUM_FILTERS]         = {  DIGHSB_FILTER_BYPASS,
                                                          DIGHSB_FILTER_40MHZ,
                                                          DIGHSB_FILTER_28MHZ,
                                                          DIGHSB_FILTER_22MHZ };


  // Set up the PMU

   pmuPin = ( channel== DIGHSB_CHAN_1) ?g_pmuChan1 : g_pmuChan2;
					  
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  testPassed = 0;
	  return testPassed;
  }

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  dighsb->SetCalType( slot, channel, DIGHSB_NO_CAL);
  connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);
  g_pmu->close_local_ground_sense(slot);

  //------------------------------------------------------------------------------------------------
  dighsb->Connect(slot,channel,DIGHSB_CONN_ABUS_DIFF,DIGHSB_RANGE_1_25V,DIGHSB_FILTER_BYPASS);

  dighsb->SetOffsetReference(slot, channel, DIGHSB_OFFSET_GND, 0.0f);
  DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_P, 0x8000);
  DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_M, 0x8000);

  // Set up the clock that feeds the ADC:
  double dds_fr_freq = 50e6;
  dighsb->SetClock( slot, DIGHSB_CLKSEL_DDS, dds_fr_freq );
  WaitWithSlotWrite(20000, slot);

  //double adc_high, adc_low, pmu_volts = 0.25;
  double adc_high, adc_low, pmu_volts = 1.2;
  double expected, high_Limit, low_Limit;

  // Measure offset at each gain setting, which should be close to 0:
  for (i = 0; i < NUM_GAINS; i++)
  {
    DigHsbSetGain(slot, channel, gains[i]);
    g_pmu->force(slot, pmuPin, 0.0, 0.0, current_limit, 1.0, DcvPmu::ForceVoltage);
    connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);

    g_pmu->gate_on(slot, pmuPin);
    WaitWithSlotWrite(PMU_SETTLE*1000, slot);
    dighsb->DefineWaveform(slot, channel, waveform, startAddress, WAVESIZE);
    dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
    dighsb->Wait(slot, channel, 0.005f);
    dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
    db0_offset[i] = Avg(WAVESIZE, wave);
 
    sprintf (buff, "  Gain %s Relay Path Offset", gainName[i]);
     // Comp DAC can't compensate more than a 500 mV offset either way
    testPassed &= tester->DLog((i == 0) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, buff, db0_offset[i], -0.500, 0.500, U_V, NULL, slot, channel); 
   g_pmu->gate_off(slot,pmuPin );
  }

  DigHsbSetGain(slot, channel, DIGHSB_GAIN_X1);
  g_pmu->gate_on(slot, pmuPin);
  // g_pmu->gate_on(slot, g_pmuChan2);

  // Measure high:
  g_pmu->force(slot, pmuPin, (channel== DIGHSB_CHAN_1) ? pmu_volts : -pmu_volts, pmu_volts, current_limit, 1.0, DcvPmu::ForceVoltage);
  connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);
  g_pmu->gate_on(slot, pmuPin);

  //  g_pmu->force(slot, g_pmuChan2, -pmu_volts, pmu_volts, current_limit, 1.0, DcvPmu::ForceVoltage);
  WaitWithSlotWrite(PMU_SETTLE*1000, slot);
  dighsb->DefineWaveform(slot, channel, waveform, startAddress, WAVESIZE);
  dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
  dighsb->Wait(slot, channel, 0.005f);
  dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
  adc_high = Avg(WAVESIZE, wave);

  // Measure low:
  g_pmu->force(slot, pmuPin, ( channel== DIGHSB_CHAN_1) ? -pmu_volts : pmu_volts, pmu_volts, current_limit, 1.0, DcvPmu::ForceVoltage);
  connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);
  g_pmu->gate_on(slot, pmuPin);

  WaitWithSlotWrite(PMU_SETTLE*1000, slot);
  dighsb->DefineWaveform(slot, channel, waveform, startAddress, WAVESIZE);
  dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
  dighsb->Wait(slot, channel, 0.005f);
  dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
  adc_low = Avg(WAVESIZE, wave);

  if ( pmu_volts != 0 )
    db0_x1_gain   = (adc_high - adc_low)/(pmu_volts*2);
  else
    db0_x1_gain   = 0;

  // expected = 1.50;   // (EXPECTED GAIN)
  expected = 0.700;   // (EXPECTED GAIN)
  low_Limit = expected * 0.8f;
  high_Limit = expected * 1.2f;

  if (verbosemode)
    sprintf (buff, "  Relay Path Gain        (Expect:%.5f, Meas:%.5f, Error:%.5f)", expected, db0_x1_gain, db0_x1_gain-expected);
  else
    sprintf (buff, "  Relay Path Gain");

  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, db0_x1_gain, low_Limit, high_Limit, U_V, NULL, slot, channel);

  // The rest of these checks rely heavily on this gain and offsets just calculated.  So if the gain and/or offset measurements fail, we
  // won't bother with the rest of the measurements.  The bad gain will lead to garbage limits for all the remaining checks.

  if (testPassed)
  {
    g_pmu->gate_off(slot, pmuPin);
    g_pmu->force(slot, pmuPin, (channel== DIGHSB_CHAN_1) ? pmu_volts : -pmu_volts, pmu_volts, current_limit, 1.0, DcvPmu::ForceVoltage);
    connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);
    g_pmu->gate_on(slot, pmuPin);

    WaitWithSlotWrite(PMU_SETTLE*1000, slot);

    DigHsbSetAttenuation ( slot, channel, DIGHSB_ATTEN_0DB );
    // ***** Check attenuator relays, paths and ratios:

    for (i = 0 ; i < NUM_ATTENS ; i++)
    {
      DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_P, 0x8000);
      DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_M, 0x8000);
      WaitWithSlotWrite(10000, slot);
      DigHsbSetAttenuation ( slot, channel, DIGHSB_ATTEN_0DB );
      WaitWithSlotWrite(10000, slot);

      // Set DIGHSB attenuation to 0 dB:
      DigHsbSetAttenuation ( slot, channel, attens[i] );

      WaitWithSlotWrite(5000, slot);
      g_pmu->gate_on(slot, pmuPin);
      WaitWithSlotWrite(5000, slot);

      // Measure with the ADC:
      dighsb->DefineWaveform(slot, channel, waveform, startAddress, WAVESIZE);
      dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
      dighsb->Wait(slot, channel, 0.005f);
      dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
      result = Avg(WAVESIZE, wave);

      result = (result - db0_offset[0]) / (pmu_volts * db0_x1_gain);
      low_Limit = attenExpected[i] * 0.9f;
      high_Limit = attenExpected[i] * 1.1f;

      if (verbosemode)
        sprintf (buff, "  Attenuation %s         (Expect:%.5f, Meas:%.5f, Error:%.5f)", attenName[i], expected, result, expected-result );
      else        
		  sprintf (buff, "  Attenuation %s", attenName[i]);

      testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_Limit, high_Limit, U_NULL, NULL, slot, channel);
      g_pmu->gate_off(slot, pmuPin);

      // Disabled relay stuck closed tests under SPR 114822, Chuck Brooks, 6/27/07
      // Check for attenuator relays stuck closed - use two cases to test all
      // The commented codes was deleted per Chuck Brooks approval on May-09-11
      // Last version that it had the commented codes was:
      // DIGHSB_RelayTest.cpp@@/main/Integration.3183/UOP_integration/13

    }

    // ***** Check gain paths and ratios:

    // Return attenuation to 0 dB:
    DigHsbSetAttenuation ( slot, channel, DIGHSB_ATTEN_0DB );

    for (i = 0 ; i < NUM_GAINS ; i++)
    {
      set_voltage = pmu_volts/gainExpected[i];

      g_pmu->force(slot, pmuPin, ( channel== DIGHSB_CHAN_1) ? set_voltage : -set_voltage, set_voltage, current_limit, 1.0, DcvPmu::ForceVoltage);
      connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);
      g_pmu->gate_on(slot, pmuPin);

      DigHsbSetGain ( slot, channel, gains[i] );

      WaitWithSlotWrite(PMU_SETTLE*1000, slot);
      // Set DIGHSB attenuation to 0 dB:
      DigHsbSetAttenuation ( slot, channel, DIGHSB_ATTEN_0DB );
      WaitWithSlotWrite(10000, slot);
      DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_P, 0x8000);
      DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_M, 0x8000);
      WaitWithSlotWrite(10000, slot);

      g_pmu->gate_on(slot, pmuPin);
	  // g_pmu->gate_on(slot, g_pmuChan2);
      WaitWithSlotWrite(5000, slot);

      dighsb->DefineWaveform(slot, channel, waveform, 0, WAVESIZE);
      dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
      dighsb->Wait(slot, channel, 0.005f);
      dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
      result = Avg(WAVESIZE, wave);
      result = (result - db0_offset[i]) / (set_voltage * db0_x1_gain);
      low_Limit = gainExpected[i] * 0.9f;
      high_Limit = gainExpected[i] * 1.1f;

      if (verbosemode)
        sprintf (buff, "  Gain %s                (Expect:%.5f, Meas:%.5f, Error:%.5f)", gainName[i], expected, result, expected-result );
      else
        sprintf (buff, "  Gain %s", gainName[i] );

      testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_Limit, high_Limit, U_NULL, NULL, slot, channel);
      g_pmu->gate_off(slot, pmuPin);
    }

    // ***** Check filter relays:

    // Set DIGHSB gain to X1:
    DigHsbSetGain ( slot, channel, DIGHSB_GAIN_X1 );
    WaitWithSlotWrite(10000, slot);

    // Set DIGHSB attenuation to 0 dB:
    DigHsbSetAttenuation ( slot, channel, DIGHSB_ATTEN_0DB );
    WaitWithSlotWrite(10000, slot);

    g_pmu->force(slot, pmuPin, ( channel== DIGHSB_CHAN_1) ? pmu_volts : -pmu_volts, pmu_volts, current_limit, 1.0, DcvPmu::ForceVoltage);
    connectAna( slot,  (channel== DIGHSB_CHAN_1) ? true: false);
    g_pmu->gate_on(slot, pmuPin);

    for (i = 0 ; i < NUM_FILTERS ; i++)
    {
      // Set DIGHSB filter to bypass:
      DigHsbSetFilter( slot, channel, filters[i] );

      WaitWithSlotWrite(5000, slot);
      // Set DIGHSB gain to X1:
      DigHsbSetGain ( slot, channel, DIGHSB_GAIN_X1 );
      WaitWithSlotWrite(10000, slot);

      // Set DIGHSB attenuation to 0 dB:
      DigHsbSetAttenuation ( slot, channel, DIGHSB_ATTEN_0DB );
      WaitWithSlotWrite(10000, slot);
      DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_P, 0x8000);
      DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_M, 0x8000);
      WaitWithSlotWrite(10000, slot);

      g_pmu->gate_on(slot,  pmuPin);
      //g_pmu->gate_on(slot, g_pmuChan2);
      WaitWithSlotWrite(5000, slot);

      dighsb->DefineWaveform(slot, channel, waveform, 0, WAVESIZE);
      dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
      dighsb->Wait(slot, channel, 0.005f);
      dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'

      result = Avg(WAVESIZE, wave);

      result = (result - db0_offset[0]) / (db0_x1_gain);
      low_Limit = pmu_volts * 0.9f;
      high_Limit = pmu_volts * 1.1f;

      if (verbosemode)
        sprintf (buff, "  Filter %s              (Expect:%.5f, Meas:%.5f, Error:%.5f)", filterName[i], expected, result, expected-result);
      else
        sprintf (buff, "  Filter %s", filterName[i]);

      testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, result, low_Limit, high_Limit, U_V, NULL, slot, channel);
      g_pmu->gate_off(slot, pmuPin);

    }
  }  //   if ( testPassed )

  g_pmu->force(slot, pmuPin, 0.0, 0.0, current_limit, 1.0, DcvPmu::ForceVoltage);
  g_pmu->gate_off(slot, pmuPin);
  g_pmu->disconnect_channel(slot, pmuPin);
  g_pmu->init(slot);
  g_pmu->open_local_ground_sense(slot);

  // reset board
  dighsb->Disconnect(slot, channel);
  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  return testPassed;
}


UINT Test_OverRange_Bit(UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode)
{
  UINT			testPassed = 1;
  char			buff[128];
  const char			*waveform = "testwave";

  UINT                  startAddress = 0;
  float                 wave[WAVESIZE];

  // on the PHX System the max current Iclamp is 25mA. The 12mA (and 24mA) should work for both x_series and PHX
  double                current_limit = 12e-3;

  BOOL                  overRange = true;
  UINT pmuPin;

  if (dighsb->ReadInterfaceFpgaRev(slot) == 29)
  {
    tester->DLogTestMessage(1,"  Skipped Overrange Bit Test - Not supported in this FPGA revision");
    return(testPassed);
  }

  // Set up the PMU
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  testPassed = 0;
	  return testPassed;
  }
  pmuPin = ( channel== DIGHSB_CHAN_1) ?g_pmuChan1 : g_pmuChan2;

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  dighsb->SetCalType(slot, channel, DIGHSB_NO_CAL);

  connectAna( slot, ( channel== DIGHSB_CHAN_1) ? true : false);

  g_pmu->close_local_ground_sense(slot);

  //------------------------------------------------------------------------------------------------
  dighsb->Connect(slot,channel,DIGHSB_CONN_ABUS_DIFF,DIGHSB_RANGE_875MV,DIGHSB_FILTER_BYPASS);
  dighsb->SetOffsetReference(slot, channel, DIGHSB_OFFSET_GND, 0.0f);

  // Set up the clock that feeds the ADC:
  double dds_fr_freq = 50e6;
  dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, dds_fr_freq);

  double pmu_volts = 0.25;

  dighsb->EnableOverRangeWarning(slot, channel);

  // Measure high:
  g_pmu->force(slot, pmuPin, ( channel== DIGHSB_CHAN_1) ? pmu_volts:-pmu_volts, pmu_volts, current_limit, 0.05, DcvPmu::ForceVoltage);
  connectAna( slot, ( channel== DIGHSB_CHAN_1) ? true : false);
  g_pmu->gate_on(slot, pmuPin);

  WaitWithSlotWrite(PMU_SETTLE*1000, slot);
  dighsb->DefineWaveform(slot, channel, waveform, startAddress, WAVESIZE);
  dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
  dighsb->Wait(slot, channel, 0.005f);
  dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'

  // We should not see an overrange condition here:
  overRange = dighsb->GetOverRangeFlag(slot, channel);

  // If the ADC is clipping, then the dig should flag an over-range condition, so look for the error.  
  // We should not have an overrange condition passed down from the measurement above.
  sprintf(buff, "  Overrange Test: overrange not expected.");
  testPassed &= tester->DLog(abs(DIGHSBCK_AUTONUM), buff, overRange, 0, 0, U_INT, NULL, slot, channel);

  // This should cause an overrange condition:
  g_pmu->force(slot, pmuPin, ( channel== DIGHSB_CHAN_1) ? 1.4 : -1.4, 1.4, 2*current_limit, 0.05, DcvPmu::ForceVoltage);
  connectAna( slot, ( channel== DIGHSB_CHAN_1) ? true : false);
  g_pmu->gate_on(slot, pmuPin);
  WaitWithSlotWrite(PMU_SETTLE*1000, slot);

  dighsb->DefineWaveform(slot, channel, waveform, startAddress, WAVESIZE);
  dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
  dighsb->Wait(slot, channel, 0.005f);
  dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
  overRange = dighsb->GetOverRangeFlag(slot, channel);

  sprintf(buff, "  Overrange Test: overrange expected.");
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, overRange, 1, 1, U_INT, NULL, slot, channel);

  // Turn off the PMU
  g_pmu->gate_off(slot, pmuPin);
  WaitWithSlotWrite(PMU_SETTLE*1000, slot);

  // Disconnect PMU
  g_pmu->disconnect_channel(slot, pmuPin);
  g_pmu->init(slot);
  g_pmu->open_local_ground_sense(slot);

  dighsb->Disconnect(slot, channel);
  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  g_testPassed &= testPassed;
  return testPassed;

}


// only one pair of ANALOG will be connected at a time depending if CHAN1 is used or CHAN2 is used.
void connectAna(UINT slot, bool Chan1Con){

	if (Chan1Con){
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan2, 3 );  //force k36
		g_pmu->close_relay_analog_bus_hi(slot,g_pmuChan1, 1 );  //force k34
	}
	else {
		g_pmu->open_relay_analog_bus_hi(slot,g_pmuChan1, 1 );  //force k34
		g_pmu->close_relay_analog_bus_hi(slot,g_pmuChan2, 3 );  //force K36
	}	
	
}
