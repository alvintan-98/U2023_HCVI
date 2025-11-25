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
// Module: HSIO_DrvRcvImpTest.hxx
//
// Purpose: Contains HSIO DrvRcvImp Test definition.
//
// History:
//          2010/06/16 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIODrvRcvImpTest_HXX
#define HSIODrvRcvImpTest_HXX

#include "dcvTask.hxx"

class HSIO_DrvRcvImpTest : public DcvTask {

public:


	HSIO_DrvRcvImpTest(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw);
	virtual ~HSIO_DrvRcvImpTest();

protected:

	DcvStatus Test() ;
	void setup();
	void cleanup();
	EV_Pgid _pinId;
	boolean _dataLogRaw;

};

#endif

