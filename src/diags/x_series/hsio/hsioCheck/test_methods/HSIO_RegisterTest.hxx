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
// Module: HSIO_RegisterTest.hxx
//
// Purpose: Contains HSIO Register Test definition.
//
// History:
//          2009/08/21 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIORegisterTest_HXX
#define HSIORegisterTest_HXX

#include "dcvTask.hxx"
#include "hsioRegistry_ck.hxx"
#include "tm_globals.hxx"

class HSIO_RegisterTest : public DcvTask {
    public:
	HSIO_RegisterTest(from_dcv_controller* dcvData, evc_Pgid  pinId) : DcvTask(dcvData) {
		_pinId = pinId;	
	} ;
	   virtual ~HSIO_RegisterTest(){};
    protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
	    evc_Pgid _pinId;
};

#endif

