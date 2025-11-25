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
// Module: HCVI_CurrentMonitor.cpp
//
// Purpose: Checks the basic functionality of current monitors of each channel.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_CurrentMonitor.h"
#include "../common/HCVI_DiagUtil.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                          // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"
#include "include/DCVBase.h"
#include "UDSDiagSupport.h"                       // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <math.h>


using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_CurrentMonitor::Execute(const utl_IPinML& iPins)
{
    std::vector<iMonitorStruct> iMonitorStructs = {
        // iRangeIdx   wDataRise   wDataFall    startI     stopI     iMonitor   iMonitorBit  posNegFlag
        //----------  ----------  ----------  ---------  ---------  ----------  ------------  ----------
        {         0,     0x0027,     0x0007,  0.080e-3,  0.450e-3,  0.2494e-3,            1,           0 }, // I1_Monitor Positive
        {         2,     0x00e3,     0x0027,  0.500e-3,  0.975e-3,  0.7490e-3,            2,           0 }, // I2_Monitor Positive
        {         4,     0x00e7,     0x0067,  1.100e-3,  1.800e-3,  1.5005e-3,            3,           0 }, // I3_Monitor Positive
        {         6,     0x00ef,     0x00e7,  2.100e-3,  2.800e-3,  2.4960e-3,            4,           0 }, // I4_Monitor Positive
        {         8,     0x00ef,     0x00f7,  2.600e-3,  3.400e-3,  3.0074e-3,            5,           0 }, // I4_Monitor Positive
        {         0,     0x0027,     0x0007, -0.080e-3, -0.450e-3, -0.2494e-3,            1,           1 }, // I1_Monitor Negative
        {         2,     0x0067,     0x0027, -0.500e-3, -0.975e-3, -0.7490e-3,            2,           1 }, // I2_Monitor Negative
        {         4,     0x00e7,     0x0067, -1.100e-3, -1.800e-3, -1.5005e-3,            3,           1 }, // I3_Monitor Negative
        {         6,     0x00f7,     0x00e7, -2.100e-3, -2.800e-3, -2.4960e-3,            4,           1 }, // I4_Monitor Negative
        {         8,     0x01f7,     0x00f7, -2.600e-3, -3.400e-3, -3.0074e-3,            5,           1 }, // I4_Monitor Negative
    };
    string posNegStr[2] = { "Positive", "Negative" };

    bool testPassed(true);
    int dcvMode = 0;
    bool verbose(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, 2048);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    double overhead(HCVI_DcvUtil::railOverhead);
    double railV = 28.0 - overhead;
    double iMonitorLim1 = 0.90;
    double iMonitorLim2 = 1.10;
    double hysLim1 = 50.0e-6;
    double hysLim2 = 150.0e-6;

    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;
        const utl_IPinML thisCageiPinML = ((*cageItr).second); // this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if (thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  true); // K23
        for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
            utl_IPinML thisSlotiPinML = ((*slotItr).second); // contains all the pins for this slot
            CalConnect::connectBoardCalBusToBackplane(thisSlotiPinML, CalConnect::CAL_HF | CalConnect::CAL_LF);
            for (utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
                reg.setResource(testiPin.GetFilteredTesterBusResource());
                reg.write(CH_CSR2, CH_CSR2_DRIVE_L_WE | CH_CSR2_DRIVE_L);
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::GND_COMM);
                CalConnect::connectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r50mA);
                VI.SetClampsI(testPin, 0.01, -0.01);
                VI.SetClampsV(testPin, railV, -railV);
                VI.SetMeasureVRange(testPin, HCVI_DcvUtil::r25V);
                VI.SetRailsV(testPin, railV, -railV); // (19, -19)
                double railModPos(0.0);
                FloatM measV(0.0);
                FloatM measI(0.0);
                for (int posNegRail = 0; posNegRail < 2; posNegRail++) {
                    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (2 << CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET)); // measure rail voltage
                    if (posNegRail == 0)
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                    else
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                    VI.MeasureVAverage(testPin, measV, 0.0);
                    measV = HCVI_DcvUtil::railConvertFactor * measV;
                    double railError = (posNegRail == 0) ? (railV + overhead - measV[SITE_1]) : (-railV - overhead - measV[SITE_1]);
                    int counter(0);
                    double railMod = (posNegRail == 0) ? railV : -railV;
                    // Adjust the Rail to be closer to the Rail programmed value
                    while ((counter < 30) && (fabs(railError) > 0.1)) {
                        if (railError > 0.1)
                            railMod += 0.1;
                        else if (railError < -0.1)
                            railMod -= 0.1;
                        if (posNegRail == 0)
                            VI.SetRailsV(testPin, railMod, -railV);
                        else
                            VI.SetRailsV(testPin, railModPos, railMod);
                        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                        VI.MeasureVAverage(testPin, measV, 0.0);
                        if (posNegRail == 0) {
                            railError = railV + overhead - measV[SITE_1];
                            railModPos = railMod;
                        }
                        else
                            railError = -railV - overhead - measV[SITE_1];
                        counter++;
                        if (verbose)
                            std::cout << "Rail Error: " << railError << ", Counter: " << counter << std::endl;
                    }
                }
                reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (1 << CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET)); // measure current
                VI.ForceI(testPin, 0.0, HCVI_DcvUtil::r5mA);
                VI.Gate(testPin, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                VI.MeasureIAverage(testPin, measI, 0.0);
                std::stringstream dlogMsg;
                dlogMsg << "Imonitor Current offset";
                int testId(10);
                double expectValue = 0;
                double loLim = -HCVI_DcvUtil::r5mA * 0.03;
                double hiLim = HCVI_DcvUtil::r5mA * 0.03;
                if (HCVI_DcvUtil::isSim())
                    measI[SITE_1] = expectValue;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measI[SITE_1],
                    /* expected */ expectValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ dlogMsg.str().c_str());
                VI.Gate(testPin, VI_GATE_OFF_HIZ);
                // Test Positive/Negative Current
                for (auto tp : iMonitorStructs) {
                    VI.SetClampsI(testPin, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
                    VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r5mA);
                    double stepSize = (HCVI_DcvUtil::isSim()) ? 1 : (HCVI_DcvUtil::r5mA / 10000.0);
                    // Test Positive/Negative current Rising Edge Hysteresis
                    double targetI = (tp.posNegFlag == 0) ? tp.iMonitor + (hysLim2 - hysLim1) : tp.iMonitor - (hysLim2 - hysLim1);
                    loLim = (tp.posNegFlag == 0) ? (tp.iMonitor * iMonitorLim1 + hysLim1) : (tp.iMonitor * iMonitorLim2 - hysLim2);
                    hiLim = (tp.posNegFlag == 0) ? (tp.iMonitor * iMonitorLim2 + hysLim2) : (tp.iMonitor * iMonitorLim1 - hysLim1);
                    unsigned rData(0);
                    VI.Gate(testPin, VI_GATE_ON);
                    if (tp.posNegFlag == 0) {
                        for (double iForce = tp.startI; iForce <= tp.stopI; iForce += stepSize) {
                            VI.ForceI(testPin, iForce, HCVI_DcvUtil::r5mA);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            if (rData == tp.wDataRise)
                                break;
                        }
                    }
                    else {
                        for (double iForce = tp.startI; iForce >= tp.stopI; iForce -= stepSize) {
                            VI.ForceI(testPin, iForce, HCVI_DcvUtil::r5mA);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            if (rData == tp.wDataRise)
                                break;
                        }
                    }
                    VI.MeasureIAverage(testPin, measI, 0.0);
                    dlogMsg.str("");
                    dlogMsg << "Threshold / I" << tp.iMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Up Hysteresis";
                    testId = tp.posNegFlag * 1000 + tp.iRangeIdx * 100;
                    expectValue = targetI;
                    if (HCVI_DcvUtil::isSim())
                        measI[SITE_1] = expectValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measI[SITE_1],
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dlogMsg.str().c_str());
                    dlogMsg.str("");
                    dlogMsg << "I_MON State / I" << tp.iMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Up Hysteresis";
                    testId += 1;
                    unsigned regExp(tp.wDataRise);
                    if (HCVI_DcvUtil::isSim())
                        rData = regExp;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ rData,
                        /* expected */ regExp,
                        /* loLim    */ regExp,
                        /* hiLim    */ regExp,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */ dlogMsg.str().c_str());

                    // Test Positive/Negative current Falling Edge Hysteresis
                    targetI = (tp.posNegFlag == 0) ? (tp.iMonitor - (hysLim2 - hysLim1)) : (tp.iMonitor + (hysLim2 - hysLim1));
                    loLim = (tp.posNegFlag == 0) ? (tp.iMonitor * iMonitorLim1 - hysLim2) : (tp.iMonitor * iMonitorLim2 + hysLim1);
                    hiLim = (tp.posNegFlag == 0) ? (tp.iMonitor * iMonitorLim2 - hysLim1) : (tp.iMonitor * iMonitorLim1 + hysLim2);
                    if (tp.posNegFlag == 0) {
                        for (double iForce = tp.stopI; iForce >= tp.startI; iForce -= stepSize) {
                            VI.ForceI(testPin, iForce, HCVI_DcvUtil::r5mA);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            if (rData == tp.wDataFall)
                                break;
                        }
                    }
                    else {
                        for (double iForce = tp.stopI; iForce <= tp.startI; iForce += stepSize) {
                            VI.ForceI(testPin, iForce, HCVI_DcvUtil::r5mA);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            if (rData == tp.wDataFall)
                                break;
                        }
                    }
                    VI.MeasureIAverage(testPin, measI, 0.0);
                    dlogMsg.str("");
                    dlogMsg << "Threshold / I" << tp.iMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Down Hysteresis";
                    testId += 1;
                    expectValue = targetI;
                    if (HCVI_DcvUtil::isSim())
                        measI[SITE_1] = expectValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measI[SITE_1],
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dlogMsg.str().c_str());
                    dlogMsg.str("");
                    dlogMsg << "I_MON State / I" << tp.iMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Down Hysteresis";
                    testId += 1;
                    regExp = tp.wDataFall;
                    if (HCVI_DcvUtil::isSim())
                        rData = regExp;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ rData,
                        /* expected */ regExp,
                        /* loLim    */ regExp,
                        /* hiLim    */ regExp,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */ dlogMsg.str().c_str());
                    VI.ForceI(testPin, 0.0, HCVI_DcvUtil::r5mA);
                    VI.Gate(testPin, VI_GATE_OFF_HIZ);
                }
                VI.SetRailsV(testPin, 2.5, -2.5);
                CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::GND_COMM);
            }
            CalConnect::disconnectBoardCalBusToBackplane(thisSlotiPinML, CalConnect::CAL_HF | CalConnect::CAL_LF);
        }
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false); // K23
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------