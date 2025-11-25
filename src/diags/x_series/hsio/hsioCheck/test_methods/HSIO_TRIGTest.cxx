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
// Module: HSIO_TRIGTest.cxx
//
// Purpose: Contains HSIO TRIG Test definition.
//
// History:
//          2009/10/22 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////


#include <IDrivers/InitTester.h>  //for GetIDriverPointer

#include "HSIO_TRIGTest.hxx"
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

#include "DcvSync.h"
#include "DcvDlogControl.h"                 // for DCV::DcvDlogControl::GetDlogLevel()

#define VIH_SET 1.4
#define VIL_SET 0.2
#define VOB 0.7 
#define PPMU_FV VIH_SET 


void HSIO_TRIGTest::setup()
{
	//TODO: Need some sort of reset to set the HW to default ready.
}

void HSIO_TRIGTest::cleanup()
{

}

boolean loadAndExecutePat1_( evPinIterator pinInfoBySlot,  EV_Pgid AllPins, const char patFile[]){

	HsioDcvPattern pat (false /*setFreq*/) ;
	double value = 0 ;
	boolean testStatus = true;

	if ( false == pat.dcvPatLoad(patFile) ) 
		testStatus= false ;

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

void setLevels1_( EV_Pgid AllPins){

	double value = 0 ;

	//	serdes_disconnect_pins(AllPins, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay

	serdes_connect_pins( 	AllPins,	// const EV_Pgid &pin_def,
							EV_SERDES_DCL,   // dc couple
							0.001);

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


}

#define BBDSBEN 12 //Syncbus Enable 
#define BBDSBRCNFG 17 //Syncbus EnableReceive config 
#define SYNCBUS_RE_SEL0_WE  0x8 // write protect bit
#define SYNCBUS_RE_SEL1_WE  0x80 // write protect bit

boolean HSIO_TRIGTest::checkWithPPMU(int testId, float expectValP, float expectValN, evPinIterator pinInfo, const char dlogStr0[], const char dlogStr[], int currSlot){

	boolean testStatus = true;
	float rVal=0;
	float deltaVal=0.300;
	ev_multi_float ppmu_meas;
	EV_Pgid currPin;
	int slot =0;
	float expectVal=0;
	int LocaltestId=testId;
	char buff1[256], comment[128];
	float pMeas=0;
	int stat=0;

	sprintf (buff1,"%s %s",dlogStr0,dlogStr);

	//	serdes_connect_pins (pinId, DCL, 100e-6); // Connect the DCL relays on all drive and Compare pins and slots selected.
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		int dPin=getPinNumberOnCard( hsioChan);
		slot= getDigitalSlotNum( hsioChan);	

		if (slot==currSlot){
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
				
				ppmu_meas =measure_serdes_voltage_ppmu( currPin,	/*int32 pin_def*/
														   2.0,	/*tr_float_t v_range*/
														   1000,		/*int32 averages*/
														   APPLY,	/*ev_RTLS_on_off state*/
														   500e-6	/*tr_float_t delay*/);
				
				pMeas=ppmu_meas;

				stat = (pMeas < (expectVal+deltaVal)) ? 0 : 1;

				if (stat==0)
					stat |= (pMeas > (expectVal-deltaVal))? 0 : 1;


				if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
					stat = STISTATUS_OK;	
				
				//	testStatus &= tester->DLog( LocaltestId, dlogStr0, ppmu_meas, 
				//							expectVal-deltaVal, expectVal+deltaVal, U_V, dlogStr, slot, dPin);	

				sprintf (comment,"PPMU Meas= %1.2f V; Exp=%1.2f; Delta=%1.2f", pMeas,expectVal,deltaVal);
				testStatus &= tester->DLog(LocaltestId, buff1, stat,
							  STISTATUS_OK, STISTATUS_OK, U_INT, comment, slot, dPin);


			}
		}
	}
	return testStatus;
}


DcvStatus HSIO_TRIGTest::testTRIG( EV_Pgid pinId ){
	boolean testStatus = true;
	char dlogStr[128];
	char dlogSubStr[128];
	evPinIterator pinInfo(pinId);
	HsioPinGroupFilter filtByPair(pinId, 1);
	evPinIterator pinInfoByPair(filtByPair.DlogGroup());

	HsioPinGroupFilter filtByEight(pinId, 3);
	evPinIterator pinInfoByEight(filtByEight.DlogGroup());

	HsioPinGroupFilter filtBySD(pinId, 4);
	evPinIterator pinInfoBySD(filtBySD.DlogGroup());
	HsioPinGroupFilter filtBySlot(pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());
	EV_Pgid currPin;
	int testId=10, slot=0;
	STISTATUS stistatus;
	float dvh_val=VIH_SET, dvl_val=VIL_SET, vob_val=VOB;
	const char* patToLoad="All1_A0A1A0_TRIG.pat";
	float expectValP[]={ dvh_val, dvl_val, dvh_val};
	float expectValN[]={ dvl_val, dvh_val, dvl_val};
	const char* msgStr[]={"A1 CPU TRIG","A0 SBA TRIG","A1 SBA TRIG"};
	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);

	tr_write_int (SRXDPCTL, _pinId, 0x0     , 0);         // Temporary
	tr_write_int (STXBSTCTL, _pinId, 0x5400     , 0);         // Temporary

	//  Setup the Levels:

	setLevels1_( pinId);

	if (isPhxTH()){
		sprintf(dlogStr, "Setting THCTL to trigger. Vih=%2.1fV Vil=%2.1fV Vob=%2.1fV; PPMU(FIMV)=0uA @ 32mA_rng", dvh_val, dvl_val, vob_val);
    if (EVt_CONNECTED_TO_TESTER == TRUE)  // don't execute in simulation
      tr_write_int (BBDSBEN, _pinId, 0x0     , 0);         // turn Off Bibb
	}
	else
		sprintf(dlogStr, "Setting SBA to trigger. Vih=%2.1fV Vil=%2.1fV Vob=%2.1fV; PPMU(FIMV)=0uA @ 32mA_rng", dvh_val, dvl_val, vob_val);

	tester->DLogTestMessage(0, dlogStr);

	for (int line=0; line<8; line++){
		for (int rcvPath=1; rcvPath<3; rcvPath++){
		
		// load pattern and execute
			loadAndExecutePat1_(pinInfoBySlot, pinId,patToLoad );
			pinInfoBySlot.Start();
			for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done();  currPin= pinInfoBySlot.Next()) {  //Check group.
				int32 hsioChan = currPin.GetTCResource(1);
				int prevSlot = slot;
				slot= getDigitalSlotNum( hsioChan);	
				// Clear any lingering fails against channel 0 for this task. SPR 163206
				// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
				if ((line == 0) && (rcvPath ==1) && (prevSlot != slot)) {
					DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Initialize Test Status", "");
				}
	
				g_sync->syncBusInit(slot);   // initialize sync
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);

				sprintf(dlogSubStr, "Line = %d, rcvPath= %d ", line, rcvPath);
				
				WaitWithSlotWrite(1000, slot);// wait 1mS for settling. relay settling delay.

				// measure with the PPMU and see if All1 is running
				testStatus &= checkWithPPMU(-testId, expectValP[0], expectValN[0], pinInfoByEight, msgStr[0], dlogSubStr, slot);
				
				testStatus &=setHsioTrigger( slot,  line,  rcvPath, pinInfoBySD, RX_N_TX );
				
				//doTheTrigger from SBA/CPIX
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);
				GenerateTrig(slot, line, rcvPath, pinInfoBySD, RX_N_TX, line); //SPR168347
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);

				// measure with the PPMU and see if All0 is running
				testStatus &= checkWithPPMU(-testId-10, expectValP[1], expectValN[1], pinInfoByEight, msgStr[1], dlogSubStr, slot);
        
				//doTheTrigger from SBA/CPIX
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);
				GenerateTrig(slot, line, rcvPath, pinInfoBySD, RX_N_TX, line);
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);

				// measure with the PPMU and see if All1 is running
				testStatus &= checkWithPPMU(-testId-20, expectValP[2], expectValN[2], pinInfoByEight, msgStr[2], dlogSubStr, slot);
				
				//  loop on the rest of the lines (7) and make sure they are not triggering.
				for (int otherLine=0, testIdInc=10; otherLine<8; otherLine++, testIdInc+=10){
					if (line == otherLine)
						continue;
					for (int rcvPath2=1; rcvPath2<3; rcvPath2++){

					sprintf(dlogSubStr, "Checking Other Line = %d, rcvPath= %d ", otherLine, rcvPath2);
					int syncRcvCfg_val= line | ((rcvPath2==1) ? SYNCBUS_RE_SEL0_WE:0) | line <<4 |((rcvPath2==2) ? SYNCBUS_RE_SEL1_WE:0);
					hsio->WriteRegister(slot, BBDSBRCNFG, syncRcvCfg_val);

					//doTheTrigger from SBA/CPIX
					waitForBpestBusy(currPin, BPEST_ANY_BUSY);
					GenerateTrig(slot, line, rcvPath, pinInfoBySD, RX_N_TX, otherLine);
					waitForBpestBusy(currPin, BPEST_ANY_BUSY);

					//Expect no triggers on the other lines
					testStatus &= checkWithPPMU(-testId - testIdInc, expectValP[2], expectValN[2], pinInfoByEight,
												msgStr[2], dlogSubStr, slot);
					}//for (int rcvPath=1
				}//	for (int otherLine=0,


				WaitWithSlotWrite(1000, slot);// wait 1mS for settling. relay settling delay.

				hsio->WriteRegister(slot, BBDSBRCNFG, 0x88);

			} // for Slot			
		} //	for (int rcvPath
		if (testStatus){ // if passed
			if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) { // if datalog is not "all"
				printf("."); 
			}
		}	
		
	}// for line

	//reset the HW
	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done();  currPin= pinInfoBySD.Next()) {  //Check group.

		int32 hsioChan = currPin.GetTCResource(1);
		int slot= getDigitalSlotNum( hsioChan);	

		tr_write_int (STRIGCTRL, currPin, 0x24, 0);    // selects trigger input 0 as the launch trigger
		tr_write_int (SLNCHCTL, currPin, (( 0x2 << 12 ) | ( 0x2 << 28 ) ), 0);    // closes the window to allow triggers to launch the SD.
		tr_write_int (SRESET, currPin, 0x1B, 0);    // reset critical areas of the SD FPGA.
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

	}
	tr_write_int (BVSFTP, _pinId, 0x0, 0); // 0 volt for vshipt p
	tr_write_int (BVSFTN, _pinId, 0x0, 0); // 0 volt for vshipt n

	if (testStatus){ // if passed
		if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) { // if datalog is not "all"
			printf("\n"); 
		}
	}

	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_TRIGTest::Test()
{
	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;

	status = testTRIG( _pinId);

	return (status);		

}
