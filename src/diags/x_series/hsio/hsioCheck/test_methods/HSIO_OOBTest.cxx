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
// Module: HSIO_OOBTest.cxx
//
// Purpose: Contains HSIO OOB Test definition.
//
// History:
//          2009/10/22 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_OOBTest.hxx"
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
#include <etic/EVe_SerdesVoltagePpmu.hxx>

#include "HsioDcvPattern.hxx"

#include "HsioLapisFreq.hxx"


#define VIH_SET 1.2
#define VIL_SET 0.2
#define VOB 0.7 
#define PPMU_FV VIH_SET 


void HSIO_OOBTest::setup()
{

}

void HSIO_OOBTest::cleanup()
{
 
}

boolean loadAndExecutePat_(evPinIterator pinInfoBySlot,  EV_Pgid AllPins, const char patFile[]){

	HsioDcvPattern pat (false /*setFreq*/) ;
	double value = 0 ;
	boolean testStatus = true;

	if ( false == pat.dcvPatLoad(patFile) ) 
		testStatus = false;
	//	EV_BreakPoint(" Before dcvPatLaunch ..");

	//set frequency of all lapis/lanes
	//setFreq will pick the lanes out of 'pinId' for 'slot'
	HsioLapisFreq Freq;
	pinInfoBySlot.Start();
	for (EV_Pgid currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
		int slot= getDigitalSlotNum( currPin.GetTCResource(1));
		bool isPass = Freq.setFreq( slot, AllPins, 3.20e9 ); //set frequency of all lapis/lanes to 3.2GHz
		if (( !isPass )&&(EVt_CONNECTED_TO_TESTER == TRUE)){  // if failed and on tester.
			char dlogStr[128];
			sprintf(dlogStr, "Error: set frequency to 3.2GHz failed");
			tester->DLogFailMessage(slot, 1, 0, dlogStr, "");
			testStatus = false;
		}
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	}


	if ( false == pat.dcvPatLaunch(false /* bool block */, 0 /* uInt timeoutMsi */) )
		testStatus= false ;

	HsioPinGroupFilter filtByPin(AllPins, 0);
	evPinIterator pinInfo(filtByPin.DlogGroup());
	pinInfo.Start();
	EV_Pgid currPin = pinInfo.Next();
	int32 hsioChan = currPin.GetTCResource(1);
	int slot= getDigitalSlotNum( hsioChan);
	WaitWithSlotWrite(40000, slot);// wait 40mS for settling	

	return testStatus;
}

void setLevels_( EV_Pgid AllPins){

	double value = 0 ;

	serdes_disconnect_pins(AllPins, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay

	serdes_current_ppmu(AllPins,// EV_Pgid
						0.0,    //value Force I
						32.0e-3, //i_range,
						1.0,    //v_range
						-1.0,  //v_lim_lo
						2.5,	   //v_lim_hi
						APPLY,  //state*
						500e-6); //delay

 
	

	serdes_levels(		AllPins,	// const EV_Pgid &pin_def,
							VIL_SET,		// tr_float_t vil,
						   VIH_SET,		// tr_float_t vih,
							VOB,		// tr_float_t vob	,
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

boolean HSIO_OOBTest::checkWithPPMU(int testNum, int testId, float expectValP, float expectValN, evPinIterator pinInfo, const char dlogStr[]){

	boolean testStatus = true;
	int32 errval, *errptr = &errval;
	float rVal=0;
	float deltaVal=0.23;
	ev_multi_float ppmu_meas;
	EV_Pgid currPin;
	int slot =0;
	float expectVal=0;
	int LocaltestId=testId;

	//	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

	//	serdes_connect_pins (pinId, DCL, 100e-6); // Connect the DCL relays on all drive and Compare pins and slots selected.
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		int dPin=getPinNumberOnCard( hsioChan);

		if ((dPin&0x2)==0x2){ // if even pin set the expectedN 
			expectVal=expectValN;
			LocaltestId= testId;
		}
		else{
			expectVal=expectValP;
			LocaltestId= abs(testId);
		}

		if (expectValN == expectValP) //give the same ID to P and N if they expected value is the same.
			LocaltestId= abs(testId);

		if ( isDriverChannel( hsioChan)) { //Looping on all Drive pins
			int prevSlot = slot;
			slot= getDigitalSlotNum( hsioChan);	
			// Clear any lingering fails against channel 0 for this task. SPR 163206
			// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
			if ((testNum==0) && (prevSlot != slot)) {
				DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Initialize Test Status", "");
			}
			ppmu_meas =measure_serdes_voltage_ppmu( currPin,	/*int32 pin_def*/
											   2.0,	/*tr_float_t v_range*/
											   1000,		/*int32 averages*/
											   APPLY,	/*ev_RTLS_on_off state*/
											   500e-6	/*tr_float_t delay*/);
		
			if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
				ppmu_meas=expectVal;	

			testStatus &= tester->DLog( LocaltestId, NULL, ppmu_meas, 
							   expectVal-deltaVal, expectVal+deltaVal, U_V, dlogStr, slot, dPin);
		}
	}
	return testStatus;
}


DcvStatus HSIO_OOBTest::testOOB( EV_Pgid pinId ){
	boolean testStatus = true;
	char dlogStr[128];
	evPinIterator pinInfo(pinId);

	// using the pinfilter creates a new pgid. 
	// This is a Workaround, because the pinId will be corrupted by the dcv pattern launch because it calls the "DiagSupportLib::GetTaskTestPins()"
	// which calls "UDSTask::GetTaskFilteredPins()" that causes the pinId to get corrupted. SPR154286 has been filed to track this corruption problem.
	HsioPinGroupFilter filtBy1(pinId, 0);
	evPinIterator pinInfoBy1(filtBy1.DlogGroup()); 

	HsioPinGroupFilter filtByPair(pinId, 1);
	evPinIterator pinInfoByPair(filtByPair.DlogGroup());
	HsioPinGroupFilter filtBySlot(pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());
	int testId=10;

	float dvh_val=VIH_SET, dvl_val=VIL_SET, vob_val=VOB;
	const char* patToLoad[]={"All1_OOB_ON.pat", "All1_OOB_OFF.pat", "All0_OOB_ON.pat", "All0_OOB_OFF.pat"};
	//const char* msgStr[]={"A1 OOB Enabled","A1 OOB Disabled","A0 OOB Enabled","A0 OOB Disabled"};
	float expectValP[]={vob_val, dvh_val,vob_val,dvl_val};
	float expectValN[]={vob_val, dvl_val,vob_val,dvh_val};
		
	int patToLoadSize = (sizeof(patToLoad)/sizeof(patToLoad[0]));

	tr_write_int (LOTXOOBCTL, _pinId, 0x45     , 0);         // Temporary
	tr_write_int (SRXDPCTL, _pinId, 0x0     , 0);         // Temporary
	tr_write_int (STXBSTCTL, _pinId, 0x5400     , 0);         // Temporary

	//  Setup the Levels: VIH=1v; VIL=0v
	setLevels_( pinId);

	sprintf(dlogStr, "Vih=%2.1fV Vil=%2.1fV Vob=%2.1fV; PPMU(FIMV)=0uA @ 32mA_rng", dvh_val, dvl_val, vob_val);

	for (int testNum = 0; testNum<patToLoadSize; testNum++, testId+=20){
		tester->DLogTestSubtitle(patToLoad[testNum]);
		// load pattern and execute 
		loadAndExecutePat_(pinInfoBySlot, pinId,patToLoad[testNum] );
		testStatus &= checkWithPPMU(testNum, -testId, expectValP[testNum], expectValN[testNum], pinInfoBy1, dlogStr);
	}

	if ( testStatus == true )
			return DcvPass ;
	else 
			return DcvFail ;
}

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_OOBTest::Test()
{
	DcvStatus status = DcvPass ;  //pass

	status = testOOB( _pinId);

	return (status);		

}
