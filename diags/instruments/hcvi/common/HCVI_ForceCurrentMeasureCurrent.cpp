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
// Module: HCVI_ForceCurrentMeasureCurrent.cpp
//
// Purpose: Calibrates the force and measure current’s 8 ranges (5uA, 50uA, 500uA, 5mA, 50mA, 500mA, 5A, 30A).
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_ForceCurrentMeasureCurrent.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "cosmlib/numeric/EngValue.h"
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "include/DCVBase.h"
#include "libdiags/DcvUtils/PlotUtils.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCV;
using namespace std;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_ForceCurrentMeasureCurrent::Execute(const utl_IPinML& iPins)
{
    std::vector<fimiStruct> fimiStructs = {
        // resistor   iRangeIdx vRangeIdx
        //---------- ---------- ---------
        {     100e3,         0,        0},
        {      10e3,         1,        0},
        {       1e3,         2,        0},
        {       100,         3,        0},
        {        10,         4,        0},
        {         1,         5,        0},
        {       0.1,         6,        0},
        {    0.0167,         7,        0},
    };

    double const calPoints[8][2] = {
        { 4.5e-6, -4.5e-6 },
        {  45e-6,  -45e-6 },
        { 450e-6, -450e-6 },
        { 4.5e-3, -4.5e-3 },
        {  45e-3,  -45e-3 },
        { 450e-3, -450e-3 },
        {    4.5,    -4.5 },
        {   15.0,   -15.0 },
    };

    bool testPassed(true);
    int dcvMode(0);
    double selectRange(0.0);
    int samples(0);
    double selectBWRange(5000);
    bool skip30ARange(false);
    int verbose(0);
    bool useStartMeasure(false);
    bool dumpData(false);
    bool plotData(false);
    int numTestPoints(0);
    bool plotBowTie(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("Skip30ARange", skip30ARange);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);
    DiagSupportLib::GetCharParameter("PlotData", plotData);
    if (dcvMode == DCV::verify) {
        DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
        DiagSupportLib::GetCharParameter("PlotBowTie", plotBowTie);
    }
    bool useGateTrigger(false);
    if (dcvMode == DCV::checker) {
        DiagSupportLib::GetCharParameter("UseGateTrigger", useGateTrigger);
    }

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot = slotItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, *slotItr);
                calData.adc.mi.writeDefaultsToHw(hwc);
                calData.useDefaults = (1 << HCVICalData::HCVI_FI);
            }
        }
    }

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // DMM
    if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
        g_dcv_meter->meter_reset();
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_SLOW_RATE, 1E-4); // NPLC = 1
        // Program DMM input resistance to 10 GOhms
        g_dcv_meter->SetInputResistance(10.0E+09);
    }
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetClampsV(viAPins, HCVI_DcvUtil::r1V, -HCVI_DcvUtil::r1V);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r1V);

#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif

    double gateTime(samples * 500e-9);
    double dummyVar(0.0);
    double mvTol(0.0);
    double miTol(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
    // For Plots
    int numOfPins = viAPins.GetNumPins();
    int maxRanges = PHX_HCVI::MAX_FI_RANGES;
    FloatS3D currentPosPlot(maxRanges, numOfPins, samples);
    FloatS3D currentNegPlot(maxRanges, numOfPins, samples);
    FloatS3D currentZeroPlot(maxRanges, numOfPins, samples);
    FloatS3D currentPlot(numTestPoints * maxRanges, numOfPins, samples);
    FloatS2D currentRangePlot(maxRanges, numTestPoints);

    FloatS3D fiErrorPlot(maxRanges, numOfPins, numTestPoints);
    FloatS3D miErrorPlot(maxRanges, numOfPins, numTestPoints);
    FloatS3D adcPlot(maxRanges, numOfPins, numTestPoints);
    FloatS2D fiErrorLowLimPlot(maxRanges, numTestPoints);
    FloatS2D fiErrorHighLimPlot(maxRanges, numTestPoints);
    FloatS2D miErrorLowLimPlot(maxRanges, numTestPoints);
    FloatS2D miErrorHighLimPlot(maxRanges, numTestPoints);
    FloatS2D adcLowLimPlot(maxRanges, numTestPoints);
    FloatS2D adcHighLimPlot(maxRanges, numTestPoints);
    std::vector<std::string> names;
    int chanNumFlag(0);
    int iRangeFlags[maxRanges] = {0};
    int pinIdx(0);
    int pinCount(0);

    if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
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
            for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
                utl_IPinML thisSlotiPinML = ((*slotItr).second); // contains all the pins for this slot
                PinML thisSlotPinML = UTL_GetPinMFromPgid(thisSlotiPinML.GetPgid());
                int slotFromCage = (*slotItr).first; // first slot for this cage
                if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
                    CalConnect::connectBoardCalBusToBackplane(thisSlotiPinML, CalConnect::CAL_HS | CalConnect::CAL_LS);
                    // Connect DMM in MV mode
                    g_dcv_meter->ConnectDVMVoltage(slotFromCage);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
                }
                chanNumFlag = 0;
                for (auto tp : fimiStructs) {
                    if ((selectRange != 0) && (HCVI_DcvUtil::IRanges[tp.iRangeIdx] != selectRange))
                        continue;
                    if (skip30ARange && HCVI_DcvUtil::IRanges[tp.iRangeIdx] == HCVI_DcvUtil::r30A)
                        continue;
                    if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] == HCVI_DcvUtil::r30A)
                        VI.SetRailsV(thisSlotPinML, HCVI_DcvUtil::r25V, -HCVI_DcvUtil::r25V, VI_RAILS_HIGH_CURRENT);
                    iRangeFlags[tp.iRangeIdx]++;
                    double fiGainSpec(0.0);
                    double fiOffsetSpec(0.0);
                    double miGainSpec(0.0);
                    double miOffsetSpec(0.0);
                    stringstream fiGainLim, fiOffsetLim, miGainLim, miOffsetLim;
                    fiGainLim << ((HCVI_DcvUtil::IRanges[tp.iRangeIdx] < HCVI_DcvUtil::r500mA) ? "FiGainSpec_50mA" : "FiGainSpec_500mA");
                    fiOffsetLim << "FiOffsetSpec_" << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx];
                    miGainLim << ((HCVI_DcvUtil::IRanges[tp.iRangeIdx] < HCVI_DcvUtil::r500mA) ? "MiGainSpec_50mA" : "MiGainSpec_500mA");
                    miOffsetLim << "MiOffsetSpec_" << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx];
                    DiagSupportLib::GetTaskLimits(fiGainLim.str().c_str(), fiGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(fiOffsetLim.str().c_str(), fiOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(miGainLim.str().c_str(), miGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    DiagSupportLib::GetTaskLimits(miOffsetLim.str().c_str(), miOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                    if (verbose) {
                        std::cout << fiGainLim.str() << std::endl;
                        std::cout << fiOffsetLim.str() << std::endl;
                        std::cout << miGainLim.str() << std::endl;
                        std::cout << miOffsetLim.str() << std::endl;
                        std::cout << "fiGainSpec: " << fiGainSpec << std::endl;
                        std::cout << "fiOffsetSpec: " << fiOffsetSpec << std::endl;
                        std::cout << "miGainSpec: " << miGainSpec << std::endl;
                        std::cout << "miOffsetSpec: " << miOffsetSpec << std::endl;
                    }
                    CalConnect::connectBoardGndCalRelay(thisSlotiPinML);
                    CalConnect::connectBoardCalResistor(thisSlotiPinML, tp.resistor);
                    if (dcvMode == DCV::calibrate) {
                        pinIdx = 0;
                        for (utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr) {
                            int slot = (*pinItr).GetBoardSlot();
                            int chan = (*pinItr).GetBoardChannel();
                            PinM srcPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                            utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                            if (chanNumFlag == 0) {
                                std::string chanNum = "Slot " + std::to_string(slot) + " Ch " + std::to_string(chan);
                                names.push_back(chanNum);
                            }
                            CalConnect::disconnectChanHfLfRelays(srciPin, CalConnect::LF_CAL);
                            CalConnect::disconnectChanHsLsRelays(srciPin, CalConnect::GND_COMM);
                            CalConnect::connectChanHsLsRelays(srciPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
                            CalConnect::connectChanHfLfRelays(srciPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                            CalConnect::disconnectChanHsLsRelays(srciPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                            double meterMeasureV1(0.0);
                            double meterMeasureV2(0.0);
                            FloatM measureI1(0.0);
                            FloatM measureI2(0.0);
                            FloatM1D measureSamplesI1(samples);
                            FloatM1D measureSamplesI2(samples);
                            FloatM simM = (float) calPoints[tp.iRangeIdx][0];
                            // Force I = +90% Range
                            VI.ForceI(srcPin, calPoints[tp.iRangeIdx][0], HCVI_DcvUtil::IRanges[tp.iRangeIdx]);
                            if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] < HCVI_DcvUtil::r5A) {
                                VI.Gate(srcPin, VI_GATE_ON);
                                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                                if (useStartMeasure) {
                                    VI.ClearMeasurements(srcPin);
                                    VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::IRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                                }
                                else
                                    VI.MeasureIAverage(srcPin, measureI1, simM);
                            }
                            else
                                HCVI_DcvUtil::measureGateTrigger(srciPin, VI_MEASURE_I, gateTime, samples);
                            g_dcv_meter->make_meter_measurement(meterMeasureV1);
                            if (useStartMeasure || HCVI_DcvUtil::IRanges[tp.iRangeIdx] >= HCVI_DcvUtil::r5A) {
                                VI.Wait(srcPin);
                                VI.ReadMeasureSamples(srcPin, measureSamplesI1, simM);
                                measureI1 = MATH.Average(measureSamplesI1);
                            }
                            if (dumpData) {
                                std::stringstream dataPath;
                                dataPath << "/tmp/miPosData_Range" << HCVI_DcvUtil::IRanges[tp.iRangeIdx] << "_Ch" << chan << ".csv";
                                HCVI_DcvUtil::dumpCapture(measureSamplesI1[SITE_1], dataPath.str().c_str());
                            }
                            if (plotData)
                                currentPosPlot[tp.iRangeIdx][pinCount + pinIdx] = measureSamplesI1[SITE_1];

                            int measDlogId(tp.iRangeIdx * 10000 + 10000);
                            double loLim(0.0);
                            double hiLim(0.0);
                            double expectValue(0.0);
                            std::stringstream measDlogMsg;
                            measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(calPoints[tp.iRangeIdx][0]) << " DMM Measure Voltage "
                                        << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            expectValue = calPoints[tp.iRangeIdx][0] * tp.resistor;
                            loLim = expectValue - ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                            hiLim = expectValue + ((fabs(calPoints[tp.iRangeIdx][0]) * fiGainSpec + fiOffsetSpec) * tp.resistor);

                            if (HCVI_DcvUtil::isSim())
                                meterMeasureV1 = expectValue;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ meterMeasureV1,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            // Measure V, Force current +90%
                            if (verbose) {
                                FloatM measureV1(0.0);
                                VI.MeasureVAverage(srcPin, measureV1, simM);
                                if (HCVI_DcvUtil::isSim())
                                    measureV1[SITE_1] = expectValue;
                                loLim = expectValue - (HCVI_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                                hiLim = expectValue + (HCVI_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);

                                measDlogMsg.str("");
                                measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(calPoints[tp.iRangeIdx][0])
                                            << " ADC Measure Voltage " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                                int verboseDlog = measDlogId + 1;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ verboseDlog,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ measureV1[SITE_1],
                                    /* expected */ expectValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ measDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                            } // verbose
                            expectValue = calPoints[tp.iRangeIdx][0];
                            if (HCVI_DcvUtil::isSim())
                                measureI1[SITE_1] = expectValue;
                            loLim = expectValue - (fabs(expectValue) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec));
                            hiLim = expectValue + (fabs(expectValue) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec));
                            measDlogMsg.str("");
                            measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(calPoints[tp.iRangeIdx][0])
                                        << " ADC Measure Current " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            measDlogId += 10;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureI1[SITE_1],
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ measDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            // Force I = -90% Range
                            simM = (float) calPoints[tp.iRangeIdx][1];
                            VI.ForceI(srcPin, calPoints[tp.iRangeIdx][1], HCVI_DcvUtil::IRanges[tp.iRangeIdx]);
                            if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] < 5.0) {
                                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                                if (useStartMeasure) {
                                    VI.ClearMeasurements(srcPin);
                                    VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::IRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                                }
                                else
                                    VI.MeasureIAverage(srcPin, measureI2, simM);
                            }
                            else
                                HCVI_DcvUtil::measureGateTrigger(srciPin, VI_MEASURE_I, gateTime, samples);
                            g_dcv_meter->make_meter_measurement(meterMeasureV2);
                            if (useStartMeasure || HCVI_DcvUtil::IRanges[tp.iRangeIdx] >= 5.0) {
                                VI.Wait(srcPin);
                                VI.ReadMeasureSamples(srcPin, measureSamplesI2, simM);
                                measureI2 = MATH.Average(measureSamplesI2);
                            }
                            if (dumpData) {
                                std::stringstream dataPath;
                                dataPath << "/tmp/miNegData_Range" << HCVI_DcvUtil::IRanges[tp.iRangeIdx] << "_Ch" << chan << ".csv";
                                HCVI_DcvUtil::dumpCapture(measureSamplesI2[SITE_1], dataPath.str().c_str());
                            }
                            if (plotData)
                                currentNegPlot[tp.iRangeIdx][pinCount + pinIdx] = measureSamplesI2[SITE_1];

                            measDlogMsg.str("");
                            measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(calPoints[tp.iRangeIdx][1]) << " DMM Measure Voltage "
                                        << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            expectValue = calPoints[tp.iRangeIdx][1] * tp.resistor;
                            loLim = expectValue - ((fabs(calPoints[tp.iRangeIdx][1]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                            hiLim = expectValue + ((fabs(calPoints[tp.iRangeIdx][1]) * fiGainSpec + fiOffsetSpec) * tp.resistor);
                            if (HCVI_DcvUtil::isSim())
                                meterMeasureV2 = expectValue;
                            measDlogId += 10;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ meterMeasureV2,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            // Measure V, Force current -90%
                            if (verbose) {
                                FloatM measureV2(0.0);
                                VI.MeasureVAverage(srcPin, measureV2, simM);
                                if (HCVI_DcvUtil::isSim())
                                    measureV2[SITE_1] = expectValue;
                                loLim = expectValue - (HCVI_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                                hiLim = expectValue + (HCVI_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);

                                measDlogMsg.str("");
                                measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(calPoints[tp.iRangeIdx][1])
                                            << " ADC Measure Voltage " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                                int verboseDlog = measDlogId + 1;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ verboseDlog,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ measureV2[SITE_1],
                                    /* expected */ expectValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ measDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                            } // verbose
                            expectValue = calPoints[tp.iRangeIdx][1];
                            if (HCVI_DcvUtil::isSim())
                                measureI2[SITE_1] = expectValue;
                            loLim = expectValue - (fabs(expectValue) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec));
                            hiLim = expectValue + (fabs(expectValue) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec));
                            measDlogMsg.str("");
                            measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(calPoints[tp.iRangeIdx][1])
                                        << " ADC Measure Current " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            measDlogId += 10;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureI2[SITE_1],
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ measDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            bool fiTestPassed = true;
                            bool miTestPassed = true;
                            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotFromCage));
                            HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
                            double realRes = calData.resistor.accessElement()[tp.iRangeIdx].getD(0);
                            if (verbose > 1)
                                std::cout << "Resistor: " << realRes << std::endl;
                            double deltaIDmm = (meterMeasureV1 - meterMeasureV2) / realRes;
                            double deltaIMI = (measureI1[SITE_1] - measureI2[SITE_1]);
                            double miGain = deltaIDmm / deltaIMI;
                            double miOffset = (meterMeasureV1 / realRes) - miGain * measureI1[SITE_1];
                            expectValue = 0.0;
                            loLim = -miOffsetSpec;
                            hiLim = miOffsetSpec;
                            std::stringstream offsetDlogMsg;
                            offsetDlogMsg << "MI Offset " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            // MI Offset
                            int calDataDlogId = measDlogId + 10;
                            miTestPassed &= GenericDlog::DLog(
                                /* testID   */ calDataDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ miOffset,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ offsetDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            expectValue = 1.0;
                            loLim = expectValue - (expectValue * miGainSpec);
                            hiLim = expectValue + (expectValue * miGainSpec);
                            std::stringstream gainDlogMsg;
                            gainDlogMsg << "MI Gain " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            calDataDlogId += 10;
                            // MI Gain
                            miTestPassed &= GenericDlog::DLog(
                                /* testID   */ calDataDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ miGain,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_GAIN,
                                /* comment  */ gainDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
    
                            double fiGain = (calPoints[tp.iRangeIdx][0] - calPoints[tp.iRangeIdx][1]) / deltaIDmm;
                            double fiOffset = calPoints[tp.iRangeIdx][0] - (meterMeasureV1/ realRes) * fiGain;
                            expectValue = 0.0;
                            loLim = -fiOffsetSpec;
                            hiLim = fiOffsetSpec;
                            offsetDlogMsg.str("");
                            offsetDlogMsg << "FI Offset " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            gainDlogMsg.str("");
                            gainDlogMsg << "FI Gain " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                            calDataDlogId += 10;
                            // FI Offset
                            fiTestPassed &= GenericDlog::DLog(
                                /* testID   */ calDataDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ fiOffset,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ offsetDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            expectValue = 1.0;
                            loLim = expectValue - (expectValue * fiGainSpec);
                            hiLim = expectValue + (expectValue * fiGainSpec);
                            calDataDlogId += 10;
                            // FI Gain
                            fiTestPassed &= GenericDlog::DLog(
                                /* testID   */ calDataDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ fiGain,
                                /* expected */ expectValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_GAIN,
                                /* comment  */ gainDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);

                            // MI gain and offset
                            std::vector<double> coeffs1D;
                            coeffs1D.clear();
                            coeffs1D.push_back(miOffset); // C0
                            coeffs1D.push_back(miGain); // C1
                            coeffs1D.push_back(0); // C2
                            coeffs1D.push_back(0); // C3

                            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false);
                            //write gain and offset into register     
                            if(miTestPassed)
                                calData.adc.mi.accessElement()[tp.iRangeIdx][chan-1].setDArray(coeffs);
                            // FI gain and offset
                            coeffs1D.clear();
                            coeffs1D.push_back(fiOffset); // C0
                            coeffs1D.push_back(fiGain); // C1
                            coeffs1D.push_back(0); // C2
                            coeffs1D.push_back(0); // C3

                            //write gain and offset into register     
                            if(fiTestPassed)
                                calData.dac.fi.accessElement()[tp.iRangeIdx][chan-1].setDArray(coeffs);
                            coeffs1D.clear();
                            VI.ForceI(srcPin, 0.0, 5e-6);
                            VI.ForceV(srcPin, 0.0);
                            VI.Gate(srcPin, VI_GATE_OFF_LOZ);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
                            testPassed &= (fiTestPassed & miTestPassed);

                            CalConnect::connectChanHsLsRelays(srciPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                            CalConnect::disconnectChanHfLfRelays(srciPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                            CalConnect::disconnectChanHsLsRelays(srciPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
                            pinIdx++;
                        } // end of pinItr loop
                        CalConnect::disconnectBoardCalResistor(thisSlotiPinML, tp.resistor);
                        chanNumFlag++;
                    } // end of dcvMode == calibrate
                    else if (dcvMode == DCV::verify) {
                        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotFromCage));
                        HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL));
                        double realRes = calData.resistor.getElement()[tp.iRangeIdx].getD(0);
                        pinIdx = 0;
                        for (utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr) {
                            int slot = (*pinItr).GetBoardSlot();
                            int chan = (*pinItr).GetBoardChannel();
                            PinM srcPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                            utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                            if (chanNumFlag == 0) {
                                std::string chanNum = "Slot " + std::to_string(slot) + " Ch " + std::to_string(chan);
                                names.push_back(chanNum);
                            }
                            CalConnect::disconnectChanHsLsRelays(srciPin, CalConnect::GND_COMM);
                            CalConnect::connectChanHsLsRelays(srciPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
                            CalConnect::connectChanHfLfRelays(srciPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                            CalConnect::disconnectChanHsLsRelays(srciPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                            double meterMeasureV(0.0);
                            FloatM measureI(0.0);
                            FloatM1D measureSamplesI(samples);
                            for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
                                double iForce = -HCVI_DcvUtil::IRanges[tp.iRangeIdx] + (tpIdx * HCVI_DcvUtil::IRanges[tp.iRangeIdx] * 2) / (numTestPoints - 1);
                                VI.ForceI(srcPin, iForce);
                                if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] < HCVI_DcvUtil::r5A) {
                                    VI.Gate(srcPin, VI_GATE_ON);
                                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                                    if (useStartMeasure) {
                                        VI.ClearMeasurements(srcPin);
                                        VI.StartMeasure(srcPin, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::IRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                                    }
                                    else
                                        VI.MeasureIAverage(srcPin, measureI, iForce);
                                }
                                else
                                    HCVI_DcvUtil::measureGateTrigger(srciPin, VI_MEASURE_I, gateTime, samples);
                                g_dcv_meter->make_meter_measurement(meterMeasureV);
                                if (useStartMeasure || HCVI_DcvUtil::IRanges[tp.iRangeIdx] >= HCVI_DcvUtil::r5A) {
                                    VI.Wait(srcPin);
                                    VI.ReadMeasureSamples(srcPin, measureSamplesI, iForce);
                                    measureI = MATH.Average(measureSamplesI);
                                }
                                double actualCurrent = meterMeasureV / realRes;
                                double fiError = actualCurrent - iForce;

                                double expectValue = iForce;
                                if (HCVI_DcvUtil::isSim())
                                    actualCurrent = expectValue;
                                double loLim = expectValue - ((fabs(expectValue) * fiGainSpec + fiOffsetSpec));
                                double hiLim = expectValue + ((fabs(expectValue) * fiGainSpec + fiOffsetSpec));
                                std::stringstream measDlogMsg;
                                measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / DMM/Res / " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range (FI Spec)";
                                int measDlogId = tp.iRangeIdx * 100000 + tpIdx * 10000;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ actualCurrent,
                                    /* expected */ expectValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_AMP,
                                    /* comment  */ measDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                                if (plotBowTie) {
                                    fiErrorLowLimPlot[tp.iRangeIdx][tpIdx] = iForce - loLim;
                                    fiErrorHighLimPlot[tp.iRangeIdx][tpIdx] = iForce - hiLim;
                                }
                                if (verbose) {
                                    // DMM MV
                                    expectValue = iForce * tp.resistor;
                                    if (HCVI_DcvUtil::isSim())
                                        meterMeasureV = expectValue;
                                    loLim = expectValue - (fabs(expectValue) * mvTol);
                                    hiLim = expectValue + (fabs(expectValue) * mvTol);
                                    measDlogMsg.str("");
                                    measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / DMM MV 1V Range";
                                    int verboseDlogId = 998;
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ verboseDlogId,
                                        /* slot     */ slot,
                                        /* chan     */ chan,
                                        /* value    */ meterMeasureV,
                                        /* expected */ expectValue,
                                        /* loLim    */ loLim,
                                        /* hiLim    */ hiLim,
                                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                        /* units    */ DCV::DLOG_UNIT_VOLT,
                                        /* comment  */ measDlogMsg.str().c_str(),
                                        /* numDigits*/ DCV::DlogDefaultPrecision,
                                        /*          */ DCV::STDF_RATIO_LINEAR);
                                    // ADC MV
                                    expectValue = iForce * tp.resistor;
                                    FloatM measureV(0.0);
                                    VI.MeasureVAverage(srcPin, measureV, expectValue);
                                    if (HCVI_DcvUtil::isSim())
                                        measureV[SITE_1] = expectValue;
                                    loLim = (iForce - (fabs(iForce) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec))) * tp.resistor;
                                    hiLim = (iForce + (fabs(iForce) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec))) * tp.resistor;
                                    measDlogMsg.str("");
                                    measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / ADC MV " << HCVI_DcvUtil::r1V << "V Range";
                                    verboseDlogId += 1;
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ verboseDlogId,
                                        /* slot     */ slot,
                                        /* chan     */ chan,
                                        /* value    */ measureV[SITE_1],
                                        /* expected */ expectValue,
                                        /* loLim    */ loLim,
                                        /* hiLim    */ hiLim,
                                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                        /* units    */ DCV::DLOG_UNIT_VOLT,
                                        /* comment  */ measDlogMsg.str().c_str(),
                                        /* numDigits*/ DCV::DlogDefaultPrecision,
                                        /*          */ DCV::STDF_RATIO_LINEAR);
                                } // end of verbose
                                expectValue = iForce;
                                if (HCVI_DcvUtil::isSim())
                                    measureI[SITE_1] = expectValue;
                                loLim = expectValue - (fabs(expectValue) * (fiGainSpec + miGainSpec) + (fiOffsetSpec + miOffsetSpec));
                                hiLim = expectValue + (fabs(expectValue) * (fiGainSpec + miGainSpec) + (fiOffsetSpec + miOffsetSpec));
                                measDlogMsg.str("");
                                measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / ADC MI " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range (FI + MI Spec)";
                                measDlogId += 10;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ measureI[SITE_1],
                                    /* expected */ expectValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_AMP,
                                    /* comment  */ measDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                                if (plotBowTie) {
                                    miErrorLowLimPlot[tp.iRangeIdx][tpIdx] = - (fabs(expectValue) * miGainSpec + miOffsetSpec);
                                    miErrorHighLimPlot[tp.iRangeIdx][tpIdx] = (fabs(expectValue) * miGainSpec + miOffsetSpec);
                                    adcLowLimPlot[tp.iRangeIdx][tpIdx] = iForce - loLim;
                                    adcHighLimPlot[tp.iRangeIdx][tpIdx] = iForce - hiLim;
                                }
                                expectValue = iForce;
                                double miRangeAdj = measureI[SITE_1] - fiError;
                                if (HCVI_DcvUtil::isSim())
                                    miRangeAdj = expectValue;
                                loLim = expectValue - (fabs(expectValue) * miGainSpec + miOffsetSpec);
                                hiLim = expectValue + (fabs(expectValue) * miGainSpec + miOffsetSpec);
                                measDlogMsg.str("");
                                measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / ADC MI Error Adjusted (ADC - FI Error) " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range (MI Spec)";
                                measDlogId += 10;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ miRangeAdj,
                                    /* expected */ expectValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_AMP,
                                    /* comment  */ measDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                                if (plotData) {
                                    currentPlot[tpIdx + tp.iRangeIdx * numTestPoints][pinCount + pinIdx] = measureSamplesI[SITE_1];
                                    if (pinIdx == 0)
                                        currentRangePlot[tp.iRangeIdx][tpIdx] = iForce;
                                }
                                if (plotBowTie) {
                                    if (HCVI_DcvUtil::isSim())
                                        fiError = 0.0;
                                    fiErrorPlot[tp.iRangeIdx][pinIdx][tpIdx] = fiError;
                                    miErrorPlot[tp.iRangeIdx][pinIdx][tpIdx] = iForce - miRangeAdj;
                                    adcPlot[tp.iRangeIdx][pinIdx][tpIdx] = iForce - measureI[SITE_1];
                                    if (pinIdx == 0)
                                        currentRangePlot[tp.iRangeIdx][tpIdx] = iForce;
                                }
                            } // end of tpIdx loop
                            VI.ForceI(srcPin, 0.0, 5e-6);
                            VI.ForceV(srcPin, 0.0);
                            VI.Gate(srcPin, VI_GATE_OFF_LOZ);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
                            CalConnect::connectChanHsLsRelays(srciPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                            CalConnect::disconnectChanHfLfRelays(srciPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                            CalConnect::disconnectChanHsLsRelays(srciPin, CalConnect::HS_CAL | CalConnect::LS_CAL);
                            pinIdx++;
                        } // end of pinItr loop
                        CalConnect::disconnectBoardCalResistor(thisSlotiPinML, tp.resistor);
                        chanNumFlag++;
                    } // end of dcvMode == verify
                } // end of tp loop
                if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
                    CalConnect::disconnectBoardCalBusToBackplane(thisSlotiPinML, CalConnect::CAL_HS | CalConnect::CAL_LS);
                    // Disconnect DMM
                    g_dcv_meter->DisconnectDVM(slotFromCage);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
                }
                pinCount += thisSlotiPinML.GetNumPins();
            } // end of slotItr loop
        } // end of cageItr loop
        if (plotData && dcvMode == DCV::calibrate) {
            for (int iRange = 0; iRange < maxRanges; ++iRange) {
                if (iRangeFlags[iRange] == 0)
                    continue;
                std::stringstream title;
                title << "FIMI Cal " << HCVI_DcvUtil::IRangeNames[iRange] << " Range - Positive";
                std::ostringstream path;
                path << "/tmp/FIMI_Range_" << HCVI_DcvUtil::IRangeNames[iRange] << "_current_pos_data.csv";
                std::string xlabel = "Samples";
                std::string ylabel = "Current (A)";
                DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, currentPosPlot[iRange], path.str());
                title.str("");
                title << "FIMI Cal " << HCVI_DcvUtil::IRangeNames[iRange] << " Range - Negative";
                path.str("");
                path << "/tmp/FIMI_Range_" << HCVI_DcvUtil::IRangeNames[iRange] << "_current_neg_data.csv";
                DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, currentNegPlot[iRange], path.str());
            }
        }
        if ((plotData || plotBowTie) && dcvMode == DCV::verify) {
            for (int iRange = 0; iRange < maxRanges; ++iRange) {
                if (iRangeFlags[iRange] == 0)
                    continue;
                if (plotData) {
                    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
                        std::stringstream title;
                        title << "FIMI Verify " << HCVI_DcvUtil::IRangeNames[iRange] << " Range " << currentRangePlot[iRange][tpIdx] << "A";
                        std::ostringstream path;
                        path << "/tmp/FIMI_Vrf_Range_" << HCVI_DcvUtil::IRangeNames[iRange] << "_FI_" << currentRangePlot[iRange][tpIdx] << ".csv";
                        std::string xlabel = "Samples";
                        std::string ylabel = "Current (A)";
                        DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, currentPlot[tpIdx + iRange * numTestPoints], path.str());
                    }
                }
                else { // plotBowTie
                    // FI Error
                    std::stringstream title;
                    title << "FIMI Verify " << HCVI_DcvUtil::IRangeNames[iRange] << " Range FI Error";
                    std::ostringstream path;
                    path << "/tmp/FIMI_Vrf_Range_" << HCVI_DcvUtil::IRangeNames[iRange] << "_FIError.csv";
                    std::string xlabel = "FI (A)";
                    std::string ylabel = "FI - (DMM/Res) (A)";
                    DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, currentRangePlot[iRange], fiErrorLowLimPlot[iRange], fiErrorHighLimPlot[iRange], fiErrorPlot[iRange], path.str());
                    // MI Error
                    title.str("");
                    title << "FIMI Verify " << HCVI_DcvUtil::IRangeNames[iRange] << " Range MI Error";
                    path.str("");
                    path << "/tmp/FIMI_Vrf_Range_" << HCVI_DcvUtil::IRangeNames[iRange] << "_MIError.csv";
                    ylabel.clear();
                    ylabel = "FI - ADC + FI Error (A)";
                    DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, currentRangePlot[iRange], miErrorLowLimPlot[iRange], miErrorHighLimPlot[iRange], miErrorPlot[iRange], path.str());
                    // ADC Error
                    title.str("");
                    title << "FIMI Verify " << HCVI_DcvUtil::IRangeNames[iRange] << " Range ADC Error";
                    path.str("");
                    path << "/tmp/FIMI_Vrf_Range_" << HCVI_DcvUtil::IRangeNames[iRange] << "_ADCError.csv";
                    ylabel.clear();
                    ylabel = "FI - ADC (A)";
                    DCV::DcvPlotUtils::plotBowTie(title.str(), xlabel, ylabel, names, currentRangePlot[iRange], adcLowLimPlot[iRange], adcHighLimPlot[iRange], adcPlot[iRange], path.str());
                }
            }
        }
    } // end of dcvMode == calibrate || dcvMode == verify
    else if (dcvMode == DCV::checker) {
        UTL::PinML viOneAPins;
        utl_IPinML viOneAiPins;
        for (auto tp : fimiStructs) {
            if ((selectRange != 0) && (HCVI_DcvUtil::IRanges[tp.iRangeIdx] != selectRange))
                continue;
            if (skip30ARange && HCVI_DcvUtil::IRanges[tp.iRangeIdx] == HCVI_DcvUtil::r30A)
                continue;
            if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] == HCVI_DcvUtil::r30A)
                VI.SetRailsV(viAPins, HCVI_DcvUtil::r25V, -HCVI_DcvUtil::r25V, VI_RAILS_HIGH_CURRENT);
            std::vector<std::string> names;
            std::vector<double> iForceValue;
            for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
                HCVI_DcvUtil::getOnePinPerSlot(viAiPins, viOneAPins, viOneAiPins, pin);
                CalConnect::connectBoardGndCalRelay(viOneAiPins);
                CalConnect::connectBoardCalResistor(viOneAiPins, tp.resistor);
                CalConnect::disconnectChanHfLfRelays(viOneAiPins, CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(viOneAiPins, CalConnect::GND_COMM);
                CalConnect::connectChanHsLsRelays(viOneAiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                CalConnect::connectChanHfLfRelays(viOneAiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(viOneAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                FloatM1D measureI(samples);
                FloatM2D measureSamplesI(viOneAiPins.GetNumPins(), samples);
                for (int tpIdx = 0; tpIdx < 3; ++tpIdx) {
                    double iForce = -HCVI_DcvUtil::IRanges[tp.iRangeIdx] + (tpIdx * HCVI_DcvUtil::IRanges[tp.iRangeIdx] * 2) / (3 - 1);
                    VI.ForceI(viOneAPins, iForce);
                    if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] < HCVI_DcvUtil::r5A) {
                        VI.Gate(viOneAPins, VI_GATE_ON);
                        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
                        if (useStartMeasure) {
                            VI.ClearMeasurements(viOneAPins);
                            VI.StartMeasure(viOneAPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::IRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                        }
                        else {
                            VI.MeasureIAverage(viOneAPins, measureI, iForce);
                        }
                    }
                    else {
                        if (useGateTrigger)
                            HCVI_DcvUtil::measureGateTrigger(viOneAiPins, VI_MEASURE_I, gateTime, samples);
                        else {
                            VI.Gate(viOneAPins, VI_GATE_ON);
                            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
                            VI.ClearMeasurements(viOneAPins);
                            VI.StartMeasure(viOneAPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::IRanges[tp.iRangeIdx], samples, UTL_VOID, 1);
                        }
                    }
                    if (useStartMeasure || HCVI_DcvUtil::IRanges[tp.iRangeIdx] >= HCVI_DcvUtil::r5A) {
                        VI.Wait(viOneAPins);
                        VI.ReadMeasureSamples(viOneAPins, measureSamplesI, iForce);
                        measureI = MATH.Average(measureSamplesI);
                    }
                    double expectValue = iForce;
                    if (HCVI_DcvUtil::isSim())
                        measureI[SITE_1] = expectValue;
                    double loLim = expectValue - (HCVI_DcvUtil::IRanges[tp.iRangeIdx] * miTol);
                    double hiLim = expectValue + (HCVI_DcvUtil::IRanges[tp.iRangeIdx] * miTol);
                    std::stringstream measDlogMsg;
                    measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / ADC MI " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range";
                    int measDlogId = tp.iRangeIdx * 10000 + 10000 + tpIdx * 1000;
                    testPassed &= HCVI_DcvUtil::DLog(
                        /* testID    */ measDlogId,
                        /* utl_IPinML*/ viOneAiPins,
                        /* FloatS1D  */ measureI[SITE_1],
                        /* expected  */ expectValue,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ measDlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    if (verbose) {
                        expectValue = iForce * tp.resistor;
                        FloatM1D measureV(viOneAiPins.GetNumPins());
                        VI.MeasureVAverage(viOneAPins, measureV, expectValue);
                        if (HCVI_DcvUtil::isSim())
                            measureV[SITE_1] = expectValue;
                        loLim = expectValue - (HCVI_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                        hiLim = expectValue + (HCVI_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                        measDlogMsg.str("");
                        measDlogMsg << "Force " << HCVI_DcvUtil::convertToString(iForce) << " / ADC MV " << HCVI_DcvUtil::r1V << "V Range";
                        measDlogId += 1;
                        testPassed &= HCVI_DcvUtil::DLog(
                            /* testID    */ measDlogId,
                            /* utl_IPinML*/ viOneAiPins,
                            /* FloatS1D  */ measureV[SITE_1],
                            /* expected  */ expectValue,
                            /* loLim     */ loLim,
                            /* hiLim     */ hiLim,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ measDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);
                    } // end of verbose
                    if (dumpData) {
                        FloatS2D measureSamplesIS2D(measureSamplesI[SITE_1]);
                        std::stringstream dataPath;
                        dataPath << "/tmp/FIMI_Chk_Range_" << HCVI_DcvUtil::IRanges[tp.iRangeIdx] << "A_FI" << iForce << "A_Ch" << pin << ".csv";
                        HCVI_DcvUtil::dumpCapture(measureSamplesIS2D, dataPath.str().c_str());
                    }
                    if (plotData) {
                        int tpNumPins = viOneAiPins.GetNumPins();
                        int pinIdx(0);
                        for (utl_IPinMLIter pinItr = viOneAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                            if (tpIdx == 0)
                                currentNegPlot[0][tpNumPins * (pin - 1) + pinIdx] = measureSamplesI[SITE_1][pinIdx];
                            else if (tpIdx == 1)
                                currentZeroPlot[0][tpNumPins * (pin - 1) + pinIdx] = measureSamplesI[SITE_1][pinIdx];
                            else
                                currentPosPlot[0][tpNumPins * (pin - 1) + pinIdx] = measureSamplesI[SITE_1][pinIdx];
                        }
                        iForceValue.push_back(iForce);
                    }
                    VI.Gate(viOneAPins, VI_GATE_OFF_LOZ); // Gate Off in-between test points so credit can re-charge
                    if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] >= HCVI_DcvUtil::r5A)
                        Cosmos::MicroSecDelay::wait(50000); // Allow 50mS for credit

                } // end of tpIdx loop
                VI.ForceI(viOneAPins, 0.0, 5e-6);
                VI.ForceV(viOneAPins, 0.0);
                VI.Gate(viOneAPins, VI_GATE_OFF_LOZ);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
                CalConnect::connectChanHsLsRelays(viOneAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                CalConnect::disconnectChanHfLfRelays(viOneAiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(viOneAiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                CalConnect::disconnectBoardCalResistor(viOneAiPins, tp.resistor);
                if (plotData) {
                    for (utl_IPinMLIter pinItr = viOneAiPins.Begin(); !pinItr.End(); ++pinItr) {
                        int slot = (*pinItr).GetBoardSlot();
                        int chan = (*pinItr).GetBoardChannel();
                        std::string chanNum = "Slot " + std::to_string(slot) + " Ch " + std::to_string(chan);
                        names.push_back(chanNum);
                    }
                }
            } // end of pin loop
            if (plotData) {
                // Negative
                std::stringstream title;
                title << "FIMI Check " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range " << iForceValue[0] << "A";
                std::ostringstream path;
                path << "/tmp/FIMI_Chk_Range_" << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << "_FI_" << iForceValue[0] << ".csv";
                std::string xlabel = "Samples";
                std::string ylabel = "Current (A)";
                DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, currentNegPlot[0], path.str());
                // Zero
                title.str("");
                title << "FIMI Check " << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << " Range " << iForceValue[1] << "A";
                path.str("");
                path << "/tmp/FIMI_Chk_Range_" << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << "_FI_" << iForceValue[1] << ".csv";
                DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, currentZeroPlot[0], path.str());
                // Positive
                title.str("");
                title << "FIMI Check " << HCVI_DcvUtil::IRangeNames [tp.iRangeIdx] << " Range " << iForceValue[2] << "A";
                path.str("");
                path << "/tmp/FIMI_Chk_Range_" << HCVI_DcvUtil::IRangeNames[tp.iRangeIdx] << "_FI_" << iForceValue[2] << ".csv";
                DCV::DcvPlotUtils::plotData(title.str(), xlabel, ylabel, names, currentPosPlot[0], path.str());
            }
        } // end of fiStructs loop
    } // end of dcvMode == checker
    if (dcvMode == DCV::calibrate){
        // Write calData to Hw
        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot = slotItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, *slotItr);
                calData.adc.mi.writeDataToHw(hwc);
                calData.useDefaults = (0 << HCVICalData::HCVI_FI);
            }
        }
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
