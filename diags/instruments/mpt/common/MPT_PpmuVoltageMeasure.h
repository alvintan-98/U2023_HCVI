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
// Module: MPT_PpmuVoltageMeasure.h
// Created: January 08, 2013
// Description:
//             Class definition for MPT PPMU Voltage Measure 
//             Tasks.
//
// History:
//            2013/01/08  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"


class MPT_PpmuVoltageMeasure : public LTXC::DCVAPI::DcvTaskBase
{
public:
        int    TaskMode, MV_num_pts;
	double MV_high_pt, MV_low_pt;
	bool LoadDefaultCal;
	bool ClearCoeffs_C2_C3;

	MPT_PpmuVoltageMeasure() 
        {
		LoadDefaultCal = true;
		ClearCoeffs_C2_C3 = false;
	};
	~MPT_PpmuVoltageMeasure() {};

	void InitParams(const utl_IPinML&);
	void GetParams();
	void TaskSetup(const utl_IPinML&);
	LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	void TaskCleanup(const utl_IPinML&);
	void UpdateCharParams(const utl_IPinML&);
};
