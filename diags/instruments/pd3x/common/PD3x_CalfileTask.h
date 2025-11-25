#pragma once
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
// Module : PD3x_CalfileTask.h
// Description:
//             Class definition for Calfile Utilities. These will be run as
//             mandatory tasks.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;


class PD3x_LoadDefaultCal : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};


class PD3x_LoadCal : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};


class PD3x_SaveCal : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};
