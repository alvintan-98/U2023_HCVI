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
// Module: HCVI_Rail.cpp
//
// Purpose: Checks that the initialize, config, and programmable rails of each channel work within the expected ranges.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_Rail.h"
#include "HCVI_DiagUtil.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "libdiags/DcvUtils/PlotUtils.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <iostream>
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace std;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_Rail::Execute(const utl_IPinML& iPins)
{
    std::vector<railStruct> railStructs = {
        // posRailV  negRailV       railMode    
        // --------  --------  -----------------
        {     25.0,    -25.0,  VI_RAILS_BALANCED },
        {     60.0,      0.0,  VI_RAILS_POSITIVE },
        {      0.0,    -60.0,  VI_RAILS_NEGATIVE },
    };

    bool testPassed(true);
    int dcvMode = 0;
    int numTestPoints(0);
    int verbose(0);
    int samples(0);
    bool plotBowTie(false);

    string railModeStr[3] = {
        "HCVI Rails Positive (+60V,0V) - Measure ",
        "HCVI Rails Negative (0V,-60V) - Measure ",
        "HCVI Rails Balanced (+25V,-25V) - Measure "
    };

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);

    if (dcvMode == DCV::verify)
        DiagSupportLib::GetCharParameter("PlotBowTie", plotBowTie);

    string posNegStr[2] = { "Positive", "Negative" };
    string railVrfStr[4] = { 
        "Positive Balanced",
        "Negative Balanced",
        "Positive Stacked",
        "Negative Stacked"
    };
    string railVrfPathStr[4] = { 
        "Positive_Balanced",
        "Negative_Balanced",
        "Positive_Stacked",
        "Negative_Stacked"
    };

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize Rail test
    VI.Initialize(viAPins);
    VI.SetClampsV(viAPins, HCVI_DcvUtil::r2p5V, -HCVI_DcvUtil::r2p5V);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r2p5V);
    VI.SetMeasureSamples(viAPins, samples);
    VI.ForceI(viAPins, 0.0);
    double overhead(HCVI_DcvUtil::railOverhead);
    double posRail(0.0 + overhead);
    double negRail(0.0 - overhead);
    reg.setResource(viAiPins.GetFilteredTesterBusResource());
    reg.write(CH_CSR2, CH_CSR2_DRIVE_L_WE | CH_CSR2_DRIVE_L);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (2 << CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET)); // measure rail voltage
    if (dcvMode == DCV::checker) {
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
            reg.setResource(testiPin.GetFilteredTesterBusResource());
            int testId(10);
            for (int posNegRail = 0; posNegRail < 2; ++posNegRail) {
                if (posNegRail == 0)
                    reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                else
                    reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                double measRail = HCVI_DcvUtil::measureRail(testiPin, samples);
                std::stringstream dlogMsg;
                dlogMsg << "HCVI After Initialize " << posNegStr[posNegRail] << " Rail";
                testId += 1;
                double expectValue = (posNegRail == 0) ? posRail : negRail;
                double loLim = (posNegRail == 0) ? (expectValue - expectValue * 0.2) : (expectValue - fabs(expectValue) * 0.2);
                double hiLim = (posNegRail == 0) ? (expectValue + expectValue * 0.2) : (expectValue + fabs(expectValue) * 0.2);
                if (HCVI_DcvUtil::isSim())
                    measRail = expectValue;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measRail,
                    /* expected */ expectValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ dlogMsg.str().c_str());
            }
        }
        // Config Rail test
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
            reg.setResource(testiPin.GetFilteredTesterBusResource());
            int testId(100);
            for (auto tp : railStructs) {
                for (int posNegRail = 0; posNegRail < 2; ++posNegRail) {
                    if (posNegRail == 0)
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                    else
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                    VI.SetRailsV(testPin, tp.posRailV, tp.negRailV, tp.railMode);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                    if (verbose)
                        std::cout << "Rail Mode: " << VI.GetRailsMode(testPin) << std::endl;
                    double measRail = HCVI_DcvUtil::measureRail(testiPin, samples);
                    std::stringstream dlogMsg;
                    dlogMsg << railModeStr[static_cast<int>(VI.GetRailsMode(testPin)[SITE_1])] << posNegStr[posNegRail] << " Rail";
                    testId += 1;
                    double expectValue = (posNegRail == 0) ? (tp.posRailV + overhead) : (tp.negRailV - overhead);
                    double loLim = (posNegRail == 0) ? (expectValue - expectValue * 0.2) : (expectValue - fabs(expectValue) * 0.2);
                    double hiLim = (posNegRail == 0) ? (expectValue + expectValue * 0.2) : (expectValue + fabs(expectValue) * 0.2);
                    if (HCVI_DcvUtil::isSim())
                        measRail = expectValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measRail,
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dlogMsg.str().c_str());
                }
            }
            VI.SetRailsV(testPin, 2.5, -2.5);
        }
        // Program Rail test
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
            reg.setResource(testiPin.GetFilteredTesterBusResource());
            int testId(1000);
            for (int testPoint = 1; testPoint <= numTestPoints; ++ testPoint) {
                double railV = 60 / numTestPoints * testPoint;
                if (railV < 25.0) {
                    for (int posNegRail = 0; posNegRail < 2; ++posNegRail) {
                        if (posNegRail == 0)
                            reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                        else
                            reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                        VI.SetRailsV(testPin, railV, -railV);
                        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                        if (verbose)
                            std::cout << "Rail Mode: " << VI.GetRailsMode(testPin) << std::endl;
                        double measRail = HCVI_DcvUtil::measureRail(testiPin, samples);
                        std::stringstream dlogMsg;
                        dlogMsg << "HCVI Program Rails +" << railV << ",-" << railV << " - Measure " << posNegStr[posNegRail] << " Rail";
                        testId += 1;
                        double expectValue = (posNegRail == 0) ? (railV + overhead) : (-railV - overhead);
                        double loLim = (posNegRail == 0) ? (expectValue - expectValue * 0.2) : (expectValue - fabs(expectValue) * 0.2);
                        double hiLim = (posNegRail == 0) ? (expectValue + expectValue * 0.2) : (expectValue + fabs(expectValue) * 0.2);
                        if (HCVI_DcvUtil::isSim())
                            measRail = expectValue;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ testId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measRail,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ dlogMsg.str().c_str());
                    }
                }
                else {
                    for (int posNegRailMode = 0; posNegRailMode < 2; ++posNegRailMode) {
                        for (int posNegRail = 0; posNegRail < 2; ++posNegRail) {
                            std::stringstream dlogMsg;
                            if (posNegRail == 0)
                                reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                            else
                                reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                            if (posNegRailMode == 0) {
                                VI.SetRailsV(testPin, railV, 0.0);
                                dlogMsg << "HCVI Program Rails +" << railV << ",0.0" << " - Measure " << posNegStr[posNegRail] << " Rail";
                            }
                            else {
                                VI.SetRailsV(testPin, 0.0, -railV);
                                dlogMsg << "HCVI Program Rails 0.0,-" << railV << " - Measure " << posNegStr[posNegRail] << " Rail";
                            }
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                            double measRail = HCVI_DcvUtil::measureRail(testiPin, samples);
                            if (verbose)
                                std::cout << "Rail Mode: " << VI.GetRailsMode(testPin) << std::endl;
                            testId += 1;
                            double expectValue = (posNegRail == 0) ? (railV + overhead) : (- overhead);
                            if (posNegRailMode == 1)
                                expectValue = (posNegRail == 0) ? (overhead) : (-railV - overhead);
                            double loLim = (posNegRail == 0) ? (expectValue - fabs(expectValue) * 0.2) : (expectValue - fabs(expectValue) * 0.2);
                            double hiLim = (posNegRail == 0) ? (expectValue + fabs(expectValue) * 0.2) : (expectValue + fabs(expectValue) * 0.2);
                            if (HCVI_DcvUtil::isSim())
                                measRail = expectValue;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ testId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measRail,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dlogMsg.str().c_str());
                        }
                    }
                }
            }
            VI.SetRailsV(testPin, 2.5, -2.5);
        }
    } // end of checker
    else { // verify
        int numOfPins = viAPins.GetNumPins();
        std::vector<std::string> names;
        FloatS2D currentRailPlot(4, numTestPoints); // Positive/Negative Balanced, Positive/Negative Stacked
        FloatS2D railErrorLowLimPlot(4, numTestPoints);
        FloatS2D railErrorHighLimPlot(4, numTestPoints);
        FloatS3D railErrorPlot(4, numOfPins, numTestPoints);
        VI.ForceI(viAPins, 0.0, HCVI_DcvUtil::r500mA);
        VI.SetClampsI(viAPins, HCVI_DcvUtil::r500mA, -HCVI_DcvUtil::r500mA);
        VI.SetRailsV(viAPins, 25, -25, VI_RAILS_BALANCED);
        double tolerance = 0.05; // HW has not defined Rail spec. Temporarily using tolerance 5%.
        int sign(1);
        int pinIdx(0);
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
            reg.setResource(testiPin.GetFilteredTesterBusResource());
            for (int railMode = 0; railMode < 2; ++railMode) { // Positive/Negative Balanced, Positive/Negative Stacked
                for (int posNegRail = 0; posNegRail < 2; ++posNegRail) {
                    if (posNegRail == 0) {
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                        sign = 1;
                    }
                    else {
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                        sign = -1;
                    }
                    for (int testPoint = 1; testPoint <= numTestPoints; ++ testPoint) {
                        double railV = (railMode == 0) ? 25 : 60;
                        double progRailV = railV / numTestPoints * testPoint;
                        if (railMode == 1 && posNegRail == 0) // positive stacked
                            VI.SetRailsV(testPin, progRailV, 0.0);
                        else if (railMode == 1 && posNegRail == 1) // negative stacked
                            VI.SetRailsV(testPin, 0.0, -progRailV);
                        else // balanced
                            VI.SetRailsV(testPin, railV, -railV);
                        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                        double measRail = HCVI_DcvUtil::measureRail(testiPin, samples);
                        std::stringstream dlogMsg;
                        if (posNegRail == 0)
                            dlogMsg << railVrfStr[2 * railMode] << " rail:" << progRailV + overhead << "V";
                        else
                            dlogMsg << railVrfStr[2 * railMode + 1] << " rail:" << -progRailV - overhead << "V";
                        int testId(10000 * railMode + 1000 * posNegRail + testPoint);
                        double expectValue = (posNegRail == 0) ? (progRailV + overhead) : (-progRailV - overhead);
                        double loLim = (posNegRail == 0) ? (expectValue - expectValue * tolerance) : (expectValue - fabs(expectValue) * tolerance);
                        double hiLim = (posNegRail == 0) ? (expectValue + expectValue * tolerance) : (expectValue + fabs(expectValue) * tolerance);
                        if (HCVI_DcvUtil::isSim())
                            measRail = expectValue;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ testId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ measRail,
                            /* expected */ expectValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ dlogMsg.str().c_str());
                        if (plotBowTie) {
                            currentRailPlot[railMode * 2 + posNegRail][testPoint - 1] = sign * progRailV + sign * overhead;
                            railErrorLowLimPlot[railMode * 2 + posNegRail][testPoint - 1] = sign * progRailV + sign * overhead - loLim;
                            railErrorHighLimPlot[railMode * 2 + posNegRail][testPoint - 1] = sign * progRailV + sign * overhead - hiLim;
                            railErrorPlot[railMode * 2 + posNegRail][pinIdx][testPoint - 1] = sign * progRailV + sign * overhead - measRail;
                        }
                    }
                }
            }
            if (plotBowTie) {
                std::string chanNum = "Slot " + std::to_string(slot) + " Ch " + std::to_string(chan);
                names.push_back(chanNum);
            }
        }
        if (plotBowTie) {
            for (int idx = 0; idx < 4; ++idx) {
                std::stringstream title;
                title << "Rail Error " << railVrfStr[idx];
                std::ostringstream path;
                path << "/tmp/Rail_Vrf_" << railVrfPathStr[idx] << "_RailError.csv";
                std::string xlabel = "Rail Voltage (V)";
                std::string ylabel = "Rail Error (V)";
                DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, currentRailPlot[idx], railErrorLowLimPlot[idx], railErrorHighLimPlot[idx], railErrorPlot[idx], path.str());
            }
        }
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------