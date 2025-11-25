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
// Module: HSIO_MemoryTest.hxx
//
// Purpose: Contains HSIO Memory Test definition.
//
// History:
//          2009/08/25 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOMemoryTest_HXX
#define HSIOMemoryTest_HXX

#include "dcvTask.hxx"
#include "hsioRegistry_ck.hxx"

class HSIO_MemoryTest : public DcvTask {
    public:

	HSIO_MemoryTest(from_dcv_controller* dcvData, EV_Pgid  pinId, int32 memToTest) : DcvTask(dcvData) {
		_pinId = pinId;	
		_MemToTest=memToTest;
	} ;
	   virtual ~HSIO_MemoryTest(){};
    protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
	    EV_Pgid _pinId;
	    int32 _MemToTest;
};

#endif

