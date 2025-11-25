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
// Module: HSIO_LVDSBUSVrf.hxx
//
// Purpose: Contains HSIO LVDSBUS Vrf definition.
//
// History:
//          2010/05/25 Adel Sawaya.  Rev. 1.0  Created 
//
/////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOLVDSBUSVrf_HXX
#define HSIOLVDSBUSVrf_HXX
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HSIO_LVDSBUSTest.hxx"


class HSIO_LVDSBUSVrf : public HSIO_LVDSBUSTest {

	virtual boolean getEyeCenters(LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis);
	virtual boolean checkPerLapisEye_perFreq ( LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis,
											   int slot, int testID, int yStep);

public:
	HSIO_LVDSBUSVrf(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw, LvdsSetups LvdsDbgParam_):HSIO_LVDSBUSTest
	(dcvData,pinId,dataLogRaw, LvdsDbgParam_, _VRF_){};

	virtual ~HSIO_LVDSBUSVrf(){};
};

#endif

