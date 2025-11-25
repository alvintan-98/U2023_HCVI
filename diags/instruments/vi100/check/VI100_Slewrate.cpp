/*************************************************************************\
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_Slewrate.cpp
//
// Purpose:
// Slew Rate test 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_Slewrate.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "UnisonDiag.h"
#include "iomanip"
#include "cmath"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace LTXC::PHX_VI100;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_Slewrate::Execute(const utl_IPinML& iPins)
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
    const double simV = 25; // Simulation data
    double startForceV = 0;
    double stopForceV = 100;
    double startPer = 0.2;
    double stopPer  = 0.8;
    // simulation data
    
    const char* dataPath = "";

    std::stringstream limitName;
    std::stringstream DlogMsg;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("StartForceV", startForceV);
    DiagSupportLib::GetCharParameter("StopForceV", stopForceV);
    DiagSupportLib::GetCharParameter("StartPer", startPer);
    DiagSupportLib::GetCharParameter("StopPer", stopPer);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Initialize the VI100
    VI.Initialize(viAPins);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.SetRailsV(viAPins, 100, 0);
    
    // For GNUplot
    int arraySize = 0;
    int numOfPins = viAPins.GetNumPins();
    FloatS2D voltagePlot(numOfPins+1, samples);
    FloatM2D measureV_pos(numOfPins+1, samples);
    FloatM2D measureV_neg(numOfPins+1, samples);
    // There are 6 BW range, 5kHz, 10Hz, 20kHz, 40kHz, 80kHz, 160kHz.
    for (int bwIdx = 0; bwIdx < 6; ++bwIdx) {
        if((selectBWRange != 0) && (VI100_DcvUtil::BWRanges[bwIdx] != selectBWRange))
            continue;   
        int setBW = VI100_DcvUtil::BWRanges[bwIdx]; // Start from 5kHz
        VI.SetBandwidth(viAPins, setBW);  
        VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r100V);
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);
        VI.SetClampsI(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
        VI.ForceV(viAPins, startForceV, stopForceV);
        VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r100V);
        VI.Gate(viAPins, VI_GATE_ON);
    #ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay*10); //30mS delay
    #endif
        VI.ClearMeasurements(viAPins);
        VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r100V, samples, UTL_VOID, 1);
        Cosmos::MicroSecDelay::wait(3000);
        VI.ForceV(viAPins, stopForceV, stopForceV);
        VI.ReadMeasureSamples(viAPins, measureV_pos, simV);

        // Capture Negative Slew
        VI.ClearMeasurements(viAPins);
        VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r100V, samples, UTL_VOID, 1);
        Cosmos::MicroSecDelay::wait(3000);
        VI.ForceV(viAPins, 0.0, stopForceV);
        VI.ReadMeasureSamples(viAPins, measureV_neg, simV);

        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        Cosmos::MicroSecDelay::wait(3000);
        for (int test(0); test < 2; ++test) {
          int pinIdx(0);
          int slot(0);
          int chan(0);
          for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            slot = (*pinItr).GetBoardSlot();
            chan = (*pinItr).GetBoardChannel() + 1;
            FloatM2D measureV_data(numOfPins+1, samples);
            if (test == 0)
              measureV_data = measureV_pos;
            else
              measureV_data = measureV_neg;
            RWFloatS1DIter meaItr = measureV_data[SITE_1][pinIdx].Begin();
            double prevVal(*meaItr);
            ++meaItr;
            if(plotTimeDomain)
              voltagePlot[pinIdx+1] = measureV_data[SITE_1][pinIdx];
            int t20Point = 0;
            int t80Point = 0;
            int itrCount = 1;
            double p20Percent = 0.0;
            double p80Percent = 0.0;
            int p20Flag = 0;
            int p80Flag = 0;
            p20Percent = startForceV + (stopForceV - startForceV) * startPer;
            p80Percent = startForceV + (stopForceV - startForceV) * stopPer;
            if (test == 1) {
              p20Percent = stopForceV - (stopForceV - startForceV) * startPer;
              p80Percent = stopForceV - (stopForceV - startForceV) * stopPer;
            }

            if (test == 0) {
              for (; !meaItr.End(); ++meaItr, ++itrCount) {

                if((*meaItr > p20Percent) && (prevVal < p20Percent) && p20Flag == 0) {
                  t20Point = itrCount;
                  p20Flag = 1;
                  if (verbose) std::cout << "Start (" << startPer*100 << "%) at sample: " << t20Point << " t20Point:" << measureV_data[SITE_1][pinIdx][t20Point] << std::endl;
                }
                if((*meaItr > p80Percent) && (prevVal < p80Percent) && p80Flag == 0) {
                  t80Point = itrCount;
                  p80Flag = 1;
                  if (verbose) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t80Point << " t80Point:" << measureV_data[SITE_1][pinIdx][t80Point] << std::endl;
                }
              }
            }
            else {
              for (; !meaItr.End(); ++meaItr, ++itrCount) {

                if((*meaItr < p20Percent) && (prevVal > p20Percent) && p20Flag == 0) {
                  t20Point = itrCount;
                  p20Flag = 1;
                  if (verbose) std::cout << "Start (" << startPer*100 << "%) at sample: " << t20Point << " t20Point:" << measureV_data[SITE_1][pinIdx][t20Point] << std::endl;
                }
                if((*meaItr < p80Percent) && (prevVal > p80Percent) && p80Flag == 0) {
                  t80Point = itrCount;
                  p80Flag = 1;
                  if (verbose) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t80Point << " t80Point:" << measureV_data[SITE_1][pinIdx][t80Point] << std::endl;
                }
              }
            }

            FloatM vTau = 0.0;
            // Calculate the voltage and current of Slew Rate
            double samplingRate = 2e6; // VI100 ADC samples at 2MHz
            double timeToCaptOneSample = 1/samplingRate;
            double tDelta = timeToCaptOneSample*(t80Point-t20Point);
            FloatM slewrateVoltage = MATH.Abs((measureV_data[SITE_1][pinIdx][t80Point]-measureV_data[SITE_1][pinIdx][t20Point])/tDelta/1000000);//V/uS

            // Calculate the Time Constant
            vTau = timeToCaptOneSample*(t80Point-t20Point)/log(stopPer/startPer);
            // Calculate the voltage and current of BandWidth
            //FloatM vBW = 1/(2*M_PI*vTau);

            if (verbose > 0) {
              std::cout << "measureV[SITE_1][pinIdx][t20Point]: " << measureV_data[SITE_1][pinIdx][t20Point] << std::endl;
              std::cout << "measureV[SITE_1][pinIdx][t80Point]: " << measureV_data[SITE_1][pinIdx][t80Point] << std::endl;
              std::cout << "tDelta: " << tDelta << std::endl;
              std::cout << "slewrateVoltage: " << slewrateVoltage << std::endl;
              double calculatedBW = 0.35/tDelta;
              std::cout << "calculatedBW (0.35/tDelta): " << calculatedBW << std::endl;
              std::cout << "vTau:" << vTau << std::endl;
            }
            limitName.str("");
            limitName << "SRV_" << setBW*0.001 << "kHz";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);
            double tolerance(0);
            limitName.str("");
            limitName << "Tolerance";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
            loLim = expected*(1-tolerance);
            hiLim = expected*(1+tolerance);

            if(VI100_DcvUtil::isSim()) {
              slewrateVoltage = expected;
            }
            int dIDlogId = 1000 + bwIdx * 100 + (test *10);            
            DlogMsg.str("");                        
            DlogMsg << "(V/us) BW: " << setBW*0.001 << "kHz Slew Rate";                    
            if (test == 0)
              DlogMsg << " Positive";
            else
              DlogMsg << " Negative";

            // SR voltage log        
            testPassed &= GenericDlog::DLog(
                dIDlogId,
                slot,
                chan,
                slewrateVoltage.GetScalarValue(),
                expected,
                loLim,  
                hiLim, 
                DCV::DLOG_SCALE_NONE, 
                DCV::DLOG_UNIT_NONE, 
                DlogMsg.str().c_str(),
                DCV::DlogDefaultPrecision,
                DCV::STDF_RATIO_LINEAR);
          }
        // For GNUplot
        arraySize = samples;
        // plot time domain
        if(plotTimeDomain) {               
            // Get VI100 SN
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    
            if (instr) {
                if (verbose) std::cout << "VI100 Info: " << (*instr) << std::endl;
            }
            else {
                std::cout << "Error: VI100 Not Found on slot " << slot 
                << ". The correct SN will not be appended to the filenames" << std::endl;
            }
            std::stringstream outFileName;
            std::string chanNum;                
            outFileName << dataPath << "/SR_BW_Voltage" << "_" << setBW*0.001 << "kHz";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(numOfPins+1);
            headers[0] = "Sample";
            for (int i = 1; i < numOfPins+1 ; ++i) {
                chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(i);
                headers[i] = chanNum.c_str();
            }
            
            for(int x(0); x < arraySize; ++x){
                voltagePlot[0][x] = x;
                //currentPlot[0][x] = x;
            }
              
            VI100_DcvUtil::WriteSVArray(voltagePlot, headers, outFileName.str(), "\t");                
            int xAxisMaxTemp(xAxisMax);
            if (xAxisMaxTemp == 0)
                xAxisMaxTemp = arraySize;
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;
    
            double yScaleMax = 110;
            double yScaleMin = -3;
            buff << "Time Domain " << " Bandwidth: " << setBW*0.001 << "kHz";
            VI100_DcvUtil::xyPlot(cmd.c_str(),
                outFileName.str().c_str(),
                "Sample",          // x-axis label
                "Measure Voltage", // y-axis label
                buff.str().c_str(),  // title
                false,            // logarithmic scale for X
                false,           // logarithmic scale for Y
                xAxisMin,
                xAxisMaxTemp,
                yScaleMin,
                yScaleMax);  
        }
        } // for test
    }
    VI.EnableAutomaticRails(viAPins);
        
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void VI100_Slewrate::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
