/*************************************************************************\
* (c) Copyright 2021-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_MeasureCurrentCmrr.cpp
//
// Purpose:
// Measure Current Cmrr chk/cal/vrf.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_CommonModeTests.h"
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

LTXC::DCVAPI::DiagStatus VI100_MICmrrEngr::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    double const vrfPoints[10] = { 100, 80, 40.5, 20, 0, -10, -20, -30, -40.5, -45};
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.Initialize(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    double selectRange = 0.0;
    int numTestPoints(3);
    int samples = 0;
    double selectBWRange = 20000;
    bool disableCmrrCals(false);
    int meterType(1);
    int calInterval(0);
    std::string limName;
    bool useDefault(false);
    double startV(100);
    double stopV(-45);
    bool doPlots(true);    

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("DisableCmrrCals", disableCmrrCals);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("StartV", startV);
    DiagSupportLib::GetCharParameter("StopV", stopV);
    DiagSupportLib::GetCharParameter("PlotData", doPlots);    
    if (numTestPoints == 0){
      numTestPoints = 10;
      useDefault = true;
    }

    DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
    std::string dmmType("");
    std::string calInt("");
    if (meterType == 3458)
      dmmType = "_3458";
    else if (meterType == 34401)
      dmmType = "_34401";
    if (calInterval == 0)
      calInt = "_6months";
    else if (calInterval == 1)
      calInt = "_30days";
    else if (calInterval == 2)
      calInt = "_24hr";
    limName = calInt + dmmType;
    //std::cout << "limName = " << limName << std::endl;

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (disableCmrrCals) {
      std::cout << "MI/FI CMRR Cals disbaled\n";
      for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
          VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
          Core::HWContext::ResourcePusher push(hwc, (*sItr));
          calData.adc.miCmrrSlope.writeDefaultsToHw(hwc);
          calData.adc.miCmrrH.writeDefaultsToHw(hwc);
          calData.adc.miCmrrL.writeDefaultsToHw(hwc);
          calData.dac.fiCmrrH.writeDefaultsToHw(hwc);
          calData.dac.fiCmrrL.writeDefaultsToHw(hwc);
        }
      }
    }
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

    stringstream limitName;
    double loLim(0.0);
    double hiLim(0.0);
    double dummyVar(0.0);
    double miTol(0.0);
    double mvTol(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);

    int vRng = 6;//100V range
    FloatM1D measureVM1D(viAPins.GetNumPins());
    FloatM1D measureIM1D(viAPins.GetNumPins());
    FloatM resultM;
    FloatM simM = (float)(0.0);

    FloatM2D cmrrCalculateI(numTestPoints, viAPins.GetNumPins());
    FloatM2D cmrrCalculateV(numTestPoints, viAPins.GetNumPins());
    FloatM1D cmrrCalculateVerify(viAPins.GetNumPins());
    FloatS3D adcPlot(7, viAPins.GetNumPins()+1, numTestPoints);     
    std::stringstream measureIDlogMsg;
    std::stringstream measureVDlogMsg;
    double expectValue(0.0);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, samples);
    for(int iRng = PHX_VI100::MAX_MI_RANGES-1; iRng >= 0; --iRng) {
        if((selectRange != 0) && (VI100_DcvUtil::MIRanges[iRng] != selectRange))
            continue;
        if (VI100_DcvUtil::MIRanges[iRng] > 5e-3) {
          // Change to higher range first, then update IClamps
          VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);        
          VI.SetClampsI(viAPins, 0.015, -0.015);
        }
        else {
          // Update to smaller IClamps first, then change IRange
          VI.SetClampsI(viAPins, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);
          VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);  
        }
        
        double start(0);
        double end(0);
        for(int testpoint = 0; testpoint < numTestPoints; testpoint++) {
          double vForce(0.0);
            
          if (useDefault)
            vForce = vrfPoints[testpoint];
          else
            vForce = startV + testpoint * ((stopV - startV) / (numTestPoints - 1));
          
          if (testpoint == 0)
            start = vForce;
          if (testpoint == numTestPoints - 1)
            end = vForce;

            // Cannot force more than 45V at the 500mA range due to power restrictions
            if(VI100_DcvUtil::MIRanges[iRng] == VI100_DcvUtil::r500mA && vForce > 45) {
              if (dcvMode == DCV::calibrate)
                vForce = 40.5;
              else
                vForce = 45.0;
            }

            // Max Neg voltage is -45V for VI100
            if(vForce < -45) {
              vForce = -45;
            }

            int miCmrrDlogId((vRng * 10000) + 10000 + iRng * 100 +100 + testpoint * 10 + 11);
            int mvCmrrDlogId((vRng * 10000) + 10000 + (vRng+iRng) * 1000 +1000 + testpoint * 10 + 11);
            
            if (VI100_DcvUtil::MIRanges[iRng] > VI100_DcvUtil::r5mA)
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, 0.015, -0.015);
            else if ((VI100_DcvUtil::MIRanges[iRng] < VI100_DcvUtil::r5mA)) {
              // Ramp up in a higher current range for the smallest I Ranges
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
              Cosmos::MicroSecDelay::wait(100000);//100ms delay
              VI.SetClampsI(viAPins, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);
              VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);              
            }
            else
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);

            VI.Wait(viAPins);
            VI.Gate(viAPins, VI_GATE_ON);
            VI.Wait(viAPins);

#ifdef DEBUG_DELAY
            Cosmos::MicroSecDelay::wait(60000);//30ms delay
#endif
            VI.MeasureVAverage(viAPins, measureVM1D, simM);
            VI.MeasureIAverage(viAPins, measureIM1D, simM);

            cmrrCalculateI[SITE_1][testpoint] = measureIM1D[SITE_1];
            cmrrCalculateV[SITE_1][testpoint] = measureVM1D[SITE_1];
          
            measureVDlogMsg.str("");
            measureVDlogMsg << "Force "<< vForce << "V MV " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range";
            measureIDlogMsg.str("");
            measureIDlogMsg << "Force "<< vForce << "V MI " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range";

            double fiGainSpec(0.0);
            double fiOffsetSpec(0.0);
            double miGainSpec(0.0);
            double miOffsetSpec(0.0);
            double cmrrSpec(0.0);
            limitName.str("");
            limitName << "MI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) ;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, cmrrSpec, 0.0, 0.0, 0.0);         
            limitName.str("");
            limitName << "FIGainSpec" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRng]) << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIGainSpec" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
            loLim = -miOffsetSpec - (cmrrSpec * abs(vForce)) ;
            hiLim =  miOffsetSpec + (cmrrSpec * abs(vForce)) ;

            expectValue = 0.0;
            if(VI100_DcvUtil::isSim())
              cmrrCalculateI[SITE_1][testpoint] = expectValue;

            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ miCmrrDlogId,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ measureIM1D[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ measureIDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
              expectValue = vForce;
              if(VI100_DcvUtil::isSim())
                measureVM1D[SITE_1] = expectValue;
              
              double fvGainSpec(0.0);
              double fvOffsetSpec(0.0);
              double mvGainSpec(0.0);
              double mvOffsetSpec(0.0);
              limitName.str("");
              limitName << "FvGainSpec" << limName;
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
              limitName.str("");
              limitName << "FvOffsetSpec_" << VI100_DcvUtil::MVRanges[vRng] << "V" << limName;
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
              limitName.str("");
              limitName << "MvGainSpec" << limName;
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
              limitName.str("");
              limitName << "MvOffsetSpec_" << VI100_DcvUtil::MVRanges[vRng] << "V" << limName;
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
              loLim = vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec) - (fabs(vForce) * mvGainSpec + mvOffsetSpec);
              hiLim = vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec) + (fabs(vForce) * mvGainSpec + mvOffsetSpec);

              testPassed &= VI100_DcvUtil::DLog(
                  /* testID    */ mvCmrrDlogId,
                  /* utl_IPinML*/ viAiPins,
                  /* FloatS1D  */ measureVM1D[SITE_1],
                  /* expected  */ expectValue,
                  /* loLim     */ loLim,
                  /* hiLim     */ hiLim,
                  /* scaling   */ DCV::DLOG_SCALE_AUTO,
                  /* units     */ DCV::DLOG_UNIT_VOLT,
                  /* comment   */ measureVDlogMsg.str().c_str(),
                  /* numDigits */ DCV::DlogDefaultPrecision,
                  /*           */ DCV::STDF_RATIO_LINEAR);
            //VI.ForceV(viAPins, 0, vForce);

              if (doPlots) {
                int pinIdx(0);
                for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                  adcPlot[iRng][pinIdx+1][testpoint] = measureIM1D[SITE_1][pinIdx]*1e9;
                  if (pinIdx == 0) {
                    // Program X-Axis
                    adcPlot[iRng][0][testpoint] = vForce;
                  }
                }
              } // if doPlots
        } // for testpoint

        cmrrCalculateVerify[SITE_1] = (cmrrCalculateI[SITE_1][0] - cmrrCalculateI[SITE_1][numTestPoints-1]) / (cmrrCalculateV[SITE_1][0] - cmrrCalculateV[SITE_1][numTestPoints-1]);
        limitName.str("");
        limitName << "MI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectValue, loLim, hiLim, 0.0, 0.0, 0.0);                
        if(VI100_DcvUtil::isSim())
          cmrrCalculateVerify[SITE_1] = expectValue;
        std::stringstream cmeDlogMsg;
        cmeDlogMsg << "Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) 
        << "/(" << start << "V/" << end <<"V) (A/V)";
        int miCmrrDlogId((vRng * 10000) + 10000 + (iRng * 100) +100 + 1 * 10 + 10);              

        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ miCmrrDlogId,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ cmrrCalculateVerify[SITE_1],
            /* expected  */ expectValue,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ cmeDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);
#if 1
        FloatS2D transposedData(viAPins.GetNumPins(), numTestPoints);
        for(int i(0); i < numTestPoints; ++i){
          for (int j(0); j < viAPins.GetNumPins(); ++j){
            transposedData[j][i] = cmrrCalculateI[SITE_1][i][j];
          }
        }
        int pinIdx(0);
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int slot = (*pinItr).GetBoardSlot();
          int chan = (*pinItr).GetBoardChannel() + 1;

          FloatM1D bestfit = MATH.BestFitLine(transposedData[pinIdx]);
          FloatS1D bestfitError(numTestPoints);
          for(int k = 0; k < bestfit.GetSize(); k++)
            bestfitError[k] = transposedData[pinIdx][k] - bestfit[SITE_1][k];

          std::stringstream bestfitDlogMsg;
          bestfitDlogMsg << "Max Linearity Error";
          testPassed &= GenericDlog::DLog(
              /* testID   */ miCmrrDlogId + 10,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ MATH.Max(bestfitError),
              /* expected */ 0,
              /* loLim    */ -100e-6,
              /* hiLim    */  100e-6,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ bestfitDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);

          bestfitDlogMsg.str("");
          bestfitDlogMsg << "Min Linearity Error";
          testPassed &= GenericDlog::DLog(
              /* testID   */ miCmrrDlogId + 20,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ MATH.Min(bestfitError),
              /* expected */ 0,
              /* loLim    */ -100e-6,
              /* hiLim    */  100e-6,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ bestfitDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);

        }
#endif
        VI.ForceV(viAPins, 0);
    } // irange loop
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Wait(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    if (disableCmrrCals){
      // Write calData to Hw
      for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
          VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
          Core::HWContext::ResourcePusher push(hwc, (*sItr));
          calData.adc.miCmrrSlope.writeDataToHw(hwc);
          calData.adc.miCmrrH.writeDataToHw(hwc);
          calData.adc.miCmrrL.writeDataToHw(hwc);
          calData.dac.fiCmrrH.writeDataToHw(hwc);
          calData.dac.fiCmrrL.writeDataToHw(hwc);
        }
      }
    }
    VI.EnableAutomaticRails(viAPins);

    if (doPlots) {
      const Core::Resource gRsrc(viAiPins.GetFilteredTesterBusResource());
      int slot = gRsrc.getFirstResourceItem().getSlotId();   
      for (int iRng(0); iRng < 7; ++iRng) {
        if((selectRange != 0) && (VI100_DcvUtil::FIRanges[iRng] != selectRange))
          continue;
        std::stringstream outFileName;
        std::string chanNum;                
        outFileName << "/tmp/" << "/MICMRR_MI" << "_" <<  std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRng]) << "_Range";
        StringS1D headers(viAiPins.GetNumPins()+1);
        headers[0] = "FV (V)";

        int chanOffset(1);
        for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr, ++chanOffset) {
          int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
          chanNum = "Slot"+std::to_string(slot)+"Ch"+std::to_string(chan);                    
          headers[chanOffset] = chanNum.c_str();
        }

        // Plot MI
        VI100_DcvUtil::WriteSVArray(adcPlot[iRng], headers, outFileName.str(), "\t");                
        std::string cmd = VI100_DcvUtil::composePlotCmd(adcPlot[iRng], outFileName.str(), 0 /*lines*/, headers);
        std::ostringstream buff;
        buff << "MI CM " <<  std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRng]) << " Range";
        VI100_DcvUtil::xyPlot(cmd.c_str(),
            outFileName.str().c_str(),
            "FV (V)",          // x-axis label
            "MI (nA)",               // y-axis label
            buff.str().c_str(),  // title
            false,            // logarithmic scale for X
            false,           // logarithmic scale for Y
            0,        // X-min
            0,    // X-max
            0,      // Y-min
            0,      // Y-Max
            "",             // Y2 label
            false,          // noPersist
            0,             // Y2-min
            0,             // Y2-max
            true,          //Autoscale X
            true);         // Autoscale Y
      }      
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_MICmrrEngr::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_FICmrrEngr::Execute(const utl_IPinML& iPins)
{
  UTL::PinML viAPins;
  utl_IPinML viAiPins;

  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

  //const double vForce[4] = {100.0, 0.0, -45.0, 0.0};
  double const vrfPoints[10] = { 100, 80, 40.5, 20, 0, -10, -20, -30, -40.5, -45};
  Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

  bool testPassed = true;
  int dcvMode = 0;
  int verbose = 0;
  int samples = 0;
  double selectIRange = 0.0;
  double selectChABWRange = 0.0;
  double selectChBBWRange = 0.0;
  bool disconnectHf(true);
  double fvChanIRange(50e-3);

  DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
  DiagSupportLib::GetCharParameter("SelectChABWRange", selectChABWRange);
  DiagSupportLib::GetCharParameter("SelectChBBWRange", selectChBBWRange);
  DiagSupportLib::GetCharParameter("DisconnectHF", disconnectHf);
  DiagSupportLib::GetCharParameter("FvChanIRange", fvChanIRange);

  bool disableCal(false);
  bool doMiCmrFiMode(true);
  int numTestPoints(3);
  bool useDefault(false);
  double startV(100);
  double stopV(-45);
  DiagSupportLib::GetCharParameter("DisableCmrCal", disableCal);
  DiagSupportLib::GetCharParameter("DoMiCmrFiMode", doMiCmrFiMode);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("StartV", startV);
  DiagSupportLib::GetCharParameter("StopV", stopV);
  if (numTestPoints == 0){
    numTestPoints = 10;
    useDefault = true;
  }

  if (disableCal) {
    std::cout << "MI/FI CMRR Cals disabled\n";
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
      int const slot = sItr.getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (instr) {
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
        Core::HWContext::ResourcePusher push(hwc, (*sItr));
        calData.adc.miCmrrSlope.writeDefaultsToHw(hwc);
        calData.adc.miCmrrH.writeDefaultsToHw(hwc);
        calData.adc.miCmrrL.writeDefaultsToHw(hwc);
        calData.dac.fiCmrrH.writeDefaultsToHw(hwc);
        calData.dac.fiCmrrL.writeDefaultsToHw(hwc);
      }
    }
  }

  DCV::GenericDlog::useRegistry(VI100_ck_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
  VI.Initialize(viAPins);
  std::cout << "FV Channel IRange: " << fvChanIRange << " HF_CAL Disconnected = " << disconnectHf << std::endl;;

  utl_IPinML oddIPinML;
  utl_IPinML evenIPinML;
  PinML oddPinML;
  PinML evenPinML;
  VI100_DcvUtil::GetPairPins(iPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
  if(verbose == 2) {
    std::cout << "All Odd Pins: " << oddPinML << std::endl;
    std::cout << "All Even Pins: " << evenPinML << std::endl;
  }
  for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
    UTL::PinML prePinMLChA;
    UTL::PinML prePinMLChB;
    utl_IPinML preiPinMLChA;
    utl_IPinML preiPinMLChB;

    VI100_DcvUtil::GetOneSpecificPinPerSegment(oddIPinML, prePinMLChA, preiPinMLChA, pin);          
    VI100_DcvUtil::GetOneSpecificPinPerSegment(evenIPinML, prePinMLChB, preiPinMLChB, pin+1);          
    if(prePinMLChA.GetNumPins() == 0 || prePinMLChB.GetNumPins() == 0)
      continue;

    if(verbose == 2) {
      std::cout << "Seg Odd Pins: " << prePinMLChA << std::endl;
      std::cout << "Seg Even Pins: " << prePinMLChB << std::endl;
    }

    for(int setUp = 0; setUp < 2; ++setUp) {
      UTL::PinML pinMLChA;
      UTL::PinML pinMLChB;
      utl_IPinML iPinMLChA;
      utl_IPinML iPinMLChB;

      VI.SetMeasureSamples(viAPins, samples);
      if(setUp == 0) {
        pinMLChA = prePinMLChB;
        pinMLChB = prePinMLChA;

        iPinMLChA = UTL_GetInternalPinML(pinMLChA);
        iPinMLChB = UTL_GetInternalPinML(pinMLChB);

        if(verbose == 2) {
          std::cout << "pinMLChA:" << pinMLChA << std::endl;
          std::cout << "pinMLChB:" << pinMLChB << std::endl;
        }
      }
      else {
        pinMLChA = prePinMLChA;
        pinMLChB = prePinMLChB;

        iPinMLChA = UTL_GetInternalPinML(pinMLChA);
        iPinMLChB = UTL_GetInternalPinML(pinMLChB);

        if(verbose == 2) {
          std::cout << "pinMLChA:" << pinMLChA << std::endl;
          std::cout << "pinMLChB:" << pinMLChB << std::endl;
        }
      }
      //check pin
      for(utl_IPinMLIter chAPinItr = iPinMLChA.Begin(), chBPinItr = iPinMLChB.Begin(); !chAPinItr.End(), !chBPinItr.End(); ++chAPinItr, ++chBPinItr) {
        int chASlot = (*chAPinItr).GetBoardSlot();
        int chAChan = (*chAPinItr).GetBoardChannel() + 1;
        int chBSlot = (*chBPinItr).GetBoardSlot();
        int chBChan = (*chBPinItr).GetBoardChannel() + 1;

        if(chASlot != chBSlot) {
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
        if(setUp == 0 && ((chAChan <= chBChan) || (abs(chBChan - chAChan) != 1))) {
          std::cout << "chAChan" << chAChan << std::endl;
          std::cout << "chBChan" << chBChan << std::endl;
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
        if(setUp == 1 && ((chAChan >= chBChan) || (abs(chBChan - chAChan) != 1))) {
          std::cout << "chAChan" << chAChan << std::endl;
          std::cout << "chBChan" << chBChan << std::endl;
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
      }
      if (disconnectHf){
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
      }
      else {
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
      }
      FloatM1D measureVChA(pinMLChA.GetNumPins());
      FloatM1D measureVChB(pinMLChB.GetNumPins());
      FloatM1D measureIChA(pinMLChA.GetNumPins());
      FloatM1D measureIChB(pinMLChB.GetNumPins());

      FloatM2D measureI_ChA(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureV_ChA(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureI_ChB(numTestPoints, pinMLChB.GetNumPins());
      FloatM2D measureV_ChB(numTestPoints, pinMLChB.GetNumPins());
      FloatM1D cmrrCalculateVerify(pinMLChA.GetNumPins());
      
      FloatM2D measureI_ChA_MiCmr(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureV_ChA_MiCmr(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureI_ChB_MiCmr(numTestPoints, pinMLChB.GetNumPins());
      FloatM2D measureV_ChB_MiCmr(numTestPoints, pinMLChB.GetNumPins());
      FloatM1D cmrrCalculateVerify_MiCmr(pinMLChA.GetNumPins());

      for(int iRng = 0; iRng < PHX_VI100::MAX_FI_RANGES; ++iRng) {
        if((selectIRange != 0) && (VI100_DcvUtil::FIRanges[iRng] != selectIRange))
          continue;

        VI.Gate(pinMLChA, VI_GATE_OFF_LOZ);
        VI.Gate(pinMLChB, VI_GATE_OFF_HIZ);

        double start(0);
        double end(0);
        for(int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
          //chA
          double chAForceValue(0.0);
          double chAForceRange(0.0);
          double chAMeasureRange(0.0);
          double chAPosClampValue(0.0);
          double chANegClampValue(0.0);
          
          if (useDefault)
            chAForceValue = vrfPoints[testPoint];
          else
            chAForceValue = startV + testPoint * ((stopV - startV) / (numTestPoints - 1));

          if (testPoint == 0)
            start = chAForceValue;
          if (testPoint == numTestPoints - 1)
            end = chAForceValue;



          if(iRng == 5 || iRng == 6) {
            if(testPoint >= 45)
              chAForceValue = 45;
            chAForceRange = VI100_DcvUtil::r50V;
            chAMeasureRange = VI100_DcvUtil::MIRanges[iRng];
            chAPosClampValue = 20_mA;
            chANegClampValue = -20_mA;
          }
          else{
            chAForceRange = VI100_DcvUtil::r100V;
            chAMeasureRange = VI100_DcvUtil::MIRanges[iRng];
            chAPosClampValue = VI100_DcvUtil::MIRanges[iRng];
            chANegClampValue = -VI100_DcvUtil::MIRanges[iRng];
          }
          VI.SetBandwidth(pinMLChA, selectChABWRange);
          VI.SetBandwidth(pinMLChB, selectChBBWRange);
          // For lower current ranges, we want to ramp up to 100V/-45V at 5mA Irange to
          // avoid long settle times. The Irange only changes on the A
          // channel, the test channel (Ch B) should not be affected
          if (iRng < 6) {
            chAMeasureRange = fvChanIRange;
            chAPosClampValue = 5e-3;
            chANegClampValue = -5e-3;
          }

          VI.Force(pinMLChA, VI_FORCE_V, chAForceValue, chAForceRange, chAMeasureRange, chAPosClampValue, chANegClampValue, UTL_VOID);

          double chBForceValue(0.0);
          double chBForceRange(0.0);
          double chBMeasureRange(0.0);
          double chBPosClampValue(0.0);
          double chBNegClampValue(0.0);
          //chB
          if(iRng == 5 || iRng == 6) {
            chBForceValue = 0;
            chBForceRange = VI100_DcvUtil::FIRanges[iRng];
            chBMeasureRange = VI100_DcvUtil::r50V;
            if(chAForceValue >= 0) {
              chBPosClampValue = 45;
              chBNegClampValue = 0;
            }
            else if(chAForceValue < 0) {
              chBPosClampValue = 0;
              chBNegClampValue = -45;
            }
            else {
              chBPosClampValue = 40;
              chBNegClampValue = -40;
            }
            // Need goto lower clamps before switching from 100V to 50V measure range
            VI.SetClampsV(pinMLChB, chBPosClampValue, chBNegClampValue);
          }
          else{
            chBForceValue = 0;
            chBForceRange = VI100_DcvUtil::FIRanges[iRng];
            chBMeasureRange = VI100_DcvUtil::r100V;
            //if(testPoint == 1 && (iRng == 1 || iRng == 2 || iRng == 3 || iRng == 4)) {
            //  chBPosClampValue = 40;
            //  chBNegClampValue = -40;
           // }
           // else {
              chBPosClampValue = 100;
              chBNegClampValue = -45;
           // }
          }
          VI.SetMeasureVRange(pinMLChB, chBMeasureRange);// work-around
          VI.Force(pinMLChB, VI_FORCE_I, chBForceValue, chBForceRange, chBMeasureRange, chBPosClampValue, chBNegClampValue, UTL_VOID);

          VI.Gate(pinMLChA+pinMLChB, VI_GATE_ON);
          //VI.Wait(pinMLChA+pinMLChB);
          int delay(50000);
#ifdef DEBUG_DELAY
          Cosmos::MicroSecDelay::wait(delay);
#endif
          if(verbose == 3)
            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before Captures", "Before Captures");
          VI.MeasureIAverage(pinMLChA, measureIChA, 0.0);
          VI.MeasureVAverage(pinMLChA, measureVChA, 0.0);
          VI.MeasureIAverage(pinMLChB, measureIChB, 0.0);
          VI.MeasureVAverage(pinMLChB, measureVChB, 0.0);

          int fiCmrrDlogId((1000 * iRng) + (10 * testPoint));
          double expectValue(0.0);
          double dummyVar(0.0);
          double loLim(0.0);
          double hiLim(0.0);
          stringstream limitName;
          double mvExpect(0);
          double mvLoLim(0);
          double mvHiLim(0);
          
          double fvGainSpec(0.0);
          double fvOffsetSpec(0.0);
          double mvGainSpec(0.0);
          double mvOffsetSpec(0.0);
          limitName << "FvGainSpec" << "_6months";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "FvOffsetSpec_" << chAForceRange << "V" << "_6months";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MvGainSpec" << "_6months";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MvOffsetSpec_" << chAForceRange << "V" << "_6months";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
          loLim = chAForceValue - (fabs(chAForceValue) * fvGainSpec + fvOffsetSpec) - (fabs(chAForceValue) * mvGainSpec + mvOffsetSpec);
          hiLim = chAForceValue + (fabs(chAForceValue) * fvGainSpec + fvOffsetSpec) + (fabs(chAForceValue) * mvGainSpec + mvOffsetSpec);
          mvLoLim = loLim;
          mvHiLim = hiLim;
          mvExpect = chAForceValue;
          
          std::stringstream measureDlogMsg;
          measureDlogMsg << "ChA Force " << chAForceValue << "V MV";
          expectValue = chAForceValue;
          if(VI100_DcvUtil::isSim())
            measureVChA[SITE_1] = expectValue;
          if(verbose > 1) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChA,
                /* FloatS1D  */ measureVChA[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }
          measureDlogMsg.str("");
          measureDlogMsg << "ChB Force " << chBForceValue << "A (ChA Force " << chAForceValue << "V) ChB MV";
          fiCmrrDlogId += 1;
          expectValue = chAForceValue;
          if(VI100_DcvUtil::isSim())
            measureVChB[SITE_1] = expectValue;
          if(verbose) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChB,
                /* FloatS1D  */ measureVChB[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }

          double fiGainSpec(0.0);
          double fiOffsetSpec(0.0);
          double miGainSpec(0.0);
          double miOffsetSpec(0.0);
          double cme(0);
          limitName.str("");
          limitName << "FIGainSpec" << "_24hr_3458";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRng]) << "_24hr_3458";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MIGainSpec" << "_24hr_3458";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_24hr_3458";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "FI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, cme, 0.0, 0.0, 0.0);            
          loLim = chBForceValue - (fabs(chBForceValue) * fiGainSpec + fiOffsetSpec) - (fabs(chBForceValue) * miGainSpec + miOffsetSpec) - (fabs(chAForceValue) * cme);
          hiLim = chBForceValue + (fabs(chBForceValue) * fiGainSpec + fiOffsetSpec) + (fabs(chBForceValue) * miGainSpec + miOffsetSpec) + (fabs(chAForceValue) * cme);
          if(verbose == 3) {
            std::cout << "fiGainSpec: " << fiGainSpec << std::endl;
            std::cout << "fiOffsetSpec: " << fiOffsetSpec << std::endl;
            std::cout << "miGainSpec: " << miGainSpec << std::endl;
            std::cout << "miOffsetSpec: " << miOffsetSpec << std::endl;
            std::cout << "cme: " << cme << std::endl;
            std::cout << "chBForceValue: " << chBForceValue << std::endl;
            std::cout << "chAForceValue: " << chAForceValue << std::endl;
            std::cout << "loLim: " << loLim << std::endl;
            std::cout << "hiLim: " << hiLim << std::endl;
          }
          
          measureDlogMsg.str("");
          measureDlogMsg << "ChA Force " << chAForceValue << "V MI " << std::setprecision(1) << Cosmos::AmperageValue(chAMeasureRange) << " Range";
          fiCmrrDlogId += 1;
          expectValue = 0.0;
          if(VI100_DcvUtil::isSim())
            measureIChA[SITE_1] = expectValue;
          if(verbose > 1) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChA,
                /* FloatS1D  */ measureIChA[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }
          measureDlogMsg.str("");
          measureDlogMsg << "ChB Force " << chBForceValue << "A (ChA Force " << chAForceValue << "V) ChB MI " << std::setprecision(1) << Cosmos::AmperageValue(chBForceRange) << " Range";
          fiCmrrDlogId += 1;
          expectValue = 0.0;
          if(VI100_DcvUtil::isSim())
            measureIChB[SITE_1] = expectValue;
          if(verbose) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChB,
                /* FloatS1D  */ measureIChB[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }

          measureI_ChA[SITE_1][testPoint] = measureIChA[SITE_1];
          measureV_ChA[SITE_1][testPoint] = measureVChA[SITE_1];
          measureI_ChB[SITE_1][testPoint] = measureIChB[SITE_1];
          measureV_ChB[SITE_1][testPoint] = measureVChB[SITE_1];

          if(doMiCmrFiMode) {
            //std::cout << "Shorted Ammeter\n";
            Core::Register &reg(hwc.getRegister());                  
            unsigned prevVal(3);
            for (Core::SegmentRsrcIter segItr(iPinMLChB.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
              reg.setResource(*segItr);        
              prevVal = reg.read(SEG1::VIC::DBG_PA_RNG) & SEG1::VIC::DBG_PA_RNG_IRANGE;
              //std::cout << "prevVal: " << prevVal << std::endl;
              reg.write(SEG1::VIC::DBG_PA_RNG,  0x4 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE); // Write DBG_PA RNG IRANGE bits to 4
              Cosmos::MicroSecDelay::wait(500);             
            }  // for segItr

            int miCmrrDlogId((10000 * iRng) + (testPoint * 10));
            FloatM1D measureIChA_MiCmr(pinMLChA.GetNumPins());
            FloatM1D measureIChB_MiCmr(pinMLChB.GetNumPins());
            FloatM1D measureVChA_MiCmr(pinMLChA.GetNumPins());
            FloatM1D measureVChB_MiCmr(pinMLChB.GetNumPins());
            VI.MeasureVAverage(pinMLChA, measureVChA_MiCmr, 0.0);
            VI.MeasureIAverage(pinMLChA, measureIChA_MiCmr, 0.0);
            VI.MeasureVAverage(pinMLChB, measureVChB_MiCmr, 0.0);
            VI.MeasureIAverage(pinMLChB, measureIChB_MiCmr, 0.0);
            measureDlogMsg.str("");
            measureDlogMsg << "ChA Force " << chAForceValue << "V MI " << std::setprecision(1) << Cosmos::AmperageValue(chAMeasureRange) << " Range Shorted";
            expectValue = 0.0;
            if(VI100_DcvUtil::isSim())
              measureIChA_MiCmr[SITE_1] = expectValue;
            if(verbose > 1) {
              testPassed &= VI100_DcvUtil::DLog(
                  /* testID    */ miCmrrDlogId,
                  /* utl_IPinML*/ iPinMLChA,
                  /* FloatS1D  */ measureIChA_MiCmr[SITE_1],
                  /* expected  */ expectValue,
                  /* loLim     */ loLim,
                  /* hiLim     */ hiLim,
                  /* scaling   */ DCV::DLOG_SCALE_AUTO,
                  /* units     */ DCV::DLOG_UNIT_AMP,
                  /* comment   */ measureDlogMsg.str().c_str(),
                  /* numDigits */ DCV::DlogDefaultPrecision,
                  /*           */ DCV::STDF_RATIO_LINEAR);
            }
            measureDlogMsg.str("");
            measureDlogMsg << "ChB Force " << chBForceValue << "A (ChA Force " << chAForceValue << "V) ChB MI " << std::setprecision(1) << Cosmos::AmperageValue(chBForceRange) << " Range Shorted";
            expectValue = 0.0;
            miCmrrDlogId += 1;
            if(VI100_DcvUtil::isSim())
              measureIChB_MiCmr[SITE_1] = expectValue;
            if(verbose) {
              testPassed &= VI100_DcvUtil::DLog(
                  /* testID    */ miCmrrDlogId,
                  /* utl_IPinML*/ iPinMLChB,
                  /* FloatS1D  */ measureIChB_MiCmr[SITE_1],
                  /* expected  */ expectValue,
                  /* loLim     */ loLim,
                  /* hiLim     */ hiLim,
                  /* scaling   */ DCV::DLOG_SCALE_AUTO,
                  /* units     */ DCV::DLOG_UNIT_AMP,
                  /* comment   */ measureDlogMsg.str().c_str(),
                  /* numDigits */ DCV::DlogDefaultPrecision,
                  /*           */ DCV::STDF_RATIO_LINEAR);
            }

            measureDlogMsg.str("");
            measureDlogMsg << "ChA Force " << chAForceValue << "V MV Shorted";
            miCmrrDlogId += 1;
            expectValue = chAForceValue;
            if(VI100_DcvUtil::isSim())
              measureVChA_MiCmr[SITE_1] = expectValue;
            if(verbose > 1) {
              testPassed &= VI100_DcvUtil::DLog(
                  /* testID    */ miCmrrDlogId,
                  /* utl_IPinML*/ iPinMLChA,
                  /* FloatS1D  */ measureVChA_MiCmr[SITE_1],
                  /* expected  */ mvExpect,
                  /* loLim     */ mvLoLim,
                  /* hiLim     */ mvHiLim,
                  /* scaling   */ DCV::DLOG_SCALE_AUTO,
                  /* units     */ DCV::DLOG_UNIT_VOLT,
                  /* comment   */ measureDlogMsg.str().c_str(),
                  /* numDigits */ DCV::DlogDefaultPrecision,
                  /*           */ DCV::STDF_RATIO_LINEAR);
            }
            measureDlogMsg.str("");
            measureDlogMsg << "ChB Force " << chBForceValue << "A (ChA Force " << chAForceValue << "V) ChB MV Shorted";
            miCmrrDlogId += 1;
            expectValue = chAForceValue;
            if(VI100_DcvUtil::isSim())
              measureVChB_MiCmr[SITE_1] = expectValue;
            if(verbose) {
              testPassed &= VI100_DcvUtil::DLog(
                  /* testID    */ miCmrrDlogId,
                  /* utl_IPinML*/ iPinMLChB,
                  /* FloatS1D  */ measureVChB_MiCmr[SITE_1],
                  /* expected  */ mvExpect,
                  /* loLim     */ mvLoLim,
                  /* hiLim     */ mvHiLim,
                  /* scaling   */ DCV::DLOG_SCALE_AUTO,
                  /* units     */ DCV::DLOG_UNIT_VOLT,
                  /* comment   */ measureDlogMsg.str().c_str(),
                  /* numDigits */ DCV::DlogDefaultPrecision,
                  /*           */ DCV::STDF_RATIO_LINEAR);
            }

            for (Core::SegmentRsrcIter segItr(iPinMLChB.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
              reg.setResource(*segItr);        
              reg.write(SEG1::VIC::DBG_PA_RNG,  prevVal | SEG1::VIC::DBG_PA_RNG_IRANGE_WE); // Write DBG_PA RNG IRANGE bits to 4
              Cosmos::MicroSecDelay::wait(5000);             
            }  // for segItr

            measureI_ChA_MiCmr[SITE_1][testPoint] = measureIChA_MiCmr[SITE_1];
            measureV_ChA_MiCmr[SITE_1][testPoint] = measureVChA_MiCmr[SITE_1];
            measureI_ChB_MiCmr[SITE_1][testPoint] = measureIChB_MiCmr[SITE_1];
            measureV_ChB_MiCmr[SITE_1][testPoint] = measureVChB_MiCmr[SITE_1];
          }

          VI.Gate(pinMLChA, VI_GATE_OFF_LOZ);
          VI.Gate(pinMLChB, VI_GATE_OFF_HIZ);
          VI.SetClampsV(pinMLChB, 1.25, -1.25);
          std::cout << std::endl;
        }
        int pinIdx(0);
        double expectValue(0.0);
        double cmrrLoLim(0.0);
        double cmrrHiLim(0.0);
        stringstream limitName;
        limitName << "FI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectValue, cmrrLoLim, cmrrHiLim, 0.0, 0.0, 0.0);
        
        FloatS2D transposedData(iPinMLChB.GetNumPins(), numTestPoints);
        for(int i(0); i < numTestPoints; ++i){
          for (int j(0); j < iPinMLChB.GetNumPins(); ++j){
            transposedData[j][i] = measureI_ChB[SITE_1][i][j];
          }
        }

        
        for(utl_IPinMLIter pinItr = iPinMLChB.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int slot = (*pinItr).GetBoardSlot();
          int chan = (*pinItr).GetBoardChannel() + 1;

          //double cmrr = (measureI1ChB[SITE_1][pinIdx] - measureI2ChB[SITE_1][pinIdx]) / (measureV1ChB[SITE_1][pinIdx] - measureV2ChB[SITE_1][pinIdx]);
          double cmrr = (measureI_ChB[SITE_1][0][pinIdx] - measureI_ChB[SITE_1][numTestPoints-1][pinIdx]) / (measureV_ChB[SITE_1][0][pinIdx] - measureV_ChB[SITE_1][numTestPoints-1][pinIdx]);
          int fiCmrrDlogId(100000 + 1000 * iRng);
          std::stringstream measureDlogMsg;
          if(iRng == 5 || iRng == 6)
            measureDlogMsg << "FI Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "/(" << start << "V/" << end <<"V) (A/V)";
          else
            measureDlogMsg << "FI Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "/(" << start << "V/" << end <<"V) (A/V)";
          if(VI100_DcvUtil::isSim())
            cmrr = expectValue;
          testPassed &= GenericDlog::DLog(
              /* testID   */ fiCmrrDlogId,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ cmrr,
              /* expected */ expectValue,
              /* loLim    */ cmrrLoLim,
              /* hiLim    */ cmrrHiLim,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ measureDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
#if 1
          FloatM1D bestfit = MATH.BestFitLine(transposedData[pinIdx]);
          FloatS1D bestfitError(numTestPoints);
          for(int k = 0; k < bestfit.GetSize(); k++)
            bestfitError[k] = transposedData[pinIdx][k] - bestfit[SITE_1][k];

          std::stringstream bestfitDlogMsg;
          bestfitDlogMsg << "Max Linearity Error FI CMR";
          testPassed &= GenericDlog::DLog(
              /* testID   */ fiCmrrDlogId + 10,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ MATH.Max(bestfitError),
              /* expected */ 0,
              /* loLim    */ -100e-6,
              /* hiLim    */  100e-6,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ bestfitDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);

          bestfitDlogMsg.str("");
          bestfitDlogMsg << "Min Linearity Error FI CMR";
          testPassed &= GenericDlog::DLog(
              /* testID   */ fiCmrrDlogId + 20,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ MATH.Min(bestfitError),
              /* expected */ 0,
              /* loLim    */ -100e-6,
              /* hiLim    */  100e-6,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ bestfitDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
 
          
#endif
          if (doMiCmrFiMode) {
            //double cmrrMI = (measureI1ChB_MiCmr[SITE_1][pinIdx] - measureI2ChB_MiCmr[SITE_1][pinIdx]) / (measureV1ChB_MiCmr[SITE_1][pinIdx] - measureV2ChB_MiCmr[SITE_1][pinIdx]);
            double cmrrMI = (measureI_ChB_MiCmr[SITE_1][0][pinIdx] - measureI_ChB_MiCmr[SITE_1][numTestPoints-1][pinIdx]) / (measureV_ChB_MiCmr[SITE_1][0][pinIdx] - measureV_ChB_MiCmr[SITE_1][numTestPoints-1][pinIdx]);
            int miCmrrDlogId(100000 + iRng * 10000);
            std::stringstream measureDlogMsg1;
            if(iRng == 5 || iRng == 6)
              measureDlogMsg1 << "MI Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "/(" << start << "V/" << end <<"V) (A/V)";
            else
              measureDlogMsg1 << "MI Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "/(" << start << "V/" << end <<"V) (A/V)";
            if(VI100_DcvUtil::isSim())
              cmrr = expectValue;
            testPassed &= GenericDlog::DLog(
                /* testID   */ miCmrrDlogId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ cmrrMI,
                /* expected */ expectValue,
                /* loLim    */ cmrrLoLim,
                /* hiLim    */ cmrrHiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ measureDlogMsg1.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
          } // doMiCMrFiMode 
          std::cout << std::endl;
        } // pin loop
      } // irange
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      VI.Initialize(pinMLChA + pinMLChB);
    } // setup loop
  } // pin per seg loop

  if (disableCal) {
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
      int const slot = sItr.getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (instr) {
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
        Core::HWContext::ResourcePusher push(hwc, (*sItr));
        calData.adc.miCmrrSlope.writeDataToHw(hwc);
        calData.adc.miCmrrH.writeDataToHw(hwc);
        calData.adc.miCmrrL.writeDataToHw(hwc);
        calData.dac.fiCmrrH.writeDataToHw(hwc);
        calData.dac.fiCmrrL.writeDataToHw(hwc);
      }
    }
  }

  VI.Initialize(viAPins);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


// ---------------------------------------------------------------------------

void VI100_FICmrrEngr::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
