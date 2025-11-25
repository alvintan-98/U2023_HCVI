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
// Module: VI100_Bandwidth.cpp
//
// Purpose:
// Bandwidth test 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_Bandwidth.h"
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
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace LTXC::PHX_VI100;
using namespace LTXC::Core;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_Bandwidth::Execute(const utl_IPinML& iPins)
{    
    PinML viRev3Pins;

    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());    
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    // Bandwidth Check should be skipped on baords lower than rev03 (32-chan) and rev06 (16-chan)
    for (Core::SlotRsrcIter slotItr(allPinsRsrc); !slotItr.atEnd(); ++slotItr) {
      int slotId = slotItr.getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
      if (instr) {
        int variationId = std::stoul (instr->getId().variationId(), nullptr, 0);
        if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) {                    
          if (variationId >= 6) {//PHX_VI100::MINIMUM_NEW_VI100_16_VARIATION_ID
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
              int pgid = (utl_PinSRec::Lookup((*rItr).getFirstResourceItem())).GetPgid();
              UTL::PinML tmpPinML = UTL_GetPinMLFromPgid(pgid);
              viRev3Pins += tmpPinML;
              //std::cout << "viRev3Pins: " << viRev3Pins << std::endl;
            }
          }
        }
        else if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) {
          if (variationId >= 3) {//PHX_VI100::MINIMUM_NEW_VI100_32_VARIATION_ID
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
              int pgid = (utl_PinSRec::Lookup((*rItr).getFirstResourceItem())).GetPgid();
              UTL::PinML tmpPinML = UTL_GetPinMLFromPgid(pgid);
              viRev3Pins += tmpPinML;
              //std::cout << "viRev3Pins: " << viRev3Pins << std::endl;
            }
          }
        }
      }
    }
    utl_IPinML viRev3iPins = UTL_GetInternalPinML(viRev3Pins);

    PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(viRev3iPins, viAPins, viAiPins);

    bool useSetupFI(false);
    bool useSetupFV(false);
    bool runFV(false);
    bool runFI(false);
    bool testPassed = true;
    bool plotTimeDomain = false;
    int verbose = 0;
    int capSamples = 0;
    int selectBWRange = 0;    
    double expected = 0.0;
    double hiLim = 0.0;
    double loLim = 0.0;
    double xAxisMax(20000); // 0 means all samples
    double xAxisMin(0);
    const double simV = 0.25; // Simulation data
    double pForceI = 0.005;
    double nForceI = -0.005;
    double pForceV = 0.250;
    double nForceV = -0.250;
    double startPer = 0.1;
    double stopPer  = 0.9;
    double iRange = VI100_DcvUtil::r5mA;
    double vRange = VI100_DcvUtil::r2p5V;
    double rLoad = VI100_DcvUtil::rP5ohm;
    int avgs(1);
    
    double FV_rLoad = 0;
    double FV_vRange = VI100_DcvUtil::r2p5V;
    int FV_avgs(1);
    double mvRange(VI100_DcvUtil::r1p25V);
    // FI Mode                5kHz  10kHz 20kHz 40kHz 80kHz 160kHz 320kHz 640kHz
    double rLoadSelect[8] = { 100,  100,  1000, 1000, 1000, 10000, 10000, 10000 };
    double vRangeSelect[8] ={ 1.25, 1.25, 1.25, 1.25, 1.25, 10,    10,    10 };
    
    // FV Mode                5kHz  10kHz 20kHz 40kHz 80kHz 160kHz 
    double rLoadSelectFV[6] = { 0,    0,    0,    100,  100,  100 };
    const char* dataPath = "";   

    std::stringstream limitName;
    std::stringstream DlogMsg;  

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("BWSamples", capSamples);
    DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("pForceI", pForceI);
    DiagSupportLib::GetCharParameter("nForceI", nForceI);
    DiagSupportLib::GetCharParameter("iRange", iRange);
    DiagSupportLib::GetCharParameter("startPer", startPer);
    DiagSupportLib::GetCharParameter("stopPer", stopPer);
    DiagSupportLib::GetCharParameter("UseSetupFI", runFI);
    DiagSupportLib::GetCharParameter("UseSetupFV", runFV);
    DiagSupportLib::GetCharParameter("FI_RLoad", rLoad);
    DiagSupportLib::GetCharParameter("FI_Avgs", avgs);
    DiagSupportLib::GetCharParameter("FI_vRange", vRange);
    DiagSupportLib::GetCharParameter("FV_RLoad", FV_rLoad);
    DiagSupportLib::GetCharParameter("FV_Avgs", FV_avgs);
    DiagSupportLib::GetCharParameter("FV_vRange", FV_vRange);
    DiagSupportLib::GetCharParameter("FV_pForceV", pForceV);
    DiagSupportLib::GetCharParameter("FV_nForceV", nForceV);
    DiagSupportLib::GetCharParameter("MVRange", mvRange);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);   
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    VI.Initialize(viAPins);

    // Setup 1 FV: FV -250mV to 250mV, loopback, no-load
    // Setup 2: FI -1mA to 1mA, 100/1k/10Kohm loads, 1 averages per sample
    for (int setup(0); setup < 2; ++setup) {
      bool connectRload(false);
      double loadRes(0);
      double rangeV(VI100_DcvUtil::r2p5V);

      if (setup == 0 && runFV) {
        useSetupFV = true;
        useSetupFI = false;
        avgs = FV_avgs;
      }
      else if (setup == 1 && runFI) {
        useSetupFV = false;
        useSetupFI = true;
        connectRload = true;
      }
      else
        continue;

    capSamples =  capSamples/avgs;
    // For GNUplot
    int arraySize = 0;
    int numOfPins = viAPins.GetNumPins();                

    FloatS2D voltagePlot(numOfPins+1, capSamples);
    FloatS2D currentPlot(numOfPins+1, capSamples);    
    // There are 8 BW range, 5kHz, 10Hz, 20kHz, 40kHz, 80kHz, 160kHz, 320kHz, 640kHz.
    for (int bwIdx = 0; bwIdx < 8; ++bwIdx) {
        if (viAiPins.GetNumPins() == 0)
          continue;
        if((selectBWRange != 0) && (VI100_DcvUtil::BWRanges[bwIdx] != selectBWRange))
            continue;   

        if (mvRange == 0 && bwIdx < 5)
          mvRange = 1.25;
        else 
          mvRange = vRangeSelect[bwIdx];

        // FV has a mx BW of 160kHz
        if (useSetupFV){
          if (FV_rLoad == 0)
            loadRes = rLoadSelectFV[bwIdx];
          else
            loadRes = FV_rLoad;;

          rangeV = FV_vRange;          
          if (VI100_DcvUtil::BWRanges[bwIdx] > 160e3)
            continue;
          
          if(loadRes != 0)           
            connectRload = true;
          else
            connectRload = false;

          if(loadRes == -1)
            connectRload = false;
        }
        if (useSetupFI) {
          loadRes = rLoad;
          rangeV = vRange;
          if(loadRes == 0)
            loadRes = rLoadSelect[bwIdx];
          if(rangeV == 0)
            rangeV = vRangeSelect[bwIdx];
        }

        int setBW = VI100_DcvUtil::BWRanges[bwIdx]; // Start from 5kHz
        int t10Point = 0;
        int t90Point = 0;        

        VI.SetClampsV(viAPins, 1.25, -1.25);
        FloatS1D recordSlot(numOfPins);
        FloatS1D recordChan(numOfPins);
        int totalPinIdx(0);
        for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
          PinML meaPin;
          utl_IPinML meaiPin;
          VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, meaPin, meaiPin, pin);
          if(meaPin.GetNumPins() == 0)
            continue;

          VI100_DcvUtil::SafeMode(meaiPin);
          // 1. Connect HF_CAL, HS_CAL, LS_CAL
          if (connectRload) {           
            VI100_DcvUtil::ConnectChannelSwitches(meaiPin, VI100_DcvUtil::HF_CAL| VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(meaiPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectVI100CalResistor(meaiPin, loadRes, VI100_DcvUtil::CONNECT);
          }              

          // Turn down source before switching BW
          VI.SetMeasureVRange(meaPin, mvRange);
          if (useSetupFI) {
            double clamps = 4 * nForceI * loadRes;
            VI.SetMeasureVRange(meaPin, fabs(clamps));
            VI.Force(meaPin, VI_FORCE_I, 0.0, iRange, fabs(clamps), fabs(clamps), -fabs(clamps), UTL_VOID);
          }
          VI.SetBandwidth(meaPin, setBW);                        
          VI.SetClampsV(meaPin, 1.25, -1.25);
          VI.SetMeasureVRange(meaPin, mvRange);
          VI.SetClampsV(meaPin, mvRange, -mvRange);

          if (useSetupFI){          
            VI.ForceI(meaPin, nForceI, iRange);
          }
          else {
            VI.Force(meaPin, VI_FORCE_V, nForceV, rangeV, iRange, iRange, -iRange, UTL_VOID);
          }
          VI.Gate(meaPin, VI_GATE_ON);
          VI.ClearMeasurements(meaPin);
#ifdef DEBUG_DELAY
          Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif 
          VI.SetMeasureVRange(meaPin, mvRange);
          // 6. Start a measurement   
          VI.StartMeasure(meaPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, mvRange, capSamples, UTL_VOID, avgs);                                                           
          // 5. Step the FI or FV                         
          if (useSetupFI)
            VI.ForceI(meaPin, pForceI, iRange);
          else 
            VI.ForceV(meaPin, pForceV, rangeV);

          int numPins = meaPin.GetNumPins();
          FloatM2D capVIResult(numPins,capSamples*2); // include voltage and current
          VI.ReadMeasureSamples(meaPin, capVIResult, simV); // Read all samples 

          int pinIdx = 0;        
          for(utl_IPinMLIter pinItr = meaiPin.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            
            recordSlot[totalPinIdx] = slot;
            recordChan[totalPinIdx] = chan;

            FloatM1D meaVResult(capSamples);
            FloatM1D meaIResult(capSamples);
            FloatM1D meaResult(capSamples);

            VP.Pick(capVIResult[pinIdx], 0, 2, meaVResult, 0, 1, capSamples);
            VP.Pick(capVIResult[pinIdx], 1, 2, meaIResult, 0, 1, capSamples);            

            // For GNUplot          
            arraySize = meaVResult.GetSize();
            if(plotTimeDomain) {
              voltagePlot[totalPinIdx+1] = meaVResult[SITE_1];
              currentPlot[totalPinIdx+1] = meaIResult[SITE_1];
            }

            FloatM dwTempV = 0.0;
            int itrCount = 1;
            double p10Percent = 0.0;
            double p90Percent = 0.0;
            int p10Flag = 0;
            int p90Flag = 0;
            double pForce = pForceI;
            double nForce = nForceI;
            meaResult = meaIResult;

            if (useSetupFV){
              pForce = pForceV;
              nForce = nForceV;
              meaResult = meaVResult;
            }

            RWFloatS1DIter meaItr = meaResult[SITE_1].Begin();
            double prevVal(*meaItr);
            ++meaItr;
            p10Percent = nForce + (pForce - nForce) * startPer;
            p90Percent = nForce + (pForce - nForce) * stopPer;
            for (; !meaItr.End(); ++meaItr, ++itrCount) {
              if((*meaItr > p10Percent) && (prevVal < p10Percent) && p10Flag == 0) {
                t10Point = itrCount;
                p10Flag = 1;
                if (verbose) std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << meaResult[SITE_1][t10Point] << std::endl;
              }
              if((*meaItr > p90Percent) && (prevVal < p90Percent) && p90Flag == 0) {
                t90Point = itrCount;
                p90Flag = 1;
                if (verbose) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << meaResult[SITE_1][t90Point] << std::endl;
              }       
            }

            if (t90Point == t10Point)
              ++t90Point;

            // Get voltage at the 10% and 90% points
            FloatM vt10pct = meaVResult[SITE_1][t10Point];
            FloatM vt90pct = meaVResult[SITE_1][t90Point];
            //FloatM vDt = vt90pct - vt10pct;            
            // Get current at the 10% and 90% points
            FloatM it10pct = meaIResult[SITE_1][t10Point];
            FloatM it90pct = meaIResult[SITE_1][t90Point];
            //FloatM iDt = it90pct - it10pct;
            FloatM vTau = 0.0;
            FloatM iTau = 0.0;                        

            // Calculate the voltage and current of Slew Rate
            double samplingRate = 2e6; // VI100 ADC samples at 2MHz
            double timeToCaptOneSample = 1 / samplingRate;             
            double tDelta = timeToCaptOneSample*(t90Point-t10Point)*avgs;
            FloatM slewRateVoltage = (meaVResult[SITE_1][t90Point]-meaVResult[SITE_1][t10Point])/tDelta/1000000;//V/uS
            FloatM slewRateCurrent = (meaIResult[SITE_1][t90Point]-meaIResult[SITE_1][t10Point])/tDelta/1000000; //A/uS

            // Calculate the Time Constant
            vTau = tDelta/log(stopPer/startPer);
            iTau = vTau;
            //std::cout << "t90Point: " << t90Point << ", t10Point: " << t10Point << std::endl;

            // Calculate the voltage and current of BandWidth
            FloatM vBW = 1/(2*M_PI*vTau);
            FloatM iBW = 1/(2*M_PI*iTau);  

            if (verbose > 0) {
              std::cout << "\n\tmeaIResult[SITE_1][t90Point]: " << meaIResult[SITE_1][t90Point] << std::endl;
              std::cout << "\tmeaIResult[SITE_1][t10Point]: " << meaIResult[SITE_1][t10Point] << std::endl;
              std::cout << "\tmeaVResult[SITE_1][t90Point]: " << meaVResult[SITE_1][t90Point] << std::endl;
              std::cout << "\tmeaVResult[SITE_1][t10Point]: " << meaVResult[SITE_1][t10Point] << std::endl;
              std::cout << "\ttDelta: " << tDelta << std::endl;
              std::cout << "\tslewRateVoltage: " << slewRateVoltage << std::endl;
              std::cout << "\tslewRateCurrent: " << slewRateCurrent << std::endl;
              double calculatedBW = 0.35/tDelta;
              std::cout << "\tcalculatedBW (0.35/tDelta): " << calculatedBW << std::endl;
              std::cout << "\tiTau:" << iTau << std::endl;
            }
            int limitVersion(0);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
              int variationId = std::stoul (instr->getId().variationId(), nullptr, 0);
              if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) {                    
                if (variationId >= PHX_VI100::MINIMUM_NEW_VI100_16_VARIATION_ID)
                  limitVersion = 1;
              }
              else if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) {
                if (variationId >= PHX_VI100::MINIMUM_NEW_VI100_32_VARIATION_ID)
                  limitVersion = 1;
              }
            }

            int dIDlogId = (bwIdx*100)+1000;            
            limitName.str("");
            DlogMsg.str("");
            limitName << "VBW_BW" << setBW*0.001 << "kHz";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0); 
            double tolerance(0.0);
            limitName.str("");
            limitName << "Tolerance";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
            //expected = expected * 1000;
            //loLim = expected*(1-tolerance);
            //hiLim = expected*(1+tolerance);

            dIDlogId = (bwIdx * 100) + 5000;
            if (useSetupFI) dIDlogId += 5000;
            if (!useSetupFV) DlogMsg << "FI ";
            else DlogMsg << "FV ";
            DlogMsg << "BW: " << setBW*0.001 << "kHz ";
            if (connectRload) DlogMsg << "Load Resistor:" << loadRes << "ohms Bandwidth";

            if (useSetupFV) {
              limitName.str("");
              if (VI100_DcvUtil::BWRanges[bwIdx] == 160e3)
                limitName << "FV_BW_" << setBW*0.001 << "kHz_" << limitVersion;
              else
                limitName << "FV_BW_" << setBW*0.001 << "kHz";              

              double senseRes = 100.99;
              if (iRange == VI100_DcvUtil::r500uA)//500e-6
                senseRes = 1.0099e3;
              else if(iRange == VI100_DcvUtil::r50mA)//50e-3
                senseRes = 10;
              else if(iRange == VI100_DcvUtil::r50uA)//50e-6
                senseRes = 10e3;
              else if(iRange == VI100_DcvUtil::r5uA)//5e-6
                senseRes = 100e3;
              else if(iRange == VI100_DcvUtil::r500nA)//500e-9
                senseRes = 1e6;
              if (verbose) std::cout << "senseRes: " << senseRes << std::endl;
              double bandwidthBasedGain = (loadRes + senseRes)/loadRes;
              if (!connectRload)
                bandwidthBasedGain = 1;

              vBW *= bandwidthBasedGain;

              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);
              loLim = expected*(1-tolerance);
              hiLim = expected*(1+tolerance);
              if(setBW == VI100_DcvUtil::BW160k)
                loLim = 135000;
            }
            else if (useSetupFI) {
              // 100.99 is the sense resistor at 5mA range
              double senseRes = 100.99;
              double bandwidthBasedGain = (loadRes + senseRes)/senseRes;
              vBW *= bandwidthBasedGain;
              limitName.str("");
              limitName << "FI_BW_" << setBW*0.001 << "kHz";              
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);
              //expected = (VI100_DcvUtil::BWRanges[bwIdx] * 101/(101+rLoad)) * bandwidthBasedGain;
              loLim = expected*(1-tolerance);
              hiLim = expected*(1+tolerance);
            }

            if(VI100_DcvUtil::isSim()){
              vBW = expected;
            }

            // Bandwidth log, vBW
            testPassed &= GenericDlog::DLog(
                dIDlogId, 
                slot, 
                chan, 
                vBW.GetScalarValue(),                                     
                expected,
                loLim,  
                hiLim, 
                DCV::DLOG_SCALE_KILO, 
                DCV::DLOG_UNIT_HZ, 
                DlogMsg.str().c_str(),
                DCV::DlogDefaultPrecision,
                DCV::STDF_RATIO_LINEAR);
            totalPinIdx++;
          } // pinIter
            
            if (!useSetupFV)            
              VI.ForceI(viAPins, 0.0, iRange);
            else
              VI.ForceV(viAPins, 0.0);
            VI.Gate(meaPin, VI_GATE_OFF_LOZ);        
            VI.SetBandwidth(meaPin, VI100_DcvUtil::BW5k);
            VI.SetClampsV(meaPin, 1.25, -1.25);//work-around, wait for driver team update
            
            VI100_DcvUtil::SafeMode(meaiPin);
            if (connectRload){           
              VI100_DcvUtil::ConnectChannelSwitches(meaiPin, VI100_DcvUtil::HF_CAL| VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
              VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            }
            
        } // pinItr        
        if (connectRload) {          
          VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::HF_CAL| VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
          // Disconnect reistor switch
          VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, loadRes, VI100_DcvUtil::DISCONNECT);
          // Connect the Local Kelvin
          VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        }

        
        // plot time domain
        if(plotTimeDomain) {               
          const Core::Resource gRsrc(viAiPins.GetFilteredTesterBusResource());
          //int slot = gRsrc.getFirstResourceItem().getSlotId();                            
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
            outFileName << dataPath << "/SR_BW_Voltage" << "_" << setBW*0.001 << "kHz";
            //std::cout << outFileName.str() << std::endl;
            StringS1D headers(numOfPins+1);
            headers[0] = "Sample";

            int chanOffset(1);
            for (int pinIdx = 0; pinIdx < recordSlot.GetSize(); ++pinIdx) {
              int slot = recordSlot[pinIdx];
              int chan = recordChan[pinIdx];
              chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);
              headers[pinIdx+chanOffset] = chanNum.c_str();
            }
            
            for(int x(0); x < arraySize; ++x){
                voltagePlot[0][x] = x;
                currentPlot[0][x] = x;
            }
              
            VI100_DcvUtil::WriteSVArray(voltagePlot, headers, outFileName.str(), "\t");                
            int xAxisMaxTemp(xAxisMax);
            if (xAxisMaxTemp == 0)
                xAxisMaxTemp = arraySize;
      
            std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlot, outFileName.str(), 0 /*lines*/, headers);
            std::ostringstream buff;

            double yScaleMax = (pForceI*loadRes) * 10.50;
            double yScaleMin = (nForceI*loadRes) * 10.50;
            buff << "Time Domain " << " BandWidth: " << setBW*0.001 << "kHz";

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
                yScaleMax,
                "",
                false,
                0,
                0,
                true,
                true);

            outFileName.str("");
            outFileName << dataPath << "/SR_BW_SN_Current" << "_" << setBW*0.001 << "kHz";  
            VI100_DcvUtil::WriteSVArray(currentPlot, headers, outFileName.str(), "\t");                
            xAxisMaxTemp = xAxisMax;
            if (xAxisMaxTemp == 0)
                xAxisMaxTemp = arraySize;
                
            cmd.clear();
            cmd = VI100_DcvUtil::composePlotCmd(currentPlot, outFileName.str(), 0 /*lines*/, headers);

            yScaleMax = pForceI * 1.20;
            yScaleMin = nForceI * 1.20;
            if (!useSetupFV) {
              VI100_DcvUtil::xyPlot(cmd.c_str(),
                  outFileName.str().c_str(),
                  "Sample",          // x-axis label
                  "Measure Current", // y-axis label
                  buff.str().c_str(),  // title
                  false,            // logarithmic scale for X
                  false,           // logarithmic scale for Y
                  xAxisMin,
                  xAxisMaxTemp,
                  yScaleMin,
                  yScaleMax,
                  "",
                  false,
                  0,
                  0,
                  true,
                  true);  
            }
        }        

    } // BW range loop
    
    VI.EnableAutomaticRails(viAPins);
    } //setup loop
    VI.Initialize(viAPins);
        
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void VI100_Bandwidth::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;
  PinML viAPins;
  utl_IPinML viAiPins;
  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

  VI.SetBandwidth(viAPins, 5000);                            
  VI100_DcvUtil::ConnectVI100CalResistor(iPins, 0.5, VI100_DcvUtil::DISCONNECT);

}
