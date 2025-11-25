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
// Module: MPT_PpmuCurrentClamp.h
// Created: February 26, 2013
// Description:
//             Class definition for MPT PPMU Current Clamp check, cal, verify.
//
// History:
//            2013/02/26  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

class MPT_PpmuCurrentClamp : public LTXC::DCVAPI::DcvTaskBase
{
public:
        int    TaskMode, Ich_num_pts, Icl_num_pts;
	double Ich_high_pt, Ich_low_pt, Icl_high_pt, Icl_low_pt;
	bool LoadDefaultCal;
	bool ClearCoeffs_C2_C3;

	MPT_PpmuCurrentClamp()
	{
		LoadDefaultCal = true;
		ClearCoeffs_C2_C3 = false;
	};
        ~MPT_PpmuCurrentClamp() {};

	void InitParams(const utl_IPinML&);
	void GetParams();
	void TaskSetup(const utl_IPinML&);
	LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	void TaskCleanup(const utl_IPinML&);
	void UpdateCharParams(const utl_IPinML&);
}
;
