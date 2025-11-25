// -------------------------------------------------------------------------
// TestScape test function file.
//
//   12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbCalibration.h"
#include "CalibrateOffsetDac.h"
#include "DigHsb/DigHsbIDriver.h"
#include "DcvMeter.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE CalibrateOffsetDac() 
{   
	if ( !g_initPassed) {
		return CCV_NOT_RUN;
	}
  tester->DLogTestTitle("DIGHSB Calibrate Offset DAC"); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
  BOOL passFlag = true;

  int slot = g_slot;
  int chan;
  StiDigHsbBoard* board = (StiDigHsbBoard*) dighsb->GetBoard(slot);
  StiDigHsbCalibration *calibration = board->GetCalibration();  

  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
  WaitWithSlotWrite(10000, slot);
  //connect cal bus to DVM on SBA board
  g_dcv_meter->ConnectDVMVoltage(slot); // using relay Connect of force Hi and Low


  for(int chanIndex = 0; chanIndex < DIGHSB_CHANS_PER_BOARD; chanIndex++) {
    chan = chanIndex+1;
    double offsetDacMeasured[3];

	//connect offset DAC to cal bus on HsbDig board
    //DigHsbConnectCalBus(slot, chan, DIGHSB_CALBUS_NONE, false);
    dighsb->SetOffsetReference(slot,chan, DIGHSB_OFFSET_DAC, 0.0);
    DigHsbConnectCalBus(slot, chan, DIGHSB_CALBUS_OFFSET_DAC, false);
    //DigHsbDumpAllRelaysInfo(slot, chan);	  
	
	//set offset DAC to low test value
	DigHsbSetOffsetDacBits(slot, chan, OFFSET_CAL_LO_TEST_VAL);
	WaitWithSlotWrite(1000, slot);
	//measure offset DAC output with DVM
	g_dcv_meter->make_meter_measurement(offsetDacMeasured[0]);
	WaitWithSlotWrite(20000, slot);

	//set offset DAC to high test value
	DigHsbSetOffsetDacBits(slot, chan, OFFSET_CAL_HI_TEST_VAL);
	WaitWithSlotWrite(1000, slot);
	//measure offset DAC with DVM
	g_dcv_meter->make_meter_measurement(offsetDacMeasured[1]);
	WaitWithSlotWrite(20000, slot);	

	//calculate gain & offset of offset DAC
	double offsetDacGainVoltsPerBit = (offsetDacMeasured[1] - offsetDacMeasured[0]) / (OFFSET_CAL_HI_TEST_VAL - OFFSET_CAL_LO_TEST_VAL);
	double offsetDacOffsetVolts = offsetDacMeasured[0] - (OFFSET_CAL_LO_TEST_VAL * offsetDacGainVoltsPerBit);
	
	calibration -> SetOffsetDacGain(chan, offsetDacGainVoltsPerBit);
    calibration -> SetOffsetDacOffset(chan, offsetDacOffsetVolts);

	//test cal factors at 0.0V
	unsigned int zeroTestVal = calibration->CalculateOffsetDacCode(chan, 0.0);
	DigHsbSetOffsetDacBits(slot, chan, zeroTestVal);
	WaitWithSlotWrite(1000, slot);
	//measure offset DAC with DVM
	g_dcv_meter->make_meter_measurement(offsetDacMeasured[2]);
	WaitWithSlotWrite(20000, slot);

	//disconnect digitizer from cal bus
	//DigHsbConnectCalBus(slot, chan, DIGHSB_CALBUS_NONE, false);
	dighsb->Disconnect(slot,chan);

	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Offset DAC FS+ ", offsetDacMeasured[1], OFFSET_DAC_LO_LIMIT, OFFSET_DAC_HI_LIMIT_P, U_V, "", slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Offset DAC FS- ", offsetDacMeasured[0], -OFFSET_DAC_HI_LIMIT_N, -OFFSET_DAC_LO_LIMIT, U_V, "", slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Offset DAC zero", offsetDacMeasured[2], -0.01, 0.01, U_V, "", slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07

    WaitWithSlotWrite(1000, slot);
  }//chanIndex

  //sba->DisconnectDVM();
  g_dcv_meter->DisconnectDVM(slot);
  g_passFlag &= passFlag;
  return passFlag ? CCV_PASSED : CCV_FAILED;

}//CalibrateOffsetDac() 

