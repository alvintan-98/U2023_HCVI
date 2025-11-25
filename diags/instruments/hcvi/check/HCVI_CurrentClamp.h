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
// Module: HCVI_CurrentClamp.h
//
// Purpose: Checks the basic functionality of current clamps of each channel.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_CurrentClamp : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
private:
    struct iClampStruct
    {
        double vForce;
        double vRange;
        double iClamp;
        double resistor;
        double iRange;
        int iRangeIdx;

        // Constructor
        iClampStruct(
            double vForce,
            double vRange,
            double iClamp,
            double resistor,
            double iRange,
            int iRangeIdx) :
        vForce(vForce),
        vRange(vRange),
        iClamp(iClamp),
        resistor(resistor),
        iRange(iRange),
        iRangeIdx(iRangeIdx)
        {} 
    };
};
