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
// Module: HSIO_JitterTest.cxx
//
// Purpose: Contains HSIO Jitter Test definition.
//
// History:
//          2010/03/29 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_JitterTest.hxx"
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
#define CLOCKMODULECK_AUTONUM        -10
void HSIO_JitterTest::setup()
{
}

void HSIO_JitterTest::cleanup()
{
}

boolean HSIO_JitterTest::waitForJitterBusy(int slot, EV_Pgid currPinId){
	boolean ready = false;
	int32 SD_JITTER_BUSY=0x100000;
	char warningMsg[128];
	int32 errval, *errptr = &errval;

	WaitWithSlotWrite(20, slot);// wait 20uS for settling	
	int32 rdBusy = tr_read_int(TPA_0, SJITTERCSR, currPinId, errptr); 
	for (int count = 500; (!ready) && (count > 0); count--){
		WaitWithSlotWrite(20, slot);// wait 20uS for settling	
		rdBusy = tr_read_int(TPA_0, SJITTERCSR, currPinId, errptr); 
		if ((SD_JITTER_BUSY & rdBusy) == 0)
			ready = true;
	}
	if (!ready){
		sprintf (warningMsg,"*#*#*# Slot=%d;Jitter Busy timeout; SJITTERCSR =0x%x  #*#*#*",slot, rdBusy);
		tester->DLogTestMessage(0, warningMsg);	
	}
	return ready;
}
void HSIO_JitterTest::resetPI(evPinIterator pinInfoByPairs){
	int32 rdPhase=0;
	EV_Pgid currPin;
	int hsioChan, slot, pinOnCard;
	int32 errval, *errptr = &errval;
	int32 SD_JITTER_DIAG_DOWN=0x200000; //Writing this bit sends 1 Down pulse to Lapis if SD_DIAG_EN is true.
	boolean firstTime=true;
	
	pinInfoByPairs.Start();
	for (currPin = pinInfoByPairs.Next(); !pinInfoByPairs.Done(); currPin = pinInfoByPairs.Next()) { 
		hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);	
		pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		
		waitForBpestBusy(currPin, BPEST_SD_BUSY);
		rdPhase= tr_read_int(TPA_0, LNPICTRL2, currPin, errptr); // read the instructions
		//tester->DLogTestMessage(1,"rdPhase_ = %d", rdPhase);
		for (int i = 0; i<rdPhase; i++){

			tr_write_int(SJITTERCSR, currPin, SD_JITTER_DIAG_DOWN, 0); // Moving PI for all TX chans down x pulses.
			waitForJitterBusy( slot, currPin);
		}
		firstTime=false;
	}		
}

boolean HSIO_JitterTest::jitterTest_(evPinIterator pinInfoByPairs, int32 expected, char dlogStr[]){
	boolean testStatus = true;
	int32 rdPhase=0;
	EV_Pgid currPin;
	int hsioChan, slot, pinOnCard;
	int32 errval, *errptr = &errval;

	pinInfoByPairs.Start();
	for (currPin = pinInfoByPairs.Next(); !pinInfoByPairs.Done(); currPin = pinInfoByPairs.Next()) { 
		hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);	
		pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		
		waitForBpestBusy(currPin, BPEST_SD_BUSY);
		rdPhase= tr_read_int(TPA_0, LNPICTRL2, currPin, errptr); // read the instructions
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			rdPhase	=expected; 
		testStatus &= tester->DLog(abs(CLOCKMODULECK_AUTONUM-expected), NULL, rdPhase, 
								   expected, expected, U_HEX32, dlogStr, slot, pinOnCard );
	}	
	return testStatus;
}

DcvStatus HSIO_JitterTest::testJitter (evPinIterator pinInfoByPairs, evPinIterator pinInfoBySD ){

	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;
	int32 SD_JITTER_DIAG_EN=0x1800000 ; // includes the write enable. (bits 23 and 24)
	int32 SD_JITTER_DIAG_UP  =0x400000; //Writing this bit sends 1 UP pulse to Lapis if SD_DIAG_EN is true.
	int32 SD_JITTER_DIAG_DOWN=0x200000; //Writing this bit sends 1 Down pulse to Lapis if SD_DIAG_EN is true.
	int32 Track_Master=0xb, PIBYP2SER_OFF=0x80;
	int32 expected=0;
	char dlogStr[128];
	int hsioChan;
	HsioLapisFreq Freq;
	double defaultfreq=3.9e9; //3.9GHz

	//Enable Jitter Diag Mode on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		int32 hsioChan = currPin.GetTCResource(1);
		
		int prevSlot = slot;
		slot= getDigitalSlotNum( hsioChan);
		// Clear any lingering fails against channel 0 for this task. SPR 163206
		// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
		if (prevSlot != slot) {
			DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Initialize Test Status", "");
		}

		int dPin = getPinNumberOnCard( hsioChan);
		if(((dPin-1)&0x10)==0){  // do this only once per board. For now.
			bool isPass = Freq.setFreq(/*EV_pgid*/ currPin, defaultfreq, true/*Bist Mode*/); //set frequency of all lapii/lanes
			tester->DLogTestMessage(0,"Frequency set to: %2.2fGHz", defaultfreq/1.0e9);
			
			if (( !isPass )&&(EVt_CONNECTED_TO_TESTER == TRUE)){  // if failed and not in simulation
				tester->DLogTestMessage(1,"*********Error: set frequency failed. On Freq=%2.2fGHz", defaultfreq/1.0e9);
				testStatus = false;
				//break;
			}
			waitForBpestBusy(currPin, BPEST_ANY_BUSY);
		}
		tr_write_int(SJITTERCSR, currPin, SD_JITTER_DIAG_EN, 0); // Allow Diagnostic jitter mode.
	}

	//Wait for the Jitter to be not busy on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);	
		testStatus &=waitForJitterBusy( slot, currPin);
	}

	// Tell Lapis to track the master
	pinInfoByPairs.Start();
	for (currPin = pinInfoByPairs.Next(); !pinInfoByPairs.Done(); currPin = pinInfoByPairs.Next()) { 
		 tr_write_int(LNPICTRL1, currPin, Track_Master|PIBYP2SER_OFF, 0);
	}

	resetPI(pinInfoByPairs);

	sprintf (dlogStr,"Initial Pulses");
	tester->DLogTestSubtitle(dlogStr);
	testStatus &=jitterTest_( pinInfoByPairs, expected, dlogStr);

	
	tester->DLogTestSubtitle("Pulsing Up");
	int numOfPulsesUp=7;
	//Enable Jitter Diag Mode on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		for (int i=0; i<numOfPulsesUp; i++){
			tr_write_int(SJITTERCSR, currPin, SD_JITTER_DIAG_UP, 0); // Moving PI for all TX chans up x pulses.
		}
	}

	//Wait for the Jitter to be not busy on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);	
		testStatus &=waitForJitterBusy( slot, currPin);
	}

	expected=numOfPulsesUp;
	sprintf (dlogStr,"Moving up %d Pulses",numOfPulsesUp );
	testStatus &=jitterTest_( pinInfoByPairs, expected, dlogStr);

	tester->DLogTestSubtitle("Pulsing Down");
	int numOfPulsesDown=3;
	//Enable Jitter Diag Mode on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		for (int i=0; i<numOfPulsesDown; i++){
			tr_write_int(SJITTERCSR, currPin, SD_JITTER_DIAG_DOWN, 0); // Moving PI for all TX chans down x pulses.
		}
	}
	//Wait for the Jitter to be not busy on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);	
		testStatus &=waitForJitterBusy( slot, currPin);
	}

	expected= numOfPulsesUp - numOfPulsesDown;
	sprintf (dlogStr,"Moving Down %d Pulses", numOfPulsesDown);
	testStatus &=jitterTest_( pinInfoByPairs, expected, dlogStr);

	//Wait for the Jitter to be not busy on all instruments.
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  
		 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);	
		testStatus &=waitForJitterBusy( slot, currPin);

		int32 SD_JITTER_DIAG_DIS=0x1000000 ; // Normal operation (bits24)
		tr_write_int(SJITTERCSR, currPin, SD_JITTER_DIAG_DIS, 0); // turn Off Diagnostic jitter mode.

	}
	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_JitterTest::Test()
{
	DcvStatus status = DcvPass ;  //pass

	HsioPinGroupFilter filtByPairs(_pinId, 1); //16 per board
	evPinIterator pinInfoByPairs(filtByPairs.DlogGroup());

	HsioPinGroupFilter filtBySD(_pinId, 4); //2 per board
	evPinIterator pinInfoBySD(filtBySD.DlogGroup());

	status =testJitter( pinInfoByPairs, pinInfoBySD); 

	return (status);		

}
