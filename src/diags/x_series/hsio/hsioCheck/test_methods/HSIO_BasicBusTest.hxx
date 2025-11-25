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
// Module: HSIO_BasicBusTest.hxx
//
// Purpose: Contains HSIO BasicBus Test definition.
//
// History:
//          2009/09/16 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOBasicBusTest_HXX
#define HSIOBasicBusTest_HXX

#include "dcvTask.hxx"
#include "hsioRegistry_ck.hxx"
#include "tm_globals.hxx"

class HSIO_BasicBusTest : public DcvTask {
public:

	enum EnabledTests {  _HsioBoardIDChkEnable_,
						 _HsioPwrMonitorChkEnable_,
						 _HsioTemperatureChkEnable_,
						 _HsioEEpromChkEnable_,
						 _HsioDataBusChkEnable_,
						 _HsioBigDataBusChkEnable_,
						 _HsioSSDRDABasicChkEnable_,
						 _HsioDDSClockRiderChkEnable_,
						 _HsioBistChkEnable_,
						 _HsioBurstChkEnable_
	}; // enum enabledTests
	
	HSIO_BasicBusTest(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw, EnabledTests testEn) : DcvTask(dcvData) {
		_pinId = pinId;	
		_testEnabled =testEn;
		_dataLogRaw = dataLogRaw;
	} ;
	virtual ~HSIO_BasicBusTest(){};

protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();
	boolean burstTest_( unsigned int slot, unsigned int pinOnCard, EV_Pgid currPinId);
	DcvStatus testBurst (evPinIterator pinInfo );

	EV_Pgid _pinId;
	EnabledTests _testEnabled;
	boolean _dataLogRaw;
};

#endif

