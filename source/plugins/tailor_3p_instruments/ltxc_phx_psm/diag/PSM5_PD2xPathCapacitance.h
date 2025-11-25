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
// Module: PSM5_PD2xPathCapacitance.cpp
//
// Purpose: Measure the capacitance of instrument's path connection cables. 
//
// History:
//          07/26/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PSM5_PD2xPathCapacitance : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PSM5_PD2xPathCapacitance() {};
        virtual ~PSM5_PD2xPathCapacitance() {};

        bool runtest(const utl_IPinML& iPins);

    private:
        bool statusPSM5Cage[2];
        std::string pinListBuff;
        std::set<int> validSlots;
        bool skipPsm5Check;
};
