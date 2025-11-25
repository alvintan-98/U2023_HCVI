#pragma once
/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_Bandwidth.h
//
// Purpose: Tests all the supported HCVI bandwidth selections.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "UnisonDiag.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_Bandwidth : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
private:
    bool BandwidthFvMode(const utl_IPinML& iPins);
    bool BandwidthFiMode(const utl_IPinML& iPins);

    struct BandwidthResult
    {
        double bandwidth;
        int t10Point;
        int t90Point;
        double tDelta;
        double vTau;
        bool success;
    };

    BandwidthResult calculateBandwidth(
        UTL::FloatM1D &measurements,
        double startVoltage,
        double endVoltage,
        double startPercent,
        double stopPercent,
        double samplingRate,
        bool connectRload,
        double loadRes,
        int verbose = 0);
};
