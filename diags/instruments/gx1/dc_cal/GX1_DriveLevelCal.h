#pragma once

/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DriveLevelCal.h
//
// Purpose: Header of Drive Level Cal
//
// History:
//          05/21/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_DriveLevelCal : public LTXC::DCVAPI::DcvTaskBase
{
	public:
	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	double	vrf_max_point;
	double	vrf_min_point;
	int		vrf_point_count;
	int		pre_cal;				// 0: Normal cal; 1: Pre-cal
	int		task_type;				// 0: check; 1: cal; 2: verify
	int		driver_type;			// 0: VIH;   1: VIL; 2: VTT
	int		driver_mode;			// 0: HV;    1: HS
	unsigned dac_ctrl_val;
	unsigned measure_point;

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML& Pins);
};
