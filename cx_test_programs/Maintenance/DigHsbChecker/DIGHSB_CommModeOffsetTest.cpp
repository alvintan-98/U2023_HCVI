// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New test developed fresh for DigHSB.
//   061306   Chuck Brooks & Phil Kasiecki Major revision
// --------------------------------------------------------------------------------------------------------------------
// Hardware details:
//  The DigHSB uses an AD5545BRU DAC to force a common mode DC offset into the digitizer's ADC.  This is a dual 16-bit,
//  serial input, current output device.  One half of the DAC is used for channel 1, the other half for channel 2.
//  This checker will use the OVI for measuring since the DVM can't be guaranteed to be there for checkers.  
//  The OVI has a 16-bit ADC for its sense inputs.  Since we have a 16-bit DAC being used to test another 16-
//  bit DAC, we have a relatively large degree of uncertainty when measuring the lowest order bits.  This is
//  aggravated by the fact that the OVI has only one range, 0-16 volts.  The OVI's resolution is .24 mV per
//  count, while the DIGHSB offset DAC's resolution is .15 mV per count.  With some averaging, we can
//  check all bits in the DAC.  
//
// Implementation:  
//  1.  Set up the relays to feed the offset DAC into the Analog Bus lines and into the OVI, appropriate for
//      the particular channel under test.  Relay connections for HSB Channel 1 route the offset DAC to 
//      Analog Bus Line 2 and into OVI channel 1 Sense.  Relay connections for HSB Channel 2 route 
//      the offset DAC to Analog Bus Line 4 and into OVI channel 2 Sense.  (All done in the driver.)
//  2.  Test negative (0x0000) and positive (oxFFFF) full scale, then test the MSB.
//  3.  Sequence through all the codes, using the MSB as a "guide".  With each code, measure the voltage with this bit
//      set versus the bit cleared.  Use the MSB's voltage to discern whether the voltage change is what it should be.
//
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "math.h"
#include "TestExecApi.h"
#include "DigHsbChecker.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static UINT testCommMode (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode );

extern "C" TESTAPP_API CCV_STATE DIGHSB_CommModeOffsetTest() 
{   // The DIGHSB board uses a DAC to induce a common-mode level shift in the differential inputs.  This test is designed to 
    // confirm the functionality of this DAC.
  UINT    testPassed = 1;
  BOOL    testChan1,
          testChan2,
          factoryTestMode;
  BOOL    verbosemode;

  UINT    slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("DIGHSB Offset DAC Test");

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");
  factoryTestMode = tester->GetGParmBool("FactoryTestMode");
  verbosemode = tester->GetGParmBool("VerboseMode");

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  // tests begin here
  if (testChan1 == TRUE) 
  {
	  testPassed &= testCommMode(slot, DIGHSB_CHAN_1, factoryTestMode, verbosemode);  // (DIGHSB_CHAN_1 == 1)
  }
  if (testChan2 == TRUE) 
  {
	  testPassed &= testCommMode(slot, DIGHSB_CHAN_2, factoryTestMode, verbosemode);  // (DIGHSB_CHAN_2 == 2) 
  }

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}


UINT testCommMode (UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode)
{
  UINT      num_samples;
  UINT      channelPassed = 1;
  char      DLogMsg[128];
  double	averageMsbValue;
  double	averageMsbVoltage;
  double	averageBitValue;
  double	bitFractionOfDacSpan;
  double	expectedBitFractionOfDacSpan;
  double    upperLimit;
  double    lowerLimit;
  double	averageNegativeFullScale;
  double	averagePositiveFullScale;
  double	measuredValue;
  double    dacSpan;
  STEPREG   bitCode;
  STEPREG   dacCode;
  UINT	    sampleIndex;


  // returned depends upon which cage our HSB board is in.
  dighsb->SetCalType(slot, channel, DIGHSB_NO_CAL);

  // Close relays K53 (K139), K47 (K130), K135 (K43)
  dighsb->ConnectOffsetDacABus(slot, channel);

  // Connect PMU sense Channel to the Analog Bus.  If we're testing HSB channel 1, then we'll use PMU channel 1
  //  and be connected to Analog Bus line 2.  If we're testing HSB channel 2, then we'll use PMU channel 2
  //  and be connected to Analog Bus line 4.  The PMU connection happens automagically in ConnectAnalog:
    
  if (!g_pmu->init(slot))
  {
	  tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
	  channelPassed = 0;
  }
  UINT pmuChannel = channel == DIGHSB_CHAN_1 ? g_pmuChan1 : g_pmuChan2;
 
  g_pmu-> close_relay_analog_bus_hi(slot, pmuChannel, (channel == DIGHSB_CHAN_1)? 1 : 3 );// close force 
  g_pmu-> open_relay_analog_bus_hi(slot, pmuChannel, (channel == DIGHSB_CHAN_1)? 2 : 4 ); //open sense


  g_pmu->close_local_ground_sense(slot);
  g_pmu->gate_on(slot, pmuChannel);

  num_samples = 128;

  // Measure and test negative full scale
  // Set the offset DAC to 0x0000, should produce around -5.1 volts. // SPR 124596
  DigHsbSetOffsetDacBits(slot, channel, 0x0000);
  WaitWithSlotWrite(5000, slot);
  averageNegativeFullScale = 0.0;
  g_pmu->set_measure_mode_voltage(slot, pmuChannel, 10.0);
  for ( sampleIndex = 0 ; sampleIndex < num_samples ; sampleIndex++ )
  {
	  g_pmu->measure(slot, pmuChannel, &measuredValue);
	averageNegativeFullScale += measuredValue;
  }
  averageNegativeFullScale = averageNegativeFullScale / num_samples;
  sprintf ( DLogMsg," Negative Full-Scale Offset (0x0000)");
  double target    = -5.10; // SPR 124596
  double tolerance = 0.25;
  channelPassed &= tester->DLog(abs(DIGHSBCK_AUTONUM), DLogMsg, averageNegativeFullScale,
    target - tolerance, target + tolerance, U_V, NULL, slot, channel);  

  // Measure and test positive full scale
  // Set the offset DAC to 0xFFFF, should produce around 5.1 volts. // SPR 124596
  DigHsbSetOffsetDacBits(slot, channel, 0xFFFF);
  WaitWithSlotWrite(5000, slot);
  averagePositiveFullScale = 0.0;
  for ( sampleIndex = 0 ; sampleIndex < num_samples ; sampleIndex++ )
  {
	  g_pmu->measure(slot, pmuChannel, &measuredValue);
	averagePositiveFullScale += measuredValue;
  }
  averagePositiveFullScale = averagePositiveFullScale / num_samples;
  sprintf ( DLogMsg," Positive Full-Scale Offset (0xFFFF)");
  target = 5.10; // SPR 124596
  channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, DLogMsg, averagePositiveFullScale,
    target - tolerance, target + tolerance, U_V, NULL, slot, channel);  

  // Compute dacSpan
  dacSpan = averagePositiveFullScale - averageNegativeFullScale;

  // Test the individual bits
  // Test each bit as a fraction of dacSpan
  // calculate limits of +/- 0.01 bit value +/- 0.0003 * dacSpan

  // Test the MSB
  num_samples = 128;
  DigHsbSetOffsetDacBits(slot, channel, 0x8000);
  WaitWithSlotWrite(2000, slot);
  averageMsbValue = 0.0;
  for ( sampleIndex = 0 ; sampleIndex < num_samples ; sampleIndex++)
  {
	  g_pmu->measure(slot, pmuChannel, &measuredValue);
	averageMsbValue += measuredValue;
  }
  averageMsbVoltage = (averageMsbValue / num_samples);
  averageMsbValue = (averageMsbValue / num_samples) - averageNegativeFullScale; // Actually the difference between the MSB value and negative full scale
  bitFractionOfDacSpan = averageMsbValue / dacSpan;
  expectedBitFractionOfDacSpan = ((double)(0x8000)) / ((double)(0xFFFF));
  upperLimit = (expectedBitFractionOfDacSpan * 1.01) + 0.0003;
  lowerLimit = (expectedBitFractionOfDacSpan * 0.99) - 0.0003;
  sprintf ( DLogMsg," MeasV = %2.2f. Offset DAC Code 0x8000 (MSB)", averageMsbVoltage);
  channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, DLogMsg, bitFractionOfDacSpan, lowerLimit, upperLimit, U_V, NULL, slot, channel);

  // Test the remaining bits
  for(int bitIndex = 1; bitIndex < 15; bitIndex++) 
  {
	bitCode = 0x1 << bitIndex;
	dacCode = bitCode | 0x8000;
	num_samples = 400;
	DigHsbSetOffsetDacBits(slot, channel, dacCode);
	WaitWithSlotWrite(2000, slot);
	averageBitValue = 0.0;
	for ( sampleIndex = 0 ; sampleIndex < num_samples ; sampleIndex++)
	{
		g_pmu->measure(slot, pmuChannel, &measuredValue);
		averageBitValue += measuredValue;
	}
	averageBitValue = (averageBitValue / num_samples) - averageMsbVoltage;
	bitFractionOfDacSpan = averageBitValue / dacSpan;
	expectedBitFractionOfDacSpan = ((double)(bitCode)) / ((double)(0xFFFF));
	upperLimit = (expectedBitFractionOfDacSpan * 1.01) + 0.0003;
	lowerLimit = (expectedBitFractionOfDacSpan * 0.99) - 0.0003;
	sprintf ( DLogMsg,"MeasV = %2.2f. Offset DAC Code 0x%x", averageBitValue, dacCode);
	channelPassed &= tester->DLog(DIGHSBCK_AUTONUM, DLogMsg, bitFractionOfDacSpan, lowerLimit, upperLimit, U_V, NULL, slot, channel);
  }

  // Re-open key relays
  g_pmu->gate_off(slot, pmuChannel);
  dighsb->DisconnectOffsetDacABus(slot, channel);

  // Disconnect PMU/DIGHSB
  g_pmu->open_local_ground_sense(slot);
  g_pmu->disconnect_channel(slot, pmuChannel);
  g_pmu->init(slot);

  // Open all relays
  dighsb->Disconnect(slot, channel);

  return channelPassed;
}

