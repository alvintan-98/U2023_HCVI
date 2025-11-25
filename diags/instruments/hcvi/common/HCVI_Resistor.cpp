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
// Module: HCVI_Resistor.cpp
//
// Purpose: Calibrates all 8 calibration resistors on each segment of the board with the DMM and THCTL.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_Resistor.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "HCVI_CalVrfTestIdRegistry.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "dev/PinGroupFilter.h"
#include "DcvPmu.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_DiagUtil.h"
#include "include/DCVBase.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "vi/support/hcvi/config/hcviCalData.h"

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace std;
using namespace DCVAPI;
using namespace LTXC::PHX_HCVI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_Resistor::Execute(const utl_IPinML& iPins)
{
    std::vector<resStruct> resStructs = {
        // resistor   resIdx    fiVal1     fiVal2     iRange          resName         dmmResolution        dmmMeasRange                dmmMeasVRange
        //---------- -------  ---------  ----------  --------  ---------------------  -------------  -----------------------  ---------------------------
        {     100e3,      0,   10.0e-6,    90.0e-6,   100e-6,   "Resistor_100K_Ohm",            10,  DcvMeter::DCVM_100K_OHM,         DcvMeter::DCVM_10_V },
        {      10e3,      1,  100.0e-6,   900.0e-6,     1e-3,    "Resistor_10K_Ohm",             1,   DcvMeter::DCVM_10K_OHM,         DcvMeter::DCVM_10_V },
        {       1e3,      2,  100.0e-6,   900.0e-6,     1e-3,     "Resistor_1K_Ohm",           0.1,    DcvMeter::DCVM_1K_OHM,          DcvMeter::DCVM_1_V },
        {       100,      3,  100.0e-6,   900.0e-6,     1e-3,    "Resistor_100_Ohm",          0.01,   DcvMeter::DCVM_100_OHM,  DcvMeter::DCVM_100_MILLI_V },
        {        10,      4,    1.0e-3,     9.0e-3,    10e-3,     "Resistor_10_Ohm",          0.01,   DcvMeter::DCVM_100_OHM,  DcvMeter::DCVM_100_MILLI_V },
        {         1,      5,   10.0e-3,    90.0e-3,   100e-3,      "Resistor_1_Ohm",          0.01,   DcvMeter::DCVM_100_OHM,  DcvMeter::DCVM_100_MILLI_V },
    };

    double resCheckStructs[6][3] = {
        // fiVal1     fiVal2   iRange
        // -------  ---------  ------
        {  10.0e-6,  36.6e-6,  100e-6 },
        { 100.0e-6, 366.0e-6,    1e-3 },
        {   1.0e-3,  3.66e-3,   10e-3 },
        {   5.0e-3,  15.0e-3,  100e-3 },
        {  45.0e-3,  75.0e-3,  100e-3 },
        {  45.0e-3,  75.0e-3,  100e-3 },
    };

    bool testPassed(true);
    int dcvMode = 0;
    int verbose(0);
    int nplc(0);
    int dmmAvgs(0);
    bool allResUseDmm(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    if (dcvMode != DCV::checker) {
        DiagSupportLib::GetCharParameter("NPLC", nplc);
        DiagSupportLib::GetCharParameter("DmmAvgs", dmmAvgs);
        DiagSupportLib::GetCharParameter("AllResUseDmm", allResUseDmm);
    }

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // DMM
    if (dcvMode != DCV::checker)
        g_dcv_meter->meter_reset();
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, 2048);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r60V);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);

    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;
        const utl_IPinML thisCageiPinML = ((*cageItr).second); // this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if (thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        g_pmu->init(thcSlotNum);
        if (!g_pmu->is_pmu_calibrated(thcSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;
        PinML resPins;
        utl_IPinML resiPins;
        HCVI_DcvUtil::getOnePinPerSlot(thisCageiPinML, resPins, resiPins);
        for (utl_IPinMLIter pinIter = resiPins.Begin(); !pinIter.End(); ++pinIter) {
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            double measR1K = 0.0;
            double measR100 = 0.0;
            double measR10 = 0.0;
            CalConnect::connectBoardCalBusToBackplane(resiPins, CalConnect::CAL_ALL);
            if (dcvMode != DCV::checker) {
                // Configure DMM in 4W-resistor mode
                g_dcv_meter->ConnectDVMResistance(slot, true);
                // measure R > 100 Ohm with DMM
                for (auto tp : resStructs) {
                    if (HCVI_DcvUtil::CALResistor[tp.resIdx] <= 100)
                        if (!allResUseDmm) // check all resistors with DMM
                            continue;
                    double resExpected(0.0);
                    double resLowLim(0.0);
                    double resHighLim(0.0);
                    DiagSupportLib::GetTaskLimits(tp.resName.c_str(), resExpected, resLowLim, resHighLim, 0.0, 0.0, 0.0);
                    double expectedValue(tp.resistor * resExpected);
                    double loLim(expectedValue * resLowLim);
                    double hiLim(expectedValue * resHighLim);
                    double meterMeasRes(0.0);
                    bool resTestPassed(true);

                    CalConnect::connectBoardCalResistor(resiPins, tp.resistor);
                    double dmmResolution = (nplc == 1) ? tp.dmmResolution : (tp.dmmResolution / 10);
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_FOUR_RES, tp.dmmMeasRange, DcvMeter::DCVM_SLOW_RATE, dmmResolution);
                    meterMeasRes = dmmMeasureAverage(dmmAvgs);
                    if (tp.resistor == 1000)
                        measR1K = meterMeasRes;
                    if (HCVI_DcvUtil::isSim())
                        meterMeasRes = expectedValue;
                    std::stringstream measDlogMsg;
                    measDlogMsg << "Resistor: " << std::setprecision(1) << Cosmos::RealValue(tp.resistor, " Ohm DMM 4-Wire Resistor Measure");
                    int measDlogId = tp.resIdx * 10000;
                    resTestPassed &= GenericDlog::DLog(
                        /* testID   */ measDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ meterMeasRes,
                        /* expected */ expectedValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_OHM,
                        /* comment  */ measDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    if (instr) {
                        HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
                        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                        Core::HWContext::ResourcePusher push(hwc, resiPins.GetFilteredTesterBusResource());
                        if (dcvMode == DCV::calibrate) {
                            if (resTestPassed)
                                calData.resistor.accessElement()[tp.resIdx].setD(meterMeasRes, 0);
                            testPassed &= resTestPassed;
                        }
                    }
                    CalConnect::disconnectBoardCalResistor(resiPins, tp.resistor);
                }
                CalConnect::disconnectBoardCalBusToBackplane(resiPins, CalConnect::CAL_ALL);
                g_dcv_meter->DisconnectDVM(slot);
            } // end if (dcvMode != DCV::checker)

            // test Resistors < 100 using the THCTL FI and DMM MV
            // Configure THCTL in FI-mode
            g_pmu->init(thcSlotNum); //K17
            g_pmu->gate_off(thcSlotNum, 1);
            g_pmu->close_relay_cal_bus(thcSlotNum, 1);
            if (dcvMode != DCV::checker) {
                g_dcv_meter->ConnectDVMVoltage(slot);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", true); // K17
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true); // K41
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true); // K44
            }
            else {
                g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", true); // K17
                CalConnect::connectBoardCalBusToBackplane(resiPins, CalConnect::CAL_LF);
            }
            g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
            CalConnect::connectBoardCalBusToBackplane(resiPins, CalConnect::CAL_HS | CalConnect::CAL_HF | CalConnect::CAL_LS);
            double diffCurrent(0.0);
            for (auto tp : resStructs) {
                if (dcvMode != DCV::checker && HCVI_DcvUtil::CALResistor[tp.resIdx] > 100)
                    continue;
                double resExpected(0.0);
                double resLowLim(0.0);
                double resHighLim(0.0);
                DiagSupportLib::GetTaskLimits(tp.resName.c_str(), resExpected, resLowLim, resHighLim, 0.0, 0.0, 0.0);
                double expectedValue(tp.resistor * resExpected);
                double loLim(expectedValue * resLowLim);
                double hiLim(expectedValue * resHighLim);
                bool resTestPassed(true);
                // RSDM algorithm for resistor cal and vrf
                if (dcvMode != DCV::checker) {
                    // Calculate the Cal transfer values for 1k-->100, 100-->10, 10-->1
                    double compRes(0.0);
                    std::string mvRange = "";
                    if (tp.resistor == 100)
                        compRes = 1000;
                    else if (tp.resistor == 10)
                        compRes = 100;
                    else if (tp.resistor == 1)
                        compRes = 10;
                    DcvMeter::Measure_Range dmmMeasRange = DcvMeter::DCVM_1_V;
                    double measResolution = dmmMeasureResolution(dmmMeasRange, nplc);
                    DcvMeter::Measure_Rate measRate = dmmMeasureRate(dmmMeasRange, nplc);
                    double meterMeasRes1(0.0);
                    double meterMeasRes2(0.0);
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, dmmMeasRange, measRate, measResolution);
                    CalConnect::connectBoardCalResistor(resiPins, compRes);
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, tp.fiVal1, tp.iRange, DcvPmu::ForceCurrent);
                    g_pmu->gate_on(thcSlotNum, 1);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                    meterMeasRes1 = dmmMeasureAverage(dmmAvgs);
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, tp.fiVal2, tp.iRange, DcvPmu::ForceCurrent);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                    meterMeasRes2 = dmmMeasureAverage(dmmAvgs);
                    double measRes(0.0);
                    if (tp.resistor == 100)
                        measRes = measR1K;
                    else if (tp.resistor == 10)
                        measRes = measR100;
                    else if (tp.resistor == 1)
                        measRes = measR10;
                    diffCurrent = (meterMeasRes2 - meterMeasRes1) / measRes;
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
                    g_pmu->gate_off(thcSlotNum, 1);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);  
                    CalConnect::disconnectBoardCalResistor(resiPins, compRes);
                    if (verbose) {
                        std::cout << "compRes: " << compRes << std::endl;
                        std::cout << "meterMeasRes1: " << meterMeasRes1 << ", meterMeasRes2: " << meterMeasRes2 << std::endl;
                        std::cout << "measRes: " << measRes << std::endl;
                        std::cout << "diffCurrent: " << diffCurrent << std::endl;
                    }
                } // end if (dcvMode != DCV::checker)
                CalConnect::connectBoardCalResistor(resiPins, tp.resistor);
                double iForce1 = tp.fiVal1;
                double iForce2 = tp.fiVal2;
                double iRange = tp.iRange;
                if (dcvMode == DCV::checker) {
                    iForce1 = resCheckStructs[tp.resIdx][0];
                    iForce2 = resCheckStructs[tp.resIdx][1];
                    iRange = resCheckStructs[tp.resIdx][2];
                    CalConnect::connectChanHsLsRelays(resiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                    CalConnect::disconnectChanHsLsRelays(resiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                    VI.SetMeasureVRange(resPins, 5.0);
                    VI.SetClampsV(resPins, 5.0, -5.0);
                    VI.ForceI(resPins, 0.0);
                    VI.Gate(resPins, VI_GATE_ON);
                }
                if (dcvMode != DCV::checker) {
                    double measResolution = dmmMeasureResolution(tp.dmmMeasVRange, nplc);
                    DcvMeter::Measure_Rate measRate = dmmMeasureRate(tp.dmmMeasVRange, nplc);
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, tp.dmmMeasVRange, measRate, measResolution);
                }
                double meterMeasRes1(0.0);
                double meterMeasRes2(0.0);
                FloatM1D measureVM1D(resPins.GetNumPins());
                g_pmu->force(thcSlotNum, 1, 6.0, 16.0, iForce1, iRange, DcvPmu::ForceCurrent);
                g_pmu->gate_on(thcSlotNum, 1);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                if (dcvMode != DCV::checker)
                    meterMeasRes1 = dmmMeasureAverage(dmmAvgs);
                else {
                    VI.MeasureVAverage(resPins, measureVM1D, 0.0);
                    meterMeasRes1 = measureVM1D[SITE_1][0];
                }
                g_pmu->force(thcSlotNum, 1, 6.0, 16.0, iForce2, iRange, DcvPmu::ForceCurrent);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                if (dcvMode != DCV::checker)
                    meterMeasRes2 = dmmMeasureAverage(dmmAvgs);
                else {
                    VI.MeasureVAverage(resPins, measureVM1D, 0.0);
                    meterMeasRes2 = measureVM1D[SITE_1][0];
                }
                double resVal(0.0);
                if (dcvMode == DCV::calibrate) {
                    resVal = (meterMeasRes2 - meterMeasRes1) / diffCurrent;
                    if (tp.resistor == 100)
                        measR100 = resVal;
                    else if (tp.resistor == 10)
                        measR10 = resVal;
                }
                else
                    resVal = (meterMeasRes2 - meterMeasRes1) / (iForce2 - iForce1);
                if (verbose) {
                    std::cout << "iForce1: " << iForce1 << std::endl;
                    std::cout << "iForce2: " << iForce2 << std::endl;
                    std::cout << "iRange: " << iRange << std::endl;
                    std::cout << "meterMeasRes1: " << meterMeasRes1 << std::endl;
                    std::cout << "meterMeasRes2: " << meterMeasRes2 << std::endl;
                }
                if (HCVI_DcvUtil::isSim())
                    resVal = expectedValue;
                std::stringstream measDlogMsg;
                if (dcvMode != DCV::checker)
                    measDlogMsg << "Resistor: " << std::setprecision(1) << Cosmos::RealValue(tp.resistor, " Ohm THCTL/DMM 4-Wire Measurement");
                else
                    measDlogMsg << "Resistor: " << std::setprecision(1) << Cosmos::RealValue(tp.resistor, " Ohm THCTL/ADC Measurement");
                int measDlogId = tp.resIdx * 10000;
                resTestPassed &= GenericDlog::DLog(
                    /* testID   */ measDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ resVal,
                    /* expected */ expectedValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_OHM,
                    /* comment  */ measDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                if (instr) {
                    HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
                    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                    Core::HWContext::ResourcePusher push(hwc, resiPins.GetFilteredTesterBusResource());
                    if (dcvMode == DCV::calibrate) {
                        if (resTestPassed)
                            calData.resistor.accessElement()[tp.resIdx].setD(resVal, 0);
                        testPassed &= resTestPassed;
                    }
                }
                // Force 0A/Gate off 
                g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
                g_pmu->gate_off(thcSlotNum, 1);
                if (dcvMode == DCV::checker) {
                    VI.Gate(resPins, VI_GATE_OFF_HIZ);
                    CalConnect::connectChanHsLsRelays(resiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                    CalConnect::disconnectChanHsLsRelays(resiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                }
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                CalConnect::disconnectBoardCalResistor(resiPins, tp.resistor);
            } // end if tp
            if (dcvMode == DCV::checker) {
                VI.ForceV(resPins, 0.0);
                VI.Gate(resPins, VI_GATE_OFF_LOZ);
            }
            if (dcvMode != DCV::checker) {
                g_dcv_meter->ConnectDVMVoltage(slot);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", false); // K17
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false); // K41
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false); // K44
            }
            else {
                g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", false); // K17
            }
            g_pmu->open_relay_cal_bus(thcSlotNum, 1);
            CalConnect::disconnectBoardCalBusToBackplane(resiPins, CalConnect::CAL_ALL);
            if (dcvMode != DCV::checker)
                g_dcv_meter->DisconnectDVM(slot);
        }
        g_pmu->init(thcSlotNum);
        if (dcvMode != DCV::checker)
            g_dcv_meter->meter_reset();
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

double HCVI_Resistor::dmmMeasureAverage(const int average) {
    double sum(0.0);
    double measValue(0.0);
    for (int i = 0; i < average; ++i) {
        g_dcv_meter->make_meter_measurement(measValue);
        sum += measValue;
    }
    return sum / average;
}

DcvMeter::Measure_Rate HCVI_Resistor::dmmMeasureRate(const DcvMeter::Measure_Range dmmMeasRange, const int nplc) {
    DcvMeter::Measure_Rate measRate = DcvMeter::DCVM_SLOW_RATE;
    if (dmmMeasRange == DcvMeter::DCVM_100_MILLI_V) {
        if (nplc == 1)
            measRate = DcvMeter::DCVM_SLOW_RATE;
        else if (nplc == 10)
            measRate = DcvMeter::DCVM_SLOW_RATE;
    }
    else if (dmmMeasRange == DcvMeter::DCVM_1_V) {
        if (nplc == 1)
            measRate = DcvMeter::DCVM_SLOW_RATE;
        else if (nplc == 10)
            measRate = DcvMeter::DCVM_NULL_RATE;
    }
    return measRate;
}

double HCVI_Resistor::dmmMeasureResolution(const DcvMeter::Measure_Range dmmMeasRange, const int nplc) {
    double measResolution(0.0);
    if (dmmMeasRange == DcvMeter::DCVM_100_MILLI_V) {
        if (nplc == 1)
            measResolution = 1e-5;
        else if (nplc == 10)
            measResolution = 1e-6;
    }
    else if (dmmMeasRange == DcvMeter::DCVM_1_V) {
        if (nplc == 1)
            measResolution = 1e-4;
        else if (nplc == 10)
            measResolution = 1e-6;
    }
    return measResolution;
}

//-----------------------------------------------------------------------------