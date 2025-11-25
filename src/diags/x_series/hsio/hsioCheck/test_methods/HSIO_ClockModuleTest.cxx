////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HSIO_ClockModuleTest.cxx
//
// Purpose: Contains HSIO ClockModule Test definition.
//
// History:
//          2009/09/16 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_ClockModuleTest.hxx"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioDcvLibrary.hxx"
#include "HsioLapisFreq.hxx"
#include "diagOpVar.hxx"                // for DiagOpVar

#define CLOCKMODULECK_AUTONUM        -1

void HSIO_ClockModuleTest::setup()
{
}

void HSIO_ClockModuleTest::cleanup()
{
}

boolean setupSDAndMeasureFreq_(int tstID, int slot, int32 dPin, double freq, EV_Pgid currPin, boolean dlogRaw){

	boolean testStatus = true;
	int32 errval, *errptr = &errval;
	char dlogStr[128];
	//double expectCount=freq; 
	double deltaFreq=freq*0.001; // 0.1% limits to catch RefClck errors

	int32 SD_SYSCLK_WINDOW_WE=0x4000; //SysClck window write enable (bit 14)
	int32 SD_SYSCLK_WINDOW_CNT4000=0xFA0;  //count =4000
	int32 SD_SYSCLK_CNT_EN = 0x1;

	//---------------------------------------------
	// Count the number of sysclks with CPU cntr
	//---------------------------------------------
	
	// Open the cpu (33.3333MHz) counter for 100 cycles to count the 
	//number of sysclks from Lapis
	int32	WrMask= SD_SYSCLK_WINDOW_WE | (SD_SYSCLK_WINDOW_CNT4000<<1);
	tr_write_int(SSCCNTCSR, currPin, WrMask, 0);
	// Start the cpu cntr to count sysclks from Lapis
	tr_write_int(SSCCNTCSR, currPin, SD_SYSCLK_CNT_EN, 0);
	
	waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

	int32 rdData = tr_read_int(TPA_0,SSCCNTCSR, currPin, errptr); // read the instruction
	int32 sysClckCount = (rdData & 0x3FFF8000)>>15;//SCRB SD_SYSCLK_CNT_RB
	
	double window_duration =  SD_SYSCLK_WINDOW_CNT4000 *  (30.0e-9);
	double sysclk = sysClckCount / window_duration ;

	int32 rdSynthFreq = tr_read_int(TPA_0,SYNTHFREQ, currPin, errptr); // read the instruction
	int32 rdSdVCal = tr_read_int(TPA_0,SDVCAL, currPin, errptr); // read the instruction
	int32 rdSYNTHCTRL = tr_read_int(TPA_0,SYNTHCTRL, currPin, errptr); // read the instruction

	int subrateNum = (rdSYNTHCTRL & 0x70) >> 4;
	double subRate= 1<<subrateNum;

	double dut_freq = 40 * sysclk / subRate ;

	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			dut_freq = freq;
	if (dlogRaw)
		sprintf(dlogStr, "dut_freq; SYNTHFREQ=0x%4x, SDVCAL=0x%4x, SYNTHCTRL=0x%4x, ClkCount =%d, sysclk=%2.2fMhz",
				rdSynthFreq, rdSdVCal,rdSYNTHCTRL, sysClckCount, sysclk/1.0e6);
	else
		sprintf(dlogStr, "dut_freq;");
	testStatus &= tester->DLog(tstID , NULL, dut_freq , 
							   freq - deltaFreq, freq+deltaFreq, U_GHz, dlogStr, slot, dPin);

	return testStatus;
}
DcvStatus HSIO_ClockModuleTest::testClockModule( EV_Pgid pinId , boolean dbg, double  FreqStart, double  FreqStop, double FreqStep ){
	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;
	//double defaultfreqTotest[]={0.252e9, 0.255e9, 0.300e9, 3.9e9, 4.0e9, 5.0e9, 6.0e9};
	double defaultfreqTotest[]={
		0.1e9, 0.999e9, 1.0e9, 1.001e9, 1.450e9, 1.456e9,
		1.460e9, 1.590e9, 1.5999e9, 1.60e9, 1.6001e9, 
		1.645e9, 1.65e9, 1.655e9, 2.910e9, 2.912e9, 
		2.915e9, 3.1999e9, 3.2e9, 3.2001e9, 3.395e9,
		3.4e9, 3.405e9, 3.9e9, 4.0e9, 6.4e9};
	int defaultfreqTotestLn = sizeof(defaultfreqTotest) / sizeof(double);
	int freqTotestLn = sizeof(defaultfreqTotest) / sizeof(double);
	HsioPinGroupFilter filtBySlot(pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());
	HsioLapisFreq Freq;
	char msgTmp[128];
	int testID=CLOCKMODULECK_AUTONUM;
	double frefToset=0.0;
	double freqTotest[freqTotestLn];
	int hsioChan , freq;
	
	for ( freq=0;freq<freqTotestLn; freq++)
		freqTotest[freq] = defaultfreqTotest[freq];
	
	if (dbg) // user defined freq for debugging
		freqTotestLn= (int) ((FreqStop - FreqStart)/FreqStep) +1;
	else if (_isExtendedMode){
			FreqStart =100e6;
			FreqStop =6400e6;
			FreqStep =1e6;
			freqTotestLn= (int) ((FreqStop - FreqStart)/FreqStep) +1;
	}
	
	for (freq=0; freq<freqTotestLn; freq++){ // loop on Freq.
		// user defined freq for debugging
		if ((dbg)||(_isExtendedMode)) frefToset = FreqStart + (FreqStep*freq);
		else frefToset = freqTotest[freq];
		pinInfoBySlot.Start();
		int currSlot = -1 ;
		for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
			int prevSlot = slot;
			slot= getDigitalSlotNum(hsioChan = currPin.GetTCResource(1));
			// Clear any lingering fails against channel 0 for this task. SPR 163206
			// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
			if ((freq == 0) && (prevSlot != slot)) {
				DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Initialize Test Status", "");
			}

			if ( currSlot == -1 ) currSlot = slot ;
			else if ( currSlot == slot ) continue ;
			//set frequency of all lapii/lanes
			//setFreq will pick the lanes out of 'pinId' for 'slot'
			bool isPass = Freq.setFreq( slot, pinId, frefToset, true/*BistMode*/ ); 
			if (( !isPass )&&(EVt_CONNECTED_TO_TESTER == TRUE)){  // if failed and not in simulation
				char dlogStr[128];
				sprintf(dlogStr, " set frequency failed. On Freq=%2.6fMHz", frefToset/1.0e6);
				tester->DLogFailMessage(slot, 1, 0, dlogStr, "");
				testStatus = false;
			}
			waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			testStatus &=setupSDAndMeasureFreq_(abs(testID), slot, 
				getPinNumberOnCard( hsioChan),
				frefToset, currPin, _dataLogRaw) ; // setup the SD and make measurements
		}
		testID+=CLOCKMODULECK_AUTONUM; //change the test ID 	
	}
	if ( testStatus == true ) 
		return DcvPass ;
	else return DcvFail ;
}


// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_ClockModuleTest::Test()
{
	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;

	DiagOpVar        ExtMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
    _isExtendedMode  = ExtMode.Boolean();

	status = testClockModule( _pinId, _dbgEnabled,_dbgFreqStart,_dbgFreqStop,_dbgFreqStep); 
		
	return (status);		

}
