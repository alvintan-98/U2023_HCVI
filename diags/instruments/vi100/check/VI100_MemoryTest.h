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
// Module: VI100_MemoryTests.h
//
// Purpose: This test checks the DDR external memory integrity
//          using direct memory read/write of different data patterns
//          (all 0s, all 1s, alt 01, LFSR)
//
// History:
//          05/10/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

// -----------------------------------------------------------------------

#include "dev/DcvTaskBase.h"

class VI100_DdrMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// -----------------------------------------------------------------------

