#pragma once

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : AT1x_DCV_Lib.cpp
// Created: 10/03/2017
// Purpose: Class declarations for all checker tasks.
//              
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "dev/DcvReg.h"

class AT1x_PowerMonitorTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
	
	void setHVAuthzd(const utl_IPinML& iPins, bool enable);
};


class ChkCleanup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// derived class from dcvReg
class at1x_dcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};


struct phxRegInfo;
class AT1x_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	static LTXC::DCVAPI::DiagStatus AT1xRegisterTest(
		const utl_IPinML& iPins,
		int   max_channels_per_section,
		const struct phxRegInfo *phxInfo);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
	static int m_verbose;
};



