// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
//   092506   Kasiecki    Revision due to failures from memory map change
// --------------------------------------------------------------------------------------------------------------------
// Hardware Description:  The HSB board has a 14 bit ADC to digitize incoming signals.  Signal processing oversamples
//  and averages the signal up to 18 bits.  The memory is 36 bits wide, so it's width will hold two samples.  
//
// Implementation:   This is done by testing for a series of ADC bit outputs that constitute a walking one's and zero's pattern 
//  series.  Since the ADC bit outputs are the results of an analog conversion to digital, the OVI is used to drive a 
//  DC voltage to the ADC to produce the bit pattern being tested for.  With a target voltage applied to the input 
//  of the ADC, a "waveform" of DC is digitized with all of its inherent noise.  After the waveform dataset 
//  has been collected, the code looks through it to find a match with the desired bit pattern.  
//  If this bit pattern is found, then the pattern is deemed successful and the next pattern is checked.  
//  If the pattern is not found, then the average voltage of the dataset is used to compute a difference between it and 
//  the target pattern.  This difference is used to shift the voltage being fed in by the OVI and should produce precisely
//  the pattern desired.  This process is repeated up to 50 times.  With working hardware, this generally takes 2-3 tries.
//
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool test_adc_data_bits (UINT slot, UINT channel, BOOL factoryTestMode);

extern "C" TESTAPP_API CCV_STATE DIGHSB_AdcDataBitsTest() 
{   // Ensure that all output bits of the ADC are functional.

  bool    testPassed = true;
  BOOL    testChan1, 
          testChan2,
          factoryTestMode;

  UINT    slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  const char*   ADCTestName = "DIGHSB ADC Data Bits Test";

  tester->DLogTestTitle(ADCTestName);

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");
  factoryTestMode = tester->GetGParmBool("FactoryTestMode");

  dighsb->BoardInit(slot,FALSE);
  WaitWithSlotWrite(20000, slot);

  // tests begin here
  if (testChan1) 
  {
    testPassed &= test_adc_data_bits(slot, DIGHSB_CHAN_1, factoryTestMode);
    if (!testPassed) 
    {
      if (tester->GetModeVarBool (STOP_ON_ERROR))
        testChan2 = false;
    }
  }

  if (testChan2) 
  {
    testPassed &= test_adc_data_bits(slot, DIGHSB_CHAN_2, factoryTestMode);
  }

  g_testPassed &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}


// Note that for checking the lower order bits, we need to set one of the higher order bits to
// provide for an offset away from 0 volts.  Because there will inevitably be a little common-mode
// offset, we need to stay clear of 0 volts where the offset may cause us to get a negative result
// when we expect positive.  These patterns will be checked and then checked again with a reversed 
// polarity.
// Also note that these codes are left-aligned in hardware and the driver, so we treat the codes
// as 16 bits with the two least significant (instead of most significant) bits being left out.

const USHORT adcTestCodes[] = 
{
  0x2000,
  0x2004,
  0x2008,
  0x2010,
  0x2020,
  0x2040,
  0x2080,
  0x2100,
  0x2200,
  0x2400,
  0x2800,
  0x3000,
  0x6000,
  0xA000,
  0x5554,
  0xAAA8,
  0xDFFC,
  0xDFF8,
  0xDFF4,
  0xDFEC,
  0xDFDC,
  0xDFBC,
  0xDF7C,
  0xDEFC,
  0xDDFC,
  0xDBFC,
  0xD7FC,
  0xCFFC,
  0x9FFC,
  0x5FFC,
  0xFFFF        // End of list marker -- not tested.
};

// --------------------------------------------------------------------------------------------------------------------
//
//  test_adc_data_bits -- Force Current and measure voltage that get us close to a specific code.  Search measurements to match that pattern.
//
// --------------------------------------------------------------------------------------------------------------------

bool test_adc_data_bits (UINT slot, UINT channel, BOOL factoryTestMode)
{
  UINT        i, j,
              codeDetected, num_codes;
  double       set_voltage, voltageError, voltageOffset, voltageSpan, set_current;
  char        buff[200];
  const char        *waveform = "testwave";
  bool        testPassed = true;
  BOOL        verbosemode;

  const UINT  WAVESIZE = 200;

  LONG        sumMeasurement = 0;
  UINT        tryIndex = 0;
  SHORT       codeError, codeOffset, codeSpan;
  SHORT       adcCodeMagnitude;
  USHORT      testCode, adc_data[WAVESIZE];
  SHORT       avgMeasurement;

  //double      current_Limit = 30e-3;
  double      adcFullScaleVoltage = (0.625 / 0.66);

  verbosemode = tester->GetGParmBool("VerboseMode");
  
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  testPassed = false;
	  return testPassed;
  }
 
  dighsb->SetCalType(slot, channel, DIGHSB_NO_CAL);

  // Route the PMU through to the ADC:
  // Connect to the ADC through the positive side of the analog channel.  We are not driving the negative side in this test.
  dighsb->Connect(slot,channel,DIGHSB_CONN_ABUS_SE_P,DIGHSB_RANGE_1_25V,DIGHSB_FILTER_BYPASS);
  //make sure that the compensation is set to 0.
  DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_P, 0);   // Positive side
  DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_M, 0);   // Minus side

  DigHsbSetOffsetReference(slot, channel, DIGHSB_OFFSET_GND, 0.0f);
  set_voltage=0;
  g_pmu->force(g_slot, g_pmuChan1, 2.0, 2.0, 0.0001, 50.0e-3, DcvPmu::ForceCurrent); // set it to a low current

  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); 
  g_pmu->gate_off(slot, g_pmuChan1);

  // Set up the clock that feeds the ADC:
  dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, 50e6);

  // Count the number of test codes specified:
  j = 0;
  while (adcTestCodes[j] != 0xFFFF)
    j++;
  num_codes = j;
  
  bool isPrevPolNeg=false;
  // Roll through all of the test codes
  for (j=0; j<num_codes; j++)
  {
    testCode = adcTestCodes[j];
    codeDetected = false;

    // Determine voltage to force with the PMU
    if((testCode & 0x8000) == 0x8000)
    {
      adcCodeMagnitude = ~(testCode - 1);
      set_voltage = (-1.0) * (adcFullScaleVoltage * (adcCodeMagnitude / pow(2.0,15.0)));
    }
    else
      set_voltage = (adcFullScaleVoltage * (testCode / pow(2.0,15.0)));

    for(tryIndex = 0; tryIndex <= 20; tryIndex++)
    {
      // Force the set_voltage with the PMU:
      if(set_voltage > 2.0)                 // Let's not damage the board
        set_voltage = 1.0;
      //Force current and measure voltage. The current is calculated by the voltage that is needed divided by the 50Ohm resistor
      set_current = set_voltage/50.0;
      g_pmu->force(g_slot, g_pmuChan1, 2.0, 2.0, set_current, 50.0e-3, DcvPmu::ForceCurrent);
      g_pmu->gate_on(slot, g_pmuChan1);
      WaitWithSlotWrite(200, slot);// Wait for the Pmu to stabelize, fixing an intermittent failure.

      //      The following will wait 4mS if the forcing current polarity is changed.
      if (set_current > 0){ //if current testcode is positive
        if (isPrevPolNeg) WaitWithSlotWrite(4000, slot);// Dave Leip recommends a 4mS wait on the Thctl Pmu when switching polarity.
        isPrevPolNeg =false;
      }
      else{ // if forcing current is negative.
         if (!isPrevPolNeg) WaitWithSlotWrite(4000, slot);
         isPrevPolNeg =true;
      }

      dighsb->DefineWaveform(slot, channel, waveform, 0, WAVESIZE);
      dighsb->Start(slot, channel, waveform, FALSE); // Start digitizer sampling based on trigger event
      dighsb->Wait(slot, channel, 0.020f);

      dighsb->ReadBinary16BitData(slot,channel,waveform,adc_data,adc_data);

      g_pmu->gate_off(slot, g_pmuChan1);
      WaitWithSlotWrite(100, slot); // make sure it disconnects (on Phx)
       sumMeasurement = 0;
      for (i = 0; i < WAVESIZE; i++)
      {
        sumMeasurement += adc_data[i];

        if (testCode == adc_data[i])
        {
          codeDetected = true;
          break;
        }
      }
#if 0 // for debug only
      if ((testCode==0xa000)||(testCode==0x9ffc)){
        sprintf(buff, "  ADC Pattern 0x%04X,  tries = %d, measured adc_data =0x%04X,  setVoltage = %2.3f", testCode, tryIndex,adc_data[i], set_voltage);
        tester->DLogTestMessage(1,buff);
      }
#endif

      if(codeDetected)
        break;
      else
      {
        avgMeasurement = (SHORT) (sumMeasurement/WAVESIZE);
        codeError = avgMeasurement - testCode;          // Linear interpolation to convert codeError to voltageError
        codeOffset = 0x0;
        voltageOffset = 0.0;
        codeSpan = ((SHORT)pow(2.0,15.0)) - 1 - codeOffset;     // Positive only goes from 0 to (2^n - 1)
        voltageSpan = adcFullScaleVoltage - voltageOffset;
        voltageError = ((double)(codeError - codeOffset) * (voltageSpan / (double)codeSpan)) + voltageOffset;
        set_voltage -= voltageError;
      }
    } // for(tryIndex = 0; tryIndex <= 50; tryIndex++)

    // Datalog if we have a match
    if (codeDetected)
    {
      if (verbosemode)
        sprintf(buff, "  ADC Pattern 0x%04X Matched, tries = %d", testCode, tryIndex);
      else
        sprintf(buff, "  ADC Pattern 0x%04X Matched, FIVM; I=%2.3fA.  V = %2.3fV.", testCode, set_current, set_voltage);

      tester->DLog((j == 0) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, buff, testCode, testCode, testCode, U_HEX16, NULL, slot, channel);
    }
    else
    {
      testPassed = false;
      sprintf(buff,"  ADC Failed Pattern 0x%04X Test, FIVM; I=%2.3fA.  V = %2.3fV.", (testCode & 0xFFFF), set_current, set_voltage);
      tester->DLog((j == 0) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, buff, 0x0000, testCode, testCode, U_HEX16, NULL, slot, channel);
    }
  } //     for (j=0; j<(2 * num_codes); j++)

  // Disconnect PMU/DIGHSB
  g_pmu->force(g_slot, g_pmuChan1, 2.0, 2.0, 0.0001, 50.0e-3, DcvPmu::ForceCurrent); // set it to a low current
  g_pmu->gate_off(slot, g_pmuChan1);
  g_pmu->disconnect_channel(slot, g_pmuChan1);
  g_pmu->init(slot);
  g_pmu->open_local_ground_sense(slot);

  dighsb->Disconnect(slot, channel);

  return testPassed;
}
