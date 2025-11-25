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
// Module: HSIO_RlyConnectTest.cxx
//
// Purpose: Contains HSIO Relays Connection Test definition.
//
// History:
//          2011/0712  armkhach SPR 136202  Added HSIO_RelayConnect_Test function
//                                          to call in unison
//          2009/09/10 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_RlyConnectTest.hxx"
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

#define RLYCONCK_AUTONUM        -10
#define vForceLodi    0.75

extern boolean isExtendedMode;

void HSIO_RlyConnectTest::setup()
{
   
}

void HSIO_RlyConnectTest::cleanup()
{
  
}

boolean measureUsingPPMU(EV_Pgid currPin, int dPin, int slot, float expected, float delta, char datastr[], int testId){
	bool status = true ;  //pass
	ev_multi_float ppmu_meas;
	
	// check if this pin Rly is closed
	ppmu_meas = measure_serdes_current_ppmu (currPin,
												32.0e-3,    //i_range
												1000,    //averages
												OO_NC,   //ev_RTLS_on_off_state
												PARALLEL,   //ev_RTLS_meas_method method
												1000.0e-6);  //delay
	
	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		ppmu_meas = expected; 
	
	status &= tester->DLog(abs(RLYCONCK_AUTONUM)+testId,  datastr, ppmu_meas,
							   expected -delta , expected+delta, U_A, NULL, slot, dPin);
	
	return 	status;
}


boolean  MeasureCurrentPerPin(  evPinIterator pinInfo, EV_Pgid pinId, float expectedClsd, float deltaClsd, float expectedOpn, float deltaOpn, int testId){
	
	bool status = true ;  //pass
	int savedSlot=0;
	char datastrOpn[512], datastrClsd[512];
	boolean isOpen=true;
	boolean firstTime=true; //Temporary Until the first measurement is fixed

	HsioPinGroupFilter filtByPin1(pinId, 0);
	evPinIterator pinInfo1(filtByPin1.DlogGroup());

	sprintf (datastrOpn," PPMU IM, FV=0.0v; VIH=VIL=VRef=0.50V; Per Pin DUT Rly Open");
	sprintf (datastrClsd," PPMU IM, FV=0.0v; VIH=VIL=VRef=0.50V;Per Pin DUT Rly Closed");
	
	EV_Pgid currPin1;	
	EV_Pgid currPin;	
	int firstHsioRes = UTL_GetFirstHsioResource();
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
		serdes_connect_pins (currPin, EV_SERDES_DCL, 4000e-6); // Now Connect the DCL relay on the current channel.	

		waitForBpestBusy(currPin, BPEST_ANY_BUSY);	

		status &= 	 measureUsingPPMU( currPin, dPin, slot, expectedClsd,  deltaClsd, datastrClsd,  testId);

		///////// Check that the other relays for the current slot are open
	
		EV_Pgid currPin1;	
		pinInfo1.Start();
		for (currPin1 = pinInfo1.Next(); !pinInfo1.Done(); currPin1 = pinInfo1.Next()){  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
		
			int32 hsioChan1 = currPin1.GetTCResource(1);
			int32 hsioInstPin1 =  hsioChan1 - firstHsioRes;
			int slot1= getDigitalSlotNum( hsioChan1);
			int dPin1=getPinNumberOnCard( hsioChan1);
	
			if((slot==slot1)&&(dPin != dPin1)) {// only do this on the current slot and skip the pin that it's relay is closed.	
				
				status &= 	 measureUsingPPMU( currPin1, dPin1, slot1, expectedOpn,  deltaOpn, datastrOpn,  testId+10);
			} 
		} // checking other pins
		serdes_disconnect_pins(currPin, EV_SERDES_DCL, 700e-6); // Open the relay on the current pin Rly	
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);	
	}
	
	return status;
}

boolean  MeasureCurrent(  evPinIterator pinInfo, boolean isOpen, float expected, float delta, int testId){
	
	bool status = true ;  //pass
	int savedSlot=0;
	char               datastr[512];
	ev_multi_float ppmu_meas;
	
	boolean firstTime=true; //Temporary Until the first measurement is fixed
	if (isOpen)
		sprintf (datastr,"  PPMU IM, FV=0.0v; VIH=VIL=VRef=0.750V; DUT Rly Open");
	else
		sprintf (datastr,"  PPMU IM, FV=0.0v; VIH=VIL=VRef=0.750V; DUT Rly Closed");
	
	EV_Pgid currPin;	
	int firstHsioRes = UTL_GetFirstHsioResource();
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
		
		status &= tester->DLog(abs(RLYCONCK_AUTONUM)+testId,  datastr, ppmu_meas,
							   expected -delta , expected+delta, U_A, NULL, slot, dPin);		
	}
	
	return status;
}

///////////////////////////////////////////////////////////////////////////////////
/* 
   TEST #1 - Check the connection between all the PPMU to their corresponding Driver
   a) Set VIH and VIL to 0.5V, Set PPMU to force 0.0V and Meas I. Open the relay and Measure I with PPMU
   b) Same setup. close the relay and measure current with PPMU.
    
                                                     ____________
                                                    |  Pluto PMU |
                                ____________________|F           |
                               |     _______________|S     x     |
    		        DC mode    |     |              |            |
    		        Opto Fet   R     R 1k           |____________|
    		           ____/___|_____|                   x=0~7
                      |        |
    	|\	1V		  8        8  
    VIH | \___________|___||___|________________________________________________________+
        |  \              ||
        |   \          100nF
        |   /                                                                        ----> to DUT
        |  / 1V
    VIL | /o__________ ___||___ ________________________________________________________-
        |/            |   ||   |
                      8        8 
                      |___/____|_____
		    		           |     |                ____________
                               R     R 1k            |  Pluto PMU |
                               |     |_______________|F           |
                               |_____________________|S    x      |
                                                     |            |
                                                     |____________|
                                                         x=0~7
    */
    /////////////////////////////////////////////////////////////

      ///////////////////////////////////////////////////////////////////////////////////
    /* 
      TEST #2 - Check the connection between all the PPMU to their corresponding Comparator
       a) Set Vref to 0.5V, Set PPMU to force 0.0V and Meas I. Open the relay and Measure I with PPMU
       b) Same setup. close the relay and measure current with PPMU.
    
                                                     ____________
                                                    |  Pluto PMU |
                                ____________________|F           |
                               |     _______________|S    x      |
		            DC mode    |     |              |            |
    		        Opto Fet   R     R 1k           |____________|
	    	           ____/___|_____|                  x=0~7
                      |        |
      	 /|	  		  8        8  
        / |___________|___||___|________________________________________________________+
       /  |  |            ||
      /   |  R         100nF
      \   |  |__                                                                     ----> to DUT
       \  |  R  |
        \ |__|__|_____ ___||___ ________________________________________________________-
         \|     |     |   ||   |
                |     8        8 
                |     |___/____|_____
    	Vterm___|	           |     |                ____________
         1V                    R     R 1k            |  Pluto PMU |
                               |     |_______________|F           |
                               |_____________________|S    x      |
                                                     |            |
                                                     |____________|
                                                          x=0~7
    */
	/////////////////////////////////////////////////////////////

	DcvStatus  testPmupp_DriverComp( EV_Pgid pinId){

	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	char               datastr[1024];
	const float               limit_test1_hi=2.00;       
	const float               limit_test1_lo=-0.2; 
		const float               expected_Drive_Opn= 0.0e-6; //0 uAmps when the relays are open
	const float               expected_Drive_Clsd= -10.0e-3 *1.5 ; // -10mA
 	const float               expected_DeltaOpen= 5.0e-3 ; //5.0mA limits None calibrated levels and PPmu KB 10/13/10
 	const float               expected_DeltaClosed= 6.0e-3; //6mA limits None calibrated levels and PPmu
       
	float expect = 0.0;

	float dvl_val=vForceLodi, dvh_val=vForceLodi, vTerm = vForceLodi;
	float voltageForce=0.0;

    ev_multi_float ppmu_meas;
	int          ppmu_ave = 100;     // number of PPMU averages 
	float min_limit,  max_limit,m_range ;
	EV_Pgid currPin;

	HsioPinGroupFilter filtByPin(pinId, 0);
	evPinIterator pinInfo(filtByPin.DlogGroup());

	expect = 0.0;
		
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
	
	tr_write_int (LOTXOOBCTL, pinId, 0x45, 0);  //Don't know why but resetting this so it could pass after Levels check
    tr_write_int (LORXCSR, pinId, 0x2 << 2, 0); // Drive the term resistors

	WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
	
	serdes_levels(pinId,dvl_val, dvh_val, 0.0/*vob*/, TR_NO_FLOAT/*vcom*/,
				  TR_NO_FLOAT/*emphasis*/,  TR_NO_FLOAT/*Vod*/, vTerm/*vref*/, TR_NO_FLOAT/*equalization*/);
	
	serdes_voltage_ppmu(pinId,    // EV_Pgid 
						0.0,     // value in Volt,
						1.2,  // v_range, 
						32.0e-3,   // i_range, 
						32.0e-3,   // clamp_lo,
						32.0e-3,   // clamp_hi,
						APPLY,   // state,   
						6e-3);   // delay  
			
	
	tr_write_int(STXDPCTL, pinId, (0x3 << 18) | 0x28000, 0);  //SD_TX_LODI, Diagnostic TX output to Lodi
	tr_write_int(LOTXCSR, pinId,  0x4, 0);            //Diagnostic drive signal from SD FPGA. 
	
	
	//////////////////////////////////////////////////////////////////////
	// STAGE A - set PMU FVMI and force 0.0V. VIH=VIL=VRef= 1v. Relay Open
	//////////////////////////////////////////////////////////////////////
	
	status &=MeasureCurrent(   pinInfo,  true,   expected_Drive_Opn,  expected_DeltaOpen, 10); // test the channels
	
	//////////////////////////////////////////////////////////////////////
	// STAGE B - set PMU FVMI and force 0.0V. VIH=VIL=VRef= 1v. Relay Closed
	//////////////////////////////////////////////////////////////////////
	serdes_connect_pins (pinId, EV_SERDES_DCL, 4000e-6); // Now Connect the DCL relays on all drive and Compare pins and slots selected.
	WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
	
	status &=MeasureCurrent(   pinInfo,  false,  expected_Drive_Clsd,  expected_DeltaClosed, 20 ); // test the channels
	
	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 700e-6); // opto-FET settling delay

	status &=MeasureCurrentPerPin(pinInfo, pinId,  expected_Drive_Clsd,  expected_DeltaClosed, expected_Drive_Opn,  expected_DeltaOpen, 30 ); // test the channels
	
	
	if ( status == true )
		return DcvPass ;
	else 
		return DcvFail ;
	}

// The following codes are already covered in the PPmu checker and the ADC transfer and levels Check. So no need to test again.
// The following code has not been integrated yet and will not be integrated. 
// I am keeping this codes for reference or just incase We need to add any more tests, which ca be used as a starter.
#if 0
DcvStatus testPmupp_DCCal(evPinIterator pinInfo, EV_Pgid pinId){

	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	char               datastr[1024];
	const float               limit_test1_hi=2.00;       
	const float               limit_test1_lo=-0.2;         
	int firstHsioRes = UTL_GetFirstHsioResource();

	float voltageForce=2.0;
	float expect = voltageForce/(3.9e3);
    ev_multi_float ppmu_meas;
	int          ppmu_ave = 10;     // number of PPMU averages 
	float min_limit,  max_limit,m_range ;
	EV_Pgid currPin;
	pinInfo.Start();	
	HsioCalConnector conn (pinId);
	///////////////////////////////////////////////////////////////////////////////////
    /* 
       - Check the connection between all the PPMUs to the DCCal.
       Open the DUT relay so that the Drivers and the comparators are disconnected. 
	  Connect the PPMU to the 3.9K Load on the DCCal.
      Having the PPMU in FVMI, Force 2v trhough the 3.9k to GND and measure the current flow. Do this on all PPMUs

	  ____________
	  |  Pluto PMU |
	  |           F|__________________________________/_______3.9k___
	  |     x      |                              |         |        |
	  |           S|_____________________________ | __/_____|        |             GND
	  |____________|                      |       |                  |           |_|_|_|             
	    x=0~7                             |       |___/_______1k_____|              |                  __________
                                          |       |         |        |         _____|                 |          |
                                          |______ | __/_____|        |________/_________________/|____| 2.5v Ref | 
                                          |       |                  |                          \|    |          |
	                                      |       |___/_______255____|                                |__________|
                                          |       |         |        |                           
                                          |______ | __/_____|        |
                                          |       |                  |
	                                      |       |___/_______64_____|
                                          |       |         |
                                          |______ | __/_____|
                                         
    */
    /////////////////////////////////////////////////////////////
		
		//sprintf (datastr,"Check PPmu Path to DCCal");
		
	expect = 0.0;
	
	//tester->DLogTestSubtitle(datastr);
	
	//printf("  Running factory relay stress test for %d loops\n", num_loops);
		
	if (tr_sp->reset_flag != EVs_RUN_MODE)
		return DcvHalted;

	// Open all dcl relays(all selected pins).
	//serdes_disconnect_pins(pinId, DCL, 100e-6);	
 
	serdes_voltage_ppmu
		(pinId,    
		 voltageForce,  // ev_multi_float &value,
		 voltageForce, // tr_float_t     v_range,
		 15e-3,  // tr_float_t     i_range,
		 15e-3,  // tr_float_t     i_limit,
		-15e-3,  // tr_float_t     i_limit,
		 CONN,   // ev_RTLS_on_off state,
		 1e-3);  // tr_float_t     delay);

	HsioCalConnector::ConnectPoint pts[] = {HsioCalConnector::RCAL_4K};
	
	if (EVt_CONNECTED_TO_TESTER != FALSE)  // if not simulation. Because of time outs
		conn.connect(pts);


	/*	
	  disconnect_pins(pinId, DCL, 0.004); // open all relays. TODO, need to open all relays
	  // Initialize all voltages
	 
	  voltage_ppmu(pinId, voltageForce, voltageForce, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
	  min_limit=-20e-3;  max_limit=20e-3; m_range=20e-3;
	  test_current_ppmu(pinId,
	  min_limit,
	  max_limit,
	  m_range,
	  ppmu_ave,
	  50e-3,
	  OO_NC,
	  EV_DONT_CARE,
	  ppmu_meas,
	  ev_MinorId::NIL,
	  __FILE__,
	  __LINE__);
	*/
	
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );

		int32 hsioChan = currPin.GetTCResource(1);
		//	int boardNum = getHsioCardNum(hsioChan);
		int32 hsioInstPin =  hsioChan - firstHsioRes;
		int slot= getDigitalSlotNum( hsioChan);	
		int dPin=getPinNumberOnCard( hsioChan);

		//	printf("\n HSIO card number = %02d, Lane = %02d , hsioChan = %02d , hsioInstPin = %02d , digPin = %02d   \n", 
		//	   boardNum, getHsioLaneNum(hsioChan),hsioChan,hsioInstPin,getDigPinfromHsioChan(hsioChan)  );
	
		ppmu_meas =measure_serdes_current_ppmu( currPin,	/*int32 pin_def*/
												   20e-3,	/*tr_float_t i_range*/
												   50,		/*int32 averages*/
												   CONN,	/*ev_RTLS_on_off state*/
												   PARALLEL, /*ev_RTLS_meas_method method*/
												   200e-6	/*tr_float_t delay*/);
		
		
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			ppmu_meas = expect; 
		
		sprintf (datastr,"  PPMU to DCCAL; PPMU: FV=2v Imeas through 3.9k");
		
		status &= 	tester->DLog(abs(RLYCONCK_AUTONUM),  datastr, ppmu_meas,
								 limit_test1_lo, limit_test1_hi, U_mA, NULL, slot, dPin);
		
	}
	
	if ( status == true )
		return DcvPass ;
	else 
		return DcvFail ;
	
}

DcvStatus testDCCal(evPinIterator pinInfo, EV_Pgid pinId ){

	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	typedef HsioCalConnector cpt;
	const char* RlyStr[]={"3R9k","1k", "255R", "64R", "RefDac"};
	cpt::ConnectPoint resConnect[]={cpt::RCAL_4K, cpt::RCAL_1K, cpt::RCAL_250, cpt::RCAL_65, cpt::REF_DAC1 };
	HsioCalConnector conn (pinId);

	char               datastr[1024];
	const float               limit_test1_hi=2.00;       
	const float               limit_test1_lo=-0.2;         

	float voltageForce=2.0;
	float expect = voltageForce/(3.9e3);
    ev_multi_float ppmu_meas;
	int          ppmu_ave = 10;     // number of PPMU averages
	float min_limit,  max_limit,m_range;
	EV_Pgid currPin;
	pinInfo.Start();
	
	///////////////////////////////////////////////////////////////////////////////////
    /* 
       - Check the relay connections of the DCCal.
       Open all the relays so that the Drivers, the comparators and all the PPMUs. 
	  Connect PPMU of pin 0 to the DCCal.
      Having the PPMU in FVMI, Force 2v to the relays and measure the current flow. Do this on all the relays

  	   ____________
	  |  Pluto PMU |
	  |           F|__________________________________/_______3.9k___
	  |     x      |                              |         |        |
	  |           S|_____________________________ | __/_____|        |             GND
	  |____________|                      |       |                  |           |_|_|_|             
	                                      |       |___/_______1k_____|              |                  __________
                                          |       |         |        |         _____|                 |          |
                                          |______ | __/_____|        |________/_________________/|____| 2.5v Ref | 
                                          |       |                  |                          \|    |          |
	                                      |       |___/_______255____|                                |__________|
                                          |       |         |        |                           
                                          |______ | __/_____|        |
                                          |       |                  |
	                                      |       |___/_______64_____|
                                          |       |         |
                                          |______ | __/_____|
                                          |       |
                                          |       |
                                          |       |
                                          |       |                               ______________
                                          |       |_____________________/_______ /              |
                                          |                                     /   Ref ADC     |
                                          |_____________________________/_______\               |
                                                                                 \______________|


    */
    /////////////////////////////////////////////////////////////
		
		//sprintf (datastr,"Check DCCal");
		
		//tester->DLogTestSubtitle(datastr);	
	expect = 0.01241;

	if (tr_sp->reset_flag != EVs_RUN_MODE)
		return DcvHalted;

	  
	/*
	  disconnect_pins(pinId, DCL, 0.004); // open all relays. TODO, need to open all relays
	  // Initialize all voltages
	 
	  voltage_ppmu(currPin, voltageForce, voltageForce, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
	  min_limit=-20e-3;  max_limit=20e-3; m_range=20e-3;
	  test_current_ppmu(pinId,
	  min_limit,
	  max_limit,
	  m_range,
	  ppmu_ave,
	  50e-3,
	  OO_NC,
	  EV_DONT_CARE,
	  ppmu_meas,
	  ev_MinorId::NIL,
	  __FILE__,
	  __LINE__);
	*/

	serdes_voltage_ppmu
		(pinId,    
		 voltageForce,  // ev_multi_float &value,
		 voltageForce, // tr_float_t     v_range,
		 15e-3,  // tr_float_t     i_range,
		 15e-3,  // tr_float_t     i_limit,
	    -15e-3,  // tr_float_t     i_limit,
		 CONN,   // ev_RTLS_on_off state,
		 1e-3);  // tr_float_t     delay);


	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		//	int boardNum = getHsioCardNum(hsioChan);
		//	int32 hsioInstPin =  hsioChan - HSIOTX1P;
		int slot= getDigitalSlotNum( hsioChan);
		int dPin=getPinNumberOnCard( hsioChan);
		//	cpt::ConnectPoint resConnect[]={cpt::RCAL_4K,cpt::RCAL_1K ,cpt::RCAL_250 ,cpt::RCAL_65 ,cpt::REF_DAC1 };
		
		for (int rly=0; rly<(sizeof(RlyStr)/sizeof(RlyStr[0]));rly++){
			//connect_DCCal(pinId, RlyStr[rly], 0.004); // TODO, need to close the corresponding DCCal relay
			sprintf (datastr,"  DCCAL; PPMU: FV=2v Imeas through %s",RlyStr[rly]);
			cpt::ConnectPoint pts[1];
			pts[0]=resConnect[rly];
			if (EVt_CONNECTED_TO_TESTER != FALSE)  // if not simulation. Because of time outs
				conn.connect(pts);
			        /*						  
					voltage_ppmu(currPin, voltageForce, voltageForce, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
					min_limit=-20e-3;  max_limit=20e-3; m_range=20e-3;
					test_current_ppmu(pinId,
					min_limit,
					max_limit,
					m_range,
					ppmu_ave,
					50e-3,
					OO_NC,
					EV_DONT_CARE,
					ppmu_meas,
					ev_MinorId::NIL,
					__FILE__,
					__LINE__);
					*/
		ppmu_meas =measure_serdes_current_ppmu( currPin,	/*int32 pin_def*/
												   20e-3,	/*tr_float_t i_range*/
												   50,		/*int32 averages*/
												   CONN,	/*ev_RTLS_on_off state*/
												   PARALLEL, /*ev_RTLS_meas_method method*/
												   200e-6	/*tr_float_t delay*/);
		
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			ppmu_meas = expect; 
		
		status &= tester->DLog(abs(RLYCONCK_AUTONUM)+rly,  datastr, ppmu_meas,
							   limit_test1_lo, limit_test1_hi, U_mA, NULL, slot, dPin);
		
		}
	}
	
	if ( status == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

DcvStatus testCalBus( evPinIterator pinInfo, EV_Pgid pinId){

	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	char               datastr[1024];
	const float               limit_test1_hi=2.00;       
	const float               limit_test1_lo=-0.2;         

	float voltageForce=2.0;
	float expect = voltageForce/(3.9e3);
    ev_multi_float ppmu_meas;
	int          ppmu_ave = 10;     // number of PPMU averages 
	float min_limit,  max_limit,m_range ;
	EV_Pgid currPin;
	pinInfo.Start();
	
	///////////////////////////////////////////////////////////////////////////////////
    /* 
       - Check the connections of the Cal Bus.
       Open all the relays on the Drivers, comparators, DCCal and all the PPMUs. 
	  Connect the OVI to the DCCal and make a measurement
     

  	   ____________
	  |  Pluto PMU |
	  |           F|__________________________________/_______3.9k___
	  |     x      |                              |         |        |
	  |           S|_____________________________ | __/_____|        |               GND
	  |____________|                      |       |                  |            |_|_|             
	                                      |       |___/_______1k_____|              |                  __________
                                          |       |         |        |         _____|                 |          |
                                          |______ | __/_____|        |________/_________________/|____| 2.5v Ref | 
                                          |       |                  |                          \|    |          |
	                                      |       |___/_______255____|                                |__________|
                                          |       |         |        |                           
                                          |______ | __/_____|        |                                                       __________
                                          |       |                  |________                                              |          |
	                                      |       |___/_______64_____|     ___\_____________\_________CAL_SENSE_LO--  o-----|A4        |
   ________                               |       |         |             |                                                 |   OVI    |
  |      A2|----o --CAL_SENSE_HI___/______|______ | __/_____|             |           ______\_________CAL_FORCE_LO--  o-----|A3        | 
  |  OVI   |                                      |                       |          |                                      |__________|
  |        |                                      |                       |__________|
  |______A1|----o --CAL_FORCE_HI___/______________|                                 _|_  
                                                                                   | | | 
                                                                                      GND



    */
    /////////////////////////////////////////////////////////////
		HsioCalConnector conn (pinId);
		HsioCalConnector::ConnectPoint pts[] = {HsioCalConnector::RCAL_4K};
		if (EVt_CONNECTED_TO_TESTER != FALSE)  // if not simulation. Because of time outs
			conn.connect(pts);
		
		expect = 0.01241;
		
		//tester->DLogTestSubtitle(datastr);
		
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return DcvHalted;
		
		for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()){  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
			
			int32 hsioChan = currPin.GetTCResource(1);
			int boardNum = getHsioCardNum(hsioChan);
			//int32 hsioInstPin =  hsioChan - HSIOTX1P;
			int ovi_slot = ((boardNum/32)*32) + 2;
		int slot= getDigitalSlotNum( hsioChan);	
		int dPin=getPinNumberOnCard( hsioChan);
		
#if 0
		//if ((UtlResourceManager->IsResourceInstalled(hsioChan)) && isFirstDCCalChannel( hsioChan))
#else
#endif
		{
			/*	///////////////////////////////////////////////////////////////////////////////////
			// CONNECT THE OVI TO THE PEC
			///////////////////////////////////////////////////////////////////////////////////
			
			fx1->oviConnectAnalog(ovi_slot,VI_CHAN1,VI_LOCAL); //connects to Analog 1
			fx1->oviConnectAnalog(ovi_slot,VI_CHAN2,VI_LOCAL);  //connects to Analog 3
			
			write_int(PECAL, pin, 0xF);  // Close Analog Bus #1 and #3 for the PecFx
			
			///////////////////////////////////////////////////////////////////////////////////
			//a) Force 5V with OVI connected to Analog1, force nothing measure voltage with OVI connected to Analog3
			///////////////////////////////////////////////////////////////////////////////////
			
			fx1->oviSetVoltage (ovi_slot, 1, 5.0, 1e-3 , -1e-3); //ch1 // current clamps
			fx1->oviSetCurrent (ovi_slot, 2, 0,  7.0, -2.0); //ch2 // voltage clamps
			fx1->oviGateOn (ovi_slot,1);
			fx1->oviGateOn (ovi_slot,2);
			EVt_delay (10e-3, "", __FILE__, __LINE__);
			
			// Read the OVI  
			fx1->oviMeasureVoltage (ovi_slot, 2,  v1); // Test measurement is here. 
			
			///////////////////////////////////////////////////////////////////////////////////
			// b) Force 5V with OVI connected to Analog1, force -20mA measure voltage with OVI connected to Analog3
			///////////////////////////////////////////////////////////////////////////////////
			
			fx1->oviSetVoltage (ovi_slot, 1, 5.0, 50e-3 , -50e-3); //ch1 // current clamps
			fx1->oviSetCurrent (ovi_slot, 2, -20e-3,  7.0, -2.0); //ch2
			fx1->oviGateOn (ovi_slot,1);
			fx1->oviGateOn (ovi_slot,2);
			EVt_delay (10e-3, "", __FILE__, __LINE__);
			
			// Read the OVI
			fx1->oviMeasureVoltage(ovi_slot, 2, v2); // Test measurement is here. 
         
			// Compute resistance
			if (EVt_CONNECTED_TO_TESTER == FALSE)  resistance = (limit_test2_hi+limit_test2_lo)/2;
			else              resistance = ((v1[0] - v2[0]) / 20e-3);
			*/        
			
			
			
			
			///	printf("\n HSIO card number = %02d, Lane = %02d , hsioChan = %02d , hsioInstPin = %02d , digPin = %02d   \n", 
			///	   boardNum, getHsioLaneNum(hsioChan),hsioChan,hsioInstPin,getDigPinfromHsioChan(hsioChan)  );
			
			if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
				ppmu_meas = expect; 
			//connect_DCCal(pinId, RlyStr[rly], 0.004); // TODO, need to close the corresponding DCCal relay
			sprintf (datastr,"  CalBus test Analog1 to Analog3 Using the 3.9k Resistor on the DCCal");
			
			/*	
			  
			voltage_ppmu(currPin, voltageForce, voltageForce, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__); //force V with PPMU
			min_limit=-20e-3;  max_limit=20e-3; m_range=20e-3;
			test_current_ppmu(pinId,
			min_limit,
			max_limit,
			m_range,
			ppmu_ave,
			50e-3,
			OO_NC,
			EV_DONT_CARE,
			ppmu_meas,
			ev_MinorId::NIL,
			__FILE__,
			__LINE__);
			*/
			
			status &= 	tester->DLog(abs(RLYCONCK_AUTONUM),  datastr, ppmu_meas,
									 limit_test1_lo, limit_test1_hi, U_mA, NULL, slot, dPin);
			

			///////////////////////////////////////////////////////////////////////////////////
				// Cleanup
				///////////////////////////////////////////////////////////////////////////////////
				/*    fx1->oviSetVoltage (ovi_slot, 1, 0, 50e-3, -50e-3); //ch1 // current clamps
					  fx1->oviSetCurrent (ovi_slot, 2, 0, 7.0, -2.0); //ch2
         fx1->oviSetVoltage (ovi_slot, 2, 0, 50e-3, -50e-3); //ch2
         fx1->oviDisconnect(ovi_slot,1);
         fx1->oviDisconnect(ovi_slot,2);
         fx1->oviGateOff (ovi_slot, 1);
         fx1->oviGateOff (ovi_slot, 2);
         EVt_delay (5e-3, "", __FILE__, __LINE__);
         
         write_int(PECAL, pin, 0xA);  // Open Analog Bus #1 and #3 for the PecFx
				*/
				
				
				
				}
		}
		if ( status == true )
			return DcvPass ;
		else 
			return DcvFail ;
		
}
#endif

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_RlyConnectTest::Test()
{
	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	//	HsioPinGroupFilter filtByPin(_pinId, 0);
	//	evPinIterator pinInfo(filtByPin.DlogGroup());
	//	HsioPinGroupFilter filtBySlot(_pinId, 5);
	//	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	tr_write_int (LOTXOOBCTL, _pinId, 0x45, 0);  // Temporary so it could pass after Levels check

	//test the DUT relay using the path from the PPMU to Driver, and  PPMU to Comparator (VTERM).
	status =testPmupp_DriverComp( _pinId);

	// restore the registers
	tr_write_int(STXDPCTL, _pinId, 0xaa814, 0);  
	tr_write_int(LOTXCSR, _pinId,  0x5, 0);  


	return (status);			
}

// ==========================================
// Begin code moved over from TM
// ==========================================

CCV_STATE HSIO_RelayConnect_Test(int intPgid)
{
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;

	EV_Pgid testPins = EV_Pgid(intPgid);
	dcvData.PinG = &testPins;

	dcvData.title= "hsiox_ck:Dut Relay"; 
	HSIO_RlyConnectTest RlyConnectDiag(&dcvData, testPins, HSIO_RlyConnectTest::_HsioPPmuToDrvChkEnable_);
	
	//Run task
	return DcvTask::convertStatus(RlyConnectDiag.runDcvTask());
}

