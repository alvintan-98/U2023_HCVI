/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : PD3x_RegisterTest.h
// Created: 02/11/2020
// Description:
//              Register Test 
// History:
//           02/11/2020   -hmoghadam- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"


class PD3x_dcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
		virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);

};


struct phxRegInfo;
class PD3x_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
	public:
		static LTXC::DCVAPI::DiagStatus PD3xRegisterTest(const utl_IPinML& iPins,
				int   max_channels_per_segment,
				const struct phxRegInfo *phxInfo);
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&) {};
		static int m_verbose;
};

