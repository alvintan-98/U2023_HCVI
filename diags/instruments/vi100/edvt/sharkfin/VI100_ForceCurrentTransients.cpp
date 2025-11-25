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
// Module: VI100_ForceCurrentTransients.cpp
//
// Purpose:
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceCurrentTransients.h"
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
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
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

namespace {
    constexpr int testIDWithGivenFiRange  = 10000;
    constexpr int testIDSwitchFiRangeAt0A = 20000;
    constexpr int testIDSwitchFiRange     = 30000;

}

LTXC::DCVAPI::DiagStatus VI100_ForceCurrentTransients::Execute(const utl_IPinML& iPins)
{
    bool taskWithGivenFiRange  (true);
    bool taskSwitchFiRangeAt0A (true);
    bool taskSwitchFiRange     (true);
    bool totalTaskPassed       (true);

    DiagSupportLib::GetCharParameter("Task1_WithGivenFiRange",  taskWithGivenFiRange);
    DiagSupportLib::GetCharParameter("Task2_SwitchFiRangeAt0A", taskSwitchFiRangeAt0A);
    DiagSupportLib::GetCharParameter("Task3_SwitchFiRange",     taskSwitchFiRange);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (taskWithGivenFiRange == true) {
        DCV::GenericDlog::DLogSubtitle("Current forcing Transients with given tange");
        totalTaskPassed &= CurrentForcingTransientsWithGivenRange(iPins);
    }
    if (taskSwitchFiRangeAt0A == true) {
        DCV::GenericDlog::DLogSubtitle("Current forcing range-change transients at FI=0");
        totalTaskPassed &= CurrentForcingRangeChangeTransientsFI0A(iPins);
    }
    if (taskSwitchFiRange == true) {
        DCV::GenericDlog::DLogSubtitle("Current forcing range-change transients");
        totalTaskPassed &= CurrentForcingRangeChangeTransients(iPins);
    }

    return (totalTaskPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ----------------------------------------------------------------------------

unsigned int VI100_ForceCurrentTransients::convertTwosComplement(double coeff, double lsb, unsigned int usedBits)
{
    unsigned int value(0);
    if (coeff < 0.0) {
        double temp(-coeff);
        value = (static_cast<unsigned int>(round(temp / lsb)));
        // prevent a wrap-around, >>1 is to mask sign bit
        unsigned int const negMax((usedBits >> 1) + 1);
        if (value > negMax)
            value = negMax;
        value = ~value + 1;
    }
    else {
        value = (static_cast<unsigned int>(round(coeff / lsb)));
        // prevent a wrap-around
        unsigned int const posMax(usedBits >> 1);
        if (value > posMax)
            value = posMax;
    }
    value &= usedBits;
    return value;
}

double VI100_ForceCurrentTransients::twosCompToFloatingPoint(unsigned int hexCode, double lsb, unsigned int usedBits)
{
    unsigned int hexCodeTmp (0);
    bool         negFvVal   (false);
    double       value      (0.0);
    // For negative value
    if ((hexCode >> 15) == 1) {
        hexCodeTmp = hexCode -1;
        hexCodeTmp = ~hexCodeTmp;
        hexCodeTmp = hexCodeTmp & usedBits;
        negFvVal  = true;
    }
    else
        hexCodeTmp = hexCode;

    value = hexCodeTmp * lsb;
    if (negFvVal == true) value = -value;

    return value;
}
// Test Routine /////////////////
// Current forcing transients with given range
// For all testing channels, set force mode to FI, with all parameters (V Clamp, I Rng, R Load) being altered to fit the test.
// 1.  Use the SMC+ in engineering mode
// 2.  Program the setup with standard APIs for both the VI100 channel x and the Programmable Load Board, x=1..32.
// a.  VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
// b.  Programmable Load Board: Close HS, HF, DMM, and Load input relays to have the Kelvin connection on the resistor loads.
// 3.  Setup the scope capture
// a.  Trigger type: Single Shot Trigger, Edge/Positive Slope/AC coupling
// b.  Time/division: tdiv-200us /20MHz BW limit
// c.  Trigger input Channel 1 with 25mV trigger level/Time Trigger Position: 25%
// d.  Channel 1 Position set to -3 divisions/ Vdiv 100mV
// 4.  Set up the channel (Mode, BW, V Rng, I Rng, F DAC1 (Force DAC Code), Clamp).
// 5.  Gate:on.
// 6.  Wait 500us.
// 7.  Initiate scope capture.
// 8.  Change Force DAC Code to F DAC2.
// 9.  Wait TWait.
// 10. Change Force DAC Code to FDAC1
// 11. Wait TWait
// 12. Force Voltage to 0V/Gate:off
// 13. Wait TWait
// 14. Save scope waveform. Datalog positive and negative amplitude values
// 15. Repeat Steps 2-14 for remaining lines in the table below
// 16. Repeat Steps 2-13 for channels 2 to 32
///////////////////////////////////////
bool VI100_ForceCurrentTransients::CurrentForcingTransientsWithGivenRange(const utl_IPinML& iPins)
{
    struct iForceStruct {
        LOAD_TYPE rLoadType;
        double rload;
        double bandwidth;
        double vRange;
        double iRange;
        int    fiDac1; // F DAC1
        int    fiDac2; // F DAC2
        double vClamp;
        double tDiv;      // Scope Time Division
        double chScale;   // Scope Voltage Scale
        double trigLevel; // Scope Trigger Level
        string testItemId;
        string rLoadStr;

        // Constructor
        iForceStruct(
                LOAD_TYPE rLoadType,
                double rload,
                double bandwidth,
                double vRange,
                double iRange,
                int    fiDac1,
                int    fiDac2,
                double vClamp,
                double tDiv,
                double chScale,
                double trigLevel,
                string testItemId,
                string rLoadStr) :
            rLoadType(rLoadType),
            rload(rload),
            bandwidth(bandwidth),
            vRange(vRange),
            iRange(iRange),
            fiDac1(fiDac1),
            fiDac2(fiDac2),
            vClamp(vClamp),
            tDiv(tDiv),
            chScale(chScale),
            trigLevel(trigLevel),
            testItemId(testItemId),
            rLoadStr(rLoadStr)  {}
    };

    bool testPassed = true;
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose       (0);
    auto dataPath = "/tmp";
    bool plotScopeEnable = true;
    bool plotAdcEnable   = false;
    bool plotNoPersist   = true;
    int  selectedTpIdx (0); // Default(0) to run all testpoint.

    int    uiAdcPlotSamples (1000);
    int    uiAdcPlotStart   (250);
    double uiScopeTrigLevel (0.0);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    double scopeProbeGain   (0.0);
    bool   uiScopeTrig      (true);

    // Necessary property to fine tune
    bool   uiFiDacType(true);
    int    uiFiDac1   (0);
    int    uiFiDac2   (0);
    double uiFiCode1  (0.0);
    double uiFiCode2  (0.0);
    int    uiBandWidth(0);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    Core::Register &reg(hwc.getRegister());

    DiagSupportLib::GetCharParameter("Verbose",         verbose);
    DiagSupportLib::GetCharParameter("Task1_SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx",    selectedTpIdx);

    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",      uiAdcPlotStart);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);

    DiagSupportLib::GetCharParameter("Task1_FiDacType",   uiFiDacType);
    DiagSupportLib::GetCharParameter("Task1_FiDac1",      uiFiDac1);
    DiagSupportLib::GetCharParameter("Task1_FiDac2",      uiFiDac2);
    DiagSupportLib::GetCharParameter("Task1_FiCode1",     uiFiCode1);
    DiagSupportLib::GetCharParameter("Task1_FiCode2",     uiFiCode2);
    DiagSupportLib::GetCharParameter("Task1_BandWidth",   uiBandWidth);
    // Increase fiDac code to 4LSB
    std::vector<iForceStruct> tp = {
        // rloadType  rload bandwidth vRange  iRange  fiDac1  fiDac2 vClamp    tDiv chSacle trigLevel testItemId rLoadStr
        // ---------  ----- --------- ------  ------  ------  ------ ------    ---- ------- --------- ---------- --------
        // TP01,02: Change vClamp 6->5, for Gate Off Hiz, vClamp within MV Range
        {      R10M,  10e6,      5e3,     5, 500e-9, 0x0004, 0xFFFC,     5,   1e-3,      1,    0.025,       "1",   "R10M" },
        {      R10M,  10e6,    160e3,     5, 500e-9, 0x0004, 0xFFFC,     5,   1e-3,    0.1,    0.025,       "2",   "R10M" },
        {     R100K, 100e3,      5e3,  1.25,   5e-6, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "3",  "R100K" },
        {     R100K, 100e3,    160e3,  1.25,   5e-6, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "4",  "R100K" },
        {      R10K,  10e3,      5e3,  1.25,  50e-6, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "5",   "R10K" },
        {      R10K,  10e3,    160e3,  1.25,  50e-6, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "6",   "R10K" },
        {       R1K,   1e3,      5e3,  1.25, 500e-6, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "7",    "R1K" },
        {       R1K,   1e3,    160e3,  1.25, 500e-6, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "8",    "R1K" },
        {      R100,   100,      5e3,  1.25,   5e-3, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,       "9",   "R100" },
        {      R100,   100,    160e3,  1.25,   5e-3, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,      "10",   "R100" },
        {       R10,    10,      5e3,  1.25,  50e-3, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,      "11",    "R10" },
        {       R10,    10,    160e3,  1.25,  50e-3, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,      "12",    "R10" },
        {        R1,     1,      5e3,  1.25, 500e-3, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,      "13",     "R1" },
        {        R1,     1,    160e3,  1.25, 500e-3, 0x0004, 0xFFFC,  1.25,   1e-3,    0.1,    0.025,      "14",     "R1" }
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

    VI100_DcvUtil::SafeMode(viAiPins);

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
        constexpr int scopeSamples (1000);
        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
            scpiObj.setChannelSource(CHANNEL_SRC_CH1);
            // Scope: Waveform transfer command
            scpiObj.setRecordLength(scopeSamples);
            FloatS recordLength = scpiObj.queryRecordLength();
            if (verbose >= 1)
                std::cout << "recordLength= " << (float) recordLength << std::endl;
        }

        // Run all testpoint for each channel (step16)
        int pinIdx {0};
        for (utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {

            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            // Get VI100 SN for CSV file name information
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            string vi100Serialnum("");
            if (instr) {
                if (verbose)
                    std::cout << "VI100 Info: " << (*instr) << std::endl;

                Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
                Core::InstrumentId const &digId(digInfo.getId());
                vi100Serialnum = digId.serialNum();
            }

            // Program the setup with standard APIs for both the VI100 channel x and the Programmable Load Board, x=1..32. (step2)
            // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote). (step2a)
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

            // Run each testpoint (step15)
            const int tpSize = tp.size();
            for (int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {

                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;

                // Programmable Load Board: Close HS, HF, DMM, and Load input relays to have the Kelvin connection on the resistor loads. (step2b)
                StringS sharkfinChRly("SharkfinChRly");
                sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);

                // One sharkfin load bank w/ 8 channels
                int bankIdx = (chan - 1) / 8;
                sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                if (verbose >= 1)
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

                //StringS sharkfinLoadRly("SharkfinLoadRly"); //TODO: FW issue. The old Sharkfin group will rewrite by new one.
                //sharkfinObj.SharkfinGroupAdd(sharkfinLoadRly);
                //sharkfinObj.SharkfinGroupSet(sharkfinLoadRly);
                // Sharkfin: Close the resistor relays (step2b)
                sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                if (verbose >= 1)
                    //sharkfinObj.SharkfinRelayRead(sharkfinLoadRly);
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

                // If the user setup value is not equal to 0, use the value.
                unsigned int fiDac1 = (uiFiDac1 == 0)    ? tp[tpIndex].fiDac1    : uiFiDac1;
                unsigned int fiDac2 = (uiFiDac2 == 0)    ? tp[tpIndex].fiDac2    : uiFiDac2;
                double       bwRng  = (uiBandWidth == 0) ? tp[tpIndex].bandwidth : uiBandWidth;

                double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                double scopeTDiv      = (uiScopeTDiv == 0)      ? tp[tpIndex].tDiv      : uiScopeTDiv;
                double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale   : uiScopeScale;

                // Select iRngIdx base on iRng
                int iRngIdx {0};
                for(int i = 0; i < PHX_VI100::MAX_FI_RANGES; ++i) {
                    if (tp[tpIndex].iRange == VI100_DcvUtil::FIRanges[i]) {
                        iRngIdx = i;
                        break;
                    }
                }

                // Setup the scope capture (step3)
                if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    // Probe Gain
                    scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                    scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeScale);
                    scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_AC);
                    // Time/division: tdiv-200us /20MHz BW limit (step3b)
                    scpiObj.setHorizontalScale(scopeTDiv);
                    // Time Trigger Position: 25% (step3c)
                    scpiObj.setHorizontalPosition(); // TODO: Hardcore 40
                    scpiObj.setChannelBandwidth(CHANNEL_SRC_CH1, 20e6);
                    // Channel 1 Position set to -3 divisions/ Vdiv 100mV (step3d)
                    scpiObj.setChannelPosition(CHANNEL_SRC_CH1, -1);
                }

                // Set up the channel (Mode, BW, V Rng, I Rng, F DAC1 (Force DAC Code), Clamp) (step4)
                // ForceI=0.0 to specify FI range
                VI.ForceI(msrPin, 0.0, tp[tpIndex].iRange);
                VI.SetBandwidth(msrPin, bwRng);
                // For VI.Gate(VI_GATE_OFF_HIZ). vClamp need within MVRange: Set MVRang first.
                VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
                VI.SetClampsV(msrPin, tp[tpIndex].vClamp, -tp[tpIndex].vClamp);

                if (uiFiDacType == false)
                    fiDac1 = convertTwosComplement(uiFiCode1, FI_REF_SET_VAL_LSB_arr[iRngIdx], FI_REF_SET_VAL);
                // F DAC
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                reg.write(FI_REF, fiDac1);

                // Gate:on (step5)
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                // Wait 500us (step6)
                Cosmos::MicroSecDelay::wait(500);
                // Due to no spike is observed, extend x-axis to 10ms to show.
                const int adcPlotSamples = (uiAdcPlotSamples != 0) ? uiAdcPlotSamples : 20000;
                int       adcPlotStart   = (uiAdcPlotStart   != -1)? uiAdcPlotStart   : 0;

                // axis0=FiDac1,FiDac2; axis1=X,Y; axis2=data
                FloatS3D voltagePlotAdc   (2, 2, adcPlotSamples);
                FloatS3D voltagePlotScope (2, 2, scopeSamples);

                if (uiFiDacType == false) {
                    fiDac1 = convertTwosComplement(uiFiCode1, FI_REF_SET_VAL_LSB_arr[iRngIdx], FI_REF_SET_VAL);
                    fiDac2 = convertTwosComplement(uiFiCode2, FI_REF_SET_VAL_LSB_arr[iRngIdx], FI_REF_SET_VAL);
                }
                double fiVal1 = twosCompToFloatingPoint(fiDac1, FI_REF_SET_VAL_LSB_arr[iRngIdx], FI_REF_SET_VAL);
                double fiVal2 = twosCompToFloatingPoint(fiDac2, FI_REF_SET_VAL_LSB_arr[iRngIdx], FI_REF_SET_VAL);

                string taskNameFilePath ("shark_4_3_1_FITransientsWithinSameRange");
                // Fist, change force DAC code frome fiDac1(positive) to fiDac2(negative) (step8).
                // Second, Change force DAC code from fiDac2 to fiDac1 (step10)
                constexpr int fiDac2Idx (0);
                constexpr int fiDac1Idx (1);
                for (int rptCnt = 0; rptCnt < 2; ++rptCnt) {

                    unsigned int fiDac (0);
                    std::stringstream tpInfo;
                    std::stringstream tpInfoPlotFilePath;
                    bool changeToPosDAC;
                    // Make tpIdFormat 2 bype for simplify auto data collection
                    string tpIdFormat = tp[tpIndex].testItemId;
                    if (tpIdFormat.length() == 1)
                        tpIdFormat = "0" + tpIdFormat;
                    if (rptCnt == fiDac2Idx) {
                        fiDac = fiDac2;
                        tpInfo << "FiDAC 0x" << std::hex << fiDac1 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal1) << ")"
                               << " to 0x"   << std::hex << fiDac2 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal2) << ")"
                               << " iRng "   << std::setprecision(2) << Cosmos::AmperageValue(tp[tpIndex].iRange)
                               << " BW "     << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                               << " TP "     << tp[tpIndex].testItemId;
                        tpInfoPlotFilePath << "FiDAC_0x" << std::hex << fiDac1 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal1) << ")"
                                           << "_to_0x"   << std::hex << fiDac2 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal2) << ")"
                                           << "_iRng_"   << std::setprecision(2) << Cosmos::AmperageValue(tp[tpIndex].iRange)
                                           << "_BW_"     << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                                           << "_TP_"     << tpIdFormat;
                        changeToPosDAC = false;
                    }
                    else if (rptCnt == fiDac1Idx) {
                        fiDac = fiDac1;
                        tpInfo << "FiDAC 0x" << std::hex << fiDac2 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal2) << ")"
                               << " to 0x"   << std::hex << fiDac1 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal1) << ")"
                               << " iRng "   << std::setprecision(2) << Cosmos::AmperageValue(tp[tpIndex].iRange)
                               << " BW "     << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                               << " TP "     << tp[tpIndex].testItemId;
                        tpInfoPlotFilePath << "FiDAC_0x" << std::hex << fiDac2 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal2) << ")"
                                           << "_to_0x"   << std::hex << fiDac1 << "(" << std::setprecision(2) << Cosmos::AmperageValue(fiVal1) << ")"
                                           << "_iRng_"   << std::setprecision(2) << Cosmos::AmperageValue(tp[tpIndex].iRange)
                                           << "_BW_"     << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                                           << "_TP_"     << tpIdFormat;
                        changeToPosDAC = true;
                    }

                    // Initiate scope capture (step7)
                    if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                        scpiObj.Clear();
                        // Scope trigger mode setup
                        scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                        scpiObj.setTriggerEdgeSource(CHANNEL_SRC_CH1);
                        scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                        if (rptCnt == fiDac2Idx) {
                            scpiObj.setTriggerLevel(scopeTrigLevel);
                            scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                        }
                        else if (rptCnt == fiDac1Idx) {
                            scpiObj.setTriggerLevel(-1*scopeTrigLevel);
                            scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_FALL);
                        }

                        Cosmos::MicroSecDelay::wait(scopeCmdDly);
                    }

                    VI.ClearMeasurements(msrPin);
                    // Add breakpoint for HW debug
                    if (verbose >= 1)
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before StartMeasure and write fiDac", "Before StartMeasure and write fiDac");
                    // Set measure v rannge same as measure v range (Necessary)
                    constexpr int ADC_SAMPLES (262144);
                    VI.StartMeasure(msrPin, VI_MEASURE_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::r500nA, ADC_SAMPLES, UTL_VOID, 1);
                    Cosmos::MicroSecDelay::wait(5000); // Show previoue status before changing

                    reg.write(FI_REF, fiDac);

                    // Necessary delay time for scope trigger
                    Cosmos::MicroSecDelay::wait(triggerStableDly);

                    // Read scope capture data ===
                    FloatS1D inputData1(scopeSamples, 0.0);
                    FloatS   amplitudeScope(0.0);
                    if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                        float ch1Scale = 0.0;
                        inputData1 = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                        // Read the amplitude value
                        scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_AMPLITUDE);
                        amplitudeScope = scpiObj.queryImmedMeasValue();
                    }

                    // Datalog the amplitude value
                    int measureIDlogId(testIDWithGivenFiRange+tpIndex*100+rptCnt*10);
                    std::stringstream DlogMsg;
                    DlogMsg.str("");
                    DlogMsg << "Amplitude " << tpInfo.str();
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureIDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ amplitudeScope,
                        /* expected */ amplitudeScope,
                        /* loLim    */ amplitudeScope,
                        /* hiLim    */ amplitudeScope,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO ,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ DlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    // Dump scope read back data to csv file and plot
                    for (int i = 0; i < scopeSamples; ++i)
                        voltagePlotScope[rptCnt][1][i] = inputData1[i];

                    FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                    VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, 0.0);
                    // Get the data size of "adcPlotSamples" start from "adcPlotStart" of vMeasSampleAdc
                    if ((adcPlotStart + adcPlotSamples) > ADC_SAMPLES) {
                        adcPlotStart = 0;
                        std::cout << "CAUTION: adcPlotStart + adcPlotSamples) should less than max sample size <262144>" << std::endl;
                    }
                    for (int i = 0; i < adcPlotSamples; ++i)
                        voltagePlotAdc[rptCnt][1][i] = vMeasSampleAdc[SITE_1][adcPlotStart + i];

                    // Plot
                    std::string curveHeader;
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    StringS1D headers(2);
                    headers[0] = "Sample";
                    headers[1] = curveHeader.c_str();
                    string taskName ("FI Transients With Given Range");

                    if (plotScopeEnable == true) {

                        std::stringstream chartTitle;
                        chartTitle << taskName << " " << tpInfo.str() << " Scope Data";
                        std::stringstream plotPath;
                        if (changeToPosDAC)
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath << "_PosDAC_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;
                        else
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath << "_NegDAC_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;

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
                        for (int i=0; i < scopeSamples; ++i)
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
                            -tp[tpIndex].vRange,      // y1Min
                            tp[tpIndex].vRange * 2,   // y1Max
                            "",                       // y2Label
                            plotNoPersist,            // nopersist
                            0,                        // y2Min
                            0,                        // y2Max
                            true,                     // autoScaleX
                            true,                     // autoscaleY1
                            false,                    // autoscaleY2
                            false                     // logY2
                            );
                    } // if (plotScopeEnable)

                    if (plotAdcEnable == true) {

                        std::stringstream chartTitle;
                        chartTitle << taskName << " " << tpInfo.str() << " ADC Data";

                        std::stringstream plotPath;
                        if (changeToPosDAC)
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath << "_PosDAC_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;
                        else
                            plotPath << dataPath << "/" 
                                     << taskNameFilePath << "_NegDAC_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;

                        // plot x-axis value =====
                        double scaleSize {0};
                        const int ADC_SAMPLE_RATE = 2e+6;;

                        // Scale x-axis with the fixed time unit (us)
                        // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                        scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                        for (int i=0; i < adcPlotSamples; ++i)
                            voltagePlotAdc[rptCnt][0][i] = i / scaleSize;

                        VI100_DcvUtil::WriteSVArray(voltagePlotAdc[rptCnt], headers, plotPath.str(), "\t");

                        std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc[rptCnt], plotPath.str(), 0 /*lines*/, headers);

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
                            -tp[tpIndex].iRange,      // y1Min
                            tp[tpIndex].iRange * 2,   // y1Max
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
                tpInfoCsvFilePath << "FiDAC_0x"  << std::hex << fiDac1 << "_0x" << std::hex << fiDac2
                                  << "_FiRng_" << tp[tpIndex].iRange
                                  << "_BW_"    << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                                  << "_TP"     << tp[tpIndex].testItemId;

                // Save measure data to csv file
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/" << vi100Serialnum << "_" << timeInfo << "_" << taskNameFilePath << "_" << tpInfoCsvFilePath.str() << ".csv";
                std::ofstream csvFile;
                csvFile.open(csvFullPath.str(), std::ios::app);

                // For scopeSamples != adcPlotSamples, add "0" to have the equate sample number
                int dataSize = (scopeSamples > adcPlotSamples) ? scopeSamples : adcPlotSamples;
                csvFile << "Slot=" << slot << " Chan=" << chan
                        << "," << "Scope(0x" << std::hex << fiDac1 << " to 0x" << std::hex << fiDac2 << ")"
                        << "," << "Scope(0x" << std::hex << fiDac2 << " to 0x" << std::hex << fiDac1 << ")"
                        << "," << "ADC(0x"   << std::hex << fiDac1 << " to 0x" << std::hex << fiDac2 << ")"
                        << "," << "ADC(0x"   << std::hex << fiDac2 << " to 0x" << std::hex << fiDac1 << ")";
                for (int i = 0; i < dataSize; ++i) {

                    if (i < scopeSamples)
                        csvFile << "," << voltagePlotScope[fiDac2Idx][1][i] << "," << voltagePlotScope[fiDac1Idx][1][i];
                    else
                        csvFile << "," << "" << "," << "";

                    if (i < adcPlotSamples)
                        csvFile << "," << voltagePlotAdc[fiDac2Idx][1][i] << "," << voltagePlotAdc[fiDac1Idx][1][i]  << std::endl;
                    else
                        csvFile << "," << "" << "," << "" << std::endl;
                }
                csvFile.close();
                // Force Voltage to 0V/Gate:off (step12)
                VI.ForceI(msrPin, 0.0, tp[tpIndex].iRange); // Set FI=0 as reset
                VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                // For VI.Gate(VI_GATE_OFF_HIZ). vClamp need within MVRange: Reset vClamp
                VI.SetClampsV(msrPin, 1.25, -1.25);

                sharkfinObj.SharkfinReset(); //TODO Need check the ch relay operation
            } // for (testPoint

            // Reset
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
        } // for (utl_IPinMLIter

        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed;
}
// ----------------------------------------------------------------------------

//=============================================================================
// 4.3.3.2  Current forcing range-change transients at FI=0 (only switch charge injection)
// 1.   For all testing channels (1 to 8), set force mode to FI, with all parameters (V Clamp, I Rng, R Load) being altered to fit the test as shown in Table 4 below. Capture transients during changing current range when FI=0.  
// 2.   Use the SMC+ in engineering mode
// 3.   Program the setup with standard APIs for both the VI100 channel x and the Programmable Load Board, x=1..8.
//   a.   VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
//   b.   Programmable Load Board: Close HS, HF, and Load input relays to have the Kelvin connection on the resistor loads
// 4.   Setup the scope capture 
//   a.   Time/division: tdiv-200us/20MHz BW limit
//   b.   Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling 
//   c.   Trigger input Channel 1 with 10mV trigger level/Time Trigger Position: 25%
//   d.   Channel 1 Position set to 0 divisions, Voltage/division 50mV)
// 5.   Set up the channel according to line 1.1 in the table below (Mode, BW=5kHz, Load, V Rng, I Rng, I Val, Clamp  )
// 6.   Gate:on
// 7.   Wait 500µs
// 8.   Initiate scope capture
// 9.   For the same channel, change current range from I Rng1 to I Rng 2 on line 1.1 of the table below.
// 10.  Wait 500 µs.
// 11.  For the same channel, change current range from I Rng2 to I Rng 1 on line 1.1 of the table below.
// 12.  Wait 500 µs.
// 13.  FI=0A and Gate:off
// 14.  Wait 500 µs.
// 15.  Save scope waveform.
// 16.  Repeat steps 5 to 15 with other bandwidths: 10k, 20k, 40k, 160k, 320k and 640k
// 17.  Repeat steps 5 to 16 with other 7 channels.
// 18.  Set all channels to FV=0 with Iclamp=5mA.
//=============================================================================

bool VI100_ForceCurrentTransients::CurrentForcingRangeChangeTransientsFI0A(const utl_IPinML& iPins)
{
    // Check all BW for each test item
    struct iForceStruct
    {
        LOAD_TYPE rLoadType;
        double rload;
        double vRange;
        double fiVal;
        double iRange1;
        double iRange2;
        double vClamp;
        double tDiv;       // Scope Time Division
        double chScale;    // Scope Voltage Scale
        double trigLevel;  // Scope Trigger Level
        string testItemId;
        string rLoadStr;
        int    adcPlotSamples;
        int    adcPlotStart;

        // Constructor
        iForceStruct(
                LOAD_TYPE rLoadType,
                double rload,
                double vRange,
                double fiVal,
                double iRange1,
                double iRange2,
                double vClamp,
                double tDiv,
                double chScale,
                double trigLevel,
                string testItemId,
                string rLoadStr,
                int    adcPlotSamples,
                int    adcPlotStart) :
            rLoadType(rLoadType),
            rload(rload),
            vRange(vRange),
            fiVal(fiVal),
            iRange1(iRange1),
            iRange2(iRange2),
            vClamp(vClamp),
            tDiv(tDiv),
            chScale(chScale),
            trigLevel(trigLevel),
            testItemId(testItemId),
            rLoadStr(rLoadStr),
            adcPlotSamples(adcPlotSamples),
            adcPlotStart(adcPlotStart)  {}
    };

    bool testPassed (true);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose  (0);
    auto dataPath ("/tmp");
    bool plotScopeEnable (true);
    bool plotAdcEnable   (false);
    bool plotNoPersist   (true);
    int  selectedTpIdx   (0); // Default(0) to run all testpoint.

    double uiScopeTrigLevel (0.0);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    double scopeProbeGain   (0.0);
    bool   uiScopeTrig      (true);
    int    uiAdcPlotSamples (0);
    int    uiAdcPlotStart   (0);

    // Necessary property to fine tune: fiVal,iRange1,iRange2
    double uiBwVal (0);
    double uiFiVal (0.0);
    double uiIRng1 (0.0);
    double uiIRng2 (0.0);
    double filterVal (40e-3);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DiagSupportLib::GetCharParameter("Verbose",         verbose);
    DiagSupportLib::GetCharParameter("Task2_SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx",    selectedTpIdx);

    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",      uiAdcPlotStart);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);

    DiagSupportLib::GetCharParameter("Task2_SelectedBW", uiBwVal);
    DiagSupportLib::GetCharParameter("Task2_FiVal",      uiFiVal);
    DiagSupportLib::GetCharParameter("Task2_IRange1",    uiIRng1);
    DiagSupportLib::GetCharParameter("Task2_IRange2",    uiIRng2);
    DiagSupportLib::GetCharParameter("Task2_FilterVal",  filterVal);
    
    

    std::vector<iForceStruct> tp = {
        // rloadType  rload vRange fiVal  iRange1  iRange2 vClamp    tDiv chSacle trigLevel  testItemId  rLoadStr adcPlotSamples adcPlotStart
        // ---------  ----- ------ -----   ------   ------ ------    ---- ------- ---------  ----------  -------- -------------- ------------
        {     R100K, 100e3,  2.5,    0,  500e-9,     5e-6,  1.25,  100e-6,    0.2,    0.1,   "1", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,  500e-9,    50e-6,  1.25,  100e-6,    0.2,    0.1,   "2", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,  500e-9,   500e-6,  1.25,  100e-6,    0.2,    0.1,   "3", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,  500e-9,     5e-3,  1.25,  100e-6,    0.2,    0.1,   "4", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,  500e-9,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "5", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,  500e-9,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "6", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,    5e-6,    50e-6,  1.25,  100e-6,    0.2,    0.1,   "7", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,    5e-6,   500e-6,  1.25,  100e-6,    0.2,    0.1,   "8", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,    5e-6,     5e-3,  1.25,  100e-6,    0.2,    0.1,   "9", "R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,    5e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "10","R100K", 2000, 7000 },
        {     R100K, 100e3,  2.5,    0,    5e-6,   500e-3,  1.25,  100e-6,    0.2,    0.1,   "11","R100K", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,   500e-6,  1.25,  100e-6,    0.2,    0.1,   "12", "R10K", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,     5e-3,  1.25,  100e-6,    0.2,    0.1,   "13", "R10K", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "14", "R10K", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,   500e-3,  1.25,  100e-6,    0.2,    0.1,   "15", "R10K", 2000, 7000 },
        {       R1K,   1e3,  2.5,    0,  500e-6,     5e-3,  1.25,  100e-6,    0.2,    0.1,   "16",  "R1K", 2000, 7000 },
        {       R1K,   1e3,  2.5,    0,  500e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "17",  "R1K", 2000, 7000 },
        {       R1K,   1e3,  2.5,    0,  500e-6,   500e-3,  1.25,  100e-6,    0.2,    0.1,   "18",  "R1K", 2000, 7000 },
        {      R100,   100,  2.5,    0,    5e-3,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "19", "R100", 2000, 7000 },
        {      R100,   100,  2.5,    0,    5e-3,   500e-3,  1.25,  100e-6,    0.2,    0.1,   "20", "R100", 2000, 7000 },
        {       R10,    10,  2.5,    0,   50e-3,   500e-3,  1.25,  100e-6,    0.2,    0.1,   "21", "R100", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "22", "R10K", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "23", "R10K", 2000, 7000 },
        {      R100,   100,  2.5,    0,   50e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "24", "R100", 2000, 7000 },
        {      R100,     0,  2.5,    0,   50e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "25", "C1nF", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,    50e-3,  1.25,  100e-6,    0.2,    0.1,   "26", "R10K", 2000, 7000 },
        {      R10K,  10e3,  2.5,    0,   50e-6,     5e-3,  1.25,  100e-6,    0.2,    0.1,   "27", "R10K", 2000, 7000 }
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
    VI100_DcvUtil::SafeMode(viAiPins);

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
        constexpr int scopeSamples (1000);
        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
            // Scope: Waveform transfer command
            scpiObj.setRecordLength(scopeSamples);
            FloatS recordLength = scpiObj.queryRecordLength();
            if (verbose >= 1)
                std::cout << "recordLength= " << (float) recordLength << std::endl;
        }

        // Repeat steps 4 to 13 for bank1. (step14)
        int  pinIdx (0);
        for (utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {

            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            // sharkfin: one bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            string vi100Serialnum("");
            if (instr) {
                if (verbose)
                    std::cout << "VI100 Info: " << (*instr) << std::endl;

                Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
                Core::InstrumentId const &digId(digInfo.getId());
                vi100Serialnum = digId.serialNum();
            }

            // Run one sharkfin first bank only (step2)
            //if (bankIdx > 0)
            //    break;

            // Program the setup with standard APIs for both the VI100 channel x and the Programmable Load Board (step2)
            // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote). (step2a)
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

            // Repeat steps 4 to 12 with all bandwidths: 5k, 10k, 20k, 40k, 80k, 160k, 320k and 640k.(step13)
            for (int bwIndex = 0; bwIndex < 8; ++bwIndex) {
                // Run the selected BW.
                if (uiBwVal > 0 && (uiBwVal != VI100_DcvUtil::BWRanges[bwIndex]))
                    continue;

                const int tpSize = tp.size();
                for(int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                    // Run the selected test point. selectedTpIdx start from 1.
                    if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                        continue;

                    // If the user setup value is not equal to 0, use the value.
                    double fiVal   = (uiFiVal == 0) ? tp[tpIndex].fiVal   : uiFiVal;
                    double iRange1 = (uiIRng1 == 0) ? tp[tpIndex].iRange1 : uiIRng1;
                    double iRange2 = (uiIRng2 == 0) ? tp[tpIndex].iRange2 : uiIRng2;

                    double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                    double scopeTDiv      = (uiScopeTDiv == 0)      ? tp[tpIndex].tDiv      : uiScopeTDiv;
                    double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale   : uiScopeScale;

                    // Programmable Load Board: Close HS, HF, DMM, and Load input relays to have the Kelvin connection on the resistor loads. (step2b)
                    StringS sharkfinChRly("SharkfinChRly");
                    sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                    sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                    sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
                    sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                    if (verbose >= 1)
                        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    //sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    //Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    // Set as active group
                    //StringS sharkfinLoadRly("SharkfinLoadRly");
                    //sharkfinObj.SharkfinGroupAdd(sharkfinLoadRly);
                    //sharkfinObj.SharkfinGroupSet(sharkfinLoadRly);
                    // Sharkfin: Close the resistor relays (step2b)
                    if (tpIndex != 24)
                        sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                    if (tpIndex == 21 || tpIndex == 24)
                        sharkfinObj.SharkfinLoad(C1N, bankIdx, RLY_CLOSE);
                    if (tpIndex == 22)
                        sharkfinObj.SharkfinLoad(C10N, bankIdx, RLY_CLOSE);
                    if (tpIndex == 25 || tpIndex == 26)
                        VI.SetAmmeterCompensation(msrPin, true); // Ammeter Compensation On
                    if (verbose >= 1)
                        //sharkfinObj.SharkfinRelayRead(sharkfinLoadRly);
                        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

                    // Setup the scope capture (step3)
                    if(!VI100_DcvUtil::isSim() && uiScopeTrig)
                    {
                        // Probe Gain
                        scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                        // AC coupling (step3a)
                        scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_AC);
                        // Time/division: tdiv-200us /20MHz BW limit (step3b)
                        scpiObj.setHorizontalScale(scopeTDiv);
                        scpiObj.setChannelBandwidth(CHANNEL_SRC_CH1, 20e6);
                        // Time Trigger Position: 25% (step3c)
                        scpiObj.setHorizontalPosition(25);
                        // Channel 1 Position set to 0 divisions/ Vdiv 100mV (step3d)
                        scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeScale);
                        scpiObj.setChannelPosition(CHANNEL_SRC_CH1, 0);
                    }

                    // Set up the channel (Mode, BW, Load, V Rng, I Rng, I Val, Clamp) (step4)
                    // For VI.Gate(VI_GATE_OFF_HIZ). vClamp need within MVRange: Set MVRang first.
                    VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
                    VI.SetClampsV(msrPin, tp[tpIndex].vClamp, -tp[tpIndex].vClamp);
                    VI.ForceI(msrPin, 0.0, iRange1); // Specify FI range before SetClampI
                    VI.SetBandwidth(msrPin, VI100_DcvUtil::BWRanges[bwIndex]);
                    VI.SetClampsI(msrPin, tp[tpIndex].iRange1, -tp[tpIndex].iRange1);

                    VI.ForceI(msrPin, fiVal, iRange1);
                    // Gate:on (step5)
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    // Wait 500us (step7)
                    Cosmos::MicroSecDelay::wait(500);

                    string taskNameFilePath ("Shark_4_3_2_FITransientsSwitchingRangesFI0A");
                    // Container: axis0=fiRng1,2; axis1=X,Y; axis2=data
                    const int adcPlotSamples = (uiAdcPlotSamples !=  0)? uiAdcPlotSamples : tp[tpIndex].adcPlotSamples;
                    int       adcPlotStart   = (uiAdcPlotStart   != -1)? uiAdcPlotStart   : tp[tpIndex].adcPlotStart;
                    FloatS3D voltagePlotAdc   (2, 2, adcPlotSamples);
                    FloatS3D voltagePlotScope (2, 2, scopeSamples);
                    // Fist, change current range from IRng1 to IRng2 (step7).
                    // Second, Change current range from IRng2 to IRng1 (step9)
                    constexpr int fiRng2Idx = 0;
                    constexpr int fiRng1Idx = 1;
                    for (int rptCnt = 0; rptCnt < 2; ++rptCnt) {
                        double fiRange (0.0);
                        std::stringstream tpInfo;
                        std::stringstream tpInfoPlotFilePath;
                        bool changeToLargeRng;
                        // Make element size  of bwFormatArr 6 bype for simplify auto data collection
                        string bwFormatArr[8]
                            = {"005kHz", "010kHz", "020kHz", "040kHz", "080kHz", "160kHz", "320kHz", "640kHz"};
                        // Make tpIdFormat 2 bype for simplify auto data collection
                        string tpIdFormat = tp[tpIndex].testItemId;
                        if (tpIdFormat.length() == 1)
                            tpIdFormat = "0" + tpIdFormat;
                        if (rptCnt == fiRng2Idx) {
                            fiRange = iRange2;
                            tpInfo << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                   << " to " << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                   << " FI " << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                   << " BW " << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bwIndex])
                                   << " TP " << tp[tpIndex].testItemId;
                            tpInfoPlotFilePath << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                               << "_to_" << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                               << "_FI_" << std::setprecision(2) << fiVal
                                               << "_BW_" << bwFormatArr[bwIndex]
                                               << "_TP_" << tpIdFormat;
                            changeToLargeRng = (iRange2 > iRange1) ? true : false;
                        }
                        else if (rptCnt == fiRng1Idx) {
                            fiRange = iRange1;
                            tpInfo << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                   << " to " << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                   << " FI " << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                   << " BW " << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bwIndex])
                                   << " TP " << tp[tpIndex].testItemId;
                            tpInfoPlotFilePath << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                               << "_to_" << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                               << "_FI_" << std::setprecision(2) << fiVal
                                               << "_BW_" << bwFormatArr[bwIndex]
                                               << "_TP_" << tpIdFormat;
                            changeToLargeRng = (iRange1 > iRange2) ? true : false;
                        }

                        // Initiate scope capture
                        if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.Clear();
                            // Scope trigger mode setup
                            scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                            scpiObj.setTriggerEdgeSource(CHANNEL_SRC_CH1);
                            scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);

                            bool positiveSpike (true);
                            if ( (changeToLargeRng && (fiVal < 0)) || (!changeToLargeRng && (fiVal >= 0)) )
                                positiveSpike = false;

                            if (positiveSpike == true) {
                                scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                                scpiObj.setTriggerLevel(scopeTrigLevel);
                            }
                            else if (positiveSpike == false) {
                                scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_FALL);
                                scpiObj.setTriggerLevel(scopeTrigLevel*-1);
                            }
                            Cosmos::MicroSecDelay::wait(scopeCmdDly);
                        }

                        VI.ClearMeasurements(msrPin);
                        constexpr int ADC_SAMPLES = 262144;
                        VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, UTL_VOID, 1);
                        // Show previoue status before changing
                        Cosmos::MicroSecDelay::wait(50);

                        // Change fiIRng
                        VI.ForceI(msrPin, fiVal, fiRange);

                        // Necessary delay time for scope trigger
                        Cosmos::MicroSecDelay::wait(triggerStableDly);

                        // Read scope capture data ===
                        FloatS1D inputData1(scopeSamples, 0.0);
                        FloatS   amplitudeScope(0.0);
                        if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            float ch1Scale = 0.0;
                            inputData1 = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                            // Read the amplitude value
                            scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_AMPLITUDE);
                            amplitudeScope = scpiObj.queryImmedMeasValue();
                        }

                        // Datalog the amplitude value
                        int measureIDlogId(testIDSwitchFiRange+bwIndex*1000+tpIndex*10+rptCnt);
                        std::stringstream DlogMsg;

                        DlogMsg.str("");
                        DlogMsg << "Amplitude Range " << tpInfo.str();

                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureIDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ amplitudeScope,
                            /* expected */ amplitudeScope,
                            /* loLim    */ amplitudeScope,
                            /* hiLim    */ amplitudeScope,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO ,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ DlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        // Dump scope read back data to csv file and plot
                        for (int index = 0; index < scopeSamples; ++index)
                            voltagePlotScope[rptCnt][1][index] = inputData1[index];

                        FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                        VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, 0.0);

                        int crossing (0);
                        int start (0);
                        //constexpr double filterVal (20e-3); // 20mV TODO
                        double vMeasExp = fiVal * tp[tpIndex].rload;
                        for (int i = 0; i < ADC_SAMPLES; ++i) {
                          if ((vMeasSampleAdc[SITE_1][i] > vMeasExp + filterVal) | (vMeasSampleAdc[SITE_1][i] < vMeasExp - filterVal)) {
                            crossing = i;
                            if (verbose > 0)
                               std::cout << "crossing: " << crossing << std::endl;
                            break;
                          }
                        }
                        int AdcPlotBeforeCrossing = static_cast<int> (adcPlotSamples / 4);
                        if (crossing > AdcPlotBeforeCrossing) {
                            start = (crossing - AdcPlotBeforeCrossing);
                            if ((start + adcPlotSamples) >= ADC_SAMPLES) {
                                std::cout << "ADC plot samples over max, reset start position" << std::endl;
                                start = 0;
                            }
                        }
                        else
                            start = 0;
                        //std::cout << "start: " << start << std::endl;
                        // if "Detect spike" or "No user setup"
                        if ((crossing > 0) && (uiAdcPlotStart == -1))
                           adcPlotStart = start;

                        // Get the data size of "adcPlotSamples" start from "uiAdcPlotStart" of vMeasSampleAdc
                        if ((adcPlotStart + adcPlotSamples) > ADC_SAMPLES) {
                            adcPlotStart = 0;
                            std::cout << "CAUTION: adcPlotStart + adcPlotSamples) should less than max sample size <262144>" << std::endl;
                        }
                        // Plot ADC all samples
                        for (int index = 0; index < adcPlotSamples; ++index)
                            voltagePlotAdc[rptCnt][1][index] = vMeasSampleAdc[SITE_1][index + adcPlotStart];

                        // Show one curve on each plot
                        std::string curveHeader;
                        curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                        StringS1D headers(2);
                        headers[0] = "Sample";
                        headers[1] = curveHeader.c_str();
                        string taskName ("FI Transients Switching Ranges FI 0A");
                        if (plotScopeEnable == true) {
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " Scope Data";
                            std::stringstream plotPath;
                            if (changeToLargeRng)
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_SmallToLarge_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;
                            else
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_LargeToSmall_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;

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
                            for (int i=0; i < scopeSamples; ++i)
                                voltagePlotScope[rptCnt][0][i] = i / scaleSize;

                            VI100_DcvUtil::WriteSVArray(voltagePlotScope[rptCnt], headers, plotPath.str(), "\t");

                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotScope[rptCnt], plotPath.str(), 0 /*lines*/, headers);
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
                                scopeSamples,             // xMax
                                -tp[tpIndex].vRange,      // y1Min  // This could be optimized.
                                tp[tpIndex].vRange * 2,   // y1Max. // This could be optimized.
                                "",                       // y2Label
                                plotNoPersist,            // nopersist
                                0,                        // y2Min
                                0,                        // y2Max
                                true,                     // autoScaleX
                                true,                     // autoscaleY1
                                false,                    // autoscaleY2
                                false                     // logY2
                                );
                        } // if (plotScopeEnable)

                        if (plotAdcEnable == true) {
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " ADC Data";
                            std::stringstream plotPath;
                            if (changeToLargeRng)
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_SmallToLarge_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;
                            else
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_LargeToSmall_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;

                            // plot x-axis value =====
                            double scaleSize {0};
                            const int ADC_SAMPLE_RATE = 2e+6;;

                            // Scale x-axis with the fixed time unit (us)
                            // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                            scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                            for (int i=0; i < adcPlotSamples; ++i)
                                voltagePlotAdc[rptCnt][0][i] = i / scaleSize;

                            VI100_DcvUtil::WriteSVArray(voltagePlotAdc[rptCnt], headers, plotPath.str(), "\t");

                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc[rptCnt], plotPath.str(), 0 /*lines*/, headers);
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
                                adcPlotSamples,           // xMax
                                -tp[tpIndex].vRange,      // y1Min
                                tp[tpIndex].vRange * 2,   // y1Max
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

                    // FI=0A and Gate:off (step13)
                    VI.ForceI(msrPin, 0.0, iRange1);
                    VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                    // For VI.Gate(VI_GATE_OFF_HIZ). vClamp need within MVRange: Reset vClamp
                    VI.SetClampsV(msrPin, 1.25, -1.25);
                    if (tpIndex == 25 || tpIndex == 26)
                        VI.SetAmmeterCompensation(msrPin, false); // Ammeter Compensation Off

                    // Save measure data to csv file
                    std::stringstream tpInfoCsvFilePath;
                    tpInfoCsvFilePath << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << "_" << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                      << "_FI_" << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                      << "_BW_" << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bwIndex])
                                      << "_TP"  << tp[tpIndex].testItemId;
                    std::stringstream csvFullPath;
                    csvFullPath << dataPath << "/" << vi100Serialnum << "_" << timeInfo << "_" << taskNameFilePath << "_" << tpInfoCsvFilePath.str() << ".csv";

                    std::ofstream csvFile;
                    csvFile.open(csvFullPath.str(), std::ios::app);

                    // For scopeSamples != adcPlotSamples, add "0" to have the same sample size
                    int dataSize = (scopeSamples > adcPlotSamples) ? scopeSamples : adcPlotSamples;
                    csvFile << "Slot=" << slot << " Chan=" << chan << "," << "Scope(FiRng2)" << "," << "Scope(FiRng1)" << "," << "ADC(FiRng2)" << "," << "ADC(FiRng1)" << std::endl;
                    csvFile << "Slot=" << slot << " Chan=" << chan
                            << "," << "Scope(" << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << ")"
                            << "," << "Scope(" << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << ")"
                            << "," << "ADC("   << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << ")"
                            << "," << "ADC("   << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << ")";

                    for (int index = 0; index < dataSize; ++index) {
                        if (index < scopeSamples)
                            csvFile << "," << voltagePlotScope[fiRng2Idx][1][index] << "," << voltagePlotScope[fiRng1Idx][1][index];
                        else
                            csvFile << "," << "" << "," << "";

                        if (index < adcPlotSamples)
                            csvFile << "," << voltagePlotAdc[fiRng2Idx][1][index] << "," << voltagePlotAdc[fiRng1Idx][1][index]  << std::endl;
                        else
                            csvFile << "," << "" << "," << "" << std::endl;
                    }
                    csvFile << std::endl;
                    csvFile.close();
                    // This command resets the VI100 Sharkfin to a power-up state, switching off all relays and resetting all groups
                    sharkfinObj.SharkfinReset();
                } // for loop testPoint
            } // for loop: bwIbdex
            // Reset
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        } // utl_IPinMLIter

        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } //cageItr

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return true;
}

// ---------------------------------------------------------------------------
//=============================================================================
// #4.3.3.3 Current forcing range-change transients
// For all testing channels (1 to 8), set force mode to FI, with all parameters (V Clamp, I Rng, R Load). 
// Capture transients during changing current range when FI=+/-10% current range.  
// 1. Use the SMC+ in engineering mode.
// 2. Program the setup with standard APIs for both the VI100 channel x and the Programmable Load Board, x=1..8.
//   A. VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
//   B. Programmable Load Board: Close HS, HF, DMM (Voltmeter) and Load input relays to have the Kelvin connection on the resistor loads.
// 3. Setup the scope capture.
//   A. Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling.
//   B. Time/division: tdiv-200us/20MHz BW limit.
//   C. Trigger input Channel 1 with 25mV trigger level/Time Trigger Position: 25%.
//   D. Channel 1 Position set to 0 divisions, Voltage/division: vdiv.
// 4. Set up the channel (Mode, BW, Load, V Rng, I Rng, I Val, Clamp).
// 5. Gate: on.
// 6. Wait 10 Âs
// 7. Change current range from I Rng1 to I Rng2.
// 8. Wait 500 Âs
// 9. For the same channel, change current range from IRng2 to IRng1.
// 10. Wait 500 Âs
// 11. Force current to 0A/Gate:off.
// 12. Save scope waveform.
// 13. Repeat steps 4 to 12 with other bandwidths: 160k and 640k.
// 14. Repeat steps 4 to 13 with other 7 channels.
// 15. Set all channels to FV=0 with I clamp = 5mA.
//=============================================================================
bool VI100_ForceCurrentTransients::CurrentForcingRangeChangeTransients(const utl_IPinML& iPins)
{
    // Check all BW for each test item
    struct iForceStruct
    {
        LOAD_TYPE rLoadType;
        double rload;
        double vRange;
        double fiVal;
        double iRange1;
        double iRange2;
        double vClamp;
        double tDiv;       // Scope Time Division
        double chScale;    // Scope Voltage Scale
        double trigLevel;  // Scope Trigger Level
        string testItemId;
        string rLoadStr;
        int    adcPlotSamples;
        int    adcPlotStart;

        // Constructor
        iForceStruct(
                LOAD_TYPE rLoadType,
                double rload,
                double vRange,
                double fiVal,
                double iRange1,
                double iRange2,
                double vClamp,
                double tDiv,
                double chScale,
                double trigLevel,
                string testItemId,
                string rLoadStr,
                int    adcPlotSamples,
                int    adcPlotStart) :
            rLoadType(rLoadType),
            rload(rload),
            vRange(vRange),
            fiVal(fiVal),
            iRange1(iRange1),
            iRange2(iRange2),
            vClamp(vClamp),
            tDiv(tDiv),
            chScale(chScale),
            trigLevel(trigLevel),
            testItemId(testItemId),
            rLoadStr(rLoadStr),
            adcPlotSamples(adcPlotSamples),
            adcPlotStart(adcPlotStart)  {}
    };

    bool testPassed (true);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose  (0);
    auto dataPath ("/tmp");
    bool plotScopeEnable (true);
    bool plotAdcEnable   (false);
    bool plotNoPersist   (true);
    int  selectedTpIdx   (0); // Default(0) to run all testpoint.

    double uiScopeTrigLevel (0.0);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    double scopeProbeGain   (0.0);
    bool   uiScopeTrig      (true);
    int    uiAdcPlotSamples (0);
    int    uiAdcPlotStart   (0);

    // Necessary property to fine tune: fiVal,iRange1,iRange2
    double uiBwVal (0);
    double uiFiVal (0.0);
    double uiIRng1 (0.0);
    double uiIRng2 (0.0);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DiagSupportLib::GetCharParameter("Verbose",         verbose);
    DiagSupportLib::GetCharParameter("Task3_SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx",    selectedTpIdx);

    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",      uiAdcPlotStart);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);

    DiagSupportLib::GetCharParameter("Task3_SelectedBW", uiBwVal);
    DiagSupportLib::GetCharParameter("Task3_FiVal",      uiFiVal);
    DiagSupportLib::GetCharParameter("Task3_IRange1",    uiIRng1);
    DiagSupportLib::GetCharParameter("Task3_IRange2",    uiIRng2);

    std::vector<iForceStruct> tp = {
        //  rloadType   rload  vRange     fiVal  iRange1  iRange2  vClamp     tDiv  chSacle  trigLevel  testItemId  rLoadStr adcPlotSamples adcPlotStart
        //  ---------   -----  ------     -----   ------   ------  ------     ----  -------  ---------  ----------  -------- -------------- ------------
        {       R10M,   10e6,      5,    50e-9,  500e-9,    5e-6,      5,   40e-6,    0.05,      0.06,        "1",   "R10M",          8000,       7000 },
        {       R10M,   10e6,      5,   -50e-9,  500e-9,    5e-6,      5,   40e-6,    0.05,      0.06,        "2",   "R10M",          8000,       7000 },
        {      R100K,  100e3,   1.25,   0.5e-6,    5e-6,   50e-6,   1.25,   40e-6,    0.05,      0.06,        "3",  "R100K",          8000,       7000 },
        {      R100K,  100e3,   1.25,  -0.5e-6,    5e-6,   50e-6,   1.25,   40e-6,    0.05,      0.06,        "4",  "R100K",          8000,       7000 },
        {       R10K,   10e3,   1.25,     5e-6,   50e-6,  500e-6,   1.25,   40e-6,    0.05,      0.06,        "5",   "R10K",           800,       7000 },
        {       R10K,   10e3,   1.25,    -5e-6,   50e-6,  500e-6,   1.25,   40e-6,    0.05,      0.06,        "6",   "R10K",           800,       7000 },
        {        R1K,    1e3,   1.25,    50e-6,  500e-6,    5e-3,   1.25,   20e-6,    0.05,      0.06,        "7",    "R1K",           400,       7000 },
        {        R1K,    1e3,   1.25,   -50e-6,  500e-6,    5e-3,   1.25,   20e-6,    0.05,      0.06,        "8",    "R1K",           400,       7000 },
        {       R100,    100,   1.25,   0.5e-3,    5e-3,   50e-3,   1.25,   20e-6,    0.05,      0.06,        "9",   "R100",           400,       7000 },
        {       R100,    100,   1.25,  -0.5e-3,    5e-3,   50e-3,   1.25,   20e-6,    0.05,      0.06,       "10",   "R100",           400,       7000 },
        {        R10,     10,   1.25,     5e-3,   50e-3,  500e-3,   1.25,   20e-6,    0.05,      0.06,       "11",    "R10",           400,       7000 },
        {        R10,     10,   1.25,    -5e-3,   50e-3,  500e-3,   1.25,   20e-6,    0.05,      0.06,       "12",    "R10",           400,       7000 } 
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
    VI100_DcvUtil::SafeMode(viAiPins);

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
        constexpr int scopeSamples (1000);
        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
            // Scope: Waveform transfer command
            scpiObj.setRecordLength(scopeSamples);
            FloatS recordLength = scpiObj.queryRecordLength();
            if (verbose >= 1)
                std::cout << "recordLength= " << (float) recordLength << std::endl;
        }

        // Repeat steps 4 to 13 for bank1. (step14)
        int  pinIdx (0);
        for (utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {

            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            // sharkfin: one bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            string vi100Serialnum("");
            if (instr) {
                if (verbose)
                    std::cout << "VI100 Info: " << (*instr) << std::endl;

                Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
                Core::InstrumentId const &digId(digInfo.getId());
                vi100Serialnum = digId.serialNum();
            }

            // Run one sharkfin first bank only (step2)
//            if (bankIdx > 0)
//                break;

            // Program the setup with standard APIs for both the VI100 channel x and the Programmable Load Board (step2)
            // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote). (step2a)
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

            // Repeat steps 4 to 12 with bandwidths: 5k, 160k and 640k.(step13)
            for (int bwIndex = 0; bwIndex < 8; ++bwIndex) {
                // Run the selected BW.
                if (uiBwVal > 0 && (uiBwVal != VI100_DcvUtil::BWRanges[bwIndex]))
                    continue;
                if (uiBwVal == 0 && (VI100_DcvUtil::BWRanges[bwIndex] != VI100_DcvUtil::BW5k && VI100_DcvUtil::BWRanges[bwIndex] != VI100_DcvUtil::BW160k && VI100_DcvUtil::BWRanges[bwIndex] != VI100_DcvUtil::BW640k))
                    continue;

                const int tpSize = tp.size();
                for (int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                    // Run the selected test point. selectedTpIdx start from 1.
                    if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                        continue;

                    // If the user setup value is not equal to 0, use the value.
                    double fiVal   = (uiFiVal == 0) ? tp[tpIndex].fiVal   : uiFiVal;
                    double iRange1 = (uiIRng1 == 0) ? tp[tpIndex].iRange1 : uiIRng1;
                    double iRange2 = (uiIRng2 == 0) ? tp[tpIndex].iRange2 : uiIRng2;

                    double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                    double scopeTDiv      = (uiScopeTDiv == 0)      ? tp[tpIndex].tDiv      : uiScopeTDiv;
                    double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale   : uiScopeScale;

                    // Programmable Load Board: Close HS, HF, DMM, and Load input relays to have the Kelvin connection on the resistor loads. (step2b)
                    StringS sharkfinChRly("SharkfinChRly");
                    sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                    sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                    sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
                    sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                    if (verbose >= 1)
                        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    // Set as active group
                    //StringS sharkfinLoadRly("SharkfinLoadRly");
                    //sharkfinObj.SharkfinGroupAdd(sharkfinLoadRly);
                    //sharkfinObj.SharkfinGroupSet(sharkfinLoadRly);
                    // Sharkfin: Close the resistor relays (step2b)
                    sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                    if (verbose >= 1)
                        //sharkfinObj.SharkfinRelayRead(sharkfinLoadRly);
                        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

                    // Setup the scope capture (step3)
                    if(!VI100_DcvUtil::isSim() && uiScopeTrig)
                    {
                        // Probe Gain
                        scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                        // AC coupling (step3a)
                        scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_AC);
                        // Time/division: tdiv-200us /20MHz BW limit (step3b)
                        scpiObj.setHorizontalScale(scopeTDiv);
                        scpiObj.setChannelBandwidth(CHANNEL_SRC_CH1, 20e6);
                        // Time Trigger Position: 25% (step3c)
                        scpiObj.setHorizontalPosition();
                        // Channel 1 Position set to 0 divisions/ Vdiv 100mV (step3d)
                        scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeScale);
                        scpiObj.setChannelPosition(CHANNEL_SRC_CH1, 0);
                    }

                    // Set up the channel (Mode, BW, Load, V Rng, I Rng, I Val, Clamp) (step4)
                    // For VI.Gate(VI_GATE_OFF_HIZ). vClamp need within MVRange: Set MVRang first.
                    VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
                    VI.SetClampsV(msrPin, tp[tpIndex].vClamp, -tp[tpIndex].vClamp);
                    VI.ForceI(msrPin, 0.0, iRange1); // Specify FI range before SetClampI
                    VI.SetBandwidth(msrPin, VI100_DcvUtil::BWRanges[bwIndex]);
                    VI.SetClampsI(msrPin, tp[tpIndex].iRange1, -tp[tpIndex].iRange1);

                    VI.ForceI(msrPin, fiVal, iRange1);
                    // Gate:on (step5)
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    // Wait 500us (step7)
                    // Add extra delay, fix the TP01 MV away from the target value
                    Cosmos::MicroSecDelay::wait(1000000);
                    string taskNameFilePath ("Shark_4_3_3_FITransientsSwitchingRanges");
                    // Container: axis0=fiRng1,2; axis1=X,Y; axis2=data
                    const int adcPlotSamples = (uiAdcPlotSamples !=  0)? uiAdcPlotSamples : tp[tpIndex].adcPlotSamples;
                    int       adcPlotStart   = (uiAdcPlotStart   != -1)? uiAdcPlotStart   : tp[tpIndex].adcPlotStart;
                    FloatS3D voltagePlotAdc   (2, 2, adcPlotSamples);
                    FloatS3D voltagePlotScope (2, 2, scopeSamples);
                    // Fist, change current range from IRng1 to IRng2 (step7).
                    // Second, Change current range from IRng2 to IRng1 (step9)
                    constexpr int fiRng2Idx = 0;
                    constexpr int fiRng1Idx = 1;
                    for (int rptCnt = 0; rptCnt < 2; ++rptCnt) {
                        double fiRange (0.0);
                        std::stringstream tpInfo;
                        std::stringstream tpInfoPlotFilePath;
                        bool changeToLargeRng;
                        // Make element size  of bwFormatArr 6 bype for simplify auto data collection
                        string bwFormatArr[8]
                            = {"005kHz", "010kHz", "020kHz", "040kHz", "080kHz", "160kHz", "320kHz", "640kHz"};
                        // Make tpIdFormat 2 bype for simplify auto data collection
                        string tpIdFormat = tp[tpIndex].testItemId;
                        if (tpIdFormat.length() == 1)
                            tpIdFormat = "0" + tpIdFormat;
                        if (rptCnt == fiRng2Idx) {
                            fiRange = iRange2;
                            tpInfo << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                   << " to " << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                   << " FI " << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                   << " BW " << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bwIndex])
                                   << " TP " << tp[tpIndex].testItemId;
                            tpInfoPlotFilePath << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                               << "_to_" << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                               << "_FI_" << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                               << "_BW_" << bwFormatArr[bwIndex]
                                               << "_TP_" << tpIdFormat;
                            changeToLargeRng = (iRange2 > iRange1) ? true : false;
                        }
                        else if (rptCnt == fiRng1Idx) {
                            fiRange = iRange1;
                            tpInfo << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                   << " to " << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                   << " FI " << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                   << " BW " << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bwIndex])
                                   << " TP " << tp[tpIndex].testItemId;
                            tpInfoPlotFilePath << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                               << "_to_" << std::setprecision(2) << Cosmos::AmperageValue(iRange1)
                                               << "_FI_" << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                               << "_BW_" << bwFormatArr[bwIndex]
                                               << "_TP_" << tpIdFormat;
                            changeToLargeRng = (iRange1 > iRange2) ? true : false;
                        }

                        // Initiate scope capture
                        if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.Clear();
                            // Scope trigger mode setup
                            scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                            scpiObj.setTriggerEdgeSource(CHANNEL_SRC_CH1);
                            scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);

                            bool positiveSpike (true);
                            if ( (changeToLargeRng && (fiVal < 0)) || (!changeToLargeRng && (fiVal >= 0)) )
                                positiveSpike = false;

                            if (positiveSpike == true) {
                                scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                                scpiObj.setTriggerLevel(scopeTrigLevel);
                            }
                            else if (positiveSpike == false) {
                                scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_FALL);
                                scpiObj.setTriggerLevel(scopeTrigLevel*-1);
                            }
                            Cosmos::MicroSecDelay::wait(scopeCmdDly);
                        }

                        VI.ClearMeasurements(msrPin);
                        // Add breakpoint for HW debug
                        if (verbose >= 1)
                            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before StartMeasure and Change fiIRng", "Before StartMeasure and Change fiIRng");
                        constexpr int ADC_SAMPLES = 262144;
                        VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, UTL_VOID, 1);
                        // Show previoue status before changing
                        Cosmos::MicroSecDelay::wait(50);

                        // Change fiIRng
                        VI.ForceI(msrPin, fiVal, fiRange);

                        // Necessary delay time for scope trigger
                        Cosmos::MicroSecDelay::wait(triggerStableDly);

                        // Read scope capture data ===
                        FloatS1D inputData1(scopeSamples, 0.0);
                        FloatS   amplitudeScope(0.0);
                        if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            float ch1Scale = 0.0;
                            inputData1 = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                            // Read the amplitude value
                            scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_AMPLITUDE);
                            amplitudeScope = scpiObj.queryImmedMeasValue();
                        }

                        // Datalog the amplitude value
                        int measureIDlogId(testIDSwitchFiRange+bwIndex*1000+tpIndex*10+rptCnt);
                        std::stringstream DlogMsg;

                        DlogMsg.str("");
                        DlogMsg << "Amplitude Range " << tpInfo.str();

                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureIDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ amplitudeScope,
                            /* expected */ amplitudeScope,
                            /* loLim    */ amplitudeScope,
                            /* hiLim    */ amplitudeScope,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO ,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ DlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);

                        // Dump scope read back data to csv file and plot
                        for (int index = 0; index < scopeSamples; ++index)
                            voltagePlotScope[rptCnt][1][index] = inputData1[index];
    
                        FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                        VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, 0.0);

                        int crossing (0);
                        int start (0);
                        constexpr double filterVal (20e-3); // 20mV TODO
                        double vMeasExp = fiVal * tp[tpIndex].rload;
                        for (int i = 0; i < ADC_SAMPLES; ++i) {
                          if ((vMeasSampleAdc[SITE_1][i] > vMeasExp + filterVal) | (vMeasSampleAdc[SITE_1][i] < vMeasExp - filterVal)) {
                            crossing = i;
                            if (verbose > 0)
                               std::cout << "crossing: " << crossing << std::endl;
                            break;
                          }
                        }
                        int AdcPlotBeforeCrossing = static_cast<int> (adcPlotSamples / 4);
                        if (crossing > AdcPlotBeforeCrossing) {
                            start = (crossing - AdcPlotBeforeCrossing);
                            if ((start + adcPlotSamples) >= ADC_SAMPLES) {
                                std::cout << "ADC plot samples over max, reset start position" << std::endl;
                                start = 0;
                            }
                        }
                        else
                            start = 0;
                        //std::cout << "start: " << start << std::endl;
                        // if "Detect spike" or "No user setup"
                        if ((crossing > 0) && (uiAdcPlotStart == -1))
                           adcPlotStart = start;

                        // Get the data size of "adcPlotSamples" start from "uiAdcPlotStart" of vMeasSampleAdc
                        if ((adcPlotStart + adcPlotSamples) > ADC_SAMPLES) {
                            adcPlotStart = 0;
                            std::cout << "CAUTION: adcPlotStart + adcPlotSamples) should less than max sample size <262144>" << std::endl;
                        }
                        // Plot ADC all samples
                        for (int index = 0; index < adcPlotSamples; ++index)
                            voltagePlotAdc[rptCnt][1][index] = vMeasSampleAdc[SITE_1][index + adcPlotStart];

                        // Show one curve on each plot
                        std::string curveHeader;
                        curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                        StringS1D headers(2);
                        headers[0] = "Sample";
                        headers[1] = curveHeader.c_str();
                        string taskName ("FI Transients Switching Ranges");
                        if (plotScopeEnable == true) {
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " Scope Data";
                            std::stringstream plotPath;
                            if (changeToLargeRng)
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_SmallToLarge_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;
                            else
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_LargeToSmall_" << tpInfoPlotFilePath.str() << "_Type_ScopeData_" << curveHeader;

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
                            for (int i=0; i < scopeSamples; ++i)
                                voltagePlotScope[rptCnt][0][i] = i / scaleSize;

                            VI100_DcvUtil::WriteSVArray(voltagePlotScope[rptCnt], headers, plotPath.str(), "\t");

                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotScope[rptCnt], plotPath.str(), 0 /*lines*/, headers);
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
                                scopeSamples,             // xMax
                                -tp[tpIndex].vRange,      // y1Min  // This could be optimized.
                                tp[tpIndex].vRange * 2,   // y1Max. // This could be optimized.
                                "",                       // y2Label
                                plotNoPersist,            // nopersist
                                0,                        // y2Min
                                0,                        // y2Max
                                true,                     // autoScaleX
                                true,                     // autoscaleY1
                                false,                    // autoscaleY2
                                false                     // logY2
                                );
                        } // if (plotScopeEnable)

                        if (plotAdcEnable == true) {
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " ADC Data";
                            std::stringstream plotPath;
                            if (changeToLargeRng)
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_SmallToLarge_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;
                            else
                                plotPath << dataPath 
                                         << "/" << taskNameFilePath << "_LargeToSmall_" << tpInfoPlotFilePath.str() << "_Type_ADCData_" << curveHeader;

                            // plot x-axis value =====
                            double scaleSize {0};
                            const int ADC_SAMPLE_RATE = 2e+6;;

                            // Scale x-axis with the fixed time unit (us)
                            // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                            scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                            for (int i=0; i < adcPlotSamples; ++i)
                                voltagePlotAdc[rptCnt][0][i] = i / scaleSize;

                            VI100_DcvUtil::WriteSVArray(voltagePlotAdc[rptCnt], headers, plotPath.str(), "\t");

                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc[rptCnt], plotPath.str(), 0 /*lines*/, headers);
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
                                adcPlotSamples,           // xMax
                                -tp[tpIndex].vRange,      // y1Min
                                tp[tpIndex].vRange * 2,   // y1Max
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

                    // FI=0A and Gate:off (step13)
                    VI.ForceI(msrPin, 0.0, iRange1);
                    VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                    // For VI.Gate(VI_GATE_OFF_HIZ). vClamp need within MVRange: Reset vClamp
                    VI.SetClampsV(msrPin, 1.25, -1.25);
                    // Save measure data to csv file
                    std::stringstream tpInfoCsvFilePath;
                    tpInfoCsvFilePath << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << "_" << std::setprecision(2) << Cosmos::AmperageValue(iRange2)
                                      << "_FI_" << std::setprecision(2) << Cosmos::AmperageValue(fiVal)
                                      << "_BW_" << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bwIndex])
                                      << "_TP"  << tp[tpIndex].testItemId;
                    std::stringstream csvFullPath;
                    csvFullPath << dataPath << "/" << vi100Serialnum << "_" << timeInfo << "_" << taskNameFilePath << "_" << tpInfoCsvFilePath.str() << ".csv";

                    std::ofstream csvFile;
                    csvFile.open(csvFullPath.str(), std::ios::app);

                    // For scopeSamples != adcPlotSamples, add "0" to have the same sample size
                    int dataSize = (scopeSamples > adcPlotSamples) ? scopeSamples : adcPlotSamples;
                    csvFile << "Slot=" << slot << " Chan=" << chan << "," << "Scope(FiRng2)" << "," << "Scope(FiRng1)" << "," << "ADC(FiRng2)" << "," << "ADC(FiRng1)" << std::endl;
                    csvFile << "Slot=" << slot << " Chan=" << chan
                            << "," << "Scope(" << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << ")"
                            << "," << "Scope(" << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << ")"
                            << "," << "ADC("   << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << ")"
                            << "," << "ADC("   << std::setprecision(2) << Cosmos::AmperageValue(iRange2) << "to "  << std::setprecision(2) << Cosmos::AmperageValue(iRange1) << ")";

                    for (int index = 0; index < dataSize; ++index) {
                        if (index < scopeSamples)
                            csvFile << "," << voltagePlotScope[fiRng2Idx][1][index] << "," << voltagePlotScope[fiRng1Idx][1][index];
                        else
                            csvFile << "," << "" << "," << "";

                        if (index < adcPlotSamples)
                            csvFile << "," << voltagePlotAdc[fiRng2Idx][1][index] << "," << voltagePlotAdc[fiRng1Idx][1][index]  << std::endl;
                        else
                            csvFile << "," << "" << "," << "" << std::endl;
                    }
                    csvFile << std::endl;
                    csvFile.close();

                    // This command resets the VI100 Sharkfin to a power-up state, switching off all relays and resetting all groups
                    sharkfinObj.SharkfinReset();
                } // for loop testPoint
            } // for loop: bwIbdex
            // Reset
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        } // utl_IPinMLIter

        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return true;
}

// ---------------------------------------------------------------------------
void VI100_ForceCurrentTransients::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    VI.SetAmmeterCompensation(viAPins, false);

}
// ----------------------------------------------------------------------------

