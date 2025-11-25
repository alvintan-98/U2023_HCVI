#pragma once
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_AlarmTest.h
//
// Purpose: This test checks that the alarms bit set by the FPGA are set
//          when the hardware conditions trigger them.
//
// History:
//          07/23/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

// ---------------------------------------------------------------------------

class VI100_AlarmTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};

    bool AlarmTestOnMV(const utl_IPinML& iPins);
    bool AlarmTestOnMI(const utl_IPinML& iPins);
    bool AlarmTestOnMVD(const utl_IPinML& iPins);
};
// ---------------------------------------------------------------------------
