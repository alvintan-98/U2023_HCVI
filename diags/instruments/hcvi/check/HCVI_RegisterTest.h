#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_RegisterTest.h
//
// Purpose: Tests the instance of every register of the board.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

class utl_IPinML;

// ---------------------------------------------------------------------------

class HCVI_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// ---------------------------------------------------------------------------

// derived class from dcvReg
class HCVI_dcvReg : public LTXC::DCVAPI::dcvReg
{
    protected:
    virtual bool recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
    virtual int getChannelToLog(int instrumentRelativeId);
};
