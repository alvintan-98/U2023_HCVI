#pragma once

/**************************************************************************
 * (c) Copyright 2021, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_PD2xMVAccuracy.h
//
// Purpose: 
//
// History:
//          08/16/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PSM5_PD2xMVAccuracy : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PSM5_PD2xMVAccuracy() {};
        virtual ~PSM5_PD2xMVAccuracy() {};

        bool runtest(const utl_IPinML& iPinsPSM5, const utl_IPinML& iPinsPD2x, const utl_IPinML& iPinsSDUCBit, const utl_IPinML& iPinsSDUSPI, const utl_IPinML& iPinsSDUPowerSupply);

    private:
        bool statusPSM5Cage[2];
        std::string pinListBuff;
        std::string pinListSDUCBitBuff;
        std::string pinListSDUSPIBuff;
        std::string pinListSDUPowerSupplyBuff;
        std::set<int> validSlotsPD2x;
        std::set<int> validSlotsSDU;
        bool skipPsm5Check;
};
