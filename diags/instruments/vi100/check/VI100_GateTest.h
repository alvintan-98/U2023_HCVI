#pragma once
/**************************************************************************
 * (c) Copyright 2021-, Cohu, Inc.                                        *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_GateTest.h
//
// Purpose: Check functionality of the per channel Gate control
//
// History:
//          04/20/2021 Wayne Wang  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// ---------------------------------------------------------------------------

class VI100_GateTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    
    bool GateTestOnForceV(const utl_IPinML& iPins);
    bool GateTestOnForceI(const utl_IPinML& iPins);
    bool LoopbackTest(const utl_IPinML& iPins);
};

// ---------------------------------------------------------------------------
