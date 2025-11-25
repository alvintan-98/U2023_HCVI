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
// Module: PSM5_GX1FixtureCalTest.h
//
// Purpose: GX1 Fixure Timing Cal test
//
// History:
//  07/28/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include <set>

class PSM5_GX1FixtureMeasureTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PSM5_GX1FixtureMeasureTest() {};
        virtual ~PSM5_GX1FixtureMeasureTest() {};
        bool runtest(const utl_IPinML& allGx1Ipins);

    private:
        bool statusPSM5Cage[2];
        std::string pinListBuff;
        std::set<int> validSlots;
        bool skipPsm5Check;
        bool logStdf;
};

