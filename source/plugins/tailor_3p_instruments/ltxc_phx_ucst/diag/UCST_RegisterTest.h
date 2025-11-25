#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: UCST_RegisterTest.h
//
// Purpose: Class declarations for register test tasks.
//
// History: 05/26/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "dev/DcvReg.h"

// derived class from dcvReg
class UCST_dcvReg : public LTXC::DCVAPI::dcvReg
{
	public:
		// The following are specialized verisons of addReg, getReg, and
		// getNumRegisters, respectively.  The specialization is to handle UCST-C
		// registers.
		void addSpecialReg(LTXC::DCVAPI::dcvRegInfo regInfo);
		LTXC::DCVAPI::dcvRegInfo getSpecialReg(int i);
		int  getNumSpecialRegisters() { return m_specialRegisters.size(); }

		// This is a specialized verison of doRegTest.
		bool doSpecialRegTest(const utl_IPinML& iPins, LTXC::DCVAPI::testMethodEnum tMethod);
	protected:
		virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
	private:
		std::vector <LTXC::DCVAPI::dcvRegInfo> m_specialRegisters;
};


struct phxRegInfo;
class UCST_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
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
