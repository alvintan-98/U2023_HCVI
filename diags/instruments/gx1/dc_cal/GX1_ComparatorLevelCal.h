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
// Module: GX1_ComparatorLevelCal.h
//
// Purpose: Header of Comparator Level Cal
//
// History:
//          06/03/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_ComparatorLevelCal : public LTXC::DCVAPI::DcvTaskBase
{
	public:
	void	InitParams(const utl_IPinML&);
	void	GetParams(const utl_IPinML&);

	double	cal_upper_limit;
	double	cal_lower_limit;
	double	cal_delta_limit;
	double	vrf_max_point;
	double	vrf_min_point;
	int		vrf_point_count;
	double	vrf_offset;
	double	vrf_percent;
	unsigned dac_ctrl_val;
	int		dbg_verbose;

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML& Pins);
};
