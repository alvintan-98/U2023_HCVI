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
// Module: HSIO_DrvRcvImpTest.cxx
//
// Purpose: Contains HSIO Driver Receiver Test definition.
//
// History:
//          2010/06/16 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////


#include "HSIO_DrvRcvImpTest.hxx"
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

#include <etic/EVe_SerdesVoltagePpmu.hxx>

#define DRVRCVZCK_AUTONUM        -10

#define FORCEV  1.0
#define PMUFORCEV1  0.1
#define PMUFORCEV2  0.6


extern boolean isExtendedMode;

HSIO_DrvRcvImpTest::HSIO_DrvRcvImpTest(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw) : DcvTask(dcvData) {
	_pinId = pinId;	
	_dataLogRaw=dataLogRaw;
} 

HSIO_DrvRcvImpTest::~HSIO_DrvRcvImpTest(){
}

void HSIO_DrvRcvImpTest::setup()
{

}

void HSIO_DrvRcvImpTest::cleanup()
{

}

// At this point we have measured the FVMI @0.1v and 0.6v So we can get to the following equations.
// dv1=R * I1, and dv2= R * I2,  dv2-dv1=0.5v.
// From the equations above we get R = 0.5/(I2-I1) 

boolean  DlogZ( evPinIterator pinInfo,  float expected, float delta, int testId, float measData1[], float measData2[]){
	bool status = true ;  //pass
	char               datastr[512];
	float measZ=0;

	const float	fv1 = PMUFORCEV1;
	const float	fv2 = PMUFORCEV2;
	int firstHsioRes = UTL_GetFirstHsioResource();

	boolean firstTime=true; //Temporary Until the first measurement is fixed
	sprintf (datastr," Calculated Impedance PPMU IM, fv1=0.1v, fv2=0.6; R=(fv2-fv1)/(measI2-measI1)");

	
	EV_Pgid currPin;	
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes;
		int slot= getDigitalSlotNum( hsioChan);
		int dPin=getPinNumberOnCard( hsioChan);
	
	
		measZ=	(fv2-fv1)/ (measData2[hsioInstPin]-measData1[hsioInstPin]); // change the sign to positive.
	
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			measZ = expected; 


		status &= tester->DLog(abs(DRVRCVZCK_AUTONUM)+testId,  datastr, measZ,
							   expected -delta , expected+delta, U_Ohms, NULL, slot, dPin);		
	}
	
	return status;
}

boolean  MeasurePPMUCurrent(  evPinIterator pinInfo, float fv, float expected, float delta, int testId, float measData[]){
	
	bool status = true ;  //pass
	int savedSlot=0;
	char               datastr[512];
	ev_multi_float ppmu_meas;
	int firstHsioRes = UTL_GetFirstHsioResource();
	
	boolean firstTime=true; //Temporary Until the first measurement is fixed
	sprintf (datastr,"  PPMU IM, FV=%2.2fv; VIH=VIL=OOB=VRef=1.0V", fv);
	
	EV_Pgid currPin;	
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes;
		int slot= getDigitalSlotNum( hsioChan);
		int dPin=getPinNumberOnCard( hsioChan);
		
		//For now I am adding these wait and extra dummy measurements on the first channel of every slot
		if (savedSlot !=slot)
			firstTime=true;
		
		if (firstTime){ // Make sure that the 
			waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
			savedSlot=slot;
		}
		
		if(dPin==-999){ // for Debug only
			serdes_disconnect_pins(currPin, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			WaitWithSlotWrite(20000, slot);// wait 20mS for settling	
				firstTime=true;
		}
		
		ppmu_meas = measure_serdes_current_ppmu (currPin,
													32.0e-3,    //i_range
													1000,    //averages
													OO_NC,   //ev_RTLS_on_off_state
													PARALLEL,   //ev_RTLS_meas_method method
													1000.0e-6);  //delay
		
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
				ppmu_meas = expected; 

		measData[hsioInstPin]=ppmu_meas;

		status &= tester->DLog(abs(DRVRCVZCK_AUTONUM)+testId,  datastr, ppmu_meas,
							   expected -delta , expected+delta, U_A, NULL, slot, dPin);		
	}
	
	return status;
}

	/////////////////////////////////////////////////////////////

	DcvStatus  testDriverReceiverZ(  evPinIterator pinInfo, EV_Pgid pinId){

	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	char               datastr[1024];
	const float               limit_test1_hi=2.00;       
	const float               limit_test1_lo=-0.2; 
	//		const float               expected_Drive_Opn= 0.0e-6; //0 uAmps when the relays are open
	///	const float               expected_Drive_Clsd= -10.0e-3; // -10mA
	//	const float               expected_DeltaOpen= 1.0e-3; //1mA limits 

       
	float forceVoltage=FORCEV, R50Ohm=50;
	float vob,vTerm;
	const float       expected_I1=(PMUFORCEV1-forceVoltage)/R50Ohm ;// 18 mAmp at 0.1 FV (i=(ForceV-PmuFV1)/50)
	const float       expected_I2=(PMUFORCEV2-forceVoltage)/R50Ohm ;// 8mA mAmp at 0.6 FV(i=(ForceV-PmuFV2)/50)

	float measData1[2560], measData2[2560];

	vob=vTerm=forceVoltage;
	

	//1% of the current range of the MI in PPMU and 1% for the fv => Delta=32mA*0.02=640uA
	//10mV accuracy for the levels =>Delta= 10mv/45 Ohm= 222uA.
	//10% for the 50Ohm  =>Delta=(0.5/45)-(0.5/55)=2.02mA.
	const float ppmuDrivAcc=640.0e-6+222.0e-6;

 	const float   expected_Delta=((forceVoltage/(R50Ohm*0.9))- (forceVoltage/(R50Ohm*1.1)))+ ppmuDrivAcc;  

	// because we are subtracting the MI of the PPMU using 2 voltages, we don't have to add the 2% accuracy of the PPMU
	// we are left with 10% for the load and 10mV for the drive (10mV is 2% of the forced voltage). Total of 12% 
	const float expected_DeltaZ = ((R50Ohm*1.12)- (R50Ohm*0.98)) ;

	float min_limit,  max_limit,m_range ;
	EV_Pgid currPin;
  
	//////////////////////////////////////////////////////////////////////
	// Setup
	//////////////////////////////////////////////////////////////////////
		
	if (tr_sp->reset_flag != EVs_RUN_MODE)
		return DcvHalted;
	
	// open all dcl relays(all selected pins).
	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 700e-6); // opto-FET settling delay
	pinInfo.Start();
	currPin = pinInfo.Next();
	int32 hsioChan = currPin.GetTCResource(1);
	int slot= getDigitalSlotNum( hsioChan);
	WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
	

 	tr_write_int (LOTXOOBCTL, pinId, 0x45, 0);  //Don't know why but resetting this so it could pass after Levels diag.
	tr_write_int (LORXCSR, pinId, 0x2 << 2, 0); // Drive the term resistors
	
	WaitWithSlotWrite(1000, slot);// wait 1mS for settling	

	serdes_connect_pins (pinId, EV_SERDES_DCL, 4000e-6); // Connect the DCL relays on all drive and Compare pins and slots selected.
	WaitWithSlotWrite(3000, slot);// wait 3mS for settling	

	serdes_levels(pinId, 0.7, 1.3, vob/*OOB*/, TR_NO_FLOAT/*vcom*/,
				  TR_NO_FLOAT/*emphasis*/,  TR_NO_FLOAT/*Vod*/, vTerm/*vref*/, TR_NO_FLOAT/*equalization*/);
	
	serdes_voltage_ppmu(pinId,    // EV_Pgid 
						PMUFORCEV1,     // value in Volt,
						1.2,  // v_range, 
						32.0e-3,   // i_range, 
						32.0e-3,   // clamp_lo,
						32.0e-3,   // clamp_hi,
						APPLY,   // state,   
						6e-3);   // delay	
	
	//	tr_write_int(STXDPCTL, pinId, (0x3 << 18) | 0x28000 , 0);  //SD_TX_LODI, Diagnostic TX output to Lodi
	tr_write_int(LOTXCSR, pinId,  0x4, 0);            //Diagnostic drive signal from SD FPGA. 

	tr_write_int(STXDPCTL, pinId, (0x3<<14)|(0x3<<16), 0);  //SD_TX_DIAG_OOB and SD_TX_DIAG_OOB_EN.

	int  oob = 0x8 << 3; // pshifton = mshifton = 0, shiftpol = 1 -> shift off during oob
	oob |= 0x7; // ignore both term and data
	tr_write_int(LOTXOOBCTL, pinId, oob, TPA_0);
	
	//  set PMU FVMI and force 0.1V. VIH=VIL=VRef= 0.5v. Relay Open
	
	status &=MeasurePPMUCurrent(   pinInfo, PMUFORCEV1, expected_I1, expected_Delta, 10, measData1); // test the channels

	// set PMU FVMI and force 0.6V. VIH=VIL=VRef= 0.5v. Relay Closed

	serdes_voltage_ppmu(pinId,    // EV_Pgid 
						PMUFORCEV2,     // value in Volt,
						1.2,  // v_range, 
						32.0e-3,   // i_range, 
						32.0e-3,   // clamp_lo,
						32.0e-3,   // clamp_hi,
						APPLY,   // state,   
						6e-3);   // delay	

	//this setup is getting cleared by the ppmu driver. Need to redo setup after voltage force
	tr_write_int(LOTXCSR, pinId,  0x4, 0);            //Diagnostic drive signal from SD FPGA. 
	tr_write_int(STXDPCTL, pinId, (0x3<<14)|(0x3<<16), 0);  //SD_TX_DIAG_OOB and SD_TX_DIAG_OOB_EN.
	oob = 0x8 << 3; // pshifton = mshifton = 0, shiftpol = 1 -> shift off during oob
	oob |= 0x7; // ignore both term and data
	tr_write_int(LOTXOOBCTL, pinId, oob, TPA_0);

	WaitWithSlotWrite(3000, slot);// wait 3mS for settling	
	
	status &=MeasurePPMUCurrent(   pinInfo, PMUFORCEV2, expected_I2, expected_Delta, 20, measData2); // test the channels

	status &=DlogZ( pinInfo,  R50Ohm,  expected_DeltaZ, 30, measData1, measData2); // test the channels
	
	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 700e-6); // opto-FET settling delay
	
	
	if ( status == true )
		return DcvPass ;
	else 
		return DcvFail ;
	}


// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_DrvRcvImpTest::Test()
{

	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	HsioPinGroupFilter filtByPin(_pinId, 0);
	evPinIterator pinInfo(filtByPin.DlogGroup());
	HsioPinGroupFilter filtBySlot(_pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	tr_write_int (LOTXOOBCTL, _pinId, 0x45, 0);  

	//test the DUT relay using the path from the PPMU to Driver, and  PPMU to Comparator (VTERM).
	status =testDriverReceiverZ(pinInfo, _pinId);

	// restore the registers
	tr_write_int(STXDPCTL, _pinId, 0xaa814, 0);  
	tr_write_int(LOTXCSR, _pinId,  0x5, 0);  
	tr_write_int(LOTXOOBCTL, _pinId, 0x5 | (0x9<<3), TPA_0);// dinh_on = 0 dinh_en = 1 TERM enables vswing. vshift on when TERM disables vswing


	return (status);			
}
