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
// Module: HCVI_ForceCurrentMeasureCurrent.h
//
// Purpose: Calibrates the force and measure current’s 8 ranges (5uA, 50uA, 500uA, 5mA, 50mA, 500mA, 5A, 30A).
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_ForceCurrentMeasureCurrent : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
private:
    struct fimiStruct
    {
        double resistor;
        int iRangeIdx;
        int vRangeIdx;

        // Constructor
        fimiStruct(
            double resistor,
            int iRangeIdx,
            int vRangeIdx) :
        resistor(resistor),
        iRangeIdx(iRangeIdx),
        vRangeIdx(vRangeIdx)
        {}
    };
};
