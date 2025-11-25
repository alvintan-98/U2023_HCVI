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
// Module: HSIO_JitterTest.hxx
//
// Purpose: Contains HSIO Jitter Test definition.
//
// History:
//          2010/03/29 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOJITTERTest_HXX
#define HSIOJITTERTest_HXX

#include "dcvTask.hxx"
//#include "hsioRegistry_ck.hxx"
#include "tm_globals.hxx"

class HSIO_JitterTest : public DcvTask {
public:
	
	HSIO_JitterTest(from_dcv_controller* dcvData, EV_Pgid  pinId) : DcvTask(dcvData) {
		_pinId = pinId;	
	} ;
	virtual ~HSIO_JitterTest(){};
protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();
	boolean jitterTest_(evPinIterator pinInfoByPairs, int32 expected, char dlogStr[]);
	DcvStatus testJitter (evPinIterator pinInfoByPairs, evPinIterator pinInfoBySD );
	boolean waitForJitterBusy(int slot, EV_Pgid currPinId);
	void resetPI(evPinIterator pinInfoByPairs);

	EV_Pgid _pinId;

};

#endif

