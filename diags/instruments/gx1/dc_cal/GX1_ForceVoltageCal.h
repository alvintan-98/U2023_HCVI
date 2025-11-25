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
// Module: GX1_ForceVoltageCal.h
//
// Purpose: Header of Force voltage Cal
//
// History:
//          05/17/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_ForceVoltageCal : public LTXC::DCVAPI::DcvTaskBase
{
	public:
	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	double	vrf_min_point;
	double	vrf_max_point;
	int		vrf_point_count;
	unsigned dac_ctrl_val;

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML& Pins);
};
