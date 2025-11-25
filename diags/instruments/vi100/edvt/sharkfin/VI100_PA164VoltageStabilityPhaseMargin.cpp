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
// Module: VI100_PA164VoltageStabilityPhaseMargin.cpp
//
// Purpose:
// PA164 Voltage Stability Phase Margin
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_PA164VoltageStabilityPhaseMargin.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
#include "../../check/VI100_Check_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "DcvMeter.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include <string.h>
#include <ctime>
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;

LTXC::DCVAPI::DiagStatus VI100_PA164VoltageStabilityPhaseMargin::Execute(const utl_IPinML& iPins)
{
    struct vForceStruct {
        double fvBandwidth;
        double fiBandwidth;
        double vRange;
        double iRange;
        double vForce;
        int    attenuation;
        double iClamp;
        double vClamp;
        double tDiv;  // Scope Time Division
        double chScale;   // Scope Voltage Scale
        double chScaleCh2;   // Scope Voltage Scale
        double trigLevel; // Scope Trigger Level
        int plotSamples;
        int scopeSamples;
        int plotBeforeCrossing;
        string testItemId;// Sequence of test item
        string vForceStr;

        // Constructor
        vForceStruct(
                double fvBandwidth,
                double fiBandwidth,
                double vRange,
                double iRange,
                double vForce,
                int    attenuation,
                double iClamp,
                double vClamp,
                double tDiv,
                double chScale,
                double chScaleCh2,
                double trigLevel,
                int plotSamples,
                int scopeSamples,
                int plotBeforeCrossing,
                string testItemId,
                string vForceStr) :
            fvBandwidth(fvBandwidth),
            fiBandwidth(fiBandwidth),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            attenuation(attenuation),
            iClamp(iClamp),
            vClamp(vClamp),
            tDiv(tDiv),
            chScale(chScale),
            chScaleCh2(chScaleCh2),
            trigLevel(trigLevel),
            plotSamples(plotSamples),
            scopeSamples(scopeSamples),
            plotBeforeCrossing(plotBeforeCrossing),
            testItemId(testItemId),
            vForceStr(vForceStr)
        {}
    };

    bool testPassed = true;
    int  measAvgSamples(2048);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose       (0);
    bool plotScopeEnable = true;
    bool plotAdcEnable   = false;
    bool plotNoPersist   = true; // Close the figure right after the display
    int  selectedTpIdx (0); // Default(0) to run all testpoint.
    auto   dataPath = "/tmp";
    double uiForceV (0.0);
    int    uiForceIBandwidth(0);
    double uiAdcPlotSamples (1000);
    double uiAdcPlotBeforeCrossing (250);
    double uiScopeTrigLevel (0.0);
    int    uiScopeYPos      (-2);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    double uiScopeScaleCh2  (0.0);
    bool   uiScopeTrig      (true);
    double scopeProbeGain   (0.0);
    double scopeProbeGainCh2(0.0);
    bool scopeCh2Enable     (false);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("MeasAvgSamples", measAvgSamples);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("ForceVal",     uiForceV);
    DiagSupportLib::GetCharParameter("ForceIBandwidth",   uiForceIBandwidth);
    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotBeforeCrossing", uiAdcPlotBeforeCrossing);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeYPosition",    uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeScaleCh2",     uiScopeScaleCh2);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("ScopeProbeGainCh2", scopeProbeGainCh2);
    DiagSupportLib::GetCharParameter("ScopeCh2Enable", scopeCh2Enable);

    double mVTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mVTolerance, 0.0, 0.0, 0.0);
    // attenuation: 0(1X),  1(10X), 2(20X)
    std::vector<vForceStruct> tp = {
        // fvBandwidth  fiBandwidth  vRange  iRange   vForce attenuation  iClamp  vClamp   tDiv    chScale  chScaleCh2  trigLevel  plotSamples scopeSamples plotBeforeCrossing  testItemId  vForceStr  
        // -----------  -----------  ------  -------  ------ -----------  ------  ------  -------  -------  ----------  ---------  ----------- ------------ ------------------  ----------  ---------  
        {         5e3,       160e3,  100.0,    5e-3,   80.0,          0, 200e-6,     82,    1e-3,     0.4,      0.1,        0.20,        5000,        1000,              500,        "1",     "80V" },
        {         5e3,       160e3,  100.0,  500e-6,   80.0,          0,  25e-6,     82,    1e-3,     0.4,      0.1,        0.20,        5000,        1000,              300,        "2",     "80V" },
        {         5e3,       160e3,  100.0,   50e-6,   80.0,          0,  25e-6,     82,    1e-3,     0.4,      0.1,        0.20,        5000,        1000,              500,        "3",     "80V" },
    };

    double forceI = 25e-6;
    // Get time stamp for CSV file name information
    time_t now  = time(0);
    tm *tmLocal = localtime(&now);
    // Time info format "MonDayHourMin". ex: 08271215
    char str[16];
    strftime(str, 16, "%m%d%H%M", tmLocal);
    string timeInfo(str);

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI100_DcvUtil::SafeMode(viAiPins);
    VI.SetMeasureSamples(viAPins, measAvgSamples);

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 500e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 1e+3;
        sharkfinRlyDly    = 1e+3;
    }
    
    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage

        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace {false};
        if (verbose >= 1)
            enableSharkfinTrace = true;

        if (thisCage == 0) {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
            sharkfinObj.SharkfinDutPowerEnable();
        }
        else {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, 32);
            sharkfinObj.SharkfinDutPowerEnable(32);
        }
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
        sharkfinObj.SharkfinReset();
        
        // Scope setup ===
        int scopeCmdDly      = 500e+3;
        int triggerStableDly = 1e+6;
        if(VI100_DcvUtil::isSim()) {
            scopeCmdDly      = 1e+3;
            triggerStableDly = 1e+3;
        }
        bool enableScopeTrace {false};
        if (verbose >= 2)
            enableScopeTrace = true;

        StringS attenuationName[4][3] = {
            //  x1       x10      x20
            { "32,0",  "38,0",  "34,0"},//bank1
            { "64,0",  "70,0",  "66,0"},//bank2
            {"128,0", "134,0", "130,0"},//bank3
            {  "0,1",   "6,1",   "2,1"},//bank4
        };
        // Connect to USB
        SCPI scpiObj("USB1::0x699::0x052c::B013386::INSTR", enableScopeTrace);

        // Container size
        constexpr int ADC_SAMPLES    = 262144;
        const     int tpSize         = tp.size();

        PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        for(SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
                utl_IPinML thisSlotiPinML = ((*slotItr).second);//contains all the pins for this slot

            for(int channel = 0; channel < 32; channel++) {
                PinML fvPin; // fv channel
                PinML fiPin; // fi channel
                std::vector <int> bankRsrcIdxVec;
                if(((channel + 1) % 8) == 0)
                    continue; //On the shark fin, 8 channels are a group. It can not run an 8-9 combination.
                else {
                    bankRsrcIdxVec.push_back((channel) * NUM_RESOURCES_PER_CHANNEL);
                    bankRsrcIdxVec.push_back((channel + 1) * NUM_RESOURCES_PER_CHANNEL);
                }
                PinGroupFilter filtGrpSrc(thisSlotiPinML, bankRsrcIdxVec);
                utl_IPinML iPinsGrpAllSrc = filtGrpSrc.PinMLGroup();
                if(iPinsGrpAllSrc.GetNumPins() != 2)
                    continue;
                int targetSlotIdx(0);
                //int slot(0);
                for(int swap(0); swap < 2; swap++) {
                    int pinIdx(0);
                    for(utl_IPinMLIter iPinItr = iPinsGrpAllSrc.Begin(); !iPinItr.End(); ++iPinItr, ++pinIdx) {
                        int slotIdx = (*iPinItr).GetBoardSlot();
                        //slot = slotIdx;
                        if(swap == 0) {
                            if(pinIdx == 0) {
                                fvPin = UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                                targetSlotIdx = slotIdx;
                            }
                            else if(slotIdx == targetSlotIdx)
                                fiPin = UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                        }
                        else {
                            if(pinIdx == 0) {
                                fiPin = UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                                targetSlotIdx = slotIdx;
                            }
                            else if(slotIdx == targetSlotIdx)
                                fvPin = UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                        }
                    }
                    utl_IPinML fvIPin = UTL_GetInternalPinML(fvPin);
                    utl_IPinML fiIPin = UTL_GetInternalPinML(fiPin);

                    if(fvPin.GetNumPins() == 0)
                        continue;
                    if(fiPin.GetNumPins() == 0)
                        continue;
                    PinML pairPins;
                    pairPins = fvPin + fiPin;
                    utl_IPinML pairIPins = UTL_GetInternalPinML(pairPins);

                    int chan = channel;
                    VI100_DcvUtil::ConnectKelvinSwitches(pairIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote)
                    VI100_DcvUtil::ConnectChannelSwitches(fiIPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(fvIPin, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(fvIPin, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    
                    // Sharkfin: Close HS, HF, and DMM (Voltmeter) relays to have the Kelvin connection on an open load
                    StringS VI100Chs("VI100_Chan");
                    sharkfinObj.SharkfinGroupAdd(VI100Chs);
                    sharkfinObj.SharkfinGroupSet(VI100Chs);
                    sharkfinObj.SharkfinChannelSet(pairPins, RLY_CLOSE);

                    // Set up the channel according to line 1.1 in the table below (Mode, BW, V Rng, I Rng, Clamp)
                    for(int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                        // Run the selected test point. selectedTpIdx start from 1.
                        if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                            continue;
                        // Set attenuation ratio
                        int bankIdx = (chan - 1) / 8;
                        sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);

                        if (verbose >= 1)
                            sharkfinObj.SharkfinRelayRead(VI100Chs);
                        sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                        
                        // If the user setup value is not equal to 0, use the value.
                        double forceV = (uiForceV == 0)    ? tp[tpIndex].vForce : uiForceV;
                        int fiBandwidth       = (uiForceIBandwidth == 0) ? tp[tpIndex].fiBandwidth : uiForceIBandwidth;
                        double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                        double scopeTDiv      = (uiScopeTDiv == 0)      ? tp[tpIndex].tDiv : uiScopeTDiv;
                        double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale : uiScopeScale;
                        double scopeScaleCh2  = (uiScopeScaleCh2 == 0)  ? tp[tpIndex].chScaleCh2 : uiScopeScaleCh2;
                        int adcSamplesPlot    = (uiAdcPlotSamples == 0) ? tp[tpIndex].plotSamples : uiAdcPlotSamples;
                        int adcPlotBeforeCrossing = (uiAdcPlotBeforeCrossing == 0) ? tp[tpIndex].plotBeforeCrossing : uiAdcPlotBeforeCrossing;

                        // Make tpIdFormat 2 bype for simplify auto data collection
                        string tpIdFormat = tp[tpIndex].testItemId;
                        if (tpIdFormat.length() == 1)
                            tpIdFormat = "0" + tpIdFormat;
                        std::stringstream tpInfo;
                        std::stringstream tpInfoFilePath;
                        tpInfo << "FV "   << std::setprecision(2) << tp[tpIndex].vForce
                               << " BW "   << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].fvBandwidth)
                               << " TP "   << tp[tpIndex].testItemId;
                        tpInfoFilePath << "FV_"    << std::setprecision(2) << tp[tpIndex].vForce
                                       << "_BW_"   << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].fvBandwidth)
                                       << "_TP_"   << tpIdFormat;
            
                        ChannelSource scopeCh(CHANNEL_SRC_CH1);
                        ChannelSource scopeCh2(CHANNEL_SRC_CH2);

                        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.setChannelSource(scopeCh);
                            scpiObj.setRecordLength(tp[tpIndex].scopeSamples);
                            FloatS recordLength = scpiObj.queryRecordLength();
                            if (verbose >= 1)
                                std::cout << "recordLength= " << (float) recordLength << std::endl;
                        }
                        
                        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.setControlledChannel(scopeCh);
                            scpiObj.setChannelTermination(scopeCh, TERMINATION_MEG);
                            // Probe Gain
                            scpiObj.setProbeGain(scopeCh, scopeProbeGain);
                            // v/div
                            scpiObj.setChannelScale(scopeCh, scopeScale);
                            // t/div
                            scpiObj.setHorizontalScale(scopeTDiv);
                            // Trigger Postion
                            scpiObj.setHorizontalPosition();
                            // Shift the waveform to move down.
                            scpiObj.setChannelPosition(scopeCh, uiScopeYPos);
                            // Channel coupling DC
                            scpiObj.setChannelCouplingMode(scopeCh, CHANNEL_COUPLING_MODE_AC);
                            // 20MHz BW limit
                            scpiObj.setChannelBandwidth(scopeCh, 20e6);
                            if(scopeCh2Enable) {
                                scpiObj.setControlledChannel(scopeCh2);
                                scpiObj.setChannelTermination(scopeCh2, TERMINATION_MEG);
                                scpiObj.setProbeGain(scopeCh2, scopeProbeGainCh2);
                                scpiObj.setChannelScale(scopeCh2, scopeScaleCh2);
                                scpiObj.setChannelPosition(scopeCh2, uiScopeYPos);
                                scpiObj.setChannelCouplingMode(scopeCh2, CHANNEL_COUPLING_MODE_AC);
                                scpiObj.setChannelBandwidth(scopeCh2, 20e6);
                            }
                        }

                        // Set F Val according to line 1.1
                        VI.SetBandwidth(fvPin, tp[tpIndex].fvBandwidth);
                        VI.SetClampsI(fvPin, 500e-9, -500e-9);
                        VI.SetClampsI(fiPin, 500e-9, -500e-9);
                        VI.SetMeasureVRange(fvPin, tp[tpIndex].vRange);
                        //VI.SetMeasureIRange(fvPin, tp[tpIndex].iRange);
                        if (tpIndex == 2)
                          VI.SetMeasureIRange(fvPin, 500e-6);
                        else
                          VI.SetMeasureIRange(fvPin, tp[tpIndex].iRange);
                        VI.SetMeasureVRange(fiPin, tp[tpIndex].vRange);
                        VI.SetMeasureIRange(fiPin, tp[tpIndex].iRange);
                        VI.SetClampsI(fvPin, tp[tpIndex].iClamp, -tp[tpIndex].iClamp);
                        VI.SetClampsV(fiPin, tp[tpIndex].vClamp, 0);

                        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.Clear();
                            // Wait time: Delay for trigger the signal instead of the noise spike.
                            Cosmos::MicroSecDelay::wait(triggerStableDly);
                            // Scope trigger mode setup
                            scpiObj.setTriggerMode(TRIGGER_MODE_AUTO);
                            scpiObj.setTriggerEdgeSource(scopeCh);
                            scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                            scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                            scpiObj.setTriggerLevel(scopeTrigLevel);

                            Cosmos::MicroSecDelay::wait(scopeCmdDly);
                            GenericDlog::DLogPassMessage(15, 0, 0, "After Scope Setup before measurements", "");
                        }

                        // Measure ADC sample data
                        FloatM2D measureVIData(2, ADC_SAMPLES*2, 0.0);
                        FloatM2D fvMeasSampleAdcI(1, ADC_SAMPLES, 0.0);
                        FloatM2D fvMeasSampleAdcV(1, ADC_SAMPLES, 0.0);
                        FloatM2D fiMeasSampleAdcI(1, ADC_SAMPLES, 0.0);
                        FloatM2D fiMeasSampleAdcV(1, ADC_SAMPLES, 0.0);
                        FloatM   vMeasSim      (0.0);
                        VI.ForceV(fvPin, 80.0);
                        VI.ForceI(fiPin, 0.0, tp[tpIndex].iRange);
                        VI.SetBandwidth(fiPin, fiBandwidth);
                        VI.Gate(pairPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                        Cosmos::MicroSecDelay::wait(1000000);//1s delay
                        if(scopeCh2Enable)
                            Cosmos::MicroSecDelay::wait(1000000);//1s delay, waiting for channel 2 ac couple to stabilize
                        //GenericDlog::DLogPassMessage(15, 0, 0, "Before Normal", "");
                        scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                        //GenericDlog::DLogPassMessage(15, 0, 0, "After Normal", "");
                        Cosmos::MicroSecDelay::wait(scopeCmdDly*2);
                        VI.ClearMeasurements(pairPins);
                        VI.StartMeasure(pairPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, UTL_VOID, 1);

                        Cosmos::MicroSecDelay::wait(1000);//1ms delay
                        VI.ForceI(fiPin, forceI, tp[tpIndex].iRange);

                        Cosmos::MicroSecDelay::wait(1000);//1ms delay
                        VI.ForceI(fiPin, 0.0, tp[tpIndex].iRange);
                        Cosmos::MicroSecDelay::wait(1000);//1ms delay
                        VI.ReadMeasureSamples(pairPins, measureVIData, vMeasSim);
                        VP.Pick(measureVIData[SITE_1][0], 0, 2, fvMeasSampleAdcV[SITE_1][0], 0, 1, ADC_SAMPLES);
                        VP.Pick(measureVIData[SITE_1][0], 1, 2, fvMeasSampleAdcI[SITE_1][0], 0, 1, ADC_SAMPLES);
                        VP.Pick(measureVIData[SITE_1][1], 0, 2, fiMeasSampleAdcV[SITE_1][0], 0, 1, ADC_SAMPLES);
                        VP.Pick(measureVIData[SITE_1][1], 1, 2, fiMeasSampleAdcI[SITE_1][0], 0, 1, ADC_SAMPLES);

                        // Initiate scope capture and save the waveform
                        FloatS1D vScopeData(tp[tpIndex].scopeSamples, 0.0);
                        FloatS1D vScopeDataCh2(tp[tpIndex].scopeSamples, 0.0);
                        FloatS   riseTimeScope(0.0);
                        FloatS   pOverShootScope(0.0);
                        if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            float ch1Scale = 0.0;
                            vScopeData = scpiObj.readOscilloscopeData(scopeCh, ch1Scale);
                            if(scopeCh2Enable)
                                vScopeDataCh2 = scpiObj.readOscilloscopeData(scopeCh2, ch1Scale);
                            // Read the rise time value
                            scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                            riseTimeScope = scpiObj.queryImmedMeasValue();
                            // Read the overshoot value
                            scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                            pOverShootScope = scpiObj.queryImmedMeasValue();
                        }

                        int crossing(0);
                        for (int i = 0; i < ADC_SAMPLES; ++i) {
                          if (fiMeasSampleAdcI[SITE_1][0][i] >= (forceI/2)) {
                            crossing = i;
                            //std::cout << "crossing: " << crossing << std::endl;
                            break;
                          }
                        }

                        int plotSize = adcSamplesPlot;
                        int start (0);
                        if (crossing > adcPlotBeforeCrossing) {
                            start = (crossing - adcPlotBeforeCrossing);
                            if ((start + plotSize) >= ADC_SAMPLES) {
                                std::cout << "ADC plot samples over max, reset start position" << std::endl;
                                start = 0;
                            }
                        }
                        else
                            start = 0;

                        FloatS2D voltagePlotAdcFv   (3, plotSize);
                        FloatS2D voltagePlotAdcFi   (3, plotSize);
                        FloatS2D voltagePlotScope   (4, tp[tpIndex].scopeSamples);

                        for (int j(0); j < plotSize-1; ++j){
                            voltagePlotAdcFv[1][j] = fvMeasSampleAdcV[SITE_1][0][j+start];
                            voltagePlotAdcFv[2][j] = fiMeasSampleAdcV[SITE_1][0][j+start];
                            voltagePlotAdcFi[1][j] = fvMeasSampleAdcI[SITE_1][0][j+start];
                            voltagePlotAdcFi[2][j] = fiMeasSampleAdcI[SITE_1][0][j+start];
                        }

                        // Dump scope read back data to csv file and plot
                        for (int index = 0; index < tp[tpIndex].scopeSamples; ++index) {
                            if (VI100_DcvUtil::isSim()) {
                                vScopeData[index] = vScopeData[index] + chan*100;
                                if(scopeCh2Enable)
                                    vScopeDataCh2[index] = vScopeDataCh2[index] + chan*100;
                            }
                            
                            voltagePlotScope[1][index] = vScopeData[index];
                            if(scopeCh2Enable)
                                voltagePlotScope[2][index] = vScopeDataCh2[index];
                        }

                        string taskName         ("PA164 Voltage Stability");
                        string taskNameFilePath ("Shark_19_1_PA164VoltageStability");

                        // For GNU plot header
                        StringS1D scopeHeaders(4); // One figure show one curve only, includes x-axis and curve1
                        scopeHeaders[0] = "Sample";
                        std::string curveHeader;
                        curveHeader = string(fvPin[0].GetChannelName(SITE_1));
                        scopeHeaders[1] = curveHeader.c_str();
                        scopeHeaders[2] = "PA164_OUT";

                        int chan(0);
                        if(swap == 0)
                            chan = channel + 1;
                        else
                            chan = channel + 2;
                        
                        if (plotScopeEnable && uiScopeTrig) {
                            // Title of chart
                            std::stringstream chartTitle;
                            chartTitle << taskName << " CH" << chan << " " << tpInfo.str() << " " << curveHeader << " ScopeData";
                            // File path
                            std::stringstream plotPath;
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath << "_CH" << chan << "_" << tpInfoFilePath.str() << "_Type_ScopeData_" << curveHeader;

                            // plot x-axis value =====
                            const int SCOPE_X_DIV_SIZE = 10;
                            double scaleSize {0};
                            // Exception case
                            if (scopeTDiv == 0 || tp[tpIndex].scopeSamples == 0) {
                                std::cout << "** Exception: scopeTDiv=" << scopeTDiv << " scopeSamples=" << tp[tpIndex].scopeSamples << std::endl;
                                continue;
                            }
                            double measTime   = scopeTDiv * SCOPE_X_DIV_SIZE;
                            double sampleRate = tp[tpIndex].scopeSamples / measTime;

                            // Scale x-axis with the fixed time unit (us)
                            // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                            scaleSize = 1e-6 * sampleRate;
                            for (int i=0; i < tp[tpIndex].scopeSamples; ++i)
                                voltagePlotScope[0][i] = i / scaleSize;

                            VI100_DcvUtil::WriteSVArray(voltagePlotScope, scopeHeaders, plotPath.str(), "\t");

                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotScope, plotPath.str(), 0 /*lines*/, scopeHeaders);
                            std::ostringstream buff;

                            double yMax = forceV + forceV * 0.1;
                            if(tpIndex == 13)
                                yMax = forceV * 2;
                            else if(tpIndex == 14)
                                yMax = forceV * 2.5;
                            else if(tpIndex == 15)
                                yMax = forceV * 3;
                            else if(tpIndex ==16 || tpIndex ==17)
                                yMax = forceV * 3.5;
                            VI100_DcvUtil::xyPlot(
                                cmd.c_str(),              // cmd
                                plotPath.str().c_str(),   // file name
                                "Time unit (us)",         // x-axis label
                                "Measure Voltage",        // y-axis label
                                chartTitle.str().c_str(), // title
                                false,                    // logarithmic scale for X
                                false,                    // logarithmic scale for Y
                                0.0,                      // xMin
                                tp[tpIndex].scopeSamples,             // xMax
                                (0 - forceV * 0.1),                  // y1Min
                                yMax,               // y1Max
                                "",                       // y2Label
                                plotNoPersist,            // nopersist
                                0,                        // y2Min
                                0,                        // y2Max
                                true,                     // autoScaleX
                                true,                     // autoscaleY1
                                false,                    // autoscaleY2
                                false                     // logY2
                                );
                        } // if (plotScopeEanble)

                        StringS1D adcHeaders(3); // One figure show one curve only, includes x-axis and curve1
                        adcHeaders[0] = "Sample";
                        curveHeader = string(fvPin[0].GetChannelName(SITE_1));
                        adcHeaders[1] = curveHeader.c_str();
                        curveHeader = string(fiPin[0].GetChannelName(SITE_1));
                        adcHeaders[2] = curveHeader.c_str();
                        if (plotAdcEnable) {
                            // Title of chart
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " ADCData MV" ;
                            
                            // File path
                            std::stringstream plotPath;
                            plotPath << dataPath << "/"
                                     << taskNameFilePath << "_CH" << chan << "_" << tpInfoFilePath.str() << "_Type_ADCData_MV";
                            std::stringstream plotPathI;
                            plotPathI << dataPath << "/"
                                     << taskNameFilePath << "_CH" << chan << "_" << tpInfoFilePath.str() << "_Type_ADCIData_MI";

                            // plot x-axis value =====
                            double scaleSize {0};
                            const int ADC_SAMPLE_RATE = 2e+6;;

                            // Scale x-axis with the fixed time unit (us)
                            // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                            scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                            for (int i=0; i < plotSize; ++i) {
                                voltagePlotAdcFv[0][i] = i / scaleSize;
                                voltagePlotAdcFi[0][i] = i / scaleSize;
                            }

                            VI100_DcvUtil::WriteSVArray(voltagePlotAdcFv, adcHeaders, plotPath.str(), "\t");
                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdcFv, plotPath.str(), 0 /*lines*/, adcHeaders);

                            double yMax = forceV + forceV * 0.1;
                            VI100_DcvUtil::xyPlot(
                                cmd.c_str(),              // cmd
                                plotPath.str().c_str(),   // file name
                                "Time unit (us)",         // x-axis label
                                "Measure Voltage",        // y-axis label
                                chartTitle.str().c_str(), // title
                                false,                    // logarithmic scale for X
                                false,                    // logarithmic scale for Y
                                0.0,                      // xMin
                                adcSamplesPlot,           // xMax
                                forceV-2,                  // y1Min
                                forceV+2,               // y1Max
                                "",                       // y2Label
                                plotNoPersist,            // nopersist
                                0,                        // y2Min
                                0,                        // y2Max
                                true,                     // autoScaleX
                                false,                     // autoscaleY1
                                false,                    // autoscaleY2
                                false                     // logY2
                                );
#if 1
                            VI100_DcvUtil::WriteSVArray(voltagePlotAdcFi, adcHeaders, plotPathI.str(), "\t");
                            cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdcFi, plotPathI.str(), 0 /*lines*/, adcHeaders);
                            chartTitle.str("");
                            chartTitle << taskName << " " << tpInfo.str() << " ADCData MI";

                            VI100_DcvUtil::xyPlot(
                                cmd.c_str(),              // cmd
                                plotPathI.str().c_str(),   // file name
                                "Time unit (us)",         // x-axis label
                                "Measure Current",        // y-axis label
                                chartTitle.str().c_str(), // title
                                false,                    // logarithmic scale for X
                                false,                    // logarithmic scale for Y
                                0.0,                      // xMin
                                adcSamplesPlot,           // xMax
                                (0 - forceV * 0.1),                  // y1Min
                                yMax,               // y1Max
                                "",                       // y2Label
                                plotNoPersist,            // nopersist
                                0,                        // y2Min
                                0,                        // y2Max
                                true,                     // autoScaleX
                                true,                     // autoscaleY1
                                false,                    // autoscaleY2
                                false                     // logY2
                                );

#endif

                        } // if (plotAdcEanble)
                        // Program F Val back to 0 V / Gate:off LoZ (step10)
                        VI.ForceV(fvPin, 0, tp[tpIndex].vRange);
                        VI.SetClampsV(fiPin, 1.25, -1.25);
                        VI.SetClampsI(fiPin, 500e-9, -500e-9);
                        VI.SetClampsI(fvPin, 500e-9, -500e-9);
                        VI.ForceI(fiPin, 0, tp[tpIndex].iRange);
                        VI.Gate(fvPin, VI_GATE_OFF_LOZ);
                        VI.Gate(fiPin, VI_GATE_OFF_HIZ);
                        sharkfinObj.SharkfinSPI2("0,0");
                    } // testPoint loop

                    VI100_DcvUtil::ConnectChannelSwitches(pairIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(pairIPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);

                    // TODO: Better to disconnect switches that were connected. Call the
                    // reset at the end of all pins
                    // Disconnect switches that were connected.
                    //sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                    // Remove channel relay from active group
                    //sharkfinObj.SharkfinChannelSet(msrPin, RLY_OPEN);
                    //sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                    sharkfinObj.SharkfinReset();
                    if (verbose >= 1)
                        sharkfinObj.SharkfinRelayRead(VI100Chs);
                } // swap channel
            } // channel
        } // slotItr

        //sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


// ---------------------------------------------------------------------------

void VI100_PA164VoltageStabilityPhaseMargin::TaskCleanup(const utl_IPinML& iPins)
{
  VI100Sharkfin sharkfinObj;
  sharkfinObj.SharkfinReset();
  //sharkfinObj.SharkfinReset();
  sharkfinObj.SharkfinDutPowerDisable();
  Cosmos::MicroSecDelay::wait(1e+6);

    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
