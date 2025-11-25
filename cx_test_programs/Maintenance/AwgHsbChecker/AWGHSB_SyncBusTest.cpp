
// --------------------------------------------------------------------------------------------------------------------
//
//  Revision History
//    Date     Author        Description
//   031004   McFarland     New file, adapted from DigHsChecker.
//   080406   Kasiecki      Fixed a couple of problems preventing it from working before
//   090806   Kasiecki      Took out asynchronous test (don't need it), now do two measurements for the test
//   013007   Don Tourigny  Modified test to run on AwgHsb
//
// --------------------------------------------------------------------------------------------------------------------

// Background and Objective:

// Part of the step bus is a set of 8 pairs of control lines
// consisting of a clock line and a trigger line. This sync bus
// is used to provide synchronization and timing between
// instruments that drive signals and those that measure signals.  
// The clock line can be driven by the step bus adapter or by one
// of the boards in the digital subsystem.  If the clock line is driven 
// by the SSBA, then its frequency will be 33 MHz.  When the SSBA
// tri-states the clock line, any instrument may drive it at whatever 
// frequency is needed. The trigger lines can be driven by any instrument.
// This test uses the SBA in master mode to test the 8 sync bus lines
// of the AWGHSB.
 
// Implementation:

// 1.  Setup the AwgHsb channel 1 to connect to the ABUS
//     in single ended positive mode and set the range to 2.5 volts.
// 2.  Load a waveform into memory.
// 3.  Enable the SBA as the sync bus master.
// 4.  Enable the AWGHSB as the sync bus slave.
// 5.  Start the AwgHsb
// 6.  Check that a false trigger hasn't happenned
// 7.  Issue a trigger on the sync bus.
// 8.  Measure and compare the sample voltage output using the PMU.
// 9.  Stop the AwgHsb.
// 10. Disable the AWGHSB as the sync bus slave.
// 11. Disable the SBA as the sync bus master.
// 12. Repeat steps 3 to 11 for all sync bus lines
// 13. Repeat steps 1 to 12 for channel 2.

// -----------------------------------
// TestScape test function file.
// ----------------------------------- 

#include "TestExecApi.h"
#include "DcvPmu.h"
#include "AwgHsbChecker.h"
#include "DcvSync.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define NUMBER_SYNCBUS_LINES 8

UINT test_awghsb_syncbus(UINT slot, UINT channel);

extern "C" TESTAPP_API CCV_STATE AWGHSB_SyncBusTest() 
{
  bool testPassed = true;

  if (g_initialized == 0)
    return CCV_NOT_RUN;
  
  tester->DLogTestTitle("awghsb: SYNC Bus Test.");

  if (g_testChan1 == true) 
    testPassed &= test_awghsb_syncbus(g_slot, AWGHSB_CHAN_1);

  if (g_testChan2 == true) 
    testPassed &= test_awghsb_syncbus(g_slot, AWGHSB_CHAN_2);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}

UINT test_awghsb_syncbus(UINT slot, UINT channel)
{
  bool testPassed = true;
  char MesBuf[128];
  double pmu_volt_meas;
  double pmu_volt_exp;
  USHORT data[8] =
  { 
    0x4000,
    0x4000,
    0x4000,
    0x4000,
    0x4000,
    0x4000,
    0x4000,
    0x4000
  };		// this produces an output of 2.5 volt

  SYNCBUS_LINE sync_line[NUMBER_SYNCBUS_LINES] =
  {
    SYNCBUS_LINE_1,
    SYNCBUS_LINE_2,
    SYNCBUS_LINE_3,
    SYNCBUS_LINE_4,
    SYNCBUS_LINE_5,
    SYNCBUS_LINE_6,
    SYNCBUS_LINE_7,
    SYNCBUS_LINE_8
  };

  // Connect the AWGHSB channel to the ABUS in single ended
  // positive mode with a range of 2.5 volts and filter bypass.
  // Connect the PMU to the AWGHSB channel and gate it on.
  // Load the sample memory with 8 points representing an 
  // output of 2.5 volts.

  awghsb -> Connect(g_slot, channel, AWGHSB_CONN_ABUS_SE_P, 2.5, AWGHSB_FILTER_BYPASS);
  AwgHsbSetOffsetReference(g_slot, channel, AWGHSB_OFFSET_GND, 0);
 
  g_pmu-> close_relay_analog_bus_hi(slot, g_pmuChan1, 1);  // force
  g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
  g_pmu->close_local_ground_sense(slot);
  g_pmu->gate_on(slot, 1);
  WaitWithSlotWrite(20000, slot);
  awghsb -> Load16BitData(g_slot, channel, 0, 8, false, &data[0], false);

  for (int i = 0; i < NUMBER_SYNCBUS_LINES; i++)
  {
    bool linePassed = true;

    // set the force DAC to 0 volts
    // to check for a false trigger

    AwgHsbSetForceDacBits(g_slot, channel, 0);
    
    // enable the SBA as a sync bus master
    // enable the AWGHSB as a sync bus slave
    // start the AWGHSB waiting for a sync
    // bus trigger

    g_sync->syncBusMasterEnable(slot, sync_line[i]);// by default the source is SBA_SS_CPU
    awghsb -> ConnectSyncTrigger(g_slot, channel, AWGHSB_SYNC_TRIGGER, sync_line[i]);
    awghsb -> Start(g_slot, channel, 0, 8, 0, true, false);

    // check DAC voltage for 0 volts to test
    // that a trigger hasn't happened yet

    pmu_volt_exp = 0;
    g_pmu->measure(slot, g_pmuChan1, &pmu_volt_meas);
	// this will reset it from Auto incremental
	// and test ids will be 22010010, 22010020, 22010030,...
    int testId = abs(AWGHSBCK_AUTONUM) + (i+1)*10;
    sprintf (MesBuf, "SyncBus Line %d Unexpected Trigger Test", (i + 1));
    linePassed = tester -> DLog(testId, MesBuf, pmu_volt_meas, (pmu_volt_exp - 0.80),
                                 (pmu_volt_exp + 0.80), U_V, "", g_slot, channel);

	if (linePassed)
	{
	  // check that a trigger plays out the waveform

	  g_sync->syncBusCPUTrigger(slot, sync_line[i]);
	  WaitWithSlotWrite(20000, slot);
	  pmu_volt_exp = 2.5;
	    g_pmu->measure(slot, g_pmuChan1, &pmu_volt_meas);
	  sprintf(MesBuf, "SyncBus Line %d Trigger Test", (i + 1));
	  if (awghsb->ReadInterfaceFpgaRev(slot) > 29) // Bypass this test for BL2. cjb SPR 126795. Modified for SPR 126986 to only bypass DLog statement for BL2, not entire test
	  {
		  testId += 1000;
          linePassed &= tester -> DLog(testId, MesBuf, pmu_volt_meas, (pmu_volt_exp * 0.80),
								   (pmu_volt_exp * 1.20), U_V, "", g_slot, channel);
	  }
	}

    awghsb -> Stop(g_slot, channel);
    awghsb -> DisconnectSyncTrigger(g_slot, channel, AWGHSB_SYNC_TRIGGER);
    g_sync->syncBusMasterDisable(slot, sync_line[i]);
    testPassed &= linePassed;
  }

  g_pmu->gate_off(slot, g_pmuChan1);
  g_pmu->open_local_ground_sense(slot);
  g_pmu->disconnect_channel(slot, g_pmuChan1);
  awghsb -> Disconnect(g_slot, channel);
  g_testPassed &= testPassed;
  return testPassed;
}
