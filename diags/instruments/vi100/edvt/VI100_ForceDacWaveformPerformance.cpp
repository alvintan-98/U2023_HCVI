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
// Module: VI100_ForceDacWaveformPerformance.cpp
//
// Purpose:
// Force DAC Waveform Performance.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceDacWaveformPerformance.h"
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
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceDacWaveformPerformance::Execute(const utl_IPinML& iPins)
{
    enum TRIGGER_TYPE {
        TRIGGER_START,
        TRIGGER_STEP,
        NO_EXTERNAL_TRIGGER
    };

    struct waveformStruct
    {
        int testIdx;
        VIForceTypeS forceType;
        VIWaveformTypeS waveformType;
        double   rLoad;
        double forceRange;
        double measIRange;
        int measSamples;
        int measAvgCount;
        int waveformLoopCount;
        int waveformSamples;
        double waveformSampleRate;
        double startValue;
        double stopValue;
        int skipSamples;
        // Constructor
        waveformStruct(
                int testIdx,
                VIForceTypeS forceType,
                VIWaveformTypeS waveformType,
                double rLoad,
                double forceRange,
                double measIRange,
                int measSamples,
                int measAvgCount,
                int waveformLoopCount,
                int waveformSamples,
                double waveformSampleRate,
                double startValue,
                double stopValue,
                int skipSamples) :
            testIdx(testIdx),
            forceType(forceType),
            waveformType(waveformType),
            rLoad(rLoad),
            forceRange(forceRange),
            measIRange(measIRange),
            measSamples(measSamples),
            measAvgCount(measAvgCount),
            waveformLoopCount(waveformLoopCount),
            waveformSamples(waveformSamples),
            waveformSampleRate(waveformSampleRate),
            startValue(startValue),
            stopValue(stopValue),
            skipSamples(skipSamples)
        {}
    };
    
    std::vector<waveformStruct> waveformStructs = {
        //  testIdx    forceType        waveformType      rLoad  forceRange  measIRange  measSamples  measAvgCount  waveformLoopCount  waveformSamples  waveformSampleRate  startValue  stopValue skipSamples
        //  -------   -----------  ---------------------  -----  ----------  ----------  -----------  ------------  -----------------  ---------------  ------------------  ----------  --------- ----------
        {        1,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       1.25,       5e-3,      131072,            1,              128,             1024,            62500.0,       1.25,     -1.25,  20},
        {        2,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,        2.5,       5e-3,      131072,            1,              128,             1024,            62500.0,        2.5,      -2.5,  20},
        {        3,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,        5.0,       5e-3,      131072,            1,              128,             1024,            62500.0,        5.0,      -5.0,  20},
        {        4,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       10.0,       5e-3,      131072,            1,              128,             1024,            62500.0,       10.0,     -10.0,  20},
        {        5,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       25.0,       5e-3,      131072,            1,              128,             1024,            62500.0,       25.0,     -25.0,  20},
        {        6,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       50.0,       5e-3,      131072,            1,              128,             1024,            62500.0,       50.0,     -45.0,  20},
        {        7,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,      100.0,       5e-3,      131072,            1,              128,             1024,            62500.0,      100.0,     -45.0,  20},
        
        {        1,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       1.25,       5e-3,      131072,            1,              128,             1024,            250000.0,       1.25,     -1.25,  60},
        {        2,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,        2.5,       5e-3,      131072,            1,              128,             1024,            250000.0,        2.5,      -2.5,  50},
        {        3,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,        5.0,       5e-3,      131072,            1,              128,             1024,            250000.0,        5.0,      -5.0,  50},
        {        4,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       10.0,       5e-3,      131072,            1,              128,             1024,            250000.0,       10.0,     -10.0,  50},
        {        5,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       25.0,       5e-3,      131072,            1,              128,             1024,            250000.0,       25.0,     -25.0,  50},
        {        6,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       50.0,       5e-3,      131072,            1,              128,             1024,            250000.0,       50.0,     -45.0,  50},
        {        7,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,      100.0,       5e-3,      131072,            1,              128,             1024,            250000.0,      100.0,     -45.0,  50},
        
        {        1,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       1.25,       5e-3,      131072,            1,              128,             1024,            500000.0,       1.25,     -1.25,  120},
        {        2,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,        2.5,       5e-3,      131072,            1,              128,             1024,            500000.0,        2.5,      -2.5,  100},
        {        3,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,        5.0,       5e-3,      131072,            1,              128,             1024,            500000.0,        5.0,      -5.0,  100},
        {        4,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       10.0,       5e-3,      131072,            1,              128,             1024,            500000.0,       10.0,     -10.0,  100},
        {        5,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       25.0,       5e-3,      131072,            1,              128,             1024,            500000.0,       25.0,     -25.0,  100},
        {        6,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,       50.0,       5e-3,      131072,            1,              128,             1024,            500000.0,       50.0,     -45.0,  100},
        {        7,   VI_FORCE_V,  VI_WAVEFORM_TRIANGLE,     0,      100.0,       5e-3,      131072,            1,              128,             1024,            500000.0,      100.0,     -45.0,  100},
     
#if 0
        {        8,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE,   1e6,        2.5,     500e-9,      131072,            1,              128,             1024,            62500.0,     500e-9,   -500e-9},
        {        9,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE, 100e3,        2.5,       5e-6,      131072,            1,              128,             1024,            62500.0,       5e-6,     -5e-6},
        {       10,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE,  10e3,        2.5,      50e-6,      131072,            1,              128,             1024,            62500.0,      50e-6,    -50e-6},
        {       11,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE,   1e3,        2.5,     500e-6,      131072,            1,              128,             1024,            62500.0,     500e-6,   -500e-6},
        {       12,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE, 100.0,        2.5,       5e-3,      131072,            1,              128,             1024,            62500.0,       5e-3,     -5e-3},
        {       13,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE,  10.0,        2.5,      50e-3,      131072,            1,              128,             1024,            62500.0,      50e-3,    -50e-3},
        {       14,   VI_FORCE_I,  VI_WAVEFORM_TRIANGLE,   1.0,       1.25,     500e-3,      131072,            1,              128,             1024,            62500.0,     500e-3,   -500e-3},
#endif
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.Initialize(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    const char* saveDataPath = "";
    int selectedTpIdx(0);
    double selectBWRange = 160000;
    int measSamples(0);
    int measAvgCount(0);
    int waveformLoopCount(0);
    int waveformSamples(0);
    double userWaveformSampleRate(0.0);
    double startValue(100);
    double stopValue(-45);
    std::string limName;
    bool enableWaveform = false;
    bool enableAvgWaveform = false;
    bool enableInl = false;
    bool enableHalfSample = false;
    bool plotNoPersist = true;
    bool dumpData = false;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SaveDataPath", saveDataPath);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasAvgCount", measAvgCount);
    DiagSupportLib::GetCharParameter("WaveformLoopCount", waveformLoopCount);
    DiagSupportLib::GetCharParameter("WaveformSamples", waveformSamples);
    DiagSupportLib::GetCharParameter("WaveformSampleRate", userWaveformSampleRate);
    DiagSupportLib::GetCharParameter("StartValue", startValue);
    DiagSupportLib::GetCharParameter("StopValue", stopValue);
    DiagSupportLib::GetCharParameter("EnableWaveform", enableWaveform);
    DiagSupportLib::GetCharParameter("EnableAvgWaveform", enableAvgWaveform);
    DiagSupportLib::GetCharParameter("EnableINL", enableInl);
    DiagSupportLib::GetCharParameter("EnableHalfSample", enableHalfSample);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
        PinM testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
        utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel() + 1;

        VI100_DcvUtil::ConnectKelvinSwitches(testiPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

        for(auto test : waveformStructs) {
            if (selectedTpIdx > 0 && (selectedTpIdx != test.testIdx))
                continue;
            measAvgCount = (measAvgCount == 0) ? test.measAvgCount : measAvgCount;
            waveformLoopCount = (waveformLoopCount == 0) ? test.waveformLoopCount : waveformLoopCount;
            waveformSamples = (waveformSamples == 0) ? test.waveformSamples : waveformSamples;
            double waveformSampleRate = (userWaveformSampleRate == 0) ? test.waveformSampleRate : userWaveformSampleRate;
            measSamples = (measSamples == 0) ? (waveformLoopCount * waveformSamples) : measSamples;
            double startV = (startValue == 0) ? test.startValue : startValue;
            double stopV = (stopValue == 0) ? test.stopValue : stopValue;
            if(verbose) {
                std::cout << std::dec << "measSamples: " << measSamples << std::endl;
                std::cout << "measAvgCount: " << measAvgCount << std::endl;
                std::cout << "waveformLoopCount: " << waveformLoopCount << std::endl;
                std::cout << "waveformSamples: " << waveformSamples << std::endl;
                std::cout << "waveformSampleRate: " << waveformSampleRate << std::endl;
                std::cout << "startValue: " << startV << std::endl;
                std::cout << "stopValue: " << stopV << std::endl;
                std::cout << "skipSamples: " << test.skipSamples << std::endl;
            }
            FloatM2D sampleResultsM2D(1,measSamples, 0.0);
            if(test.forceType == VI_FORCE_V) { // Force Voltage
                VI.ForceV(testPin, startV, test.forceRange);
                VI.SetMeasureIRange(testPin, test.measIRange);
                VI.SetClampsI(testPin, 0.005, -0.005);
                VI.SetBandwidth(testPin, selectBWRange);
                VI.SetTimeout(measSamples / waveformSampleRate * 1.25);
                VI.DefineTriangleWaveform("TestWaveform", testPin, startV, stopV, waveformSamples, test.forceType);
                VI.SetWaveformRange("TestWaveform", test.forceRange);
                VI.SetWaveformSampleRate("TestWaveform", waveformSampleRate);
                VI.SetWaveformLoopCount("TestWaveform", waveformLoopCount);
                VI.LoadWaveform("TestWaveform");

                VI.SelectWaveform("TestWaveform", testPin);
                VI.PrepareWaveform();
                VI.Gate(testPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
                Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                VI.Wait(testPin);
                VI.ClearMeasurements(testPin);
                VI.StartMeasure(testPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, test.forceRange, measSamples, 1 / waveformSampleRate, measAvgCount);
                VI.StartWaveform(testPin);
                VI.Wait(testPin);
                VI.ReadMeasureSamples(testPin, sampleResultsM2D, static_cast<FloatM>(UTL_VOID));
                VI.StopWaveform(testPin);
                VI.DeleteWaveform("TestWaveform");
                VI.Gate(testPin, VI_GATE_OFF_LOZ);
            }
            else { // Force Current
                VI100_DcvUtil::ConnectVI100CalResistor(testiPin, test.rLoad, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(testiPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                if(test.testIdx == 14) {
                    VI.SetClampsV(testPin, 1.25, -1.25);
                    VI.SetMeasureVRange(testPin, test.forceRange);
                    VI.SetClampsV(testPin, 0.5, -0.5);
                }
                else {
                    VI.SetMeasureVRange(testPin, test.forceRange);
                    VI.SetClampsV(testPin, test.forceRange, -test.forceRange);
                }
                VI.ForceI(testPin, startV, test.measIRange);
                VI.SetMeasureVRange(testPin, test.forceRange);
                VI.SetBandwidth(testPin, selectBWRange);
                VI.SetTimeout(measSamples / waveformSampleRate * 1.25);
                VI.DefineTriangleWaveform("TestWaveform", testPin, startV, stopV, waveformSamples, test.forceType);
                VI.SetWaveformRange("TestWaveform", test.measIRange);
                VI.SetWaveformSampleRate("TestWaveform", waveformSampleRate);
                VI.SetWaveformLoopCount("TestWaveform", waveformLoopCount);
                VI.LoadWaveform("TestWaveform");

                VI.SelectWaveform("TestWaveform", testPin);
                VI.PrepareWaveform();

                VI.Gate(testPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
                Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                VI.Wait(testPin);
                VI.ClearMeasurements(testPin);
                VI.StartMeasure(testPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, test.forceRange, measSamples, 1 / waveformSampleRate, measAvgCount);
                VI.StartWaveform(testPin);
                VI.Wait(testPin);
                VI.ReadMeasureSamples(testPin, sampleResultsM2D, static_cast<FloatM>(UTL_VOID));
                VI.StopWaveform(testPin);
                VI.DeleteWaveform("TestWaveform");
                VI.Gate(testPin, VI_GATE_OFF_HIZ);
                VI100_DcvUtil::ConnectChannelSwitches(testiPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(testiPin, test.rLoad, VI100_DcvUtil::DISCONNECT);
            }
            std::stringstream dataPath;
            if(dumpData) {
                dataPath.str("");
                dataPath << "/tmp/test.csv"; 
                VI100_DcvUtil::DumpCapture(sampleResultsM2D[SITE_1][0], dataPath.str().c_str());
            }
            double interVal(0);
            int sampleDelay(0);
            // Find the first point to calculate the average waveform and INL.
            if(test.forceType == VI_FORCE_V) {
                interVal = ((startV - stopV) / (waveformSamples / 2));
                for(int i = 0; i < waveformSamples; i++) {
                    if((startV - sampleResultsM2D[SITE_1][0][i]) > interVal) {
                        if(i != 0)
                            sampleDelay = i - 1;
                        break;
                    }
                }
            }
            else {
                double point((startV + stopV) * test.rLoad / 2);
                for(int i = waveformSamples * 0.5; i < waveformSamples * 1.5; i++) {
                    if(startV > stopV) {
                        if(sampleResultsM2D[SITE_1][0][i] < point) {
                            point = sampleResultsM2D[SITE_1][0][i];
                            sampleDelay = i;
                        }
                    }
                    else {
                        if(sampleResultsM2D[SITE_1][0][i] > point) {
                            point = sampleResultsM2D[SITE_1][0][i];
                            sampleDelay = i;
                        }
                    }
                }
                sampleDelay = sampleDelay - waveformSamples * 0.5;
            }
            int halfSample(0);
            if(enableHalfSample)
                halfSample = waveformSamples / 2 - 10;
            else
                halfSample = waveformSamples;
            int samplesIgnored(test.skipSamples);
            FloatM2D sampleAvgM2D(1, halfSample, 0.0);
            FloatM2D sampleAvgMinus20M2D(1, halfSample-samplesIgnored, 0.0);
            int avgCount((measSamples / waveformSamples) - 1);
            for(int i = 0; i < halfSample; i++) {
                double totalVal(0.0);
                for(int j = 0; j < avgCount; j++)
                    totalVal += sampleResultsM2D[SITE_1][0][sampleDelay + waveformSamples * j + i];
                sampleAvgM2D[SITE_1][0][i] = totalVal / avgCount;
            }
            for(int i = samplesIgnored; i < halfSample; i++)
                sampleAvgMinus20M2D[SITE_1][0][i - samplesIgnored] = sampleAvgM2D[SITE_1][0][i];
            FloatM1D INLResults, DNLResults, Results;
            //Results = DAC.EndPointAnalysis(sampleAvgMinus20M2D[SITE_1][0], INLResults, DNLResults);
            Results = DAC.BestFitAnalysis(sampleAvgMinus20M2D[SITE_1][0], INLResults, DNLResults);
            FloatM1D bestfit = MATH.BestFitLine(sampleAvgMinus20M2D[SITE_1][0]);
            if(dumpData) {
                dataPath.str("");
                dataPath << "/tmp/testAvg.csv";
                VI100_DcvUtil::DumpCapture(sampleAvgM2D[SITE_1][0], dataPath.str().c_str());
                dataPath.str("");
                dataPath << "/tmp/testINL.csv";
                VI100_DcvUtil::DumpCapture(INLResults[SITE_1], dataPath.str().c_str());
                dataPath.str("");
                dataPath << "/tmp/testDNL.csv";
                VI100_DcvUtil::DumpCapture(DNLResults[SITE_1], dataPath.str().c_str());
                dataPath.str("");
                dataPath << "/tmp/results.csv";
                VI100_DcvUtil::DumpCapture(Results[SITE_1], dataPath.str().c_str());
                dataPath.str("");
                dataPath << "/tmp/bestFitLine.csv";
                VI100_DcvUtil::DumpCapture(bestfit[SITE_1], dataPath.str().c_str());
            }

            //double lsbConversion = 65536 / (131072 / 128 / 2.0);
            double lsbConversion = 65536 / (measSamples / waveformLoopCount / 2.0);
            FloatS1D vMaxMin = MATH.Xtrm(INLResults[SITE_1] * lsbConversion);
            double inlMax = vMaxMin[0];
            int inlMaxIdx = vMaxMin[1];
            double inlMin = vMaxMin[2];
            int inlMinIdx = vMaxMin[3];

            int measureIDlogId(10000 * test.testIdx + waveformSampleRate);
            double expectVal(0.0);
            double loLim(-400);
            double hiLim(400);
            std::stringstream DlogMsg;
            if(test.forceType == VI_FORCE_V)
                DlogMsg << "TP: " << test.testIdx << " INL Min Value / Sample Rate: " << waveformSampleRate << " / FV Range: " << test.forceRange << "V / MI Range: " << test.measIRange << "A LSBs";
            else
                DlogMsg << "TP: " << test.testIdx << " INL Min Value / Sample Rate: " << waveformSampleRate << " / FI Range: " << test.measIRange << "A / MV Range: " << test.forceRange << "V / Resistor: " << test.rLoad << "ohm";

            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ inlMin,
                /* expected */ expectVal,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_NONE,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            measureIDlogId += 1;
            DlogMsg.str("");
            if(test.forceType == VI_FORCE_V)
                DlogMsg << "TP: " << test.testIdx << " INL Min Value Location / Sample Rate: " << waveformSampleRate << " / FV Range: " << test.forceRange << "V / MI Range: " << test.measIRange << "A";
            else
                DlogMsg << "TP: " << test.testIdx << " INL Min Value Location / Sample Rate: " << waveformSampleRate << " / FI Range: " << test.measIRange << "A / MV Range: " << test.forceRange << "V / Resistor: " << test.rLoad << "ohm";
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ inlMinIdx,
                /* expected */ 0,
                /* loLim    */ TR_NO_INT,
                /* hiLim    */ TR_NO_INT,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_INT,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            measureIDlogId += 1;
            DlogMsg.str("");
            if(test.forceType == VI_FORCE_V)
                DlogMsg << "TP: " << test.testIdx << " INL Max Value / Sample Rate: " << waveformSampleRate << " / FV Range: " << test.forceRange << "V / MI Range: " << test.measIRange << "A LSBs";
            else
                DlogMsg << "TP: " << test.testIdx << " INL Max Value / Sample Rate: " << waveformSampleRate << " / FI Range: " << test.measIRange << "A / MV Range: " << test.forceRange << "V / Resistor: " << test.rLoad << "ohm";
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ inlMax,
                /* expected */ expectVal,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_NONE,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            measureIDlogId += 1;
            DlogMsg.str("");
            if(test.forceType == VI_FORCE_V)
                DlogMsg << "TP: " << test.testIdx << " INL Max Value Location / Sample Rate: " << waveformSampleRate << " / FV Range: " << test.forceRange << "V / MI Range: " << test.measIRange << "A";
            else
                DlogMsg << "TP: " << test.testIdx << " INL Max Value Location / Sample Rate: " << waveformSampleRate << " / FI Range: " << test.measIRange << "A / MV Range: " << test.forceRange << "V / Resistor: " << test.rLoad << "ohm";
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureIDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ inlMaxIdx,
                /* expected */ 0,
                /* loLim    */ TR_NO_INT,
                /* hiLim    */ TR_NO_INT,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_INT,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            std::stringstream tpInfo;
            std::stringstream tpInfoFilePath;
            tpInfo << "Triangle Waveform StartV " << startV << " StopV " << stopV;
            tpInfoFilePath << "Triangle_Waveform StartV_" << startV << "_StopV_" << stopV;
            dataPath.str("");
            dataPath << "/tmp";
            FloatS2D voltagePlotAdc(2, measSamples);
            FloatS2D voltagePlotAvg(2, halfSample);
            FloatS2D voltagePlotInl(2, halfSample - samplesIgnored);
    
            for (int i(0); i < measSamples; ++i)
                voltagePlotAdc[1][i] = sampleResultsM2D[SITE_1][0][i];
            for (int i(0); i < halfSample; i++)
                voltagePlotAvg[1][i] = sampleAvgM2D[SITE_1][0][i];
            for (int i(0); i < halfSample - samplesIgnored; i++)
                voltagePlotInl[1][i] = INLResults[SITE_1][i] * lsbConversion;
            StringS1D adcHeaders(2); // One figure show one curve only, includes x-axis and curve1
            std::string curveHeader;
            adcHeaders[0] = "Sample";
            curveHeader = string(testPin.GetChannelName(SITE_1));
            adcHeaders[1] = curveHeader.c_str();
            auto saveDataPath = "/tmp";
            
            if (enableWaveform) {
                // Title of chart
                std::stringstream chartTitle;
                chartTitle << tpInfo.str() << " Time Domain";
                
                // File path
                std::stringstream plotPath;
                plotPath << saveDataPath << "/"
                         << "_Slot" << slot << "_CH" << chan << "_" << tpInfoFilePath.str();
    
                // plot x-axis value =====
                for (int i=0; i < measSamples; ++i)
                    voltagePlotAdc[0][i] = i;
    
                VI100_DcvUtil::WriteSVArray(voltagePlotAdc, adcHeaders, plotPath.str(), "\t");
                std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc, plotPath.str(), 0 /*lines*/, adcHeaders);
                VI100_DcvUtil::xyPlot(
                    cmd.c_str(),              // cmd
                    plotPath.str().c_str(),   // file name
                    "Sample",                 // x-axis label
                    "Measure Voltage (V)",    // y-axis label
                    chartTitle.str().c_str(), // title
                    false,                    // logarithmic scale for X
                    false,                    // logarithmic scale for Y
                    0.0,                      // xMin
                    measSamples,              // xMax
                    0.0,                      // y1Min
                    0.0,                      // y1Max
                    "",                       // y2Label
                    plotNoPersist,            // nopersist
                    0,                        // y2Min
                    0,                        // y2Max
                    true,                     // autoScaleX
                    true,                     // autoscaleY1
                    false,                    // autoscaleY2
                    false                     // logY2
                    );
            } // if (enableWaveform)
            if (enableAvgWaveform) {
                // Title of chart
                std::stringstream chartTitle;
                chartTitle << tpInfo.str() << " Averaged Waveform";
                
                // File path
                std::stringstream plotPath;
                plotPath << saveDataPath << "/"
                         << "_Slot" << slot << "_CH" << chan << "_" << tpInfoFilePath.str() << "_AvgWaveform";
    
                // plot x-axis value =====
                for (int i=0; i < halfSample; ++i)
                    voltagePlotAvg[0][i] = i;
    
                VI100_DcvUtil::WriteSVArray(voltagePlotAvg, adcHeaders, plotPath.str(), "\t");
                std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAvg, plotPath.str(), 0 /*lines*/, adcHeaders);
                VI100_DcvUtil::xyPlot(
                    cmd.c_str(),              // cmd
                    plotPath.str().c_str(),   // file name
                    "Sample",                 // x-axis label
                    "Measure Voltage (V)",    // y-axis label
                    chartTitle.str().c_str(), // title
                    false,                    // logarithmic scale for X
                    false,                    // logarithmic scale for Y
                    0.0,                      // xMin
                    halfSample,               // xMax
                    0.0,                      // y1Min
                    0.0,                      // y1Max
                    "",                       // y2Label
                    plotNoPersist,            // nopersist
                    0,                        // y2Min
                    0,                        // y2Max
                    true,                     // autoScaleX
                    true,                     // autoscaleY1
                    false,                    // autoscaleY2
                    false                     // logY2
                    );
            } // if (enableAvgWaveform)
            if (enableInl) {
                // Title of chart
                std::stringstream chartTitle;
                chartTitle << tpInfo.str() << " INL";
                
                // File path
                std::stringstream plotPath;
                plotPath << saveDataPath << "/"
                         << "_Slot" << slot << "_CH" << chan << "_" << tpInfoFilePath.str() << "_INL";
    
                // plot x-axis value =====
                for (int i=0; i < halfSample - samplesIgnored; ++i)
                    voltagePlotInl[0][i] = i;
    
                VI100_DcvUtil::WriteSVArray(voltagePlotInl, adcHeaders, plotPath.str(), "\t");
                std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotInl, plotPath.str(), 0 /*lines*/, adcHeaders);
                VI100_DcvUtil::xyPlot(
                    cmd.c_str(),              // cmd
                    plotPath.str().c_str(),   // file name
                    "Sample",                 // x-axis label
                    "LSB",                    // y-axis label
                    chartTitle.str().c_str(), // title
                    false,                    // logarithmic scale for X
                    false,                    // logarithmic scale for Y
                    0.0,                      // xMin
                    halfSample - samplesIgnored,          // xMax
                    0.0,                      // y1Min
                    0.0,                      // y1Max
                    "",                       // y2Label
                    plotNoPersist,            // nopersist
                    0,                        // y2Min
                    0,                        // y2Max
                    true,                     // autoScaleX
                    true,                     // autoscaleY1
                    false,                    // autoscaleY2
                    false                     // logY2
                    );
            } // if (enableInl)
        }
        
        VI100_DcvUtil::ConnectKelvinSwitches(testiPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    }
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceDacWaveformPerformance::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
