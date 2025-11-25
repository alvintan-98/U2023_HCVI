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
// Module: VI100_AmmeterLeakage.cpp
//
// Purpose:
// Ammeter Leakage for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_AmmeterLeakage.h"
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
#include "core/testerbus/resource/SegmentRsrcIter.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using LTXC::VI100_SUP_LIB::ClampsI;

LTXC::DCVAPI::DiagStatus VI100_AmmeterLeakage::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    bool testPassed = true;
    int verbose = 0;
    int testIdx = 0;
    int samples = 0;
    double selectBWRange = 5000;
    double iRange = 500e-9;
    bool plotRiseTime(false);
    bool plotFallTime(false);
    const char* dataPath = "";
    bool plotNoPersist   (true);
    double delay1(2000);
    double delay2(5000);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestIdx", testIdx);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("IRange", iRange);
    DiagSupportLib::GetCharParameter("PlotRiseTime", plotRiseTime);
    DiagSupportLib::GetCharParameter("PlotFallTime", plotFallTime);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("Delay1_uS", delay1);
    DiagSupportLib::GetCharParameter("Delay2_uS", delay2);
    std::cout << "delay1: " << delay1 << " delay2: " << delay2 << std::endl;
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    double forceV[7] = { 0.0, 20.0, 50.0, 80.0, 100.0, -20.0, -45.0 };

    //Initialize the VI100
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, 2048);
    for(int fvPoint=0; fvPoint<7; fvPoint++) {
        if(testIdx != 0 && (fvPoint+1) != testIdx)
            continue;
        FloatM2D measV(viAPins.GetNumPins(), samples, 0.0);
        FloatS2D riseTimePlot(viAPins.GetNumPins()+1, samples, 0.0);
        FloatS2D riseTimePlot2(viAPins.GetNumPins()+1, samples, 0.0);
        FloatS2D fallTimePlot(viAPins.GetNumPins()+1, samples, 0.0);
        FloatS2D fallTimePlot2(viAPins.GetNumPins()+1, samples, 0.0);
        VI100_DcvUtil::SafeMode(viAiPins);
        VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
    
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);
        VI.SetClampsI(viAPins, 0.005, -0.005);

        if(plotRiseTime) {
            VI.ClearMeasurements(viAPins);
            VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 1);
        }
        VI.ForceV(viAPins, forceV[fvPoint]);
        VI.Gate(viAPins, VI_GATE_ON);
        VI.Wait(viAPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(delay1);
#endif
        FloatM1D measureIOther(viAiPins.GetNumPins());
        FloatM1D measureITotal(viAiPins.GetNumPins());
        FloatM1D measureISwitch(viAiPins.GetNumPins());
        FloatM1D measureV1(viAiPins.GetNumPins());
        FloatM1D measureV2(viAiPins.GetNumPins());
        FloatM1D measureV3(viAiPins.GetNumPins());
        FloatM simM = (float) 0.0;

        if(plotRiseTime){
          VI.ReadMeasureSamples(viAPins, measV, simM);
          VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/RampUp_SwitchesConnected.csv");
          int pinIdx(0);
          for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            riseTimePlot[pinIdx+1] = measV[SITE_1][pinIdx];
          }
        }
        VI.SetMeasureSamples(viAPins, samples);
        VI.MeasureIAverage(viAPins, measureIOther, simM);
        VI.MeasureVAverage(viAPins, measureV1, simM);
    
        //measureIOther[SITE_1] = measureIOther[SITE_1] * 10.133 / 1010000;
        measureIOther[SITE_1] = measureIOther[SITE_1] * 101.033 / 1010000;
        double expected(0.0);
        double loLim(0.0);
        double hiLim(0.0);
        loLim = -10e-9;
        hiLim = 10e-9;
        if (VI100_DcvUtil::isSim())
            measureIOther[SITE_1] = expected;
        int measureDlogId = 1000 * fvPoint;
        std::stringstream measureDlogMsg;
        measureDlogMsg << "I other / ADC MI " << std::setprecision(1) << Cosmos::AmperageValue(iRange) << " / FV = " << forceV[fvPoint];;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ measureIOther[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
    
        expected = forceV[fvPoint];
        loLim = expected - 0.5;
        hiLim = expected + 0.5;
        if (VI100_DcvUtil::isSim())
            measureV1[SITE_1] = expected;
        measureDlogMsg.str("");
        measureDlogMsg << "V1 / ADC MV / FV = " << forceV[fvPoint];
        measureDlogId += 10;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ measureV1[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
        
        VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500nA);
        Cosmos::MicroSecDelay::wait(delay2);
        VI.MeasureIAverage(viAPins, measureITotal, simM);
        VI.MeasureVAverage(viAPins, measureV2, simM);
    
        expected = 0;
        loLim = -10e-9;
        hiLim = 10e-9;
        if (VI100_DcvUtil::isSim())
            measureITotal[SITE_1] = expected;
        measureDlogMsg.str("");
        measureDlogMsg << "I total / ADC MI " << std::setprecision(1) << Cosmos::AmperageValue(iRange) << " / FV = " << forceV[fvPoint];
        measureDlogId += 10;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ measureITotal[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
        
        expected = forceV[fvPoint];
        loLim = expected - 0.5;
        hiLim = expected + 0.5;
        if (VI100_DcvUtil::isSim())
            measureV2[SITE_1] = expected;
        measureDlogMsg.str("");
        measureDlogMsg << "V2 / ADC MV / FV = " << forceV[fvPoint];
        measureDlogId += 10;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ measureV2[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
        
        FloatM1D iLeakage(viAiPins.GetNumPins());
        iLeakage = measureITotal - measureIOther;
        expected = 0;
        loLim = -10e-9;
        hiLim = 10e-9;
        if (VI100_DcvUtil::isSim())
            measureITotal[SITE_1] = expected;
        measureDlogMsg.str("");
        measureDlogMsg << "I leakage = I total - I other (DUT Relays Close)" << " / FV = " << forceV[fvPoint];;
        measureDlogId += 10;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ iLeakage[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);

        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);
        VI.SetClampsI(viAPins, 0.005, -0.005);
        
        if(plotFallTime) {
            VI.ClearMeasurements(viAPins);
            VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 1);
        }
        
        VI.ForceV(viAPins, 0.0);
        
        if(plotFallTime){
            VI.ReadMeasureSamples(viAPins, measV, simM);
            VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/RampDown_SwitchesConnected.csv");
            int pinIdx(0);
            for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
              fallTimePlot[pinIdx+1] = measV[SITE_1][pinIdx];
            }
        }

        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        Cosmos::MicroSecDelay::wait(delay1);
        VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::DISCONNECT);
        VI.ForceV(viAPins, forceV[fvPoint]);
        if(plotRiseTime) {
          VI.ClearMeasurements(viAPins);
          VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 1);
        }

        VI.Gate(viAPins, VI_GATE_ON);
        VI.Wait(viAPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(delay1);
#endif
        if(plotRiseTime){
          VI.ReadMeasureSamples(viAPins, measV, simM);
          VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/RampUp_SwitchesDisconnected.csv");
          int pinIdx(0);
          for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            riseTimePlot2[pinIdx+1] = measV[SITE_1][pinIdx];
          }
        }
        VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500nA);
        Cosmos::MicroSecDelay::wait(delay2);
        VI.MeasureIAverage(viAPins, measureISwitch, simM);
        VI.MeasureVAverage(viAPins, measureV3, simM);
        
        FloatM1D iSwitch(viAiPins.GetNumPins());
        iSwitch = measureISwitch - measureIOther;
        
        expected = 0;
        loLim = -10e-9;
        hiLim = 10e-9;
        if (VI100_DcvUtil::isSim())
            measureISwitch[SITE_1] = expected;
        measureDlogMsg.str("");
        measureDlogMsg << "I leakage = I switch - I other (DUT Relays Open)" << " / FV = " << forceV[fvPoint];;
        measureDlogId += 10;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ iSwitch[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
        
        expected = forceV[fvPoint];
        loLim = expected - 0.5;
        hiLim = expected + 0.5;
        if (VI100_DcvUtil::isSim())
            measureV3[SITE_1] = expected;
        measureDlogMsg.str("");
        measureDlogMsg << "V3 / ADC MV / FV = " << forceV[fvPoint];
        measureDlogId += 10;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ measureDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ measureV3[SITE_1],
            /* expected  */ expected,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ measureDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
        
        if(plotFallTime) {
          VI.ClearMeasurements(viAPins);
          VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 1);
        }
        VI.ForceV(viAPins, 0.0);
        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        if(plotFallTime){
          VI.ReadMeasureSamples(viAPins, measV, simM);
          VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/RampDown_SwitchesDisconnected.csv");
          int pinIdx(0);
          for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            fallTimePlot2[pinIdx+1] = measV[SITE_1][pinIdx];
          }
        }
        
        int arraySize = samples;
        // plot rise time
        if(plotRiseTime && fvPoint > 0) {
            std::stringstream outFileName;
            std::stringstream outFileName2;
            std::string chanNum;                
            outFileName << dataPath << "/RiseTime_SwitchesConnected" << forceV[fvPoint] << "V";
            outFileName2 << dataPath << "/RiseTime_SwitchesDisconnected" << forceV[fvPoint] << "V";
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
            
            for(int x(0); x < arraySize; ++x){
                riseTimePlot[0][x] = x / 2e6;
                riseTimePlot2[0][x] = x / 2e6;
            }
              
            VI100_DcvUtil::WriteSVArray(riseTimePlot, headers, outFileName.str(), "\t");                
            VI100_DcvUtil::WriteSVArray(riseTimePlot2, headers, outFileName2.str(), "\t");                
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(riseTimePlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "Rise Time Switches Connected";
            VI100_DcvUtil::xyPlot(
                cmd.c_str(),              // cmd
                outFileName.str().c_str(),// file name
                "Time unit (s)",         // x-axis label
                "Measure Voltage",        // y-axis label
                buff.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0.0,                      // xMin
                samples, // xMax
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
                        
            std::string cmd2 = VI100_DcvUtil::composePlotCmd(riseTimePlot2, outFileName2.str(), 0 /*lines*/, headers);
            std::ostringstream buff2;
            buff2 << "Rise Time Switches Disconnected";
            VI100_DcvUtil::xyPlot(
                cmd2.c_str(),              // cmd
                outFileName2.str().c_str(),// file name
                "Time unit (s)",         // x-axis label
                "Measure Voltage",        // y-axis label
                buff2.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0.0,                      // xMin
                samples, // xMax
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

        // plot fall time
        if(plotFallTime && fvPoint > 0) {
            std::stringstream outFileName;
            std::stringstream outFileName2;
            std::string chanNum;                
            outFileName << dataPath << "/FallTime_SwitchesConnected_" << forceV[fvPoint] << "V";
            outFileName2 << dataPath << "/FallTime_SwitchesDisconnected_" << forceV[fvPoint] << "V";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(viAPins.GetNumPins()+1);
            headers[0] = "Sample";
            //for (int i = 1; i < viAPins.GetNumPins()+1 ; ++i) 
            int i(1);
            for (utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++i) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);
                headers[i] = chanNum.c_str();
            }
            
            for(int x(0); x < arraySize; ++x){
                fallTimePlot[0][x] = x / 2e6;
                fallTimePlot2[0][x] = x / 2e6;
            }
              
            VI100_DcvUtil::WriteSVArray(fallTimePlot, headers, outFileName.str(), "\t");                
            VI100_DcvUtil::WriteSVArray(fallTimePlot2, headers, outFileName2.str(), "\t");                
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(fallTimePlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
            buff << "Fall Time Switches Connected";
            VI100_DcvUtil::xyPlot(
                cmd.c_str(),              // cmd
                outFileName.str().c_str(),// file name
                "Time unit (s)",         // x-axis label
                "Measure Voltage",        // y-axis label
                buff.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0.0,                      // xMin
                samples, // xMax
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

            std::string cmd2 = VI100_DcvUtil::composePlotCmd(fallTimePlot2, outFileName2.str(), 0 /*lines*/, headers);
            std::ostringstream buff2;
            buff2 << "Fall Time Switches Disconnected";
            VI100_DcvUtil::xyPlot(
                cmd2.c_str(),              // cmd
                outFileName2.str().c_str(),// file name
                "Time unit (s)",         // x-axis label
                "Measure Voltage",        // y-axis label
                buff2.str().c_str(),       // title
                false,                    // logarithmic scale for X
                false,                    // logarithmic scale for Y
                0.0,                      // xMin
                samples, // xMax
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
    }
    // Initialize the DMM
    VI.Initialize(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_AmmeterLeakage::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
