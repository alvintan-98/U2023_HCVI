#pragma once

/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DacCtrlCal.h
//
// Purpose: Header of DAC Control Cal
//
// History:
//          02/09/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_DacCtrlCal : public LTXC::DCVAPI::DcvTaskBase
{
	public:
	int		verbose;
	int		pre_cal;

	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML& Pins);
};
