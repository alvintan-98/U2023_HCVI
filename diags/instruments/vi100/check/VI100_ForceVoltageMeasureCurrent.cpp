/*************************************************************************\
* (c) Copyright 2021-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageMeasureCurrent.cpp
//
// Purpose:
// Force Voltage Measure Current checker. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceVoltageMeasureCurrent.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"
#include "DcvMeter.h"
#include <math.h>
#include "cosmlib/numeric/EngValue.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include <iostream>     // std::cout, std::fixed
#include <iomanip>      // std::setprecision

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageMeasureCurrent::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    struct fvStruct
    {
        double forceV;
        double resistor;
        int iRangeIdx;
        int vRangeIdx;
        
        // Constructor
        fvStruct(
            double forceV,
            double resistor,
            int iRangeIdx,
            int vRangeIdx) :
        forceV(forceV),
        resistor(resistor),
        iRangeIdx(iRangeIdx),
        vRangeIdx(vRangeIdx)
        {} 
    };
    
    std::vector<fvStruct> fvStructs = {
        // forceV   resistor   iRangeIdx vRangeIdx
        //-------- ---------- ---------- ---------
        {      0.5,      1e6,         0,        0},//500nA
        {     0.55,    100e3,         1,        0},//5uA
        {      0.5,     10e3,         2,        0},//50uA
        {      0.5,      1e3,         3,        0},//500uA
        {      0.5,      100,         4,        0},//5mA
        {      0.5,       10,         5,        0},//50mA
        {      0.5,        1,         6,        0},//500mA
        {       45,    100e3,         3,        6},//500uA,45V
        {       90,      1e6,         3,        6},//500uA,100V
    };
   
    bool testPassed = true;
    int dcvMode = 0;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;
    double selectBWRange = 80e3;
    double selectBWRangeSmallRanges = 5e3;
    double forceMultiplier = 0.0;
    bool skipSmallIRanges = true;
    bool doPlots = false;
    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("SelectBWRangeSmallRanges", selectBWRangeSmallRanges);
    DiagSupportLib::GetCharParameter("ForceMultiplier", forceMultiplier);
    DiagSupportLib::GetCharParameter("SkipSmallIRanges", skipSmallIRanges);
    DiagSupportLib::GetCharParameter("DoPlots", doPlots);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());    
#if 1 // TODO: Temporarily Stick the Mux on the -02 boards
    int wData(0);
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET);
      reg.write(XADC_CSR, wData);
    }
#endif
    
    //Initialize the VI100 and DMM
    //VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    
    VI.SetClampsV(viAPins, 0.7, -0.7);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    
    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
        PinML msrPins;
        utl_IPinML msriPins;
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, msrPins, msriPins, pin);
        if(msrPins.GetNumPins() == 0)
            continue;
        // Set Irange and iClamps down to avoid potential glitches/hot-switching
        VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA); 
        VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        
        if(dcvMode == DCV::checker) {
            int numTestPoints(3);

            int tpIdx(0);
            for(auto tp : fvStructs) {
                ++tpIdx;              
                // TODO: Temporary work-around to skip ranges that glitch on MI Path
                if ((VI100_DcvUtil::FIRanges[tp.iRangeIdx] <= VI100_DcvUtil::r5uA) && skipSmallIRanges)
                  continue;

                if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRangeIdx] != selectRange))
                    continue;

                FloatM1D measureIM1D(msriPins.GetNumPins());
                FloatM1D measureVM1D(msriPins.GetNumPins());
                FloatM1D simM(msriPins.GetNumPins());
                
                double bw = selectBWRange;
                if ((VI100_DcvUtil::FIRanges[tp.iRangeIdx] <= VI100_DcvUtil::r5uA))
                  bw = selectBWRangeSmallRanges;
                VI.SetBandwidth(viAPins, bw);
                VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);                
                VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r5mA);                
                VI.SetClampsI(msrPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                Cosmos::MicroSecDelay::wait(1000);                      
                
                for(int testpoint = 0; testpoint < numTestPoints; ++testpoint) {
                    double forceV = tp.forceV - tp.forceV * testpoint;
                    if (forceV < -45)
                      forceV = -45;
                    double expectMeasureI = forceV / tp.resistor;
                    simM = expectMeasureI;                      
                    if (testpoint == 0) {
                      //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before SetMeasureIRange", "Before Captures");
                      if (VI100_DcvUtil::MIRanges[tp.iRangeIdx] >= VI100_DcvUtil::r5mA) {
                        VI.SetMeasureIRange(msrPins, VI100_DcvUtil::MIRanges[tp.iRangeIdx]); 
                        VI.SetClampsI(msrPins, VI100_DcvUtil::MIRanges[tp.iRangeIdx], -VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                      }
                      else {
                        if(VI100_DcvUtil::MIRanges[tp.iRangeIdx] == VI100_DcvUtil::r5uA) // See SPR192277
                          VI.SetClampsI(msrPins, VI100_DcvUtil::MIRanges[tp.iRangeIdx] * 1.1, -VI100_DcvUtil::MIRanges[tp.iRangeIdx] * 1.1);
                        else
                          VI.SetClampsI(msrPins, VI100_DcvUtil::MIRanges[tp.iRangeIdx], -VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                        VI.SetMeasureIRange(msrPins, VI100_DcvUtil::MIRanges[tp.iRangeIdx]); 
                      }
                    }
                    //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before Captures", "Before Captures");
                    if(doPlots) {
                      VI.ClearMeasurements(msrPins);                    
                      VI.StartMeasure(msrPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVRanges[tp.vRangeIdx], samples, UTL_VOID, 1);
                      Cosmos::MicroSecDelay::wait(1000);                      
                    }
                    VI.ForceV(msrPins,forceV);
                    VI.SetMeasureVRange(msrPins, VI100_DcvUtil::MVRanges[tp.vRangeIdx]);                    
                    VI.Gate(msrPins, VI_GATE_ON);
                    
                    double delay(VI100_DcvUtil::measDelay*2);
                    if ((VI100_DcvUtil::FIRanges[tp.iRangeIdx] <= VI100_DcvUtil::r500nA))
                      delay = VI100_DcvUtil::measDelay *10;
                    Cosmos::MicroSecDelay::wait(delay);
            
                   int arraySize = samples;
                   int numOfPins = msrPins.GetNumPins();
                   FloatS2D voltagePlot(numOfPins+1, samples);
                   FloatS2D currentPlot(numOfPins+1, samples);
                   FloatM2D capVIResult(numOfPins,samples*2); // include voltage and current
                   const double simV = 0.25; // Simulation data                    
                   if(doPlots) {               
                     VI.ReadMeasureSamples(msrPins, capVIResult, simV); // Read all samples 
                     int pinIdx = 0;        
                     for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                       FloatM1D meaVResult(samples);
                       FloatM1D meaIResult(samples);
                       FloatM1D meaResult(samples);

                       VP.Pick(capVIResult[pinIdx], 0, 2, meaVResult, 0, 1, samples);
                       VP.Pick(capVIResult[pinIdx], 1, 2, meaIResult, 0, 1, samples);            

                       // For GNUplot          
                       arraySize = meaVResult.GetSize();

                       voltagePlot[pinIdx+1] = meaVResult[SITE_1];
                       currentPlot[pinIdx+1] = meaIResult[SITE_1];
                     }
                   }
                   // plot time domain
                   if(doPlots) {               
                     const Core::Resource gRsrc(msriPins.GetFilteredTesterBusResource());
                     int slot = gRsrc.getFirstResourceItem().getSlotId();           

                     std::stringstream outFileName;
                     std::string chanNum;                
                     outFileName << "/tmp/FVMIChk_" << VI100_DcvUtil::FIRanges[tp.iRangeIdx] << "A_MV.csv";
                     //std::cout << outFileName.str() << std::endl;
                     StringS1D headers(numOfPins+1);
                     headers[0] = "Sample";
                     int chanOffset(1);
                     for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr, ++chanOffset) {
                       int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                       chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
                       headers[chanOffset] = chanNum.c_str();
                     }

                     for(int x(0); x < arraySize; ++x){
                       voltagePlot[0][x] = x;
                       currentPlot[0][x] = x;
                     }

                     VI100_DcvUtil::WriteSVArray(voltagePlot, headers, outFileName.str(), "\t");                
                     int xAxisMaxTemp(arraySize);

                     std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlot, outFileName.str(), 0 /*lines*/, headers);
                     std::ostringstream buff;

                     buff << "Time Domain " << " FVMIChk " << VI100_DcvUtil::FIRanges[tp.iRangeIdx] << "A";

                     VI100_DcvUtil::xyPlot(cmd.c_str(),
                         outFileName.str().c_str(),
                         "Sample",          // x-axis label
                         "Measure Voltage", // y-axis label
                         buff.str().c_str(),  // title
                         false,            // logarithmic scale for X
                         false,           // logarithmic scale for Y
                         0,
                         xAxisMaxTemp,
                         0,
                         0,
                         "",
                         false,
                         0,
                         0,
                         true,
                         true);

                     outFileName.str("");
                     outFileName << "/tmp/FVMIChk_" << VI100_DcvUtil::FIRanges[tp.iRangeIdx] << "A_MI.csv";
                     VI100_DcvUtil::WriteSVArray(currentPlot, headers, outFileName.str(), "\t");                

                     cmd.clear();
                     cmd = VI100_DcvUtil::composePlotCmd(currentPlot, outFileName.str(), 0 /*lines*/, headers);

                     VI100_DcvUtil::xyPlot(cmd.c_str(),
                         outFileName.str().c_str(),
                         "Sample",          // x-axis label
                         "Measure Current", // y-axis label
                         buff.str().c_str(),  // title
                         false,            // logarithmic scale for X
                         false,           // logarithmic scale for Y
                         0,
                         xAxisMaxTemp,
                         0,
                         0,
                         "",
                         false,
                         0,
                         0,
                         true,
                         true);  
                   } // if doPlots        

                   double dummyVar(0.0);
                   double tpMIRangeExpect(expectMeasureI);
                   double tpMIRangeLoLim(0);
                   double tpMIRangeHiLim(0);
                   double tpMVRangeExpect(forceV);
                   double tpMVRangeLoLim(0);
                   double tpMVRangeHiLim(0);
                   double mvTol(0);
                   double miTol(0);
                   stringstream limitName;
                   limitName << "MvTolerance";
                   DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);

                   limitName.str("");
                   limitName << "MiTolerance";
                   DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);

                   tpMVRangeLoLim = forceV - (fabs(VI100_DcvUtil::MVRanges[tp.vRangeIdx]) * mvTol);
                   tpMVRangeHiLim = forceV + (fabs(VI100_DcvUtil::MVRanges[tp.vRangeIdx]) * mvTol);

                   tpMIRangeLoLim = expectMeasureI - (fabs(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) * miTol);
                   tpMIRangeHiLim = expectMeasureI + (fabs(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) * miTol);

                   int measureDlogId(tp.iRangeIdx * 10000 + 10000 + testpoint * 100 + 100);
                   if (tpIdx > 7)
                     measureDlogId += tpIdx;
                   std::stringstream measureDlogMsg;
                   measureDlogMsg << "Force " << forceV << "V ADC MI " << setprecision(0) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range " << setprecision(0) << Cosmos::RealValue(tp.resistor, "ohm") << " Load";

                   VI.MeasureIAverage(msrPins, measureIM1D, simM);
                   if(VI100_DcvUtil::isSim())
                     measureIM1D[SITE_1] = tpMIRangeExpect;
                   testPassed &= VI100_DcvUtil::DLog(
                       /* testID    */ measureDlogId,
                       /* utl_IPinML*/ msriPins,
                       /* FloatS1D  */ measureIM1D[SITE_1],
                       /* expected  */ tpMIRangeExpect,
                       /* loLim     */ tpMIRangeLoLim,
                       /* hiLim     */ tpMIRangeHiLim,
                       /* scaling   */ DCV::DLOG_SCALE_AUTO,
                       /* units     */ DCV::DLOG_UNIT_AMP,
                       /* comment   */ measureDlogMsg.str().c_str(),
                       /* numDigits */ DCV::DlogDefaultPrecision,
                       /*           */ DCV::STDF_RATIO_LINEAR
                       );

                   measureDlogMsg.str("");
                   measureDlogMsg << "Force " << forceV << "V ADC MV " << VI100_DcvUtil::MVRanges[tp.vRangeIdx] << "V Range " << setprecision(0)  << Cosmos::RealValue(tp.resistor, "ohm") << " Load";
                   measureDlogId += 10;
                   VI.MeasureVAverage(msrPins, measureVM1D, simM);
                   if(VI100_DcvUtil::isSim())
                     measureVM1D[SITE_1] = tpMVRangeExpect;
                   testPassed &= VI100_DcvUtil::DLog(
                       /* testID    */ measureDlogId,
                       /* utl_IPinML*/ msriPins,
                       /* FloatS1D  */ measureVM1D[SITE_1],
                       /* expected  */ tpMVRangeExpect,
                       /* loLim     */ tpMVRangeLoLim,
                       /* hiLim     */ tpMVRangeHiLim,
                       /* scaling   */ DCV::DLOG_SCALE_AUTO,
                       /* units     */ DCV::DLOG_UNIT_VOLT,
                       /* comment   */ measureDlogMsg.str().c_str(),
                       /* numDigits */ DCV::DlogDefaultPrecision,
                       /*           */ DCV::STDF_RATIO_LINEAR
                       );
                   VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                   Cosmos::MicroSecDelay::wait(3000);
                }
                VI.ForceV(msrPins,0.0);
                VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA); 
                VI.Wait(msrPins);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::DISCONNECT);
            } // for auto loop
        }
        VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(msriPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);                
    }

#if 1 // TODO: Unstick the xadc mux
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      wData = XADC_CSR_DBG_AMUX_WE;
      reg.write(XADC_CSR, wData);
    }
#endif

    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageMeasureCurrent::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
#if 1 // TODO: Unstick the xadc mux in case of abort
  UTL::PinML viAPins;
  utl_IPinML viAiPins;
  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
  Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    unsigned wData = XADC_CSR_DBG_AMUX_WE;
    reg.write(XADC_CSR, wData);
  }
#endif


}

// ---------------------------------------------------------------------------
