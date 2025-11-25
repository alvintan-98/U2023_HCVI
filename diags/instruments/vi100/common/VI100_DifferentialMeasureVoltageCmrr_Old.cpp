/*************************************************************************\
* (c) Copyright 2021-2021, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DifferentialMeasureVoltageCmrr_Old.cpp
//
// Purpose:
// Differential Measure Voltage Cmrr calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltageCmrr_Old.h"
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


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltageCmrr_Old::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    double const calPoints[2][2] = {
        {  9,    -9 },
        { 90, -40.5 },
    };
    
    double const fvRng[2] = { VI100_DcvUtil::r10V, VI100_DcvUtil::r100V };
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOnePerSlotPins, viOnePerSlotiPins, 1);
    if(viOnePerSlotPins.GetNumPins() == 0) {
        std::cout << std::endl << "Please select all pins for this task." << std::endl << std::endl;
    }

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int dcvMode = 0;
    double selectIRange = 0.0;
    int diffSamples = 256;
    double selectDiffMVRange = 0.0;
    int useStartMeasure = 0;
    double selectBWRange = 20000;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);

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
    VI.EnableAutomaticRails(viAPins);
    //Initialize the VI100
    VI.Initialize(viAPins);
    std::string rangeName[3] = { "bi-polar 3V", "uni-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_LOW, VI_ACCURACY_HIGH, VI_ACCURACY_HIGH};

    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, diffSamples);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
    VI.SetMeasureIRange(viAPins, selectIRange);
    VI.SetClampsI(viAPins, selectIRange, -selectIRange);
    
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        int slot = (*slotItr).GetBoardSlot();
        PinML msrPins;
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int pinSlot = (*pinItr).GetBoardSlot();
            if (slot == pinSlot) {
                msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            }
        }
        if(msrPins.GetNumPins() != (PHX_VI100::MAX_CHANNELS_PER_BOARD_16 / 2)) {// TODO wait for driver team modification
            std::cout << std::endl << "Please select all pins for this task." << std::endl << std::endl;
            continue;
        }
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
        
        utl_IPinML msriPins(UTL_GetInternalPinML(msrPins));
        PinML diffPins;
        PinML refPins;
        utl_IPinML diffiPins;
        utl_IPinML refiPins;
        for(int fvRngIdx = 0; fvRngIdx < 2; fvRngIdx++) {
            for(int diffVRng = 0; diffVRng < 3; diffVRng++) {
                if((selectDiffMVRange != 0) && (VI100_DcvUtil::MVDRanges[diffVRng] != selectDiffMVRange))
                    continue;
                for(unsigned int oddeven = 0; oddeven < 2; ++oddeven) {
                    if(oddeven == 0)
                        VI100_DcvUtil::GetOddToEvenDiffRefPins(msriPins, diffPins, refPins, diffiPins, refiPins);
                    else if(oddeven == 1)
                        VI100_DcvUtil::GetEvenToOddDiffRefPins(msriPins, diffPins, refPins, diffiPins, refiPins);
                        
                    double vForce1 = calPoints[fvRngIdx][0];
                    double vForce2 = calPoints[fvRngIdx][1];
                    FloatM1D dvmMeasureV1M1D(diffPins.GetNumPins());
                    FloatM1D dvmMeasureV2M1D(diffPins.GetNumPins());
                    FloatM simM = (float) vForce1;
                    //positive side voltage(V1)
                    VI.ForceV(msrPins, vForce1, fvRng[fvRngIdx]);
                    
                    VI.ClearMeasurements(diffPins);
                    VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                    VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
                    VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    if(useStartMeasure) {
                        VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);//TODO ch1-32
                        VI.ReadMeasureAverage(diffPins, dvmMeasureV1M1D, simM);
                    }
                    else {
                        VI.SetMeasureVRange(diffPins, VI100_DcvUtil::MVDRanges[diffVRng]);
                        VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV1M1D, simM);
                    }
                    
                    double expectdValue(0.0);
                    std::stringstream measureDlogMsg;
                    measureDlogMsg << "Force " << vForce1 << "V Diff ADC Measure " << rangeName[diffVRng] << " Range";
                    if(VI100_DcvUtil::isSim()) {
                        dvmMeasureV1M1D[SITE_1] = 0;
                        expectdValue = 0;
                    }
                    double loLim(0.0);
                    double hiLim(0.0);
                    stringstream limitName;
                    limitName << "DVM_VcmSpec";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectdValue, loLim, hiLim, 0.0, 0.0, 0.0);
                    int measureDlogId(fvRngIdx * 10000 + 10000 + diffVRng * 100 + 100);
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ diffiPins,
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
                    VI.ForceV(msrPins, vForce2);
                    VI.ClearMeasurements(diffPins);
                    VI.SetAccuracy(diffPins, accuracyMode[diffVRng]);
                    VI.SetAccuracy(refPins, accuracyMode[diffVRng]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    if(useStartMeasure) {
                        VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[diffVRng], diffSamples, UTL_VOID);
                        VI.ReadMeasureAverage(diffPins, dvmMeasureV2M1D, simM);
                    }
                    else {
                        VI.SetMeasureVRange(diffPins, VI100_DcvUtil::MVDRanges[diffVRng]);
                        VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV2M1D, simM);
                    }
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce2 << "V Diff ADC Measure " << rangeName[diffVRng] << " Range";
                    if(VI100_DcvUtil::isSim()) {
                        dvmMeasureV2M1D[SITE_1] = 0;
                        expectdValue = 0;
                    }
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ diffiPins,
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
                    for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                        int diffChan = ((*pinItr).GetBoardChannel()) + 1;
                        bool dvmTestPassed = true;
                        
                        //calculate cme
                        double cme = (vForce1 - vForce2) / (dvmMeasureV1M1D[SITE_1][pinIdx] - dvmMeasureV2M1D[SITE_1][pinIdx]);
    
                        std::stringstream cmeDlogMsg;
                        cmeDlogMsg << "DVM cme " << rangeName[diffVRng] << " Range";

                        stringstream limitName;
                        double vexpect = 0.0;
                        double loLim = 0.0;
                        double hiLim = 0.0;
                        limitName << "DVM_VcmSpec";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        
                        int const cmeDlogId(diffVRng * 100 + 100);
                        if(VI100_DcvUtil::isSim())
                            cme = 1e-9;
                        //cme
                        dvmTestPassed &= GenericDlog::DLog(
                            /* testID   */ cmeDlogId,
                            /* slot     */ slot,
                            /* chan     */ diffChan,
                            /* value    */ cme,
                            /* expected */ vexpect,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ cmeDlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        //write cme into register     
                        if(dvmTestPassed) {
                            if(fvRngIdx == 0)
                                calData.adc.diffmvCmrrL.accessElement()[diffVRng][diffChan-1].setD(cme, 0);
                            else
                                calData.adc.diffmvCmrrH.accessElement()[diffVRng][diffChan-1].setD(cme, 0);
                        }
                        testPassed &= dvmTestPassed;
                    }
                }
            }
            VI.ForceV(viAPins, 0.0);
            VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        }
    }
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
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltageCmrr_Old::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------