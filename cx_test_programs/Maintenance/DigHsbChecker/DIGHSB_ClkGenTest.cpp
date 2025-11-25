// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   062905   McFarland   New file.
// --------------------------------------------------------------------------------------------------------------------
// Background and Objective: The HSB board uses a PLL-driven clock synthesizer to precisely control the sample rate of 
//                  the digitizing process.  This clocking system has a range from 50 MHz to 105 MHz with a resolution 
//                  less than 1 Hz.  
// 
// Implementation:  This test uses the sequencer to drive the OVI to produce a pulse, which is digitized at various
//                  sample rates (clock frequencies) in the aforementioned range.  The digitized pulse data is examined
//                  to measure the pulse width of each cycle, which is then compared with an expected value.
//
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

//
// Copyright (c) 2004 LTX Corporation.
// All Rights Reserved
//

#include <sstream>
#include "TestExecApi.h"
#include "DigHsbChecker.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Prototypes
BOOL  PllSamplingClockTest (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode);

//Test Program sequence Entry Point
extern "C" TESTAPP_API CCV_STATE DIGHSB_ClkGenTest() 
{
  UINT    testPassed = 1; 

  BOOL    testChan1,
          testChan2,
          factoryTestMode;
  BOOL    verbosemode;
  UINT    slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;
  
  tester->DLogTestTitle("DIGHSB Clock Gen Test");


  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");
  factoryTestMode = tester->GetGParmBool("FactoryTestMode");
  verbosemode = tester->GetGParmBool("VerboseMode");

  // tests begin here
  if (testChan1 == TRUE)
  {
    dighsb->SetCalType(slot, DIGHSB_CHAN_1, DIGHSB_NO_CAL);
    testPassed &= PllSamplingClockTest (slot, DIGHSB_CHAN_1, factoryTestMode, verbosemode);
    if (!testPassed)
    {
      if (tester->GetModeVarBool (STOP_ON_ERROR))
        testChan2 = false;
    }
  }

  if (testChan2 == TRUE)
  {
    dighsb->SetCalType(slot, DIGHSB_CHAN_2, DIGHSB_NO_CAL);
    testPassed &= PllSamplingClockTest (slot, DIGHSB_CHAN_2, factoryTestMode, verbosemode);
  }

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}


// --------------------------------------------------------------------------------------------------------------------
//
//  PllSamplingClockTest - Gather samples, average them and return one float result.
//
// --------------------------------------------------------------------------------------------------------------------

BOOL PllSamplingClockTest (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode)
{
  bool        testPassed = true;

  char        buff          [128];
  const char        *waveform = "testwave";

  signed int        numSamples    = 3000000;
  int         sampleIndex, numHighSamples;

  UINT        startAddress  = 0;
  double      current_Limit = 50e-3;
  float*	  wave = new float [3000000];
  const double vrange = 2.0;

  // This clkFreqArray lists the frequencies that this test will exercise.  The zero is a list terminator.
  // Please note:  This function expects to see 50e6 as the first tested frequency since this freq cals the sequencer overhead.
  double      testFrequency[] = { 50e6, 55e6, 60e6, 65e6, 70e6, 75e6, 80e6, 85e6, 90e6, 95e6, 105e6 };
  int         numberTestFrequencies = sizeof(testFrequency)/sizeof(double);

  double      thisFrequency;
  double      pmuPulseWidth = 1.0;   // milliseconds
  double      measuredPulseWidth;
  int         testFrequencyIndex = 0;
  double      low_limit;
  double      high_limit;

  double      maxVolts = 2.0;
  double      minVolts = 0.0;

  factoryTestMode = tester->GetGParmBool("FactoryTestMode");

  dighsb->SetCalType(slot, channel, DIGHSB_NO_CAL);

  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  testPassed = false;
	  return testPassed;
  }

  // Route the PMU through to the ADC, to force with PMU channel 1 on Analog Bus 1:
  // Connect to the ADC through the positive side of the analog channel.  We are not driving the negative side in this test.
  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); 
  g_pmu->close_local_ground_sense(slot);

  dighsb->Connect(slot,channel,DIGHSB_CONN_ABUS_SE_P,DIGHSB_RANGE_1_25V,DIGHSB_FILTER_BYPASS);

  DigHsbSetOffsetReference(slot, channel, DIGHSB_OFFSET_GND, 0.0f);

  maxVolts =  1.25; 
  minVolts = -1.25;
  high_limit = (pmuPulseWidth * 1e-3) * 1.04;
  low_limit = (pmuPulseWidth * 1e-3) * 0.96;

  // Kick off the sequencer to produce a signal with the PMU.  Parse through the resulting waveform and measure the average
  // period in units of samples per cycle.
  // SPR 134102:  put the PMU in a known state before recording the sequence.
  // Start with a negative voltage, to ensure that the sequence will
  // explicitly change the polarity to positive.
  g_pmu->force(slot, g_pmuChan1, -1.5, vrange, current_Limit, 1.0, DcvPmu::ForceVoltage);
  g_pmu->close_relay_cal_bus(slot, g_pmuChan1); 
  g_pmu->gate_on(slot, g_pmuChan1);
  g_pmu->close_relay_cal_bus(slot, g_pmuChan1); 

  tester->ClearSequencer();                                   // clear sequencer memory
  tester->StartSequenceRecording("DigitizePulseFromPmu");     // begin record the sequence

  dighsb->DefineWaveform(slot, channel, waveform, startAddress, numSamples);
  dighsb->Start(slot, channel, waveform, FALSE, FALSE);       // Start digitizer sampling based on trigger event
  WaitWithSlotWrite(10000, slot);

  g_pmu->force(slot, g_pmuChan1, maxVolts, vrange, current_Limit, 1.0, DcvPmu::ForceVoltage);
  if (g_sysPhx)
    // On the Thctl we have settling delays that are ~~ 210uS more than the x-series
    WaitWithSlotWrite((UINT) (0.780*pmuPulseWidth*1000), slot);
  else
    WaitWithSlotWrite((UINT)pmuPulseWidth*1000, slot);
  g_pmu->force(slot, g_pmuChan1, minVolts, vrange, current_Limit, 1.0, DcvPmu::ForceVoltage);

  WaitWithSlotWrite(50000, slot);
  dighsb->Stop(slot, channel);

  tester->EndSequenceRecording(); 

  // Loop to run the sequencer and see what we got
  for(testFrequencyIndex = 0; testFrequencyIndex < numberTestFrequencies; testFrequencyIndex++)
  {
    // Force the generic PMU cache into the same state it was in before
    // recording the sequence.
    g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); 
    g_pmu->close_local_ground_sense(slot);
    g_pmu->close_relay_cal_bus(slot, g_pmuChan1); 
    g_pmu->force(slot, g_pmuChan1, -1.5, vrange, current_Limit, 1.0, DcvPmu::ForceVoltage);
    g_pmu->gate_on(slot, g_pmuChan1);

    thisFrequency = testFrequency[testFrequencyIndex];
    dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, thisFrequency);   // Set Digitizer Clock
    WaitWithSlotWrite(30000, slot);

    g_pmu->force(slot, g_pmuChan1, minVolts, vrange, current_Limit, 1.0, DcvPmu::ForceVoltage);
    g_pmu->gate_on(slot, g_pmuChan1);
    tester->StartSequence("DigitizePulseFromPmu");
    unsigned int retval = tester->WaitForSequencer(3.0);  // default = 10.0 sec
    if (retval != 1) {
        std::ostringstream buff;
        buff << "Sequencer timeout or other Sequencer error, error code = "
             << static_cast<int>(retval) ;
        tester->DLogTestMessage(1, buff.str());
        testPassed = false;
    }

    // Clean up if sequence did not finish
    tester->AbortSequence();
    dighsb->Stop(slot, channel);

    // Capture the output with the Dig:
    dighsb->ReadWaveform(slot, channel, waveform, wave, wave);     // Transfer captured signal into 'wave'

    numHighSamples = 0;

    // Go through all the samples
    for(sampleIndex = 0; sampleIndex < numSamples; sampleIndex++)
    {
      if(wave[sampleIndex] > ((maxVolts + minVolts) / 2.0))
        numHighSamples++;
    }
    measuredPulseWidth = ((double)numHighSamples) / thisFrequency;
    sprintf(buff,"  Clock Gen Test, %.0f MHz", (thisFrequency / 1e6));
    testPassed &= tester->DLog((testFrequencyIndex == 0) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, buff, measuredPulseWidth, low_limit, high_limit, U_ms, NULL, slot, channel);
  }

  //clean up and reset
  g_pmu->gate_off(slot, g_pmuChan1);
  g_pmu->init(slot);
  g_pmu->force(slot, g_pmuChan1, 0.0, vrange, 0.025, 0.05, DcvPmu::ForceVoltage);
  dighsb->Disconnect(slot, channel);
  dighsb->BoardInit(slot);
  delete [] wave;

  return testPassed;
}
