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
// Module: HSIO_PinLeakage.cxx
//
// Purpose: Include file for HsioX PinLeakage Checker.
//
// History:
//          2009/05/01 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(HSIO_PINLEAKAGE_HXX)
#define HSIO_PINLEAKAGE_HXX

#if !defined(DcvTask_Hxx)
#include "dcvTask.hxx"
#endif

class pinLeakageGross : public iterDcvTask {
	public:
		pinLeakageGross(from_dcv_controller* dcvData): iterDcvTask(dcvData) {} ;
		virtual ~pinLeakageGross(){};
	protected:
		DcvStatus iterTest(int) ;
		void setup();
		void cleanup();
		void iterSetup(int);
		void iterCleanup(int);
};

#endif

