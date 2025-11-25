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
// Module: HCVI_30APowerDomain.cpp
//
// Purpose: Checks the 30A power domain of the HCVI and its corresponding.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_30APowerDomain.h"
#include "../common/HCVI_DiagUtil.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"
#include "libdiags/DcvUtils/PlotUtils.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace std;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_30APowerDomain::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    int dcvMode = 0;
    int verbose(0);
    int samples(0);
    bool plotData(true);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("PlotData", plotData);

    GenericDlog::useRegistry(HCVI_ck_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r2p5V);
    VI.ForceV(viAPins, 0.0);
    VI.SetRailsV(viAPins, 25, -25, VI_RAILS_BALANCED);
    reg.setResource(viAiPins.GetFilteredTesterBusResource());
    reg.write(CH_CSR2, CH_CSR2_DRIVE_L_WE | CH_CSR2_DRIVE_L);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (2 << CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET)); // measure rail voltage
    for (int posNegRail = 0; posNegRail < 2; ++posNegRail) {
        if (posNegRail == 0)
            reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
        else
            reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
        VI.ClearMeasurements(viAPins);
        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
        VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, HCVI_DcvUtil::r2p5V, samples, UTL_VOID, UTL_VOID);
        VI.SetRailsV(viAPins, 25, -25, VI_RAILS_HIGH_CURRENT);
        VI.Wait(viAPins);
        int numPins = viAiPins.GetNumPins();
        FloatM2D railResult(numPins, samples);
        VI.ReadMeasureSamples(viAPins, railResult, 0.0); // 1V ADC MV range, TODO: there is 2's complement conversion issue
        int pinIdx(0);
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            FloatS2D measVSamples(1, samples);
            measVSamples[0] = railResult[SITE_1][pinIdx] / HCVI_DcvUtil::railConvertFactor;
            RWFloatS1DIter meaItr = measVSamples[0].Begin();
            int itrCount = 1;
            double t1Value = (posNegRail == 0) ? 34.0 : -34.0;
            double t2Value = (posNegRail == 0) ? 17.69 : -17.69;
            int t1Point(0);
            int t2Point(0);
            int t1Flag(0);
            int t2Flag(0);
            double interval = fabs(t1Value - t2Value) / 450e-6 / 500e-9; // Expect fall time:450uS, sample time:500nS
            for (; !meaItr.End(); ++meaItr, ++itrCount) {
                if (posNegRail == 0) { // positive rail
                    if((*meaItr < t1Value) && (fabs(*meaItr - t1Value) < interval) && t1Flag == 0) {
                        t1Point = itrCount;
                        t1Flag = 1;
                        if (verbose) std::cout << "Start at sample: " << t1Point << " t1Point:" << measVSamples[0][t1Point] << std::endl;
                    }
                    if((*meaItr > t2Value) && (fabs(*meaItr - t2Value) < interval) && t2Flag == 0) {
                        t2Point = itrCount;
                        t2Flag = 1;
                        if (verbose) std::cout << "Stop at sample: " << t2Point << " t2Point:" << measVSamples[0][t2Point] << std::endl;
                    }
                }
                else { // negative rail
                    if((*meaItr > t1Value) && (fabs(*meaItr - t1Value) < interval) && t1Flag == 0) {
                        t1Point = itrCount;
                        t1Flag = 1;
                        if (verbose) std::cout << "Start at sample: " << t1Point << " t1Point:" << measVSamples[0][t1Point] << std::endl;
                    }
                    if((*meaItr < t2Value) && (fabs(*meaItr - t2Value) < interval) && t2Flag == 0) {
                        t2Point = itrCount;
                        t2Flag = 1;
                        if (verbose) std::cout << "Stop at sample: " << t2Point << " t2Point:" << measVSamples[0][t2Point] << std::endl;
                    }
                }
            }
            if (HCVI_DcvUtil::isSim()) {
                t1Point = 20;
                t2Point = samples - 20;
            }
            double fallTime = (t2Point - t1Point) * 500e-9; // sample time:500nS
            double beforeFallValue = measVSamples[0][t1Point];
            double afterFallValue = measVSamples[0][t2Point];
            std::stringstream dlogMsg;
            if (posNegRail == 0)
                dlogMsg << "Positive rail: +34V / At sample: " << t1Point;
            else
                dlogMsg << "Negative rail: -34V / At sample: " << t1Point;
            int testId(10 * posNegRail);
            double tolerance = 0.1; // 10%
            double expectValue = (posNegRail == 0) ? 34 : -34;
            double loLim = (posNegRail == 0) ? (expectValue - expectValue * tolerance) : (expectValue - fabs(expectValue) * tolerance);
            double hiLim = (posNegRail == 0) ? (expectValue + expectValue * tolerance) : (expectValue + fabs(expectValue) * tolerance);
            if (HCVI_DcvUtil::isSim())
                beforeFallValue = expectValue;
            testPassed &= GenericDlog::DLog(
                /* testID   */ testId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ beforeFallValue,
                /* expected */ expectValue,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ dlogMsg.str().c_str());
            dlogMsg.str("");
            if (posNegRail == 0)
                dlogMsg << "Positive rail: +17.69V / At sample: " << t2Point;
            else
                dlogMsg << "Negative rail: -17.69V / At sample: " << t2Point;
            expectValue = (posNegRail == 0) ? 17.69 : -17.69;
            loLim = (posNegRail == 0) ? (expectValue - expectValue * tolerance) : (expectValue - fabs(expectValue) * tolerance);
            hiLim = (posNegRail == 0) ? (expectValue + expectValue * tolerance) : (expectValue + fabs(expectValue) * tolerance);
            if (HCVI_DcvUtil::isSim())
                afterFallValue = expectValue;
            testId += 1;
            testPassed &= GenericDlog::DLog(
                /* testID   */ testId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ afterFallValue,
                /* expected */ expectValue,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ dlogMsg.str().c_str());
            dlogMsg.str("");
            dlogMsg << "Rail Fall Time";
            expectValue = 450e-6; // 450uS
            loLim = expectValue - expectValue * tolerance;
            hiLim = expectValue + expectValue * tolerance;
            if (HCVI_DcvUtil::isSim())
                fallTime = expectValue;
            testId += 1;
            testPassed &= GenericDlog::DLog(
                /* testID   */ testId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ fallTime,
                /* expected */ expectValue,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ dlogMsg.str().c_str());

            if (plotData) {
                std::stringstream title;
                title << "30A Power Domain (" << ((posNegRail == 0) ? "Positive Rail" : "Negative Rail") << ")";
                std::ostringstream path;
                path << "/tmp/30APowerDomain_" << ((posNegRail == 0) ? "PosRail" : "NegRail") << "_Slot" << slot << "_Ch" << chan << ".csv";
                std::string xlabel = "Samples";
                std::string ylabel = "Voltage (V)";
                std::string names = "Slot " + std::to_string(slot) + " Ch " + std::to_string(chan);
                DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, measVSamples[0], path.str());
            }
        }
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------