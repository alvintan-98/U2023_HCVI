// -------------------------------------------------------------------------
// TestScape test function file.
//
//   12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbVerify.h"
#include "VerifyOffsetDac.h"
#include "DigHsb/DigHsbIDriver.h"
#include "DcvMeter.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE VerifyOffsetDac() 
{   
  BOOL passFlag = true;
  int local_DIGHSBVRF_AUTONUM;
  bool StartingNewChannel;

  if ( !g_initPassed) {
	  return CCV_NOT_RUN;
  }

  char comment[512];
  int slot = g_slot;
  int chan;
  tester->DLogTestTitle("DIGHSB Verify Offset DAC"); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/25/07

  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
  WaitWithSlotWrite(10000, g_slot);
  //connect cal bus to DVM on SBA board
  g_dcv_meter->ConnectDVMVoltage(slot); // using relay Connect of force Hi and Low

  for(int chanIndex = 0; chanIndex < DIGHSB_CHANS_PER_BOARD; chanIndex++) {
    chan = chanIndex+1;

	//connect offset DAC to cal bus on HsbDig board
    //DigHsbConnectCalBus(slot, chan, DIGHSB_CALBUS_NONE, false);
    DigHsbSetOffsetReference(slot,chan, DIGHSB_OFFSET_DAC, 0.0);
    DigHsbConnectCalBus(slot, chan, DIGHSB_CALBUS_OFFSET_DAC, false);
    //DigHsbDumpAllRelaysInfo(slot, chan);	
	WaitWithSlotWrite(5000, g_slot);

	double offsetDacMeasured[NUM_VERIFY_OFFSET_TEST_POINTS];
	double forceError[NUM_VERIFY_OFFSET_TEST_POINTS];

	for(int testIndex = 0; testIndex < NUM_VERIFY_OFFSET_TEST_POINTS; testIndex++)
	{
		StartingNewChannel = (testIndex == 0);
		//generate test points, based on DAC transfer function and number of test points
		double testPoint = OFFSET_DAC_MIN + ( testIndex * OFFSET_DAC_SPAN / (NUM_VERIFY_OFFSET_TEST_POINTS - 1) );

		//force and measure Voltage
		DigHsbSetOffsetDac(slot, chan, (float)testPoint);
		//dighsb->SetOffsetReference (slot, chan, DIGHSB_OFFSET_DAC, (float)testPoint);
		WaitWithSlotWrite(1000, g_slot);
		double meterMeasuredValue=0;
		g_dcv_meter->make_meter_measurement(meterMeasuredValue);
		offsetDacMeasured[testIndex]=meterMeasuredValue;
		//calculate error and dlog
		forceError[testIndex] = testPoint - offsetDacMeasured[testIndex];
		sprintf(comment,"  FVAL = %f", testPoint);

		if(StartingNewChannel)
		{
			local_DIGHSBVRF_AUTONUM = abs(DIGHSBVRF_AUTONUM); // Positive value causes test ID numbering to restart with the number associated with the last DLogTestTitle call
		}
		else
		{
			local_DIGHSBVRF_AUTONUM = DIGHSBVRF_AUTONUM; // Causes test ID numbers to increment per DIGHSBVRF_AUTONUM
		}
		// 2/18/08 Chuck Brooks  The tolerance is being tightened from +/- 10 mV to +/- 4 mV based upon Dick McCarthy's memo of 2/12/08.
		passFlag &= tester->DLog (local_DIGHSBVRF_AUTONUM,"  Offset DAC FV", forceError[testIndex], -0.004, 0.004, U_mV, comment, slot, chan); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/22/07
	}

	//disconnect digitizer from cal bus
	//DigHsbConnectCalBus(slot, chan, DIGHSB_CALBUS_NONE, false);
	dighsb->Disconnect(slot,chan);

    WaitWithSlotWrite(1000, g_slot);
  }//chanIndex

  //sba->DisconnectDVM();
  g_dcv_meter->DisconnectDVM(slot);


  g_passFlag &= passFlag;
  return passFlag ? CCV_PASSED : CCV_FAILED;

}//VerifyOffsetDac() 

