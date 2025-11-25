#pragma once

/**************************************************************************
 * (c) Copyright 2025-, Cohu, Inc.                                        *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_DdrBistTest.h
//
// Purpose: This test checks the DDR external memory integrity using
//          built-in self-test control interface with different data patterns
//         (all 0s, all 1s, alt 01, LFSR)
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// -----------------------------------------------------------------------
class HCVI_DdrBistTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&) {};
};

// -----------------------------------------------------------------------
