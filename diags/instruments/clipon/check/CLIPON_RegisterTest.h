#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: CLIPON_Checker.h
//
// Purpose: Class declarations for all checker tasks.
//
// History: 03/12/2015 Adel Sawaya.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "dev/DcvReg.h"

// derived class from dcvReg
class CLIPON_dcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};


struct phxRegInfo;
class CLIPON_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	static LTXC::DCVAPI::DiagStatus RegisterTest(
		const utl_IPinML& iPins,
		const struct phxRegInfo *phxInfo, bool quickTest);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
	static int m_verbose;
};
