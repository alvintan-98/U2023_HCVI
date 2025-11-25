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
// Module: MPT_PpmuCurrentForceMeasure.h
// Created: May 22, 2013
// Description:
//             Class definition for MPT PPMU Current Force/Measure checker.
//
// History:
//            2013/05/22  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"


class MPT_PpmuCurrentForceMeasure : public LTXC::DCVAPI::DcvTaskBase
{
public:
        int    FIMI_num_pts;
	double FIMI_high_pt, FIMI_low_pt;

	MPT_PpmuCurrentForceMeasure() {};
        ~MPT_PpmuCurrentForceMeasure() {};

	void InitParams(const utl_IPinML&);
	void GetParams();
	void TaskSetup(const utl_IPinML&);
	LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	void TaskCleanup(const utl_IPinML&);
	void UpdateCharParams(const utl_IPinML&);
}
;

