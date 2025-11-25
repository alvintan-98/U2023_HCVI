#pragma once

/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_RelayCount.h
//
// Purpose:
//             Display or Reset the relay count values
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class HCVI_RelayCount : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        bool runtestReset(const utl_IPinML& iPins);
        bool runtestReportCount(const utl_IPinML& iPins);
        void checkForResetInit(const utl_IPinML& iPins);
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
};
