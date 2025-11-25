/*************************************************************************\
* (c) Copyright 2024-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DifferentialMeasureVoltageStackVoltage.cpp
//
// Purpose:
// Differential Measure Voltage Stack Voltage Vrf. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltageStackVoltage.h"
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
#include "support_lib/vi100/config/vi100CalData.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltageStackVoltage::Execute(const utl_IPinML& iPins)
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
        double stackVoltage;
        int dvmRangeIdx;
        int testIdx;
        
        // Constructor
        dvmStruct(
            double stackVoltage,
            int dvmRangeIdx,
            int testIdx) :
        stackVoltage(stackVoltage),
        dvmRangeIdx(dvmRangeIdx),
        testIdx(testIdx)
        {} 
    };
    
    std::vector<dvmStruct> dvmStructs = {
        // stackVoltage  dvmRangeIdx  testIdx
        //-------------  -----------  -------
        {         -0.2,           1,       1 },
        {          3.5,           2,       2 },
        {          5.5,           2,       3 },
    };

    int segTotalNum(0);
    PinGroupFilter filtPinsPerSlot(viAiPins, 1);
    SlotIPinMLMap slotPinGrpBy1Map(filtPinsPerSlot.SlotPinMLGroupMap());
    for(SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
        utl_IPinML thisSlotiPinML = ((*slotItr).second);
        int seg1PinNum(0);
        int seg2PinNum(0);
        for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr) {
            int chan = (*pinItr).GetBoardChannel() + 1;
            int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
            if(segIdx == 0)
                seg1PinNum +=1;
            else if(segIdx == 1)
                seg2PinNum += 1;
        }
        if(seg1PinNum == MAX_CHANNELS_PER_SEGMENT)
            segTotalNum += 1;
        if(seg2PinNum == MAX_CHANNELS_PER_SEGMENT)
            segTotalNum += 1;
    }

    int verbose(0);
    int testIdx(0);
    bool testPassed = true;
    int dcvMode = 0;
    double selectIRange = 0.0;
    int diffSamples = 32767;
    int averageCount = 16;
    double selectDiffMVRange = 0.0;
    bool useStartMeasure(false);
    bool useSampleMeasure(false);
    double selectBWRange = 20000;
    bool doPlots(false);
    int nplc(1);
    int meterType(1);
    int calInterval(0);
    std::string limName;
    bool enableNewVoltageStack(false);
    bool linearity(false);
    double startV(0.0);
    double endV(0.0);
    double stepV(0.0);
    double delayTime(0.0);
    bool debugStartMeasure(false);
    bool enableGuard(false);
    bool enableThctlGuardGnd(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("TestIdx", testIdx);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("AverageCount", averageCount);
    DiagSupportLib::GetCharParameter("SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("UseSampleMeasure", useSampleMeasure);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("PlotData", doPlots);
    DiagSupportLib::GetCharParameter("DmmNPLC", nplc);
    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("DebugStartMeasure", debugStartMeasure);
    DiagSupportLib::GetCharParameter("EnableGuard", enableGuard);
    DiagSupportLib::GetCharParameter("EnableThctlGuardGnd", enableThctlGuardGnd);
    DiagSupportLib::GetCharParameter("EnableNewVoltageStack", enableNewVoltageStack);
    DiagSupportLib::GetCharParameter("Linearity", linearity);
    DiagSupportLib::GetCharParameter("StartV", startV);
    DiagSupportLib::GetCharParameter("EndV", endV);
    DiagSupportLib::GetCharParameter("StepV", stepV);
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

    std::string mvdRangeName[3] = {"3VU", "3V", "6V"};
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};

    int tpCount(0);
    if(!linearity)
        tpCount = 1;
    else
        tpCount = (fabs(endV - startV) / fabs(stepV)) + 1;
    // Plot data setup
    int numOfTest = dvmStructs.size();
    if(testIdx != 0)
        numOfTest = 1;
    int diffNumOfPins = segTotalNum * 15;
    FloatS3D dmmPlot(numOfTest, segTotalNum+3, 15);
    FloatS3D mvdErrorPlot(numOfTest, segTotalNum+3, 15);
    FloatS3D adcPlot(numOfTest, segTotalNum+3, 15);
    FloatS3D dmmLinearityPlot(1, diffNumOfPins+3, tpCount);
    FloatS3D mvdErrorLinearityPlot(1, diffNumOfPins+3, tpCount);
    FloatS3D adcLinearityPlot(1, diffNumOfPins+3, tpCount);
    int segTotalCount(0);
    std::vector<int> slotVec, segVec, linearitySlotVec, linearityChanVec, tpVec;
    
    VI100_DcvUtil::SafeMode(viAiPins);
          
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
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
        if(enableGuard)
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG", true);
        if(enableThctlGuardGnd)
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND", true);

        // Program DMM input resistance to 10 GOhms
        g_dcv_meter->SetInputResistance(10.0E+09);

        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);
        VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX);
        
        PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        for(SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
            utl_IPinML thisSlotiPinML = ((*slotItr).second);
            if(enableGuard)
                VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS | VI100_DcvUtil::GUARD, VI100_DcvUtil::CONNECT);
            else
                VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::getOnePinPerSegment(thisSlotiPinML, viPerSegPins, viPerSegiPins);
            int tpIdxCount(0);
            for(auto tp : dvmStructs) {
                if(testIdx != 0 && testIdx != tp.testIdx)
                    continue;
                if(selectDiffMVRange != 0 && selectDiffMVRange != VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx])
                    continue;
                if(linearity && tp.testIdx != 3)
                    continue;
                VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(viAPins, selectIRange);
                VI.SetClampsI(viAPins, selectIRange, -selectIRange);
                VI.SetBandwidth(viAPins, selectBWRange);
                VI.SetMeasureSamples(viAPins, diffSamples);

                int segCount(0);
                for(utl_IPinMLIter segItr = viPerSegiPins.Begin(); !segItr.End(); ++segItr) { // per segment
                    int slot = (*segItr).GetBoardSlot();
                    int chan = (*segItr).GetBoardChannel();
                    int seg = chan / 16;
                    PinML segPins;
                    PinML msrPinsBackUp;
                    PinML otherSegPins;
                    PinML otherSegChanAPins;
                    PinML otherSegChanBPins;
                    for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr) {
                        int pinSlot = (*pinItr).GetBoardSlot();
                        int pinChan = (*pinItr).GetBoardChannel();
                        int pinSeg = pinChan / 16;
                        if (slot == pinSlot && seg == pinSeg) {
                            segPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                            msrPinsBackUp += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        }
                        else if (slot == pinSlot && seg != pinSeg) {
                            otherSegPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                            if(pinChan == 0 || pinChan == 16)
                                otherSegChanAPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                            else if(pinChan == 1 || pinChan == 17)
                                otherSegChanBPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        }
                    }
                    utl_IPinML segiPins(UTL_GetInternalPinML(segPins));
                    utl_IPinML otherSegiPins(UTL_GetInternalPinML(otherSegPins));
                    utl_IPinML otherSegChanAiPins(UTL_GetInternalPinML(otherSegChanAPins));
                    utl_IPinML otherSegChanBiPins(UTL_GetInternalPinML(otherSegChanBPins));
                    if(segiPins.GetNumPins() != 16)
                        continue;
                    slotVec.push_back(slot);
                    segVec.push_back(seg);
                    tpVec.push_back(tpIdxCount);
                    FloatM1D stackVoltageM1D(segPins.GetNumPins());
                    if(!linearity) {
                        for(int chIdx = 0; chIdx < 16; chIdx++) {
                            if(enableNewVoltageStack) {
                                if(chIdx % 2 == 0)
                                    stackVoltageM1D[SITE_1][chIdx] = 0;
                                else
                                    stackVoltageM1D[SITE_1][chIdx] = tp.stackVoltage;
                            }
                            else
                                stackVoltageM1D[SITE_1][chIdx] = chIdx * tp.stackVoltage;
                        }
                        VI.ForceV(segPins, stackVoltageM1D, stackVoltageM1D);
                        VI.SetMeasureVRange(segPins, stackVoltageM1D);
                    }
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

                    PinML diffPins;
                    PinML refPins;
                    utl_IPinML diffiPins;
                    utl_IPinML refiPins;
                    PinML chABPairPins;
                    utl_IPinML chABPairiPins;
                    for(int forceCh = 0; forceCh < 15; ++forceCh) { // running 1/2, 2/3, 3/4, ...15/16 of the segment
                        int diffChan(0);
                        int refChan(0);
                    
                        chABPairPins = segPins[forceCh] + segPins[forceCh + 1];
                        chABPairiPins = UTL_GetInternalPinML(chABPairPins);
                        diffPins = segPins[forceCh + 1];
                        refPins = segPins[forceCh];
                        diffiPins = UTL_GetInternalPinML(diffPins);
                        refiPins = UTL_GetInternalPinML(refPins);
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

                        linearitySlotVec.push_back(slot);
                        linearityChanVec.push_back(diffChan);
                        FloatM1D dvmMeasureVM1D(refPins.GetNumPins());
                        FloatM2D dvmMeasureVSampleM2D(refPins.GetNumPins(),diffSamples, 0.0);
                        FloatM simM = (float)0.0;
                        double meterMeasure = 0.0;
                        VI100_DcvUtil::ConnectChannelSwitches(refiPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectVI100CalResistor(chABPairiPins, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX);
                        VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectSegmentCalSwitches(segiPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                        Cosmos::MicroSecDelay::wait(3000);
    
                        VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx]);
                        VI.SetAccuracy(diffPins, accuracyMode[tp.dvmRangeIdx]);
                        VI.SetAccuracy(refPins, accuracyMode[tp.dvmRangeIdx]);
                        VI.SetTimeout(diffSamples * averageCount * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        for(int tpIdx = 0; tpIdx < tpCount; ++ tpIdx) { // It's for linearity test.
                            VI.ClearMeasurements(segPins);
                            if(linearity) {
                                VI.ForceV(refPins, 0.0);
                                VI.ForceV(diffPins, startV + tpIdx * stepV);
                            }
                            if(debugStartMeasure)
                                VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx], diffSamples, UTL_VOID, averageCount);
                            VI.Gate(segPins, VI_GATE_ON); // gate on all channels of the segment
#ifdef DEBUG_DELAY
                            Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                            if(!debugStartMeasure) {
                                if(useStartMeasure && !useSampleMeasure)
                                    VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx], diffSamples, UTL_VOID);
                                else
                                    VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVDRanges[tp.dvmRangeIdx], diffSamples, UTL_VOID, averageCount);
                            }
                            if(debugStartMeasure) {
                                VI.ReadMeasureSamples(diffPins, dvmMeasureVSampleM2D, simM);
                                std::stringstream dataPath;
                                dataPath << "/tmp/Ch" << seg * 16 + forceCh + 2 << "_StartMeasure_Sample.csv";
                                VI100_DcvUtil::DumpCapture(dvmMeasureVSampleM2D[SITE_1][0], dataPath.str().c_str());
                            }
                            else {
                                if (useStartMeasure && !useSampleMeasure)
                                    VI.ReadMeasureAverage(diffPins, dvmMeasureVM1D, simM);
                                else if (useStartMeasure && useSampleMeasure) {
                                    VI.ReadMeasureSamples(diffPins, dvmMeasureVSampleM2D, simM);
                                    std::stringstream dataPath;
                                    dataPath << "/tmp/Ch" << seg * 16 + forceCh + 2 << "_StartMeasure_Sample.csv";
                                    VI100_DcvUtil::DumpCapture(dvmMeasureVSampleM2D[SITE_1][0], dataPath.str().c_str());
                                }
                                else
                                    VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureVM1D, simM);
                            }
                            g_dcv_meter->make_meter_measurement(meterMeasure);
                            if (verbose == 2) {
                                std::cout << "meterMeasure2: " << meterMeasure << std::endl;
                                std::cout << "seg: " << seg << std::endl;
                                std::cout << "diffPins: " << diffPins << std::endl;
                                std::cout << "refPins: " << refPins << std::endl;
                            }
                            double vForce = (forceCh+1) * tp.stackVoltage;
                            double vForce2 = (forceCh) * tp.stackVoltage;
                            if(linearity) {
                                vForce2 = 0;
                                vForce = startV + tpIdx * stepV;
                            }
                            double loLim(0.0);
                            double hiLim(0.0);
        
                            double expectdValue(0.0);
                            std::stringstream measureDlogMsg;
                            measureDlogMsg << "Stack Voltage: " << tp.stackVoltage << " / Force " << vForce << "V / DMM Measure " << rangeName[tp.dvmRangeIdx] << " Range";
                            if(linearity)
                                expectdValue = vForce;
                            else
                                expectdValue = tp.stackVoltage;
                            if(VI100_DcvUtil::isSim()) {
                                meterMeasure = -expectdValue;
                                dvmMeasureVM1D[SITE_1] = expectdValue;
                            }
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
                            //double cme = fabs(((vForce + vForce2) / 2.0) * DVMVcmSpec);
                            loLim = expectdValue - (fabs(vForce) * (FVGainSpec) + (FVOffsetSpec));
                            hiLim = expectdValue + (fabs(vForce) * (FVGainSpec) + (FVOffsetSpec));
                            if (verbose == 1) {
                                FloatM1D measureV1M1D(diffPins.GetNumPins());
                                FloatM1D measureV2M1D(refPins.GetNumPins());
                                VI.MeasureVAverage(diffPins, measureV1M1D, simM);
                                VI.MeasureVAverage(refPins, measureV2M1D, simM);
                                std::cout << "vForce: " << vForce << std::endl;
                                std::cout << "vForce2: " << vForce2 << std::endl;
                                std::cout << "FVGainSpec: " << FVGainSpec << std::endl;
                                std::cout << "FVOffsetSpec: " << FVOffsetSpec << std::endl;
                                std::cout << "expectdValue: " << expectdValue << std::endl;
                                std::cout << "MV1: " << measureV1M1D[SITE_1][0] << "V" << std::endl;
                                std::cout << "MV2: " << measureV2M1D[SITE_1][0] << "V" << std::endl;
                                std::cout << "loLim: " << loLim << std::endl;
                                std::cout << "hiLim: " << hiLim << std::endl;
                            }
                            int measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000) + (fvRangeIdx*1000) + (forceCh *10);
                            if(enableNewVoltageStack)
                                measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000);
                            if(enableNewVoltageStack && forceCh % 2 == 1) {
                                measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000) + 10;
                                double tmp = loLim;
                                loLim = -hiLim;
                                hiLim = -tmp;
                                expectdValue = -expectdValue;
                            }
                            if(linearity)
                                measureDlogId = (tp.testIdx*200000) + (tp.dvmRangeIdx*10000) + (tpIdx *10);
                            if((VI100_DcvUtil::isSim()) && enableNewVoltageStack  && forceCh % 2 == 1) {
                                expectdValue = -meterMeasure;
                                double tmp = loLim;
                                loLim = -hiLim;
                                hiLim = -tmp;
                            }
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ diffChan,
                                /* value    */ -meterMeasure,
                                /* expected */ expectdValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            if (doPlots && !linearity) {
                                dmmPlot[tpIdxCount][1][forceCh] = tp.stackVoltage - (loLim);
                                dmmPlot[tpIdxCount][2][forceCh] = tp.stackVoltage - (hiLim) ;
                                dmmPlot[tpIdxCount][3 + segTotalCount + segCount][forceCh] = tp.stackVoltage - (-meterMeasure);
                                dmmPlot[tpIdxCount][0][forceCh] = vForce;
                                adcPlot[tpIdxCount][0][forceCh] = vForce;
                                mvdErrorPlot[tpIdxCount][0][forceCh] = vForce;
                            }// if do plots
                            if (doPlots && linearity) {
                                dmmLinearityPlot[0][1][tpIdx] = vForce - (loLim);
                                dmmLinearityPlot[0][2][tpIdx] = vForce - (hiLim) ;
                                dmmLinearityPlot[0][3 + forceCh + (segTotalCount + segCount) * 15][tpIdx] = vForce - (-meterMeasure);
                                dmmLinearityPlot[0][0][tpIdx] = vForce;
                                adcLinearityPlot[0][0][tpIdx] = vForce;
                                mvdErrorLinearityPlot[0][0][tpIdx] = vForce;
                            }
            
                            measureDlogMsg.str("");
                            measureDlogMsg << "Stack Voltage: " << tp.stackVoltage << " / Force " << vForce << "V / Diff ADC Measure " << rangeName[tp.dvmRangeIdx] << " Range";
                            if(linearity)
                                expectdValue = vForce;
                            else
                                expectdValue = tp.stackVoltage;
                            double Vcm = (vForce + vForce2) / 2;
                            loLim = expectdValue - (fabs(expectdValue) * (DVMGainSpec+FVGainSpec) + (DVMOffsetSpec+FVOffsetSpec) + (DVMVcmSpec * fabs(Vcm)));
                            hiLim = expectdValue + (fabs(expectdValue) * (DVMGainSpec+FVGainSpec) + (DVMOffsetSpec+FVOffsetSpec) + (DVMVcmSpec * fabs(Vcm)));
                        
                            measureDlogId += 1;
                            if(enableNewVoltageStack)
                                measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000) + 1;
                            if(enableNewVoltageStack && forceCh % 2 == 1) {
                                measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000) + 11;
                                double tmp = loLim;
                                loLim = -hiLim;
                                hiLim = -tmp;
                                expectdValue = -expectdValue;
                            }
                            if((VI100_DcvUtil::isSim()) && enableNewVoltageStack  && forceCh % 2 == 1) {
                                expectdValue = -meterMeasure;
                                dvmMeasureVM1D[SITE_1] = -meterMeasure;
                                double tmp = loLim;
                                loLim = -hiLim;
                                hiLim = -tmp;
                            }
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ diffiPins,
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
                            if (doPlots && !linearity) {
                                adcPlot[tpIdxCount][1][forceCh] = tp.stackVoltage - (loLim);
                                adcPlot[tpIdxCount][2][forceCh] = tp.stackVoltage - (hiLim);
                                adcPlot[tpIdxCount][3 + segTotalCount + segCount][forceCh] = tp.stackVoltage - (dvmMeasureVM1D[SITE_1][0]);
                            } // if do plots
                            if (doPlots && linearity) {
                                adcLinearityPlot[0][1][tpIdx] = vForce - (loLim);
                                adcLinearityPlot[0][2][tpIdx] = vForce - (hiLim);
                                adcLinearityPlot[0][3 + forceCh + (segTotalCount + segCount) * 15][tpIdx] = vForce - (dvmMeasureVM1D[SITE_1][0]);
                            }
                        
                            double deviation(0.0);
                            deviation = -meterMeasure - dvmMeasureVM1D[SITE_1][0];
                            expectdValue = 0;
                            loLim = expectdValue - (fabs(tp.stackVoltage) * DVMGainSpec + DVMOffsetSpec + (DVMVcmSpec * fabs(Vcm)));
                            hiLim = expectdValue + (fabs(tp.stackVoltage) * DVMGainSpec + DVMOffsetSpec + (DVMVcmSpec * fabs(Vcm)));
                            if (verbose == 1) {
                                std::cout << "meterMeasure: " << meterMeasure << std::endl;
                                std::cout << "dvmMeasureVM1D: " << dvmMeasureVM1D[SITE_1][0] << std::endl;
                                std::cout << "Vcm: " << Vcm << std::endl;
                                std::cout << "DVMGainSpec: " << DVMGainSpec << std::endl;
                                std::cout << "DVMOffsetSpec: " << DVMOffsetSpec << std::endl;
                                std::cout << "DVMVcmSpec: " << DVMVcmSpec << std::endl;
                                std::cout << "expectdValue: " << expectdValue << std::endl;
                                std::cout << "loLim: " << loLim << std::endl;
                                std::cout << "hiLim: " << hiLim << std::endl;
                            }
        
                            measureDlogMsg.str("");
                            measureDlogMsg << "Stack Voltage: " << tp.stackVoltage << " / Force " << vForce << "V / Diff ADC Measure " << rangeName[tp.dvmRangeIdx] << " Range Error";
                            measureDlogId += 1;
                            if(enableNewVoltageStack)
                                measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000) + 2;
                            if(enableNewVoltageStack && forceCh % 2 == 1)
                                measureDlogId = (tp.testIdx*100000) + (tp.dvmRangeIdx*10000) + 12;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ diffChan,
                                /* value    */ deviation,
                                /* expected */ 0,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_NONE,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            if (doPlots && !linearity) {
                                mvdErrorPlot[tpIdxCount][1][forceCh] = loLim;
                                mvdErrorPlot[tpIdxCount][2][forceCh] = hiLim ;
                                mvdErrorPlot[tpIdxCount][3 + segTotalCount + segCount][forceCh] = deviation;
                            } // if do plots
                            if (doPlots && linearity) {
                                mvdErrorLinearityPlot[0][1][tpIdx] = loLim;
                                mvdErrorLinearityPlot[0][2][tpIdx] = hiLim ;
                                mvdErrorLinearityPlot[0][3 + forceCh + (segTotalCount + segCount) * 15][tpIdx] = deviation;
                            }
                        }// tpCount
                        
                        if(forceCh != 14) { // closing switches in channel order, forceCh 14 is the last pair of channels 15/16 and the switch will be closed outside for loop
                            VI100_DcvUtil::ConnectChannelSwitches(refiPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
                        }
                        if(forceCh == 14) {
                            VI.ForceV(diffPins, tp.stackVoltage * forceCh);
                            segCount += 1;
                        }
                    } // forceCh
                    VI.ForceV(segPins, 0.0, 2.5);
                    VI.Gate(segPins, VI_GATE_OFF_LOZ); // gate off all channels of the segment
                    Cosmos::MicroSecDelay::wait(delayTime*1e6); // delay time for discharge, the default is 0.2 sec
                    // This task runs stack voltage per segment of the slot.
                    // Prevent floating voltage from occurring when switching relays.
                    // The relay of the other segment must be closed first, and then the relay of the current segment must be opened.
                    VI100_DcvUtil::SafeMode(segiPins);
                    VI100_DcvUtil::ConnectVI100CalResistor(chABPairiPins, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
                    if(otherSegiPins.GetNumPins() == 16) {
                        VI100_DcvUtil::ConnectChannelSwitches(otherSegChanAiPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectChannelSwitches(otherSegChanBiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                        VI100_DcvUtil::ConnectSegmentCalSwitches(otherSegiPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                    }
                    VI100_DcvUtil::ConnectSegmentCalSwitches(segiPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(segiPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(segiPins, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectVI100CalResistor(chABPairiPins, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX);
                } // segItr
                if(tpIdxCount == numOfTest-1)
                    segTotalCount += segCount;
                tpIdxCount += 1;
            } // tp
            VI100_DcvUtil::ConnectChannelSwitches(thisSlotiPinML, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(thisSlotiPinML, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectVI100CalResistor(thisSlotiPinML, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
            VI100_DcvUtil::ConnectSegmentCalSwitches(thisSlotiPinML, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            if(enableGuard)
                VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS | VI100_DcvUtil::GUARD, VI100_DcvUtil::DISCONNECT);
            else
                VI100_DcvUtil::ConnectCalBusToBackplane(thisSlotiPinML, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
        } // slotItr
        // Disconnect DMM
        g_dcv_meter->DisconnectDVM(thcSlotNum);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
        if(enableGuard)
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG", false);
        if(enableThctlGuardGnd)
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND", false);
    } // cage Itr
    int tpIdxCount(0);
    for(auto tp : dvmStructs) {
        if(testIdx != 0 && testIdx != tp.testIdx)
            continue;
        if (doPlots && slotVec.size() != 0 && !linearity) {
            std::stringstream outFileName;
            std::string segNum;
            outFileName << "/tmp/MvdStackVoltageVer_DMM_"  << mvdRangeName[tp.dvmRangeIdx] << "_Range_Tp" << tp.testIdx;
            StringS1D headers(segTotalNum+3);
            headers[0] = "FV (V)";
            headers[1] = "LoLim";
            headers[2] = "HiLim";
            
            unsigned int segOffset = 0;
            for(unsigned int j = 0; j < tpVec.size(); ++j) {
                if(tpVec[j] == tpIdxCount) {
                    segNum = "Slot"+std::to_string(slotVec[j])+"_Seg"+std::to_string(segVec[j]);
                    headers[segOffset+3] = segNum.c_str();
                    segOffset += 1;
                }
            }
      
            // Plot FV Error
            VI100_DcvUtil::WriteSVArray(dmmPlot[tpIdxCount], headers, outFileName.str(), "\t");
            std::string cmd = VI100_DcvUtil::composePlotCmd(dmmPlot[tpIdxCount], outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "DMM " <<  mvdRangeName[tp.dvmRangeIdx] << " Range Stack Voltage " << tp.stackVoltage << "V";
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
                    
            // Plot ADC Measurements
            outFileName.str("");
            outFileName << "/tmp/MvdStackVoltageVer_ADC_" <<  mvdRangeName[tp.dvmRangeIdx] << "_Range_Tp" << tp.testIdx;
            VI100_DcvUtil::WriteSVArray(adcPlot[tpIdxCount], headers, outFileName.str(), "\t");                
            cmd.clear();
            cmd = VI100_DcvUtil::composePlotCmd(adcPlot[tpIdxCount], outFileName.str(), 0 /*lines*/, headers);
            buff.str("");                    
            buff << "Diff ADC MV " << mvdRangeName[tp.dvmRangeIdx] << " Range Stack Voltage " << tp.stackVoltage << "V";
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
            outFileName << "/tmp/MvdStackVoltageVer_Error" << "_" <<  mvdRangeName[tp.dvmRangeIdx] << "_Range_Tp" << tp.testIdx;
            VI100_DcvUtil::WriteSVArray(mvdErrorPlot[tpIdxCount], headers, outFileName.str(), "\t");                
            cmd.clear();
            cmd = VI100_DcvUtil::composePlotCmd(mvdErrorPlot[tpIdxCount], outFileName.str(), 0 /*lines*/, headers);
            buff.str("");                    
            buff << "MVD Error " <<  mvdRangeName[tp.dvmRangeIdx] << " Range Stack Voltage " << tp.stackVoltage << "V";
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
            tpIdxCount += 1;
        }
    }
    if (doPlots && linearitySlotVec.size() != 0 && linearity) {
        std::stringstream outFileName;
        std::string chanNum;
        outFileName << "/tmp/MvdStackVoltageVer_Linearity_DMM_"  << mvdRangeName[2] << "_Range";
        StringS1D headers(linearitySlotVec.size()+3);
        headers[0] = "FV (V)";
        headers[1] = "LoLim";
        headers[2] = "HiLim";
        
        int chanIdx(0);
        for (unsigned int chanOffset = 3; chanOffset < 3 + linearitySlotVec.size(); ++chanOffset, ++chanIdx) {
            chanNum = "Slot"+std::to_string(linearitySlotVec[chanIdx])+"_Ch"+std::to_string(linearityChanVec[chanIdx]);
            headers[chanOffset] = chanNum.c_str();
        }
      
        // Plot FV Error
        VI100_DcvUtil::WriteSVArray(dmmLinearityPlot[0], headers, outFileName.str(), "\t");
        std::string cmd = VI100_DcvUtil::composePlotCmd(dmmLinearityPlot[0], outFileName.str(), 0 /*lines*/, headers);
        std::ostringstream buff;
        buff << "DMM " <<  mvdRangeName[2] << " Range Voltage Start " << startV << "V to " << endV << "V Step " << stepV << "V";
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
                
        // Plot ADC Measurements
        outFileName.str("");
        outFileName << "/tmp/MvdStackVoltageVer_Linearity_ADC_" <<  mvdRangeName[2] << "_Range";
        VI100_DcvUtil::WriteSVArray(adcLinearityPlot[0], headers, outFileName.str(), "\t");                
        cmd.clear();
        cmd = VI100_DcvUtil::composePlotCmd(adcLinearityPlot[0], outFileName.str(), 0 /*lines*/, headers);
        buff.str("");
        buff << "Diff ADC MV " << mvdRangeName[2] << " Range Voltage Start " << startV << "V to " << endV << "V Step " << stepV << "V";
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
        outFileName << "/tmp/MvdStackVoltageVer_Linearity_Error" << "_" <<  mvdRangeName[2] << "_Range";
        VI100_DcvUtil::WriteSVArray(mvdErrorLinearityPlot[0], headers, outFileName.str(), "\t");
        cmd.clear();
        cmd = VI100_DcvUtil::composePlotCmd(mvdErrorLinearityPlot[0], outFileName.str(), 0 /*lines*/, headers);
        buff.str("");
        buff << "MVD Error " <<  mvdRangeName[2] << " Range Voltage Start " << startV << "V to " << endV << "V Step " << stepV << "V";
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
    VI.Initialize(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltageStackVoltage::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
