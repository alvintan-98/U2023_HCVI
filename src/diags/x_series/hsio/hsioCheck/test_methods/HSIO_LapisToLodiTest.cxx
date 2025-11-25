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
// Module: HSIO_LapisToLodiTest.cxx
//
// Purpose: Contains HSIO LapisToLodi Test definition.
//
// History:
//          2009/10/22 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_LapisToLodiTest.hxx"
#include "/vobs/src/include/etic/EVe_TestPins.hxx"
#include "/vobs/src/include/etic/EVe_VoltagePs.hxx"
#include "/vobs/src/include/etic/EVe_WriteFloat.hxx"
#include "/vobs/src/include/gpib.hxx"
#include "/vobs/src/include/etic/EVe_VXControl.hxx"
#include "/vobs/src/include/hp34401a.hxx"
#include "/vobs/src/include/etic/EVe_WriteInt.hxx"
#include "/vobs/src/include/etic/EVe_VoltageAdc.hxx"
#include "/vobs/src/include/etic/EVe_VoltageCalibrator.hxx"
#include "/vobs/src/include/etic/EVe_VoltagePmu.hxx"
#include "/vobs/src/include/hp3458a.hxx"
#include "/vobs/src/include/etic/BaseEtic.hxx"
#include "/vobs/src/include/etic/EVe_TestPinType.hxx"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/diags/DCVDatalog/diagNotation.h"
#include "HsioDcvLibrary.hxx"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/diags/DCVDatalog/diagNotation.h"
#include <etic/EVe_SerdesVoltagePpmu.hxx>
//#include "PatternLoad.mid"
#include "HSIO_diagPatternParser.hxx"

#include "HsioLapisFreq.hxx"

#define LAPISTOLODICK_AUTONUM        -10

#define VIH_SET 1.0
#define VIL_SET 0.0
#define PPMU_FV VIH_SET 


void HSIO_LapisToLodiTest::setup()
{
}

void HSIO_LapisToLodiTest::cleanup()
{

}
void setupLevels_( EV_Pgid AllPins){

	double value = 0 ;

	serdes_current_ppmu(AllPins,// EV_Pgid
						0.0,    //value Force I
						32.0e-3, //i_range,
						1.0,    //v_range
						-1.0,  //v_lim_lo
						2.5,	   //v_lim_hi
						APPLY,  //state*
						100e-6); //delay
	serdes_levels(		AllPins,	// const EV_Pgid &pin_def,
							VIL_SET,		// tr_float_t vil,
						   VIH_SET,		// tr_float_t vih,
							.75,		// tr_float_t vob	,
							TR_NO_FLOAT,// tr_float_t vcom,
							0,			// tr_float_t emphasis,
							0.0,		// tr_float_t vod,
							0.5,		// tr_float_t vref,
							0			// tr_float_t equalization,
                 );
	serdes_connect_pins( 	AllPins,	// const EV_Pgid &pin_def,
                     		EV_SERDES_DCL,   // dc couple
                     		0.001);

}

boolean checkCompareThruLapis_( int slot, int32 dPin, EV_Pgid currPin, boolean isPass){

	boolean testStatus = true;
	int32 errval, *errptr = &errval;
	char dlogStr[128];
	bool expectVal=0, rVal=0;
	int32  BISTSYNC=0x4000;
	int readData;
	int testId =LAPISTOLODICK_AUTONUM-200;
	//Check for LO

	readData = tr_read_int (TPA_0,LNSDBIST, currPin, 0);//fmt04
	rVal= (readData & BISTSYNC) ? true : false;

	if (isPass){
		expectVal=true;
		sprintf(dlogStr, "VOD=-0.5; Compare To Lapis, VTerm=Ppmu(p)=Ppmu(n)=0V; LNSDBIST=0x%x",readData);
	}
	else {
		expectVal=false;
		testId-=10;
		sprintf(dlogStr, "VOD=+0.5; Compare To Lapis, VTerm=Ppmu(p)=Ppmu(n)=0V; LNSDBIST=0x%x",readData);
	
	}	
	
	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		rVal=expectVal;
	testStatus &= tester->DLog( abs (testId), NULL, rVal, 
							   expectVal, expectVal, U_INT, dlogStr, slot, dPin);

	return testStatus;
}


boolean checkCompareThruSD_( int slot, int32 dPin, EV_Pgid currPin, boolean isPass){

	boolean testStatus = true;
	int32 errval, *errptr = &errval;
	char dlogStr[128];
	bool expectVal=0, rVal=0;
	int SD_RX_LODI= 0x1<<17; //bit 17
	int readData;
	int testId =LAPISTOLODICK_AUTONUM-100;
	// When testing the diagnostic RX input from LODI (bit17), program the LODI_RX_MODE to 0xd0.
	//	tr_write_int (LORXMD, currPin, 0xd0, 0); //fmt04

	readData = tr_read_int (TPA_0,SRXDPCTL, currPin, 0);//fmt04
	rVal =(readData & SD_RX_LODI)? true : false;

	if (isPass){
		expectVal=true;
		sprintf(dlogStr, "VOD=-0.5; Compare Thru SD, VTerm=Ppmu(p)=Ppmu(n)=0V; SRXDPCTL=0x%x",readData);
	}
	else {
		expectVal=false;
		testId-=10;
		sprintf(dlogStr, "VOD=+0.5; Compare Thru SD, VTerm=Ppmu(p)=Ppmu(n)=0V; SRXDPCTL=0x%x",readData);
	
	}	
	
	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		rVal=expectVal;
	testStatus &= tester->DLog( abs(testId), NULL, rVal, 
							   expectVal, expectVal, U_INT, dlogStr, slot, dPin);

	return testStatus;
}

boolean checkDrive_( int slot, int32 dPin, EV_Pgid currPin, boolean high){

	boolean testStatus = true;
	int32 errval, *errptr = &errval;
	char dlogStr[128];
	float expectVal=0, rVal=0;
	float deltaVal=0.2; // 400mv uncalled.
	ev_multi_float ppmu_meas;
	int testId=LAPISTOLODICK_AUTONUM;

	if (high){
	//Check for HI
		sprintf(dlogStr, "VIH=%1.2f,VIL=%1.2f;PPMU(FIMV)=0uA @ 32mA_rng. AllOnes",VIH_SET,VIL_SET );

		if ((dPin&0x2)==2){
			expectVal=VIL_SET;// The N pins should measure 0.0 volts
			testId-=10;
		}
		else 
			expectVal=VIH_SET;

		ppmu_meas =measure_serdes_voltage_ppmu( currPin,	//int32 pin_def
												   2.0 ,	//tr_float_t v_range
												   1000,		//int32 averages
												   APPLY,	//ev_RTLS_on_off state
												   500e-6);	//tr_float_t delay



	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		ppmu_meas =expectVal;
	testStatus &= tester->DLog( abs(testId), NULL, ppmu_meas , 
							   expectVal-deltaVal, expectVal+deltaVal, U_V, dlogStr, slot, dPin);
	}
	else{
	//Check for LO
		sprintf(dlogStr, "VIH=%1.2f,VIL=%1.2f;PPMU(FIMV)=0uA @ 32mA_rng. AllZeros",VIH_SET,VIL_SET );

		if ((dPin&0x2)==2)
			expectVal=VIH_SET;// The N pins should measure 1.0 volts
		else {
			expectVal=VIL_SET;
			testId-=10;
		}
		
		ppmu_meas =measure_serdes_voltage_ppmu( currPin,	//int32 pin_def
												   2.0 ,	//tr_float_t v_range
												   1000,		//int32 averages
												   APPLY,	//ev_RTLS_on_off state
												   500e-6);	//tr_float_t delay

	
	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		ppmu_meas=expectVal;	
	testStatus &= tester->DLog( abs(testId)+50, NULL, ppmu_meas, 
							   expectVal-deltaVal, expectVal+deltaVal, U_V, dlogStr, slot, dPin);

	}

	return testStatus;
}



boolean testCompThruSD_( evPinIterator pinInfoByPair, EV_Pgid pinId, boolean isPass){
	boolean testStatus = true;
	double vodSet=0.5;
	int slot=0;
	EV_Pgid currPin;

	if (isPass)
		vodSet=	-0.5;
		
	serdes_levels(pinId,TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
				  TR_NO_FLOAT/*emphasis*/, vodSet/*Vod*/, 0.0/*vref*/, TR_NO_FLOAT/*equalization*/);		

	  // set PPMU to drive 1v to the compare channels. Set the Comparators to 0.5v or -0.5

	pinInfoByPair.Start();
	for (currPin = pinInfoByPair.Next(); !pinInfoByPair.Done(); currPin = pinInfoByPair.Next()) {  //Check group.
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);		
		waitForBpestBusy(currPin, BPEST_ANY_BUSY); //check for pass
	}

	tr_write_int (LORXCSR, pinId, 0x2     , 0);         // Differential Compare Mode   
	tr_write_int (LORXOUTCTL, pinId, 0x4, 0); //fmt4 enable QH & QL, disable DATA pins. fmt04
   	tr_write_int (LORXMD,pinId , 0xd0, 0); //fmt04 
	
	pinInfoByPair.Start();
	for (currPin = pinInfoByPair.Next(); !pinInfoByPair.Done(); currPin = pinInfoByPair.Next()) {  //Check group.
		int32 hsioChan = currPin.GetTCResource(1);
		if (!isDriverChannel( hsioChan)) { //Looping on all Compare pins
			slot= getDigitalSlotNum( hsioChan);	
			
			testStatus &=checkCompareThruSD_(slot, getPinNumberOnCard( hsioChan), currPin, isPass); // check the P/F from the SD
		}
	}

	return testStatus;
}

void tempDbg1(evPinIterator pinInfoBySlot){

char dlogStr[128];
	EV_Pgid currPin;
	int32 errval, *errptr = &errval;

	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
		int32 hsioChan = currPin.GetTCResource(1);
		int dPin=getPinNumberOnCard( hsioChan);
		int	slot= getDigitalSlotNum( hsioChan);	

		int rbFault=tr_read_int(TPA_0, BFAULT, currPin, errptr); // read the instruction
		
		sprintf(dlogStr, "BFAULT =Ox%08X",rbFault );
		tester->DLog(abs(200), "", rbFault,
					 STISTATUS_OK, STISTATUS_OK, U_INT,dlogStr , slot, dPin);
	}
}

void setBist(int32 pat, EV_Pgid pinId){

	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay

	// reset bist engine
	tr_write_int (LNSDBIST, pinId, 0, 0); //fmt02,
	// set bist mode
	tr_write_int (LNSDBIST, pinId, pat, 0); //fmt02, select All1's using lane Serdes bist, (in the Potomac)
	// un-reset bist engine
	tr_write_int (LNSDBIST, pinId, 0x8 | pat, 0); //fmt02,

	serdes_connect_pins( pinId,	// const EV_Pgid &pin_def,
                     		EV_SERDES_DCL,   // dc couple
                     		0.001);
}

DcvStatus testLapisToLodi( EV_Pgid pinId ){
	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;
	HsioPinGroupFilter filtByPair(pinId, 1);
	evPinIterator pinInfoByPair(filtByPair.DlogGroup());
	evPinIterator pinInfo(pinId);
	int32 AllOnes=0x6;
	int32 AllZeros=0x7;
	HsioLapisFreq Freq;
	HsioPinGroupFilter filtBySlot(pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	tr_write_int (LOTXOOBCTL, pinId, 0x45     , 0);       // Temporary
	tr_write_int (SRXDPCTL, pinId, 0x0     , 0);         // Temporary

	setupLevels_( pinId);
	//set frequency of all lapis/lanes
	//setFreq will pick the lanes out of 'pinId' for 'slot'
	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
		slot= getDigitalSlotNum( currPin.GetTCResource(1));
		bool isPass = Freq.setFreq( slot, pinId, 1.00e9 ); //set frequency of all lapis/lanes to 1GHz
		if (( !isPass )&&(EVt_CONNECTED_TO_TESTER == TRUE)){  // if failed and on tester.
			char dlogStr[128];
			sprintf(dlogStr, "Error: set frequency to 1GHz failed");
			tester->DLogFailMessage(slot, 1, 0, dlogStr, "");
			testStatus = false;
		}
	}

	setBist(AllOnes, pinId);

	tester->DLogTestSubtitle("Checking the Drive pins. Using the PPmu to meas V.");
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
			
		if ( isDriverChannel( hsioChan)) { //Looping on all Drive pins
			int prevSlot = slot;
			slot= getDigitalSlotNum( hsioChan);	
			// Clear any lingering fails against channel 0 for this task. SPR 163206
			// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
			if (prevSlot != slot) {
		    	DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Initialize Test Status", "");
			}
			testStatus &=checkDrive_(slot, getPinNumberOnCard( hsioChan), currPin, true );  	
		}
	}
	
	setBist(AllZeros, pinId);

	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
			
		if ( isDriverChannel( hsioChan)) { //Looping on all Drive pins
			slot= getDigitalSlotNum( hsioChan);	
			testStatus &=checkDrive_(slot, getPinNumberOnCard( hsioChan), currPin, false );  	
		}
	}

	// Setting PPmu(p)=PPmu(n)=Vterm to 0 and varying the VOD between +0.5 and -0.5
	// The Comparator should have logic 0 when 0.5 and logic 1 if VOD is -0.5

	tester->DLogTestSubtitle("Checking the Compare pins. Using SD and then Lapis.");
	  
	serdes_voltage_ppmu(pinId,    // EV_Pgid 
								0.0,     // value in Volt,
								0.50,  // v_range, 
								32.0e-3,   // i_range, 
								32.0e-3,   // clamp_lo,
								32.0e-3,   // clamp_hi,
								APPLY,   // state,   
								6e-3);   // delay  


	testStatus &= testCompThruSD_( pinInfoByPair, pinId,  true);
	testStatus &= testCompThruSD_( pinInfoByPair,  pinId,  false);



	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);		
		waitForBpestBusy(currPin, BPEST_ANY_BUSY); //check for pass
	}

	setBist(AllOnes, pinId);

	tr_write_int (LORXOUTCTL, pinId, 0x0, 0); //fmt4 
 
	  // set PPMU to drive 1v to the compare channels. Set the Comparators to 0.5v (then -0.5
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);		
		waitForBpestBusy(currPin, BPEST_ANY_BUSY); //check for pass
	}

	pinInfoByPair.Start();
	for (currPin = pinInfoByPair.Next(); !pinInfoByPair.Done(); currPin = pinInfoByPair.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		if (!isDriverChannel( hsioChan)) { //Looping on all Compare pins
			slot= getDigitalSlotNum( hsioChan);	
			testStatus &=checkCompareThruLapis_(slot, getPinNumberOnCard( hsioChan), currPin, true); // check the P/F thru Lapis 
		}
	}
	
	setBist(AllZeros, pinId);

	  // set PPMU to drive 1v to the compare channels. Set the Comparators to 0.5v (then -0.5
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);		
		waitForBpestBusy(currPin, BPEST_ANY_BUSY); //check for pass
	}


	pinInfoByPair.Start();
	for (currPin = pinInfoByPair.Next(); !pinInfoByPair.Done(); currPin = pinInfoByPair.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		if (!isDriverChannel( hsioChan)) { //Looping on all Compare pins
			slot= getDigitalSlotNum( hsioChan);	
			testStatus &=checkCompareThruLapis_(slot, getPinNumberOnCard( hsioChan), currPin, false); // check the P/F thru Lapis 
		}
	}	
	tempDbg1( pinInfoBySlot);

	if ( testStatus == true )
			return DcvPass ;
	else 
			return DcvFail ;
}


// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_LapisToLodiTest::Test()
{
	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;

	status = testLapisToLodi( _pinId); 
	
    //logInt.displayTestSummary();

	// reset bist engine to normal operation
	tr_write_int (LNSDBIST, _pinId, 0, 0); //fmt02,


	return (status);		

}
