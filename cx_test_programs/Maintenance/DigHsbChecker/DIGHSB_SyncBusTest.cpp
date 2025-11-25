// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
//   080406   Kasiecki    Fixed a couple of problems preventing it from working before
//   090806   Kasiecki    Took out asynchronous test (don't need it), now do two measurements for the test
// --------------------------------------------------------------------------------------------------------------------
// Background and Objective:  Part of the step bus is a set of 8 pairs of control lines consisting of a clock line and a trigger line.  
// This sync bus is used to provide synchronization and timing between instruments that drive signals and those that measure signals.  
// The clock line can be driven by the step bus adapter or by one of the boards in the digital subsystem.  If the clock line is driven 
// by the SSBA, then its frequency will be 33 MHz.  When the SSBA tri-states the clock line, any instrument may drive it at whatever 
// frequency is needed.  The trigger lines can be driven by any instrument.  This tests the 8 sync bus trigger lines in sync and async 
// modes. (verify if this tests the clock lines)
// 
// Implementation:  Connect the PMU, clear the DIG memory.  Set the PMU for a non-zero voltage output.  Connect the trigger lines one
// by one to the digitizer and trigger a measurement.  A timeout during any measurement will indicate that the corresponding trigger 
// line is non-functional.
// --------------------------------------------------------------------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"
#include "DcvPmu.h"
#include "DcvSync.h"
#include "PhxXAdapterUtils.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Utility/ Subtest Function Prototypes
static UINT test_dighsb_syncbus    (UINT slot, UINT channel, BOOL synctest, BOOL factoryTestMode);
void setupConnect(UINT slot, UINT channel);

#define SYNC_TEST  TRUE
#define ASYNC_TEST FALSE

// Test Program Sequencer Entry Point
extern "C" TESTAPP_API CCV_STATE DIGHSB_SyncBusTest() 
{   //Test Program Start 
    // Start writing your test program here.
  UINT      testPassed = 1;
  BOOL      testChan1,
            testChan2,
            factoryTestMode;

  UINT      slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("DIGHSB SyncBus Test");

  dighsb->BoardInit(slot, FALSE);
  WaitWithSlotWrite(10000, slot);

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");
  factoryTestMode = tester->GetGParmBool("FactoryTestMode");

  // tests begin here
  if (testChan1) 
  {
    testPassed &= test_dighsb_syncbus(slot, DIGHSB_CHAN_1, SYNC_TEST, factoryTestMode);
  }
  if (testChan2) 
  {
    testPassed &= test_dighsb_syncbus(slot, DIGHSB_CHAN_2, SYNC_TEST, factoryTestMode);
  }

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}


UINT test_dighsb_syncbus    (UINT slot, UINT channel, BOOL synctest, BOOL factoryTestMode)
{
  int             j;

  const double    REV1_TEST_MARGIN = 0.20;
  const int       NUMPOINTS = 100;

  double          current_limit = 30e-3;

  UINT            testPassed = 1;
  char            buff[128],
                  subtest_name_buff[128];
  const char      *waveform = "testwave";
  double          pmu_volts[] = { 0.75, 1.50 };
  double          pmu_LowerLimit[] = { 0.2, 0.5};
  float           wave[NUMPOINTS];
  double          result, 
                  lowerLimit, 
                  upperLimit, 
                  pmuMargin;
  SYNCBUS_LINE    sync_line = SYNCBUS_LINE_1;

  DIGHSB_RANGE	   range;  
  DIGHSB_CONN_TYPE connect;
  DIGHSB_FILTER    filter; 

  STISTATUS   status = STISTATUS_ERROR;

  USHORT          dummy;
  
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  return (testPassed = 0);
  }

  dighsb->SetCalType(slot, channel, DIGHSB_NO_CAL);

  // *** Setup PMU/DIGHSB *** //
  DigHsbSetOffsetReference( slot, channel, DIGHSB_OFFSET_GND, 0.0f );

  // Connect DIGHSB Channel 1 to Analog Bus Line 1 x1 no filter
  range   = DIGHSB_RANGE_1_25V;     // gain x1
  connect = DIGHSB_CONN_ABUS_SE_P;  // DIGHSB_CONN_COAX_USER; // DIGHSB_CONN_ABUS_SE_P;  // DIGHSB_CONN_ABUS_DIFF;
  filter  = DIGHSB_FILTER_BYPASS;   // DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
  dighsb->Connect(slot, channel, connect, range, filter);

  WaitWithSlotWrite(100000, slot);

  // Setup PMU to 0 Volts on CH 1
  g_pmu->force(slot, g_pmuChan1, 0.0, 1.0, current_limit, 1.0, DcvPmu::ForceVoltage);

  // Gate On PMU
 g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1);// force 
 g_pmu->gate_on(slot, g_pmuChan1);
 
  // Connect PMU Local Ground Sense (otherwise ~25mV offset!!)
  g_pmu->close_local_ground_sense(slot);

  WaitWithSlotWrite(100000, slot);
  g_sync->syncBusInit(slot);
   
  if (!g_sysPhx ){
  for (int i=1;i<OEM_CAGES;i++)
  {
    if (sba->IsSsba(SbaSlotForCageSlot(i*OEM_TESTHEAD_SLOTS)))
        sba->SyncBusInit(SbaSlotForCageSlot(i*OEM_TESTHEAD_SLOTS));
  }
  }
  for(int volt_test = 0; volt_test < 2; volt_test++)
  {
    // Setup PMU to Force Voltage on CH 1
    g_pmu->force(slot, g_pmuChan1, pmu_volts[volt_test], 2.0, current_limit, 1.0, DcvPmu::ForceVoltage);
    g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1);// force 
    if (g_sysPhx){
      // connecting sense HI and sense Lo to calbus and disconnecting the ground
      g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x80000 );
      setupConnect( slot, channel);
    }
    g_pmu->gate_on(slot, g_pmuChan1);

    // *** Test SyncBus ***
    for (int i = 1; i <= 8; i++)
    {
      switch (i)
      {
      case 1:
        sync_line = SYNCBUS_LINE_1;
        break;
      case 2:
        sync_line = SYNCBUS_LINE_2;
        break;
      case 3:
        sync_line = SYNCBUS_LINE_3;
        break;
      case 4:
        sync_line = SYNCBUS_LINE_4;
        break;
      case 5:
        sync_line = SYNCBUS_LINE_5;
        break;
      case 6:
        sync_line = SYNCBUS_LINE_6;
        break;
      case 7:
        sync_line = SYNCBUS_LINE_7;
        break;
      case 8:
        sync_line = SYNCBUS_LINE_8;
        break;
      }

      // Clear memory
      dighsb->Load16BitData(slot, channel, 0x0000, NUMPOINTS, FALSE, (USHORT *)wave, FALSE);

      // Setup SBA to Drive SyncBus Line
      g_sync->syncBusMasterEnable(slot, sync_line);

      dighsb->ConnectSyncTrigger(slot, channel, DIGHSB_SYNC_TRIGGER, sync_line);

      WaitWithSlotWrite(20000, slot);

      status = dighsb->DefineWaveform(slot, channel, waveform, 0x0000, NUMPOINTS);
      status = dighsb->Start(slot, channel, waveform, TRUE); // Start digitizer sampling based on trigger event
      dighsb->ReadRegister(slot,DIGHSB_BD_PROM, &dummy); 
      WaitWithSlotWrite(1000, slot);
      g_sync->syncBusCPUTrigger(slot, sync_line);
      dighsb->Wait(slot, channel, 0.005f);
      // Read Waveform
      dighsb->DisableBurstRead(slot, channel);
      status = dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'
      dighsb->EnableBurstRead(slot, channel);

      double sum = 0;

      for (j = 0; j < NUMPOINTS; j++)
        sum += wave[j];

      result = sum/NUMPOINTS;

      // Calculate and DLOG Result
      pmuMargin = pmu_volts[volt_test] * REV1_TEST_MARGIN;
      // July 25, 2007 Chuck Brooks SPR 115063 used to implement changes to address SPR 115251: Upper limit, remove the assumption of a 30% Voltage drop
      // upperLimit = (pmu_volts[volt_test] * 0.70) + pmuMargin;     // Anticipate a 30% voltage drop
      upperLimit = pmu_volts[volt_test] + pmuMargin;
      // Changing the limits per Dave Leip Recommendations. SPR#140682
      lowerLimit = pmu_LowerLimit[volt_test];

      sprintf (subtest_name_buff, "  SyncBus %.3f V Trigger Test, Line %d", pmu_volts[volt_test], i);

      if ( status != STISTATUS_OK )
      {
        sprintf(buff, "Line %d", i);
        tester->DLogFailMessage(slot, channel, 
          ((i == 1) && (volt_test == 0)) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM,
          "DIGHSB Syncbus Timeout", buff);
        testPassed = 0;
      }
      else {
        testPassed &= tester->DLog(((i == 1) && (volt_test == 0)) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, subtest_name_buff, result, lowerLimit, upperLimit, U_V, NULL, slot, channel);
      }

      // Must disconnect the BiBB triggers before disconnecting the CPIx triggers.
      // Disconnect all sync bus trigger lines. 
      dighsb->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_TRIGGER);
      g_sync->syncBusMasterDisable(slot, sync_line);// by default the source is SBA_SS_CPU

    }
  }  // for(volt_test)

  //Set Ch 1 voltage for 0V
  g_pmu->force(slot, g_pmuChan1, 0.0, 1.0, 0.025, 0.05, DcvPmu::ForceVoltage);

  //Open Analog 1 Bus relay on PMU
  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 1); 

  // Disconnect PMU Local Ground Sense
  g_pmu->open_local_ground_sense(slot);

  // Gate Off PMU
  g_pmu->gate_off(slot, g_pmuChan1);
  
  //Open Analog Bus relays 
  dighsb->Disconnect(slot,channel);

  return testPassed;
}

void setupConnect(UINT slot, UINT channel ){
    // closing the CalSense Hi lo so the kelvin point is in the other side of the analog relays.
    dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SH_FH);    // Close K129
    dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SL_FL);    // Close K52
    dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_FL_GND);   // Close K138
    dighsb->CloseRelay(slot, channel, DIGHSB_ABUS_CAL_RLY, DIGHSB_ABUS_CAL_RLY_FH_POS);     // Close K18 for ch1 or 101 for ch2

    PhxXAdapterUtils::controlXAdapterCalRelays( slot,
                                              false, //force_hi
                                              true, //sense_hi
                                              false, //force_low,
                                              true, //sense_low,
                                              false);//guard_hi

}
