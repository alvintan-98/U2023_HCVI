#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_VoltageMonitor.h
//
// Purpose: Checks the basic functionality of voltage monitors of each channel.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_VoltageMonitor : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
private:
    struct vMonitorStruct
    {
        int vRangeIdx;
        unsigned wDataRise;
        unsigned wDataFall;
        double posRailV;
        double negRailV;
        int vMonitorBit;
        int posNegFlag;

        // Constructor
        vMonitorStruct(
            int vRangeIdx,
            unsigned wDataRise,
            unsigned wDataFall,
            double posRailV,
            double negRailV,
            int vMonitorBit,
            int posNegFlag) :
        vRangeIdx(vRangeIdx),
        wDataRise(wDataRise),
        wDataFall(wDataFall),
        posRailV(posRailV),
        negRailV(negRailV),
        vMonitorBit(vMonitorBit),
        posNegFlag(posNegFlag)
        {}
    };
};
