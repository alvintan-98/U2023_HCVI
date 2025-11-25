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
// Author: Ravi Mirakhur
// Module: MPT_DriverImpedance.h
// Created: June 09, 2013
// Description:
//             Class definition for MPT Driver Impedance calibration and
//             verify
//
// History:
//            2013/06/09  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include "genericDlog.h"
class MPTLevelsUtil;
class TornadoDcvUtil;


class MPT_DriverImpedance : public LTXC::DCVAPI::DcvTaskBase
{
public:
	int    TaskMode, Imp_num_pts;
	double Imp_high_pt, Imp_low_pt;

	MPT_DriverImpedance() {};
	~MPT_DriverImpedance() {};

	void InitParams(const utl_IPinML&);
//	void GetParams();

	void TaskSetup(const utl_IPinML&);
	LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	void TaskCleanup(const utl_IPinML&);
	void UpdateCharParams(const utl_IPinML&);
//	void set_pinConfiguration(const utl_IPinML& pins,int wrData);
	DCV::GenericDlog *dlog;      // Data log pointer
	TornadoDcvUtil *dcvUtil;     // pointer to DiagUtils
	MPTLevelsUtil  *levelsUtil;  // Levels utility class

};


