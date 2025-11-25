/*************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_AmmeterCompensation.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_AmmeterCompensation.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "/vobs/lc-comp/core/instrument_generic/generic/Instrument.h"
#include "UnisonDiag.h"
#include "iomanip"
#include "cmath"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace LTXC::PHX_VI100;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_AmmeterCompensation::Execute(const utl_IPinML& iPins)
{    
    PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    bool plotTimeDomain = false;
    int verbose = 0;
    int samples = 0;
    int selectBWRange = 0;
    double expected = 0.0;
    double hiLim = 0.0;
    double loLim = 0.0;
    double xAxisMax(0); // 0 means all samples
    double xAxisMin(0);
    const double simV = 0.25; // Simulation data
    double vRange = 0.0;
    double iRange = 0.0;
    double startForceV = 0;
    double stopForceV = 0.25;
    double startPer = 0.1;
    double stopPer  = 0.9;
    
    const char* dataPath = "";
    std::string AmmeterCompensationStatus[2] = {"Off", "On"};

    std::stringstream limitName;
    std::stringstream DlogMsg;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("VRange", vRange);
    DiagSupportLib::GetCharParameter("IRange", iRange);
    DiagSupportLib::GetCharParameter("StartForceV", startForceV);
    DiagSupportLib::GetCharParameter("StopForceV", stopForceV);
    DiagSupportLib::GetCharParameter("StartPer", startPer);
    DiagSupportLib::GetCharParameter("StopPer", stopPer);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    // For GNUplot
    int arraySize = 0;
            
    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
      PinML meaPin;
      utl_IPinML meaiPin;
      VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, meaPin, meaiPin, pin);
      if(meaPin.GetNumPins() == 0)
        continue;

      VI100_DcvUtil::ConnectChannelSwitches(meaiPin, VI100_DcvUtil::HF_CAL| VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

      int numOfPins = meaPin.GetNumPins();
      FloatS2D voltagePlot(numOfPins+1, samples);
      FloatM2D measureV(numOfPins+1, samples);

      VI.SetBandwidth(meaPin, selectBWRange);  
      VI.SetMeasureVRange(meaPin, vRange);
      VI.SetClampsI(meaPin, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
      VI.SetMeasureIRange(meaPin, iRange);
      VI.SetClampsI(meaPin, iRange, -iRange);

      FloatM1D ammeterOff(numOfPins);
      FloatM1D ammeterOn(numOfPins);
      FloatM1D ratio(numOfPins);
      for(int setUp = 0; setUp < 2; ++setUp) {
        if(setUp == 0)
          VI.SetAmmeterCompensation(meaPin, false); // Ammeter Compensation Off
        else
          VI.SetAmmeterCompensation(meaPin, true); // Ammeter Compensation On
        VI.ForceV(meaPin, startForceV, vRange);
        VI.SetMeasureVRange(meaPin, vRange);
        VI.Gate(meaPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif
        VI.ClearMeasurements(meaPin);
        VI.StartMeasure(meaPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, vRange, samples, UTL_VOID, 1);
        Cosmos::MicroSecDelay::wait(500); 
        VI.ForceV(meaPin, stopForceV, vRange);

        VI.ReadMeasureSamples(meaPin, measureV, simV);
        VI.ForceV(meaPin, 0, vRange);
        VI.Gate(meaPin, VI_GATE_OFF_LOZ);
        int pinIdx(0);
        int slot(0);
        int chan(0);
        for(utl_IPinMLIter pinItr = meaiPin.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          slot = (*pinItr).GetBoardSlot();
          chan = (*pinItr).GetBoardChannel() + 1;
          RWFloatS1DIter meaItr = measureV[SITE_1][pinIdx].Begin();
          double prevVal(*meaItr);
          ++meaItr;
          if(plotTimeDomain)
            voltagePlot[pinIdx+1] = measureV[SITE_1][pinIdx];
          int itrCount = 1;
          double p10Percent = 0.0;
          double p90Percent = 0.0;
          int p10Flag = 0;
          int p90Flag = 0;
          double pForce = stopForceV;
          double nForce = startForceV;
          p10Percent = nForce + (pForce - nForce) * startPer;
          p90Percent = nForce + (pForce - nForce) * stopPer;
          int t10Point = 0;
          int t90Point = 0;

          for (; !meaItr.End(); ++meaItr, ++itrCount) {
            if((*meaItr > p10Percent) && (prevVal < p10Percent) && p10Flag == 0) {
              t10Point = itrCount;
              p10Flag = 1;
              if (verbose) std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << measureV[SITE_1][pinIdx][t10Point] << std::endl;
            }
            if((*meaItr > p90Percent) && (prevVal < p90Percent) && p90Flag == 0) {
              t90Point = itrCount;
              p90Flag = 1;
              if (verbose) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << measureV[SITE_1][pinIdx][t90Point] << std::endl;
            }       
          }

          if (t90Point == t10Point)
            ++t90Point;

          // Get voltage at the 10% and 90% points
          FloatM vt10pct = measureV[SITE_1][pinIdx][t10Point];
          FloatM vt90pct = measureV[SITE_1][pinIdx][t90Point];

          FloatM vTau = 0.0;
          double samplingRate = 2e6; // VI100 ADC samples at 2MHz
          double timeToCaptOneSample = 1/samplingRate;
          double tDelta = timeToCaptOneSample*(t90Point-t10Point);

          if (setUp == 0)
            ammeterOff[SITE_1][pinIdx] = tDelta;
          else
            ammeterOn[SITE_1][pinIdx] = tDelta;

          limitName.str("");
          limitName << "SRV_" << selectBWRange*0.001 << "kHz_" << AmmeterCompensationStatus[setUp];
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);
#if 0
          double tolerance(0);
          limitName.str("");
          limitName << "Tolerance";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
          tolerance = (setUp == 0) ?  tolerance * 2 : tolerance; //Use 2 times tolerance with ammeter compensation off
          loLim = expected*(1-tolerance);
          hiLim = expected*(1+tolerance);
#endif

          int dIDlogId = 1000 * (setUp+1);
          DlogMsg.str("");
          DlogMsg << "BW: " << selectBWRange*0.001 << "kHz Rise Time / Ammeter Compensation: " << AmmeterCompensationStatus[setUp];
          if(VI100_DcvUtil::isSim()){
            tDelta = expected;
          }
          testPassed &= GenericDlog::DLog(
              dIDlogId,
              slot,
              chan,
              tDelta,
              expected,
              loLim,  
              hiLim, 
              DCV::DLOG_SCALE_AUTO, 
              DCV::DLOG_UNIT_SEC, 
              DlogMsg.str().c_str(),
              DCV::DlogDefaultPrecision,
              DCV::STDF_RATIO_LINEAR);
        }

        // For GNUplot
        arraySize = samples;
        // plot time domain
        if(plotTimeDomain) {
#if 0
          // Get VI100 SN
          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
          if (instr) {
            if (verbose) std::cout << "VI100 Info: " << (*instr) << std::endl;
          }
          else {
            std::cout << "Error: VI100 Not Found on slot " << slot 
              << ". The correct SN will not be appended to the filenames" << std::endl;
          }
#endif
          std::stringstream outFileName;
          std::string chanNum;
          outFileName << dataPath << "/SR_BW_Voltage_Compensation_" << AmmeterCompensationStatus[setUp] << "_" << selectBWRange*0.001 << "kHz";
          //std::cout << outFileName.str() << std::endl;
          StringS1D headers(numOfPins+1);
          headers[0] = "Sample";
          for (int i = 1; i < numOfPins+1 ; ++i) {
            chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(i);
            headers[i] = chanNum.c_str();
          }

          for(int x(0); x < arraySize; ++x){
            voltagePlot[0][x] = x;
          }

          VI100_DcvUtil::WriteSVArray(voltagePlot, headers, outFileName.str(), "\t");                
          int xAxisMaxTemp(xAxisMax);
          if (xAxisMaxTemp == 0)
            xAxisMaxTemp = arraySize;

          std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlot, outFileName.str(), 0 /*lines*/, headers);
          std::ostringstream buff;

          double yScaleMax = stopForceV*1.1;
          double yScaleMin = -0.5;
          buff << "Bandwidth: " << selectBWRange*0.001 << "kHz Ammeter Compensation: " << AmmeterCompensationStatus[setUp];

          VI100_DcvUtil::xyPlot(
              cmd.c_str(),              // cmd
              outFileName.str().c_str(),// file name
              "Sample",                 // x-axis label
              "Measure Voltage",        // y-axis label
              buff.str().c_str(),       // title
              false,                    // logarithmic scale for X
              false,                    // logarithmic scale for Y
              xAxisMin,                 // xMin
              xAxisMaxTemp,             // xMax
              yScaleMin,                // y1Min
              yScaleMax,                // y1Max
              "",                       // y2Label
              false,                    // nopersist
              0,                        // y2Min
              0,                        // y2Max
              true,                     // autoScaleX
              true,                     // autoscaleY1
              false,                    // autoscaleY2
              false                     // logY2
              );
        }
      }
      ratio = ammeterOn / ammeterOff;
      DiagSupportLib::GetTaskLimits("Ratio", expected, loLim, hiLim, 0.0, 0.0, 0.0);
      if(VI100_DcvUtil::isSim())
        ratio[SITE_1] = expected;
      testPassed &= VI100_DcvUtil::DLog(
          /* testID    */ 10000,
          /* utl_IPinML*/ meaiPin,
          /* FloatS1D  */ ratio[SITE_1],
          /* expected  */ expected,
          /* loLim     */ loLim,
          /* hiLim     */ hiLim,
          /* scaling   */ DCV::DLOG_SCALE_AUTO,
          /* units     */ DCV::DLOG_UNIT_NONE,
          /* comment   */ "Ratio (On/Off)",
          /* numDigits */ DCV::DlogDefaultPrecision,
          /*           */ DCV::STDF_RATIO_LINEAR);

      VI100_DcvUtil::ConnectChannelSwitches(meaiPin, VI100_DcvUtil::HF_CAL| VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);    
    }

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
        
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void VI100_AmmeterCompensation::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    VI.SetAmmeterCompensation(viAPins, false);
}
