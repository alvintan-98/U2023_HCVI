/*************************************************************************\
* (c) Copyright 2021-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DifferentialMeasureVoltageCmrr.cpp
//
// Purpose:
// Differential Measure Voltage Cmrr calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltageCmrr.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"
#include "DcvMeter.h"
#include <math.h>
#include <iomanip>
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::VI100_SUP_LIB;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltageCmrr::Execute(const utl_IPinML& iPins)
{
    int verbose(0);  
    UTL::PinML viAPinsInit;
    utl_IPinML viAiPinsInit;
    
    double const calPoints[2] = { 90, -40.5 };
    double const chkPoints[2] = { 90, -40.5 };
    
    VI100_DcvUtil::getAPins(iPins, viAPinsInit, viAiPinsInit);

    Core::Resource allPinsRsrc(viAiPinsInit.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int dcvMode = 0;
    double selectIRange = 0.0;
    int diffSamples = 256;
    double selectDiffMVRange = 0.0;
    int useStartMeasure = 0;
    double selectSrcBWRange = 20000;
    double selectMsrBWRange = 160000;
    int meterType(1);
    int calInterval(0);
    std::string limName;
    int avgCount(0);
    int useStartMeasureSample = 0;
    bool onlyDisplayStdDev = false;
    bool dumpData = false;
    bool collectStdDev = false;
    bool enableGuard(false);
    bool enableThctlGuardGnd(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);    
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    if (dcvMode == DCV::calibrate || dcvMode == DCV::verify)
        DiagSupportLib::GetCharParameter("SelectSrcBWRange", selectSrcBWRange);
    DiagSupportLib::GetCharParameter("SelectMsrBWRange", selectMsrBWRange);
    if(dcvMode == DCV::verify) {
        DiagSupportLib::GetCharParameter("AvgCount", avgCount);
        //UseStartMeasureSample, OnlyDisplayStdDev, DumpData, and CollectStdDev are used in the MVD Noise Characterization.
        //It is for collecting MVD Noise StdDev data.
        DiagSupportLib::GetCharParameter("UseStartMeasureSample", useStartMeasureSample);
        DiagSupportLib::GetCharParameter("OnlyDisplayStdDev", onlyDisplayStdDev);
        DiagSupportLib::GetCharParameter("DumpData", dumpData);
        DiagSupportLib::GetCharParameter("CollectStdDev", collectStdDev);
    }
    if (dcvMode == DCV::calibrate) {
        DiagSupportLib::GetCharParameter("EnableGuard", enableGuard);
        DiagSupportLib::GetCharParameter("EnableThctlGuardGnd", enableThctlGuardGnd);
    }

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
    
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.adc.diffmvCmrrL.writeDefaultsToHw(hwc);
                calData.adc.diffmvCmrrH.writeDefaultsToHw(hwc);
            }
        }
    }
    VI.EnableAutomaticRails(viAPinsInit);
    //Initialize the VI100
    VI.Initialize(viAPinsInit);
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    int samplesArray[6] = { 131072, 65536, 16384, 4096, 1024, 256 };
    int averageArray[6] = { 2, 4, 16, 64, 256, 1024 };
    
    VI100_DcvUtil::SafeMode(viAiPinsInit);
    // Configure DMM MV mode
    if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
        g_dcv_meter->meter_reset();
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_NULL_RATE, 1E-4);
        g_dcv_meter->SetInputResistance(10.0E+09);
    }
    PinGroupFilter filtGrpBy1(viAiPinsInit, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        if(dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
            // Connect DMM in MV mode
            g_dcv_meter->ConnectDVMVoltage(thcSlotNum);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
    
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
            if(enableGuard && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG", true);
            if(enableThctlGuardGnd && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND", true);
        }
        
        UTL::PinML viOnePerSegPins;
        utl_IPinML viOnePerSegiPins;
        VI100_DcvUtil::getOnePinPerSegment(thisCageiPinML, viOnePerSegPins, viOnePerSegiPins);
        UTL::PinML viAPins;
        utl_IPinML viAiPins;
        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);
        
        if(dcvMode == DCV::calibrate || (dcvMode == DCV::verify && !collectStdDev)) {
            for(utl_IPinMLIter slotItr = viOnePerSegiPins.Begin(); !slotItr.End(); ++slotItr) {
                int slot = (*slotItr).GetBoardSlot();
                int chan = (*slotItr).GetBoardChannel();
                int seg = chan/16;
                PinML msrPins;
                PinML msrOnlyPins;
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                    int pinSlot = (*pinItr).GetBoardSlot();
                    int pinChan = (*pinItr).GetBoardChannel();
                    if (slot == pinSlot && (pinChan/16 == seg)) {
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                }
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                utl_IPinML msriPins(UTL_GetInternalPinML(msrPins));
                PinML diffPins;
                PinML refPins;
                utl_IPinML diffiPins;
                utl_IPinML refiPins;
                if((enableGuard || enableThctlGuardGnd) && dcvMode == DCV::calibrate)
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL | VI100_DcvUtil::GUARD, VI100_DcvUtil::CONNECT);
                else
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
                for(int diffVRng = 0; diffVRng < 3; diffVRng++) {
                    if(diffVRng == 0)//skipping U3V, wait hw update
                        continue;
                    if((selectDiffMVRange != 0) && (diffVRng != selectDiffMVRange))
                        continue;
                    double meterMeasure1 = 0.0;
                    double meterMeasure2 = 0.0;
                    for(unsigned int oddeven = 0; oddeven < 2; ++oddeven) {
                        if(oddeven == 0)
                            VI100_DcvUtil::GetNewOddToEvenDiffRefPins(msriPins, refPins, diffPins, refiPins, diffiPins);
                            //VI100_DcvUtil::GetOddToEvenDiffRefPins(msriPins, diffPins, refPins, diffiPins, refiPins);
                        else if(oddeven == 1)
                            VI100_DcvUtil::GetNewEvenToOddDiffRefPins(msriPins, refPins, diffPins, refiPins, diffiPins);
                            //VI100_DcvUtil::GetEvenToOddDiffRefPins(msriPins, diffPins, refPins, diffiPins, refiPins);
                            
                        if(diffPins.GetNumPins() == 0 || refPins.GetNumPins() == 0)
                            continue;
                        
                        PinML srcPin = refPins[0];//use first pin to force voltage in odd pin and even pin
                        PinML minusSrcPin = msrPins - srcPin;

                        utl_IPinML minusSrciPin(UTL_GetInternalPinML(minusSrcPin));
                        utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                        
                        int chan(0);
                        for(utl_IPinMLIter pinItr = srciPin.Begin(); !pinItr.End(); ++pinItr)
                            chan = (*pinItr).GetBoardChannel() + 1;
                        if(chan == 16 || chan == 32)
                            continue;
                        
                        double vForce1 = calPoints[0];
                        double vForce2 = calPoints[1];
                        FloatM1D dvmMeasureV1M1D(diffPins.GetNumPins());
                        FloatM1D dvmMeasureV2M1D(diffPins.GetNumPins());
                        FloatM simM = (float) vForce1;
                        
                        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                        VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);

                        VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                        
                        //ch2-32 setup
                        VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                        VI.SetBandwidth(minusSrcPin, selectMsrBWRange);
                        VI.SetMeasureVRange(minusSrcPin, VI100_DcvUtil::r100V);// work-around
                        VI.Force(minusSrcPin, VI_FORCE_I, 0.0, VI100_DcvUtil::r500nA, VI100_DcvUtil::r100V, 100, -45, UTL_VOID);
                        VI.SetBandwidth(srcPin, selectSrcBWRange);
                        VI.SetMeasureVRange(srcPin, VI100_DcvUtil::r100V);
                        
                        //positive side voltage(V1)
                        VI.ForceV(srcPin, vForce1, VI100_DcvUtil::r100V);
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, selectIRange);
                        VI.SetClampsI(srcPin, selectIRange, -selectIRange);
                        VI.SetMeasureSamples(msrPins, diffSamples);
                        
                        VI.ClearMeasurements(diffPins+refPins);
                        VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                        VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                        //VI.SetMeasureVRange(diffPins+refPins, VI100_DcvUtil::MVDRanges[diffVRng], VI_MEASURE_VDIFF);
                        VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        // The API is only available for VI100 boards in the DiffMV tests.
                        VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[diffVRng]);
                        VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                        if(useStartMeasure) {
                            VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);
                        }
                        g_dcv_meter->make_meter_measurement(meterMeasure1);
                        if(useStartMeasure) {
                            VI.ReadMeasureAverage(diffPins, dvmMeasureV1M1D, simM);
                        }
                        else {
                            if (verbose == 2) {
                                std::cout << "diffPins: " << diffPins << std::endl;
                                std::cout << "refPins: " << refPins << std::endl;
                            }
                            VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV1M1D, simM);
                        }
                        
                        double expectdValue(0.0);
                        double Vcm(0); // both channels measure same voltage
                        std::stringstream measureDlogMsg;
                        measureDlogMsg << "Force " << vForce1 << "V DMM Measure " << rangeName[diffVRng] << " Range";
                        if(VI100_DcvUtil::isSim())
                            meterMeasure1 = vForce1;
                        expectdValue = vForce1;
                        
                        double loLim(0.0);
                        double hiLim(0.0);
                        double dummyVar(0.0);
                        double tolerance(0.08);
                        double cmrrTolerance(0);

                        double VcmSpec(0);
                        double FVGainSpec(0);
                        double FVOffsetSpec(0);
                        double MvdGainSpec(0);
                        double MvdOffsetSpec(0);

                        DiagSupportLib::GetTaskLimits("DVM_Tolerance", dummyVar, dummyVar, tolerance, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("DVM_Cmrr_Tolerance", dummyVar, dummyVar, cmrrTolerance, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("DVM_VcmSpec", dummyVar, dummyVar, VcmSpec, 0.0, 0.0, 0.0);

                        if (dcvMode == DCV::calibrate) {
                            DiagSupportLib::GetTaskLimits("CalibratedFvGainSpec", FVGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits("CalibratedFvOffsetSpec_100V", FVOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits("MVD_VcmSpec", VcmSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits("MVD_GainSpec", MvdGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                            if (diffVRng == 2)
                                DiagSupportLib::GetTaskLimits("MVD_OffsetSpec_6V", MvdOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                            else
                                DiagSupportLib::GetTaskLimits("MVD_OffsetSpec_3V", MvdOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        }
                        if (dcvMode == DCV::verify) {
                            DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
                            DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
                            std::string dmmType("");
                            std::string calInt("");
                            if (meterType == 3458)
                                dmmType = "_3458";
                            else if (meterType == 34401)
                                dmmType = "_34401";
                            if (calInterval == 0)
                                calInt = "_6months";
                            else if (calInterval == 1)
                                calInt = "_30days";
                            else if (calInterval == 2)
                                calInt = "_24hr";
                            limName = calInt + dmmType;
                            //std::cout << "limName = " << limName << std::endl;
                            stringstream limitName;
                            limitName << "DVM_GainSpec" << limName;
                            DiagSupportLib::GetTaskLimits("FvGainSpec_6months", dummyVar, dummyVar, FVGainSpec, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits("FvOffsetSpec_100V_6months", dummyVar, dummyVar, FVOffsetSpec, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, MvdGainSpec, 0.0, 0.0, 0.0);
                            if (diffVRng == 2)
                                DiagSupportLib::GetTaskLimits("DVM_OffsetSpec_6V", dummyVar, dummyVar, MvdOffsetSpec, 0.0, 0.0, 0.0);
                            else
                                DiagSupportLib::GetTaskLimits("DVM_OffsetSpec_3V", dummyVar, dummyVar, MvdOffsetSpec, 0.0, 0.0, 0.0);
                        }

                        loLim = vForce1 - (fabs(vForce1) * (FVGainSpec) + (FVOffsetSpec));
                        hiLim = vForce1 + (fabs(vForce1) * (FVGainSpec) + (FVOffsetSpec));
                        
                        int measureDlogId(diffVRng * 100 + 100);
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ meterMeasure1,
                            /* expected */ expectdValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                            
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce1 << "V Diff ADC Measure " << rangeName[diffVRng] << " Range";
                        if(VI100_DcvUtil::isSim())
                            dvmMeasureV1M1D[SITE_1] = 0;
                        expectdValue = 0;
                        Vcm = vForce1;
                        loLim = expectdValue - (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                        hiLim = expectdValue + (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                        measureDlogId += 10;
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId,
                            /* utl_IPinML*/ refiPins,
                            /* FloatS1D  */ dvmMeasureV1M1D[SITE_1],
                            /* expected  */ expectdValue,
                            /* loLim     */ loLim,
                            /* hiLim     */ hiLim,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ measureDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR
                            );
                            
                        //negative side voltage(V2)
                        VI.ForceV(srcPin, vForce2, VI100_DcvUtil::r100V);
                        VI.ClearMeasurements(diffPins+refPins);
                        VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                        VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                        //VI.SetMeasureVRange(diffPins+refPins, VI100_DcvUtil::MVDRanges[diffVRng], VI_MEASURE_VDIFF);
                        VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        // The API is only available for VI100 boards in the DiffMV tests.
                        VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[diffVRng]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                        if(useStartMeasure) {
                            VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);
                        }
                        g_dcv_meter->make_meter_measurement(meterMeasure2);
                        //VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        if(useStartMeasure) {
                            //VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);
                            VI.ReadMeasureAverage(diffPins, dvmMeasureV2M1D, simM);
                        }
                        else {
                            if (verbose == 2) {
                                std::cout << "diffPins: " << diffPins << std::endl;
                                std::cout << "refPins: " << refPins << std::endl;
                            }
                            VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV2M1D, simM);
                        }
                        
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce2 << "V DMM Measure " << rangeName[diffVRng] << " Range";
                        if(VI100_DcvUtil::isSim())
                            meterMeasure2 = vForce2;
                        expectdValue = vForce2;
                        
                        loLim = vForce2 - (fabs(vForce2) * (FVGainSpec) + (FVOffsetSpec));
                        hiLim = vForce2 + (fabs(vForce2) * (FVGainSpec) + (FVOffsetSpec));

                        measureDlogId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ meterMeasure2,
                            /* expected */ expectdValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce2 << "V Diff ADC Measure " << rangeName[diffVRng] << " Range";
                        if(VI100_DcvUtil::isSim())
                            dvmMeasureV2M1D[SITE_1] = 0;
                        expectdValue = 0;
                        Vcm = vForce2;
                        loLim = expectdValue - (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                        hiLim = expectdValue + (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                        measureDlogId += 10;
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId,
                            /* utl_IPinML*/ refiPins,
                            /* FloatS1D  */ dvmMeasureV2M1D[SITE_1],
                            /* expected  */ expectdValue,
                            /* loLim     */ loLim,
                            /* hiLim     */ hiLim,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ measureDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR
                            );
                            
                        int pinIdx(0);
                        for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                            int diffChan = ((*pinItr).GetBoardChannel()) + 1;
                            bool dvmTestPassed = true;

                            //calculate cme
                            double cme = (dvmMeasureV1M1D[SITE_1][pinIdx] - dvmMeasureV2M1D[SITE_1][pinIdx]) / (meterMeasure1 - meterMeasure2);
                            cme = cme * -1;

                            std::stringstream cmeDlogMsg;
                            cmeDlogMsg << "MVD cme " << rangeName[diffVRng] << " Range (V/V)";

                            int const cmeDlogId(10000 + diffVRng * 100 + 100);
                            if(VI100_DcvUtil::isSim())
                                cme = 1e-9;
                          
                            dvmTestPassed &= GenericDlog::DLog(
                                /* testID   */ cmeDlogId,
                                /* slot     */ slot,
                                /* chan     */ diffChan,
                                /* value    */ cme,
                                /* expected */ expectdValue,
                                /* loLim    */ -VcmSpec,
                                /* hiLim    */ VcmSpec,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VPV,
                                /* comment  */ cmeDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);

                            //write cme into register     
                            if(dvmTestPassed && (dcvMode == DCV::calibrate)) {
                                if(diffVRng == 1) {
                                    calData.adc.diffmvCmrrL.accessElement()[diffVRng-1][diffChan-1].setD(cme, 0);
                                    calData.adc.diffmvCmrrH.accessElement()[diffVRng-1][diffChan-1].setD(cme, 0);
                                }
                                calData.adc.diffmvCmrrL.accessElement()[diffVRng][diffChan-1].setD(cme, 0);
                                calData.adc.diffmvCmrrH.accessElement()[diffVRng][diffChan-1].setD(cme, 0);
                            }
                            testPassed &= dvmTestPassed;
                        }
                        VI.ForceV(viAPins, 0.0);                        
                        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
                        //VI.SetMeasureVRange(diffPins, 6.0, VI_MEASURE_VDIFF);                        
                        VI100_DcvUtil::SafeMode(viAiPins);
                        VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    }
                }
                if((enableGuard || enableThctlGuardGnd) && dcvMode == DCV::calibrate)
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL | VI100_DcvUtil::GUARD, VI100_DcvUtil::DISCONNECT);
                else
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            }
        }
        else if(dcvMode == DCV::verify && collectStdDev) {
            // Dump measure data to csv file
            auto dataPath = "/tmp";
            std::stringstream filePath3VP90, filePath3VN45, filePath3V01, filePath3V02, filePath6VP90, filePath6VN45, filePath6V01, filePath6V02;
            std::ofstream myFile;
            std::vector<int> samplesVec, averageVec;
            std::vector<double> stdDev3VP90Vec, stdDev3VN45Vec, stdDev3V01Vec, stdDev3V02Vec, stdDev6VP90Vec, stdDev6VN45Vec, stdDev6V01Vec, stdDev6V02Vec;
            if(dumpData) {
                filePath3VP90 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_3V_P90.csv";
                filePath3VN45 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_3V_N45.csv";
                filePath3V01 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_3V_0_Range100.csv";
                filePath3V02 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_3V_0_Range2p5.csv";
                filePath6VP90 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_6V_P90.csv";
                filePath6VN45 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_6V_N45.csv";
                filePath6V01 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_6V_0_Range100.csv";
                filePath6V02 << dataPath << "/MVD_Cmrr_Vrf_SampleRate_800ksps_6V_0_Range2p5.csv";
            
                myFile.open(filePath3VP90.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();

                myFile.open(filePath3VN45.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();
                
                myFile.open(filePath3V01.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();

                myFile.open(filePath3V02.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();
        
                myFile.open(filePath6VP90.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();

                myFile.open(filePath6VN45.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();

                myFile.open(filePath6V01.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();

                myFile.open(filePath6V02.str());
                myFile << "Samples, Average";
                for(int chIdx = 1; chIdx <= 32; ++chIdx)
                    myFile << ",Ch" << chIdx << "StdDev";
                myFile << std::endl;
                myFile.close();
            }
            for(int tp = 0; tp < 6; ++tp) {
                diffSamples = samplesArray[tp];
                avgCount = averageArray[tp];
                std::cout << "Samples: " << diffSamples << " Average: " << avgCount << std::endl;
                samplesVec.push_back(diffSamples);
                averageVec.push_back(avgCount);
                for(utl_IPinMLIter slotItr = viOnePerSegiPins.Begin(); !slotItr.End(); ++slotItr) {
                    int slot = (*slotItr).GetBoardSlot();
                    int chan = (*slotItr).GetBoardChannel();
                    int seg = chan/16;
                    PinML msrPins;
                    PinML msrOnlyPins;
                    PinML otherSegPins;
                    for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                        int pinSlot = (*pinItr).GetBoardSlot();
                        int pinChan = (*pinItr).GetBoardChannel();
                        if (slot == pinSlot && (pinChan/16 == seg)) {
                            msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        }
                        else if(slot == pinSlot)
                            otherSegPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                    
                    utl_IPinML msriPins(UTL_GetInternalPinML(msrPins));
                    utl_IPinML otherSegiPins(UTL_GetInternalPinML(otherSegPins));
                    PinML diffSegPins;
                    PinML refSegPins;
                    PinML otherSegDiffPins;
                    PinML otherSegRefPins;
                    utl_IPinML diffSegiPins;
                    utl_IPinML refSegiPins;
                    utl_IPinML dummyiPins;
    
                    UTL::PinML slotPins;
                    utl_IPinML dummyiPinML;
                    slotPins = msrPins + otherSegPins;
                    utl_IPinML slotiPins(UTL_GetInternalPinML(slotPins));
    
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
                    for(int diffVRng = 1; diffVRng < 3; diffVRng++) {
                        if(diffVRng == 0)//skipping U3V, wait hw update
                            continue;
                        if((selectDiffMVRange != 0) && (diffVRng != selectDiffMVRange))
                            continue;
                        double meterMeasure1 = 0.0;
                        double meterMeasure2 = 0.0;
                        for(unsigned int oddeven = 0; oddeven < 2; ++oddeven) {
                            UTL::PinML firstSegChAPinML;
                            UTL::PinML lastSegChBPinML;
                            UTL::PinML minusSegChAPinML;
                            UTL::PinML minusSegChBPinML;
                            if(oddeven == 0) {
                                VI100_DcvUtil::GetNewOddToEvenDiffRefPins(msriPins, refSegPins, diffSegPins, refSegiPins, diffSegiPins);
                                VI100_DcvUtil::GetNewOddToEvenDiffRefPins(otherSegiPins, otherSegRefPins, otherSegDiffPins, dummyiPins, dummyiPins);
                            }
                            else if(oddeven == 1) {
                                VI100_DcvUtil::GetNewEvenToOddDiffRefPins(msriPins, refSegPins, diffSegPins, refSegiPins, diffSegiPins);
                                VI100_DcvUtil::GetNewEvenToOddDiffRefPins(otherSegiPins, otherSegRefPins, otherSegDiffPins, dummyiPins, dummyiPins);
                            }
                            for(int perPin = 0; perPin < refSegiPins.GetNumPins(); ++perPin) {
                            PinML diffPins;
                            PinML refPins;
                            utl_IPinML diffiPins;
                            utl_IPinML refiPins;
                            diffPins = diffSegPins[perPin];
                            refPins = refSegPins[perPin];
                            PinML otherDiffPins;
                            PinML otherRefPins;
                            otherDiffPins = otherSegDiffPins[perPin];
                            otherRefPins = otherSegRefPins[perPin];
                            diffiPins = UTL_GetInternalPinML(diffPins);
                            refiPins = UTL_GetInternalPinML(refPins);
                            if(verbose) {
                                std::cout << "diffPins: " << diffPins << std::endl;
                                std::cout << "refPins: " << refPins << std::endl;
                                std::cout << "otherDiffPins: " << otherDiffPins << std::endl;
                                std::cout << "otherRefPins: " << otherRefPins << std::endl;
                            }
    
                            if(diffPins.GetNumPins() == 0 || refPins.GetNumPins() == 0)
                                continue;
    
                            VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, firstSegChAPinML, dummyiPinML, 0);
                            VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, lastSegChBPinML, dummyiPinML, 15);
                            for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr) {
                                int pin = ((*pinItr).GetBoardChannel() % 16);
                                if(pin >= 1)
                                    VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, minusSegChAPinML, dummyiPinML, pin-1);
                                if(pin <= 14)
                                    VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, minusSegChBPinML, dummyiPinML, pin+2);
                            }
    
                            UTL::PinML AllDiffPinML = slotPins - diffPins - refPins - otherDiffPins - otherRefPins - lastSegChBPinML - minusSegChAPinML;
                            UTL::PinML AllRefPinML = slotPins - diffPins - refPins - otherDiffPins - otherRefPins - firstSegChAPinML - minusSegChBPinML;
    
                            if(verbose) {
                                std::cout << "lastSegChBPinML: " << lastSegChBPinML << std::endl;
                                std::cout << "minusSegChAPinML: " << minusSegChAPinML << std::endl;
                                std::cout << "firstSegChAPinML: " << firstSegChAPinML << std::endl;
                                std::cout << "minusSegChBPinML: " << minusSegChBPinML << std::endl;
                                std::cout << "AllDiffPinML: " << AllDiffPinML << std::endl;
                                std::cout << "AllRefPinML: " << AllRefPinML << std::endl;
                            }
                            
                            PinML srcPin = refPins[0];//use first pin to force voltage in odd pin and even pin
                            PinML minusSrcPin = msrPins - srcPin;
    
                            utl_IPinML minusSrciPin(UTL_GetInternalPinML(minusSrcPin));
                            utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                            
                            int chan(0);
                            for(utl_IPinMLIter pinItr = srciPin.Begin(); !pinItr.End(); ++pinItr)
                                chan = (*pinItr).GetBoardChannel() + 1;
                            if(chan == 16 || chan == 32)
                                continue;
                            
                            double vForce1 = calPoints[0];
                            double vForce2 = calPoints[1];
                            FloatM1D dvmMeasureV1M1D(diffPins.GetNumPins());
                            FloatM1D dvmMeasureV2M1D(diffPins.GetNumPins());
                            FloatM2D dvmMeasureSampleV1M1D(diffPins.GetNumPins(), diffSamples);
                            FloatM2D dvmMeasureSampleV2M1D(diffPins.GetNumPins(), diffSamples);
                            FloatM2D dvmMeasureSampleV3M1D(diffPins.GetNumPins(), diffSamples);
                            FloatM2D dvmMeasureSampleV4M1D(diffPins.GetNumPins(), diffSamples);
                            FloatM simM = (float) vForce1;
                            FloatM vStdDev(0.0);
                            
                            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            
                            //ch2-32 setup
                            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                            VI.SetBandwidth(minusSrcPin, selectMsrBWRange);
                            VI.SetMeasureVRange(minusSrcPin, VI100_DcvUtil::r100V);// work-around
                            VI.Force(minusSrcPin, VI_FORCE_I, 0.0, VI100_DcvUtil::r500nA, VI100_DcvUtil::r100V, 100, -45, UTL_VOID);
                            VI.SetBandwidth(srcPin, selectSrcBWRange);
                            VI.SetMeasureVRange(srcPin, VI100_DcvUtil::r100V);
                            
                            //positive side voltage(V1)
                            VI.ForceV(srcPin, vForce1, VI100_DcvUtil::r100V);
                            VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(srcPin, selectIRange);
                            VI.SetClampsI(srcPin, selectIRange, -selectIRange);
                            VI.SetMeasureSamples(msrPins, diffSamples);
                            
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                            VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                            VI.SetTimeout(diffSamples * avgCount * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[diffVRng]);
                            VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                            if(useStartMeasure) {
                                VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);
                            }
                            if(!onlyDisplayStdDev)
                                g_dcv_meter->make_meter_measurement(meterMeasure1);
                            if(useStartMeasure) {
                                VI.ReadMeasureAverage(diffPins, dvmMeasureV1M1D, simM);
                            }
                            else {
                                if (verbose == 2) {
                                    std::cout << "diffPins: " << diffPins << std::endl;
                                    std::cout << "refPins: " << refPins << std::endl;
                                }
                                if(!onlyDisplayStdDev)
                                    VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV1M1D, simM);
                            }
                            if(useStartMeasureSample) {
                                VI.ClearMeasurements(diffPins+refPins+otherDiffPins+otherRefPins);
                                VI.StartMeasureDiff(diffPins+otherDiffPins, refPins+otherRefPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID, avgCount);
                                VI.Wait(diffPins);
                                VI.ReadMeasureSamples(diffPins, dvmMeasureSampleV1M1D, simM);
                            }
                            int mvdSampleInt;
                            reg.setResource(refiPins.GetFilteredTesterBusResource());
                            mvdSampleInt = reg.read(MVD_SAMPLE_INT);
                            std::cout << refPins << " MVD_SAMPLE_INT: " << mvdSampleInt << std::endl;
                            
                            
                            double expectdValue(0.0);
                            double Vcm(0); // both channels measure same voltage
                            std::stringstream measureDlogMsg;
                            measureDlogMsg << "Force " << vForce1 << "V DMM Measure " << rangeName[diffVRng] << " Range";
                            if(VI100_DcvUtil::isSim())
                                meterMeasure1 = vForce1;
                            expectdValue = vForce1;
                            
                            double loLim(0.0);
                            double hiLim(0.0);
                            double dummyVar(0.0);
                            double tolerance(0.08);
                            double cmrrTolerance(0);
    
                            double VcmSpec(0);
                            double FVGainSpec(0);
                            double FVOffsetSpec(0);
                            double MvdGainSpec(0);
                            double MvdOffsetSpec(0);
    
                            DiagSupportLib::GetTaskLimits("DVM_Tolerance", dummyVar, dummyVar, tolerance, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits("DVM_Cmrr_Tolerance", dummyVar, dummyVar, cmrrTolerance, 0.0, 0.0, 0.0);
                            DiagSupportLib::GetTaskLimits("DVM_VcmSpec", dummyVar, dummyVar, VcmSpec, 0.0, 0.0, 0.0);

                            if (dcvMode == DCV::verify) {
                                DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
                                DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
                                std::string dmmType("");
                                std::string calInt("");
                                if (meterType == 3458)
                                    dmmType = "_3458";
                                else if (meterType == 34401)
                                    dmmType = "_34401";
                                if (calInterval == 0)
                                    calInt = "_6months";
                                else if (calInterval == 1)
                                    calInt = "_30days";
                                else if (calInterval == 2)
                                    calInt = "_24hr";
                                limName = calInt + dmmType;
                                //std::cout << "limName = " << limName << std::endl;
                                stringstream limitName;
                                limitName << "DVM_GainSpec" << limName;
                                DiagSupportLib::GetTaskLimits("FvGainSpec_6months", dummyVar, dummyVar, FVGainSpec, 0.0, 0.0, 0.0);
                                DiagSupportLib::GetTaskLimits("FvOffsetSpec_100V_6months", dummyVar, dummyVar, FVOffsetSpec, 0.0, 0.0, 0.0);
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, MvdGainSpec, 0.0, 0.0, 0.0);
                                if (diffVRng == 2)
                                    DiagSupportLib::GetTaskLimits("DVM_OffsetSpec_6V", dummyVar, dummyVar, MvdOffsetSpec, 0.0, 0.0, 0.0);
                                else
                                    DiagSupportLib::GetTaskLimits("DVM_OffsetSpec_3V", dummyVar, dummyVar, MvdOffsetSpec, 0.0, 0.0, 0.0);
                            }
    
                            loLim = vForce1 - (fabs(vForce1) * (FVGainSpec) + (FVOffsetSpec));
                            hiLim = vForce1 + (fabs(vForce1) * (FVGainSpec) + (FVOffsetSpec));
                            
                            int measureDlogId(diffVRng * 100 + 100);
                            if(!onlyDisplayStdDev) {
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ meterMeasure1,
                                /* expected */ expectdValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            }
                                
                            measureDlogMsg.str("");
                            measureDlogMsg << "Force " << vForce1 << "V Diff ADC Measure " << rangeName[diffVRng] << " Range";
                            if(VI100_DcvUtil::isSim())
                                dvmMeasureV1M1D[SITE_1] = 0;
                            expectdValue = 0;
                            Vcm = vForce1;
                            loLim = expectdValue - (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                            hiLim = expectdValue + (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                            measureDlogId += 10;
                            if(!onlyDisplayStdDev) {
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ refiPins,
                                /* FloatS1D  */ dvmMeasureV1M1D[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_VOLT,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                            }
                                
                            //negative side voltage(V2)
                            VI.ForceV(srcPin, vForce2, VI100_DcvUtil::r100V);
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                            VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                            VI.SetTimeout(diffSamples * avgCount * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[diffVRng]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                            if(useStartMeasure) {
                                VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);
                            }
                            if(!onlyDisplayStdDev)
                                g_dcv_meter->make_meter_measurement(meterMeasure2);
                            //VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            if(useStartMeasure) {
                                VI.ReadMeasureAverage(diffPins, dvmMeasureV2M1D, simM);
                            }
                            else {
                                if (verbose == 2) {
                                    std::cout << "diffPins: " << diffPins << std::endl;
                                    std::cout << "refPins: " << refPins << std::endl;
                                }
                                if(!onlyDisplayStdDev)
                                    VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV2M1D, simM);
                            }
                            if(useStartMeasureSample) {
                                VI.ClearMeasurements(diffPins+refPins+otherDiffPins+otherRefPins);
                                VI.StartMeasureDiff(diffPins+otherDiffPins, refPins+otherRefPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID, avgCount);
                                VI.Wait(diffPins);
                                VI.ReadMeasureSamples(diffPins, dvmMeasureSampleV2M1D, simM);
                            }
                            
                            measureDlogMsg.str("");
                            measureDlogMsg << "Force " << vForce2 << "V DMM Measure " << rangeName[diffVRng] << " Range";
                            if(VI100_DcvUtil::isSim())
                                meterMeasure2 = vForce2;
                            expectdValue = vForce2;
                            
                            loLim = vForce2 - (fabs(vForce2) * (FVGainSpec) + (FVOffsetSpec));
                            hiLim = vForce2 + (fabs(vForce2) * (FVGainSpec) + (FVOffsetSpec));
    
                            measureDlogId += 10;
                            if(!onlyDisplayStdDev) {
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ meterMeasure2,
                                /* expected */ expectdValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            }
                            
                            measureDlogMsg.str("");
                            measureDlogMsg << "Force " << vForce2 << "V Diff ADC Measure " << rangeName[diffVRng] << " Range";
                            if(VI100_DcvUtil::isSim())
                                dvmMeasureV2M1D[SITE_1] = 0;
                            expectdValue = 0;
                            Vcm = vForce2;
                            loLim = expectdValue - (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                            hiLim = expectdValue + (fabs(expectdValue) * (MvdGainSpec) + (MvdOffsetSpec) + (VcmSpec * fabs(Vcm)));
                            measureDlogId += 10;
                            if(!onlyDisplayStdDev) {
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ refiPins,
                                /* FloatS1D  */ dvmMeasureV2M1D[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_VOLT,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                            }
                            //0V Std Dev (FV Range of 100V)
                            VI.ForceV(srcPin, 0, VI100_DcvUtil::r100V);
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                            VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                            VI.SetTimeout(diffSamples * avgCount * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[diffVRng]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                            if(useStartMeasureSample) {
                                VI.ClearMeasurements(diffPins+refPins+otherDiffPins+otherRefPins);
                                VI.StartMeasureDiff(diffPins+otherDiffPins, refPins+otherRefPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID, avgCount);
                                VI.Wait(diffPins);
                                VI.ReadMeasureSamples(diffPins, dvmMeasureSampleV3M1D, simM);
                            }

                            //0V Std Dev (FV Range of 2.5V)
                            VI.ForceV(srcPin, 0, VI100_DcvUtil::r2p5V);
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                            VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                            VI.SetTimeout(diffSamples * avgCount * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[diffVRng]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                            if(useStartMeasureSample) {
                                VI.ClearMeasurements(diffPins+refPins+otherDiffPins+otherRefPins);
                                VI.StartMeasureDiff(diffPins+otherDiffPins, refPins+otherRefPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID, avgCount);
                                VI.Wait(diffPins);
                                VI.ReadMeasureSamples(diffPins, dvmMeasureSampleV4M1D, simM);
                            }
                            int pinIdx(0);
                            for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                                int diffChan = ((*pinItr).GetBoardChannel()) + 1;
                                bool dvmTestPassed = true;
      
                                //calculate cme
                                double cme = (dvmMeasureV1M1D[SITE_1][pinIdx] - dvmMeasureV2M1D[SITE_1][pinIdx]) / (meterMeasure1 - meterMeasure2);
                                cme = cme * -1;
      
                                std::stringstream cmeDlogMsg;
                                cmeDlogMsg << "MVD cme " << rangeName[diffVRng] << " Range (V/V)";
      
                                int const cmeDlogId(10000 + diffVRng * 100 + 100);
                                if(VI100_DcvUtil::isSim())
                                    cme = 1e-9;
                                
                                if(!onlyDisplayStdDev) {
                                dvmTestPassed &= GenericDlog::DLog(
                                    /* testID   */ cmeDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ diffChan,
                                    /* value    */ cme,
                                    /* expected */ expectdValue,
                                    /* loLim    */ -VcmSpec,
                                    /* hiLim    */ VcmSpec,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VPV,
                                    /* comment  */ cmeDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                                }
                                testPassed &= dvmTestPassed;
                            }
                            pinIdx = 0;
                            for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                                int refChan = ((*pinItr).GetBoardChannel()) + 1;
                                dvmMeasureSampleV1M1D[SITE_1][pinIdx] = dvmMeasureSampleV1M1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureSampleV1M1D[SITE_1][pinIdx]);
                                FloatM vStdDev = MATH.Sigma(dvmMeasureSampleV1M1D[SITE_1][pinIdx]);
                                if(dumpData) {
                                    if(diffVRng == 1)
                                        stdDev3VP90Vec.push_back(vStdDev[SITE_1]);
                                    else
                                        stdDev6VP90Vec.push_back(vStdDev[SITE_1]);
                                }
                                std::stringstream measureDlogMsg;
                                measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[diffVRng] << " Range / FV = " << vForce1;
                                if(VI100_DcvUtil::isSim())
                                    vStdDev[SITE_1] = 0;
                                double loLim = 0;
                                double hiLim = 0.0005;
                    
                                int measureDlogId(20000 + 100 * diffVRng + 100 + 1);
                                testPassed &= GenericDlog::DLog(
                                      /* testID   */ measureDlogId,
                                      /* slot     */ slot,
                                      /* chan     */ refChan,
                                      /* value    */ vStdDev[SITE_1],
                                      /* expected */ 0.0,
                                      /* loLim    */ loLim,
                                      /* hiLim    */ hiLim,
                                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                      /* units    */ DCV::DLOG_UNIT_VOLT,
                                      /* comment  */ measureDlogMsg.str().c_str(),
                                      /* numDigits*/ DCV::DlogDefaultPrecision,
                                      /*          */ DCV::STDF_RATIO_LINEAR);
    
                                dvmMeasureSampleV2M1D[SITE_1][pinIdx] = dvmMeasureSampleV2M1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureSampleV2M1D[SITE_1][pinIdx]);
                                vStdDev = MATH.Sigma(dvmMeasureSampleV2M1D[SITE_1][pinIdx]);
                                if(dumpData) {
                                    if(diffVRng == 1)
                                        stdDev3VN45Vec.push_back(vStdDev[SITE_1]);
                                    else
                                        stdDev6VN45Vec.push_back(vStdDev[SITE_1]);
                                }
                                measureDlogMsg.str("");
                                measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[diffVRng] << " Range / FV = " << vForce2;
                                if(VI100_DcvUtil::isSim())
                                    vStdDev[SITE_1] = 0;
                                loLim = 0;
                                hiLim = 0.0005;
                    
                                measureDlogId = 20000 + 100 * diffVRng + 100 + 2;
                                testPassed &= GenericDlog::DLog(
                                      /* testID   */ measureDlogId,
                                      /* slot     */ slot,
                                      /* chan     */ refChan,
                                      /* value    */ vStdDev[SITE_1],
                                      /* expected */ 0.0,
                                      /* loLim    */ loLim,
                                      /* hiLim    */ hiLim,
                                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                      /* units    */ DCV::DLOG_UNIT_VOLT,
                                      /* comment  */ measureDlogMsg.str().c_str(),
                                      /* numDigits*/ DCV::DlogDefaultPrecision,
                                      /*          */ DCV::STDF_RATIO_LINEAR);
                                
                                dvmMeasureSampleV3M1D[SITE_1][pinIdx] = dvmMeasureSampleV3M1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureSampleV3M1D[SITE_1][pinIdx]);
                                vStdDev = MATH.Sigma(dvmMeasureSampleV3M1D[SITE_1][pinIdx]);
                                if(dumpData) {
                                    if(diffVRng == 1)
                                        stdDev3V01Vec.push_back(vStdDev[SITE_1]);
                                    else
                                        stdDev6V01Vec.push_back(vStdDev[SITE_1]);
                                }
                                measureDlogMsg.str("");
                                measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[diffVRng] << " Range / FV = 0 (FV Range of 100V)";
                                if(VI100_DcvUtil::isSim())
                                    vStdDev[SITE_1] = 0;
                                loLim = 0;
                                hiLim = 0.0005;
                    
                                measureDlogId = 20000 + 100 * diffVRng + 100 + 3;
                                testPassed &= GenericDlog::DLog(
                                      /* testID   */ measureDlogId,
                                      /* slot     */ slot,
                                      /* chan     */ refChan,
                                      /* value    */ vStdDev[SITE_1],
                                      /* expected */ 0.0,
                                      /* loLim    */ loLim,
                                      /* hiLim    */ hiLim,
                                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                      /* units    */ DCV::DLOG_UNIT_VOLT,
                                      /* comment  */ measureDlogMsg.str().c_str(),
                                      /* numDigits*/ DCV::DlogDefaultPrecision,
                                      /*          */ DCV::STDF_RATIO_LINEAR);
                                
                                dvmMeasureSampleV4M1D[SITE_1][pinIdx] = dvmMeasureSampleV4M1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureSampleV4M1D[SITE_1][pinIdx]);
                                vStdDev = MATH.Sigma(dvmMeasureSampleV4M1D[SITE_1][pinIdx]);
                                if(dumpData) {
                                    if(diffVRng == 1)
                                        stdDev3V02Vec.push_back(vStdDev[SITE_1]);
                                    else
                                        stdDev6V02Vec.push_back(vStdDev[SITE_1]);
                                }
                                measureDlogMsg.str("");
                                measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[diffVRng] << " Range / FV = 0 (FV Range of 2.5V)";
                                if(VI100_DcvUtil::isSim())
                                    vStdDev[SITE_1] = 0;
                                loLim = 0;
                                hiLim = 0.0005;
                    
                                measureDlogId = 20000 + 100 * diffVRng + 100 + 4;
                                testPassed &= GenericDlog::DLog(
                                      /* testID   */ measureDlogId,
                                      /* slot     */ slot,
                                      /* chan     */ refChan,
                                      /* value    */ vStdDev[SITE_1],
                                      /* expected */ 0.0,
                                      /* loLim    */ loLim,
                                      /* hiLim    */ hiLim,
                                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                      /* units    */ DCV::DLOG_UNIT_VOLT,
                                      /* comment  */ measureDlogMsg.str().c_str(),
                                      /* numDigits*/ DCV::DlogDefaultPrecision,
                                      /*          */ DCV::STDF_RATIO_LINEAR);
                            }
                            } // pinIdx
                            VI.ForceV(viAPins, 0.0);                        
                            VI.Gate(viAPins, VI_GATE_OFF_LOZ);
                            VI100_DcvUtil::SafeMode(viAiPins);
                            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                        }
                    }
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
                }
                // Dump measure data to csv file
                if(dumpData) {
                    //3V P90
                    myFile.open(filePath3VP90.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3VP90Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev3VP90Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3VP90Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev3VP90Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //3V N45
                    myFile.open(filePath3VN45.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3VN45Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev3VN45Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3VN45Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev3VN45Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //3V 0 1
                    myFile.open(filePath3V01.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3V01Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev3V01Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3V01Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev3V01Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //3V 0 2
                    myFile.open(filePath3V02.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3V02Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev3V02Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev3V02Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev3V02Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //6V P90
                    myFile.open(filePath6VP90.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6VP90Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev6VP90Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6VP90Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev6VP90Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //6V N45
                    myFile.open(filePath6VN45.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6VN45Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev6VN45Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6VN45Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev6VN45Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //6V 0 1
                    myFile.open(filePath6V01.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6V01Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev6V01Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6V01Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev6V01Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                    //6V 0 2
                    myFile.open(filePath6V02.str(), fstream::app);
                    for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                        myFile << samplesVec[index] << "," << averageVec[index] << ",";
                        for(unsigned int chIdx = 0; chIdx < 8; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6V02Vec[chIdx] << ",";
                            if(chIdx != 7)
                                myFile << std::setprecision(8) << stdDev6V02Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        for(unsigned int chIdx = 15; chIdx < 23; chIdx++) {
                            myFile << std::setprecision(8) << stdDev6V02Vec[chIdx] << ",";
                            if(chIdx != 22)
                                myFile << std::setprecision(8) << stdDev6V02Vec[chIdx + 8] << ",";
                            else
                                myFile << 0 << ",";
                        }
                        myFile << std::endl;
                    }
                    myFile.close();
                }
                stdDev3VP90Vec.clear();
                stdDev3VN45Vec.clear();
                stdDev3V01Vec.clear();
                stdDev3V02Vec.clear();
                stdDev6VP90Vec.clear();
                stdDev6VN45Vec.clear();
                stdDev6V01Vec.clear();
                stdDev6V02Vec.clear();
                samplesVec.clear();
                averageVec.clear();
            } // tp
        }
        else if(dcvMode == DCV::checker) {//checker
            //Note: This test can be improved if we short the two channels
            //together as we do in the verify
            VI.Gate(viAPins, VI_GATE_OFF_LOZ);
            VI.SetBandwidth(viAPins, selectMsrBWRange);
            VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r100V);
            VI.SetMeasureSamples(viAPins, diffSamples);
            VI.SetClampsV(viAPins, 100, -45);
            VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(viAPins, selectIRange);
            VI.SetClampsI(viAPins, selectIRange, -selectIRange);
            for(utl_IPinMLIter slotItr = viOnePerSegiPins.Begin(); !slotItr.End(); ++slotItr) {
                int slot = (*slotItr).GetBoardSlot();
                int chan = (*slotItr).GetBoardChannel();
                int seg = chan/16;
                PinML msrPins;
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                    int pinSlot = (*pinItr).GetBoardSlot();
                    int pinChan = (*pinItr).GetBoardChannel();
                    if (slot == pinSlot && (pinChan/16 == seg)) {
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                }
                utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration
                VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                for(unsigned int vRng = 0; vRng < PHX_VI100::MAX_DIFFMV_RANGES; ++vRng) {
                    if(vRng == 0)//skipping U3V
                        continue;
                    if((selectDiffMVRange != 0) && (vRng+1 != selectDiffMVRange))
                        continue;
                    for(int posneg = 0; posneg < 2; posneg++) {
                        for(unsigned int oddeven = 0; oddeven < 2; ++oddeven) {
                            PinML diffPins;
                            PinML refPins;
                            utl_IPinML diffiPins;
                            utl_IPinML refiPins;
                            if(oddeven == 0)
                                VI100_DcvUtil::GetNewOddToEvenDiffRefPins(msriPins, refPins, diffPins, refiPins, diffiPins);
                            else if(oddeven == 1)
                                VI100_DcvUtil::GetNewEvenToOddDiffRefPins(msriPins, refPins, diffPins, refiPins, diffiPins);
                            
                            if(diffPins.GetNumPins() == 0 || refPins.GetNumPins() == 0)
                                continue;
                            
                            FloatM1D dvmMeasureVM1D(diffPins.GetNumPins());
                            
                            double vForce1(0.0);
                            double vForce2(0.0);
                            
                            vForce1 = chkPoints[posneg];
                            vForce2 = chkPoints[posneg];
                            
                            double expectValue = vForce2 - vForce1;
                            FloatM simM = (float) expectValue;
                        
                            VI.ForceV(refPins, vForce1);//CH1, CH3...  or CH2, CH4...
                            VI.ForceV(diffPins, vForce2);//CH2, CH4...  or CH3, CH5...
                            VI.ClearMeasurements(viAPins);
                            VI.SetAccuracy(refPins, accuracyMode[vRng]);
                            VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                            //VI.SetMeasureVRange(diffPins, VI100_DcvUtil::MVDRanges[vRng], VI_MEASURE_VDIFF); 
                            VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);                                                                                                                                                       
                            VI.Gate(viAPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                            if(useStartMeasure) {
                                VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                            }
                            //VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            if(useStartMeasure) {
                                //VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                                VI.ReadMeasureAverage(diffPins, dvmMeasureVM1D, simM);
                            }
                            else {
                                if (verbose == 2) {
                                    std::cout << "diffPins: " << diffPins << std::endl;
                                    std::cout << "refPins: " << refPins << std::endl;
                                }
                                VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureVM1D, simM);
                            }
                            double loLim  = 0.0;
                            double hiLim  = 0.0;
                            double dummyVar(0.0);
                            double tolerance(0.08);
                            DiagSupportLib::GetTaskLimits("DVM_Tolerance", dummyVar, dummyVar, tolerance, 0.0, 0.0, 0.0);
                            loLim = expectValue - (VI100_DcvUtil::MVDRanges[2]*tolerance);
                            hiLim = expectValue + (VI100_DcvUtil::MVDRanges[2]*tolerance);
                            std::stringstream measureDlogMsg;
                            
                            if(VI100_DcvUtil::isSim())
                                dvmMeasureVM1D[SITE_1] = vForce2 - vForce1;
                            int pinIdx(0);
                            for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                                int slot = (*pinItr).GetBoardSlot();
                                int diffChan = ((*pinItr).GetBoardChannel()) + 1;
                                int measureDlogId(vRng * 10000 + 10000 + posneg * 1000);
                                measureDlogMsg.str("");
                                measureDlogMsg << "FV_Ch" << diffChan - 1 << " " << vForce1 << "V FV_Ch" << diffChan << " " << vForce2 << "V Diff ADC " << rangeName[vRng] << " Range";
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measureDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ diffChan,
                                    /* value    */ dvmMeasureVM1D[SITE_1][pinIdx],
                                    /* expected */ expectValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ measureDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                            }
                            VI.ForceV(viAPins, 0.0);
                        }
                        VI.ForceV(viAPins, 0.0);
                        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
                    }
                }
            }
        }
        if(dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(thcSlotNum);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
            if(enableGuard && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG", false);
            if(enableThctlGuardGnd && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND", false);
        }
    }
    if (dcvMode == DCV::calibrate){
        // Write calData to Hw
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.adc.diffmvCmrrL.writeDataToHw(hwc);
                calData.adc.diffmvCmrrH.writeDataToHw(hwc);
            }
        }
    }
    VI.Initialize(viAPinsInit);
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltageCmrr::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
