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
// Module: HSIO_DcLBConnectTest.hxx
//
// Purpose: Contains HSIO DrvRcvImpDc Connect Test definition.
//
// History:
//          2010/08/19 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIODCLBCONNECTTest_HXX
#define HSIODCLBCONNECTTest_HXX

#include "dcvTask.hxx"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"

class HSIO_DcLBConnectTest : public DcvTask {

public:


	HSIO_DcLBConnectTest(from_dcv_controller* dcvData, EV_Pgid  pinId, bool isCalibrated /*true if it is called from verify flow*/);
	virtual ~HSIO_DcLBConnectTest();

protected:

	DcvStatus Test() ;
	void setup();
	void cleanup();
	DcvStatus testLBConnection(  evPinIterator pinInfo, EV_Pgid pinId);
	boolean checkContacts(  EV_Pgid pinId, float fv, int testId);

	EV_Pgid _pinId;
	bool _isCalibrated;
	float _dfltFI, _pmuForceV, _pmuVClampHi;
};

#endif

