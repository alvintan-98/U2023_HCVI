#pragma once
/**************************************************************************
 * (c) Copyright 2023-2023, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: FPVI_RegisterTest.h
//
// Purpose:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

// ---------------------------------------------------------------------------

class FPVI_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// ---------------------------------------------------------------------------

// derived class from dcvReg
class FPVI_dcvReg : public LTXC::DCVAPI::dcvReg
{
    protected:
    virtual bool recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
    virtual int  getChannelToLog(int instrumentRelativeId);
};
