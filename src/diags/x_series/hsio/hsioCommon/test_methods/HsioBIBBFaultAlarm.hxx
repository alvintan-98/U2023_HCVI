////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2011 by LTX-Credence,        //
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
// Module: HSIOBIBBFaultTest.hxx
//
// Purpose: Contains HSIO BIBB Fault Test definition.
//
// History:
//          2011/12/01 armkhach.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOBIBBFaultTest_HXX
#define HSIOBIBBFaultTest_HXX

#include "dcvTask.hxx"
#include "tm_globals.hxx"

class HSIO_BIBBFaultTest : public DcvTask {
public:

	HSIO_BIBBFaultTest(from_dcv_controller* dcvData, EV_Pgid  pinId, const char * dlogComment) : DcvTask(dcvData) {
		_pinId = pinId;
		_dlogComment = dlogComment;
	} ;
	virtual ~HSIO_BIBBFaultTest(){};
	
protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();

	const char * _dlogComment;
	EV_Pgid _pinId;
};

#endif
