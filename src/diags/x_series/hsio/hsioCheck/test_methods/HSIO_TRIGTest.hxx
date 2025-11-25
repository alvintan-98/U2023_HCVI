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
// Module: HSIO_TRIGTest.hxx
//
// Purpose: Contains HSIO TRIG Test definition.
//
// History:
//          2010/2/24 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOTRIGTest_HXX
#define HSIOTRIGTest_HXX

#include "dcvTask.hxx"
//#include "hsioRegistry_ck.hxx"
#include "tm_globals.hxx"

class HSIO_TRIGTest : public DcvTask {
public:
	
	HSIO_TRIGTest(from_dcv_controller* dcvData, EV_Pgid  pinId) : DcvTask(dcvData) {
		_pinId = pinId;	
	} ;
	virtual ~HSIO_TRIGTest(){};
protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();
	EV_Pgid _pinId;
	DcvStatus testTRIG( EV_Pgid pinId );
	boolean checkWithPPMU(int testId, float expectValP, float expectValN, evPinIterator pinInfo, const char dlogStr0[], const char dlogStr[], int currSlot);
	boolean loadPatAndStart(EV_Pgid pinId, const char buff[],const char patFile[]);
};

#endif

