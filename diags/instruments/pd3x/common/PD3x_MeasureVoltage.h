#pragma once

/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_MeasureVoltage.h
//
// Purpose: 
//
// History:
//          03/24/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class DcvMeter;

class PD3x_MeasureVoltage : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PD3x_MeasureVoltage() {};
        virtual ~PD3x_MeasureVoltage() {};

        bool runtest(const utl_IPinML& iPins, int dcvMode);

    private:
        int thcSlotNum;
        int syncSlot;
        int syncLine;
        bool isRev3orAbove;
};
