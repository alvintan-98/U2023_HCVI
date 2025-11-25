// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
//   012607   Kasiecki    Change algorithm
// --------------------------------------------------------------------------------------------------------------------
// Hardware Details: 
//  The DigHSB uses an AD5545BRU DAC to force a differential mode DC offset into the digitizer's ADC.  This is a dual
//  16-bit, serial input, current output device.  One half of the DAC drives the positive differential line, the other
//  half of the DAC drives the negative side.  The output of the DACs will produce up to 0.160 volts in this test (no
//  connection, no attentuation, no filter, no gain).
//
// Implementation:  
//  The intent is to test selected values to show that the DAC can reach both limits (0 and 0.160 V) and shows linearity.
//  Zero and the full-scale value are tested first and used as the basis for test limits for the remaining values.
//  We only test a handful of values since this is a serial input device.
//
//  An array contains a list of the DAC codes to be tested.  This test is done for each of the two DACs for each channel.
//
// --------------------------------------------------------------------------------------------------------------------
// TestScape test function file.
// --------------------------------------------------------------------------------------------------------------------

#include "TestExecApi.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

UINT  test_DiffModeCompDac (UINT slot, UINT channel, DIGHSB_COMPDAC_TYPE dacToTest, BOOL factoryTestMode);
float MeasureADC(UINT slot, UINT channel, BOOL factoryTestMode);

extern "C" TESTAPP_API CCV_STATE DIGHSB_DiffModeCompDacTest() 
{   // The HSB board uses a set of DACs that provide a skew to the differential lines.  Ensure that these DACs are functional.

  UINT    testPassed = 1;
  BOOL    testChan1,
          testChan2,
          factoryTestMode;

  UINT    slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  const char*   CompDACTestName = "DIGHSB Diff Mode Comp DAC Test";

  tester->DLogTestTitle(CompDACTestName);

   testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");
  factoryTestMode = tester->GetGParmBool("FactoryTestMode");

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  // tests begin here
  if (testChan1 == TRUE) 
  {
    dighsb->SetCalType(slot, DIGHSB_CHAN_1, DIGHSB_NO_CAL);
    testPassed &= test_DiffModeCompDac(slot, DIGHSB_CHAN_1, DIGHSB_COMPDAC_P, factoryTestMode);
    testPassed &= test_DiffModeCompDac(slot, DIGHSB_CHAN_1, DIGHSB_COMPDAC_M, factoryTestMode);    

    if (!testPassed) 
    {
      if (tester->GetModeVarBool (STOP_ON_ERROR))
        testChan2 = false;
    }
  }

  if (testChan2 == TRUE) 
  {
    dighsb->SetCalType(slot, DIGHSB_CHAN_2, DIGHSB_NO_CAL);
    testPassed &= test_DiffModeCompDac(slot, DIGHSB_CHAN_2, DIGHSB_COMPDAC_P, factoryTestMode);
    testPassed &= test_DiffModeCompDac(slot, DIGHSB_CHAN_2, DIGHSB_COMPDAC_M, factoryTestMode);    
  }

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}


#define WAVESIZE                200

// Here is the array of DAC codes to be tested in addition to both full-scale values (0x0000, 0xFFFF)

const UINT dacCodes[] = 
{
  0x4000,
  0x8000,  
  0xC000,
  0xFFFE    // Marker that designates the end of the list -- Not tested
}; 

UINT test_DiffModeCompDac (UINT slot, UINT channel, DIGHSB_COMPDAC_TYPE dacToTest, BOOL factoryTestMode)
{
  UINT      i, num_samples;
  char      buff[200];
  char      dacLabel[4];
  UINT      testPassed=1;
  UINT      testCode;
  UINT      dacCodeIndex = 0;
  double    sum1, sum2;
  double    codeMeasurement, expectedMeasurement, interpolationFactor;
  double    positiveFullScaleValue, negativeFullScaleValue;
  DIGHSB_COMPDAC_TYPE   otherDac;

  double    low_limit, high_limit;
  UINT      settlingDelay = 20;
  float     wave[WAVESIZE*10];

  if (dacToTest == DIGHSB_COMPDAC_M)
  {
    sprintf(dacLabel,"NEG");
    otherDac = DIGHSB_COMPDAC_P;
  }
  else
  {
    sprintf(dacLabel,"POS");
    otherDac = DIGHSB_COMPDAC_M;
  }

  // Set up the clock that feeds the ADC:
  dighsb->SetClock(slot, DIGHSB_CLKSEL_DDS, 50e6);

  // Set BOTH DACs to 0.  BoardInit should do this, but just to make sure....  
  DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_P, 0);   // Positive side
  DigHsbSetCompensationDacBits(slot, channel, DIGHSB_COMPDAC_M, 0);   // Minus side
  WaitWithSlotWrite(settlingDelay*1000, slot);

  dighsb->SetOffsetReference(slot, channel, DIGHSB_OFFSET_GND, 0.0);
  dighsb->Connect(slot, channel, DIGHSB_CONN_DUT_DIFF_A, DIGHSB_RANGE_2_5V, DIGHSB_FILTER_NONE);
  DigHsbConnectDUTToGnd(slot, channel, DIGHSB_CONN_DUT_DIFF_A);
  WaitWithSlotWrite(5000, slot);

  // Measure negative full scale (0x0000)
  DigHsbSetCompensationDacBits(slot, channel, dacToTest, 0x0000);
  DigHsbSetCompensationDacBits(slot, channel, otherDac, 0xFFFF);
  WaitWithSlotWrite(settlingDelay*1000*3, slot);

  num_samples = WAVESIZE;
  sum1 = 0;

  for (i = 0; i < num_samples; i++)
  {
    wave[i] = DigHsbReadADC(slot,channel);
    sum1 += wave[i];
    WaitWithSlotWrite(1, slot);
  }

  negativeFullScaleValue = sum1/(float)num_samples;

  sprintf (buff,"  %s Diff Comp DAC, Code=0x0000 (negative full scale)", dacLabel);
  if(dacToTest == DIGHSB_COMPDAC_P)
  {
    low_limit = -0.205;
    high_limit = -0.119;
  }
  else
  {
    low_limit = 0.119;
    high_limit = 0.205;
  }
  testPassed &= tester->DLog((dacToTest == DIGHSB_COMPDAC_P) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, buff, negativeFullScaleValue, low_limit, high_limit, U_V, NULL, slot, channel);

  // Measure positive full scale (0xFFFF)
  sum2 = 0;
  DigHsbSetCompensationDacBits(slot, channel, dacToTest, 0xFFFF);
  DigHsbSetCompensationDacBits(slot, channel, otherDac, 0x0000);
  WaitWithSlotWrite(settlingDelay*1000*3, slot);

  for (i = 0; i < num_samples; i++)
  {
    wave[i] = DigHsbReadADC(slot,channel);
    sum2 += wave[i];
    WaitWithSlotWrite(1, slot);
  }

  positiveFullScaleValue = sum2/(float)num_samples;

  sprintf (buff,"  %s Diff Comp DAC, Code=0xFFFF (positive full scale)", dacLabel);
   // Changing the limits per Dave Leip Recommendations. SPR#140682
  if(dacToTest == DIGHSB_COMPDAC_P)
  {
    low_limit = 0.119; //0.13;
    high_limit = 0.205; //0.19;
  }
  else
  {
    low_limit = -0.205; //-0.19;
    high_limit = -0.119; //-0.13;
  }
  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, positiveFullScaleValue, low_limit, high_limit, U_V, NULL, slot, channel);

  // Calculate the interpolation factor, used in establishing limits for the remaining tests
  interpolationFactor = ((0.160 - (-0.160))/(float)(0xFFFF - 0x0000));

  // Loop through the other DAC codes
  for(dacCodeIndex = 0; dacCodes[dacCodeIndex] != 0xFFFE; dacCodeIndex++)
  {
    testCode = dacCodes[dacCodeIndex];
    DigHsbSetCompensationDacBits(slot, channel, dacToTest, testCode);
    DigHsbSetCompensationDacBits(slot, channel, otherDac, (0xFFFF - testCode));
    WaitWithSlotWrite(settlingDelay*1000, slot);

    // Determine expected measurement
    if (dacToTest == DIGHSB_COMPDAC_M)
      expectedMeasurement = 0.160 - ((float)testCode * interpolationFactor);
    else
      expectedMeasurement = -0.160 + ((float)testCode * interpolationFactor);

     // Changing the limits per Dave Leip Recommendations. SPR#140682
    if(testCode == 0x4000)
    {
      low_limit = (dacToTest == DIGHSB_COMPDAC_P) ?  -0.12  : 0.043;
      high_limit = (dacToTest == DIGHSB_COMPDAC_P) ? -0.043 : 0.12;
    }
    else if(testCode == 0x8000)
    {
      low_limit = -0.038;
      high_limit = 0.038;
    }
    else if(testCode == 0xC000)
    {
      low_limit = (dacToTest == DIGHSB_COMPDAC_P) ? 0.043 : -0.12;
      high_limit =(dacToTest == DIGHSB_COMPDAC_P) ? 0.12  : -0.043 ;
    }
    else
    {
      low_limit = expectedMeasurement - fabs(expectedMeasurement * 0.2);
      high_limit = expectedMeasurement + fabs(expectedMeasurement * 0.2);
    }

    sum1 = 0;
    for (i = 0; i < num_samples; i++)
    {
      wave[i] = DigHsbReadADC(slot,channel);
      sum1 += wave[i];
      WaitWithSlotWrite(1, slot);
    }

    codeMeasurement = sum1/(float)num_samples;

    sprintf(buff,"  %s Diff Comp DAC, Code=0x%04X", dacLabel, testCode);
    testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, codeMeasurement, low_limit, high_limit, U_V, NULL, slot, channel);
  } // end for loop

  dighsb->Disconnect(slot, channel);

  return testPassed;
}
