
// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New test swiped and modified from DIGHSB.
// --------------------------------------------------------------------------------------------------------------------
//
//
//                  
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
  0xFFFF      
};          

extern "C" TESTAPP_API CCV_STATE AWGHSB_CommModeOffsetTest() 
{
  char buff[128];
  int i;
  double sum;
  double result;
  double prevResult;
  double measVolt;
  double hiLimit;
  double loLimit;
  double compDacActual;
  bool lastBit;
  double hiLimits[14];
  double loLimits[14];
  double max_gain;
  double min_gain;
  bool testPassed = true;

  if (g_initialized == 0)
    return CCV_NOT_RUN;

  max_gain = 170e-6;
  min_gain = 150e-6;

  tester->DLogTestTitle("awghsb: Common Mode Offset Test.");

  for (i = 0; i < 14; i++)
  {
    hiLimits[i] = ((dacCodes[i] * max_gain) + 0.010);     //The ovi is specified with an accuracy of 10mV
    loLimits[i] = ((dacCodes[i] * min_gain) - 0.010);
  }

  WaitWithSlotWrite(50000, g_slot);
  g_pmu->force(g_slot, 1, 5.5, 5.5, 0.0, 10.0e-3, DcvPmu::ForceCurrent);    
  g_pmu->close_relay_analog_bus_hi(g_slot, 1, 1 ); 

  g_pmu->set_measure_mode_voltage(g_slot, 1, 5.5);
  if (g_sysPhx){
    g_pmu->close_relay_cal_bus( g_slot,1); // Close the relays depending on the force mode
    g_pmu->close_relay_analog_bus_hi(g_slot, 1, 0x200000); //Open MLF_GND 
  }
  
  WaitWithSlotWrite(50000, g_slot);
  
  prevResult = 0;
  for (int channel = 1; channel < 3; channel++)
  {
	  if (((channel == 1) && g_testChan1) || ((channel == 2) && g_testChan2))
	  {
		  //connect channel to analog bus

		  awghsb -> Connect(g_slot, channel, AWGHSB_CONN_ABUS_SE_P, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
  		WaitWithSlotWrite(50000, g_slot);

		  //disconnect data DAC from output

		  AwgHsbSetFilter(g_slot, channel, AWGHSB_FILTER_NONE, true);

		  //bypass all attenuators

	 	  AwgHsbSetRange(g_slot, channel, 2.5, false);
	 	  WaitWithSlotWrite(20000, g_slot);

		  //set offset to GND

		  AwgHsbSetOffsetReference(g_slot, channel, AWGHSB_OFFSET_GND, 0.0);

		  //set the comp DAC to output 0V and measure

      AwgHsbSetCompensationDac(g_slot, channel, AWGHSB_COMPDAC_P, 0.0);		  
      if (g_sysPhx){
        awghsb -> CloseRelay(g_slot, channel, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_FL_GND);   // Close K138
      }
		  WaitWithSlotWrite(50000, g_slot);
		  g_pmu->measure(g_slot, 1, &compDacActual);

		  //Select internal offset

		  AwgHsbSetOffsetReference(g_slot, channel, AWGHSB_OFFSET_DAC, 0.0);
		  WaitWithSlotWrite(100000, g_slot);
		  g_pmu->gate_on(g_slot, 1);

		  i = 0;
		  lastBit = false;

		  do
		  {
		    AwgHsbSetOffsetDacBits(g_slot, channel, dacCodes[i]);
			  WaitWithSlotWrite(50000, g_slot);
			  sum = 0;

			  for (int j = 0; j < 100; j++)
			  {
				  g_pmu->measure(g_slot, 1, &measVolt);
				  measVolt -= compDacActual;
				  sum += measVolt;
			  }

			  measVolt = (sum / 100);

			  if (i == 0)
			  {
          result = measVolt;
      		hiLimit = -5.05;
				  loLimit = -7.00;
				  prevResult = measVolt;
			  }

			  else if (dacCodes[i] == 0xffff)
			  {
          lastBit = 1;
          result = measVolt;
				  hiLimit = 5.7;
				  loLimit = 5.0;
			  }

			  else
			  {
          result = (measVolt - prevResult);
				  hiLimit = hiLimits[i];
			    loLimit = loLimits[i];
			  }

			  sprintf(buff, "Common Mode DAC, @Ref0=%2.2fv. Pat = 0x%x", compDacActual, dacCodes[i]);
			  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, loLimit, hiLimit, U_V, "", g_slot, channel);
			  g_testPassed &= testPassed;

			  if ( !testPassed )
			  {
				  if (g_stopOnError)
				  {
					  g_pmu->disconnect_channel(g_slot, 1);
					  awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
					  return CCV_FAILED;
				  }
			  }

			  i++;
		  } while (lastBit != true);

		  g_pmu->gate_off(g_slot, 1);
      awghsb -> Connect(g_slot, channel, AWGHSB_CONN_NONE, AWGHSB_RANGE_NONE, AWGHSB_FILTER_BYPASS, false);
	  }
  }

  g_pmu->disconnect_channel(g_slot, 1);
  awghsb -> Disconnect(g_slot, 1 );
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
