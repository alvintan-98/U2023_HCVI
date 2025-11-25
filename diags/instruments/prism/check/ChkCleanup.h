#pragma once
/**************************************************************************
 * (c) Copyright 2018-2019, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module : ChkCleanup.h
// Created: 09/10/2018
// Purpose: Class declaration for checker cleanup task.
//
// History:
//           09/10/2018 Sukhjot Bassi  Rev. 1.0  Created
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// ---------------------------------------------------------------------------

class ChkCleanup : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// ---------------------------------------------------------------------------
