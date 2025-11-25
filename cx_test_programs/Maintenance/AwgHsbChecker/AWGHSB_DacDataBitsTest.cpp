
//
// --------------------------------------------------------------------------------------------------------------------
//    Revision History
//
//    Date       Author        Description
//
//	             Allegretto    Initial code
//
//    3/2/2007   Don Tourigny  Changed the op amp gain to G = 14.3
//			                       Corrected paramenter error, line 136
//	
// --------------------------------------------------------------------------------------------------------------------

// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DcvPmu.h"
#include "AwgHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const UINT idacCodes[] = 
{
  0x000,
  0x008,    
  0x010,    
  0x020,    
  0x040,    
  0x080,    
  0x100,    
  0x200,         
  0x3FF,     
  0xFFF
};

//Data DAC input is in two's complement
const UINT dacCodes[] = 
{
  0x0000,
  0x0010,     
  0x0020,    
  0x0040,    
  0x0080,    
  0x0100,    
  0x0200,    
  0x0400,    
  0x0800,    
  0x1000,    
  0x2000,     
  0x4000,
  0x8000,     //-5.0V  
  0xffff
};          

extern "C" TESTAPP_API CCV_STATE AWGHSB_DacDataBitsTest() 
{
  char buff[128];
  int i;
  double sum;
  double prevResult, measVolt, expected, hiLimit, loLimit, result, maxError, offset;
  double	dacCurrent, dacGain;
  double hiLimits[13], loLimits[13], max_gain, min_gain, compDacActual;
  bool testPassed = true;

  if (g_initialized == 0)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("awghsb: DAC Data Bits Test.");

  // data DAC 

  max_gain = 180e-6;
  min_gain = 120e-6;

  for (i = 0; i < 13; i++)
  {
    //The pmu is specified with an accuracy of 10mV

    hiLimits[i] = (dacCodes[i] & 0x8000) ? (0x8000 * (min_gain * -1.0)) : ((dacCodes[i] * max_gain) + 0.010);
    loLimits[i] = (dacCodes[i] & 0x8000) ? (0x8000 * (max_gain * -1.0)) : ((dacCodes[i] * min_gain) - 0.010); 
  }

  g_pmu->force(g_slot, 1, 6.0, 6.0, 0.0, 10.0e-3, DcvPmu::ForceCurrent);
  g_pmu->close_relay_analog_bus_hi(g_slot, 1, 1); 
 
  g_pmu->set_measure_mode_voltage(g_slot, 1, 6.0);
  g_pmu->gate_on(g_slot, 1);
  prevResult = 0;
  for (int channel = 1; channel < 3; channel++)
  {
	  if (((channel == 1) && g_testChan1) || ((channel == 2) && g_testChan2))
	  {
		  // connect channel to analog bus, Data DAC is not connected,
      // at this time the driver will not accept AWGHSB_FILTER_BYPASS
      // with AwgHsbConnect, so the filters must be opened up with AwgHsbSetFilter

		  awghsb -> Connect(g_slot, channel, AWGHSB_CONN_ABUS_SE_P, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);

		  // disconnect data DAC from output

		  AwgHsbSetFilter(g_slot, channel, AWGHSB_FILTER_NONE, true);

		  // bypass all attenuators

		  AwgHsbSetRange(g_slot, channel, 2.5, false);

		  // set offset to GND

		  AwgHsbSetOffsetReference(g_slot, channel, AWGHSB_OFFSET_GND, 0.0);

		  // set comp DAC to 0V and measure

   	  AwgHsbSetCompensationDac(g_slot, channel, AWGHSB_COMPDAC_P, 0.0);
  	  WaitWithSlotWrite(50000, g_slot);
	  g_pmu->measure(g_slot, 1, &compDacActual);
		  
		  // reconnect data DAC

		  AwgHsbSetFilter(g_slot, channel, AWGHSB_FILTER_BYPASS, true);
		  
 		  // set data dac to output to half of fullscale voltage (2's complement DAC - 0 is mid-scale)

		  AwgHsbSetForceDacBits(g_slot, channel, 0);
		  WaitWithSlotWrite(10000, g_slot);

		  AwgHsbSetGain(g_slot, channel, idacCodes[0]);
		  WaitWithSlotWrite(10000, g_slot);	  
		  	  
		  dacGain = (0 * (6.0 / 1024.0));
		  dacCurrent = (((dacGain + (27.0 / 12.0)) * 1.2 * 32.0) / 10000.0);
		  expected = ((dacCurrent / 2.0) * 25.0 * 14.3);
		  g_pmu->measure(g_slot, 1, &result);
		  result -= compDacActual;
		  offset = (result - expected);
		  hiLimit = 0.200;
		  loLimit = -0.200;
 		  sprintf(buff, "AD9779 Current Gain System Offset, Expect=%2.2fv. @Ref0=%2.2fv.", expected, compDacActual);
		  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, offset, loLimit, hiLimit, U_V, "", g_slot, channel);
		  g_testPassed &= testPassed;

		  if ( !testPassed )
			{

  		  if (g_stopOnError)
				{
					awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
					g_pmu->disconnect_channel(g_slot, 1);
					return CCV_FAILED;
			  }
		  }		  
		  
		  i = 0;

      do
		  { 
   		  dacGain = idacCodes[i] * (6.0 / 1024.0);
		    dacCurrent = (((dacGain + (27.0 / 12.0)) * 1.2 * 32.0) / 10000.0);
			  expected = ((dacCurrent / 2.0) * 25.0 * 14.3);
			  //maxError = ((0.02 * dacCurrent * 25.0 * 1.01 * 14.3 * 1.02) + 0.010); 
			  // error = 1% resistor tolerance * current DAC tolerance * 2% fullscale tolerance + ovi accuracy 
        maxError = ((expected * 0.07) + 0.010);	// 7% + 10mv
			  
			  hiLimit = (expected + maxError);
			  loLimit = (expected - maxError);

			  AwgHsbSetGain(g_slot, channel, idacCodes[i]);
			  WaitWithSlotWrite(10000, g_slot);

			  sum = 0;

			  for (int j = 0 ; j < 100 ; j++)
			  {
				  g_pmu->measure(g_slot, 1, &result);
				  result = result - compDacActual - offset;
				  sum += result;
			  }

			  result = (sum / 100.0);
			  sprintf(buff, "AD9779 Current Gain DAC Code = 0x%x", idacCodes[i]);
			  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, loLimit, hiLimit, U_V, "", g_slot, channel);
		      g_testPassed &= testPassed;

			  if ( !testPassed)
			  {
				  if (g_stopOnError)
				  {
  					awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
  					g_pmu->disconnect_channel(g_slot, 1);
					  return CCV_FAILED;
				  }
			  }
			  
        i++;
      } while (idacCodes[i] != 0xfff);

		  //set AWG to maximum range

   	  AwgHsbSetRange(g_slot, channel, 2.5, false);
   	  WaitWithSlotWrite(20000, g_slot);

		  i = 0;

		  do
		  { 	  		  
		    AwgHsbSetForceDacBits(g_slot, channel, dacCodes[i]);
		    WaitWithSlotWrite(50000, g_slot);

	  	  sum = 0;

			  for (int k = 0 ; k < 100 ; k++)
			  {
				  g_pmu->measure(g_slot, 1, &measVolt);
				  measVolt -= compDacActual;
				  sum += measVolt;
			  }

			  measVolt = (sum / 100);

			  if (i == 0)
			  {
          result = measVolt;
      		hiLimit = 0.650;
				  loLimit = -0.650;
				  prevResult = measVolt;
			  }

			  else
  		  {
          result = (measVolt - prevResult);
				  hiLimit = hiLimits[i];
			    loLimit = loLimits[i];
			  }

			  sprintf(buff, "AD9779 Data DAC, Pat = 0x%x", dacCodes[i]);
			  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, loLimit, hiLimit, U_V, "", g_slot, channel);
		      g_testPassed &= testPassed;

			  if ( !testPassed)
			  {
				  if (g_stopOnError)
				  {
  					g_pmu->disconnect_channel(g_slot, 1);
  					awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
  					return CCV_FAILED;
  				}
  			}

			  i++;
      } while (dacCodes[i] != 0xffff);

		  awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
	  }
  }

  g_pmu->disconnect_channel(g_slot, 1);
  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
