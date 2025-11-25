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
// Module: VI100_GuardTraceRisingTime.cpp
//
// Purpose:
// Guard Trace Rising Time Checker for EDVT
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_GuardTraceRisingTime.h"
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

//=============================================================================

LTXC::DCVAPI::DiagStatus VI100_GuardTraceRisingTime::Execute(const utl_IPinML& iPins)
{
    struct vForceStruct {
        double vRange;
        double iRange;
        double vForce;
        int attenuation;
        double iClamp;
        double yPos;
        double tDiv;  // Scope Time Division
        double chScale;   // Scope Voltage Scale
        double trigLevel; // Scope Trigger Level
        int plotSamples;
        int plotBeforeCrossing;
        string testItemId;// Sequence of test item
        string vForceStr;
        double delay;

        // Constructor
        vForceStruct(
                double vRange,
                double iRange,
                double vForce,
                int attenuation,
                double iClamp,
                double yPos,
                double tDiv,
                double chScale,
                double trigLevel,
                int plotSamples,
                int plotBeforeCrossing,
                string testItemId,
                string vForceStr,
                double delay) :
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            attenuation(attenuation),
            iClamp(iClamp),
            yPos(yPos),
            tDiv(tDiv),
            chScale(chScale),
            trigLevel(trigLevel),
            plotSamples(plotSamples),
            plotBeforeCrossing(plotBeforeCrossing),
            testItemId(testItemId),
            vForceStr(vForceStr),
            delay(delay)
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
    double uiBandwidth(0.0);
    double uiForceV(0.0);
    double uiAdcPlotSamples(1000);
    double uiAdcPlotBeforeCrossing(250);
    bool enableCompensation(false);
    double uiScopeTrigLevel(0.0);
    int uiScopeYPos(0);
    double uiScopeTDiv(0.0);
    double uiScopeScale(0.0);
    bool uiScopeTrig(true);
    double scopeProbeGain(0.0);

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
    DiagSupportLib::GetCharParameter("PlotAdcEnable", plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("SelectBandwidth", uiBandwidth);
    DiagSupportLib::GetCharParameter("ForceVal", uiForceV);
    DiagSupportLib::GetCharParameter("AdcPlotSamples", uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotBeforeCrossing", uiAdcPlotBeforeCrossing);
    DiagSupportLib::GetCharParameter("EnableCompensation", enableCompensation);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeYPosition", uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTdiv", uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale", uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeTrig", uiScopeTrig);
    DiagSupportLib::GetCharParameter("ScopeProbeGain", scopeProbeGain);

    double mVTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mVTolerance, 0.0, 0.0, 0.0);
    // attenuation: 0(1X),  1(10X), 2(20X)
    std::vector<vForceStruct> tp = {
        // vRange  iRange   vForce attenuation   iClamp    yPos   tDiv    chSacle  trigLevel  plotSamples  plotBeforeCrossing  testItemId  vForceStr   delay
        // ------  -------  ------ -----------  --------  ------  ------  -------  ---------  -----------  ------------------  ----------  ---------  -------
        {    2.5,  500e-3,    2.5,          0,   500e-3,  -2.0,   50e-6,     0.5,       1.0,        1000,                450,        "1",    "2P5V",   500e-9 },
        {    5.0,  500e-3,    5.0,          0,   380e-3,  -2.0,  100e-6,     1.0,       2.0,        1000,                500,        "2",      "5V",     1e-6 },
        {   10.0,   50e-3,   10.0,          0,    50e-3,  -2.0,  100e-6,     2.0,       4.0,        1000,                550,        "3",     "10V",     1e-6 },
        {   25.0,   50e-3,   25.0,          1,    50e-3,  -2.0,  400e-6,     0.5,       1.0,        1000,                550,        "4",     "25V",     4e-6 },
        {   45.0,   40e-3,   45.0,          1,    40e-3,  -2.0,    1e-3,     1.0,       2.0,        1000,                350,        "5",     "45V",    10e-6 },
        {  100.0,   20e-3,  100.0,          1,    20e-3,  -2.0,    2e-3,     2.0,       4.0,        1000,                500,        "6",    "100V",    20e-6 },
        {    2.5,  500e-3,   -2.5,          0,   500e-3,   2.0,   50e-6,     0.5,      -1.0,        1000,                450,        "7",   "-2P5V",   500e-9 },
        {    5.0,  500e-3,   -5.0,          0,   380e-3,   2.0,  100e-6,     1.0,      -2.0,        1000,                500,        "8",     "-5V",     1e-6 },
        {   10.0,   50e-3,  -10.0,          0,    50e-3,   2.0,  100e-6,     2.0,      -4.0,        1000,                550,        "9",    "-10V",     1e-6 },
        {   25.0,   50e-3,  -25.0,          1,    50e-3,   2.0,  400e-6,     0.5,      -1.0,        1000,                550,       "10",    "-25V",     4e-6 },
        {   45.0,   40e-3,  -45.0,          1,    40e-3,   2.0,    1e-3,     1.0,      -2.0,        1000,                350,       "11",    "-45V",    10e-6 },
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
    if(enableCompensation)
        VI.SetAmmeterCompensation(viAPins, true);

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
        bool enableScopeTrace{false};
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
        constexpr int ADC_SAMPLES = 262144;
        const int tpSize = tp.size();
//        const     int adcSamplesPlot = uiAdcPlotSamples;
        const int scopeSamples = 1000;

        int pinIdx(0);
        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            string vi100Serialnum("");
            if (instr) {
                if (verbose)
                    std::cout << "VI100 Info: " << (*instr) << std::endl;
                Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
                Core::InstrumentId const &digId(digInfo.getId());
                vi100Serialnum = digId.serialNum();
            }

            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

            StringS VI100Chs("VI100_Chan");
            sharkfinObj.SharkfinGroupAdd(VI100Chs);
            sharkfinObj.SharkfinGroupSet(VI100Chs);
            sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);

            // Set up the channel according to line 1.1 in the table
            for(int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;
                // Set attenuation ratio
                int bankIdx = (chan - 1) / 8;
                if(tp[tpIndex].attenuation == 0)
                    sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                else
                    sharkfinObj.SharkfinSPI2(attenuationName[bankIdx][tp[tpIndex].attenuation]);

                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

                sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if (verbose >= 1)
                    sharkfinObj.SharkfinRelayRead(VI100Chs);
                
                // If the user setup value is not equal to 0, use the value.
                double bandwidth = (uiBandwidth == 0) ? VI100_DcvUtil::BW5k : uiBandwidth;
                double forceV = (uiForceV == 0) ? tp[tpIndex].vForce : uiForceV;
                double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                double scopeTDiv = (uiScopeTDiv == 0) ? tp[tpIndex].tDiv : uiScopeTDiv;
                double scopeScale = (uiScopeScale == 0) ? tp[tpIndex].chScale : uiScopeScale;
                int adcSamplesPlot = (uiAdcPlotSamples == 0) ? tp[tpIndex].plotSamples : uiAdcPlotSamples;
                int adcPlotBeforeCrossing = (uiAdcPlotBeforeCrossing == 0) ? tp[tpIndex].plotBeforeCrossing : uiAdcPlotBeforeCrossing;
                double yPosition = (uiScopeYPos == 0) ? tp[tpIndex].yPos : uiScopeYPos;

                // Make tpIdFormat 2 bype for simplify auto data collection
                string tpIdFormat = tp[tpIndex].testItemId;
                if (tpIdFormat.length() == 1)
                    tpIdFormat = "0" + tpIdFormat;
                std::stringstream tpInfo;
                std::stringstream tpInfoFilePath;
                tpInfo << "FV " << std::setprecision(2) << tp[tpIndex].vForce
                       << " BW " << std::setprecision(1) << Cosmos::FrequencyValue(bandwidth)
                       << " TP " << tp[tpIndex].testItemId;
    
                tpInfoFilePath << "FV_" << std::setprecision(2) << tp[tpIndex].vForce
                               << "_BW_" << std::setprecision(1) << Cosmos::FrequencyValue(bandwidth)
                               << "_TP_" << tpIdFormat;

                // Setup the scope capture:
                // Time/division: tdiv-See table below / 20MHz BW limit /
                // Single Shot Trigger: Channel 1 with trigger level /
                // Time Trigger Position: 25%/Channel 1 Position set to -3 divisions / Trigger type: Edge / Positive Slope / DC coupling
                // Channel 1 for voltage under 10V, Channel 2 for voltage above 10V.
                ChannelSource scopeCh(CHANNEL_SRC_CH1);
                ChannelSource scopeCh3(CHANNEL_SRC_CH3);
                if(tp[tpIndex].attenuation == 0)
                    scopeCh = CHANNEL_SRC_CH1;
                else if(tp[tpIndex].attenuation == 1)
                    scopeCh = CHANNEL_SRC_CH2;

                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    scpiObj.setChannelSource(scopeCh);
                    scpiObj.setRecordLength(scopeSamples);
                    FloatS recordLength = scpiObj.queryRecordLength();
                    if (verbose >= 1)
                        std::cout << "recordLength= " << (float) recordLength << std::endl;
                }
                
                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    if(tp[tpIndex].attenuation == 1)
                        scpiObj.setControlledChannel(scopeCh);
                    scpiObj.setControlledChannel(scopeCh3);

                    scpiObj.setChannelTermination(scopeCh, TERMINATION_MEG);
                    scpiObj.setChannelTermination(scopeCh3, TERMINATION_MEG);
                    // Probe Gain
                    scpiObj.setProbeGain(scopeCh, scopeProbeGain);
                    scpiObj.setProbeGain(scopeCh3, scopeProbeGain);
                    // v/div
                    scpiObj.setChannelScale(scopeCh, scopeScale);
                    scpiObj.setChannelScale(scopeCh3, scopeScale);
                    if(tp[tpIndex].attenuation == 1)
                        scpiObj.setChannelScale(scopeCh3, scopeScale * 10);
                    // t/div
                    scpiObj.setHorizontalScale(scopeTDiv);
                    // Trigger Postion
                    scpiObj.setHorizontalPosition();
                    // Shift the waveform to move down.
                    scpiObj.setChannelPosition(scopeCh, yPosition);
                    scpiObj.setChannelPosition(scopeCh3, yPosition);
                    // Channel coupling DC
                    scpiObj.setChannelCouplingMode(scopeCh, CHANNEL_COUPLING_MODE_DC);
                    scpiObj.setChannelCouplingMode(scopeCh3, CHANNEL_COUPLING_MODE_DC);
                    // 20MHz BW limit
                    scpiObj.setChannelBandwidth(scopeCh, 20e6);
                    scpiObj.setChannelBandwidth(scopeCh3, 20e6);
                    Cosmos::MicroSecDelay::wait(scopeCmdDly);
                }
                VI.SetBandwidth(msrPin, bandwidth);
                VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
                VI.SetClampsI(msrPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(msrPin, tp[tpIndex].iRange);
                VI.SetClampsI(msrPin, tp[tpIndex].iClamp, -tp[tpIndex].iClamp);

                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    scpiObj.Clear();
                    // Wait time: Delay for trigger the signal instead of the noise spike.
                    Cosmos::MicroSecDelay::wait(triggerStableDly);
                    // Scope trigger mode setup
                    scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                    scpiObj.setTriggerEdgeSource(scopeCh);
                    scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                    if(tpIndex < 6)
                        scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                    else
                        scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_FALL);
                    scpiObj.setTriggerLevel(scopeTrigLevel);
                    Cosmos::MicroSecDelay::wait(scopeCmdDly);
                }
                // Measure ADC sample data
                FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                FloatM vMeasSim(0.0);
                double timeOut = 20 * ADC_SAMPLES * tp[tpIndex].delay * 1.25;
                if(timeOut > 120)
                    timeOut = 120;
                VI.SetTimeout(timeOut);//slowest sampling rate and 25% headroom
                VI.ClearMeasurements(msrPin);
                VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, tp[tpIndex].delay, 1);
                VI.ForceV(msrPin, forceV, tp[tpIndex].vRange);
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                VI.Wait(msrPin);
                VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, vMeasSim);

                double riseTimeAdc(0);
                double startV(forceV);
                double stopV(0);
                double overshootPct(0);
                double settleTime(0);
                double slewRateAdc(0);
                double settlePct(1e-3);
                int secondOrder(0);
                VI100_DcvUtil::ProcessData(vMeasSampleAdc, riseTimeAdc, startV, stopV, slewRateAdc, overshootPct, 
                            settleTime, settlePct, secondOrder, 500e-9, verbose);
                
                // Datalog rise time
                std::stringstream DlogMsg;
                DlogMsg << "Adc Rise Time " << tpInfo.str();
                int measureIDlogId = tpIndex*10 + 1;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ riseTimeAdc,
                    /* expected */ riseTimeAdc,
                    /* loLim    */ riseTimeAdc,
                    /* hiLim    */ riseTimeAdc,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Slew rate unit is expected to be in V/uS
                // Datalog slew rate
                measureIDlogId = tpIndex*10 + 2;
                DlogMsg.str("");
                DlogMsg << "Adc Slew Rate " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ slewRateAdc,
                    /* expected */ slewRateAdc,
                    /* loLim    */ slewRateAdc,
                    /* hiLim    */ slewRateAdc,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VPUS,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Datalog settle time
                measureIDlogId = tpIndex*10 + 3;
                DlogMsg.str("");
                DlogMsg << "Adc Settle Time to 0.1% of Final Value " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ settleTime,
                    /* expected */ settleTime,
                    /* loLim    */ settleTime,
                    /* hiLim    */ settleTime,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
    
                
                // Datalog Overshoot Pct
                measureIDlogId = tpIndex*10 + 4;
                DlogMsg.str("");
                DlogMsg << "Adc Overshoot " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ overshootPct,
                    /* expected */ overshootPct,
                    /* loLim    */ overshootPct,
                    /* hiLim    */ overshootPct,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                // Datalog is Second Order
                measureIDlogId = tpIndex*10 + 5;
                DlogMsg.str("");
                DlogMsg << "Adc is Second Order " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ secondOrder,
                    /* expected */ secondOrder,
                    /* loLim    */ secondOrder,
                    /* hiLim    */ secondOrder,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_INT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Necessary delay time for scope trigger
                Cosmos::MicroSecDelay::wait(triggerStableDly);

                // Measure ADC average data
                FloatM1D measVoltage;
                FloatM simM = forceV;
                VI.MeasureVAverage(msrPin, measVoltage, simM);

                //std::stringstream DlogMsg;
                measureIDlogId = tpIndex*1000;

                double loLim(0.0);
                double hiLim(0.0);
                double expectVal(0.0);
                expectVal = forceV;
                loLim = forceV - (fabs(forceV) * mVTolerance);
                hiLim = forceV + (fabs(forceV) * mVTolerance);

                DlogMsg.str("");
                DlogMsg << "Adc MeasureV " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 20,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measVoltage[SITE_1][0],
                    /* expected */ expectVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Initiate scope capture and save the waveform
                FloatS1D inputData(scopeSamples, 0.0);
                FloatS1D ch3Data(scopeSamples, 0.0);
                FloatS riseTimeScope(0.0);
                FloatS riseTimeScopeCh3(0.0);
                FloatS OverShootScope(0.0);
                FloatS OverShootScopeCh3(0.0);
                if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    float ch1Scale = 0.0;
                    if(tp[tpIndex].attenuation == 0)
                        scpiObj.setScopeCommand("Measurement:Immed:Source1 CH1");
                    else if(tp[tpIndex].attenuation == 1)
                        scpiObj.setScopeCommand("Measurement:Immed:Source1 CH2");
                    inputData = scpiObj.readOscilloscopeData(scopeCh, ch1Scale);
                    // Read the rise time value
                    if(tpIndex < 6)
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                    else
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_FALL);
                    riseTimeScope = scpiObj.queryImmedMeasValue();
                    // Read the overshoot value
                    if(tpIndex < 6)
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                    else
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_NOVERSHOOT);
                    OverShootScope = scpiObj.queryImmedMeasValue();
                    if(verbose)
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "before set ch3", "");

                    scpiObj.setScopeCommand("Measurement:Immed:Source1 CH3");

                    ch3Data = scpiObj.readOscilloscopeData(scopeCh3, ch1Scale);
                    scpiObj.setControlledChannel(scopeCh3);
                    // Read the rise time value
                     if(tpIndex < 6)
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                    else
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_FALL);
                    riseTimeScopeCh3 = scpiObj.queryImmedMeasValue();
                    // Read the overshoot value
                    if(tpIndex < 6)
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                    else
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_NOVERSHOOT);
                    OverShootScopeCh3 = scpiObj.queryImmedMeasValue();
                }
                // Datalog rise time
                DlogMsg.str("");
                if(tpIndex < 6)
                    DlogMsg << "Scope Rise Time " << tpInfo.str();
                else
                    DlogMsg << "Scope Fall Time " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 30,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ riseTimeScope,
                    /* expected */ riseTimeScope,
                    /* loLim    */ riseTimeScope,
                    /* hiLim    */ riseTimeScope,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Datalog positive over shoot 
                DlogMsg.str("");
                DlogMsg << "Scope Overshoot " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 40,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ OverShootScope,
                    /* expected */ OverShootScope,
                    /* loLim    */ OverShootScope,
                    /* hiLim    */ OverShootScope,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Manually Scope Ch3
                // Datalog rise time
                DlogMsg.str("");
                if(tpIndex < 6)
                    DlogMsg << "Manually Scope Rise Time " << tpInfo.str();
                else
                    DlogMsg << "Manually Scope Fall Time " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 50,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ riseTimeScopeCh3,
                    /* expected */ riseTimeScopeCh3,
                    /* loLim    */ riseTimeScopeCh3,
                    /* hiLim    */ riseTimeScopeCh3,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Datalog positive over shoot 
                DlogMsg.str("");
                DlogMsg << "Manually Scope Overshoot " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 60,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ OverShootScopeCh3,
                    /* expected */ OverShootScopeCh3,
                    /* loLim    */ OverShootScopeCh3,
                    /* hiLim    */ OverShootScopeCh3,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // slew rate for rows noted as Slew-limited via the formula: Vprog * 0.8 / rise time (10-90%) (step12c)
                // Slew rate unit is expected to be in V/uS
                double slewRate(0.0);
                slewRate = (tp[tpIndex].vForce * 0.8) / (riseTimeScope * 1e6);
                double slewRateCh3(0.0);
                slewRateCh3 = (tp[tpIndex].vForce * 0.8) / (riseTimeScopeCh3 * 1e6);
                if (VI100_DcvUtil::isSim()) { // if Sim-mode, set slewRate=0, since riseTimeScope=0
                    slewRate = 0.0;
                    slewRateCh3 = 0.0;
                }
                // Datalog slew rate
                DlogMsg.str("");
                DlogMsg << "Scope Slew rate " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 70,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ slewRate,
                    /* expected */ slewRate,
                    /* loLim    */ slewRate,
                    /* hiLim    */ slewRate,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VPUS,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Datalog slew rate
                DlogMsg.str("");
                DlogMsg << "Manually Scope Slew rate " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 80,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ slewRateCh3,
                    /* expected */ slewRateCh3,
                    /* loLim    */ slewRateCh3,
                    /* hiLim    */ slewRateCh3,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VPUS,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                int crossing(0);
                for (int i = 0; i < ADC_SAMPLES; ++i) {
                    if (vMeasSampleAdc[SITE_1][i] >= (forceV/2) && tpIndex < 6) {
                        crossing = i;
                        //std::cout << "crossing: " << crossing << std::endl;
                        break;
                    }
                    else if(vMeasSampleAdc[SITE_1][i] <= (forceV/2) && tpIndex > 5) {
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

                FloatS2D voltagePlotAdc(6, plotSize);
                FloatS2D voltagePlotScope(4, scopeSamples);
                FloatS2D voltagePlotScopeCh3(4, scopeSamples);
                FloatS2D voltagePlotAllData(12, plotSize);

                for (int j(0); j < plotSize; ++j)
                    voltagePlotAdc[1][j] = vMeasSampleAdc[SITE_1][j+start];

                // Dump scope read back data to csv file and plot
                for (int index = 0; index < scopeSamples; ++index) {
                    if (VI100_DcvUtil::isSim()) {
                        inputData[index] = inputData[index] + chan*100;
                        ch3Data[index] = inputData[index] + chan*100;
                    }
                    if(tp[tpIndex].attenuation == 0 && plotScopeEnable && uiScopeTrig) {
                        voltagePlotScope[1][index] = inputData[index];
                        voltagePlotScopeCh3[1][index] = ch3Data[index];
                    }
                    else if(tp[tpIndex].attenuation != 0 && plotScopeEnable && uiScopeTrig) {
                        voltagePlotScope[1][index] = inputData[index] * 10 * 1.09;
                        voltagePlotScopeCh3[1][index] = ch3Data[index];
                    }
                }

                string taskName("Guard Trace Rising Time");
                string taskNameFilePath("Shark_17_1_GuardTraceRisingTime");
                // Save measure data to CSV
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/" << vi100Serialnum << "_" << taskNameFilePath << "_" << tpInfoFilePath.str() << ".csv";
                std::ofstream csvFile;
                csvFile.open(csvFullPath.str());
                csvFile << "Slot=" << slot << " Chan=" << chan << ",ADC data,Scope data,Manually channel" << std::endl;

                // For scopeSamples != adcSamplesPlot, add "0" to have the equate sample number
                int dataSize = (scopeSamples > plotSize) ? scopeSamples : plotSize;
                for (int index = 0; index < dataSize; ++index) {
                    if (index < plotSize)
                        csvFile << "," << voltagePlotAdc[1][index];
                    else
                        csvFile << "," << "";
                    if (index < scopeSamples)
                        csvFile << "," << voltagePlotScope[1][index];
                    else
                        csvFile << "," << "";
                    if (index < scopeSamples)
                        csvFile << "," << voltagePlotScopeCh3[1][index] << std::endl;
                    else
                        csvFile << "," << "" << std::endl;
                }
                csvFile.close();
                voltagePlotAllData[1] = voltagePlotAdc[1];
                voltagePlotAllData[2] = voltagePlotScope[1];
                voltagePlotAllData[3] = voltagePlotScopeCh3[1];

                // For GNU plot header
                StringS1D allHeaders(12); // One figure show one curve only, includes x-axis and curve1
                std::string curveHeader;
                
                if ((plotScopeEnable && uiScopeTrig) || plotAdcEnable) {
                    allHeaders[0] = "Sample";
                    if(tpIndex < 6)
                        curveHeader = "ADC Rise Time: " + std::to_string(riseTimeAdc) + "Sec";
                    else
                        curveHeader = "ADC Fall Time: " + std::to_string(riseTimeAdc) + "Sec";
                    allHeaders[4] = curveHeader.c_str();
                    curveHeader = "ADC Slew Rate: " + std::to_string(slewRateAdc) + "V/uS";
                    allHeaders[5] = curveHeader.c_str();
                    curveHeader = "ADC Settle Time: " + std::to_string(settleTime) + "Sec";
                    allHeaders[6] = curveHeader.c_str();
                    curveHeader = "ADC Overshoot: " + std::to_string(overshootPct) + "%";
                    allHeaders[7] = curveHeader.c_str();
                    if(tpIndex < 6)
                        curveHeader = "Scope Rise Time: " + std::to_string(riseTimeScope) + "Sec";
                    else
                        curveHeader = "Scope Fall Time: " + std::to_string(riseTimeScope) + "Sec";
                    allHeaders[8] = curveHeader.c_str();
                    curveHeader = "Scope Slew Rate: " + std::to_string(slewRate) + "V/uS";
                    allHeaders[9] = curveHeader.c_str();
                    if(tpIndex < 6)
                        curveHeader = "Manually Rise Time: " + std::to_string(riseTimeScopeCh3) + "Sec";
                    else
                        curveHeader = "Manually Fall Time: " + std::to_string(riseTimeScopeCh3) + "Sec";
                    allHeaders[10] = curveHeader.c_str();
                    curveHeader = "Manually Slew Rate: " + std::to_string(slewRateCh3) + "V/uS";
                    allHeaders[11] = curveHeader.c_str();
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan) + "_Scope";
                    allHeaders[2] = curveHeader.c_str();
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan) + "_Manually";
                    allHeaders[3] = curveHeader.c_str();
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    allHeaders[1] = curveHeader.c_str();
                    // Title of chart
                    std::stringstream chartTitle;
                    chartTitle << taskName << "_" << tpInfo.str() << "_" << curveHeader << "_AllData";
                    // File path
                    std::stringstream plotPath;
                    plotPath << dataPath << "/" 
                             << taskNameFilePath << "_" << tpInfoFilePath.str() << "_Type_AllData_" << curveHeader;

                    // plot x-axis value =====
                    const int SCOPE_X_DIV_SIZE = 10;
                    double scaleSize(0.0);
                    // Exception case
                    if (scopeTDiv == 0 || scopeSamples == 0) {
                        std::cout << "** Exception: scopeTDiv=" << scopeTDiv << " scopeSamples=" << scopeSamples << std::endl;
                        continue;
                    }
                    double measTime = scopeTDiv * SCOPE_X_DIV_SIZE;
                    double sampleRate = scopeSamples / measTime;

                    // Scale x-axis with the fixed time unit (us)
                    // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                    scaleSize = 1e-6 * sampleRate;
                    for (int i=0; i < scopeSamples; ++i)
                        voltagePlotAllData[0][i] = i / scaleSize;

                    VI100_DcvUtil::WriteSVArray(voltagePlotAllData, allHeaders, plotPath.str(), "\t");
                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAllData, plotPath.str(), 0 /*lines*/, allHeaders);

                    double yMax = forceV + forceV * 0.1;
                    double yMin = 0 - forceV * 0.1;
                    if(tpIndex > 5) {
                        yMax = 0 + fabs(forceV) * 0.1;
                        yMin = forceV - fabs(forceV) * 0.1;
                    }
                    VI100_DcvUtil::xyPlot(
                        cmd.c_str(),              // cmd
                        plotPath.str().c_str(),   // file name
                        "Time unit (us)",         // x-axis label
                        "Measure Voltage",        // y-axis label
                        chartTitle.str().c_str(), // title
                        false,                    // logarithmic scale for X
                        false,                    // logarithmic scale for Y
                        0.0,                      // xMin
                        scopeSamples,             // xMax
                        yMin,                     // y1Min
                        yMax,                     // y1Max
                        "",                       // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        false,                    // autoscaleY1
                        false,                    // autoscaleY2
                        false                     // logY2
                        );
                } // if (plotScopeEanble)
                VI.ForceV(msrPin, 0, tp[tpIndex].vRange);
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                sharkfinObj.SharkfinSPI2("0,0");
                // The next test point is the negative side, so the rail voltage needs to be restored to +/-1.5V.
                if(tpIndex == 5) {
                    VI.SetRailsV(msrPin, 1.5, -1.5);
                    VI.EnableAutomaticRails(msrPin);
                }
            } // testPoint loop

            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

            // TODO: Better to disconnect switches that were connected. Call the
            // reset at the end of all pins
            sharkfinObj.SharkfinReset();
            if (verbose >= 1)
                sharkfinObj.SharkfinRelayRead(VI100Chs);
        } // utl_IPinMLIter
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    if(enableCompensation)
        VI.SetAmmeterCompensation(viAPins, false);
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


// ---------------------------------------------------------------------------

void VI100_GuardTraceRisingTime::TaskCleanup(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.SetAmmeterCompensation(viAPins, false);
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
