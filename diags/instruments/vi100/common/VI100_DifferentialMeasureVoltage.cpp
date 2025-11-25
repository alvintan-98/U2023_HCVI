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
// Module: VI100_DifferentialMeasureVoltage.cpp
//
// Purpose:
// Differential Measure Voltage calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltage.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers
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
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltage::Execute(const utl_IPinML& iPins)
{
    int verbose(1);
    UTL::PinML viAPinsInit;
    utl_IPinML viAiPinsInit;
    
    int ForceChan = 1;
    std::string MvdRangeName[3] = {"3VU", "3V", "6V"};
    //DiagSupportLib::GetCharParameter("ForceChan", ForceChan);
    
    double const calPoints[3][2] = {
        {  -0.3, -2.7 },        
        { -2.7, 2.7 },
        { -5.4, 5.4 },
    };

    double const chkPoints[3][2] = {
        {  0.3, 2.7 },      
        { -2.7, 2.7 },
        { -5.4, 5.4 },
    };
    
    double const vrfNewPoints[3][2] = {
        {  0.03, 3.0 },      
        {  -3.0, 3.0 },
        {  -6.0, 6.0 },
    };

    double const posnegVoltage[2] = { 5, -5 };
    
    VI100_DcvUtil::getAPins(iPins, viAPinsInit, viAiPinsInit);
    PinML diffPins;
    int pinIdx(0);
    int slotBackUp(0);
    int chanBackUp(0);
    for(utl_IPinMLIter chanItr = viAiPinsInit.Begin(); !chanItr.End(); ++chanItr, ++pinIdx) {
        int slot = (*chanItr).GetBoardSlot();
        int chan = (*chanItr).GetBoardChannel() + 1;
        if(pinIdx != 0) {
            if(slotBackUp == slot) {
                if(chanBackUp == (chan - 1)) {
                    stringstream pinName;
                    pinName << "Slot" << slot << "_VI_" << chanBackUp << "_A";
                    PinML addPins(pinName.str().c_str());
                    diffPins += addPins;
                    diffPins += UTL_GetPinMLFromPgid((*chanItr).GetPgid());
                }
                if(chan < chanBackUp)
                    std::cout << "Please select in terms of the pin order." << std::endl;
            }
        }
        slotBackUp = slot;
        chanBackUp = chan;
    }
    viAPinsInit = diffPins;
    viAiPinsInit = UTL_GetInternalPinML(viAPinsInit);

    Core::Resource allPinsRsrc(viAiPinsInit.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int dcvMode = 0;
    double selectIRange = 0.0;
    int diffSamples = 256;
    double selectDiffMVRange = 0.0;
    int useStartMeasure = 0;
    double selectSrcBWRange = 20000;
    double selectMsrBWRange = 160000;
    bool enableGuard(false);
    bool enableThctlGuardGnd(false);
    int nplc(10);    
    double dmm3VYaxis(0);
    double dmm6VYaxis(0);
    double dvm3VYaxis(0);
    double dvm6VYaxis(0);
    double err3VYaxis(0);
    double err6VYaxis(0);
    int meterType(1);
    int calInterval(0);
    std::string limName;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);    
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("SelectMsrBWRange", selectMsrBWRange);
    
    if(dcvMode == DCV::calibrate) {
        DiagSupportLib::GetCharParameter("SelectSrcBWRange", selectSrcBWRange);
        DiagSupportLib::GetCharParameter("EnableGuard", enableGuard);
        DiagSupportLib::GetCharParameter("EnableThctlGuardGnd", enableThctlGuardGnd);
    }
    if(dcvMode == DCV::verify) {
        DiagSupportLib::GetCharParameter("DMM_3V_yaxis", dmm3VYaxis);
        DiagSupportLib::GetCharParameter("DMM_6V_yaxis", dmm6VYaxis);
        DiagSupportLib::GetCharParameter("DVM_3V_yaxis", dvm3VYaxis);
        DiagSupportLib::GetCharParameter("DVM_6V_yaxis", dvm6VYaxis);
        DiagSupportLib::GetCharParameter("ERR_3V_yaxis", err3VYaxis);
        DiagSupportLib::GetCharParameter("ERR_6V_yaxis", err6VYaxis);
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
    }
    if (dcvMode != DCV::checker)
        DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    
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
                calData.adc.diffmv.writeDefaultsToHw(hwc);
            }
        }
    }
    
    //Initialize the VI100 and DMM
    VI.Initialize(viAPinsInit);
    if (dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
        g_dcv_meter->meter_reset();
        if (nplc == 1)
            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3); // NPLC = 1
        else
            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4); // NPLC = 10
        g_dcv_meter->SetInputResistance(10.0E+09);
    }
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    std::string rangeNameLim[3] = { "3Vu", "3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    
    VI100_DcvUtil::SafeMode(viAiPinsInit);
                        
    PinGroupFilter filtGrpBy1(viAiPinsInit, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML viAiPins = ((*cageItr).second);//this contains all the pins for this cage
        UTL::PinML viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());        
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        if(dcvMode == DCV::calibrate || dcvMode == DCV::verify) {
            // Connect DMM in MV mode
            g_dcv_meter->ConnectDVMVoltage(thcSlotNum);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
            if(enableGuard && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG", true);
            if(enableThctlGuardGnd && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND", true);
        }
        
        UTL::PinML viOnePerSlotPins;
        utl_IPinML viOnePerSlotiPins;
        VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
        UTL::PinML viOnePerSegPins;
        utl_IPinML viOnePerSegiPins;
        VI100_DcvUtil::getOnePinPerSegment(viAiPins, viOnePerSegPins, viOnePerSegiPins);
        if(dcvMode == DCV::calibrate || dcvMode == DCV::verify)
            VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX);
        
        if(dcvMode == DCV::calibrate) {
            for(utl_IPinMLIter slotItr = viOnePerSegiPins.Begin(); !slotItr.End(); ++slotItr) {
                int slot = (*slotItr).GetBoardSlot();
                int chan = (*slotItr).GetBoardChannel();
                int seg = chan/16;
                //PinML srcPin = UTL_GetPinMLFromPgid((*slotItr).GetPgid());
                PinML msrPins;
                PinML msrPinsBackUp;
                PinML msrOnlyPins;
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                    int pinSlot = (*pinItr).GetBoardSlot();
                    int pinChan = (*pinItr).GetBoardChannel();
                    if (slot == pinSlot && (pinChan/16 == seg)) {
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        msrPinsBackUp += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                    else if (slot == pinSlot && (pinChan/16 == seg)) {
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        msrPinsBackUp += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                }
                utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration
                
                PinML diffPins;
                PinML refPins;
                utl_IPinML diffiPins;
                utl_IPinML refiPins;
                
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                if(enableGuard)
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS | VI100_DcvUtil::GUARD, VI100_DcvUtil::CONNECT);
                else
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                for(unsigned int vRng = 0; vRng < PHX_VI100::MAX_DIFFMV_RANGES; ++vRng) {
                    //if((selectDiffMVRange != 0) && (VI100_DcvUtil::MVDRanges[vRng] != selectDiffMVRange))
                    if((selectDiffMVRange != 0) && (vRng+1 != selectDiffMVRange))
                        continue;
                    double meterMeasure1 = 0.0;
                    double meterMeasure2 = 0.0;
                    double meterMeasure3 = 0.0;

                    int numOfPins = msrPinsBackUp.GetNumPins();
                    for(int forceCh = 0; forceCh < numOfPins - 1; ++forceCh) {
                        msrPins = msrPinsBackUp[forceCh] + msrPinsBackUp[forceCh+1];
                        msriPins = (UTL_GetInternalPinML(msrPins));
                        ForceChan = forceCh + 1;//DVM gain1 use ch1, DVM gain2 use ch2
                        msrOnlyPins = "";
                        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                            int pinSlot = (*pinItr).GetBoardSlot();
                            int pinChan = (*pinItr).GetBoardChannel();
                            if (slot == pinSlot && pinChan != (ForceChan - 1))
                                msrOnlyPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        }
                        diffPins = msrPins[1];
                        refPins = msrPins[0];
                        diffiPins = UTL_GetInternalPinML(diffPins);
                        refiPins = UTL_GetInternalPinML(refPins);
                        PinML srcPin = refPins[0];//use first pin to force voltage in odd pin and even pin
                        int diffChan(0);
                        int refChan(0);
                        for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr)
                            diffChan = (*pinItr).GetBoardChannel() + 1;
                        for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr)
                            refChan = (*pinItr).GetBoardChannel() + 1;
                        if(refChan == 16)
                            continue;
                        if(fabs(diffChan - refChan) != 1)
                            continue;
                        if(diffPins.GetNumPins() == 0 || refPins.GetNumPins() == 0)
                            continue;
                        utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                        
                        double vForce1 = calPoints[vRng][0];//positive side
                        double vForce2 = calPoints[vRng][1];//negative side
                        double vForce3 = 0;
                        double loLim(0.0);
                        double hiLim(0.0);
                        double dummyVar(0.0);
                        double TpMVRangePercentLimit(0.0);
                        double TpMVRangeOffsetLimit(0.0);
                        
                        DiagSupportLib::GetTaskLimits("TpMVRangePercentLimit", dummyVar, dummyVar, TpMVRangePercentLimit, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("TpMVRangeOffsetLimit", dummyVar, dummyVar, TpMVRangeOffsetLimit, 0.0, 0.0, 0.0);
                        
                        double tolerance(0.08);
                        DiagSupportLib::GetTaskLimits("DVM_Tolerance", dummyVar, dummyVar, tolerance, 0.0, 0.0, 0.0);
                        
                        FloatM1D dvmMeasureV1M1D(refPins.GetNumPins());
                        FloatM1D dvmMeasureV2M1D(refPins.GetNumPins());
                        FloatM1D dvmMeasureV3M1D(refPins.GetNumPins());
                        FloatM simM = (float) vForce1;

                        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);

                        VI100_DcvUtil::ConnectSegmentCalSwitches(diffiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectKelvinSwitches(refiPins, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);

                        VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                        VI.ForceV(msrOnlyPins, 0.0, VI100_DcvUtil::r2p5V);
                        VI.SetClampsI(msrOnlyPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(msrOnlyPins, selectIRange);
                        VI.SetClampsI(msrOnlyPins, selectIRange, -selectIRange);
                        VI.SetBandwidth(msrOnlyPins, selectMsrBWRange);

                        PinML diffPinsAll;
                        PinML refPinsAll;
                        VI.SetMeasureVRange(msrPins, VI100_DcvUtil::r10V);
                        VI.SetBandwidth(srcPin, selectSrcBWRange);
                        //positive side voltage(V1)
                        VI.ForceV(srcPin, vForce1);
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, selectIRange);
                        VI.SetClampsI(srcPin, selectIRange, -selectIRange);
                        VI.SetMeasureSamples(msrPins, diffSamples);
                        
                        VI.ClearMeasurements(diffPins+refPins);
                        VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                        VI.SetAccuracy(refPins, accuracyMode[vRng]);                                                                                                                                                       
                        VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        // The API is only available for VI100 boards in the DiffMV tests.
                        VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);
                            
                        VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                        Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                        if(useStartMeasure) {
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);//TODO ch1-32
                        }
                        g_dcv_meter->make_meter_measurement(meterMeasure1);
#if 0
                        // Clear the OVF_UNF bit
                        Core::Register &reg(hwc.getRegister());                        
                        for (Core::SegmentRsrcIter segItr(diffiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(DIG_MV_DATA, 0x80000000);
                            //std::cout << "DIG_MV_DATA: " << std::hex << reg.read(DIG_MV_DATA) << std::dec << std::endl;
                        }
#endif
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
                        
                        double mvdGainSpec(0);
                        double mvdOffsetSpec(0);
                        double fvGainSpec(0);                        
                        double fvOffsetSpec(0);
                        double mvdVcmSpec(0);
                        stringstream mvdGainLim, mvdOffsetLim, fvGainLim, fvOffsetLim, mvdVcmLim;
                        mvdGainLim << "MVD_GainSpec";
                        mvdOffsetLim << "MVD_OffsetSpec_" << rangeNameLim[vRng];
                        fvGainLim << "CalibratedFvGainSpec";
                        fvOffsetLim << "CalibratedFvOffsetSpec_MVD";                       
                        mvdVcmLim << "MVD_VcmSpec";
                        DiagSupportLib::GetTaskLimits(mvdGainLim.str().c_str(), mvdGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(mvdOffsetLim.str().c_str(), mvdOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(fvGainLim.str().c_str(), fvGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(fvOffsetLim.str().c_str(), fvOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits(mvdVcmLim.str().c_str(), mvdVcmSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        double expectdValue(0.0);
                        std::stringstream measureDlogMsg;
                        measureDlogMsg << "Force " << vForce1 << "V DMM Measure " << rangeName[vRng] << " Range";
                        if(VI100_DcvUtil::isSim()) {
                            meterMeasure1 = vForce1;
                            dvmMeasureV1M1D[SITE_1] = -vForce1;
                            expectdValue = vForce1;
                        }
                        
                        loLim = vForce1 - (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                        hiLim = vForce1 + (fabs(vForce1) * fvGainSpec + fvOffsetSpec);
                        
                        int measureDlogId(vRng * 100 + 100);
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ refChan,
                            /* value    */ meterMeasure1,
                            /* expected */ vForce1,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce1 << "V Diff ADC Measure " << rangeName[vRng] << " Range";
                        double Vcm = (vForce1 - 0) / 2;
                        expectdValue = 0 - vForce1;
                        loLim = expectdValue - (fabs(vForce1) * mvdGainSpec + mvdOffsetSpec) - (fabs(vForce1) * fvGainSpec + fvOffsetSpec) - (fabs(Vcm)*mvdVcmSpec);
                        hiLim = expectdValue + (fabs(vForce1) * mvdGainSpec + mvdOffsetSpec) + (fabs(vForce1) * fvGainSpec + fvOffsetSpec) + (fabs(Vcm)*mvdVcmSpec);
                        
                        measureDlogId += 10;
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId,
                            /* utl_IPinML*/ refiPins,
                            /* FloatS1D  */ dvmMeasureV1M1D[SITE_1],
                            /* expected  */ expectdValue,
                            /* loLim     */ loLim,
                            /* hiLim     */ hiLim,
                            /* scaling   */ DCV::DLOG_SCALE_NONE,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ measureDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR
                            );
                        
                        //negative side voltage(V2)
                        VI.ForceV(srcPin, vForce2);
                        VI.ClearMeasurements(diffPins+refPins);
                        VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                        VI.SetAccuracy(refPins, accuracyMode[vRng]); 
                        VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        // The API is only available for VI100 boards in the DiffMV tests.
                        VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);
#ifdef DEBUG_DELAY
                        Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                        if(useStartMeasure) {
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                        }
                        g_dcv_meter->make_meter_measurement(meterMeasure2);
#if 0 
                        // Clear the OVF_UNF bit
                        for (Core::SegmentRsrcIter segItr(diffiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(DIG_MV_DATA, 0x80000000);
                            //std::cout << "DIG_MV_DATA: " << std::hex << reg.read(DIG_MV_DATA) << std::dec << std::endl;
                        }
#endif

                        if(useStartMeasure) {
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
                        measureDlogMsg << "Force " << vForce2 << "V DMM Measure " << rangeName[vRng] << " Range";
                        if(VI100_DcvUtil::isSim()) {
                            meterMeasure2 = vForce2;
                            dvmMeasureV2M1D[SITE_1] = -vForce2;
                            expectdValue = vForce2;
                        }
                        
                        loLim = vForce2 - (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                        hiLim = vForce2 + (fabs(vForce2) * fvGainSpec + fvOffsetSpec);
                        
                        measureDlogId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureDlogId,
                            /* slot     */ slot,
                            /* chan     */ refChan,
                            /* value    */ meterMeasure2,
                            /* expected */ vForce2,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ measureDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        measureDlogMsg.str("");
                        measureDlogMsg << "Force " << vForce2 << "V Diff ADC Measure " << rangeName[vRng] << " Range";
                        Vcm = (vForce2 - 0) / 2;
                        expectdValue = 0 - vForce2;
                        loLim = expectdValue - (fabs(vForce2) * mvdGainSpec + mvdOffsetSpec) - (fabs(vForce2) * fvGainSpec + fvOffsetSpec) - (fabs(Vcm)*mvdVcmSpec);
                        hiLim = expectdValue + (fabs(vForce2) * mvdGainSpec + mvdOffsetSpec) + (fabs(vForce2) * fvGainSpec + fvOffsetSpec) + (fabs(Vcm)*mvdVcmSpec);
                        measureDlogId += 10; 
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId,
                            /* utl_IPinML*/ refiPins,
                            /* FloatS1D  */ dvmMeasureV2M1D[SITE_1],
                            /* expected  */ expectdValue,
                            /* loLim     */ loLim,
                            /* hiLim     */ hiLim,
                            /* scaling   */ DCV::DLOG_SCALE_NONE,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ measureDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR
                            );
                        
                        // Debug dlog for 0V test point
                        // Skip for 3V Unipolar range to avoid underflow errors
                        if ((verbose > 0) && (vRng != 0)) {
                            //0 voltage(V2)
                            VI.ForceV(srcPin, vForce3);
                            VI.ClearMeasurements(diffPins+refPins);
                            VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                            VI.SetAccuracy(refPins, accuracyMode[vRng]);
                            //VI.SetMeasureVRange(refPins, VI100_DcvUtil::MVDRanges[vRng], VI_MEASURE_VDIFF);       
                            VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);                                                                                                                                           
    
#ifdef DEBUG_DELAY
                            Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                            if(useStartMeasure)
                                VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                            g_dcv_meter->make_meter_measurement(meterMeasure3);
#if 0
                            // Clear the OVF_UNF bit
                            for (Core::SegmentRsrcIter segItr(diffiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                                reg.setResource(*segItr);
                                reg.write(DIG_MV_DATA, 0x80000000);
                                //std::cout << "DIG_MV_DATA: " << std::hex << reg.read(DIG_MV_DATA) << std::dec << std::endl;
                            }
#endif
    
                            if(useStartMeasure) {
                                VI.ReadMeasureAverage(diffPins, dvmMeasureV3M1D, simM);
                            }
                            else {
                                if (verbose == 2) {
                                    std::cout << "diffPins: " << diffPins << std::endl;
                                    std::cout << "refPins: " << refPins << std::endl;
                                }
                                VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV3M1D, simM);
                            }

                            measureDlogMsg.str("");
                            measureDlogMsg << "Force " << vForce3 << "V DMM Measure " << rangeName[vRng] << " Range";
                            if(VI100_DcvUtil::isSim()) {
                                meterMeasure3 = vForce3;
                                dvmMeasureV3M1D[SITE_1] = vForce3;
                                expectdValue = vForce3;
                            }
  
                            if (vForce3 >= 0) {
                                loLim = vForce3 - (vForce2 * tolerance);
                                hiLim =  vForce3 + (vForce2 * tolerance);
                            }
                            else {
                                loLim = vForce3 + (vForce2 * tolerance);
                                hiLim =  vForce3 - (vForce2 * tolerance);
                            }


                            measureDlogId += 10;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ refChan,
                                /* value    */ meterMeasure3,
                                /* expected */ vForce3,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
  
                            measureDlogMsg.str("");
                            measureDlogMsg << "Force " << vForce3 << "V Diff ADC Measure " << rangeName[vRng] << " Range";
                            //Vcm = (vForce2 - 0) / 2;
                            //expectdValue = vForce2 - 0;
                            expectdValue = 0 - vForce3;
                            if (expectdValue >= 0) {
                                loLim = expectdValue - (vForce2 * tolerance);
                                hiLim =  expectdValue + (vForce2 * tolerance);
                            }
                            else {
                                loLim = expectdValue + (expectdValue * tolerance);
                                hiLim =  expectdValue - (expectdValue * tolerance);
                            }
                            measureDlogId += 10; 
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ refiPins,
                                /* FloatS1D  */ dvmMeasureV3M1D[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_NONE,
                                /* units     */ DCV::DLOG_UNIT_VOLT,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                        } //if extraDlog

                        int pinIdx(0);
                        for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                            int refChan = ((*pinItr).GetBoardChannel()) + 1;
                            bool dvmTestPassed = true;
                            //calculate gain
                            //double gain = (meterMeasure1 - meterMeasure2) / (dvmMeasureV1M1D[SITE_1][pinIdx] - dvmMeasureV2M1D[SITE_1][pinIdx]);
                            // DMM Measurement needs to be inverted
                            double gain = (-meterMeasure1 - (-meterMeasure2)) / (dvmMeasureV1M1D[SITE_1][pinIdx] - dvmMeasureV2M1D[SITE_1][pinIdx]);
                            double offset = -meterMeasure1 - dvmMeasureV1M1D[SITE_1][pinIdx] * gain;
                            //offset = dvmMeasureV3M1D[SITE_1][pinIdx];
        
                            std::stringstream offsetDlogMsg;
                            offsetDlogMsg << "MVD Offset " << rangeName[vRng] << " Range";
                            
                            std::stringstream gainDlogMsg;
                            gainDlogMsg << "MVD Gain " << rangeName[vRng] << " Range";
                            
                            double vexpect = 0.0;
                            double loLim  = -mvdOffsetSpec;
                            double hiLim  = mvdOffsetSpec;
                            int const offsetDlogId(100000 + vRng * 100 + 100);
                            int const gainDlogId(100000 + vRng * 10000 + 10000);
                            //int const measureDlogId(vRng);
                            
                            //Offset
                            dvmTestPassed &= GenericDlog::DLog(
                                /* testID   */ offsetDlogId,
                                /* slot     */ slot,
                                /* chan     */ refChan,
                                /* value    */ offset,
                                /* expected */ vexpect,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ offsetDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            vexpect = 1.0;
                            loLim = vexpect - (vexpect * mvdGainSpec);
                            hiLim = vexpect + (vexpect * mvdGainSpec);
                            //Gain
                            dvmTestPassed &= GenericDlog::DLog(
                                /* testID   */ gainDlogId,
                                /* slot     */ slot,
                                /* chan     */ refChan,
                                /* value    */ gain,
                                /* expected */ vexpect,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_GAIN,
                                /* comment  */ gainDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            //write gain and offset into register     
                            if(dvmTestPassed) {
                                calData.adc.diffmv.accessElement()[vRng][refChan-1].setD(offset, 0);
                                calData.adc.diffmv.accessElement()[vRng][refChan-1].setD(gain, 1);
                            }
                            testPassed &= dvmTestPassed;
                        }
                        VI.ForceV(viAPins, 0.0);                        
                        Cosmos::MicroSecDelay::wait(30000);//3ms delay                        
                        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
                        // TODO: Temporarily skipped for issue coming out of 3V Uniploar range
                        VI100_DcvUtil::SafeMode(viAiPins);
                        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                        VI.SetClampsI(srcPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r500nA);

                        // Connect segment switch, execute per segment
                        VI100_DcvUtil::ConnectSegmentCalSwitches(diffiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
                        VI100_DcvUtil::ConnectKelvinSwitches(diffiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectKelvinSwitches(refiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    }
                } // for diffMV range loop
                if(enableGuard)
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS | VI100_DcvUtil::GUARD, VI100_DcvUtil::DISCONNECT);
                else
                    VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
            }
        }
        if(dcvMode == DCV::checker) {
            int numTestPoints(3);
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
                    if (slot == pinSlot && (pinChan/16 == seg))
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    else if (slot == pinSlot && (pinChan/16 == seg))
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                }
                utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration
                VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                for(unsigned int vRng = 0; vRng < PHX_VI100::MAX_DIFFMV_RANGES; ++vRng) {
                    if((selectDiffMVRange != 0) && (vRng+1 != selectDiffMVRange))
                        continue;
                    for(int posneg = 0; posneg < 2; posneg++) {
                        for(int tp = 0; tp < numTestPoints; tp++) {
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
                                FloatM1D dvmMeasureV1M1D(diffPins.GetNumPins());
                                
                                double testPointMax = chkPoints[vRng][1];
                                double testPointMin = chkPoints[vRng][0];

                                double interval = (testPointMax - testPointMin) / (numTestPoints -1);
                                double vForce1(0.0);
                                double vForce2(0.0);
                                double testpoint = testPointMax - tp * interval;
                                if (testpoint <= 0 && vRng == 0) // skip 0 points at 3V unipolar
                                    continue;
                                
                                if(testpoint < 0 && posneg == 0) {
                                    vForce1 = posnegVoltage[posneg];
                                    vForce2 = posnegVoltage[posneg] + testpoint;
                                }
                                else if(testpoint > 0 && posneg == 0) {
                                    vForce1 = posnegVoltage[posneg] - testpoint;
                                    vForce2 = posnegVoltage[posneg];
                                }
                                else if(testpoint < 0 && posneg == 1) {
                                    vForce1 = posnegVoltage[posneg] - testpoint;
                                    vForce2 = posnegVoltage[posneg];
                                }
                                else if(testpoint > 0 && posneg == 1) {
                                    vForce1 = posnegVoltage[posneg];
                                    vForce2 = posnegVoltage[posneg] + testpoint;
                                }
                                else {
                                    vForce1 = posnegVoltage[posneg];
                                    vForce2 = posnegVoltage[posneg];
                                }
                                
                                double expectValue = vForce2 - vForce1;
                                FloatM simM = (float) expectValue;
                            
                                VI.ForceV(refPins, vForce1, 5);//CH1, CH3...  or CH2, CH4...
                                VI.ForceV(diffPins, vForce2, 5);//CH2, CH4...  or CH3, CH5...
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
                                    VI.ReadMeasureAverage(diffPins, dvmMeasureV1M1D, simM);
                                }
                                else {
                                    //std::cout << "diffPins: " << diffPins << std::endl;
                                    //std::cout << "refPins: " << refPins << std::endl;
                                    VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV1M1D, simM);
                                }
                                double loLim  = 0.0;
                                double hiLim  = 0.0;
                                double dummyVar(0.0);
                                double TpDMVRangePercentLimit(0.0);
                                double TpDMVRangeOffsetLimit(0.0);
                                double TpDMVRangeVcmLimit(0.0);
                                
                                stringstream limitName;
                                limitName << "DVM_GainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, TpDMVRangePercentLimit, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "DVM_OffsetSpec_" << VI100_DcvUtil::MVDRanges[vRng] << "V";
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, TpDMVRangeOffsetLimit, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "DVM_VcmSpec";
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, TpDMVRangeVcmLimit, 0.0, 0.0, 0.0);
                                double tolerance(0.08);
                                DiagSupportLib::GetTaskLimits("DVM_Tolerance", dummyVar, dummyVar, tolerance, 0.0, 0.0, 0.0);

                                double offset(60e-3);
                                DiagSupportLib::GetTaskLimits("DVM_Offset", dummyVar, dummyVar, offset, 0.0, 0.0, 0.0);
                                loLim = expectValue - (fabs(vForce1) * tolerance) - (fabs(vForce2) * tolerance) - (fabs(expectValue) * tolerance) - offset;
                                hiLim = expectValue + (fabs(vForce1) * tolerance) + (fabs(vForce2) * tolerance) + (fabs(expectValue) * tolerance) + offset;
                                std::stringstream measureDlogMsg;
                                
                                if(VI100_DcvUtil::isSim())
                                    dvmMeasureV1M1D[SITE_1] = vForce2 - vForce1;
                                int pinIdx(0);
                                for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                                    int slot = (*pinItr).GetBoardSlot();
                                    int diffChan = ((*pinItr).GetBoardChannel()) + 1;
                                    int measureDlogId(vRng * 10000 + 10000 + posneg * 1000 + tp * 100);
                                    measureDlogMsg.str("");
                                    measureDlogMsg << "FV_Ch" << diffChan - 1 << " " << vForce1 << "V FV_Ch" << diffChan << " " << vForce2 << "V Diff ADC " << rangeName[vRng] << " Range";
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ measureDlogId,
                                        /* slot     */ slot,
                                        /* chan     */ diffChan,
                                        /* value    */ dvmMeasureV1M1D[SITE_1][pinIdx],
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
                        }
                        VI.ForceV(viAPins, 0.0);
                        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
                    }
                }
            }
        }
        if(dcvMode == DCV::verify) {
            int numTestPoints(5);
            bool doPlots(false);                
            DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
            DiagSupportLib::GetCharParameter("PlotData", doPlots);            

            for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
                int slot = (*slotItr).GetBoardSlot();
                PinML msrPins;
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                    int pinSlot = (*pinItr).GetBoardSlot();
                    if (slot == pinSlot) {
                        msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                }
                utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration

                // Plot data setup
                int numOfPins = msrPins.GetNumPins();
                FloatS3D dmmPlot(3, numOfPins+3, numTestPoints);
                FloatS3D mvdErrorPlot(3, numOfPins+3, numTestPoints);
                FloatS3D adcPlot(3, numOfPins+3, numTestPoints);
    
                PinML diffPins;
                PinML refPins;
                utl_IPinML diffiPins;
                utl_IPinML refiPins;
                PinML chABPairPins;
                utl_IPinML chABPairiPins;
    
                VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);

                for(unsigned int vRng = 0; vRng < PHX_VI100::MAX_DIFFMV_RANGES; ++vRng) {
                    //if((selectDiffMVRange != 0) && (VI100_DcvUtil::MVDRanges[vRng] != selectDiffMVRange))
                    if((selectDiffMVRange != 0) && (vRng+1 != selectDiffMVRange))
                        continue;
                    double meterMeasure = 0.0;
                    
                    double dummyVar(0.0);
                    double TpDMVRangePercentLimit(0.0);
                    double TpDMVRangeOffsetLimit(0.0);
                    double TpDMVRangeVcmLimit(0.0);
                    double FVGainSpec(0.0);
                    double FVOffsetSpec(0.0);
                    
                    stringstream limitName;
                    limitName << "DVM_GainSpec" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, TpDMVRangePercentLimit, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "DVM_OffsetSpec_" << VI100_DcvUtil::MVDRanges[vRng] << "V";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, TpDMVRangeOffsetLimit, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "DVM_VcmSpec";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, TpDMVRangeVcmLimit, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "FvGainSpec_6months";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, FVGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "FvOffsetSpec_5V_6months";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, FVOffsetSpec, 0.0, 0.0, 0.0);

                    for(int forceCh = 0; forceCh < numOfPins - 1; ++forceCh) {
                        chABPairPins = msrPins[forceCh] + msrPins[forceCh + 1];
                        utl_IPinML chABPairiPins(UTL_GetInternalPinML(chABPairPins));
                        int diffChan(0);
                        int refChan(0);
                        for(unsigned int swapABCh = 0; swapABCh < 2; ++swapABCh) {
                          std::string forceChComment;
                            if(swapABCh == 0) {
                                diffPins = msrPins[forceCh + 1];
                                refPins = msrPins[forceCh];
                                diffiPins = UTL_GetInternalPinML(diffPins);
                                refiPins = UTL_GetInternalPinML(refPins);
                                for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr)
                                    diffChan = (*pinItr).GetBoardChannel() + 1;
                                for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr)
                                    refChan = (*pinItr).GetBoardChannel() + 1;
                                if(refChan == 16)
                                    continue;
                                forceChComment = "CH A ";
                            }
                            else if(swapABCh == 1) {
                                diffPins = msrPins[forceCh];
                                refPins = msrPins[forceCh + 1];
                                diffiPins = UTL_GetInternalPinML(diffPins);
                                refiPins = UTL_GetInternalPinML(refPins);
                                for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr)
                                    diffChan = (*pinItr).GetBoardChannel() + 1;
                                for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr)
                                    refChan = (*pinItr).GetBoardChannel() + 1;
                                if(refChan == 17)
                                    continue;
                                forceChComment = "CH B ";
                            }
                            if(fabs(diffChan - refChan) != 1)
                                continue;
                            if(diffPins.GetNumPins() == 0 || refPins.GetNumPins() == 0)
                                continue;
                                
                            double vForce = vrfNewPoints[vRng][0];
                            double loLim(0.0);
                            double hiLim(0.0);
                            
                            FloatM1D dvmMeasureVM1D(refPins.GetNumPins());
                            FloatM simM = (float) vForce;

                            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                            VI.SetClampsI(refPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(refPins, VI100_DcvUtil::r500nA);
                            
                            VI100_DcvUtil::ConnectSegmentCalSwitches(chABPairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(refiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(refiPins, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);
                            VI.SetMeasureSamples(msrPins, diffSamples);
                            
                            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                            VI.SetMeasureVRange(msrPins, VI100_DcvUtil::r10V);     
                            VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            VI.ClearMeasurements(diffPins+refPins);
                            // The API is only available for VI100 boards in the DiffMV tests.
                            VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);
                            //chA setting
                            VI.ForceV(refPins, 0.0);
                            VI.SetClampsI(refPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(refPins, selectIRange);
                            VI.SetClampsI(refPins, selectIRange, -selectIRange);
                            VI.SetBandwidth(refPins, VI100_DcvUtil::BW20k);
                            
                            //chB setting
                            VI.ForceV(diffPins, 0.0);
                            VI.SetClampsI(diffPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(diffPins, selectIRange);
                            VI.SetClampsI(diffPins, selectIRange, -selectIRange);
                            VI.SetBandwidth(diffPins, VI100_DcvUtil::BW20k);
                            VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                            VI.SetAccuracy(refPins, accuracyMode[vRng]);
                            
                            
                            double testPointMax = vrfNewPoints[vRng][1];
                            double testPointMin = vrfNewPoints[vRng][0];
                            if(swapABCh == 0 && vRng == 0) {
                                testPointMax = -vrfNewPoints[vRng][1];
                                testPointMin = -vrfNewPoints[vRng][0];
                            }
                            double interval = (testPointMax - testPointMin) / (numTestPoints -1);
                            for(int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                                vForce = testPointMin + testPoint * interval;
                                VI.ForceV(refPins, vForce);
                                VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                                Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                                if(useStartMeasure) {
                                    VI.ClearMeasurements(diffPins+refPins);                                    
                                    VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                                }
                                g_dcv_meter->make_meter_measurement(meterMeasure);
                                
                                if(useStartMeasure) {
                                    VI.ReadMeasureAverage(diffPins, dvmMeasureVM1D, simM);
                                }
                                else {
                                    if (verbose == 2) {
                                        std::cout << "diffPins: " << diffPins << std::endl;
                                        std::cout << "refPins: " << refPins << std::endl;
                                    }
                                    VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureVM1D, simM);
                                }
                                double expectdValue(0.0);
                                std::stringstream measureDlogMsg;
                                measureDlogMsg << forceChComment << "Force " << vForce << "V DMM Measure " << rangeName[vRng] << " Range";
                                if(VI100_DcvUtil::isSim()) {
                                    meterMeasure = vForce;
                                    dvmMeasureVM1D[SITE_1] = 0 - vForce;
                                }
                                expectdValue = vForce;
                                loLim = expectdValue - (fabs(expectdValue) * (FVGainSpec) + (FVOffsetSpec));
                                hiLim = expectdValue + (fabs(expectdValue) * (FVGainSpec) + (FVOffsetSpec));
                                
                                int measureDlogId(10000 * testPoint + 10000 + swapABCh * 1000 + 1000 + vRng * 100 + 100);
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measureDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ refChan,
                                    /* value    */ meterMeasure,
                                    /* expected */ expectdValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ measureDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);

                                if (doPlots) {
                                    dmmPlot[vRng][1][testPoint] = vForce - (loLim);
                                    dmmPlot[vRng][2][testPoint] = vForce - (hiLim) ;
                                    dmmPlot[vRng][forceCh+3][testPoint] = vForce - (meterMeasure);
                                    if (forceCh == 0) {
                                        // Program X-Axis
                                        dmmPlot[vRng][0][testPoint] = vForce;
                                        adcPlot[vRng][0][testPoint] = vForce;
                                        mvdErrorPlot[vRng][0][testPoint] = vForce;
                                    }
                                }// if do plots
                                    
                                measureDlogMsg.str("");
                                measureDlogMsg << forceChComment << "Force " << vForce << "V Diff ADC Measure " << rangeName[vRng] << " Range";
                                expectdValue = 0 - vForce;
                                double Vcm = (vForce - 0.0)/2.0;
                                
                                loLim = expectdValue - (fabs(expectdValue) * (TpDMVRangePercentLimit+FVGainSpec) + (TpDMVRangeOffsetLimit+FVOffsetSpec) + (TpDMVRangeVcmLimit * fabs(Vcm)));
                                hiLim = expectdValue + (fabs(expectdValue) * (TpDMVRangePercentLimit+FVGainSpec) + (TpDMVRangeOffsetLimit+FVOffsetSpec) + (TpDMVRangeVcmLimit * fabs(Vcm)));
                                
                                measureDlogId += 10;
                                testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ refiPins,
                                    /* FloatS1D  */ dvmMeasureVM1D[SITE_1],
                                    /* expected  */ expectdValue,
                                    /* loLim     */ loLim,
                                    /* hiLim     */ hiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_NONE,
                                    /* units     */ DCV::DLOG_UNIT_VOLT,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                
                                if (doPlots) {
                                    adcPlot[vRng][1][testPoint] = vForce - (-loLim);
                                    adcPlot[vRng][2][testPoint] = vForce - (-hiLim);
                                    adcPlot[vRng][forceCh+3][testPoint] = vForce - (-dvmMeasureVM1D[SITE_1][0]);
                                } // if do plots
                                
                                double deviation(0.0);
                                deviation = -meterMeasure - dvmMeasureVM1D[SITE_1][0];
                                expectdValue = 0 - vForce;
                                loLim = expectdValue - (fabs(expectdValue) * TpDMVRangePercentLimit + TpDMVRangeOffsetLimit + (TpDMVRangeVcmLimit * fabs(Vcm)));
                                hiLim = expectdValue + (fabs(expectdValue) * TpDMVRangePercentLimit + TpDMVRangeOffsetLimit + (TpDMVRangeVcmLimit * fabs(Vcm)));
                                loLim += vForce;
                                hiLim += vForce;
                                measureDlogMsg.str("");
                                measureDlogMsg << forceChComment << "Force " << vForce << "V Diff ADC Measure " << rangeName[vRng] << " Range Error";
                                measureDlogId += 10;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measureDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ refChan,
                                    /* value    */ deviation,
                                    /* expected */ 0,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ measureDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                            
                                if (doPlots) {
                                    mvdErrorPlot[vRng][1][testPoint] = loLim;
                                    mvdErrorPlot[vRng][2][testPoint] = hiLim ;
                                    mvdErrorPlot[vRng][forceCh+3][testPoint] = deviation;
                                } // if do plots

                            } // tp loop
                            VI.ForceV(viAPins, 0.0);
                            VI.Gate(viAPins, VI_GATE_OFF_LOZ);
                            Cosmos::MicroSecDelay::wait(3000);//3ms delay
                            VI100_DcvUtil::SafeMode(viAiPins);
                            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                            VI.SetClampsI(refPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetMeasureIRange(refPins, VI100_DcvUtil::r500nA);

                            VI100_DcvUtil::ConnectSegmentCalSwitches(chABPairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(refiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(refiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(diffiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                        } // swap loop
                    } // force ch loop
                }
                VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
                if (doPlots) {
                    const Core::Resource gRsrc(msriPins.GetFilteredTesterBusResource());
                    int slot = gRsrc.getFirstResourceItem().getSlotId();                  
#if 0
                    // Get VI100 SN
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    if (instr) {
                        if (verbose) std::cout << "VI100 Info: " << (*instr) << std::endl;
                    }
                    else {
                        std::cout << "Error: VI100 Not Found on slot " << slot 
                          << ". The correct SN will not be appended to the filenames" << std::endl;
                    }
#endif  

                    for (int vRng(0); vRng < 3; ++vRng) {
                        if((selectDiffMVRange != 0) && (vRng+1 != selectDiffMVRange))                      
                            continue;

                        std::stringstream outFileName;
                        std::string chanNum;                
                        outFileName << "/tmp/" << "/DMM_"  << MvdRangeName[vRng] << "_Range";
                        StringS1D headers(numOfPins+3);
                        headers[0] = "FV (V)";
                        headers[1] = "LoLim";
                        headers[2] = "HiLim";

                        int chanOffset(3);
                        for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr, ++chanOffset) {
                            int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                            chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
                            headers[chanOffset] = chanNum.c_str();
                        }
                      
                        double dmmYaxis(0.0);
                        double dvmYaxis(0.0);
                        double errYaxix(0.0);
                        if(vRng == 2) {//6V
                            dmmYaxis = dmm6VYaxis;
                            dvmYaxis = dvm6VYaxis;
                            errYaxix = err6VYaxis;
                        }
                        else {
                            dmmYaxis = dmm3VYaxis;
                            dvmYaxis = dvm3VYaxis;
                            errYaxix = err3VYaxis;
                        }
  
                        // Plot FV Error
                        VI100_DcvUtil::WriteSVArray(dmmPlot[vRng], headers, outFileName.str(), "\t");                
                        std::string cmd = VI100_DcvUtil::composePlotCmd(dmmPlot[vRng], outFileName.str(), 0 /*lines*/, headers);
                        std::ostringstream buff;
                        buff << "DMM " <<  MvdRangeName[vRng] << " Range";
                        VI100_DcvUtil::xyPlot(cmd.c_str(),
                            outFileName.str().c_str(),
                            "FV (V)",          // x-axis label
                            "FV - DMM",               // y-axis label
                            buff.str().c_str(),  // title
                            false,            // logarithmic scale for X
                            false,           // logarithmic scale for Y
                            0,        // X-min
                            0,    // X-max
                            -dmmYaxis,      // Y-min
                            dmmYaxis,      // Y-Max
                            "",             // Y2 label
                            false,          // noPersist
                            0,             // Y2-min
                            0,             // Y2-max
                            true,          //Autoscale X
                            false);         // Autoscale Y
  
                        // Plot MVD Error
                        outFileName.str("");
                        outFileName << "/tmp/" << "/MVD_Error" << "_" <<  MvdRangeName[vRng] << "_Range";
                        VI100_DcvUtil::WriteSVArray(mvdErrorPlot[vRng], headers, outFileName.str(), "\t");                
                        cmd.clear();
                        cmd = VI100_DcvUtil::composePlotCmd(mvdErrorPlot[vRng], outFileName.str(), 0 /*lines*/, headers);
                        buff.str("");                    
                        buff << "MVD Error " <<  MvdRangeName[vRng] << " Range";
                        VI100_DcvUtil::xyPlot(cmd.c_str(),
                            outFileName.str().c_str(),
                            "FV (V)",          // x-axis label
                            "DMM - ADC", // y-axis label
                            buff.str().c_str(),  // title
                            false,            // logarithmic scale for X
                            false,           // logarithmic scale for Y
                            0,        // X-min
                            0,    // X-max
                            -errYaxix,      // Y-min
                            errYaxix,      // Y-Max
                            "",             // Y2 label
                            false,          // noPersist
                            0,             // Y2-min
                            0,             // Y2-max
                            true,          //Autoscale X
                            false);         // Autoscale Y
  
                        // Plot ADC Measurements
                        outFileName.str("");
                        outFileName << "/tmp/" << "/ADC" << "_" <<  MvdRangeName[vRng] << "_Range";
                        VI100_DcvUtil::WriteSVArray(adcPlot[vRng], headers, outFileName.str(), "\t");                
                        cmd.clear();
                        cmd = VI100_DcvUtil::composePlotCmd(adcPlot[vRng], outFileName.str(), 0 /*lines*/, headers);
                        buff.str("");                    
                        buff << "Diff ADC MV " << MvdRangeName[vRng] << " Range";;
                        VI100_DcvUtil::xyPlot(cmd.c_str(),
                            outFileName.str().c_str(),
                            "FV (V)",          // x-axis label
                            "FV - ADC",         // y-axis label
                            buff.str().c_str(),  // title
                            false,            // logarithmic scale for X
                            false,           // logarithmic scale for Y
                            0,        // X-min
                            0,    // X-max
                            -dvmYaxis,      // Y-min
                            dvmYaxis,      // Y-Max
                            "",             // Y2 label
                            false,          // noPersist
                            0,             // Y2-min
                            0,             // Y2-max
                            true,          //Autoscale X
                            false);         // Autoscale Y
                    } // for vRng loop
                } // if doPlots
            } // slot iter
        } // verify
        if(dcvMode == DCV::calibrate || dcvMode == DCV::verify)
            VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
        
        if(dcvMode != DCV::checker) {
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(thcSlotNum);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
            if(enableGuard && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG", false);
            if(enableThctlGuardGnd && dcvMode == DCV::calibrate)
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND", false);
        }
    } // cage Itr
    if (dcvMode == DCV::calibrate){
        // Write calData to Hw
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.adc.diffmv.writeDataToHw(hwc);
            }
        }
    }
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltage::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
