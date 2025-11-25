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
// Module: HSIO_RlyConnectTest.hxx
//
// Purpose: Contains HSIO Relays Connection Test definition.
//
// History:
//          2009/09/10 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIORlyConnectTest_HXX
#define HSIORlyConnectTest_HXX

#include "dcvTask.hxx"
#include "hsioRegistry_ck.hxx"
#include "tm_globals.hxx"

class HSIO_RlyConnectTest : public DcvTask {
public:
	enum EnabledTests { _HsioPPmuToDrvChkEnable_
	}; // enum enabledTests
	HSIO_RlyConnectTest(from_dcv_controller* dcvData, EV_Pgid  pinId, EnabledTests testEn) : DcvTask(dcvData) {
		_pinId = pinId;	
		_testEnabled =testEn;
	} ;
	virtual ~HSIO_RlyConnectTest(){};
protected:
	DcvStatus Test();
	void setup();
	void cleanup();
	EV_Pgid _pinId;
	EnabledTests _testEnabled;
};

#endif

