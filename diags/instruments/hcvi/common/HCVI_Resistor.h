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
// Module: HCVI_Resistor.h
//
// Purpose: Calibrates all 8 calibration resistors on each segment of the board with the DMM and THCTL.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "DcvMeter.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_Resistor : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    double dmmMeasureAverage(const int average);
    DcvMeter::Measure_Rate dmmMeasureRate(const DcvMeter::Measure_Range dmmMeasRange, const int nplc);
    double dmmMeasureResolution(const DcvMeter::Measure_Range dmmMeasRange, const int nplc);
private:
    struct resStruct
    {
        double resistor;
        int resIdx;
        double fiVal1;
        double fiVal2;
        double iRange;
        std::string resName;
        double dmmResolution;
        DcvMeter::Measure_Range dmmMeasRange;
        DcvMeter::Measure_Range dmmMeasVRange;

        // Constructor
        resStruct(
            double resistor,
            int resIdx,
            double fiVal1,
            double fiVal2,
            double iRange,
            std::string resName,
            double dmmResolution,
            DcvMeter::Measure_Range dmmMeasRange,
            DcvMeter::Measure_Range dmmMeasVRange) :
        resistor(resistor),
        resIdx(resIdx),
        fiVal1(fiVal1),
        fiVal2(fiVal2),
        iRange(iRange),
        resName(resName),
        dmmResolution(dmmResolution),
        dmmMeasRange(dmmMeasRange),
        dmmMeasVRange(dmmMeasVRange)
        {}
    };
};
