/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HSIO_DcLBConnectTest.cxx
//
// Purpose: Contains HSIO Driver Receiver Test definition.
//
// History:
//          2010/08/19 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////


#include "HSIO_DcLBConnectTest.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioDcvLibrary.hxx"
#include "etic/EVe_SerdesVoltagePpmu.hxx"
#include <string>
#include "UDSDiagSupport.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"              // for Phx_digitalUtils
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace DCV;                    // for GenericDlog

#define DRVRCVZCK_AUTONUM        -10

extern boolean isExtendedMode;


HSIO_DcLBConnectTest::HSIO_DcLBConnectTest(from_dcv_controller* dcvData, EV_Pgid  pinId, bool isCalibrated) : DcvTask(dcvData) {
	_pinId = pinId;
	_isCalibrated = isCalibrated;	
	_pmuForceV= 0.80;
	_pmuVClampHi= 2.0;
	_dfltFI =  0.002; // 2mA to force a voltage clamp if there is no load (in this case the loppback is broken)
} 

HSIO_DcLBConnectTest::~HSIO_DcLBConnectTest(){
}

void HSIO_DcLBConnectTest::setup()
{
}

void HSIO_DcLBConnectTest::cleanup()
{
}

// iterate on all pins. For every pin setup the adjacent pin to drive an the current pin to measure (via PPMU).
// Also for every operation (from above) measure the other pins and make sure that they are measuring 0V (cross-talk check)

boolean  HSIO_DcLBConnectTest::checkContacts(  EV_Pgid pinId, float fv, int testId){
	
	bool status = true ;  //pass
	int savedSlot=-1;
	char    datastr[512];
	float delta = (_isCalibrated) ? 0.05000 : 0.150000; //50mV if calibrated otherwise 150mV
	float deltaOtherPins=0.075; // 75mV for the V clamp

	ev_multi_float ppmu_meas;

	int adjacentPin[]={18,19,16,17,22,23,20,21,26,27,24,25,30,31,28,29,
					   2,3,0,1,6,7,4,5,10,11,8,9,14,15,12,13};
	
	boolean firstTime=true; //Temporary Until the first measurement is fixed

	HsioPinGroupFilter filtByPin(pinId, 0);
	HsioPinGroupFilter filtByPin1(pinId, 0);
	HsioPinGroupFilter filtByPin2(pinId, 0);

	evPinIterator pinInfo(filtByPin.DlogGroup());  // used for the current pin
	evPinIterator pinInfo1(filtByPin1.DlogGroup()); // used to iterate for the adjacent pin
	evPinIterator pinInfo2(filtByPin2.DlogGroup()); // used to iterate for the other pins

	EV_Pgid currPin;	
	int		currSlot = -1;
	bool	finger_ok = false;
	int firstHsioRes = UTL_GetFirstHsioResource();
	pinInfo.Start();
	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes;
		int slot= getDigitalSlotNum( hsioChan);
		int dPin=getPinNumberOnCard( hsioChan);
		int  adjdPin=0;

		if (isPhxTH()){ // only do this for DMDx system.
		if (currSlot != slot)
		{
			// TODO: refactor in UDIG to use the new Fingerboard objects.
			currSlot  = slot;
			finger_ok = false;
			int module;
			translator.systemSlot2physicalCageSlot(currSlot, module);

			LTXC::Core::Instrument *mstreet = Phx_digitalUtils::getMainStreet(module);
			if (mstreet || DiagSupportLib::GetFactoryMode())
			{
				finger_ok=true;
				vector<std::string> fbNameList = {"LTXC_PHX_FINGER_HSIO", "LTXC_FB_HSIO"};
				if (DCVAPI::DiagSupportAPI::rightFingerBoard(
						mstreet, currSlot, fbNameList ) == false)
				{
					if (DiagSupportLib::GetFactoryMode()) { 
						printf("Warning: finger board EEPROM check is skipped.\n");
						printf("The EEPROM of the finger board may not be programmed.\n");
					}
					else {
						GenericDlog::DLogFailMessage(currSlot, 0, 0, "Finger board does not "
							"match what the test expects", " LTXC_PHX_FINGER_HSIO or LTXC_FB_HSIO");
						finger_ok = false;
					}
				}
			}
		}

		if (!finger_ok) continue;
		}
		//For now I am adding these wait and extra dummy measurements on the first channel of every slot
		if (savedSlot !=slot)
			firstTime=true;

		boolean adjPinFound=false;

		// get adjacent pin. 
		EV_Pgid adjPin;	
		pinInfo1.Start();
		for (adjPin = pinInfo1.Next(); (!pinInfo1.Done()) && (!adjPinFound); adjPin = pinInfo1.Next()){  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
		
			int32 tmpHsioChan = adjPin.GetTCResource(1);
			int tmpSlot= getDigitalSlotNum( tmpHsioChan);
			if (slot == tmpSlot){
				adjdPin=getPinNumberOnCard(tmpHsioChan);
				if (adjacentPin[(adjdPin-1)] == (dPin-1)) {
					adjPinFound=true; // the adjacent pin is found
					break;
				}
			}
		}

		// force voltage from adjacent ppmu
		serdes_voltage_ppmu(adjPin,    // EV_Pgid 
						   fv,     // value in Volt,
							1.2,  // v_range, 
							8.0e-3,   // i_range, 
							0.0e-3,   // clamp_lo,
							_pmuVClampHi,   // clamp_hi,
							APPLY,   // state,   
							6e-3);   // delay	



		if (firstTime){ // Make sure that the first pin on every board gets a settling delay.
			waitForBpestBusy( currPin, BPEST_ANY_BUSY);
			WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
			savedSlot=slot;
		}
		
		ppmu_meas =measure_serdes_voltage_ppmu( currPin,	/*int32 pin_def*/
												   2.0,	/*tr_float_t v_range*/
												   1000,		/*int32 averages*/
												   APPLY,	/*ev_RTLS_on_off state*/
												   500e-6	/*tr_float_t delay*/);
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			ppmu_meas = fv; 
		
		sprintf (datastr,"  PPMU VM. forcing %2.2fv from PPMU %d, and measuring using ppmu %d ", fv, adjdPin,dPin );
		
		status &= tester->DLog(abs(DRVRCVZCK_AUTONUM)+testId,  datastr, ppmu_meas,
							   fv -delta , fv+delta, U_V, NULL, slot, dPin);	

		// if system is not calibrated don't execute. 
		// This is the case of using this test as a DutIo (called from the Checker flow.
		if (_isCalibrated){ 
		// check the other pins.
		// iterate on all pins in the current slot and check that the other pins measures 0.
		EV_Pgid otherPin;	
		pinInfo2.Start();
		for (otherPin = pinInfo2.Next(); !pinInfo2.Done(); otherPin = pinInfo2.Next()){  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
		
			int32 tmpHsioChan = otherPin.GetTCResource(1);
			int tmpSlot= getDigitalSlotNum( tmpHsioChan);
			if (slot == tmpSlot){
				int tmpdPin=getPinNumberOnCard(tmpHsioChan);
				if ((adjdPin != tmpdPin) && (dPin!= tmpdPin)){
					serdes_current_ppmu(otherPin,// EV_Pgid
										_dfltFI,    //value Force I
										8.0e-3, //i_range,
										2.0,    //v_range
										0.0,  //v_lim_lo
										_pmuVClampHi,	   //v_lim_hi
										APPLY,  //state*
										500e-6); //delay	
					
					ppmu_meas =measure_serdes_voltage_ppmu( otherPin,	/*int32 pin_def*/
															   2.0,	/*tr_float_t v_range*/
															   1000,		/*int32 averages*/
															   APPLY,	/*ev_RTLS_on_off state*/
															   500e-6	/*tr_float_t delay*/);
					if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
						ppmu_meas = 0; 
					sprintf (datastr," Checking Other Ch.expecting V clamp");
					
					status &= tester->DLog(abs(DRVRCVZCK_AUTONUM)+testId+10, datastr , ppmu_meas,
										  _pmuVClampHi-deltaOtherPins ,_pmuVClampHi+ deltaOtherPins, U_V, NULL, tmpSlot, tmpdPin);				
				}
			}
		}
		}//if (_isCalibrated){ 
		// put back to 0		
			serdes_voltage_ppmu(adjPin,    // EV_Pgid 
							0.0,     // value in Volt,
							1.2,  // v_range, 
							8.0e-3,   // i_range, 
							0.0e-3,   // clamp_lo,
							_pmuVClampHi,   // clamp_hi,
							APPLY,   // state,   
							6e-3);   // delay	

		serdes_current_ppmu(adjPin,// EV_Pgid
						_dfltFI,    //value Force I
						8.0e-3, //i_range,
						2.0,    //v_range
						0.0,  //v_lim_lo
						_pmuVClampHi,	   //v_lim_hi
						APPLY,  //state*
						500e-6); //delay		
	}
	
	return status;
}

/////////////////////////////////////////////////////////////

DcvStatus  HSIO_DcLBConnectTest::testLBConnection(  evPinIterator pinInfo, EV_Pgid pinId){

	bool status = true ;  //pass
	char               datastr[1024];
   
	float dvl_val,dvh_val,vTerm;
	dvl_val=0.2;
	dvh_val=0.4;
	vTerm=0.3;

	//////////////////////////////////////////////////////////////////////
	// Setup
	//////////////////////////////////////////////////////////////////////
		
	if (tr_sp->reset_flag != EVs_RUN_MODE)
		return DcvHalted;

	// open all dcl relays(all selected pins).
	//	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 700e-6); // opto-FET settling delay
	//	connecting DCL so the driver doesn't go to DUT safe mode.
	serdes_connect_pins (pinId, EV_SERDES_DCL, 3e-3); // Connect the DCL relays on all drive and Compare pins and slots selected.
	
	write_int(BDUTRLYCTL, pinId, 0x2);//Open the relays

	pinInfo.Start();
	EV_Pgid currPin = pinInfo.Next();
	int32 hsioChan = currPin.GetTCResource(1);
	int slot= getDigitalSlotNum( hsioChan);
	WaitWithSlotWrite(6000, slot);// wait 6mS for settling	

	serdes_levels(pinId,dvl_val, dvh_val, 0.0/*vob*/, TR_NO_FLOAT/*vcom*/,
				  TR_NO_FLOAT/*emphasis*/,  TR_NO_FLOAT/*Vod*/, vTerm/*vref*/, TR_NO_FLOAT/*equalization*/);
	
	serdes_voltage_ppmu(pinId,    // EV_Pgid 
						0.0,     // value in Volt,
						1.2,  // v_range, 
						8.0e-3,   // i_range, 
						0.0e-3,   // clamp_lo,
						_pmuVClampHi,   // clamp_hi,
						APPLY,   // state,   
						6e-3);   // delay

	WaitWithSlotWrite(3000, slot);// wait 3mS for settling	

	//force 0 current and measure voltage 
	serdes_current_ppmu(pinId,// EV_Pgid
						_dfltFI,    //value Force I
						8.0e-3, //i_range,
						2.0,    //v_range
						0.0,  //v_lim_lo
						_pmuVClampHi,	   //v_lim_hi
						APPLY,  //state*
						500e-6); //delay	
		
	//  set PMU FVMV and force 0.8V.
	status &=checkContacts( pinId, _pmuForceV, 10); // test the channels
	
	if ( status == true )
		return DcvPass ;
	else 
		return DcvFail ;
	}


// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_DcLBConnectTest::Test()
{

    
	DcvStatus status = DcvPass ;  //pass
	HsioPinGroupFilter filtByPin(_pinId, 0);
	evPinIterator pinInfo(filtByPin.DlogGroup());
	HsioPinGroupFilter filtBySlot(_pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	//Test the loopback connection using the path from the PPMU of the drive to the PPMU of the comparator.
	status =testLBConnection(pinInfo, _pinId);

	// restore the registers
	tr_write_int(STXDPCTL, _pinId, 0xaa814, 0);  
	tr_write_int(LOTXCSR, _pinId,  0x5, 0);  
	serdes_disconnect_pins(_pinId, EV_SERDES_DCL, 700e-6); // opto-FET settling delay


	return (status);			
}
