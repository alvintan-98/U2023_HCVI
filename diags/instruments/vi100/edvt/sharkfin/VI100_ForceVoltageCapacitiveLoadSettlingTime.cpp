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
// Module: VI100_ForceVoltageCapacitiveSettlingTime.cpp
//
// Purpose:
//
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceVoltageCapacitiveLoadSettlingTime.h"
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
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "DcvMeter.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include <string.h>
#include <ctime>
#include "fstream"
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
using namespace LTXC::PHX_VI100::SEG1::VIC;

void DumpCaptureI(const FloatS1D &dataS1D, const char* fileName)
{
  ofstream myFile;
  myFile.open(fileName);

  std::cout << "Dumping data to " << fileName << std::endl;

  // Add values
  for (int idx(0); idx < dataS1D.GetSize(1); ++idx)
    myFile << std::hex << round(dataS1D[idx]/1.92622692e-9) << std::dec << std::endl;
  myFile.close();
}

//=============================================================================
//For testing all channels individually, set force mode to FV, with all parameters (BW, V Rng, I Rng, F Val) being altered to fit the test.
//Loads will be kept open on the Programmable Load Board.
//
//1.  Use the SMC+ in engineering mode
//2.  Program the setup with standard APIs for both the VI100 channel 1 and the Programmable Load Board
//  a.  VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote).
//  b.  Programmable Load Board: Close HS, HF, and DMM (Voltmeter) relays to have the Kelvin connection on an capacitive load (see table below, as articulated in the following instructions)
//3.  Setup the scope capture 
//  a.  Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling)
//  b.  Time/division: tdiv-See table below/20MHz BW limit 
//  c.  Trigger input Channel 1 with 25mV trigger level/ Time Trigger Position: 25%
//  d.  Channel 1 Position set to -2 divisions, Voltage/division: vdiv See table below
//4.  Set up the channel (Mode, BW, V Rng, I Rng, Clamp, Cap Load)
//5.  Wait 10us
//6.  Set F Val
//7.  Gate:on
//8.  Initiate scope capture 
//9.  Wait TWait (Could be FW based settle)
//10. Program F Val back to 0 V / Gate:off LoZ
//11. Wait TWait (Could be FW based settle)
//12. Save the scope waveform, datalog the following scope measurements:
//  a.  rise time (10-90%), percent overshoot, percent undershoot
//  b.  settling time to 0.1%
//  c.  slew rate for rows noted as Slew-limited via the formula: Vprog * 0.8 / rise time (10-90%). Slew rate unit is expected to be in V/uS
//13. 3s Wait to permit scope to transfer all data
//14. Repeat steps 4-13 for all testpoint
//15. Repeat steps 4-13 for all rows in below for each of the following current ranges:
//  a.  5uA, 50uA, 500uA, 5mA, 50mA, 500mA
//16. Repeat steps 4-13 for all rows in below with ammeter compensation on for the following current ranges
//  a.  500nA, 5uA, 50uA, 500uA, 5mA, 50mA, 500mA
//17. (note, not repeating this test for all channels)
//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_ForceVoltageCapacitiveLoadSettlingTime::Execute(const utl_IPinML& iPins)
{
    // vForceStruct ===
    // iRng is the set up parameter, since the test routine will run all iRng
    struct vForceStruct 
    {
        LOAD_TYPE cLoad;
        double bandwidth;
        double vRange;
        double vForce;
        double iClamp;
        double chScale;   // Scope Voltage Scale
        double trigLevel; // Scope Trigger Level
        string testItemId;
        string vForceStr;
        string cLoadStr;
        int    adcPlotSamples500nA;
        int    adcPlotSamples5mA;
        int    adcPlotSamples50mA;
        int    adcPlotStart;
        double delay;
        int scopeSamples;

        // Constructor
        vForceStruct(
                LOAD_TYPE cLoad,
                double bandwidth,
                double vRange,
                double vForce,
                double iClamp,
                double chScale,
                double trigLevel,
                string testItemId,
                string vForceStr,
                string cLoadStr,
                int    adcPlotSamples500nA,
                int    adcPlotSamples5mA,
                int    adcPlotSamples50mA,
                int    adcPlotStart,
                double delay,
                int    scopeSamples) :
            cLoad(cLoad),
            bandwidth(bandwidth),
            vRange(vRange),
            vForce(vForce),
            iClamp(iClamp),
            chScale(chScale),
            trigLevel(trigLevel),
            testItemId(testItemId),
            vForceStr(vForceStr),
            cLoadStr(cLoadStr),
            adcPlotSamples500nA(adcPlotSamples500nA),
            adcPlotSamples5mA(adcPlotSamples5mA),
            adcPlotSamples50mA(adcPlotSamples50mA),
            adcPlotStart(adcPlotStart),
            delay(delay),
            scopeSamples(scopeSamples)  {}
    };

    bool testPassed = true;
    int  measAvgSamples(2048);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose         (0);
    bool fwDebug(true);
    bool plotScopeEnable (true);
    bool plotAdcEnable   (false);
    bool plotNoPersist   (true); // Close the figure right after the display
    bool skipAmmeterComp (false);
    int  selectedTpIdx (0);   // Default(0) to run all testpoint.
    double  selectedIRng  (0.0); // Default(0) to run all iRng.
    double  selectedCLoad (0.0); // Default(0) to run all cLoad.
    double  selectBandwidth(0.0);
    auto    dataPath ("/tmp");

    double uiForceV (0.0);
    double uiVRange (0.0);
    double uiIClamp (0.0);
    int    uiAdcPlotSamples (0);
    int    uiAdcPlotStart   (0);
    double uiScopeTrigLevel (0.0);
    int    uiScopeYPos      (-2);
    double uiScopeTDiv      (0.0);
    double uiScopeScale     (0.0);
    bool   uiScopeTrig = true;
    double scopeProbeGain   (0.0);
    bool   dumpData(false);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("MeasAvgSamples",  measAvgSamples);
    DiagSupportLib::GetCharParameter("Verbose",         verbose);
    DiagSupportLib::GetCharParameter("PlotScopeEnable", plotScopeEnable);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("SkipAmmeterComp", skipAmmeterComp);
    DiagSupportLib::GetCharParameter("TestPointIdx",    selectedTpIdx);
    DiagSupportLib::GetCharParameter("RunIRngVal",      selectedIRng);
    DiagSupportLib::GetCharParameter("CLoadVal",        selectedCLoad);
    DiagSupportLib::GetCharParameter("Bandwidth",       selectBandwidth);
    DiagSupportLib::GetCharParameter("SaveDataPath",    dataPath);
    DiagSupportLib::GetCharParameter("ForceVal",        uiForceV);
    DiagSupportLib::GetCharParameter("VRange",          uiVRange);
    DiagSupportLib::GetCharParameter("IClamp",          uiIClamp);
    DiagSupportLib::GetCharParameter("AdcPlotSamples",  uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",    uiAdcPlotStart);
    DiagSupportLib::GetCharParameter("ScopeTriggerLevel", uiScopeTrigLevel);
    DiagSupportLib::GetCharParameter("ScopeYPosition",    uiScopeYPos);
    DiagSupportLib::GetCharParameter("ScopeTdiv",         uiScopeTDiv);
    DiagSupportLib::GetCharParameter("ScopeScale",        uiScopeScale);
    DiagSupportLib::GetCharParameter("ScopeTrig",         uiScopeTrig);
    DiagSupportLib::GetCharParameter("ScopeProbeGain",    scopeProbeGain);
    DiagSupportLib::GetCharParameter("EnableActiveSettleDump",fwDebug);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);

    double mVTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mVTolerance, 0.0, 0.0, 0.0);

    std::vector<vForceStruct> tp = 
    {
        // cLoad bandwidth vRange vForce  iClamp chSacle trigLevel testItemId vForceStr cLoadStr size500nA size5mA size50mA adcPlotStart   delay   scopeSamples
        // ----- --------- ------ ------ ------- ------- --------- ---------- --------- --------   ------- ------- -------- ------------ --------  -----------
        // Use R1 as NoLoad
        {    R1,      5e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "1",  "250mV","NoLoad",    14000,   1000,    1000,       10000,  500e-9,        1000, },
        {   C1N,      5e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "1",  "250mV",   "1nF",    14000,   1000,    1000,       10000,  500e-9,        1000, },
        {  C10N,      5e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "1",  "250mV",  "10nF",    50000,   1000,    1000,       10000,  500e-9,        1000, },
        { C100N,      5e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "1",  "250mV", "100nF",   240000,   1000,    1000,       12000,  500e-9,        1000, },
        {   C1U,      5e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "1",  "250mV",   "1uF",   240000,   4000,    1000,       12000,    5e-6,        2000, },

        {    R1,      5e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "2",   "2p5V","NoLoad",    20000,   1000,    1000,       10000,    1e-6,        1000, },
        {   C1N,      5e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "2",   "2p5V",   "1nF",    20000,   1000,    1000,       10000,    1e-6,        1000, },
        {  C10N,      5e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "2",   "2p5V",  "10nF",    50000,   1000,    1000,       10000,    5e-6,        1000, },
        { C100N,      5e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "2",   "2p5V", "100nF",   240000,   1000,    1000,       12000,    5e-6,        1000, },
        {   C1U,      5e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "2",   "2p5V",   "1uF",   240000,   4000,    1000,       12000,   40e-6,        2000, },

        {    R1,     10e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "3",  "250mV","NoLoad",    14000,   1000,    1000,       10000,  500e-9,        1000, },
        {   C1N,     10e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "3",  "250mV",   "1nF",    14000,   1000,    1000,       10000,  500e-9,        1000, },
        {  C10N,     10e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "3",  "250mV",  "10nF",    50000,   1000,    1000,       10000,  500e-9,        1000, },
        { C100N,     10e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "3",  "250mV", "100nF",   240000,   1000,    1000,       12000,  500e-9,        1000, },
        {   C1U,     10e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "3",  "250mV",   "1uF",   240000,   4000,    1000,       12000,    5e-6,        2000, },

        {    R1,     10e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "4",   "2p5V","NoLoad",    20000,   1000,    1000,       10000,    1e-6,        1000, },
        {   C1N,     10e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "4",   "2p5V",   "1nF",    20000,   1000,    1000,       10000,    1e-6,        1000, },
        {  C10N,     10e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "4",   "2p5V",  "10nF",    50000,   1000,    1000,       10000,    5e-6,        1000, },
        { C100N,     10e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "4",   "2p5V", "100nF",   240000,   1000,    1000,       12000,    5e-6,        1000, },
        {   C1U,     10e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "4",   "2p5V",   "1uF",   240000,   4000,    1000,       12000,   40e-6,        1000, },

        {    R1,     20e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "5",  "250mV","NoLoad",    10000,   1000,     250,       10000,  500e-9,        1000, },
        {   C1N,     20e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "5",  "250mV",   "1nF",    10000,   1000,     250,       10000,  500e-9,        1000, },
        {  C10N,     20e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "5",  "250mV",  "10nF",    30000,   1000,     250,       10000,  500e-9,        1000, },
        { C100N,     20e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "5",  "250mV", "100nF",   240000,   1000,     250,       12000,  500e-9,        1000, },
        {   C1U,     20e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "5",  "250mV",   "1uF",   240000,   4000,    1000,       12000,    5e-6,        2000, },

        {    R1,     20e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "6",   "2p5V","NoLoad",    10000,   1000,     250,       10000,    5e-6,        1000, },
        {   C1N,     20e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "6",   "2p5V",   "1nF",    10000,   1000,     250,       10000,    5e-6,        1000, },
        {  C10N,     20e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "6",   "2p5V",  "10nF",    30000,   1000,     250,       10000,    5e-6,        1000, },
        { C100N,     20e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "6",   "2p5V", "100nF",   240000,   1000,     250,       12000,    5e-6,        1000, },
        {   C1U,     20e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "6",   "2p5V",   "1uF",   240000,   4000,    1000,       12000,   40e-6,        1000, },

        {    R1,     40e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "7",  "250mV","NoLoad",    10000,   1000,     250,       10000,  500e-9,        1000, },
        {   C1N,     40e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "7",  "250mV",   "1nF",    10000,   1000,     250,       10000,  500e-9,        1000, },
        {  C10N,     40e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "7",  "250mV",  "10nF",    30000,   1000,     250,       10000,  500e-9,        1000, },
        { C100N,     40e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "7",  "250mV", "100nF",   240000,   1000,     250,       12000,  500e-9,        1000, },
        {   C1U,     40e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "7",  "250mV",   "1uF",   240000,   4000,    1000,       12000,    5e-6,        2000, },

        {    R1,     40e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "8",   "2p5V","NoLoad",    10000,   1000,     250,       10000,    5e-6,        1000, },
        {   C1N,     40e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "8",   "2p5V",   "1nF",    10000,   1000,     250,       10000,    5e-6,        1000, },
        {  C10N,     40e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "8",   "2p5V",  "10nF",    30000,   1000,     250,       10000,    5e-6,        1000, },
        { C100N,     40e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "8",   "2p5V", "100nF",   240000,   1000,     250,       12000,    5e-6,        1000, },
        {   C1U,     40e3,   2.5,   2.5, 500e-9,    0.5,     1.25,       "8",   "2p5V",   "1uF",   240000,   4000,    1000,       12000,   40e-6,        1000, },

        {    R1,     80e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "9",  "250mV","NoLoad",    10000,   1000,     250,       10000,  500e-9,        1000, },
        {   C1N,     80e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "9",  "250mV",   "1nF",    10000,   1000,     250,       10000,  500e-9,        1000, },
        {  C10N,     80e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "9",  "250mV",  "10nF",    30000,   1000,     250,       10000,  500e-9,        1000, },
        { C100N,     80e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "9",  "250mV", "100nF",   240000,   1000,     250,       12000,  500e-9,        1000, },
        {   C1U,     80e3,   2.5,  0.25, 500e-9,    0.1,    0.125,       "9",  "250mV",   "1uF",   240000,   4000,    1000,       12000,    5e-6,        2000, },

        {    R1,     80e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "10",   "2p5V","NoLoad",    10000,   1000,     250,       10000,    5e-6,        1000, },
        {   C1N,     80e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "10",   "2p5V",   "1nF",    10000,   1000,     250,       10000,    5e-6,        1000, },
        {  C10N,     80e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "10",   "2p5V",  "10nF",    30000,   1000,     250,       10000,    5e-6,        1000, },
        { C100N,     80e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "10",   "2p5V", "100nF",   240000,   1000,     250,       12000,    5e-6,        1000, },
        {   C1U,     80e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "10",   "2p5V",   "1uF",   240000,   4000,    1000,       12000,   40e-6,        1000, },

        {    R1,    160e3,   2.5,  0.25, 500e-9,    0.1,    0.125,      "11",  "250mV","NoLoad",     5000,     50,     100,       10000,  500e-9,        1000, },
        {   C1N,    160e3,   2.5,  0.25, 500e-9,    0.1,    0.125,      "11",  "250mV",   "1nF",     5000,     50,     100,       10000,  500e-9,        1000, },
        {  C10N,    160e3,   2.5,  0.25, 500e-9,    0.1,    0.125,      "11",  "250mV",  "10nF",    30000,     50,     100,       10000,  500e-9,        1000, },
        { C100N,    160e3,   2.5,  0.25, 500e-9,    0.1,    0.125,      "11",  "250mV", "100nF",   240000,    500,    2000,       12000,  500e-9,        1000, },
        {   C1U,    160e3,   2.5,  0.25, 500e-9,    0.1,    0.125,      "11",  "250mV",   "1uF",   240000,   4000,     200,       12000,    5e-6,        2000, },
        
        {    R1,    160e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "12",   "2p5V","NoLoad",     5000,     50,     100,       10000,    5e-6,        1000, },
        {   C1N,    160e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "12",   "2p5V",   "1nF",     5000,     50,     100,       10000,    5e-6,        1000, },
        {  C10N,    160e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "12",   "2p5V",  "10nF",    30000,     50,     100,       10000,    5e-6,        1000, },
        { C100N,    160e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "12",   "2p5V", "100nF",   240000,    500,     200,       12000,    5e-6,        1000, },
        {   C1U,    160e3,   2.5,   2.5, 500e-9,    0.5,     1.25,      "12",   "2p5V",   "1uF",   240000,   4000,     200,       12000,   40e-6,        1000, }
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

        // Note, not repeating this test for all channels (step17)
        bool skipEnable {false};
        for (utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr) {
            if (skipEnable == true)
                continue;

            const PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            const Core::Resource rsrc(msriPin.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());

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
            // Program the setup with standard APIs for both the VI100 channel 1 and the Programmable Load Board (step2)
            // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote). (step2a)
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            
            // Repeat steps 4-13 for all rows in below with ammeter compensation on for all current ranges (step17)
            for (int rptCnt = 0; rptCnt < 2; ++rptCnt) {
                string ammeterCompStr {""};
                if (rptCnt == 0) {
                    VI.SetAmmeterCompensation(msrPin, false);
                    ammeterCompStr = "Off";
                }
                else if (rptCnt == 1) {
                    VI.SetAmmeterCompensation(msrPin, true);
                    ammeterCompStr = "On";
                    if (skipAmmeterComp == true)
                        continue;
                }

                // Repeat steps 4-13 for all rows in below for each of the following current ranges (step15)
                for (int iRngIdx = 0; iRngIdx < PHX_VI100::MAX_FI_RANGES; ++iRngIdx) {
                    // Run the selected iRng.
                    if ((selectedIRng != 0) && (selectedIRng != VI100_DcvUtil::MIRanges[iRngIdx]))
                        continue;

                    double iRng(VI100_DcvUtil::MIRanges[iRngIdx]);

                    // Repeat steps 4-13 for all testpoint (step14)
                    const int tpSize = tp.size();
                    for (int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                        // User selected test item index
                        // runTpIdx: For the selectedTpIdx, run the 4 type cLoad test item
                        int runTpIdx1(-1), runTpIdx2(-1), runTpIdx3(-1), runTpIdx4(-1), runTpIdx5(-1);
                        // Run the selected test item with specifid cLoad type
                        // Since test routine does not include cLoad "NoLoad". Use "runTpIdx1" for cLoad "1nF" & "NoLoad"
                        if ((selectedTpIdx != 0) && (selectedCLoad == -1.0)) {
                            runTpIdx1 = (selectedTpIdx - 1) * 5 + 0;
                            runTpIdx2 = (selectedTpIdx - 1) * 5 + 1;
                            runTpIdx3 = (selectedTpIdx - 1) * 5 + 2;
                            runTpIdx4 = (selectedTpIdx - 1) * 5 + 3;
                            runTpIdx5 = (selectedTpIdx - 1) * 5 + 4;
                        }
                        // Run the selected test item with the specified cLoad type
                        else if ((selectedTpIdx != 0) && (selectedCLoad != -1.0)) {
                            runTpIdx1 = (selectedCLoad == 0.0)   ? ((selectedTpIdx - 1) * 5 + 0) : -1;
                            runTpIdx2 = (selectedCLoad == 1e-9)  ? ((selectedTpIdx - 1) * 5 + 1) : -1;
                            runTpIdx3 = (selectedCLoad == 10e-9) ? ((selectedTpIdx - 1) * 5 + 2) : -1;
                            runTpIdx4 = (selectedCLoad == 100e-9)? ((selectedTpIdx - 1) * 5 + 3) : -1;
                            runTpIdx5 = (selectedCLoad == 1e-6)  ? ((selectedTpIdx - 1) * 5 + 4) : -1;
                        }
                        //  Run all test item with the specified cLoad type
                        else if ((selectedTpIdx == 0) && (selectedCLoad != -1.0)) {
                            runTpIdx1 = (selectedCLoad == 0.0)   ? ((tpIndex / 5) * 5 + 0) : -1;
                            runTpIdx2 = (selectedCLoad == 1e-9)  ? ((tpIndex / 5) * 5 + 1) : -1;
                            runTpIdx3 = (selectedCLoad == 10e-9) ? ((tpIndex / 5) * 5 + 2) : -1;
                            runTpIdx4 = (selectedCLoad == 100e-9)? ((tpIndex / 5) * 5 + 3) : -1;
                            runTpIdx5 = (selectedCLoad == 1e-6)  ? ((tpIndex / 5) * 5 + 4) : -1;
                        }
                        bool runFlag (true);
                        if (selectedTpIdx != 0 || selectedCLoad != -1.0) {
                            if ((tpIndex == runTpIdx1) || (tpIndex == runTpIdx2) || (tpIndex == runTpIdx3) || (tpIndex == runTpIdx4) || (tpIndex == runTpIdx5))
                                runFlag = true;
                            else
                                runFlag = false;
                        }
                        if (runFlag == false)
                            continue;

                        if((selectBandwidth != 0) && (selectBandwidth != tp[tpIndex].bandwidth))
                            continue;

                        // If the user setup value is not equal to 0, use the value.
                        double vRng   = (uiVRange == 0)    ? tp[tpIndex].vRange    : uiVRange;
                        double forceV = (uiForceV == 0)    ? tp[tpIndex].vForce    : uiForceV;
                        double iClamp = (uiIClamp == 0)    ? iRng    : uiIClamp;

                        int    adcPlotStart   = (uiAdcPlotStart == -1)  ? tp[tpIndex].adcPlotStart : uiAdcPlotStart;
                        double scopeScale     = (uiScopeScale == 0)     ? tp[tpIndex].chScale   : uiScopeScale;
                        double scopeTrigLevel = (uiScopeTrigLevel == 0) ? tp[tpIndex].trigLevel : uiScopeTrigLevel;

                        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.setChannelSource(CHANNEL_SRC_CH1);
                            scpiObj.setRecordLength(tp[tpIndex].scopeSamples);
                            FloatS recordLength = scpiObj.queryRecordLength();
                            if (verbose >= 1)
                                std::cout << "recordLength= " << (float) recordLength << std::endl;
                        }
                        
                        int iRngAdcPlotSamples (0);
                        if (iRng == VI100_DcvUtil::r500nA)
                            iRngAdcPlotSamples = tp[tpIndex].adcPlotSamples500nA;
                        else  if (iRng == VI100_DcvUtil::r5uA)
                            iRngAdcPlotSamples = tp[tpIndex].adcPlotSamples500nA / 2;
                        else  if (iRng == VI100_DcvUtil::r50uA)
                            iRngAdcPlotSamples = 8000;//tp[tpIndex].adcPlotSamples5mA;
                        else if (iRng == VI100_DcvUtil::r5mA)
                            iRngAdcPlotSamples = tp[tpIndex].adcPlotSamples5mA;
                        else if (iRng == VI100_DcvUtil::r50mA)
                            iRngAdcPlotSamples = tp[tpIndex].adcPlotSamples50mA;
                        else if (iRng == VI100_DcvUtil::r500mA)
                            iRngAdcPlotSamples = tp[tpIndex].adcPlotSamples50mA;
                        else
                            iRngAdcPlotSamples = tp[tpIndex].adcPlotSamples5mA;
                        const int adcPlotSamples = (uiAdcPlotSamples == 0) ? iRngAdcPlotSamples : uiAdcPlotSamples;
                        double    tDivCalc (0.0);
                        constexpr int ADC_SAMPLE_RATE (2e+6);
                        constexpr int SCOPE_X_DIV_SIZE(10);
                        tDivCalc = static_cast <double> ((double)adcPlotSamples/(ADC_SAMPLE_RATE*SCOPE_X_DIV_SIZE)*(tp[tpIndex].delay/500e-9));
                        //if (tDivCalc > 50e-3) // TODO: When Scope tDiv > 50e-3, fail to read back?
                        //    tDivCalc = 50e-3;
                        double scopeTDiv = (uiScopeTDiv == 0) ? tDivCalc : uiScopeTDiv;
                        // Test point info
                        std::stringstream tpInfo;
                        std::stringstream tpInfoFilePath;
                        //string cLoadFormat = (selectedCLoad == 0.0) ? "NoLoad":tp[tpIndex].cLoadStr;
                        string cLoadFormat = tp[tpIndex].cLoadStr;
                        tpInfo << "AmmeterComp " << ammeterCompStr
                               << " IRng "       << std::setprecision(2) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRngIdx])
                               << " Cap "        << cLoadFormat
                               << " BW "         << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                               << " FV "         << std::setprecision(2) << Cosmos::VoltageValue(tp[tpIndex].vForce)
                               << " TP "         << tp[tpIndex].testItemId;
                        // Make element size  of iRngFormatArr 5 bype for simplify auto data collection
                        string iRngFormatArr[PHX_VI100::MAX_FI_RANGES]
                            = {"500nA", "005uA", "050uA", "500uA", "005mA", "050mA", "500mA"};
                        // Make tpIdFormat 2 bype for simplify auto data collection
                        string tpIdFormat = tp[tpIndex].testItemId;
                        if (tpIdFormat.length() == 1)
                            tpIdFormat = "0" + tpIdFormat;
                        // Make cLoadFormat 6 bype for simplify auto data collection
                        while(cLoadFormat.length() < 6)
                            cLoadFormat = "0" + cLoadFormat;
                        tpInfoFilePath << "AmmeterComp_" << ammeterCompStr
                                       << "_IRng_"       << iRngFormatArr[iRngIdx]
                                       << "_Cap_"        << cLoadFormat
                                       << "_BW_"         << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                                       << "_FV_"         << tp[tpIndex].vForceStr
                                       << "_TP_"         << tpIdFormat;

                        // If the setup is changed by user, add the user setup.
                        std::stringstream tpUserSetup;
                        if ((uiVRange != 0) ||(uiForceV != 0) || (uiIClamp != 0)) {
                            tpUserSetup << "_UserSetup"
                                        << "_FV_"     << std::setprecision(2) << forceV
                                        << "_VRange_" << std::setprecision(2) << vRng
                                        << "_IClamp_" << std::setprecision(1) << Cosmos::AmperageValue(iClamp);
                            tpInfo << tpUserSetup.str();
                            tpInfoFilePath << tpUserSetup.str();
                        }

                        // Setup the scope capture (step2)
                        // Time/division: tdiv-See table below/20MHz BW limit (step2b)
                        // Channel 1 Position set to -2 divisions, Voltage/division: vdiv (step2d)
                        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            // Probe Gain
                            scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                            // v/div
                            scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeScale);
                            // t/div
                            scpiObj.setHorizontalScale(scopeTDiv);
                            // Trigger Postion
                            scpiObj.setHorizontalPosition(25);
                            // Shift the waveform to move down.
                            scpiObj.setChannelPosition(CHANNEL_SRC_CH1, uiScopeYPos);
                            // Channel coupling DC
                            scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_DC);
                            // Channel bandwidth: 20MHz
                            scpiObj.setChannelBandwidth(CHANNEL_SRC_CH1, 20e6);
                        }
                        // Make sure IClamp always small than MI Range
                        VI.SetClampsI(msrPin, 500e-9, -500e-9);
                        // Set up the channel (Mode, BW, V Rng, I Rng, Clamp, Cap Load) (step4)
                        VI.SetBandwidth(msrPin, tp[tpIndex].bandwidth);
                        // Set iclamp before iRng to overwrite default value
                        // Use single API to trigger scope right before ForceV
                        VI.SetMeasureVRange(msrPin, vRng);
                        VI.SetMeasureIRange(msrPin, iRng);
                        VI.SetClampsI(msrPin, iClamp, -iClamp);

                        // On/Off Sharkfin relay with one group name
                        StringS VI100Chs("VI100_Chan");
                        // Programmable Load Board: Close HS, HF, and DMM (Voltmeter) relays to have the Kelvin connection on an capacitive load
                        sharkfinObj.SharkfinGroupAdd(VI100Chs);
                        sharkfinObj.SharkfinGroupSet(VI100Chs);
                        sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);

                        // One sharkfin load bank w/ 8 channels
                        int bankIdx = (chan - 1) / 8;
                        if (selectedCLoad != 0.0 && tp[tpIndex].cLoadStr != "NoLoad")
                            sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                        
                        // Sharkfin: Close appropriate resistor relays
                        if (selectedCLoad != 0.0 && tp[tpIndex].cLoadStr != "NoLoad")
                            sharkfinObj.SharkfinLoad(tp[tpIndex].cLoad, bankIdx, RLY_CLOSE);
                        else
                            std::cout << "NoLoad and selectedCLoad == 0" << std::endl;

                        if (verbose >= 1)
                            sharkfinObj.SharkfinRelayRead(VI100Chs);
                        //if (selectedCLoad != 0.0)
                            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

                        // Trigger type: Single Shot Trigger, Edge/Positive Slope/DC coupling) (step2a)
                        // Trigger input Channel 1 with 25mV trigger level/ Time Trigger Position: 25% (step2c)
                        if(!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            scpiObj.Clear(); // Clear measurement data
                            // Wait time: Delay for trigger the signal instead of the noise spike.
                            Cosmos::MicroSecDelay::wait(triggerStableDly);
                            // Scope trigger mode setup
                            scpiObj.setTriggerMode(TRIGGER_MODE_NORMAL);
                            scpiObj.setTriggerEdgeSource(CHANNEL_SRC_CH1);
                            scpiObj.setTriggerType(TRIGGER_TYPE_EDGE);
                            scpiObj.setTriggerEdgeSlope(TRIGGER_EDGE_SLOPE_RISE);
                            scpiObj.setTriggerLevel(scopeTrigLevel);
                            Cosmos::MicroSecDelay::wait(scopeCmdDly);
                        }

                        // Measure ADC sample data. Set ADC samples largest number
                        constexpr int ADC_SAMPLES (262144);
                        FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                        FloatM   vMeasSim      (0.0);
                        double timeout = max(ADC_SAMPLES * tp[tpIndex].delay * 1.25, 600e-3);
                        VI.SetTimeout(timeout);
                        VI.ClearMeasurements(msrPin);

                        FloatM2D measureVIData(1, 2 * ADC_SAMPLES, 0.0);                    
                        FloatM2D measureIData(1,ADC_SAMPLES, 0.0);
                        FloatM2D measureVData(1,ADC_SAMPLES, 0.0);
                        FloatM2D simData(1,ADC_SAMPLES, 0.0);
                        if(fwDebug) {
                            for (Core::SegmentRsrcIter segItr(msriPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                                reg.setResource(*segItr);
                                reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE | SETTLE_CTL_CAPTURE_EN);
                            }
                        }
                        else {
                            VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, vRng, ADC_SAMPLES, tp[tpIndex].delay, 1);
                        }

                        // Set F Val (step6)
                        VI.ForceV(msrPin, forceV, vRng);
                        // Add breadpoint for HW debug
                        if (verbose >= 1)
                            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before GateOn", "Before GateOn");
                        // Gate:on (step7)
                        VI.Gate(msrPin, VI_GATE_ON);
                        VI.Wait(msrPin);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                        if(fwDebug) {
                            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "AfterActiveSettleDump", "AfterCapture");
                            for (Core::SegmentRsrcIter segItr(msriPin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                                reg.setResource(*segItr);
                                reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE);
                            }
                        }
                        else {
                            VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, vMeasSim);
                        }
#if 1
                        double riseTimeAdc(0);
                        double startV(forceV);
                        double stopV(0);
                        double overshootPct(0);
                        double settleTime(0);
                        double slewRateAdc(0);
                        double settlePct(1e-3);
                        int secondOrder(0);
                        VI100_DcvUtil::ProcessData(vMeasSampleAdc, riseTimeAdc, startV, stopV, slewRateAdc, overshootPct, 
                                    settleTime, settlePct, secondOrder, tp[tpIndex].delay, verbose);
                        
                        // Datalog rise time
                        std::stringstream DlogMsg;
                        DlogMsg << "Adc Rise Time " << tpInfo.str();
                        int measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 3;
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
                        measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 4;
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
                        measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 5;
                        DlogMsg.str("");
                        DlogMsg << "Adc Settle Time " << tpInfo.str();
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
                        measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 6;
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
                        measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 7;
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
#endif 
#if 1 // FW Active Settle
                        //const Core::Resource rsrc(msriPin.GetFilteredTesterBusResource());
                        //Core::Register &reg(hwc.getRegister());                    
                        double fwSettleTime(0.0);
                        int nwps(0);
                        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                            reg.setResource(*rItr);                      
                            int channel = (rItr.getInstrRelativeId() / LTXC::PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;
                            unsigned fwSettle = reg.read(DBG_SETTLE);
                            nwps = (reg.read(SETTLE_CTL) & SETTLE_CTL_NWPS) >> SETTLE_CTL_NWPS_OFFSET;
                            fwSettleTime = fwSettle * 4e-6;
                            //std::cout << "Chan: " << channel << " FW Settle: " << fwSettleTime << " secs\n";
                            // Datalog fw settle time
                            measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 8;
                            DlogMsg.str("");
                            DlogMsg << "FW Settle Time " << tpInfo.str();
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureIDlogId,
                                /* slot     */ slot,
                                /* chan     */ channel,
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
                            measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 9;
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
                            measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 10;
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
                        }
#endif

                        if(dumpData) {
                            std::stringstream csvFileName;
                            csvFileName << "AmmeterComp_" << ammeterCompStr
                                        << "_IRng_"       << iRngFormatArr[iRngIdx]
                                        << "_Cap_"        << cLoadFormat
                                        << "_BW_"         << std::setprecision(1) << Cosmos::FrequencyValue(tp[tpIndex].bandwidth)
                                        << "_FV_"         << tp[tpIndex].vForceStr
                                        << "_S"           << slot
                                        << "C"            << chan
                                        << "_TP"         << tpIdFormat;
                            std::stringstream csvDataPath;
                            csvDataPath << "/tmp/FV_Cap_SettlingTime_ActiveSettle_" << csvFileName.str() << ".csv";
                            std::cout << "Dumping data to " << csvDataPath.str().c_str() << std::endl;
                            // Mode,Range,SwSettleTime,FwSettleTime,nwps
                            ofstream myFile;
                            myFile.open(csvDataPath.str().c_str());
                            myFile << "FV," << tp[tpIndex].vRange << "," << settleTime << "," << fwSettleTime << "," << nwps << "," << forceV << "," << tp[tpIndex].delay << std::endl;  
                            // Add values
                            for (int idx(0); idx < vMeasSampleAdc[SITE_1].GetSize(1); ++idx)
                                myFile << vMeasSampleAdc[SITE_1][idx] << std::endl;
                            myFile.close();
                        }


                        std::stringstream settleMessage;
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
                        
                        // Add breadpoint for HW debug
                        if (verbose >= 1)
                            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "After GateOn & ReadMeasure", "After GateOn & ReadMeasure");
                        // Necessary delay time for scope trigger
                        Cosmos::MicroSecDelay::wait(triggerStableDly);

                        // Save the scope waveform, datalog the scope measurements: (step12)
                        // axis0:x,y ; axis1:data
                        FloatS2D voltagePlotAdc   (6, adcPlotSamples);
                        FloatS2D voltagePlotScope (4, tp[tpIndex].scopeSamples);

                        FloatS1D inputData(tp[tpIndex].scopeSamples, 0.0);
                        FloatS   riseTimeScope(0.0);
                        FloatS   pOverShootScope(0.0);
                        if (!VI100_DcvUtil::isSim() && uiScopeTrig) {
                            float ch1Scale = 0.0;
                            inputData = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                            // Read the rise time value
                            scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_RISE);
                            riseTimeScope = scpiObj.queryImmedMeasValue();
                            // Read the overshoot value
                            scpiObj.setImmedMeasType(IMMED_MEAS_TYPE_POVERSHOOT);
                            pOverShootScope = scpiObj.queryImmedMeasValue();
                        }

                        // rise time (10-90%), percent overshoot, percent undershoot (step12a)
                        measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 1;

                        // Datalog rise time
                        DlogMsg.str("");
                        DlogMsg << "Scope Rise Time " << tpInfo.str();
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

                        // slew rate for rows noted as Slew-limited via the formula: Vprog * 0.8 / rise time (10-90%). (step12c)
                        // Slew rate unit is expected to be in V/uS
                        double slewRate {0.0};
                        slewRate = (tp[tpIndex].vForce * 0.8) / (riseTimeScope * 1e6);
                        if (VI100_DcvUtil::isSim()) // if Sim-mode, set slewRate=0, since riseTimeScope=0
                            slewRate = 0.0;
                        // Datalog slew rate
                        measureIDlogId = rptCnt*10000 + iRngIdx*1000 + tpIndex*10 + 2;
                        DlogMsg.str("");
                        DlogMsg << "Scope Slew rate " << tpInfo.str();
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureIDlogId,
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

                        //std::cout << "test" << tp[tpIndex].scopeSamples << std::endl;
                        //std::cout << "test" << sizeof(voltagePlotScope[1]) / sizeof(voltagePlotScope[1][0]) << std::endl;
                        //std::cout << "test" << inputData.GetSize() << std::endl;
                        // Save the scope data
                        for (int i = 0; i < inputData.GetSize(); ++i) {
                            voltagePlotScope[1][i] = inputData[i];
                            //std::cout << "test" << i << std::endl;
                        }

                        // ADC Plot. Show the rising part
                        int crossing(0);
                        for (int i = 0; i < ADC_SAMPLES; ++i) {
                          if (vMeasSampleAdc[SITE_1][i] >= (forceV/8)) {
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
                            //else if (crossing == 0)
                            //    start = adcPlotStart;
                            else
                                start = 0;
                        }
                        else if (uiAdcPlotStart != -1)
                            start = adcPlotStart;

                        if ((start + adcPlotSamples) >= ADC_SAMPLES) {
                            std::cout << "ADC plot samples over max, reset start position" << std::endl;
                            start = 0;
                        }

                        if (verbose > 0) {
                            std::cout << "adcPlotBeforeCrossing: " << adcPlotBeforeCrossing << std::endl;
                            std::cout << "crossing: " << crossing << std::endl;
                            std::cout << "start: " << start << std::endl;
                        }
                        for (int j(0); j < adcPlotSamples; ++j)
                            voltagePlotAdc[1][j] = vMeasSampleAdc[SITE_1][j+start];

                        // Plot ===
                        string taskName         ("FV CLoad Settling Time");
                        string taskNameFilePath ("shark_2_6_FV_CLoadSettlingTime");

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
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " Scope Data";
                            std::stringstream plotPath;
                            plotPath << dataPath 
                                     << "/" << taskNameFilePath << "_" << tpInfoFilePath.str() << "_" << curveHeader << "_Type_ScopeData";

                            // plot x-axis value =====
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
                                -forceV,                  // y1Min
                                forceV * 2,               // y1Max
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
                            std::stringstream chartTitle;
                            chartTitle << taskName << " " << tpInfo.str() << " ADC Data";
                            std::stringstream plotPath;
                            plotPath << dataPath 
                                     << "/" << taskNameFilePath << "_" << tpInfoFilePath.str() << "_" << curveHeader << "_Type_ADCData";

                            // plot x-axis value =====
                            //double scaleSize {0};

                            // Scale x-axis with the fixed time unit (us)
                            // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                            //scaleSize = 1e-6 * ADC_SAMPLE_RATE * (tp[tpIndex].delay / 500e-9);
                            for (int i=0; i < adcPlotSamples; ++i)
                                voltagePlotAdc[0][i] = i * tp[tpIndex].delay * 1e6;
                            //std::cout << "scaleSize: " << scaleSize << std::endl;

                            VI100_DcvUtil::WriteSVArray(voltagePlotAdc, adcHeaders, plotPath.str(), "\t");

                            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc, plotPath.str(), 0 /*lines*/, adcHeaders);
                            std::ostringstream buff;

                            double yMin(0.0);
                            double yMax(0.0);
                            if(forceV == 0.25) {
                                yMin = -0.05;
                                yMax = 0.3;
                            }
                            else {
                                yMin = -0.5;
                                yMax = 3.0;
                            }

                            double max = MATH.Max(voltagePlotAdc[1]);
                            double min = MATH.Min(voltagePlotAdc[1]);
                            if (max > yMax)
                              yMax = max;
                            if (min < yMin)
                              yMin = min;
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
                                yMin,                  // y1Min
                                yMax,                  // y1Max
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

                        // settling time to 0.1% (step12b) // TODO wait algorithm
                        //
                        VI.ForceV(msrPin, 0.0, vRng);
                        VI100_DcvUtil::IsZeroVolts(msriPin);

                        VI.Gate(msrPin, VI_GATE_OFF_LOZ);

                        //std::cout << "Before ClearAlarms\n";
                        VI.ReadAlarms(msrPin);//clear alarm status
                        //std::cout << "After ClearAlarms\n";
                        
                        // Rest Sharfin relay for each loop
                        //sharkfinObj.SharkfinGroupSet(VI100Chs);
                        sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                        sharkfinObj.SharkfinReset();
                        
                        // Save measure data to csv ===
                        std::stringstream csvFullPath;
                        csvFullPath << dataPath 
                                    << "/" << vi100Serialnum << "_" << timeInfo << "_" << taskNameFilePath << "_" << tpInfoFilePath.str() << ".csv";
                        std::ofstream csvFile;

                        // write to the CSV file
                        csvFile.open(csvFullPath.str());

                        // For tp[tpIndex].scopeSamples != adcPlotSamples, add "0" to have the equate sample number
                        int dataSize = (tp[tpIndex].scopeSamples > adcPlotSamples) ? tp[tpIndex].scopeSamples : adcPlotSamples;
                        if(tp[tpIndex].cLoadStr == "NoLoad")
                            csvFile << "Slot=" << slot << " Chan=" << chan << " NoLoad," << "Scope data" << "," << "ADC data" << std::endl;
                        else
                            csvFile << "Slot=" << slot << " Chan=" << chan << " Cload" << tp[tpIndex].cLoad << "," << "Scope data" << "," << "ADC data" << std::endl;
                        for (int index = 0; index < dataSize; ++index) {
                            if (index < tp[tpIndex].scopeSamples)
                                csvFile << "," << voltagePlotScope[1][index];
                            else
                                csvFile << "," << "";

                            if (index < adcPlotSamples)
                                csvFile << "," << voltagePlotAdc[1][index] << std::endl;
                            else
                                csvFile << "," << "" << std::endl;
                        }
                        csvFile << std::endl;
                        csvFile.close();
                        std::cout << std::endl;

                    } // testPoint loop
                } // iRngIdx loop
                VI.SetAmmeterCompensation(msrPin, false);
            } // rptCnt loop: SetAmmeterCompesation
            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            skipEnable = true;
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

void VI100_ForceVoltageCapacitiveLoadSettlingTime::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    VI.SetAmmeterCompensation(viAPins, false);
}
