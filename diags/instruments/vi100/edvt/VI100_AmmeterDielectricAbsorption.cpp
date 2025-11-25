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
// Module: VI100_AmmeterDielectricAbsorption.cpp
//
// Purpose:
// Ammeter Leakage for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_AmmeterDielectricAbsorption.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
//#include "support_lib/vi100/config/vi100CalData.h"
//#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using LTXC::VI100_SUP_LIB::ClampsI;

// ---------------------------------------------------------------------------
void ProcessData1(FloatM1D inputData, double &riseTime, double startV,double stopV, double &slewRate, double &overshootPct, double &settleTime, double settlePct=0.95) {
    double startPer = 0.1;
    double stopPer  = 0.9;
    int itrCount = 1;
    double p10Percent = 0.0;
    double p90Percent = 0.0;
    int p10Flag = 0;
    int p90Flag = 0;
    int t10Point = 0;
    int t90Point = 0;    
 
    RWFloatS1DIter meaItr = inputData[SITE_1].Begin();
    double prevVal(*meaItr);
    ++meaItr;
    p10Percent = stopV + (startV - stopV) * startPer;
    p90Percent = stopV + (startV - stopV) * stopPer;
    //std::cout << "p10Percent: " << p10Percent << std::endl;
    //std::cout << "p90Percent: " << p90Percent << std::endl;
    if(p10Percent < p90Percent) {
        for (; !meaItr.End(); ++meaItr, ++itrCount) {
            //std::cout << "*meaItr: " << *meaItr <<std::endl;
            if((*meaItr > p10Percent) && (prevVal < p10Percent) && p10Flag == 0) {
                t10Point = itrCount;
                p10Flag = 1;
                //if (1) std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << inputData[SITE_1][t10Point] << std::endl;
            }
            if((*meaItr > p90Percent) && (prevVal < p90Percent) && p90Flag == 0) {
                t90Point = itrCount;
                p90Flag = 1;
                //if (1) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << inputData[SITE_1][t90Point] << std::endl;
            }       
        }
    }
    else {
        for (; !meaItr.End(); ++meaItr, ++itrCount) {
            //std::cout << "*meaItr: " << *meaItr <<std::endl;
            if((*meaItr < p10Percent) && (prevVal > p10Percent) && p10Flag == 0) {
                t10Point = itrCount;
                p10Flag = 1;
                //if (1) std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << inputData[SITE_1][t10Point] << std::endl;
            }
            if((*meaItr < p90Percent) && (prevVal > p90Percent) && p90Flag == 0) {
                t90Point = itrCount;
                p90Flag = 1;
                //if (1) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << inputData[SITE_1][t90Point] << std::endl;
            }       
        }
    }
 
    if (t90Point == t10Point)
      ++t90Point;
 
    // Get voltage at the 10% and 90% points
    FloatM vt10pct = inputData[SITE_1][t10Point];
    FloatM vt90pct = inputData[SITE_1][t90Point];
 
 
    // Calculate the voltage and current of Slew Rate
    double samplingRate = 2e6; // VI100 ADC samples at 2MHz
    double timeToCaptOneSample = 1 / samplingRate;             
    
    // y=mx+b linear interpolation
    double interpolated_10pct_Slope = (inputData[SITE_1][t10Point+10] - inputData[SITE_1][t10Point]) / 10;
    double interpolated_10pct_Intercept = inputData[SITE_1][t10Point+1] - interpolated_10pct_Slope * t10Point;
    double interpolated_10pct_Time = (p10Percent - interpolated_10pct_Intercept) / interpolated_10pct_Slope;
    //double interpolated_Start_Time = (stopV - interpolated_10pct_Intercept) / interpolated_10pct_Slope;
    
    double interpolated_90pct_Slope = (inputData[SITE_1][t90Point+10] - inputData[SITE_1][t90Point]) / 10;
    double interpolated_90pct_Intercept = inputData[SITE_1][t90Point+1] - interpolated_90pct_Slope * t90Point;
    double interpolated_90pct_Time = (p90Percent - interpolated_90pct_Intercept) / interpolated_90pct_Slope;
    //std::cout << "interpolated_10pct_Time: " << interpolated_10pct_Time << "\n";
    //std::cout << "interpolated_90pct_Time: " << interpolated_90pct_Time << "\n";
    double tDelta = timeToCaptOneSample*(interpolated_90pct_Time-interpolated_10pct_Time);
 
    tDelta = timeToCaptOneSample*(t90Point-t10Point);
    riseTime = tDelta;
 
    slewRate = (p90Percent-p10Percent)/tDelta/1e6;//V/uS   
    //slewRate = (inputData[SITE_1][t90Point]-inputData[SITE_1][t10Point])/tDelta/1e6;//V/uS   
    //std::cout << "Rise Time: " << tDelta << std::endl;
    //std::cout << "t90Point: " << t90Point << "\n";
    //std::cout << "t10Point: " << t10Point << "\n";
    //std::cout << "Slew Rate: " << slewRate << std::endl;
    
    //overshootPct = ((MATH.Max(inputData[SITE_1]) - startV) / (stopV - startV)) * 100;
    FloatS1D maxMin = MATH.Xtrm(inputData[SITE_1]);
    double max = maxMin[0];
    //int maxIdx = maxMin[1];
    double min = maxMin[2];
    //int minIdx = maxMin[3];
 
    //double max = MATH.Max(inputData[SITE_1]);
    // startV and stopV are reversed
    if(p10Percent < p90Percent)
        overshootPct = ((max - startV) / (startV - stopV)) * 100;
    else
        overshootPct = ((startV - min) / (stopV - startV)) * 100; // undershoot
    //std::cout << "max: " << max << "V\n";
    //std::cout << "overshootPct: " << overshootPct << "%\n";
 
    // Settle Time
    settleTime = 0;
    //double pctSettle = 1e-3;
    //double timeToPeak = (maxIdx - interpolated_Start_Time) * timeToCaptOneSample;
    //double a = -1 * MATH.Ln(overshootPct/100);
    //double dampingFactor = sqrt(a/(M_PI*M_PI + a));
    //double naturalFreq = M_PI / (timeToPeak *  sqrt(1-(dampingFactor*dampingFactor)));
    //double tau = -MATH.Ln(pctSettle);
    //settleTime = tau/(dampingFactor*naturalFreq);
    //std::cout << "timeToPeak: " << timeToPeak << "s\n";
    //std::cout << "a: " << a << "\n";
    //std::cout << "dampingFactor: " << dampingFactor << "\n";
    //std::cout << "naturalFreq: " << naturalFreq << "\n";
    //std::cout << "tau: " << tau << "\n";
    //std::cout << "settleTime: " << settleTime << "s\n";
}

LTXC::DCVAPI::DiagStatus VI100_AmmeterDielectricAbsorption::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    double selectBWRange = 5000;
    bool plotVoltageTimeDomain(false);
    bool plotCurrentTimeDomain(false);
    const char* dataPath = "";
    bool plotNoPersist   (true);
    int slewrateSample(10000);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("PlotVoltageTimeDomain", plotVoltageTimeDomain);
    DiagSupportLib::GetCharParameter("PlotCurrentTimeDomain", plotCurrentTimeDomain);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    double forceV[2] = { 100.0, -45.0 };

    UTL::PinML viOneAPins;
    utl_IPinML viOneAiPins;
    VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOneAPins, viOneAiPins, -1);

    //Initialize the VI100
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, slewrateSample);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);
    //double t1(0), t2(0), t3(0), t4(0);
    FloatM simM = (float) 0.0;
    double riseTime(0);
    double fallTime(0);
    double startV(0);
    double stopV(0);
    double overshotPct(0);
    double undershotPct(0);
    double settleTime(0);
    double slewRate(0);
    int plotLength(60);
    for(int fvPoint=0; fvPoint<2; fvPoint++) {
        FloatM2D measV(viOneAPins.GetNumPins(), slewrateSample, 0.0);
        VI100_DcvUtil::SafeMode(viOneAiPins);
        //VI100_DcvUtil::ConnectKelvinSwitches(viOneAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
        //VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
        VI.ClearMeasurements(viOneAPins);
        VI.StartMeasure(viOneAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], slewrateSample, UTL_VOID, 1);
        VI.ForceV(viOneAPins, forceV[fvPoint]);
        VI.Gate(viOneAPins, VI_GATE_ON);
        VI.Wait(viOneAPins);
        //VI.ForceV(viOneAPins, forceV[fvPoint]);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//5s delay
#endif
        VI.ReadMeasureSamples(viOneAPins, measV, simM);
        if(fvPoint == 0) {
            startV = 0.0;
            stopV = forceV[fvPoint];
            //VI100_DcvUtil::ProcessData(measV[SITE_1][0], riseTime, stopV, startV, slewRate, overshotPct, 
            //            settleTime, 1e-3, secondOrder, 500e-9, verbose);
            ProcessData1(measV[SITE_1][0], riseTime, stopV, startV, slewRate, overshotPct, settleTime);
            //t1 = riseTime;
            //std::cout << "t1: " << t1 << std::endl;
            //VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/DumpDataT1.txt");
            //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "T1", "");
        }
        else {
            startV = 0.0;
            stopV = forceV[fvPoint];
            //VI100_DcvUtil::ProcessData(measV[SITE_1][0], fallTime, stopV, startV, slewRate, overshotPct, 
            //            settleTime, 1e-3, secondOrder, 500e-9, verbose);
            ProcessData1(measV[SITE_1][0], fallTime, stopV, startV, slewRate, overshotPct, settleTime);
            //t3 = fallTime;
            //std::cout << "t3: " << t3 << std::endl;
            //VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/DumpDataT3.txt");
            //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "T3", "");
        }
        double expected = slewRate;
        double loLim = expected - 0.05;
        double hiLim = expected + 0.05;
        int measureDlogId = 1000 * fvPoint;
        std::stringstream measureDlogMsg;
        if(fvPoint == 0)
            measureDlogMsg << "0V -> " << forceV[fvPoint] << "V / Slew Rate (V/us)";
        else
            measureDlogMsg << "0V -> " << forceV[fvPoint] << "V / Slew Rate (V/us)";
        for (utl_IPinMLIter pinItr = viOneAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ slewRate,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_NONE,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
        Cosmos::MicroSecDelay::wait(1e6);//5s delay
        VI.ClearMeasurements(viOneAPins);
        VI.StartMeasure(viOneAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], slewrateSample, UTL_VOID, 1);
        VI.ForceV(viOneAPins, 0.0);
        VI.ReadMeasureSamples(viOneAPins, measV, simM);
        if(fvPoint == 0) {
            startV = forceV[fvPoint];
            stopV = 0.0;
            //VI100_DcvUtil::ProcessData(measV[SITE_1][0], fallTime, stopV, startV, slewRate, undershotPct, 
            //            settleTime, 1e-3, secondOrder, 500e-9, verbose);
            ProcessData1(measV[SITE_1][0], fallTime, stopV, startV, slewRate, undershotPct, settleTime);
            //t2 = fallTime;
            //std::cout << "t2: " << t2 << std::endl;
            //VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/DumpDataT2.txt");
            //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "T2", "");
        }
        else {
            startV = forceV[fvPoint];
            stopV = 0.0;
            //VI100_DcvUtil::ProcessData(measV[SITE_1][0], riseTime, stopV, startV, slewRate, undershotPct, 
            //            settleTime, 1e-3, secondOrder, 500e-9, verbose);
            ProcessData1(measV[SITE_1][0], riseTime, stopV, startV, slewRate, undershotPct, settleTime);
            //t4 = riseTime;
            //std::cout << "t4: " << t4 << std::endl;
            //VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/DumpDataT4.txt");
            //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "T4", "");
        }
        expected = slewRate;
        loLim = expected - 0.05;
        hiLim = expected + 0.05;
        measureDlogId += 10;
        measureDlogMsg.str("");
        if(fvPoint == 0)
            measureDlogMsg << forceV[fvPoint] << "V -> 0V / Slew Rate (V/us)";
        else
            measureDlogMsg << forceV[fvPoint] << "V -> 0V / Slew Rate (V/us)";
        for (utl_IPinMLIter pinItr = viOneAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ slewRate,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_NONE,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
    } // fvPoint
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50mA);
    VI.SetClampsI(viAPins, 0.02, -0.02);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetTimeout(20 * samples * 500e-9 * 1.25);//slowest sampling rate and 25% headroom
    VI.SetMeasureSamples(viAPins, samples);
    for(int fvPoint=0; fvPoint<2; fvPoint++) {
        if(fvPoint == 1)
            plotLength /= 2;
        FloatM2D measV(viAPins.GetNumPins(), samples * 2, 0.0);
        FloatS2D vTimeDomainPlot(viAPins.GetNumPins()+1, plotLength, 0.0);
        FloatS2D iTimeDomainPlot(viAPins.GetNumPins()+1, samples, 0.0);
        VI.ClearMeasurements(viAPins);
        VI.StartMeasure(viAPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 20);
        VI.ForceV(viAPins, forceV[fvPoint]);
        VI.Gate(viAPins, VI_GATE_ON);
        VI.Wait(viAPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//5s delay
#endif
        VI.ReadMeasureSamples(viAPins, measV, simM);
        int startX(0);
        int pinCount(0);
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            FloatM1D meaVResult(samples);
            FloatM1D meaIResult(samples);

            VP.Pick(measV[pinCount], 0, 2, meaVResult, 0, 1, samples);
            VP.Pick(measV[pinCount], 1, 2, meaIResult, 0, 1, samples);
            //iTimeDomainPlot[pinCount+1] = meaIResult[SITE_1];

            //voltage
            FloatS1D vMaxMin = MATH.Xtrm(meaVResult[SITE_1]);
            double max = vMaxMin[0];
            int maxIdx = vMaxMin[1];
            double min = vMaxMin[2];
            int minIdx = vMaxMin[3];
            int itrCount(0);
            RWFloatS1DIter meaItr = meaVResult[SITE_1].Begin();
            if(fvPoint == 0) {
                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                    if(*meaItr > 10)
                        break;
                    else
                        startX = itrCount;
                }
            }
            else {
                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                    if(*meaItr < -5)
                        break;
                    else
                        startX = itrCount;
                }
            }
            startX -= 10;
            //std::cout << "startX: " << startX << std::endl;
            //endX = startX + 100;
            for(int i=0; i < plotLength; i++) {
                vTimeDomainPlot[pinCount+1][i] = meaVResult[SITE_1][startX + i];
                iTimeDomainPlot[pinCount+1][i] = meaIResult[SITE_1][startX + i];
            }

            double expected = 0;
            double loLim = expected - 0.05;
            double hiLim = expected + 0.05;
            if(fvPoint == 1) {
                expected = forceV[fvPoint];
                loLim = expected - fabs(expected) * 0.05;
                hiLim = expected + fabs(expected) * 0.05;
            }
            int measureDlogId = 10000 * fvPoint;
            std::stringstream measureDlogMsg;
            measureDlogMsg << "Min Value / 0V -> " << forceV[fvPoint] << "V / sample:" << minIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ min,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            expected = forceV[fvPoint];
            loLim = expected - expected * 0.05;
            hiLim = expected + expected * 0.05;
            if(fvPoint == 1) {
                expected = 0;
                loLim = expected - 0.05;
                hiLim = expected + 0.05;
            }
            measureDlogId += 10;
            measureDlogMsg.str("");
            measureDlogMsg << "Max Value / 0V -> " << forceV[fvPoint] << "V / sample:" << maxIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ max,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            //current
            FloatS1D iMaxMin = MATH.Xtrm(meaIResult[SITE_1]);
            max = iMaxMin[0];
            maxIdx = iMaxMin[1];
            min = iMaxMin[2];
            minIdx = iMaxMin[3];

            expected = 0;
            loLim = expected - 100e-6;
            hiLim = expected + 100e-6;
            //if(fvPoint == 1) {
            //    expected = forceV[fvPoint];
            //    loLim = expected - fabs(expected) * 0.05;
            //    hiLim = expected + fabs(expected) * 0.05;
            //}
            measureDlogId += 10;
            measureDlogMsg.str("");
            measureDlogMsg << "Min Value / 0V -> " << forceV[fvPoint] << "V / sample:" << minIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ min,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            //expected = forceV[fvPoint];
            //loLim = expected - expected * 0.05;
            //hiLim = expected + expected * 0.05;
            //if(fvPoint == 1) {
            //    expected = 0;
            //    loLim = expected - 0.05;
            //    hiLim = expected + 0.05;
            //}
            measureDlogId += 10;
            measureDlogMsg.str("");
            measureDlogMsg << "Max Value / 0V -> " << forceV[fvPoint] << "V / sample:" << maxIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ max,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
        if(plotVoltageTimeDomain) {
            std::stringstream outFileName;
            std::string chanNum;                
            outFileName << dataPath << "/Ammeter_Dielectric_Absorption_Rising_Voltage_FV_" << forceV[fvPoint] << "V";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(viAPins.GetNumPins()+1);
            headers[0] = "Sample";
            int i(1);
            for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++i) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);
                headers[i] = chanNum.c_str();
            }
            
            for(int x(0); x < plotLength; ++x){
                vTimeDomainPlot[0][x] = x / 2e6;
                //currentPlot[0][x] = x;
            }
              
            VI100_DcvUtil::WriteSVArray(vTimeDomainPlot, headers, outFileName.str(), "\t");                
            //int xAxisMaxTemp(xAxisMax);
            //if (xAxisMaxTemp == 0)
            //    xAxisMaxTemp = arraySize;
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(vTimeDomainPlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "Ammeter_Dielectric_Absorption 0V -> " << forceV[fvPoint] << "V";
            VI100_DcvUtil::xyPlot(
                cmd.c_str(),              // cmd
                outFileName.str().c_str(),// file name
                "Time unit (s)",          // x-axis label
                "Measure Voltage (V)",    // y-axis label
                buff.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0,                        // xMin
                plotLength,               // xMax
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
        }
        if(plotCurrentTimeDomain) {
            std::stringstream outFileName;
            std::string chanNum;                
            outFileName << dataPath << "/Ammeter_Dielectric_Absorption_Rising_Current_FV_" << forceV[fvPoint] << "V";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(viAPins.GetNumPins()+1);
            headers[0] = "Sample";
            int i(1);
            for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++i) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);
                headers[i] = chanNum.c_str();
            }
            
            for(int x(0); x < plotLength; ++x){
                iTimeDomainPlot[0][x] = x / 2e6;
                //currentPlot[0][x] = x;
            }
              
            VI100_DcvUtil::WriteSVArray(iTimeDomainPlot, headers, outFileName.str(), "\t");                
            //int xAxisMaxTemp(xAxisMax);
            //if (xAxisMaxTemp == 0)
            //    xAxisMaxTemp = arraySize;
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(iTimeDomainPlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "Ammeter_Dielectric_Absorption 0V -> " << forceV[fvPoint] << "V";
            VI100_DcvUtil::xyPlot(
                cmd.c_str(),              // cmd
                outFileName.str().c_str(),// file name
                "Time unit (s)",          // x-axis label
                "Measure Current (A)",    // y-axis label
                buff.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0.0,                      // xMin
                plotLength,               // xMax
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
        }
        Cosmos::MicroSecDelay::wait(1e6);//5s delay
        VI.ClearMeasurements(viAPins);
        VI.StartMeasure(viAPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 20);
        VI.ForceV(viAPins, 0.0);
        VI.ReadMeasureSamples(viAPins, measV, simM);
        pinCount = 0;
        for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            FloatM1D meaVResult(samples);
            FloatM1D meaIResult(samples);

            VP.Pick(measV[pinCount], 0, 2, meaVResult, 0, 1, samples);
            VP.Pick(measV[pinCount], 1, 2, meaIResult, 0, 1, samples);
            //iTimeDomainPlot[pinCount+1] = meaIResult[SITE_1];

            //voltage
            FloatS1D vMaxMin = MATH.Xtrm(meaVResult[SITE_1]);
            double max = vMaxMin[0];
            int maxIdx = vMaxMin[1];
            double min = vMaxMin[2];
            int minIdx = vMaxMin[3];
            int itrCount(0);
            RWFloatS1DIter meaItr = meaVResult[SITE_1].Begin();
            if(fvPoint == 0) {
                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                    //std::cout << "meaItr: " << *meaItr << std::endl;
                    if(*meaItr < 90)
                        break;
                    else
                        startX = itrCount;
                }
            }
            else {
                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                    //std::cout << "meaItr: " << meaItr << std::endl;
                    if(*meaItr > -40)
                        break;
                    else
                        startX = itrCount;
                }
            }
            startX -= 10;
            //std::cout << "startX: " << startX << std::endl;
            for(int i=0; i < plotLength; i++) {
                vTimeDomainPlot[pinCount+1][i] = meaVResult[SITE_1][startX + i];
                iTimeDomainPlot[pinCount+1][i] = meaIResult[SITE_1][startX + i];
            }

            double expected = 0;
            double loLim = expected - 0.05;
            double hiLim = expected + 0.05;
            if(fvPoint == 1) {
                expected = forceV[fvPoint];
                loLim = expected - fabs(expected) * 0.05;
                hiLim = expected + fabs(expected) * 0.05;
            }
            int measureDlogId = 1000 * fvPoint + 100;
            std::stringstream measureDlogMsg;
            measureDlogMsg << "Min Value / " << forceV[fvPoint] << "V -> 0V / sample:" << minIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ min,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            expected = forceV[fvPoint];
            loLim = expected - expected * 0.05;
            hiLim = expected + expected * 0.05;
            if(fvPoint == 1) {
                expected = 0;
                loLim = expected - 0.05;
                hiLim = expected + 0.05;
            }
            measureDlogId += 10;
            measureDlogMsg.str("");
            measureDlogMsg << "Max Value / " << forceV[fvPoint] << "V -> 0V / sample:" << maxIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ max,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
            
            //current
            FloatS1D iMaxMin = MATH.Xtrm(meaIResult[SITE_1]);
            max = iMaxMin[0];
            maxIdx = iMaxMin[1];
            min = iMaxMin[2];
            minIdx = iMaxMin[3];

            expected = 0;
            loLim = expected - 100e-6;
            hiLim = expected + 100e-6;
            //if(fvPoint == 1) {
            //    expected = forceV[fvPoint];
            //    loLim = expected - fabs(expected) * 0.05;
            //    hiLim = expected + fabs(expected) * 0.05;
            //}
            measureDlogId += 10;
            measureDlogMsg.str("");
            measureDlogMsg << "Min Value / " << forceV[fvPoint] << "V -> 0V / sample:" << minIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ min,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            //expected = forceV[fvPoint];
            //loLim = expected - expected * 0.05;
            //hiLim = expected + expected * 0.05;
            //if(fvPoint == 1) {
            //    expected = 0;
            //    loLim = expected - 0.05;
            //    hiLim = expected + 0.05;
            //}
            measureDlogId += 10;
            measureDlogMsg.str("");
            measureDlogMsg << "Max Value / " << forceV[fvPoint] << "V -> 0V / sample:" << maxIdx;
            testPassed &= GenericDlog::DLog(
                /* testID   */ measureDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ max,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ measureDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
        }
        if(plotVoltageTimeDomain) {
            std::stringstream outFileName;
            std::string chanNum;                
            outFileName << dataPath << "/Ammeter_Dielectric_Absorption_falling_Voltage_FV_" << forceV[fvPoint] << "V";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(viAPins.GetNumPins()+1);
            headers[0] = "Sample";
            int i(1);
            for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++i) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);
                headers[i] = chanNum.c_str();
            }
            
            for(int x(0); x < plotLength; ++x){
                vTimeDomainPlot[0][x] = x / 2e6;
                //currentPlot[0][x] = x;
            }
              
            VI100_DcvUtil::WriteSVArray(vTimeDomainPlot, headers, outFileName.str(), "\t");                
            //int xAxisMaxTemp(xAxisMax);
            //if (xAxisMaxTemp == 0)
            //    xAxisMaxTemp = arraySize;
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(vTimeDomainPlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "Ammeter_Dielectric_Absorption " << forceV[fvPoint] << "V -> 0V";
            VI100_DcvUtil::xyPlot(
                cmd.c_str(),              // cmd
                outFileName.str().c_str(),// file name
                "Time unit (s)",          // x-axis label
                "Measure Voltage (V)",    // y-axis label
                buff.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0,                        // xMin
                plotLength,               // xMax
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
        }
        if(plotCurrentTimeDomain) {
            std::stringstream outFileName;
            std::string chanNum;                
            outFileName << dataPath << "/Ammeter_Dielectric_Absorption_falling_Current_FV_" << forceV[fvPoint] << "V";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(viAPins.GetNumPins()+1);
            headers[0] = "Sample";
            int i(1);
            for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++i) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);
                headers[i] = chanNum.c_str();
            }
            
            for(int x(0); x < plotLength; ++x){
                iTimeDomainPlot[0][x] = x / 2e6;
                //currentPlot[0][x] = x;
            }
              
            VI100_DcvUtil::WriteSVArray(iTimeDomainPlot, headers, outFileName.str(), "\t");                
            //int xAxisMaxTemp(xAxisMax);
            //if (xAxisMaxTemp == 0)
            //    xAxisMaxTemp = arraySize;
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(iTimeDomainPlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "Ammeter_Dielectric_Absorption " << forceV[fvPoint] << "V -> 0V";
            VI100_DcvUtil::xyPlot(
                cmd.c_str(),              // cmd
                outFileName.str().c_str(),// file name
                "Time unit (s)",          // x-axis label
                "Measure Current (A)",    // y-axis label
                buff.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0.0,                      // xMin
                plotLength,               // xMax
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
        }
    } // fvPoint
        
    VI.ForceV(viAPins, 0.0);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::SafeMode(viAiPins);
    //VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::DISCONNECT);
    //VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
    // Initialize
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_AmmeterDielectricAbsorption::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
