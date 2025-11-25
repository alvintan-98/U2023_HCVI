/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageBandwidthTransients.cpp
//
// Purpose: Change the bandwidth, verify the transient.
//
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceVoltageBandwidthTransients.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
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
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 registers
#include <string.h>
#include <ctime>
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageBandwidthTransients::Execute(const utl_IPinML& iPins)
{
    struct vForceStruct 
    {
        double vForce;
        double vRange;
        double bwRange1;
        double bwRange2;
        double iRange;
        double iClamp;
        double tDiv;  // Scope Time Division
        double trigLevel; // Scope Trigger Level
        double chScale;   // Scope Voltage Scale
        string bwRng1Str;
        string bwRng2Str;
        string testItemId;
        int    adcPlotSamples;
        int    adcPlotStart;

        // Constructor
        vForceStruct(
                double vForce,
                double vRange,
                double bwRange1,
                double bwRange2,
                double iRange,
                double iClamp,
                double tDiv,
                double trigLevel,
                double chScale,
                string bwRng1Str,
                string bwRng2Str,
                string testItemId,
                int    adcPlotSamples,
                int    adcPlotStart) :
            vForce(vForce),
            vRange(vRange),
            bwRange1(bwRange1),
            bwRange2(bwRange2),
            iRange(iRange),
            iClamp(iClamp),
            tDiv(tDiv),
            trigLevel(trigLevel),
            chScale(chScale),
            bwRng1Str(bwRng1Str),
            bwRng2Str(bwRng2Str),
            testItemId(testItemId),
            adcPlotSamples(adcPlotSamples),
            adcPlotStart(adcPlotStart)  {}
    };
    
    std::vector<vForceStruct> tp = {
        // vForce vRange bwRange1 bwRange2 iRange iClamp    tDiv trigLevel chSacle bwRng1Str bwRng2Str testItemId adcPlotSamples adcPlotStart
        // ------ ------ -------- -------- ------ ------  ------- --------- ------- --------- --------- ---------- -------------- ------------
        {    0.0,   2.5,     5e3,   10e3,   5e-3,  5e-3,  200e-6,     0.06,   0.05,   "5kHz",  "10kHz",       "1",         10000,         0 },
        {    0.0,   2.5,     5e3,   20e3,   5e-3,  5e-3,  200e-6,     0.06,   0.05,   "5kHz",  "20kHz",       "2",         10000,         0 },
        {    0.0,   2.5,     5e3,   40e3,   5e-3,  5e-3,  200e-6,     0.06,   0.05,   "5kHz",  "40kHz",       "3",         10000,         0 },
        {    0.0,   2.5,     5e3,   80e3,   5e-3,  5e-3,  200e-6,     0.06,   0.05,   "5kHz",  "80kHz",       "4",         10000,         0 },
        {    0.0,   2.5,     5e3,  160e3,   5e-3,  5e-3,   20e-6,     0.06,    0.1,   "5kHz", "160kHz",       "5",         10000,         0 },
        {    0.0,   2.5,    10e3,   20e3,   5e-3,  5e-3,   20e-6,     0.06,    0.1,  "10kHz",  "20kHz",       "6",         10000,         0 },
        {    0.0,   2.5,    10e3,   40e3,   5e-3,  5e-3,   20e-6,     0.06,    0.5,  "10kHz",  "40kHz",       "7",         10000,         0 },
        {    0.0,   2.5,    10e3,   80e3,   5e-3,  5e-3,   20e-6,     0.06,    0.5,  "10kHz",  "80kHz",       "8",         10000,         0 },
        {    0.0,   2.5,    10e3,  160e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "10kHz", "160kHz",       "9",         10000,         0 },
        {    0.0,   2.5,    20e3,   40e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "20kHz",  "40kHz",      "10",         10000,         0 },
        {    0.0,   2.5,    20e3,   80e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "20kHz",  "80kHz",      "11",         10000,         0 },
        {    0.0,   2.5,    20e3,  160e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "20kHz", "160kHz",      "12",         10000,         0 },
        {    0.0,   2.5,    40e3,   80e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "40kHz",  "80kHz",      "13",         10000,         0 },
        {    0.0,   2.5,    40e3,  160e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "40kHz", "160kHz",      "14",         10000,         0 },
        {    0.0,   2.5,    80e3,  160e3,   5e-3,  5e-3,   20e-6,     0.06,   0.05,  "80kHz", "160kHz",      "15",         10000,         0 }
    };

    bool testPassed = true;
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose       (0);
    auto dataPath = "/tmp";
    bool plotScopeEnable = true;
    bool plotAdcEnable   = false;
    bool plotNoPersist   = true; // Close the figure right after the display
    int  selectedTpIdx (0); // Default(0) to run all testpoint.

    double uiScopeTrigLevel (0.0);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    double scopeProbeGain   (0.0);
    int    uiScopeYPos      (0);
    int    uiAdcPlotSamples (0);
    int    uiAdcPlotStart   (0);
    
    double uiForceV   (0.0);
    double uiVRange   (0.0);
    double uiBWRange1 (0.0);
    double uiBWRange2 (0.0);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);

    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",      uiAdcPlotStart);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeYPosition",    uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    
    DiagSupportLib::GetCharParameter("Task1_ForceVal",     uiForceV);
    DiagSupportLib::GetCharParameter("Task1_VRange",       uiVRange);
    DiagSupportLib::GetCharParameter("Task1_BWRange1",     uiBWRange1);
    DiagSupportLib::GetCharParameter("Task1_BWRange2",     uiBWRange2);

    double mVTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mVTolerance, 0.0, 0.0, 0.0);

    // Get time stamp for CSV file name information
    time_t now  = time(0);
    tm *tmLocal = localtime(&now);
    // Time info format "MonDayHourMin". ex: 08271215
    char str[16];
    strftime(str, 16, "%m%d%H%M", tmLocal);
    string timeInfo(str);

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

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

        // Connect to USB
        SCPI scpiObj("USB1::0x699::0x052c::B013386::INSTR", enableScopeTrace);
        const int scopeSamples = 1000;
        // Scope: Waveform transfer command
        if(!VI100_DcvUtil::isSim()) {
            scpiObj.setRecordLength(scopeSamples);
            FloatS recordLength = scpiObj.queryRecordLength();
            if (verbose >= 1)
                std::cout << "recordLength= " << (float) recordLength << std::endl;
        }

        int pinIdx {0};
        for (utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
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

            VI100_DcvUtil::SafeMode(msriPin);
            // Program the setup with standard APIs for both the VI100 channel 1 and the Sharkfin
            // a.VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            // b.Sharkfin: Close HS, HF, and DMM (Voltmter) relays for channel under test to the Kelvin connection on an open load
            StringS VI100Chs("VI100_Chan");
            sharkfinObj.SharkfinGroupAdd(VI100Chs);
            sharkfinObj.SharkfinGroupSet(VI100Chs);
            sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);

            // One sharkfin load bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;
            sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);

            if (verbose >= 1)
                sharkfinObj.SharkfinRelayRead(VI100Chs);
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            // Run each testpoint
            const int tpSize = tp.size();
            for (int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;

                // If the user setup value is not equal to 0, use the value.
                double forceV = (uiForceV == 0)    ? tp[tpIndex].vForce  : uiForceV;
                double vRange = (uiVRange == 0)    ? tp[tpIndex].vRange  : uiVRange;
                double bwRng1  = (uiBWRange1 == 0)   ? tp[tpIndex].bwRange1 : uiBWRange1;
                double bwRng2  = (uiBWRange2 == 0)   ? tp[tpIndex].bwRange2 : uiBWRange2;
                double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                double scopeTDiv      = (uiScopeTDiv == 0)      ? tp[tpIndex].tDiv : uiScopeTDiv;
                double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale : uiScopeScale;
                int    adcPlotSamples = (uiAdcPlotSamples == 0) ? tp[tpIndex].adcPlotSamples : uiAdcPlotSamples;
                int    adcPlotStart   = (uiAdcPlotStart == -1)  ? tp[tpIndex].adcPlotStart : uiAdcPlotStart;

                // Setup the scope capture
                // tdiv / 20MHz BW limit /
                // Single Shot Trigger: Channel 1 with 25mV trigger level / Time Trigger Position: 25% / 
                // Channel 1 Position set to 0 divisions / Trigger type: Edge/Positive Slope/AC coupling)
                if (!VI100_DcvUtil::isSim()) {
                    // Probe Gain
                    scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                    // v/div
                    scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeScale);
                    // t/div
                    scpiObj.setHorizontalScale(scopeTDiv);
                    // Trigger Postion
                    scpiObj.setHorizontalPosition();
                    // Shift the waveform to move down.
                    scpiObj.setChannelPosition(CHANNEL_SRC_CH1, uiScopeYPos);
                    // Channel coupling mode
                    scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_AC);
                }

                // Set up the channel (Mode, BW, F Val, V Rng1, I Rng, Clamp)
                VI.SetBandwidth(msrPin, bwRng1);
                VI.SetMeasureIRange(msrPin, tp[tpIndex].iRange);
                VI.Force(msrPin, VI_FORCE_V, forceV, vRange, tp[tpIndex].iClamp, -tp[tpIndex].iClamp);

                // Gate:on
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                // Wait 500us
                Cosmos::MicroSecDelay::wait(500);

                // axis0=vRng2,vRng1; axis1=X,Y; axis2=data
                FloatS3D voltagePlotAdc   (2, 2, adcPlotSamples);
                FloatS3D voltagePlotScope (2, 2, scopeSamples);
                constexpr int vRng2Idx = 0;
                constexpr int vRng1Idx = 1;
                string taskNameFilePath ("Shark_2_8_FVTransientsSwitchingBWRanges"); // Task Name for csv and plot file
                // Fist, change bandwidth range to bwRng2. Second, Change bandwidth range to bwRng1
                for (int rptCnt = 0; rptCnt < 2; ++rptCnt) {
                    double bwRng (0.0);
                    std::stringstream tpInfo;
                    std::stringstream tpInfoPlotFilePath;
                    bool changeToLargeBWRng;
                    // Make tpIdFormat 2 bype for simplify auto data collection
                    string tpIdFormat = tp[tpIndex].testItemId;
                    if (tpIdFormat.length() == 1)
                        tpIdFormat = "0" + tpIdFormat;
                    if (rptCnt == vRng2Idx) {
                        bwRng    = bwRng2;
                        changeToLargeBWRng = true;
                        tpInfo << "FVRng " << std::setprecision(2) << Cosmos::VoltageValue(vRange)
                               << "BW "  << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1)
                               << " to "  << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2)
                               << " TP "  << tp[tpIndex].testItemId;
                        tpInfoPlotFilePath << "FVRng_" << tp[tpIndex].vRange << "V"
                                           << "_BW_" << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1)
                                           << "_to_" << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2)
                                           << "_TP_" << tpIdFormat;
                    }
                    else if (rptCnt == vRng1Idx) {
                        bwRng    = bwRng1;
                        changeToLargeBWRng = false;
                        tpInfo << "FVRng " << std::setprecision(2) << Cosmos::VoltageValue(vRange)
                               << "BW "  << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2)
                               << " to "  << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1)
                               << " TP " << tp[tpIndex].testItemId;
                        tpInfoPlotFilePath << "FVRng_" << tp[tpIndex].vRange << "V"
                                           << "_BW_" << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2)
                                           << "_to_" << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1)
                                           << "_TP_" << tpIdFormat;
                    }

                    // First measure ===
                    // Initiate scope capture
                    if (!VI100_DcvUtil::isSim()) {
                        scpiObj.Clear();
                        // Scope trigger mode
                        scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                        scpiObj.setTriggerEdgeSource(CHANNEL_SRC_CH1);
                        scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                        scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                        scpiObj.setTriggerLevel(scopeTrigLevel);
                        Cosmos::MicroSecDelay::wait(scopeCmdDly);
                    }

                    VI.ClearMeasurements(msrPin);
                    constexpr int ADC_SAMPLES (262144);
                    VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r10V, ADC_SAMPLES, UTL_VOID, 1);
                    VI.SetBandwidth(msrPin, bwRng);

                    // Necessary delay time for scope trigger
                    Cosmos::MicroSecDelay::wait(triggerStableDly);

                    // Read scope capture data ===
                    FloatS1D inputData1(scopeSamples, 0.0);
                    FloatS   amplitudeScope(0.0);
                    if (!VI100_DcvUtil::isSim()) {
                        float ch1Scale = 0.0;
                        inputData1 = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                        // Read the amplitude value
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_AMPLITUDE);
                        amplitudeScope = scpiObj.queryImmedMeasValue();
                    }

                    // Datalog the amplitude value
                    int measureIDlogId = tpIndex*1000 + 10*rptCnt;
                    std::stringstream DlogMsg;

                    DlogMsg.str("");
                    DlogMsg << "Amplitude vRange " << tpInfo.str();

                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureIDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ amplitudeScope,
                        /* expected */ amplitudeScope,
                        /* loLim    */ amplitudeScope,
                        /* hiLim    */ amplitudeScope,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ DlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    // Dump scope read back data to csv file and plot
                    for (int i = 0; i < scopeSamples; ++i)
                        voltagePlotScope[rptCnt][1][i] = inputData1[i];

                    FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                    VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, 0.0);
                    
                    // Get the data size of "adcPlotSamples" start from "uiAdcPlotStart" of vMeasSampleAdc
                    if ((adcPlotStart + adcPlotSamples) > ADC_SAMPLES) {
                        adcPlotStart = 0;
                        std::cout << "CAUTION: adcPlotStart + adcPlotSamples) should less than max sample size <262144>" << std::endl;
                    }
                    for (int i = 0; i < adcPlotSamples; ++i)
                        voltagePlotAdc[rptCnt][1][i] = vMeasSampleAdc[SITE_1][adcPlotStart + i];

                    // Show plot
                    std::string curveHeader;
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    StringS1D headers(2);
                    headers[0] = "Sample";
                    headers[1] = curveHeader.c_str();
                    string taskName ("FV Transients Switching Bandwidth");
                    if (plotScopeEnable) {
                        std::stringstream chartTitle;
                        chartTitle << taskName << " " << tpInfo.str() << " Scope Data";

                        std::stringstream plotPath;
                        if (changeToLargeBWRng)
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath<< "_SmallToLarge_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;
                        else
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath<< "_LargeToSmall_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;

                        // plot x-axis value =====
                        const int SCOPE_X_DIV_SIZE = 10;
                        double scaleSize {0};
                        // Exception case
                        if (scopeTDiv == 0 || scopeSamples == 0) {
                            std::cout << "** Exception: scopeTDiv=" << scopeTDiv << " scopeSamples=" << scopeSamples << std::endl;
                            continue;
                        }
                        double measTime   = scopeTDiv * SCOPE_X_DIV_SIZE;
                        double sampleRate = scopeSamples / measTime;
                        // Scale x-axis with the fixed time unit (us)
                        // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                        scaleSize = 1e-6 * sampleRate;
                        for (int i = 0; i < scopeSamples; ++i)
                            voltagePlotScope[rptCnt][0][i] = i / scaleSize;

                        VI100_DcvUtil::WriteSVArray(voltagePlotScope[rptCnt], headers, plotPath.str(), "\t");
                        std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotScope[rptCnt], plotPath.str(), 0 /*lines*/, headers);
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
                            -0.1,                  // y1Min
                            0.1,                   // y1Max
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

                    if (plotAdcEnable) {
                        std::stringstream chartTitle;
                        chartTitle << taskName << " " << tpInfo.str() << " ADC Data";

                        std::stringstream plotPath;
                        if (changeToLargeBWRng)
                            plotPath << dataPath << "/"
                                     << taskNameFilePath<< "_SmallToLarge_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;
                        else
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath<< "_LargeToSmall_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;

                        // plot x-axis value =====
                        double scaleSize {0};
                        const int ADC_SAMPLE_RATE = 2e+6;;
                        // Scale x-axis with the fixed time unit (us)
                        // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                        scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                        for (int i = 0; i < adcPlotSamples; ++i)
                            voltagePlotAdc[rptCnt][0][i] = i / scaleSize;

                        VI100_DcvUtil::WriteSVArray(voltagePlotAdc[rptCnt], headers, plotPath.str(), "\t");
                        std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc[rptCnt], plotPath.str(), 0 /*lines*/, headers);
                        VI100_DcvUtil::xyPlot(
                            cmd.c_str(),              // cmd
                            plotPath.str().c_str(),   // file name
                            "Time unit (us)",         // x-axis label
                            "Measure Voltage",        // y-axis label
                            chartTitle.str().c_str(), // title
                            false,                    // logarithmic scale for X
                            false,                    // logarithmic scale for Y
                            0.0,                      // xMin
                            adcPlotSamples  ,         // xMax
                            -0.007,                  // y1Min
                            0.007,                   // y1Max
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
                } // for loop: rptCnt

                std::stringstream tpInfoCsvFilePath;
                tpInfoCsvFilePath << "FVRng_" << tp[tpIndex].vRange << "V"
                                  << "_BW_" << std::setprecision(1) << Cosmos::FrequencyValue(bwRng1)
                                  << "_to_" << std::setprecision(1) << Cosmos::FrequencyValue(bwRng2)
                                  << "_TP"  << tp[tpIndex].testItemId;
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/" << taskNameFilePath << "_" << tpInfoCsvFilePath.str() << ".csv";
//                std::cout << "tpInfoCsvFilePath: " << tpInfoCsvFilePath.str() << std::endl;
//                std::cout << "csvFullPath: " << csvFullPath.str() << std::endl;
                std::ofstream csvFile;
                csvFile.open(csvFullPath.str(), std::ios::out);

                // For scopeSamples != adcPlotSamples, add "0" to have the equate sample number
                int dataSize = (scopeSamples > adcPlotSamples) ? scopeSamples : adcPlotSamples;
                csvFile << "Slot=" << slot << " Chan=" << chan
                        << "," << "Scope(" << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1) << "To "  << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2) << ")"
                        << "," << "Scope(" << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2) << "To "  << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1) << ")"
                        << "," << "ADC("   << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1) << "To "  << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2) << ")"
                        << "," << "ADC("   << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange2) << "To "  << std::setprecision(2) << Cosmos::FrequencyValue(tp[tpIndex].bwRange1) << ")";
                for (int i = 0; i < dataSize; ++i) {
                    if (i < scopeSamples)
                        csvFile << "," << voltagePlotScope[vRng2Idx][1][i] << "," << voltagePlotScope[vRng1Idx][1][i];
                    else
                        csvFile << "," << "" << "," << "";

                    if (i < adcPlotSamples)
                        csvFile << "," << voltagePlotAdc[vRng2Idx][1][i] << "," << voltagePlotAdc[vRng1Idx][1][i] << std::endl;
                    else
                        csvFile << "," << "" << "," << "" << std::endl;
                }
                csvFile.close();

                // Force Voltage to 0V/Gate:off
                // Specify and keep the vRng to avoid vRng auto change by fvValue
                VI.ForceV(msrPin, 0.0, vRange);
                VI100_DcvUtil::IsZeroVolts(msriPin);

                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
            } // forloop testPoint

            // Reset
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

            sharkfinObj.SharkfinReset();
        } // utl_IPinMLIter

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

void VI100_ForceVoltageBandwidthTransients::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
// ----------------------------------------------------------------------------

