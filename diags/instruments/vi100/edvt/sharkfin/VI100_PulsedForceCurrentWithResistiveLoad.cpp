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
// Module: VI100_PulsedForceCurrentWithResistiveLoad.cpp
//
// Purpose:
// PA164 Voltage Stability Phase Margin
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_PulsedForceCurrentWithResistiveLoad.h"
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
#include "testerbus/resource/SegmentRsrcIter.h"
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
using namespace LTXC::PHX_VI100::SEG1::VIC;

LTXC::DCVAPI::DiagStatus VI100_PulsedForceCurrentWithResistiveLoad::Execute(const utl_IPinML& iPins)
{
    struct vForceStruct {
        double vRange;
        double iRange;
        double iForce;
        double bandwidth;
        double iClamp;
        double vClamp;
        LOAD_TYPE rLoadType;
        double tDiv;  // Scope Time Division
        double chScale;   // Scope Voltage Scale
        double trigLevel; // Scope Trigger Level
        int plotSamples;
        int scopeSamples;
        int plotBeforeCrossing;
        string testItemId;// Sequence of test item
        double expectedV;
        string testItemLog;

        // Constructor
        vForceStruct(
                double vRange,
                double iRange,
                double iForce,
                double bandwidth,
                double iClamp,
                double vClamp,
                LOAD_TYPE rLoadType,
                double tDiv,
                double chScale,
                double trigLevel,
                int plotSamples,
                int scopeSamples,
                int plotBeforeCrossing,
                string testItemId,
                double expectedV,
                string testItemLog) :
            vRange(vRange),
            iRange(iRange),
            iForce(iForce),
            bandwidth(bandwidth),
            iClamp(iClamp),
            vClamp(vClamp),
            rLoadType(rLoadType),
            tDiv(tDiv),
            chScale(chScale),
            trigLevel(trigLevel),
            plotSamples(plotSamples),
            scopeSamples(scopeSamples),
            plotBeforeCrossing(plotBeforeCrossing),
            testItemId(testItemId),
            expectedV(expectedV),
            testItemLog(testItemLog)
        {}
    };

    bool testPassed = true;
    int measAvgSamples(2048);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int verbose(0);
    bool plotScopeEnable = true;
    bool plotAdcEnable = false;
    bool plotNoPersist = true; // Close the figure right after the display
    int selectedTpIdx(0); // Default(0) to run all testpoint.
    auto dataPath = "/tmp";
    double uiForceI (0.0);
    int uiBandwidth(0);
    double uiAdcPlotSamples(1000);
    double uiAdcPlotBeforeCrossing(250);
    double uiScopeTrigLevel(0.0);
    int uiScopeYPos(-2);
    double uiScopeTDiv(0.0);
    double uiScopeScale(0.0);
    bool   uiScopeTrig(true);
    double scopeProbeGain(0.0);
    bool dumpData = false;

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE);
    }
#endif

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("MeasAvgSamples", measAvgSamples);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable", plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("ForceValue", uiForceI);
    DiagSupportLib::GetCharParameter("SelectBandwidth", uiBandwidth);
    DiagSupportLib::GetCharParameter("AdcPlotSamples", uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotBeforeCrossing", uiAdcPlotBeforeCrossing);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeYPosition", uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTdiv", uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale", uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeTrig", uiScopeTrig);
    DiagSupportLib::GetCharParameter("ScopeProbeGain", scopeProbeGain);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);
    
    std::vector<vForceStruct> tp = {
        // vRange  iRange   iForce  bandwidth  iClamp  vClamp  rLoadType   tDiv    chScale  trigLevel  plotSamples scopeSamples plotBeforeCrossing  testItemId  expectedV  testItemLog
        // ------  -------  ------  ---------  ------  ------  ---------  -------  -------  ---------  ----------- ------------ ------------------  ----------  ---------  -----------
        {   50.0,  500e-3,   0.35,     320e3,   0.35,   40.0,      R100,    1e-3,    10.0,      20.0,       10000,        2000,              6000,        "1",      35.0,   "Load 100 ohm"           },
        {  100.0,  500e-3,   0.10,     320e3,   0.10,  100.0,       R1K,    1e-3,    10.0,      20.0,       10000,        2000,              6000,        "2",     100.0,   "Load 1k ohm"            },
        {  100.0,  500e-3,   0.11,     320e3,   0.11,  100.0,       R1K,    1e-3,    10.0,      20.0,       10000,        2000,              6000,        "3",     100.0,   "Load 1k ohm || 10k ohm" },
        {  100.0,  500e-3,   0.35,     320e3,   0.35,   75.0,      R100,    1e-3,    10.0,      20.0,       10000,        2000,              6000,        "4",      70.0,   "Load 100 ohm"           }, // Use two channels to force current.
        {  100.0,  500e-3,   0.35,     320e3,   0.35,  100.0,       GND,    1e-3,    10.0,      20.0,       10000,        2000,              6000,        "5",     100.0,   "Short"                  },
    };
    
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
    int sharkfinRlyDly = 500e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 1e+3;
        sharkfinRlyDly = 1e+3;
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
        int scopeCmdDly = 500e+3;
        int triggerStableDly = 1e+6;
        if(VI100_DcvUtil::isSim()) {
            scopeCmdDly = 1e+3;
            triggerStableDly = 1e+3;
        }
        bool enableScopeTrace {false};
        if (verbose >= 2)
            enableScopeTrace = true;

        // Connect to USB
        SCPI scpiObj("USB1::0x699::0x052c::B013386::INSTR", enableScopeTrace);

        // Container size
        constexpr int ADC_SAMPLES = 24000;
        const int tpSize = tp.size();

        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr) {
            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            int seg = (chan - 1) / 16;
            int chan2(0);

            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

            StringS VI100Chs("VI100_Chan");
            sharkfinObj.SharkfinGroupAdd(VI100Chs);
            sharkfinObj.SharkfinGroupSet(VI100Chs);
            sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
            // Set up the channel according to line 1.1 in the table below (Mode, BW, V Rng, I Rng, Clamp)
            for(int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;
                PinML anotherPin;
                utl_IPinML anotheriPin;
                if(tpIndex == 3) {
                    PinML segPins;
                    for(utl_IPinMLIter anotherPinItr = viAiPins.Begin(); !anotherPinItr.End(); ++anotherPinItr) {
                        int pinSlot = (*anotherPinItr).GetBoardSlot();
                        int pinChan = (*anotherPinItr).GetBoardChannel();
                        int pinSeg = pinChan / 16;
                        if (slot == pinSlot && seg == pinSeg)
                            segPins += UTL_GetPinMLFromPgid((*anotherPinItr).GetPgid());
                    }
                    utl_IPinML segiPins(UTL_GetInternalPinML(segPins));
                    if(chan % 2 == 1)
                        VI100_DcvUtil::GetOneSpecificPinPerSegment(segiPins, anotherPin, anotheriPin, chan);
                    else
                        VI100_DcvUtil::GetOneSpecificPinPerSegment(segiPins, anotherPin, anotheriPin, chan - 2);
                    if(anotherPin.GetNumPins() == 0)
                        continue;
                    VI100_DcvUtil::ConnectKelvinSwitches(anotheriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(anotheriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    if (verbose >= 1)
                        std::cout << "anotherPin: " << anotherPin << std::endl;
                    for(utl_IPinMLIter chan2PinItr = anotheriPin.Begin(); !chan2PinItr.End(); ++chan2PinItr)
                        chan2 = (*chan2PinItr).GetBoardChannel() + 1;
                }
                
                // Set attenuation ratio
                int bankIdx = (chan - 1) / 8;
                sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                if (tpIndex == 2) {
                    sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                    sharkfinObj.SharkfinLoad(R10K, bankIdx, RLY_CLOSE);
                }
                else
                    sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                if (verbose >= 1)
                    sharkfinObj.SharkfinRelayRead(VI100Chs);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                
                // If the user setup value is not equal to 0, use the value.
                double forceI = (uiForceI == 0) ? tp[tpIndex].iForce : uiForceI;
                int bandwidth = (uiBandwidth == 0) ? tp[tpIndex].bandwidth : uiBandwidth;
                double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                double scopeTDiv = (uiScopeTDiv == 0) ? tp[tpIndex].tDiv : uiScopeTDiv;
                double scopeScale = (uiScopeScale == 0) ? tp[tpIndex].chScale : uiScopeScale;
                int adcSamplesPlot = (uiAdcPlotSamples == 0) ? tp[tpIndex].plotSamples : uiAdcPlotSamples;
                int adcPlotBeforeCrossing = (uiAdcPlotBeforeCrossing == 0) ? tp[tpIndex].plotBeforeCrossing : uiAdcPlotBeforeCrossing;
                // Make tpIdFormat 2 bype for simplify auto data collection
                string tpIdFormat = tp[tpIndex].testItemId;
                if (tpIdFormat.length() == 1)
                    tpIdFormat = "0" + tpIdFormat;
                std::stringstream tpInfo;
                std::stringstream tpInfoFilePath;
                tpInfo << "FI "   << std::setprecision(2) << tp[tpIndex].iForce
                       << " BW "   << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                       << " TP "   << tp[tpIndex].testItemId;
                tpInfoFilePath << "FI_"    << std::setprecision(2) << tp[tpIndex].iForce
                               << "_BW_"   << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                               << "_TP_"   << tpIdFormat;
    
                ChannelSource scopeCh(CHANNEL_SRC_CH1);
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
                }
                
                // Set F Val according to line 1.1
                VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
                //VI.SetClampsV(msrPin, tp[tpIndex].vClamp, 0);
                unsigned vClampData(VCL_REF_HI_WE | (((unsigned)(tp[tpIndex].vClamp / VCL_REF_HI_LSB) << VCL_REF_HI_OFFSET) & VCL_REF_HI));
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(VCL_REF, vClampData);

                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    scpiObj.Clear();
                    // Wait time: Delay for trigger the signal instead of the noise spike.
                    Cosmos::MicroSecDelay::wait(triggerStableDly);
                    // Scope trigger mode setup
                    scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                    scpiObj.setTriggerEdgeSource(scopeCh);
                    scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                    scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                    scpiObj.setTriggerLevel(scopeTrigLevel);
                    Cosmos::MicroSecDelay::wait(scopeCmdDly);
                }
                
                // Measure ADC sample data
                FloatM2D measureVIData(1, ADC_SAMPLES*2, 0.0);
                FloatM2D measSampleAdcI(1, ADC_SAMPLES, 0.0);
                FloatM2D measSampleAdcV(1, ADC_SAMPLES, 0.0);
                FloatM1D averagedMeasV(adcSamplesPlot, 0.0);
                FloatM1D averagedMeasI(adcSamplesPlot, 0.0);
                FloatM vMeasSim(0.0);
                if(tpIndex == 3) {
                    VI.SetMeasureVRange(anotherPin, tp[tpIndex].vRange);
                    //VI.SetClampsV(anotherPin, tp[tpIndex].vClamp, 0);
                    reg.setResource(anotheriPin.GetFilteredTesterBusResource());
                    reg.write(VCL_REF, vClampData);

                    VI.ForceI(anotherPin, 0.0, tp[tpIndex].iRange);
                    VI.SetBandwidth(anotherPin, bandwidth);
                    VI.Gate(anotherPin, VI_GATE_ON);
                }
                unsigned fiData = forceI / FI_REF_SET_VAL_LSB_arr[6] + 32768;
                VI.ForceI(msrPin, 0.0, tp[tpIndex].iRange);
                VI.SetBandwidth(msrPin, bandwidth);
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
                Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(FI_REF, fiData);
                if(tpIndex == 3) {
                    reg.setResource(anotheriPin.GetFilteredTesterBusResource());
                    reg.write(FI_REF, fiData);
                }
                VI.ClearMeasurements(msrPin);
                VI.StartMeasure(msrPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, UTL_VOID, 1);
                VI.Wait(msrPin);
                VI.ReadMeasureSamples(msrPin, measureVIData, vMeasSim);
                VP.Pick(measureVIData[SITE_1][0], 0, 2, measSampleAdcV[SITE_1][0], 0, 1, ADC_SAMPLES);
                VP.Pick(measureVIData[SITE_1][0], 1, 2, measSampleAdcI[SITE_1][0], 0, 1, ADC_SAMPLES);
                for (int j(0); j < adcSamplesPlot; ++j) {
                    averagedMeasV[SITE_1][j] = measSampleAdcV[SITE_1][0][j+adcPlotBeforeCrossing];
                    averagedMeasI[SITE_1][j] = measSampleAdcI[SITE_1][0][j+adcPlotBeforeCrossing];
                }
                FloatM averagedV(0.0);
                FloatM averagedI(0.0);
                averagedV = MATH.Average(averagedMeasV);
                averagedI = MATH.Average(averagedMeasI);
                std::stringstream dumpDataPath;
                if(dumpData) {
                    dumpDataPath.str("");
                    dumpDataPath << "/tmp/FI_PulseMode_MV_S" << slot << "C" << chan << "_TP" << tpIdFormat << ".csv"; 
                    VI100_DcvUtil::DumpCapture(measSampleAdcV[SITE_1][0], dumpDataPath.str().c_str());
                    dumpDataPath.str("");
                    dumpDataPath << "/tmp/FI_PulseMode_MI_S" << slot << "C" << chan << "_TP" << tpIdFormat << ".csv"; 
                    VI100_DcvUtil::DumpCapture(measSampleAdcI[SITE_1][0], dumpDataPath.str().c_str());
                }
                int measureDlogId(100 * tpIndex + 100);
                double expectedV(tp[tpIndex].expectedV);
                double expectedI(tp[tpIndex].iForce);
                double expectedTemp(0.0);
                double tolerance(0.1);
                double loLim = expectedV - tolerance * expectedV;
                double hiLim = expectedV + tolerance * expectedV;
                std::stringstream measureDlogMsg;
                measureDlogMsg << "ADC MV / FI " << tp[tpIndex].iForce << "A / " << tp[tpIndex].testItemLog;
                if(tpIndex == 3)
                    measureDlogMsg << " / Ch" << chan << " & Ch" << chan2;
                if(VI100_DcvUtil::isSim()) {
                    averagedV[SITE_1] = expectedV;
                    averagedI[SITE_1] = expectedI;
                }
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ averagedV[SITE_1],
                    /* expected */ expectedV,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                measureDlogId += 10;
                measureDlogMsg.str("");
                measureDlogMsg << "ADC MI / FI " << tp[tpIndex].iForce << "A / " << tp[tpIndex].testItemLog;
                if(tpIndex == 3)
                    measureDlogMsg << " / Ch" << chan << " & Ch" << chan2;
                loLim = expectedI - tolerance * expectedI;
                hiLim = expectedI + tolerance * expectedI;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ averagedI[SITE_1],
                    /* expected */ expectedI,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(XADC_READ_P, (chan - 1) % 16);
                Cosmos::MicroSecDelay::wait(5000); // 5ms delay
                double valXdacRead(-1);
                valXdacRead = (reg.read(XADC_READ) & 0x0FFF);
                if (verbose)
                    std::cout << "XADC_READ: " << valXdacRead << std::endl;
                valXdacRead = valXdacRead * XADC_READ_VAL_LSB_arr[0] + VI100_DcvUtil::PA164_OFFSET_VALUE;
                DiagSupportLib::GetTaskLimits("PA164Temperature", expectedTemp, loLim, hiLim, 0.0, 0.0, 0.0);
                if (VI100_DcvUtil::isSim())
                    valXdacRead = expectedTemp;
                measureDlogMsg.str("");
                measureDlogMsg << "PA164 Temperature";
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ valXdacRead,
                    /* expected */ expectedTemp,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Initiate scope capture and save the waveform
                FloatS1D vScopeData(tp[tpIndex].scopeSamples, 0.0);
                FloatS riseTimeScope(0.0);
                FloatS pOverShootScope(0.0);
                if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    float ch1Scale = 0.0;
                    vScopeData = scpiObj.readOscilloscopeData(scopeCh, ch1Scale);
                    // Read the rise time value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                    riseTimeScope = scpiObj.queryImmedMeasValue();
                    // Read the overshoot value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                    pOverShootScope = scpiObj.queryImmedMeasValue();
                }

                FloatS2D voltagePlotAdcV(2, adcSamplesPlot);
                FloatS2D voltagePlotAdcI(2, adcSamplesPlot);
                FloatS2D voltagePlotScope(2, tp[tpIndex].scopeSamples);

                for (int j(0); j < adcSamplesPlot; ++j){
                    voltagePlotAdcV[1][j] = measSampleAdcV[SITE_1][0][j+adcPlotBeforeCrossing];
                    voltagePlotAdcI[1][j] = measSampleAdcI[SITE_1][0][j+adcPlotBeforeCrossing];
                }

                // Dump scope read back data to csv file and plot
                for (int index = 0; index < tp[tpIndex].scopeSamples; ++index) {
                    if (VI100_DcvUtil::isSim()) {
                        vScopeData[index] = vScopeData[index] + chan*100;
                    }
                    voltagePlotScope[1][index] = vScopeData[index];
                }

                string taskName("Pulsed Force Current Test With Resistive Load");
                string taskNameFilePath("Shark_20_1_PulsedForceCurrentTestWithResistiveLoad");

                // For GNU plot header
                StringS1D scopeHeaders(2); // One figure show one curve only, includes x-axis and curve1
                scopeHeaders[0] = "Sample";
                std::string curveHeader;
                curveHeader = string(msrPin.GetChannelName(SITE_1));
                scopeHeaders[1] = curveHeader.c_str();
                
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

                    VI100_DcvUtil::xyPlot(
                        cmd.c_str(),              // cmd
                        plotPath.str().c_str(),   // file name
                        "Time unit (us)",         // x-axis label
                        "Measure Voltage",        // y-axis label
                        chartTitle.str().c_str(), // title
                        false,                    // logarithmic scale for X
                        false,                    // logarithmic scale for Y
                        0.0,                      // xMin
                        tp[tpIndex].scopeSamples, // xMax
                        0,                        // y1Min
                        0,                        // y1Max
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

                StringS1D adcHeaders(2); // One figure show one curve only, includes x-axis and curve1
                adcHeaders[0] = "Sample";
                curveHeader = string(msrPin.GetChannelName(SITE_1));
                adcHeaders[1] = curveHeader.c_str();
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
                    for (int i=0; i < adcSamplesPlot; ++i) {
                        voltagePlotAdcV[0][i] = i / scaleSize;
                    }

                    VI100_DcvUtil::WriteSVArray(voltagePlotAdcV, adcHeaders, plotPath.str(), "\t");
                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdcV, plotPath.str(), 0 /*lines*/, adcHeaders);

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
                        0,                        // y1Min
                        0,                        // y1Max
                        "",                       // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        true,                     // autoscaleY1
                        false,                    // autoscaleY2
                        false                     // logY2
                        );

                    VI100_DcvUtil::WriteSVArray(voltagePlotAdcI, adcHeaders, plotPathI.str(), "\t");
                    cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdcI, plotPathI.str(), 0 /*lines*/, adcHeaders);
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
                        0,                        // y1Min
                        0,                        // y1Max
                        "",                       // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        true,                     // autoscaleY1
                        false,                    // autoscaleY2
                        false                     // logY2
                        );
                } // if (plotAdcEanble)
                VI.ForceI(msrPin, 0, tp[tpIndex].iRange);
                VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                VI.SetBandwidth(msrPin, VI100_DcvUtil::BW160k);
                if(tpIndex == 3) {
                    VI.ForceI(anotherPin, 0, tp[tpIndex].iRange);
                    VI.Gate(anotherPin, VI_GATE_OFF_HIZ);
                    VI.SetBandwidth(anotherPin, VI100_DcvUtil::BW160k);
                    VI.SetClampsV(anotherPin, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
                    VI100_DcvUtil::SafeMode(anotheriPin);
                    VI100_DcvUtil::ConnectChannelSwitches(anotheriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(anotheriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                }
                if (!VI100_DcvUtil::isSim())
                    Cosmos::MicroSecDelay::wait(4e6); // wait 4s for each pulse
            } // testPoint loop
            VI.SetClampsV(msrPin, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
            sharkfinObj.SharkfinReset();
            if (verbose >= 1)
                sharkfinObj.SharkfinRelayRead(VI100Chs);
        } // slotItr

        //sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


// ---------------------------------------------------------------------------

void VI100_PulsedForceCurrentWithResistiveLoad::TaskCleanup(const utl_IPinML& iPins)
{
  VI100Sharkfin sharkfinObj;
  sharkfinObj.SharkfinReset();
  //sharkfinObj.SharkfinReset();
  sharkfinObj.SharkfinDutPowerDisable();
  Cosmos::MicroSecDelay::wait(1e+6);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
  Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | (ACT_SETTLE_VAL_RESET << ACT_SETTLE_VAL_OFFSET));
  }
#endif

    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
