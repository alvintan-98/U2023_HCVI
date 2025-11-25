//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2013 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Nat Greco
// Module: MPT_PpmuCurrentForce.h
// Created: January 08, 2013
// Description:
//             Class definition for MPT PPMU Current Force chk, cal, vrf.
//
// History:
//            2013/01/24  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

#include "UnsignedVars.h"
#include "PinVars.h"
#include "UnisonDriversCommon.h"
#include "DatalogData.h"
#include "../../digital/apps/DIGITAL_SUPPORT.h"

class MPT_PpmuCurrentForce : public LTXC::DCVAPI::DcvTaskBase
{
public:
	int TaskMode, FI_num_pts, FI_num_samps;
	bool LoadDefaultCal;
	bool ClearCoeffs_C2_C3;
	double FI_high_pt, FI_low_pt, AddMeasDelay;
	unsigned int DebugBitEnable;
        UTL::DigitalDrvModeM1D digitalDrvModeM1D;
        UTL::DigitalLoadModeM1D digitalLoadModeM1D;

	MPT_PpmuCurrentForce()
	{
		LoadDefaultCal = true;
		ClearCoeffs_C2_C3 = false;
	};
        ~MPT_PpmuCurrentForce() {};

	void InitParams(const utl_IPinML&);
	void GetParams();
	void TaskSetup(const utl_IPinML&);
	LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	void TaskCleanup(const utl_IPinML&);
	void UpdateCharParams(const utl_IPinML&);
};

