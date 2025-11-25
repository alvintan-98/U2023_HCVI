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
// Module: MPT_PpmuCurrentMeasure.h
// Created: January 08, 2013
// Description:
//             Class definition for MPT PPMU Current Measure tasks.
//
// History:
//            2013/01/24  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"


class MPT_PpmuCurrentMeasure : public LTXC::DCVAPI::DcvTaskBase
{
public:
	int    TaskMode, MI_num_pts;
	bool LoadDefaultCal;
	bool ClearCoeffs_C2_C3;
	double MI_high_pt, MI_low_pt, AddMeasDelay;
	unsigned int DebugBitEnable;

	MPT_PpmuCurrentMeasure() 
	{
		LoadDefaultCal = true;
		ClearCoeffs_C2_C3 = false;
	};
	~MPT_PpmuCurrentMeasure() {};

	void InitParams(const utl_IPinML&);
	void GetParams();
	void TaskSetup(const utl_IPinML&);
	LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	void TaskCleanup(const utl_IPinML&);
	void UpdateCharParams(const utl_IPinML&);
}
;
