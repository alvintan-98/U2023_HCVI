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
// Module: GX1_ClampVoltageCal.h
//
// Purpose: Header of clamp voltage Cal
//
// History:
//          05/21/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_ClampVoltageCal : public LTXC::DCVAPI::DcvTaskBase
{
	public:
	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	double	clamp_low_lo_lim;
	double	clamp_low_hi_lim;
	double	clamp_high_lo_lim;
	double	clamp_high_hi_lim;
	double	vrf_ch_min_point;
	double	vrf_ch_max_point;
	int		vrf_ch_point_count;
	double	vrf_cl_min_point;
	double	vrf_cl_max_point;
	int		vrf_cl_point_count;

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};
