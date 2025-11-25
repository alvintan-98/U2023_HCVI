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
// Module: VI100_ForceCurrentSettlingTime.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceCurrentSettlingTime.h"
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
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include <string.h>
#include <ctime>
#include "dev/PinGroupFilter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
using namespace LTXC::PHX_VI100::SEG1::VIC;
//=============================================================================
// For testing all channels individually, set force mode to FI, with all parameters (BW, V Rng, I Rng, F Val).
//
// 1.  Use the SMC+ in engineering mode
// 2.  Program the setup with standard APIs for both the VI100 channel 1 and the Sharkfin
//   a.  VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
//   b.  Sharkfin: Close HS, HF, DMM (Voltmeter), 
//       and appropriate resistor relays as shown in the table below to provide the Kelvin connection at the resistive load
//   c.  Note: Sharkfin Documentation to refer to commands.
//   d.  Note: Sharkfin commands must have each a 30 ms delay.
// 3.  Setup the scope capture
//   a.  Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling
//   b.  Time/division: tdiv-See table below/20MHz BW limit
//   c.  Trigger input Channel 1 with 25mV trigger level/Time Trigger Position: 25%
//   d.  Set Channel 1 Position set to -2 divisions, Voltage/division: vdiv - See table below
// 4.  Channel 1 position set to -3 divisions. Trigger type: Edge. Positive Slope. DC coupling
// 5.  Set up the channel according to line 1.1 in the table below (Mode, BW, V Rng, I Rng, Clamp)
// 6.  Wait 10us
// 7.  Set F Val according to line 1.1, Gate:On
// 8.  Initiate scope capture
// 9.  Wait TWait
// 10. Program F Val back to 0 A / Gate:Off_HiZ
// 11. Wait TWait
// 12. Datalog rise time, Settling Time to 0.1%, percent overshoot, percent undershoot, save scope waveform
// 13. Repeat steps 2-12 for remaining rows in Table 1 below
// 14. Repeat Steps 2-13 for channels 2 to 32
//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_ForceCurrentSettlingTime::Execute(const utl_IPinML& iPins)
{
    struct iForceStruct
    {
        LOAD_TYPE rLoadType;
        double rLoadVal;
        double bandwidth;
        double vRange;
        double iRange;
        double iForce;
        double vClamp;
        double scopeTDiv;      // Scope Time Division
        double scopeChScale;   // Scope Voltage Scale
        int    scopeYPos;
        double scopeTrigLevel;
        string testItemId;
        int    adcPlotSamples;
        int    adcPlotStart;
        string rLoadStr;

        // Constructor
        iForceStruct(
                LOAD_TYPE rLoadType,
                double rLoadVal,
                double bandwidth,
                double vRange,
                double iRange,
                double iForce,
                double vClamp,
                double scopeTDiv,
                double scopeChScale,
                int    scopeYPos,
                double scopeTrigLevel,
                string testItemId,
                int    adcPlotSamples,
                int    adcPlotStart,
                string rLoadStr) :
            rLoadType(rLoadType),
            rLoadVal(rLoadVal),
            bandwidth(bandwidth),
            vRange(vRange),
            iRange(iRange),
            iForce(iForce),
            vClamp(vClamp),
            scopeTDiv(scopeTDiv),
            scopeChScale(scopeChScale),
            scopeYPos(scopeYPos),
            scopeTrigLevel(scopeTrigLevel),
            testItemId(testItemId),
            adcPlotSamples(adcPlotSamples),
            adcPlotStart(adcPlotStart),
            rLoadStr(rLoadStr)  {}
    };

    bool   testPassed      {true};
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int    verbose         {0};
    bool   plotScopeEnable {true};
    bool   plotAdcEnable   {false};
    bool   plotNoPersist   {true}; // Close the figure right after the display
    // Default(0) to run all testpoint.
    int    selectedTpIdx   {0};
    auto   dataPath     = "/tmp";
    int    measAvgSamples  {2048};
    int    uiAdcPlotSamples (1000);
    int    uiAdcPlotStart   (0);

    double uiBandWidth  {0.0};
    double uiForceI     {0.0};

    double uiScopeTDiv      {0.0};
    double uiScopeChScale   {0.0};
    double uiScopeTrigLevel {0.0};
    bool   uiScopeTrig      (true);
    double scopeProbeGain   (0.0);
    // Default(-2) to show the rising waveform.
    int    uiScopeYPos      {-2};
    bool   enableActiveSettleDump(false);
    bool   dumpData(false);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose",           verbose);
    DiagSupportLib::GetCharParameter("PlotScopeEnable",   plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",     plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",     plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx",      selectedTpIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath",      dataPath);
    DiagSupportLib::GetCharParameter("MeasAvgSamples",    measAvgSamples);
    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",      uiAdcPlotStart);
    DiagSupportLib::GetCharParameter("BandWidth",         uiBandWidth);
    DiagSupportLib::GetCharParameter("IForceVal",         uiForceI);
    DiagSupportLib::GetCharParameter("ScopeTDiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeChScale",      uiScopeChScale);
    DiagSupportLib::GetCharParameter("ScopeYPosition",    uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("EnableActiveSettleDump", enableActiveSettleDump);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);

    std::vector<iForceStruct> tp = {
        // rLoadType rLoadVal bandwidth vRange  iRange  iForce vClamp scopeTDiv scopeChSacle scopeYPos scopeTrigLevel testItemId adcPlotSamples adcPlotStart  rLoadStr
        // --------- -------- --------- ------  ------  ------ ------ --------- ------------ --------- -------------- ---------- -------------- ------------  --------
        {        R1,       1,      5e3,  1.25,  50e-3,  50e-3,   1.0,     1e-3,        0.02,        2,       0.025,       "1",            2000,           0,    "1ohm" },
        {       R10,      10,      5e3,  1.25,   5e-3,   5e-3,   1.0,   100e-6,        0.02,        2,       0.025,       "2",            1000,           0,   "10ohm" },
        {      R100,     100,      5e3,  1.25, 500e-6, 500e-6,   1.0,   100e-6,        0.02,        2,       0.025,       "3",            1000,           0,  "100ohm" },
        {       R1K,     1e3,      5e3,  1.25,  50e-6,  50e-6,   1.0,   100e-6,        0.02,        2,       0.025,       "4",            1000,           0,   "1kohm" },
        {      R10K,    10e3,      5e3,  1.25,   5e-6,   5e-6,   1.0,   100e-6,        0.02,        2,       0.025,       "5",            1000,           0,  "10kohm" },
        {     R100K,   100e3,      5e3,  1.25, 500e-9, 500e-9,   1.0,   100e-6,        0.02,        2,       0.025,       "6",            2000,           0, "100kohm" },
        {        R1,       1,      5e3,  1.25, 500e-3, 180e-3,   1.0,     1e-3,        0.04,        2,       0.025,       "7",            4000,           0,    "1ohm" },
        {       R10,      10,     10e3,  1.25,   5e-3,   5e-3,   1.0,    50e-6,        0.02,        2,       0.025,       "8",             400,           0,   "10ohm" },
        {       R10,      10,     20e3,  1.25,   5e-3,   5e-3,   1.0,    50e-6,        0.02,        2,       0.025,       "9",             200,           0,   "10ohm" },
        {       R10,      10,     40e3,  1.25,   5e-3,   5e-3,   1.0,    50e-6,        0.02,        2,       0.025,      "10",             200,           0,   "10ohm" },
        {       R10,      10,     80e3,  1.25,   5e-3,   5e-3,   1.0,    10e-6,        0.02,        2,       0.025,      "11",             200,           0,   "10ohm" },
        {       R10,      10,    160e3,  1.25,   5e-3,   5e-3,   1.0,    10e-6,        0.02,        2,       0.025,      "12",             200,           0,   "10ohm" },
        {       R10,      10,    320e3,  1.25,   5e-3,   5e-3,   1.0,   100e-6,        0.02,        2,       0.025,      "13",             200,           0,   "10ohm" },
        //{       R10,      10,    640e3,     5,   5e-3,   5e-3,   3.3,   100e-6,        0.02,        2,       0.025,      "14",             200,           0,   "10ohm" }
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
    VI.EnableAutomaticRails(viAPins);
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
    
        // Connect to USB
        SCPI scpiObj("USB1::0x699::0x052c::B013386::INSTR", enableScopeTrace);
    
        const int scopeSamples = 1000;
        // Scope: Waveform transfer command
        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
            scpiObj.setChannelSource(CHANNEL_SRC_CH1);
            scpiObj.setRecordLength(scopeSamples);
            FloatS recordLength = scpiObj.queryRecordLength();
            if (verbose >= 1)
                std::cout << "recordLength= " << (float) recordLength << std::endl;
        }
    
        // Repeat Steps 2-13 for channels 2 to 32 (step14)
        int pinIdx {0};
        for (utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            PinM       msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int        slot = (*pinItr).GetBoardSlot();
            int        chan = (*pinItr).GetBoardChannel() + 1;
    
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
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            // Program the setup with standard APIs for both the VI100 channel 1 and the Sharkfin (step2)
            // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote). (step2a)
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    
            // Repeat steps 2-12 for all test item (step13)
            int tpSize = tp.size();
            for (int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;
    
                // Sharkfin: Close HS, HF, DMM (Voltmeter), and appropriate resistor relays to provide the Kelvin connection at the resistive load (step2b)
                StringS sharkfinChRly("ChRly");
                sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                // Add to the active group
                sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
                // One sharkfin load bank w/ 8 channels
                int bankIdx = (chan - 1) / 8;
                sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                // Sharkfin: Close appropriate resistor relays (step2b)
                sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                
                if (verbose >= 1)
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    
                // If the user setup value is not equal to 0, use the value.
                double bwRng  = (uiBandWidth == 0) ? tp[tpIndex].bandwidth : uiBandWidth;
                double forceI = (uiForceI == 0)    ? tp[tpIndex].iForce : uiForceI;
    
                std::stringstream tpInfo;
                std::stringstream tpInfoFilePath;
                // Make tpIdFormat 2 bype for simplify auto data collection
                string tpIdFormat = tp[tpIndex].testItemId;
                if (tpIdFormat.length() == 1)
                    tpIdFormat = "0" + tpIdFormat;
                tpInfo << "BW "     << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                       << " FI "    << std::setprecision(1) << Cosmos::AmperageValue(forceI)
                       << " RLoad " << tp[tpIndex].rLoadStr
                       << " TP "    << tp[tpIndex].testItemId;
                tpInfoFilePath << "BW_"     << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                               << "_FI_"    << std::setprecision(1) << Cosmos::AmperageValue(forceI)
                               << "_RLoad_" << tp[tpIndex].rLoadStr
                               << "_TP_"    << tpIdFormat;
    
                const int SCOPE_X_DIV_SIZE (10);
                const int ADC_SAMPLE_RATE (2e+6);
                double    tDivCalc (0.0);
                const int adcPlotSamples = (uiAdcPlotSamples  != 0)? uiAdcPlotSamples : tp[tpIndex].adcPlotSamples;
                tDivCalc = static_cast <double> ((double)adcPlotSamples/(ADC_SAMPLE_RATE*SCOPE_X_DIV_SIZE));
                // When Scope tDiv > 50e-3, fail to read back
                if (tDivCalc > 50e-3)
                    tDivCalc = 50e-3;
    
                double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].scopeTrigLevel : uiScopeTrigLevel;
                double scopeTDiv      = (uiScopeTDiv == 0)      ? tDivCalc : uiScopeTDiv;
                double scopeChScale   = (uiScopeChScale == 0)   ? tp[tpIndex].scopeChScale   : uiScopeChScale;
                int    adcPlotStart   = (uiAdcPlotStart == -1)  ? tp[tpIndex].adcPlotStart   : uiAdcPlotStart;
    
                // Setup the scope capture setup and display (step3)
                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    // Probe Gain
                    scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                    // Time/division: tdiv-See table below/20MHz BW limit (step3b)
                    scpiObj.setHorizontalScale(scopeTDiv);
                    // Trigger Postion
                    scpiObj.setHorizontalPosition(25);
                    // Set Channel 1 Position set to -2 divisions, Voltage/division: vdiv (step3d)
                    scpiObj.setChannelPosition(CHANNEL_SRC_CH1, uiScopeYPos);
                    // v/div
                    scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeChScale);
                    // Channel coupling DC
                    scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_DC);
                    scpiObj.setChannelBandwidth(CHANNEL_SRC_CH1, 20e6);
                }
    
                // Set up the channel (Mode, BW, V Rng, I Rng, Clamp) (step5)
                // Use single API to trigger scope right before ForceI
                VI.SetClampsV(msrPin, tp[tpIndex].vClamp, -tp[tpIndex].vClamp);
                VI.ForceI(msrPin, 0, tp[tpIndex].iRange);
                VI.SetBandwidth(msrPin, bwRng);
                VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
    
                // Wait time: Delay for trigger the signal instead of the noise spike.
                Cosmos::MicroSecDelay::wait(triggerStableDly);
    
                // Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling (step3a)
                // Trigger input Channel 1 with 25mV trigger level/Time Trigger Position: 25% (step3c)
                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    // Initiate scope capture (step8)
                    scpiObj.Clear();
                    // Scope trigger mode setup
                    scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                    scpiObj.setTriggerEdgeSource(CHANNEL_SRC_CH1);
                    scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                    scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                    scpiObj.setTriggerLevel(scopeTrigLevel);
                }
    
                Cosmos::MicroSecDelay::wait(scopeCmdDly);
    
                // Measure ADC sample data
                constexpr int ADC_SAMPLES  = 262144; // Set ADC samples largest number
                FloatM   vMeasSim      (0.0);
                VI.ClearMeasurements(msrPin);
                if (enableActiveSettleDump){
                    for (Core::SegmentRsrcIter segItr(msriPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE | SETTLE_CTL_CAPTURE_EN);
                    }
                }
    
                if (!enableActiveSettleDump) VI.StartMeasure(msrPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, UTL_VOID, 1);
    
                // Set F Val, Gate:On (step7)
                VI.ForceI(msrPin, forceI, tp[tpIndex].iRange);
    
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                VI.Wait(msrPin);
                if (enableActiveSettleDump){
                    GenericDlog::DLogPassMessage(0, 0, 0, "After Acvtive Settle Dump", "");
                    for (Core::SegmentRsrcIter segItr(msriPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE);
                    }
                }
                FloatM2D measVISampleAdc(1, 2*ADC_SAMPLES, 0.0); // include voltage and current
                if (!enableActiveSettleDump) VI.ReadMeasureSamples(msrPin, measVISampleAdc, vMeasSim);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                int dbgSettleRegData = reg.read(DBG_SETTLE);
                int nwps = (reg.read(SETTLE_CTL) & SETTLE_CTL_NWPS) >> SETTLE_CTL_NWPS_OFFSET;
                double dbgSettleTime = dbgSettleRegData * 4e-6;
    
                // Read the MV and MI data
                FloatM1D vMeasSampleAdc(ADC_SAMPLES);
                FloatM1D iMeasSampleAdc(ADC_SAMPLES);
                //FloatM1D meaResult(capSamples);
                VP.Pick(measVISampleAdc[0], 0, 2, vMeasSampleAdc, 0, 1, ADC_SAMPLES);
                VP.Pick(measVISampleAdc[0], 1, 2, iMeasSampleAdc, 0, 1, ADC_SAMPLES);
    
                double riseTimeAdc(0);
                double startV(forceI*tp[tpIndex].rLoadVal);
                double stopV(0);
                double overshootPct(0);
                double settleTime(0);
                double settleTimeMI(0);
                double slewRateAdc(0);
                double settlePct(1e-3);
                int secondOrder(0);
                VI100_DcvUtil::ProcessData(iMeasSampleAdc, riseTimeAdc, forceI, stopV, slewRateAdc, overshootPct, 
                            settleTimeMI, settlePct, secondOrder, 500e-9, verbose);
                if(dumpData) {
                    std::stringstream csvDataPath;
                    csvDataPath << "/tmp/FI_SettlingTime_ActiveSettle_S" << slot << "C" << chan << "_TP" << tp[tpIndex].testItemId << ".csv";
                    std::cout << "Dumping data to " << csvDataPath.str().c_str() << std::endl;
                    // Mode,Range,SwSettleTimeMI,dbgSettleTime,nwps,forceI
                    ofstream myFile;
                    myFile.open(csvDataPath.str().c_str());
                    myFile << "FI," << tp[tpIndex].iRange << "," << settleTimeMI << "," << dbgSettleTime << "," << nwps << "," << forceI << std::endl;
                    // Add values
                    for (int idx(0); idx < iMeasSampleAdc[SITE_1].GetSize(1); ++idx)
                        myFile << iMeasSampleAdc[SITE_1][idx] << std::endl;
                    myFile.close();
                }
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
    
                // Datalog MI settle time
                measureIDlogId = tpIndex*10 + 3;
                DlogMsg.str("");
                DlogMsg << "Adc MI Settle Time " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ settleTimeMI,
                    /* expected */ settleTimeMI,
                    /* loLim    */ settleTimeMI,
                    /* hiLim    */ settleTimeMI,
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
    
                // Datalog is Second Order
                measureIDlogId = tpIndex*10 + 6;
                DlogMsg.str("");
                DlogMsg << "DBG_SETTLE register data value" << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ dbgSettleTime,
                    /* expected */ dbgSettleTime,
                    /* loLim    */ dbgSettleTime,
                    /* hiLim    */ dbgSettleTime,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                // Datalog NWPS
                DlogMsg.str("");
                DlogMsg << "NWPS " << tpInfo.str();
                measureIDlogId = tpIndex*10 + 7;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ nwps,
                    /* expected */ nwps,
                    /* loLim    */ nwps,
                    /* hiLim    */ nwps,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_INT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // Datalog settle time diff
                double diff = dbgSettleTime - settleTimeMI;
                measureIDlogId = tpIndex*10 + 8;
                DlogMsg.str("");
                DlogMsg << "Fw Settle Time - Sw Settle Time " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ diff,
                    /* expected */ diff,
                    /* loLim    */ diff,
                    /* hiLim    */ diff,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                std::stringstream settleMessage;
                //settleMessage << " / FW:" << dbgSettleTime << "s SW:" << settleTimeMI << "s";
                if((dbgSettleTime < settleTimeMI) && (nwps > 0)) {// fail
                    settleMessage << " FW < SW && nwps > 0 / FW:" << dbgSettleTime << "s SW:" << settleTimeMI << "s";
                    DCV::GenericDlog::DLogFailMessage(slot, chan, 998, "Test 1 Fail", settleMessage.str().c_str());
                }
                else { //pass
                    settleMessage << " FW > SW / FW:" << dbgSettleTime << "s SW:" << settleTimeMI << "s";
                    DCV::GenericDlog::DLogPassMessage(slot, chan, 998, "Test 1 Pass", settleMessage.str().c_str());
                }
                settleMessage.str("");
                if((dbgSettleTime > (settleTimeMI + 0.0001)) && (dbgSettleTime > (2 * settleTimeMI))) {// fail
                    settleMessage << " (FW > SW + 100uS) && (FW > 2*SW) / FW:" << dbgSettleTime << "s SW:" << settleTimeMI << "s";
                    DCV::GenericDlog::DLogFailMessage(slot, chan, 999, "Test 2 Fail", settleMessage.str().c_str());
                }
                else { //pass
                    settleMessage << " FW:" << dbgSettleTime << "s SW:" << settleTimeMI << "s";
                    DCV::GenericDlog::DLogPassMessage(slot, chan, 999, "Test 2 Pass", settleMessage.str().c_str());
                }
    
                // Necessary delay time for scope trigger
                Cosmos::MicroSecDelay::wait(triggerStableDly);
    
                // Datalog rise time, Settling Time to 0.1%, percent overshoot, percent undershoot, save scope waveform (step12)
                //std::stringstream DlogMsg;
                FloatS1D inputData(scopeSamples, 0.0);
                FloatS   riseTimeScope(0.0);
                FloatS   pOverShootScope(0.0); // positive over shoot
                FloatS   nOverShootScope(0.0); // negative over shoot
                if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    float ch1Scale = 0.0;
                    inputData = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                    // Read the rise time value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                    riseTimeScope = scpiObj.queryImmedMeasValue();
                    // Read the positive overshoot value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                    pOverShootScope = scpiObj.queryImmedMeasValue();
                    // Read the negative overshoot value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_NOVERSHOOT);
                    nOverShootScope = scpiObj.queryImmedMeasValue();
                }
    
                // Datalog rise time
                DlogMsg.str("");
                DlogMsg << "Scope Rise Time " << tpInfo.str();
                //int measureIDlogId = tpIndex*1000 + 10;
                measureIDlogId = tpIndex*1000 + 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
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
                measureIDlogId = tpIndex*1000 + 20;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ pOverShootScope,
                    /* expected */ pOverShootScope,
                    /* loLim    */ pOverShootScope,
                    /* hiLim    */ pOverShootScope,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
      
                // Datalog negative over shoot 
                DlogMsg.str("");
                DlogMsg << "Scope Undershoot " << tpInfo.str();
                measureIDlogId = tpIndex*1000 + 30;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ nOverShootScope,
                    /* expected */ nOverShootScope,
                    /* loLim    */ nOverShootScope,
                    /* hiLim    */ nOverShootScope,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                double slewRate (0.0);
                slewRate = (forceI*tp[tpIndex].rLoadVal * 0.8) / (riseTimeScope * 1e6);
                if (VI100_DcvUtil::isSim()) // if Sim-mode, set slewRate=0, since riseTimeScope=0
                    slewRate = 0.0;
                // Datalog slew rate
                DlogMsg.str("");
                DlogMsg << "Scope Slew rate " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 40,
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
    
                //// Read the MV and MI data
                //FloatM1D vMeasSampleAdc(ADC_SAMPLES);
                //FloatM1D iMeasSampleAdc(ADC_SAMPLES);
                ////FloatM1D meaResult(capSamples);
                //VP.Pick(measVISampleAdc[0], 0, 2, vMeasSampleAdc, 0, 1, ADC_SAMPLES);
                //VP.Pick(measVISampleAdc[0], 1, 2, iMeasSampleAdc, 0, 1, ADC_SAMPLES);
                // ADC Plot. Show the rising part: MV
                double expMvVal = forceI*tp[tpIndex].rLoadVal;
                int    crossing(0);
                for (int i = 0; i < ADC_SAMPLES; ++i) {
                  if (vMeasSampleAdc[SITE_1][i] >= (expMvVal/2)) {
                    crossing = i;
                    break;
                  }
                }
    
                int start (0);
                int adcPlotBeforeCrossing = static_cast <int> (adcPlotSamples/8);
                if (uiAdcPlotStart == -1) {
                    if (crossing > adcPlotBeforeCrossing) {
                        start = (crossing - adcPlotBeforeCrossing);
                    }
                    else if (crossing == 0)
                        start = adcPlotStart;
                    else
                        start = 0;
                }
                else if (uiAdcPlotStart != -1)
                    start = adcPlotStart;
    
                if ((start + adcPlotSamples) >= ADC_SAMPLES) {
                    std::cout << "ADC plot samples over max, reset start position" << std::endl;
                    start = 0;
                }
    
                // ADC Plot. Show the rising part: MI
                int crossingMi(0);
                double expMiVal = forceI;
                for (int i = 0; i < ADC_SAMPLES; ++i) {
                    if (iMeasSampleAdc[SITE_1][i] >= (expMiVal/2)) {
                        crossingMi = i;
                        break;
                    }
                }
                int startMi (0);
                if (uiAdcPlotStart == -1) {
                    if (crossingMi > adcPlotBeforeCrossing) {
                        startMi = (crossingMi - adcPlotBeforeCrossing);
                    }
                    else if (crossingMi == 0)
                        startMi = adcPlotStart;
                    else
                        startMi = 0;
                }
                else if (uiAdcPlotStart != -1)
                    startMi = adcPlotStart;
    
                if ((startMi + adcPlotSamples) >= ADC_SAMPLES) {
                    std::cout << "MI ADC plot samples over max, reset start position" << std::endl;
                    start = 0;
                }
                if (verbose > 0) {
                    std::cout << "crossing: " << crossing << std::endl;
                    std::cout << "start: " << start << std::endl;
                    std::cout << "crossingMi: " << crossingMi << std::endl;
                    std::cout << "startMi: " << startMi << std::endl;
                }
    
                // axis0:x(measV),y(time). axis1:data
                FloatS2D voltagePlotAdc   (7, adcPlotSamples);
                FloatS2D currentPlotAdc   (7, adcPlotSamples);
                FloatS2D voltagePlotScope (4, scopeSamples);
                // Dump scope data and data of "VI.StartMeasure"
                for (int i = 0; i < scopeSamples; ++i)
                    voltagePlotScope[1][i] = inputData[i];
    
                for (int j(0); j <= adcPlotSamples-1; ++j)
                    voltagePlotAdc[1][j] = vMeasSampleAdc[SITE_1][j+start];
                for (int j(0); j <= adcPlotSamples-1; ++j)
                    currentPlotAdc[1][j] = iMeasSampleAdc[SITE_1][j+startMi];
    
                string taskName         ("FI Settling Time");
                string taskNameFilePath ("Shark_4_1_FI_SettlingTime");
    
                std::string curveHeader;
                StringS1D adcHeaders(7); // One figure show one curve only, includes x-axis and curve1
                adcHeaders[0] = "Sample";
                curveHeader = "Rise Time: " + std::to_string(riseTimeAdc) + "Sec";
                adcHeaders[2] = curveHeader.c_str();
                curveHeader = "Slew Rate: " + std::to_string(slewRateAdc) + "V/uS";
                adcHeaders[3] = curveHeader.c_str();
                curveHeader = "Settle Time: " + std::to_string(settleTime) + "Sec";
                adcHeaders[4] = curveHeader.c_str();
                curveHeader = "Overshoot: " + std::to_string(overshootPct) + "%";
                adcHeaders[5] = curveHeader.c_str();
                curveHeader = "DBG_Settle: " + std::to_string(dbgSettleTime) + "Sec";
                adcHeaders[6] = curveHeader.c_str();
                curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                adcHeaders[1] = curveHeader.c_str();
    
                if (plotAdcEnable) {
                    std::stringstream chartTitle;
                    chartTitle << taskName << " " << tpInfo.str() << " ADC MV Data";
                    std::stringstream plotPath;
                    plotPath << dataPath << "/"
                             << taskNameFilePath << tpInfoFilePath.str() << "_Type_ADCMV_" << curveHeader;
    
                    // plot x-axis value =====
                    double    scaleSize       (0);
                    // Scale x-axis with the fixed time unit (us)
                    // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                    scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                    // MV Plot
                    for (int i=0; i < adcPlotSamples; ++i)
                        voltagePlotAdc[0][i] = i / scaleSize;
    
                    VI100_DcvUtil::WriteSVArray(voltagePlotAdc, adcHeaders, plotPath.str(), "\t");
                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc, plotPath.str(), 0 /*lines*/, adcHeaders);
    
                    VI100_DcvUtil::xyPlot(
                        cmd.c_str(),              // cmd
                        plotPath.str().c_str(),   // file name
                        "Time unit (us)",         // x-axis label
                        "Measure Voltage",        // y-axis label
                        chartTitle.str().c_str(), // title
                        false,                    // logarithmic scale for X
                        false,                    // logarithmic scale for Y
                        0.0,                      // xMin
                        adcPlotSamples,           // xMax
                        (-1)*expMvVal,            // y1Min
                        2*expMvVal,               // y1Max
                        "",                       // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        true,                     // autoscaleY1
                        false,                    // autoscaleY2
                        false                     // logY2
                    );
                    curveHeader = "Settle Time: " + std::to_string(settleTimeMI) + "Sec";
                    adcHeaders[4] = curveHeader.c_str();
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    // MI Plot
                    for (int i=0; i < adcPlotSamples; ++i)
                        currentPlotAdc[0][i] = i / scaleSize;
                    chartTitle.str("");
                    chartTitle << taskName << " " << tpInfo.str() << " ADC MI Data";
                    plotPath.str("");
                    plotPath << dataPath << "/"
                             << taskNameFilePath << tpInfoFilePath.str() << "_Type_ADCMI_" << curveHeader;
                    VI100_DcvUtil::WriteSVArray(currentPlotAdc, adcHeaders, plotPath.str(), "\t");
                    cmd = VI100_DcvUtil::composePlotCmd(currentPlotAdc, plotPath.str(), 0 /*lines*/, adcHeaders);
    
                    VI100_DcvUtil::xyPlot(
                        cmd.c_str(),              // cmd
                        plotPath.str().c_str(),   // file name
                        "Time unit (us)",         // x-axis label
                        "Measure Current",        // y-axis label
                        chartTitle.str().c_str(), // title
                        false,                    // logarithmic scale for X
                        false,                    // logarithmic scale for Y
                        0.0,                      // xMin
                        adcPlotSamples,           // xMax
                        (-1)*expMiVal,            // y1Min
                        2*expMiVal,               // y1Max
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
    
                StringS1D scopeHeaders(4); // One figure show one curve only, includes x-axis and curve1
                scopeHeaders[0] = "Sample";
                curveHeader = "Rise Time: " + std::to_string(riseTimeScope) + "Sec";
                scopeHeaders[2] = curveHeader.c_str();
                curveHeader = "Slew Rate: " + std::to_string(slewRate) + "V/uS";
                scopeHeaders[3] = curveHeader.c_str();
                curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                scopeHeaders[1] = curveHeader.c_str();
    
                if (plotScopeEnable && uiScopeTrig) {
                    std::stringstream chartTitle;
                    chartTitle << taskName << " " << tpInfo.str() << " Scope Data";
                    std::stringstream plotPath;
                    plotPath << dataPath << "/" 
                             << taskNameFilePath << tpInfoFilePath.str() << "_Type_ScopeData_" << curveHeader;
    
                    // plot x-axis value =====
                    double    scaleSize        (0);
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
    
                    for (int i=0; i < scopeSamples; ++i)
                        voltagePlotScope[0][i] = i / scaleSize;
    
                    VI100_DcvUtil::WriteSVArray(voltagePlotScope, scopeHeaders, plotPath.str(), "\t");
    
                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotScope, plotPath.str(), 0 /*lines*/, scopeHeaders);
    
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
                        (-1)*expMvVal,            // y1Min
                        2*expMvVal,               // y1Max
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
    
                // Program F Val back to 0 A / Gate:Off_HiZ (step 10)
                VI.ForceI(msrPin, 0, tp[tpIndex].iRange);
                VI.SetClampsV(msrPin, tp[tpIndex].vClamp, -tp[tpIndex].vClamp); // For VI_GATE_OFF_HIZ, ClampsV within MV Range
                VI.Gate(msrPin, VI_GATE_OFF_HIZ);
    
                // Write CSV
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/" 
                            << vi100Serialnum << "_" << timeInfo << "_" << taskNameFilePath << "_" << tpInfoFilePath.str() << "_TP" << tp[tpIndex].testItemId << ".csv";
                std::ofstream csvFile;
                csvFile.open(csvFullPath.str(), std::ios::app);
                // For scopeSamples != adcPlotSamples, add "0" to have the equate sample number
                int dataSize = (scopeSamples > adcPlotSamples) ? scopeSamples : adcPlotSamples;
                csvFile << "Slot=" << slot << " Chan=" << chan << "," << "Scope data" << "," << "ADC data" << std::endl;
                for (int i = 0; i < dataSize; ++i) {
                    if (i < scopeSamples)
                        csvFile << "," << voltagePlotScope[1][i];
                    else
                        csvFile << "," << "";
            
                    if (i < adcPlotSamples)
                        csvFile << "," << voltagePlotAdc[1][i] << std::endl;
                    else
                        csvFile << "," << "" << std::endl;
                }
                csvFile << std::endl;
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                csvFile.close();
    
                sharkfinObj.SharkfinReset();
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if (verbose >= 1)
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
            } // testPoint loop
    
            VI.SetBandwidth(msrPin, 5e+3); // Last test point with 640kHz, reset Bandwidth for FV=0 in SafeMode
            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT); // Reset HS_LCL, LS_GND as closed
    
        } // utl_IPinMLIter
    
        //sharkfinObj.SharkfinDutPowerDisable();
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

void VI100_ForceCurrentSettlingTime::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
