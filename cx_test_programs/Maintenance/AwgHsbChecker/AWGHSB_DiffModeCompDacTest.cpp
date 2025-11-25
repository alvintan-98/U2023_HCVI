
// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//			     Allegretto		 Initial Test
// --------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------
// TestScape test function file.
// --------------------------------------------------------------------------------------------------------------------

#include "TestExecApi.h"
#include "DcvPmu.h"
#include "AwgHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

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
  0x8000,
  0xffff,
  0xfffe
};          

extern "C" TESTAPP_API CCV_STATE AWGHSB_DiffModeCompDacTest() 
{
	char buff[128];
	int i;
	double sum;
	double prevResult;
	double measVolt;
	double result;
	double hiLimit;
	double loLimit;
	AWGHSB_COMPDAC_TYPE dacName;
	double hiLimits[14];
	double loLimits[14];
	double max_gain;
	double min_gain;
	bool testPassed = true;
	UINT pmuPin;

  if (g_initialized == 0)
    return CCV_NOT_RUN;
 
  tester->DLogTestTitle("awghsb: Differential Mode Compensation DAC Test.");

	max_gain = 170e-6;
	min_gain = 140e-6;

	for (i = 0; i < 14; i++)
 	{
	  hiLimits[i] = ((dacCodes[i] * max_gain) + 0.010); 	//The pmu is specified with an accuracy of 10mV
	  loLimits[i] = ((dacCodes[i] * min_gain) - 0.010); 
	}
	prevResult = 0;
	for (int channel = 1; channel < 3; channel++)
  {
		if (((channel == 1) && g_testChan1) || ((channel == 2) && g_testChan2))
		{
		  for (int dac = 1; dac < 3; dac++)
		  {
			  pmuPin = ( dac== AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;
        g_pmu->force(g_slot, pmuPin, 5.5, 5.5, 0.0, 10.0e-3, DcvPmu::ForceCurrent);
			  g_pmu->close_relay_analog_bus_hi(g_slot, pmuPin, ( dac== AWGHSB_CHAN_1) ? 1 : 3); 
			  g_pmu->set_measure_mode_voltage(g_slot, pmuPin, 5.5);

				if (dac == 1)
				{
					// connect positive side of channel to analog bus 

					awghsb -> Connect(g_slot, channel, AWGHSB_CONN_ABUS_SE_P, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
					dacName = AWGHSB_COMPDAC_P;
				}

				else
				{
					// connect negative side of channel to analog bus 

					awghsb -> Connect(g_slot, channel, AWGHSB_CONN_ABUS_SE_N, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
					dacName = AWGHSB_COMPDAC_N;
				}

				// disconnect data DAC from output

	  		AwgHsbSetFilter(g_slot, channel, AWGHSB_FILTER_NONE, true);

		    // bypass all attenuators
	 	    
        AwgHsbSetRange(g_slot, channel, 2.5, false);
        WaitWithSlotWrite(20000, g_slot);

        // set offset to GND

		    AwgHsbSetOffsetReference(g_slot, channel, AWGHSB_OFFSET_GND, 0.0);

				// set the comp DAC to output 0V
				// the driver also disconnects the main DAC 
				
        AwgHsbSetCompensationDac(g_slot, channel, dacName, 0.0);
				g_pmu->gate_on(g_slot, pmuPin);

				i = 0;

				do
				{
				  AwgHsbSetCompensationDacBits(g_slot, channel, dacName, dacCodes[i]);
				  WaitWithSlotWrite(50000, g_slot);

				  sum = 0;

   			  for (int k = 0 ; k < 100 ; k++)
				  {
					  g_pmu->measure(g_slot, pmuPin, &measVolt);
					  sum += measVolt;
				  }

				  measVolt = (sum / 100);

				  if (i == 0)
				  {
				    result = measVolt;
	      	  hiLimit = 7.000;	// raised upper limit for better Cpk
					  loLimit = 5.000;
					  prevResult = measVolt;
				  }

				  else
				  {
				    result  = (prevResult - measVolt);
					  hiLimit = hiLimits[i];
				    loLimit = loLimits[i];
				  }

				  if (dac == 1)
				    sprintf(buff, "Differential Mode Compensation Positive DAC, Pat = 0x%x", dacCodes[i]);

				  else
				    sprintf(buff, "Differential Mode Compensation Negative DAC, Pat = 0x%x", dacCodes[i]);

				  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, loLimit, hiLimit, U_V, "", g_slot, channel);

				  if ( !testPassed)
				  {

  					if (g_stopOnError)
	  				{
  						g_pmu->disconnect_channel(g_slot, pmuPin);
	  					awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
						g_testPassed = FALSE;
	  					return CCV_FAILED;
	  				}
				  }

				  i++;
				} while (dacCodes[i] != 0xfffe);

				g_pmu->gate_off(g_slot, pmuPin);
				g_pmu->disconnect_channel(g_slot, pmuPin);
			}

		  awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
		}
	}
	g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
