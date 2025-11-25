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
// Module: HCVI_VoltageMonitor.cpp
//
// Purpose: Checks the basic functionality of voltage monitors of each channel.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_VoltageMonitor.h"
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

LTXC::DCVAPI::DiagStatus HCVI_VoltageMonitor::Execute(const utl_IPinML& iPins)
{
    // V1_Monitor is not tested in FPVI. It may be that the voltage cannot reach the comparison voltage.
    // The comparison voltage is around 10.1V.
    // TODO: Need to confirm when doing integration.
    std::vector<vMonitorStruct> vMonitorStructs = {
        // vRangeIdx   wDataRise   wDataFall  posRailV  negRailV   vMonitorBit  posNegFlag
        //----------  ----------  ----------  --------  --------  ------------  ----------
        //{         0,     0x00e1,     0x00e0,      1.0,     -1.0,            1,           0 }, // V1_Monitor Positive
        {         2,     0x00e3,     0x00e1,      2.0,     -2.0,            2,           0 }, // V2_Monitor Positive
        {         4,     0x00e7,     0x00e3,     30.0,      0.0,            3,           0 }, // V3_Monitor Positive
        {         6,     0x00ef,     0x00e7,     30.0,      0.0,            4,           0 }, // V4_Monitor Positive
        //{         0,     0x00e1,     0x00e0,      1.0,     -1.0,            1,           1 }, // V1_Monitor Negative
        {         2,     0x00e3,     0x00e1,      2.0,     -2.0,            2,           1 }, // V2_Monitor Negative
        {         4,     0x00e7,     0x00e3,      0.0,    -30.0,            3,           1 }, // V3_Monitor Negative
        {         6,     0x00ef,     0x00e7,      0.0,    -30.0,            4,           1 }, // V4_Monitor Negative
    };
    
    // Regardless of rail mode in this VMonitor, the overhead is 9V, so set the overhead to a fixed 9V. voltageShift = 9
    // VI_RAILS_BALANCED -> (10, -10)
    // VI_RAILS_POSITIVE -> (30, 0.0)
    // VI_RAILS_BALANCED -> (maxRail + voltageShift, -(minRail - voltageShift))
    // VI_RAILS_POSITIVE -> ((maxRail + voltageShift) / 2.0, (maxRail + voltageShift) / 2.0)
    // VI_RAILS_NEGATIVE -> (-(minRail - voltageShift) / 2.0, -(minRail - voltageShift) / 2.0)
    double overhead(HCVI_DcvUtil::railOverhead);
    double railTest[8] = {
        // V1_Monitor is not tested in FPVI. It may be that the voltage cannot reach the comparison voltage.
        // The comparison voltage is around 10.1V.
        // TODO: Need to confirm when doing integration.
        //6.0,  // 15.0V - 9V, V1_Monitor Start, set to bipolar mode -> FPVI setting
        //5.0,  // 14.0V - 9V, V1_Monitor Stop, set to bipolar mode -> FPVI setting
        0.0,  // 9.0V - 9V, V1_Monitor Start, set to bipolar mode
        5.0,  // 14.0V - 9V, V1_Monitor Stop, set to bipolar mode
        4.7,  // 13.7V - 9V, V2_Monitor Start, set to bipolar mode
        11.0, // 20.0V - 9V, V2_Monitor Stop, set to bipolar mode
        10.3, // 19.3V - 9V, V3_Monitor Start, set to unipolar mode
        17.0, // 26.0V - 9V, V3_Monitor Stop, set to unipolar mode
        21.0, // 30.0V - 9V, V4_Monitor Start, set to unipolar mode
        28.5, // 37.5V - 9V, V4_Monitor Stop, set to unipolar mode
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
                VI.SetMeasureIRange(testPin, HCVI_DcvUtil::r500mA);
                VI.SetClampsI(testPin, HCVI_DcvUtil::r500mA, -HCVI_DcvUtil::r500mA);
                for (auto tp : vMonitorStructs) {
                    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (2 << CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET));
                    double railV = (tp.posNegFlag == 0) ? railTest[tp.vRangeIdx] : -railTest[tp.vRangeIdx];
                    double vMonitorHigLim = (tp.posNegFlag == 0) ? (railTest[tp.vRangeIdx + 1] + overhead) : -(railTest[tp.vRangeIdx] + overhead);
                    double vMonitorLowLim = (tp.posNegFlag == 0) ? (railTest[tp.vRangeIdx] + overhead) : -(railTest[tp.vRangeIdx + 1] + overhead);
                    int maxAttemps = (vMonitorHigLim - vMonitorLowLim) * 15;
                    if (verbose) {
                        std::cout << "vMonitorHigLim: " << vMonitorHigLim << std::endl;
                        std::cout << "vMonitorLowLim: " << vMonitorLowLim << std::endl;
                        std::cout << "maxAttemps: " << maxAttemps << std::endl;
                    }
                    VI.SetMeasureVRange(testPin, HCVI_DcvUtil::r60V);
                    VI.SetRailsV(testPin, tp.posRailV, tp.negRailV);
                    
                    if (tp.posNegFlag == 0) {
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE | CH_MMODE_MEAS_RAIL);
                        VI.SetClampsV(testPin, 2.0, 0.0);
                        VI.SetRailsV(testPin, railV, 0.0);
                        VI.ForceI(testPin, 202.2e-3, HCVI_DcvUtil::r500mA);
                    }
                    else {
                        reg.write(CH_MMODE, CH_MMODE_MEAS_RAIL_WE);
                        VI.SetClampsV(testPin, 0.0, -2.0);
                        VI.SetRailsV(testPin, 0.0, railV);
                        VI.ForceI(testPin, -202.2e-3, HCVI_DcvUtil::r500mA);
                    }
                    VI.Gate(testPin, VI_GATE_ON);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                    FloatM measV(0.0);
                    VI.MeasureVAverage(testPin, measV, 0.0);
                    measV = HCVI_DcvUtil::railConvertFactor * measV;
                    double railError = (tp.posNegFlag == 0) ? (railV + overhead - measV[SITE_1]) : (railV - overhead - measV[SITE_1]);
                    int counter(0);
                    double railMod(railV);
                    // Adjust the Rail to be closer to the Rail programmed value
                    while ((counter < 30) && (fabs(railError) > 0.1)) {
                        if (railError > 0.1)
                            railMod += 0.1;
                        else if (railError < -0.1)
                            railMod -= 0.1;
                        if (tp.posNegFlag == 0)
                            VI.SetRailsV(testPin, railMod, 0.0);
                        else
                            VI.SetRailsV(testPin, 0.0, railMod);
                        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                        VI.MeasureVAverage(testPin, measV, 0.0);
                        if (tp.posNegFlag == 0)
                            railError = railV + overhead - measV[SITE_1];
                        else
                            railError = railV - overhead - measV[SITE_1];
                        counter++;
                        if (verbose)
                            std::cout << "Rail Error: " << railError << ", Counter: " << counter << std::endl;
                    }
                    // Test Rising Edge Hysteresis
                    unsigned rData(0);
                    counter = 0;
                    if (verbose) {
                        std::cout << "measV: " << measV[SITE_1] << ", railTest + overhead: " << (railTest[tp.vRangeIdx] + overhead) << std::endl;
                        std::cout << "rData: " << rData << ", wData: " << tp.wDataFall << std::endl;
                        std::cout << "counter: " << counter << ", maxAttemps: " << maxAttemps << std::endl;
                    }
                    if (tp.posNegFlag == 0) {
                        while ((measV[SITE_1] <= railTest[tp.vRangeIdx + 1] + overhead) && (rData != tp.wDataRise) && counter < maxAttemps) {
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            VI.SetRailsV(testPin, railMod, 0.0);
                            VI.MeasureVAverage(testPin, measV, 0.0);
                            railMod += 0.1;
                            counter++;
                            if (verbose)
                                std::cout << "Rail Mod: " << railMod << ", Counter: " << counter << std::endl;
                        }
                    }
                    else {
                       while ((measV[SITE_1] >= -railTest[tp.vRangeIdx + 1] - overhead) && (rData != tp.wDataRise) && counter < maxAttemps) {
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            VI.SetRailsV(testPin, 0.0, railMod);
                            VI.MeasureVAverage(testPin, measV, 0.0);
                            railMod -= 0.1;
                            counter++;
                            if (verbose)
                                std::cout << "Rail Mod: " << railMod << ", Counter: " << counter << std::endl;
                        } 
                    }
                    std::stringstream dlogMsg;
                    dlogMsg << "Threshold / V" << tp.vMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Up Hysteresis";
                    int testId(tp.posNegFlag * 1000 + tp.vRangeIdx * 100);
                    double expectValue = (tp.posNegFlag == 0) ? railMod + overhead : railMod - overhead;
                    if (HCVI_DcvUtil::isSim()) {
                        expectValue = (vMonitorLowLim + vMonitorHigLim) / 2;
                        measV[SITE_1] = expectValue;
                    }
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measV[SITE_1],
                        /* expected */ expectValue,
                        /* loLim    */ vMonitorLowLim,
                        /* hiLim    */ vMonitorHigLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dlogMsg.str().c_str());

                    dlogMsg.str("");
                    dlogMsg << "V_MON State / V" << tp.vMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity UP Hysteresis";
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
                    // Test Falling Edge Hysteresis
                    if (tp.posNegFlag == 0) {
                        railMod += 0.1;
                        VI.SetRailsV(testPin, railMod, 0.0);
                    }
                    else {
                        railMod -= 0.1;
                        VI.SetRailsV(testPin, 0.0, railMod);
                    }
                    VI.MeasureVAverage(testPin, measV, 0.0);
                    counter = 0;
                    if (verbose) {
                        std::cout << "measV: " << measV[SITE_1] << ", railTest + overhead: " << (railTest[tp.vRangeIdx] + overhead) << std::endl;
                        std::cout << "rData: " << rData << ", wData: " << tp.wDataFall << std::endl;
                        std::cout << "counter: " << counter << ", maxAttemps: " << maxAttemps << std::endl;
                    }
                    if (tp.posNegFlag == 0) {
                        while ((measV[SITE_1] >= (railTest[tp.vRangeIdx] + overhead)) && (rData != tp.wDataFall) && counter < maxAttemps) {
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            VI.SetRailsV(testPin, railMod, 0.0);
                            VI.MeasureVAverage(testPin, measV, 0.0);
                            railMod -= 0.1;
                            counter++;
                            if (verbose)
                                std::cout << "Rail Mod: " << railMod << ", Counter: " << counter << std::endl;
                        }
                    }
                    else {
                        while ((measV[SITE_1] <= (-railTest[tp.vRangeIdx] - overhead)) && (rData != tp.wDataFall) && counter < maxAttemps) {
                            rData = reg.read(CH_MONITOR) & 0xffff;
                            VI.SetRailsV(testPin, 0.0, railMod);
                            VI.MeasureVAverage(testPin, measV, 0.0);
                            railMod += 0.1;
                            counter++;
                            if (verbose)
                                std::cout << "Rail Mod: " << railMod << ", Counter: " << counter << std::endl;
                        }
                    }
                    dlogMsg.str("");
                    dlogMsg << "Threshold / V" << tp.vMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Down Hysteresis";
                    testId += 1;
                    expectValue = (tp.posNegFlag == 0) ? railMod + overhead : railMod - overhead;
                    if (HCVI_DcvUtil::isSim()) {
                        expectValue = (vMonitorLowLim + vMonitorHigLim) / 2;
                        measV[SITE_1] = expectValue;
                    }
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measV[SITE_1],
                        /* expected */ expectValue,
                        /* loLim    */ vMonitorLowLim,
                        /* hiLim    */ vMonitorHigLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dlogMsg.str().c_str());

                    dlogMsg.str("");
                    dlogMsg << "V_MON State / V" << tp.vMonitorBit << "_Monitor " << posNegStr[tp.posNegFlag] << " polarity Down Hysteresis";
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
                    
                    VI.ForceI(testPin, 0.0);
                    VI.Gate(testPin, VI_GATE_OFF_HIZ);
                }
                VI.SetRailsV(testPin, 12.0, -12.0);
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