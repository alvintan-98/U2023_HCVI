#pragma once

/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_MemoryTest.h
//
// Purpose: Contains MPT Memory Test definition.
//
// History:
//          09/25/2012 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// XPAT sodimm memory test
class MPT_XpatMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// MPAT sodimm memory test
class MPT_MpatMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// MPAT AUX vector memory test
class MPT_AuxMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// MPAT IOS map memory test
class MPT_IosMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};
