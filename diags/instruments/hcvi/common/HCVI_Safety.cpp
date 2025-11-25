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
// Module: HCVI_Safety.cpp
//
// Purpose: Check LB Present, Cable, and PS Fan errors
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_Safety.h"
#include "HCVI_SafetyManager.h"         // for SafetyManager
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "cosmlib/numeric/EngValue.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "support_lib/phx_system/loadboardPresent.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "iomanip"
#include <cmath>
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace UTL;

void HCVI_Safety::TaskSetup(const utl_IPinML& iPins)
{
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
}
// ---------------------------------------------------------------------------
bool HCVI_Safety::railTest(const utl_IPinML& iPins)
{
    // Set Rails to 0V/60V, FV 0V @ 10V Range, MV
    // Set Rails to -60V/0V, FV 0V @ 10V Range, MV
    // TODO: Measure Rails directly
    UTL::PinML viAPins;
    viAPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    double vForce(0.0);
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    FloatM simM = (float)expectedValue;
    VI.Initialize(viAPins);

    // Same settings as FPVI Amplifier Short Test
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 60, 0);
#else
    VI.SetRailsV(viAPins, 60, 0);
#endif
        VI.Force(viAPins, VI_FORCE_V, vForce, HCVI_DcvUtil::r10V, HCVI_DcvUtil::r5mA, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA, UTL_VOID);
    VI.SetMeasureSamples(viAPins, 2048);
    VI.Gate(viAPins, VI_GATE_ON);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureVAverage(viAPins, resultM1D, simM);

    expectedValue = vForce;
    simM = (float)expectedValue;
    double loLim = expectedValue - (HCVI_DcvUtil::r10V * mvTolerance);
    double hiLim = expectedValue + (HCVI_DcvUtil::r10V * mvTolerance);
    std::stringstream dlogMsg;
    dlogMsg << "Rail Test: Rails @ 60V ForceV:" << vForce << "V / ADC MV";

    bool testPassed = HCVI_DcvUtil::DLog(
        /* testID    */ 1000,
        /* utl_IPinML*/ iPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 0, -60);
#else
    VI.SetRailsV(viAPins, 0, -60);
#endif
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureVAverage(viAPins, resultM1D, simM);

    dlogMsg.str("");
    dlogMsg << "Rail Test: Rails @ -60V ForceV:" << vForce << "V / ADC MV";

    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ 1001,
        /* utl_IPinML*/ iPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);

    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, 2.5, -2.5); // Set Rails to -2.5V/2.5V
#endif
    VI.EnableAutomaticRails(viAPins);

    return testPassed;
}
// ---------------------------------------------------------------------------
bool HCVI_Safety::fvmvTest(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    viAPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    bool testPassed(true);
    double maxV = HCVI_DcvUtil::r10V; // 10V Range
    int numTestPoints = 3;

#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, 25, -25); // Balance Rails
#endif
    for (int i(0); i < numTestPoints; ++i) {
        double vForce = (i - 1) * maxV / (numTestPoints - 1); // -10V, 0V, +10V
        expectedValue = vForce;
        FloatM simM = (float)expectedValue;

        VI.ForceV(viAPins, vForce, HCVI_DcvUtil::r10V);
        VI.SetClampsI(viAPins, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
        VI.SetMeasureSamples(viAPins, 2048);
        VI.Gate(viAPins, VI_GATE_ON);
        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
        VI.MeasureVAverage(viAPins, resultM1D, simM);

        std::stringstream dlogMsg;
        dlogMsg << "FVMV Test: ForceV:" << vForce << "V / ADC MV";

        testPassed &= HCVI_DcvUtil::DLog(
            /* testID    */ 2000 + i,
            /* utl_IPinML*/ iPins,
            /* FloatS1D  */ resultM1D[SITE_1],
            /* expected  */ expectedValue,
            /* loLim     */ expectedValue - (HCVI_DcvUtil::r10V * mvTolerance),
            /* hiLim     */ expectedValue + (HCVI_DcvUtil::r10V * mvTolerance),
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ dlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
    }
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, 2.5, -2.5); // Set Rails to -2.5V/2.5V
#endif
    VI.EnableAutomaticRails(viAPins);

    return testPassed;
}
// ---------------------------------------------------------------------------
bool HCVI_Safety::vClampTest(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    viAPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    bool testPassed(true);
    double maxV = HCVI_DcvUtil::r10V; // 10V Range

#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, 25, -25); // Balance Rails
#endif
    VI.SetClampsV(viAPins, maxV, -maxV);
    VI.SetBandwidth(viAPins, 40000);
    for (int i(0); i < 2; ++i)
    {
        double iForce = (i == 0) ? 1e-3 : -1e-3; // 1mA, -1mA
        expectedValue = (i == 0) ? maxV : -maxV; // 10V, -10V
        expectedValue = (iForce < 0) ? HCVI_DcvUtil::getAdjustedClampVmin(expectedValue) : HCVI_DcvUtil::getAdjustedClampVmax(expectedValue);
        FloatM simM = (float)expectedValue;

        VI.ForceI(viAPins, iForce, HCVI_DcvUtil::r5mA);
        VI.SetMeasureSamples(viAPins, 2048);
        VI.Gate(viAPins, VI_GATE_ON);
        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay*3); // 9ms delay, allow to float up to vclamps
        VI.MeasureVAverage(viAPins, resultM1D, simM);
        std::stringstream dlogMsg;
        dlogMsg << "VClamp Test: ForceI:" << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " / ADC MV";
        testPassed &= HCVI_DcvUtil::DLog(
            /* testID    */ 3000 + i,
            /* utl_IPinML*/ iPins,
            /* FloatS1D  */ resultM1D[SITE_1],
            /* expected  */ expectedValue,
            /* loLim     */ expectedValue - (HCVI_DcvUtil::r10V * mvTolerance),
            /* hiLim     */ expectedValue + (HCVI_DcvUtil::r10V * mvTolerance),
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ dlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
    }
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay * 3); // 9ms delay, get out of clamped state
    return testPassed;
}
// ---------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus HCVI_Safety::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;
    bool testPassed(true);
    SafetyManager::setSafetyFlagStatic(true);
    bool runLbCableFanTests = true;
    DiagSupportLib::GetCharParameter("RunLbCableFanTests", runLbCableFanTests);
    bool runRailTest = true;
    DiagSupportLib::GetCharParameter("RunRailTest", runRailTest);
    bool runFvMvTest = true;
    DiagSupportLib::GetCharParameter("RunFvMvTest", runFvMvTest);
    bool runVclampsTest = true;
    DiagSupportLib::GetCharParameter("RunVclampsTest", runVclampsTest);
    bool ignoreErrors = false;
    DiagSupportLib::GetCharParameter("IgnoreErrors", ignoreErrors);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::sduPowerSupplies(true); // Power on the SDU power supplies for the FPVI power box
#endif

    if (ignoreErrors)
    {
        for (Core::SegmentRsrcIter segItr(viAiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        {
            reg.setResource(*segItr);
            reg.write(BRD_CSR, BRD_CSR_IE_WE | BRD_CSR_IE);
        }
        std::cout << "Warning::Ignoring LB/Cable/Fan Errors." << std::endl;
    }

    if (runLbCableFanTests) {
        int regLbPresentExp(1); // LB_PRESENT: 1 – on, 0 – off
        int regLbPresentErrExp(0);
        int regCableExp(1); // CABLE_CHECK1/2: 1 – cable present, 0 – cable not present
        int regCableErrExp(0);
        int regPsFanExp(0); // PS_IRQ_CHECK: 0 – No power supply error conditions, 1 – power supply error
        int regPsFanErrExp(0);

        for (Core::SegmentRsrcIter sItr(viAiPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            int slot = sItr.getSlotId();
            int chan = rsrcItem2RelativeChannel((*sItr).getFirstResourceItem()) + 1;
            reg.setResource(sItr.getFirstResourceItem());
            int regReadVal = reg.read(BRD_CSR);

            // LB Present and LB Present Err
            int lbPresentState = (regReadVal & BRD_CSR_LB_PRESENT) >> BRD_CSR_LB_PRESENT_OFFSET;
            int lbPresentErrState = (regReadVal & BRD_CSR_LB_PRESENT_ERR) >> BRD_CSR_LB_PRESENT_ERR_OFFSET;
            std::stringstream dlogMsg;
            dlogMsg << "LB Present Signal";
            if (HCVI_DcvUtil::isSim())
                lbPresentState = regLbPresentExp;
            int testId(100);
            testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ lbPresentState,
                    /* expected */ regLbPresentExp,
                    /* loLim    */ regLbPresentExp,
                    /* hiLim    */ regLbPresentExp,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ dlogMsg.str().c_str());
            
            dlogMsg.str("");
            dlogMsg << "LB Present Error State";
            if (HCVI_DcvUtil::isSim())
                lbPresentErrState = regLbPresentErrExp;
            testPassed &= GenericDlog::DLog(
                    /* testID   */ testId + 10,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ lbPresentErrState,
                    /* expected */ regLbPresentErrExp,
                    /* loLim    */ regLbPresentErrExp,
                    /* hiLim    */ regLbPresentErrExp,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ dlogMsg.str().c_str());
            
            // PS FAN Present and PS FAN Err
            int psFanState = (regReadVal & BRD_CSR_PS_IRQ_CHECK) >> BRD_CSR_PS_IRQ_CHECK_OFFSET;
            int psFanErrState = (regReadVal & BRD_CSR_PS_IRQ_ERR) >> BRD_CSR_PS_IRQ_ERR_OFFSET;
            dlogMsg.str("");
            dlogMsg << "PS_IRQ Check";
            if (HCVI_DcvUtil::isSim())
                psFanState = regPsFanExp;
            if (psFanState == 1)
                dlogMsg << " / Error: Lost Fan Power or Over Temp";
            testPassed &= GenericDlog::DLog(
                    /* testID   */ testId + 20,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ psFanState,
                    /* expected */ regPsFanExp,
                    /* loLim    */ regPsFanExp,
                    /* hiLim    */ regPsFanExp,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ dlogMsg.str().c_str());

            dlogMsg.str("");
            dlogMsg << "PS_IRQ Error State";
            if (HCVI_DcvUtil::isSim())
                psFanErrState = regPsFanErrExp;
            testPassed &= GenericDlog::DLog(
                    /* testID   */ testId + 30,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ psFanErrState,
                    /* expected */ regPsFanErrExp,
                    /* loLim    */ regPsFanErrExp,
                    /* hiLim    */ regPsFanErrExp,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ dlogMsg.str().c_str());
            
            for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
                int chan = rsrcItem2RelativeChannel(rItr.getResourceItem()) + 1;
                
                // CABLE Check and CABLE Err
                int cableState = (regReadVal & BRD_CSR_CABLE_CHECK1) >> BRD_CSR_CABLE_CHECK1_OFFSET;
                int cableErrState = (regReadVal & BRD_CSR_CABLE_ERR1) >> BRD_CSR_CABLE_ERR1_OFFSET;
                if (chan % 2 == 0) { // Check CABLE_CHECK2 for chans 2 and 4
                    //std::cout << "Using Cable Check2/Err2 for Channel " << chan << std::endl;
                    cableState = (regReadVal & BRD_CSR_CABLE_CHECK2) >> BRD_CSR_CABLE_CHECK2_OFFSET;
                    cableErrState = (regReadVal & BRD_CSR_CABLE_ERR2) >> BRD_CSR_CABLE_ERR2_OFFSET;
                }
                dlogMsg.str("");
                dlogMsg << "Cable Check";
                if (HCVI_DcvUtil::isSim())
                    cableState = regCableExp;
                if (cableState != 1)
                    dlogMsg << " / Error: Cable Not Present";
                testPassed &= GenericDlog::DLog(
                        /* testID   */ testId + 40,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ cableState,
                        /* expected */ regCableExp,
                        /* loLim    */ regCableExp,
                        /* hiLim    */ regCableExp,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */ dlogMsg.str().c_str());

                dlogMsg.str("");
                dlogMsg << "Cable Error State";
                if (HCVI_DcvUtil::isSim())
                    cableErrState = regCableErrExp;
                testPassed &= GenericDlog::DLog(
                        /* testID   */ testId + 50,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ cableErrState,
                        /* expected */ regCableErrExp,
                        /* loLim    */ regCableErrExp,
                        /* hiLim    */ regCableErrExp,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */ dlogMsg.str().c_str());
            } // rsrc iter
        } // slot iter
    } // runLbCableFanTests

    if (runRailTest) testPassed &= railTest(viAiPins);
    if (runFvMvTest) testPassed &= fvmvTest(viAiPins);
    if (runVclampsTest) testPassed &= vClampTest(viAiPins);

    if (testPassed == false)
        SafetyManager::setSafetyFlagStatic(false);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
