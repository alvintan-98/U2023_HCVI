/*************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DifferentialMeasureVoltageSimultaneous.cpp
//
// Purpose:
// Differential Measure Voltage Simultaneous Vrf. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltageSimultaneous.h"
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
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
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

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltageSimultaneous::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    struct dvmStruct
    {
        double dvmRange;
        int dvmRangeIdx;
        int testIdx;
        
        // Constructor
        dvmStruct(
            double dvmRange,
            int dvmRangeIdx,
            int testIdx) :
        dvmRange(dvmRange),
        dvmRangeIdx(dvmRangeIdx),
        testIdx(testIdx)
        {} 
    };
    
    std::vector<dvmStruct> dvmStructs = {
        // dvmRange  dvmRangeIdx  testIdx
        //---------  -----------  -------
        {      3.0,           1,       1 },
        {      6.0,           2,       2 },
    };

    int verbose(0);
    int testIdx(0);
    bool testPassed = true;
    int dcvMode = 0;
    double selectIRange = 0.0;
    int diffSamples = 32767;
    double selectDiffMVRange = 0.0;
    int useStartMeasure = 0;
    double selectBWRange = 20000;
    bool doPlots(false);
    int nplc(1);
    int numTestPoints(5);
    int meterType(1);
    int calInterval(0);
    std::string limName;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("TestIdx", testIdx);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("PlotData", doPlots);
    DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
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
        
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    UTL::PinML viPerSegPins;
    utl_IPinML viPerSegiPins;

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();

    if (nplc == 1)
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3); // NPLC = 1
    else
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4); // NPLC = 10

    g_dcv_meter->SetInputResistance(10.0E+09);
    
    std::string mvdRangeName[3] = {"3VU", "3V", "6V"};
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
          
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        // Connect DMM in MV mode
        g_dcv_meter->ConnectDVMVoltage(thcSlotNum);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
        
        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);
        VI100_DcvUtil::GetOneSpecificPinPerSegment(thisCageiPinML, viPerSegPins, viPerSegiPins, 0);

        VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(viAPins, selectIRange);
        VI.SetClampsI(viAPins, selectIRange, -selectIRange);
        VI.SetBandwidth(viAPins, selectBWRange);
        VI.SetMeasureSamples(viAPins, diffSamples);
        for(auto tp : dvmStructs) {
            if(testIdx != 0 && testIdx != tp.testIdx)
                continue;
            if(selectDiffMVRange !=0 && selectDiffMVRange != VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx])
                continue;
            std::vector<int> slotVec, chanVec, dmmChanVec;
            // Plot data setup
            int numOfSegs = viPerSegPins.GetNumPins();
            FloatS3D dmmPlot(1, numOfSegs+3, numTestPoints);
            FloatS3D mvdErrorPlot(1, numOfSegs*15+3, numTestPoints);
            FloatS3D adcPlot(1, numOfSegs*15+3, numTestPoints);
            int segCount(0);
            for(utl_IPinMLIter segItr = viPerSegiPins.Begin(); !segItr.End(); ++segItr, ++segCount) {
                //std::cout << "segCount: " << segCount << std::endl;
                int slot = (*segItr).GetBoardSlot();
                int chan = (*segItr).GetBoardChannel();
                int seg = chan / 16;
                PinML srcPin = UTL_GetPinMLFromPgid((*segItr).GetPgid());
                //std::cout << "srcPin: " << srcPin << std::endl;
                PinML segPins;
                PinML allDiffPins;
                PinML allRefPins;
                PinML evenPins;
                PinML oddPins;
                PinML evenPinsMinusLastPin;
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                    int pinSlot = (*pinItr).GetBoardSlot();
                    int pinChan = (*pinItr).GetBoardChannel();
                    int pinSeg = pinChan / 16;
                    int pinRel = pinChan % 16;
                    if (slot == pinSlot && seg == pinSeg) {
                        segPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        //std::cout << "segPins: " << segPins << std::endl;
                        
                        if((pinRel + 1) % 2 == 0){
                            evenPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                            if((pinRel + 1) != 16) // Cannot do 16/17 pair
                              evenPinsMinusLastPin += UTL_GetPinMLFromPgid((*pinItr).GetPgid());                            
                        }
                        else
                            oddPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        
                        if((pinRel + 1) != 1) {
                            allDiffPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        }
                        if((pinRel + 1) != 16)
                            allRefPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    }
                }

                PinML oddPinsMinusSrcPin = oddPins - srcPin;
                if(verbose == 2) {
                    std::cout << "allDiffPins: " << allDiffPins << std::endl;
                    std::cout << "allRefPins: " << allRefPins << std::endl;
                    std::cout << "evenPins: " << evenPins << std::endl;
                    std::cout << "oddPins: " << oddPins << std::endl;
                    std::cout << "evenPinsMinusLastPin: " << evenPinsMinusLastPin << std::endl;
                    std::cout << "oddPinsMinusSrcPin: " << oddPinsMinusSrcPin << std::endl;
                }

                utl_IPinML srciPin(UTL_GetInternalPinML(srcPin));
                utl_IPinML segiPins(UTL_GetInternalPinML(segPins));
                utl_IPinML allDiffiPins(UTL_GetInternalPinML(allDiffPins));
                utl_IPinML allRefiPins(UTL_GetInternalPinML(allRefPins));
                utl_IPinML eveniPins(UTL_GetInternalPinML(evenPins));
                utl_IPinML oddiPins(UTL_GetInternalPinML(oddPins));
                utl_IPinML oddiPinsMinusSrcPin(UTL_GetInternalPinML(oddPinsMinusSrcPin));
                utl_IPinML eveniPinsMinusLastPin(UTL_GetInternalPinML(evenPinsMinusLastPin));
                if(segiPins.GetNumPins() != 16)
                    continue;
                slotVec.push_back(slot);
                dmmChanVec.push_back(chan + 1);
                double dummyVar(0.0);
                double DVMGainSpec(0.0);
                double DVMOffsetSpec(0.0);
                double DVMVcmSpec(0.0);
                double FVGainSpec(0.0);
                double FVOffsetSpec(0.0);
                
                stringstream limitName;
                limitName << "DVM_GainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, DVMGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "DVM_OffsetSpec_" << VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx] << "V";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, DVMOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "DVM_VcmSpec";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, DVMVcmSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FvGainSpec_6months";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, FVGainSpec, 0.0, 0.0, 0.0);
                VI100_DcvUtil::SafeMode(segiPins);
                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(segPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(segPins, VI100_DcvUtil::r500nA);

                VI100_DcvUtil::ConnectKelvinSwitches(segiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(segiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(segiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                //source channel
                VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                //even channels
                VI100_DcvUtil::ConnectChannelSwitches(eveniPins, VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                //odd channels - source channel
                VI100_DcvUtil::ConnectChannelSwitches(oddiPinsMinusSrcPin, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                FloatM simM = (float)0.0;
                double meterMeasure = 0.0;

                VI.SetMeasureVRange(segPins, VI100_DcvUtil::r10V);
                VI.SetClampsV(segPins, VI100_DcvUtil::r10V, -VI100_DcvUtil::r10V);
                for(int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                    FloatM1D dvmMeasureVM1D(allDiffiPins.GetNumPins());
                    double vForce = -tp.dvmRange + testPoint * (tp.dvmRange * 2 / (numTestPoints - 1));
                    VI.SetMeasureIRange(srcPin, VI100_DcvUtil::r5mA);
                    VI.ForceV(srcPin, vForce);
                    VI.ForceI(allDiffPins + oddPinsMinusSrcPin, 0.0, VI100_DcvUtil::r500nA);
                    VI.SetMeasureVRange(allRefPins, allDiffPins, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx]);
                    VI.SetMeasureVRange(allDiffPins, allRefPins, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx]);
                    VI.SetAccuracy(allDiffPins, accuracyMode[tp.dvmRangeIdx]);
                    VI.SetAccuracy(allRefPins, accuracyMode[tp.dvmRangeIdx]);
                    VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    VI.ClearMeasurements(segPins);
                    VI.Gate(segPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    if(useStartMeasure) {
                        VI.StartMeasureDiff(allRefPins, allDiffPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx], diffSamples, UTL_VOID);
                    }
                    g_dcv_meter->make_meter_measurement(meterMeasure);
                    if(useStartMeasure) {
                        VI.ReadMeasureAverage(oddPins, dvmMeasureVM1D, simM);
                    }
                    else {
                        VI.MeasureVdiffAverage(allRefPins, allDiffPins, dvmMeasureVM1D, simM);
                    }
                    if (verbose == 2) {
                        std::cout << "oddiPins: " << oddiPins << std::endl;
                        std::cout << "allDiffPins: " << allDiffPins << std::endl;
                        std::cout << "allRefPins: " << allRefPins << std::endl;
                    }
                    double loLim(0.0);
                    double hiLim(0.0);
                    if(VI100_DcvUtil::isSim()) {
                        meterMeasure = vForce;
                        dvmMeasureVM1D[SITE_1] = vForce;
                    }
                    double expectdValue(0.0);
                    std::stringstream measureDlogMsg;
                    measureDlogMsg << "Force " << vForce << "V DMM Measure " << rangeName[tp.dvmRangeIdx] << " Range";
                    expectdValue = vForce;
                    limitName.str("");
                    double VForceRange = fabs(vForce);
                    int fvRangeIdx(0);                    
                    if(VForceRange <= 2.5) {
                        limitName << "FvOffsetSpec_2.5V_6months";
                        fvRangeIdx = 0;
                    }
                    else if(VForceRange <= 5) {
                        limitName << "FvOffsetSpec_5V_6months";
                        fvRangeIdx = 1;
                    }
                    else if(VForceRange <= 10) {
                        limitName << "FvOffsetSpec_10V_6months";
                        fvRangeIdx = 2;
                    }
                    else if(VForceRange <= 25) {
                        limitName << "FvOffsetSpec_25V_6months";
                        fvRangeIdx = 3;
                    }
                    else if(VForceRange <= 50) {
                        limitName << "FvOffsetSpec_50V_6months";
                        fvRangeIdx = 4;
                    }
                    else if(VForceRange <= 100) {
                        limitName << "FvOffsetSpec_100V_6months";
                        fvRangeIdx = 5;
                    }
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, FVOffsetSpec, 0.0, 0.0, 0.0);
                    loLim = expectdValue - (fabs(expectdValue) * (FVGainSpec) + (FVOffsetSpec));
                    hiLim = expectdValue + (fabs(expectdValue) * (FVGainSpec) + (FVOffsetSpec));
                    if (verbose == 1) {
                        std::cout << "vForce: " << vForce << std::endl;
                        std::cout << "FVGainSpec: " << FVGainSpec << std::endl;
                        std::cout << "FVOffsetSpec: " << FVOffsetSpec << std::endl;
                        std::cout << "expectdValue: " << expectdValue << std::endl;
                        std::cout << "loLim: " << loLim << std::endl;
                        std::cout << "hiLim: " << hiLim << std::endl;
                    }
                    int measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx * 10000) + (fvRangeIdx*1000) + (testPoint*100);
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan + 1,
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
                        dmmPlot[0][1][testPoint] = vForce - (loLim);
                        dmmPlot[0][2][testPoint] = vForce - (hiLim) ;
                        dmmPlot[0][3 + segCount][testPoint] = vForce - (meterMeasure);
                        dmmPlot[0][0][testPoint] = vForce;
                        adcPlot[0][0][testPoint] = vForce;
                        mvdErrorPlot[0][0][testPoint] = vForce;
                    }// if do plots
    
                    //odd pins (allRefiPins)
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce << "V Diff ADC Measure " << rangeName[tp.dvmRangeIdx] << " Range";
                    expectdValue = vForce;
                    double Vcm = vForce;
                    
                    loLim = expectdValue - (fabs(expectdValue) * (DVMGainSpec+FVGainSpec) + (DVMOffsetSpec+FVOffsetSpec) + (DVMVcmSpec * fabs(Vcm)));
                    hiLim = expectdValue + (fabs(expectdValue) * (DVMGainSpec+FVGainSpec) + (DVMOffsetSpec+FVOffsetSpec) + (DVMVcmSpec * fabs(Vcm)));
                    
                    measureDlogId += 1;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ oddiPins,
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
                    if(testPoint == 0) {
                        for(utl_IPinMLIter pinItr = oddiPins.Begin(); !pinItr.End(); ++pinItr) {
                            int chan = (*pinItr).GetBoardChannel() + 1;
                            chanVec.push_back(chan);
                        }
                    }
                    if (doPlots) {
                        adcPlot[0][1][testPoint] = vForce - (loLim);
                        adcPlot[0][2][testPoint] = vForce - (hiLim);
                        for(int i = 0; i < oddiPins.GetNumPins(); ++i)
                            adcPlot[0][3 + segCount * 15 + i][testPoint] = vForce - (dvmMeasureVM1D[SITE_1][i]);
                    } // if do plots
                    FloatM1D deviation(allDiffPins.GetNumPins());
                    expectdValue = 0;
                    if(VI100_DcvUtil::isSim())
                        deviation[SITE_1] = expectdValue;
                    else
                        deviation[SITE_1] = meterMeasure - dvmMeasureVM1D[SITE_1];
                    loLim = expectdValue - (fabs(vForce) * DVMGainSpec + DVMOffsetSpec + (DVMVcmSpec * fabs(Vcm)));
                    hiLim = expectdValue + (fabs(vForce) * DVMGainSpec + DVMOffsetSpec + (DVMVcmSpec * fabs(Vcm)));
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce << "V Diff ADC Measure " << rangeName[tp.dvmRangeIdx] << " Range Error";
                    measureDlogId += 1;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ oddiPins,
                        /* FloatS1D  */ deviation[SITE_1],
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
                        mvdErrorPlot[0][1][testPoint] = loLim;
                        mvdErrorPlot[0][2][testPoint] = hiLim ;
                        for(int i = 0; i < oddiPins.GetNumPins(); ++i)
                            mvdErrorPlot[0][3 + segCount * 15 + i][testPoint] = deviation[SITE_1][i];
                    } // if do plots
                    
                    //even pins (allDiffPins)
                    if(useStartMeasure) {
                        VI.ReadMeasureAverage(evenPinsMinusLastPin, dvmMeasureVM1D, simM);
                    }
                    else {
                        VI.MeasureVdiffAverage(allDiffPins, allRefPins, dvmMeasureVM1D, simM);
                    }
                    if(VI100_DcvUtil::isSim())
                        dvmMeasureVM1D[SITE_1] = -vForce;
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce << "V Diff ADC Measure " << rangeName[tp.dvmRangeIdx] << " Range";
                    expectdValue = -vForce;
                    Vcm = vForce;
                    
                    loLim = expectdValue - (fabs(expectdValue) * (DVMGainSpec+FVGainSpec) + (DVMOffsetSpec+FVOffsetSpec) + (DVMVcmSpec * fabs(Vcm)));
                    hiLim = expectdValue + (fabs(expectdValue) * (DVMGainSpec+FVGainSpec) + (DVMOffsetSpec+FVOffsetSpec) + (DVMVcmSpec * fabs(Vcm)));
                    
                    measureDlogId += 1;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ eveniPinsMinusLastPin,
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
                    if(testPoint == 0) {
                        for(utl_IPinMLIter pinItr = eveniPinsMinusLastPin.Begin(); !pinItr.End(); ++pinItr) {
                            int chan = (*pinItr).GetBoardChannel() + 1;
                            chanVec.push_back(chan);
                        }
                    }
                    if (doPlots) {
                        for(int i = 0; i < eveniPinsMinusLastPin.GetNumPins(); ++i)
                            adcPlot[0][3 + segCount * 15 + 8 + i][testPoint] = -vForce - (dvmMeasureVM1D[SITE_1][i]);
                    } // if do plots
                    expectdValue = 0;
                    if(VI100_DcvUtil::isSim())
                        deviation[SITE_1] = expectdValue;
                    else
                        deviation[SITE_1] = -meterMeasure - dvmMeasureVM1D[SITE_1];
                    loLim = expectdValue - (fabs(vForce) * DVMGainSpec + DVMOffsetSpec + (DVMVcmSpec * fabs(Vcm)));
                    hiLim = expectdValue + (fabs(vForce) * DVMGainSpec + DVMOffsetSpec + (DVMVcmSpec * fabs(Vcm)));
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce << "V Diff ADC Measure " << rangeName[tp.dvmRangeIdx] << " Range Error";
                    measureDlogId += 1;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ eveniPinsMinusLastPin,
                        /* FloatS1D  */ deviation[SITE_1],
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
                        for(int i = 0; i < eveniPinsMinusLastPin.GetNumPins(); ++i)
                            mvdErrorPlot[0][3 + segCount * 15 + 8 + i][testPoint] = deviation[SITE_1][i];
                    } // if do plots
                }
                VI.ForceV(segPins, 0.0);
                VI.Gate(segPins, VI_GATE_OFF_LOZ);
                Cosmos::MicroSecDelay::wait(3000);//3ms delay
                VI100_DcvUtil::SafeMode(segiPins);
                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(segPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(segPins, VI100_DcvUtil::r500nA);
                //source channel
                VI100_DcvUtil::ConnectChannelSwitches(srciPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                //even channels
                VI100_DcvUtil::ConnectChannelSwitches(allDiffiPins, VI100_DcvUtil::LS_CAL | VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
                //odd channels - source channel
                VI100_DcvUtil::ConnectChannelSwitches(oddiPinsMinusSrcPin, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(segiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(segiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            }
            if (doPlots && slotVec.size() != 0) {
                std::stringstream outFileName;
                std::string chanNum;
                outFileName << "/tmp/DVMSimultaneous_DMM_"  << mvdRangeName[tp.dvmRangeIdx] << "_Range";
                StringS1D headersDmm(numOfSegs+3);
                headersDmm[0] = "FV (V)";
                headersDmm[1] = "LoLim";
                headersDmm[2] = "HiLim";

                for (int segOffset = 0; segOffset < numOfSegs; ++segOffset) {
                    chanNum = "Slot"+std::to_string(slotVec[segOffset])+"_Chan"+std::to_string(dmmChanVec[segOffset]);
                    headersDmm[3+segOffset] = chanNum.c_str();
                    if(verbose == 2)
                        std::cout << chanNum.c_str() << std::endl;
                }
                // Plot FV Error
                VI100_DcvUtil::WriteSVArray(dmmPlot[0], headersDmm, outFileName.str(), "\t");
                std::string cmd = VI100_DcvUtil::composePlotCmd(dmmPlot[0], outFileName.str(), 0 /*lines*/, headersDmm);
                std::ostringstream buff;
                buff << "DMM " <<  mvdRangeName[tp.dvmRangeIdx] << " Range";
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "FV - DMM",          // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                // Autoscale X
                    true);               // Autoscale Y
                
                StringS1D headers(numOfSegs*15+3);
                headers[0] = "FV (V)";
                headers[1] = "LoLim";
                headers[2] = "HiLim";
                for (unsigned int chanOffset = 0; chanOffset < chanVec.size(); ++chanOffset) {
                    chanNum = "Slot"+std::to_string(slotVec[chanOffset / 15])+"_Chan"+std::to_string(chanVec[chanOffset]);
                    headers[3+chanOffset] = chanNum.c_str();
                    if(verbose == 2)
                        std::cout << chanNum.c_str() << std::endl;
                }
                // Plot ADC Measurements
                outFileName.str("");
                outFileName << "/tmp/DVMSimultaneous_ADC_" <<  mvdRangeName[tp.dvmRangeIdx] << "_Range";
                VI100_DcvUtil::WriteSVArray(adcPlot[0], headers, outFileName.str(), "\t");                
                cmd.clear();
                cmd = VI100_DcvUtil::composePlotCmd(adcPlot[0], outFileName.str(), 0 /*lines*/, headers);
                buff.str("");                    
                buff << "Diff ADC MV " << mvdRangeName[tp.dvmRangeIdx];
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "FV - ADC",          // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                // Autoscale X
                    true);               // Autoscale Y

                // Plot MVD Error
                outFileName.str("");
                outFileName << "/tmp/DVMSimultaneous_Error" << "_" <<  mvdRangeName[tp.dvmRangeIdx] << "_Range";
                VI100_DcvUtil::WriteSVArray(mvdErrorPlot[0], headers, outFileName.str(), "\t");                
                cmd.clear();
                cmd = VI100_DcvUtil::composePlotCmd(mvdErrorPlot[0], outFileName.str(), 0 /*lines*/, headers);
                buff.str("");                    
                buff << "MVD Error " <<  mvdRangeName[tp.dvmRangeIdx];
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "FV (V)",            // x-axis label
                    "DMM - ADC",         // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,                   // X-min
                    0,                   // X-max
                    0,                   // Y-min
                    0,                   // Y-Max
                    "",                  // Y2 label
                    false,               // noPersist
                    0,                   // Y2-min
                    0,                   // Y2-max
                    true,                // Autoscale X
                    true);               // Autoscale Y
            }
        }
        // Disconnect DMM
        g_dcv_meter->DisconnectDVM(thcSlotNum);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF", false);
        VI.Initialize(viAPins);
    } // cage Itr
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltageSimultaneous::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
