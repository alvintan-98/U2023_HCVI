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
// Module: HCVI_GateTest.h
//
// Purpose: Check functionality of the per channel Gate control
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "UnisonDiag.h"
#include <string>

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_GateTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&){};

    bool GateTestOnOffForceV(const utl_IPinML& iPins);
    bool GateTestOnOffForceI(const utl_IPinML& iPins);
    bool LoopbackTest(const utl_IPinML& iPins);
private:
    struct loopbackStruct {
        double vForceChA;
        double vRangeChA;
        double iClampChA;
        double iForceChB;
        double iRangeChB;
        double vRangeChB;
        double vClampChB;
        VI_GATE_STATE gateChA;
        std::string gateChAStr;
        VI_GATE_STATE gateChB;
        std::string gateChBStr;
        double measChA;
        double measChB;

        // Constructor
        loopbackStruct(
            double vForceChA, double vRangeChA, double iClampChA,
            double iForceChB, double iRangeChB, double vRangeChB, double vClampChB,
            VI_GATE_STATE gateChA, std::string gateChAStr,
            VI_GATE_STATE gateChB, std::string gateChBStr,
            double measChA, double measChB) :
            vForceChA(vForceChA), vRangeChA(vRangeChA), iClampChA(iClampChA),
            iForceChB(iForceChB), iRangeChB(iRangeChB), vRangeChB(vRangeChB), vClampChB(vClampChB),
            gateChA(gateChA), gateChAStr(gateChAStr), gateChB(gateChB), gateChBStr(gateChBStr),
            measChA(measChA), measChB(measChB) {}
    };

    std::vector<loopbackStruct> loopbackStructs;
    double miTolerance;
    double mvTolerance;
    void performLoopbackTest(const utl_IPinML& ipinsChA, const utl_IPinML& ipinsChB, int swapIndex);
};

// ---------------------------------------------------------------------------
