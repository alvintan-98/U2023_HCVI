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
// Module: VI100_BusAccess.h
//
// Purpose: This test checks the communication from segment FPGA to all the instrument peripheral components
//          such as the ADCs, cal switches, connect switches, and DACs using the different data patterns
//
// History:
//          06/04/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class VI100_BusAccess : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&){};

        bool TestForceDac(const utl_IPinML& iPins);
        bool TestRailDac(const utl_IPinML& iPins);
        bool TestMvdAdc(const utl_IPinML& iPins);
        bool TestClampDac(const utl_IPinML& iPins);
        bool TestCalIoRelays(const utl_IPinML& iPins);
};
