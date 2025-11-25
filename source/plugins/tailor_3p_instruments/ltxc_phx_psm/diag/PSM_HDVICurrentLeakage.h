#pragma once

/*************************************************************************\
 * (c) Copyright 2022, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PSM_HDVICurrentLeakage.h
//
// Purpose: Measure the current leakage of HDVI. 
//
// History:
//          05/23/2022  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include <set>

class PSM_HDVICurrentLeakage : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PSM_HDVICurrentLeakage() {};
        virtual ~PSM_HDVICurrentLeakage() {};

        bool runtest(const utl_IPinML& iPins);

    private:
        bool statusPSMCage[2];
        std::string pinListBuff;
        std::set<int> validSlots;
};
