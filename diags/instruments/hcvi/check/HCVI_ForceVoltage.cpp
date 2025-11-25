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
// Module: HCVI_ForceVoltage.cpp
//
// Purpose: Check measure voltage.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_ForceVoltage.h"
#include "../common/HCVI_DiagUtil.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/idriver/calConnect.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCVAPI;    // for PinGroupFilter

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_ForceVoltage::Execute(const utl_IPinML& iPins)
{
    int numTestPoints(3);
    double const chkPoints[5][3] = {
        { -2.500, 0.0, 2.500  },
        { -5.000, 0.0, 5.000  },
        { -10.00, 0.0, 10.00  },
        { -25.00, 0.0, 25.00  },
        { -60.00, 0.0, 60.00  },
    };
    
    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    double selectRange(0.0);
    int samples(0);

    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);

    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Get tolerance from XML file
    double dummyVar(0.0);
    double fvTolerance(0.0);
    DiagSupportLib::GetTaskLimits("FvTolerance", dummyVar, dummyVar, fvTolerance, 0.0, 0.0, 0.0);

    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    VI.SetClampsI(viAPins, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
    VI.SetMeasureIRange(viAPins, HCVI_DcvUtil::r5mA);
    CalConnect::connectChanHsLsRelays(viAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::GND_COMM);
    for(unsigned int vRng = 0; vRng < PHX_HCVI::MAX_FV_RANGES; ++vRng) {
        if((selectRange != 0) && (HCVI_DcvUtil::FVRanges[vRng] != selectRange))
            continue;
        double vForce(0.0);
        FloatM1D measV(viAPins.GetNumPins(), 0.0);

        VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::FVRanges[vRng]);
        VI.Gate(viAPins, VI_GATE_ON);
        for(int tp = 0; tp < numTestPoints; tp++) {
            vForce = chkPoints[vRng][tp];
#ifdef USE_FPVI_POWERBOX
        if (vForce > 25)
            HCVI_DcvUtil::setRailsV(viAPins, 60, 0);
        else if (vForce < -25)
            HCVI_DcvUtil::setRailsV(viAPins, 0, -60);
        else
            HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif
            VI.ForceV(viAPins, vForce);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
            VI.MeasureVAverage(viAPins, measV, vForce);

            double expectedValue(vForce);
            double loLim(0);
            double hiLim(0);
            loLim = expectedValue - (HCVI_DcvUtil::FVRanges[vRng] * fvTolerance);
            hiLim = expectedValue + (HCVI_DcvUtil::FVRanges[vRng] * fvTolerance);
            int testID = vRng * 10000 + tp * 100;
            std::stringstream fvDlogMsg;
            fvDlogMsg << "TP " << vForce << "V / " << HCVI_DcvUtil::FVRanges[vRng] << "V Range";
            if(HCVI_DcvUtil::isSim())
                measV[SITE_1] = expectedValue;

            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ measV[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ fvDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
        }
        VI.ForceV(viAPins, 0.0);
        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ---------------------------------------------------------------------------