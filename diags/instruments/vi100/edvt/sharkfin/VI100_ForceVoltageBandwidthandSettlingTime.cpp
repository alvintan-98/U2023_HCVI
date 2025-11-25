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
// Module: VI100_ForceVoltageBandwidthandSettlingTime.cpp
//
// Purpose:
// Force Voltage Bandwidth and Settling Time check for EDVT
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceVoltageBandwidthandSettlingTime.h"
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
//1.  Use the SMC+ in engineering mode
//2.  Program the setup with standard APIs for both the VI100 channel 1 and the Sharkfin
//a.  VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
//b.  Sharkfin: Close HS, HF, and DMM (Voltmeter) relays to have the Kelvin connection on an open load
//c.  Example Sharkfin Commands for testing Channel 1
//i.  GROUP:ADD VSST_CH_ONE
//ii. GROUP:SET VSST_CH_ONE
//iii.    CHANNEL:SET CH_1_A,CLOSE
//iv. CHANNEL:DMM:ALL V,CLOSE
//v.  RELAY:STATE CLOSE
//d.  Note: Sharkfin Documentation to refer to commands.
//e.  Note: Sharkfin commands must have each a 30 ms delay.
//3.  Setup the scope capture 
//a.  Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling)
//b.  Time/division: tdiv-See table below/20MHz BW limit 
//c.  Trigger input Channel 1 with 25mV trigger level/ Time Trigger Position: 25%
//d.  Channel 1 Position set to -2 divisions, Voltage/division: vdiv  See table below
//4.  Set up the channel according to line 1.1 in the table below (Mode, BW, V Rng, I Rng, Clamp)
//5.  Wait 10us
//6.  Set F Val according to line 1.1
//7.  Gate:on
//8.  Initiate scope capture 
//9.  Wait TWait (Could be FW based settle)
//10. Program F Val back to 0 V / Gate:off LoZ
//11. Wait TWait (Could be FW based settle)
//12. Save the scope waveform, datalog the following scope measurements:
//a.  rise time (10-90%), percent overshoot, percent undershoot 
//b.  settling time to 0.1%
//c.  slew rate for rows noted as Slew-limited via the formula: Vprog * 0.8 / rise time (10-90%)
//i.  Slew rate unit is expected to be in V/uS
//13. 3s Wait to permit scope to transfer all data
//14. Repeat steps 4-13 for remaining rows in Table 1 below
//15. Repeat steps 4-13 for all rows in Table 3 below
//16. Repeat Steps 4-15 for channels 2 to 32
///////////////////////////////////////////////////////////////////////////////

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageBandwidthandSettlingTime::Execute(const utl_IPinML& iPins)
{
    struct vForceStruct {
        double bandwidth;
        double vRange;
        double iRange;
        double vForce;
        int    attenuation;
        double iClamp;
        double tDiv;  // Scope Time Division
        double chScale;   // Scope Voltage Scale
        double trigLevel; // Scope Trigger Level
        int plotSamples;
        int plotBeforeCrossing;
        string testItemId;// Sequence of test item
        string vForceStr;

        // Constructor
        vForceStruct(
                double bandwidth,
                double vRange,
                double iRange,
                double vForce,
                int    attenuation,
                double iClamp,
                double tDiv,
                double chScale,
                double trigLevel,
                int plotSamples,
                int plotBeforeCrossing,
                string testItemId,
                string vForceStr) :
            bandwidth(bandwidth),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            attenuation(attenuation),
            iClamp(iClamp),
            tDiv(tDiv),
            chScale(chScale),
            trigLevel(trigLevel),
            plotSamples(plotSamples),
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
    double uiAdcPlotSamples (1000);
    double uiAdcPlotBeforeCrossing (250);
    double uiScopeTrigLevel (0.0);
    int    uiScopeYPos      (-2);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    bool   uiScopeTrig      (true);
    double scopeProbeGain   (0.0);
    bool   enableActiveSettleDump(false);
    bool   dumpData(false);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    Core::Register &reg(hwc.getRegister());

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
    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotBeforeCrossing", uiAdcPlotBeforeCrossing);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeYPosition",    uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("EnableActiveSettleDump", enableActiveSettleDump);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);

    double mVTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mVTolerance, 0.0, 0.0, 0.0);
    // attenuation: 0(1X),  1(10X), 2(20X)
    std::vector<vForceStruct> tp = {
        // bandwidth  vRange  iRange   vForce attenuation  iClamp    tDiv  chSacle  trigLevel  plotSamples  plotBeforeCrossing  testItemId  vForceStr  
        // ---------  ------  -------  ------ -----------  ------    ----  -------  ---------  -----------  ------------------  ----------  ---------  
        // Table: Force Voltage Settling Time Test Parameters
        {       5e3,    2.5,    5e-3,   0.25,          0,   5e-3, 100e-6,     0.2,    0.1875,        1000,                250,        "1",    "250mV" }, // Exponential
        {       5e3,    2.5,    5e-3,    2.5,          0,   5e-3,  50e-6,     1.0,     1.875,        1000,                250,        "2",     "2P5V" }, // Slew-limite
        {      10e3,    2.5,    5e-3,   0.25,          0,   5e-3,  25e-6,     0.2,    0.1875,        1000,                250,        "3",    "250mV" }, // Exponential
        {      10e3,    2.5,    5e-3,    2.5,          0,   5e-3,  25e-6,     1.0,     1.875,        1000,                250,        "4",     "2P5V" }, // Slew-limite
        {      20e3,    2.5,    5e-3,   0.25,          0,   5e-3,  25e-6,     0.2,    0.1875,        1000,                250,        "5",    "250mV" }, // Exponential
        {      20e3,    2.5,    5e-3,    2.5,          0,   5e-3,  25e-6,     1.0,     1.875,        1000,                250,        "6",     "2P5V" }, // Slew-limite
        {      40e3,    2.5,    5e-3,   0.25,          0,   5e-3,  25e-6,     0.2,    0.1875,        1000,                250,        "7",    "250mV" }, // Exponential
        {      40e3,    2.5,    5e-3,    2.5,          0,   5e-3,  25e-6,     1.0,     1.875,        1000,                250,        "8",     "2P5V" }, // Slew-limite
        {      80e3,    2.5,    5e-3,   0.25,          0,   5e-3,  25e-6,     0.2,    0.1875,        1000,                250,        "9",    "250mV" }, // Exponential
        {      80e3,    2.5,    5e-3,    2.5,          0,   5e-3,  25e-6,     1.0,     1.875,        1000,                250,       "10",     "2P5V" }, // Slew-limite
        {     160e3,    2.5,    5e-3,   0.25,          0,   5e-3,  25e-6,     0.2,    0.1875,        1000,                250,       "11",    "250mV" }, // Exponential
        {     160e3,    2.5,    5e-3,    2.5,          0,   5e-3,  25e-6,     1.0,     1.875,        1000,                250,       "12",     "2P5V" }, // Slew-limite
        
        {       5e3,    2.5,    5e-3,   0.25,          0,   5e-3, 200e-6,     0.2,    0.1875,        2000,                250,       "13",    "250mV" }, // Open Kelvin
        {      10e3,    2.5,    5e-3,   0.25,          0,   5e-3, 200e-6,     0.2,    0.1875,        2000,                250,       "14",    "250mV" }, // Open Kelvin
        {      20e3,    2.5,    5e-3,   0.25,          0,   5e-3, 200e-6,     0.2,    0.1875,        2000,                250,       "15",    "250mV" }, // Open Kelvin
        {      40e3,    2.5,    5e-3,   0.25,          0,   5e-3, 200e-6,     0.2,    0.1875,        2000,                250,       "16",    "250mV" }, // Open Kelvin
        {      80e3,    2.5,    5e-3,   0.25,          0,   5e-3, 200e-6,     0.2,    0.1875,        2000,                250,       "17",    "250mV" }, // Open Kelvin
        {     160e3,    2.5,    5e-3,   0.25,          0,   5e-3, 200e-6,     0.2,    0.1875,        2000,                250,       "18",    "250mV" }, // Open Kelvin
        // Table: Slew Rate as a Function of Voltage Range
        {       5e3,      5,    5e-3,      5,          0,   5e-3, 100e-6,       2,         1,        2000,                500,       "19",       "5V" }, // Slew-limited
        {      10e3,      5,    5e-3,      5,          0,   5e-3,  25e-6,       2,         1,        1000,                250,       "20",       "5V" }, // Slew-limited
        {      20e3,      5,    5e-3,      5,          0,   5e-3,  25e-6,       2,         1,        1000,                250,       "21",       "5V" }, // Slew-limited
        {      40e3,      5,    5e-3,      5,          0,   5e-3,  25e-6,       2,         1,        1000,                250,       "22",       "5V" }, // Slew-limited
        {      80e3,      5,    5e-3,      5,          0,   5e-3,  25e-6,       2,         1,        1000,                250,       "23",       "5V" }, // Slew-limited
        {     160e3,      5,    5e-3,      5,          0,   5e-3,  25e-6,       2,         1,        1000,                250,       "24",       "5V" },  // Slew-limited
        {       5e3,     10,    5e-3,     10,          0,   5e-3, 100e-6,       5,         5,        2000,               1000,       "25",      "10V" }, // Slew-limited
        {      10e3,     10,    5e-3,     10,          0,   5e-3, 100e-6,       5,         5,        2000,               1000,       "26",      "10V" }, // Slew-limited
        {      20e3,     10,    5e-3,     10,          0,   5e-3, 100e-6,       5,         5,        2000,               1000,       "27",      "10V" }, // Slew-limited
        {      40e3,     10,    5e-3,     10,          0,   5e-3, 100e-6,       5,         5,        2000,               1000,       "28",      "10V" }, // Slew-limited
        {      80e3,     10,    5e-3,     10,          0,   5e-3, 100e-6,       5,         5,        2000,               1000,       "29",      "10V" }, // Slew-limited
        {     160e3,     10,    5e-3,     10,          0,   5e-3, 100e-6,       5,         5,        2000,               1000,       "30",      "10V" }, // Slew-limited
        {       5e3,     25,    5e-3,     25,          0,   5e-3, 200e-6,      10,      12.5,        5000,               2000,       "31",      "25V" }, // Slew-limited
        {      10e3,     25,    5e-3,     25,          0,   5e-3, 200e-6,      10,      12.5,        5000,               2000,       "32",      "25V" }, // Slew-limited
        {      20e3,     25,    5e-3,     25,          0,   5e-3, 200e-6,      10,      12.5,        5000,               2000,       "33",      "25V" }, // Slew-limited
        {      40e3,     25,    5e-3,     25,          0,   5e-3, 200e-6,      10,      12.5,        5000,               2000,       "34",      "25V" }, // Slew-limited
        {      80e3,     25,    5e-3,     25,          0,   5e-3, 200e-6,      10,      12.5,        5000,               2000,       "35",      "25V" }, // Slew-limited
        {     160e3,     25,    5e-3,     25,          0,   5e-3, 200e-6,      10,      12.5,        5000,               2000,       "36",      "25V" }, // Slew-limited
        {       5e3,     50,    5e-3,     50,          0,   5e-3, 400e-6,      25,        25,        6000,               3000,       "37",      "50V" }, // Slew-limited
        {      10e3,     50,    5e-3,     50,          0,   5e-3, 400e-6,      25,        25,        6000,               3000,       "38",      "50V" }, // Slew-limited
        {      20e3,     50,    5e-3,     50,          0,   5e-3, 400e-6,      25,        25,        6000,               3000,       "39",      "50V" }, // Slew-limited
        {      40e3,     50,    5e-3,     50,          0,   5e-3, 400e-6,      25,        25,        6000,               3000,       "40",      "50V" }, // Slew-limited
        {      80e3,     50,    5e-3,     50,          0,   5e-3, 400e-6,      25,        25,        6000,               3000,       "41",      "50V" }, // Slew-limited
        {     160e3,     50,    5e-3,     50,          0,   5e-3, 400e-6,      25,        25,        6000,               3000,       "42",      "50V" }, // Slew-limited
        {       5e3,    100,    5e-3,    100,          1,   5e-3,   2e-3,       2,         8,       20000,              10000,       "43",     "100V" }, // Slew-limited
        {      10e3,    100,    5e-3,    100,          1,   5e-3,   2e-3,       2,         8,       20000,              10000,       "44",     "100V" }, // Slew-limited
        {      20e3,    100,    5e-3,    100,          1,   5e-3,   2e-3,       2,         8,       20000,              10000,       "45",     "100V" }, // Slew-limited
        {      40e3,    100,    5e-3,    100,          1,   5e-3,   2e-3,       2,         8,       20000,              10000,       "46",     "100V" }, // Slew-limited
        {      80e3,    100,    5e-3,    100,          1,   5e-3,   2e-3,       2,         8,       20000,              10000,       "47",     "100V" }, // Slew-limited
        {     160e3,    100,    5e-3,    100,          1,   5e-3,   2e-3,       2,         8,       20000,              10000,       "48",     "100V" }  // Slew-limited
    };
    
    StringS hsRelayName[4] = {
    "U7,U34",
    "U11,U33",
    "U15,U36",
    "U19,U35"};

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
//        const     int adcSamplesPlot = uiAdcPlotSamples;
        const     int scopeSamples   = 1000;

        int pinIdx {0};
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
            // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote)
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            
            // Sharkfin: Close HS, HF, and DMM (Voltmeter) relays to have the Kelvin connection on an open load
            StringS VI100Chs("VI100_Chan");
            sharkfinObj.SharkfinGroupAdd(VI100Chs);
            sharkfinObj.SharkfinGroupSet(VI100Chs);
            sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);

            // Set up the channel according to line 1.1 in the table below (Mode, BW, V Rng, I Rng, Clamp)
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

                if (verbose >= 1)
                    sharkfinObj.SharkfinRelayRead(VI100Chs);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                
                if(tpIndex >= 12 && tpIndex <= 17) {
                    sharkfinObj.SharkfinRelay(VI100Chs, hsRelayName[bankIdx], RLY_OPEN);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    if (verbose >= 1)
                        sharkfinObj.SharkfinRelayRead(VI100Chs);
                }
                else {
                    sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    if (verbose >= 1)
                        sharkfinObj.SharkfinRelayRead(VI100Chs);
                }
                // If the user setup value is not equal to 0, use the value.
                double forceV = (uiForceV == 0)    ? tp[tpIndex].vForce : uiForceV;
                double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;
                double scopeTDiv      = (uiScopeTDiv == 0)      ? tp[tpIndex].tDiv : uiScopeTDiv;
                double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale : uiScopeScale;
                int adcSamplesPlot    = (uiAdcPlotSamples == 1000) ? tp[tpIndex].plotSamples : uiAdcPlotSamples;
                int adcPlotBeforeCrossing = (uiAdcPlotBeforeCrossing == 250) ? tp[tpIndex].plotBeforeCrossing : uiAdcPlotBeforeCrossing;

                // Make tpIdFormat 2 bype for simplify auto data collection
                string tpIdFormat = tp[tpIndex].testItemId;
                if (tpIdFormat.length() == 1)
                    tpIdFormat = "0" + tpIdFormat;
                std::stringstream tpInfo;
                std::stringstream tpInfoFilePath;
                tpInfo << "FV "   << std::setprecision(2) << tp[tpIndex].vForce
                       << " BW "   << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                       << " TP "   << tp[tpIndex].testItemId;
    
                tpInfoFilePath << "FV_"    << std::setprecision(2) << tp[tpIndex].vForce
                               << "_BW_"   << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                               << "_TP_"   << tpIdFormat;

                // Setup the scope capture:
                // Time/division: tdiv-See table below / 20MHz BW limit /
                // Single Shot Trigger: Channel 1 with 25mV trigger level /
                // Time Trigger Position: 27%/Channel 1 Position set to -3 divisions / Trigger type: Edge / Positive Slope / DC coupling
                ChannelSource scopeCh(CHANNEL_SRC_CH1);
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
                    // Probe Gain
                    scpiObj.setProbeGain(scopeCh, scopeProbeGain);
                    if(tp[tpIndex].attenuation == 1)
                        scpiObj.setControlledChannel(scopeCh);
                    scpiObj.setChannelTermination(scopeCh, TERMINATION_MEG);
                    // v/div
                    scpiObj.setChannelScale(scopeCh, scopeScale);
                    // t/div
                    scpiObj.setHorizontalScale(scopeTDiv);
                    // Trigger Postion
                    scpiObj.setHorizontalPosition();
                    // Shift the waveform to move down.
                    scpiObj.setChannelPosition(scopeCh, uiScopeYPos);
                    // Channel coupling DC
                    scpiObj.setChannelCouplingMode(scopeCh, CHANNEL_COUPLING_MODE_DC);
                    // 20MHz BW limit
                    scpiObj.setChannelBandwidth(scopeCh, 20e6);
                }
                // Set F Val according to line 1.1
                VI.SetBandwidth(msrPin, tp[tpIndex].bandwidth);
                // Use single API to trigger scope right before ForceV
                VI.SetMeasureVRange(msrPin, tp[tpIndex].vRange);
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
                    scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                    scpiObj.setTriggerLevel(scopeTrigLevel);
                    Cosmos::MicroSecDelay::wait(scopeCmdDly);
                }
                // Measure ADC sample data
                FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                FloatM   vMeasSim      (0.0);
                if (enableActiveSettleDump){
                    for (Core::SegmentRsrcIter segItr(msriPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE | SETTLE_CTL_CAPTURE_EN);
                    }
                }
                VI.ClearMeasurements(msrPin);

                if (!enableActiveSettleDump) VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, tp[tpIndex].vRange, ADC_SAMPLES, UTL_VOID, 1);

                VI.ForceV(msrPin, forceV, tp[tpIndex].vRange);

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
                if (!enableActiveSettleDump)  VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, vMeasSim);


                int dbgSettle(0);
                int nwps(0);
                reg.setResource(msriPin.GetFilteredTesterBusResource());
                dbgSettle = reg.read(DBG_SETTLE);
                nwps = (reg.read(SETTLE_CTL) & SETTLE_CTL_NWPS) >> SETTLE_CTL_NWPS_OFFSET;
                double fwSettleTime = dbgSettle * 4e-6;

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

                if(dumpData) {
                    std::stringstream csvDataPath;
                    csvDataPath << "/tmp/FV_SettlingTime_ActiveSettle_S" << slot << "C" << chan << "_TP" << tp[tpIndex].testItemId << ".csv";
                    std::cout << "Dumping data to " << csvDataPath.str().c_str() << std::endl;
                    // Mode,Range,SwSettleTime,FwSettleTime,nwps
                    ofstream myFile;
                    myFile.open(csvDataPath.str().c_str());
                    myFile << "FV," << tp[tpIndex].vRange << "," << settleTime << "," << fwSettleTime << "," << nwps << "," << forceV << std::endl;  
                    // Add values
                    for (int idx(0); idx < vMeasSampleAdc[SITE_1].GetSize(1); ++idx)
                        myFile << vMeasSampleAdc[SITE_1][idx] << std::endl;
                    myFile.close();
                }
                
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
                
                // Datalog settle time
                measureIDlogId = tpIndex*10 + 4;
                DlogMsg.str("");
                DlogMsg << "Fw Settle Time " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ fwSettleTime,
                    /* expected */ fwSettleTime,
                    /* loLim    */ fwSettleTime,
                    /* hiLim    */ fwSettleTime,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
               
                // Datalog NWPS
                DlogMsg.str("");
                DlogMsg << "NWPS " << tpInfo.str();
                measureIDlogId = tpIndex*10 + 5;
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
                double diff = fwSettleTime - settleTime;
                measureIDlogId = tpIndex*10 + 6;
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
                //settleMessage << " / FW:" << fwSettleTime << "s SW:" << settleTime << "s";
                if((fwSettleTime < settleTime) && (nwps > 0)) { // fail
                    settleMessage << " FW < SW && nwps > 0 / FW:" << fwSettleTime << "s SW:" << settleTime << "s";
                    DCV::GenericDlog::DLogFailMessage(slot, chan, 998, "Test 1 Fail", settleMessage.str().c_str());
                }
                else { //pass
                    settleMessage << " FW > SW / FW:" << fwSettleTime << "s SW:" << settleTime << "s";
                    DCV::GenericDlog::DLogPassMessage(slot, chan, 998, "Test 1 Pass", settleMessage.str().c_str());
                }

                settleMessage.str("");
                if((fwSettleTime > (settleTime + 0.0001)) && (fwSettleTime > (2 * settleTime))) { // fail
                    settleMessage << " (FW > SW + 100uS) && (FW > 2*SW) / FW:" << fwSettleTime << "s SW:" << settleTime << "s";
                    DCV::GenericDlog::DLogFailMessage(slot, chan, 999, "Test 2 Fail", settleMessage.str().c_str());
                }
                else { //pass
                    settleMessage << " FW:" << fwSettleTime << "s SW:" << settleTime << "s";
                    DCV::GenericDlog::DLogPassMessage(slot, chan, 999, "Test 2 Pass", settleMessage.str().c_str());
                }
                //std::cout << "nwps: " << nwps << std::endl;
    
                
                // Datalog Overshoot Pct
                measureIDlogId = tpIndex*10 + 7;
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
                measureIDlogId = tpIndex*10 + 8;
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
                loLim = forceV - (forceV * mVTolerance);
                hiLim = forceV + (forceV * mVTolerance);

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
                FloatS   riseTimeScope(0.0);
                FloatS   pOverShootScope(0.0);
                if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                    float ch1Scale = 0.0;
                    inputData = scpiObj.readOscilloscopeData(scopeCh, ch1Scale);
                    // Read the rise time value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                    riseTimeScope = scpiObj.queryImmedMeasValue();
                    // Read the overshoot value
                    scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                    pOverShootScope = scpiObj.queryImmedMeasValue();
                }
                // Datalog rise time
                DlogMsg.str("");
                DlogMsg << "Scope Rise Time " << tpInfo.str();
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
                    /* value    */ pOverShootScope,
                    /* expected */ pOverShootScope,
                    /* loLim    */ pOverShootScope,
                    /* hiLim    */ pOverShootScope,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_PERCENT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                // slew rate for rows noted as Slew-limited via the formula: Vprog * 0.8 / rise time (10-90%) (step12c)
                // Slew rate unit is expected to be in V/uS
                double slewRate (0.0);
                slewRate = (tp[tpIndex].vForce * 0.8) / (riseTimeScope * 1e6);
                if (VI100_DcvUtil::isSim()) // if Sim-mode, set slewRate=0, since riseTimeScope=0
                    slewRate = 0.0;
                // Datalog slew rate
                DlogMsg.str("");
                DlogMsg << "Scope Slew rate " << tpInfo.str();
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId + 50,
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

                int crossing(0);
                for (int i = 0; i < ADC_SAMPLES; ++i) {
                  if (vMeasSampleAdc[SITE_1][i] >= (forceV/2)) {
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

                FloatS2D voltagePlotAdc   (6, plotSize);
                FloatS2D voltagePlotScope (4, scopeSamples);

                for (int j(0); j < plotSize-1; ++j)
                    voltagePlotAdc[1][j] = vMeasSampleAdc[SITE_1][j+start];

                // Dump scope read back data to csv file and plot
                for (int index = 0; index < scopeSamples; ++index) {
                    if (VI100_DcvUtil::isSim())
                        inputData[index] = inputData[index] + chan*100;
                    if(tp[tpIndex].attenuation == 0)
                        voltagePlotScope[1][index] = inputData[index];
                    else
                        voltagePlotScope[1][index] = inputData[index] * 10;
                }

                //string taskNameStr ("FV_BWSettlingTime");
                string taskName         ("FV BW Settling Time");
                string taskNameFilePath ("Shark_2_1_FV_BWSettlingTime");
                // Save measure data to CSV
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/" << vi100Serialnum << "_" << taskNameFilePath << "_" << tpInfoFilePath.str() << ".csv";
                std::ofstream csvFile;
                csvFile.open(csvFullPath.str());
                csvFile << "Slot=" << slot << " Chan=" << chan << "," << "Scope data" << "," << "ADC data" << std::endl;

                // For scopeSamples != adcSamplesPlot, add "0" to have the equate sample number
                int dataSize = (scopeSamples > plotSize) ? scopeSamples : plotSize;
                for (int index = 0; index < dataSize; ++index) {

                    if (index < scopeSamples)
                        csvFile << "," << voltagePlotScope[1][index];
                    else
                        csvFile << "," << "";

                    if (index < plotSize)
                        csvFile << "," << voltagePlotAdc[1][index] << std::endl;
                    else
                        csvFile << "," << "" << std::endl;
                }
                csvFile.close();

                // For GNU plot header
                StringS1D scopeHeaders(4); // One figure show one curve only, includes x-axis and curve1
                scopeHeaders[0] = "Sample";
                std::string curveHeader;
                curveHeader = "Rise Time: " + std::to_string(riseTimeScope) + "Sec";
                scopeHeaders[2] = curveHeader.c_str();
                curveHeader = "Slew Rate: " + std::to_string(slewRate) + "V/uS";
                scopeHeaders[3] = curveHeader.c_str();
                curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                scopeHeaders[1] = curveHeader.c_str();
                
                if (plotScopeEnable && uiScopeTrig) {
                    // Title of chart
                    std::stringstream chartTitle;
                    chartTitle << taskName << "_" << tpInfo.str() << "_" << curveHeader << "_ScopeData";
                    // File path
                    std::stringstream plotPath;
                    plotPath << dataPath << "/" 
                             << taskNameFilePath << "_" << tpInfoFilePath.str() << "_Type_ScopeData_" << curveHeader;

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
                        voltagePlotScope[0][i] = i / scaleSize;

                    VI100_DcvUtil::WriteSVArray(voltagePlotScope, scopeHeaders, plotPath.str(), "\t");

                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotScope, plotPath.str(), 0 /*lines*/, scopeHeaders);
                    std::ostringstream buff;

                    double yMax = forceV + forceV * 0.1;
                    if(tpIndex >= 12 && tpIndex <= 17)
                        yMax = forceV * 4;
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
                        (0 - forceV * 0.1),                  // y1Min
                        yMax,               // y1Max
                        "",                       // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        false,                     // autoscaleY1
                        false,                    // autoscaleY2
                        false                     // logY2
                        );
                } // if (plotScopeEanble)

                StringS1D adcHeaders(6); // One figure show one curve only, includes x-axis and curve1
                adcHeaders[0] = "Sample";
                curveHeader = "Rise Time: " + std::to_string(riseTimeAdc) + "Sec";
                adcHeaders[2] = curveHeader.c_str();
                curveHeader = "Slew Rate: " + std::to_string(slewRateAdc) + "V/uS";
                adcHeaders[3] = curveHeader.c_str();
                curveHeader = "Settle Time: " + std::to_string(settleTime) + "Sec";
                adcHeaders[4] = curveHeader.c_str();
                curveHeader = "Overshoot: " + std::to_string(overshootPct) + "%";
                adcHeaders[5] = curveHeader.c_str();
                curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                adcHeaders[1] = curveHeader.c_str();
                if (plotAdcEnable) {
                    // Title of chart
                    std::stringstream chartTitle;
                    chartTitle << taskName << "_" << tpInfo.str() << "_ADCData_" << curveHeader;
                    // File path
                    std::stringstream plotPath;
                    plotPath << dataPath << "/"
                             << taskNameFilePath << "_" << tpInfoFilePath.str() << "_Type_ADCData_" << curveHeader;

                    // plot x-axis value =====
                    double scaleSize {0};
                    const int ADC_SAMPLE_RATE = 2e+6;;

                    // Scale x-axis with the fixed time unit (us)
                    // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                    scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                    for (int i=0; i < plotSize; ++i)
                        voltagePlotAdc[0][i] = i / scaleSize;

                    VI100_DcvUtil::WriteSVArray(voltagePlotAdc, adcHeaders, plotPath.str(), "\t");

                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc, plotPath.str(), 0 /*lines*/, adcHeaders);
                    std::ostringstream buff;

                    double yMax = forceV + forceV * 0.1;
                    if(tpIndex >= 12 && tpIndex <= 17)
                        yMax = forceV * 2;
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
                        (0 - forceV * 0.1),                  // y1Min
                        yMax,               // y1Max
                        "",                       // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        false,                     // autoscaleY1
                        false,                    // autoscaleY2
                        false                     // logY2
                        );
                } // if (plotAdcEanble)
                // Program F Val back to 0 V / Gate:off LoZ (step10)
                VI.ForceV(msrPin, 0, tp[tpIndex].vRange);
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                sharkfinObj.SharkfinSPI2("0,0");
            } // testPoint loop

            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);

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
        } // utl_IPinMLIter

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

void VI100_ForceVoltageBandwidthandSettlingTime::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
