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
#include "VI100_MeasureCurrentCmrr.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                      // for VI100_ck_Registry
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

LTXC::DCVAPI::DiagStatus VI100_MeasureCurrentCmrr::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    double const calPoints[3] = { 0.00, 90.00, -40.5 };
    double const vrfPoints[2] = { 100.0, 50.0};
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // TODO: Temp work-around to keep rails fixed
    //Initialize the VI100
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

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
    bool forceCalSave(false);
    int meterType(1);
    int calInterval(0);
    std::string limName;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("ForceCalSave", forceCalSave);

    if (dcvMode == DCV::verify) {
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
    }

    if (dcvMode == DCV::verify)
      numTestPoints = 2;
    else if (dcvMode == DCV::checker)
      numTestPoints = 1;
    
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (dcvMode == DCV::calibrate) {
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
                calData.dac.iClampCmrrH.writeDefaultsToHw(hwc);
                calData.dac.iClampCmrrL.writeDefaultsToHw(hwc);
                calData.dac.fi.writeDefaultsToHw(hwc);
                calData.adc.mi.writeDefaultsToHw(hwc);
            }
        }
    }
    VI100_DcvUtil::SafeMode(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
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
    FloatM2D cmrrCalculateI2(numTestPoints, viAPins.GetNumPins());
    FloatM2D cmrrCalculateV2(numTestPoints, viAPins.GetNumPins());
    FloatM2D cmrrCalculateVerify(numTestPoints, viAPins.GetNumPins());
    //FloatM2D dmmMeasure(PHX_VI100::MAX_MICMRR_RANGES, numTestPoints);
    std::stringstream measureIDlogMsg;
    std::stringstream measureVDlogMsg;
    double expectValue(0.0);
    double vexpect = 0.0;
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
        for(int testpoint = 0; testpoint < numTestPoints; testpoint++) {
          double vForce(0.0);
          int numOfLoops = 1;
          if (dcvMode != DCV::calibrate)
            numOfLoops = 2;
          for (int loop(0); loop < numOfLoops; ++loop) {
            if (dcvMode == DCV::calibrate)
              vForce = calPoints[testpoint];
            else
              vForce = vrfPoints[testpoint];

            if (loop == 1)
              vForce *= -1;

            // Cannot force more than 45V at the 500mA range due to power restrictions
            int fvRng = 6; // 100V
            int mvRng = 6; // 100V
            if(VI100_DcvUtil::MIRanges[iRng] == VI100_DcvUtil::r500mA && vForce > 45) {
              if (dcvMode == DCV::calibrate)
                vForce = 40.5;
              else{
                vForce = 45.0;
                fvRng = 5; // 50V range
                mvRng = 5; // 50V range
              }
            }


            // Max Neg voltage is -45V for VI100
            if(vForce <= -45) {
              vForce = -45;
              fvRng = 5; // 50V range
              mvRng = 5; // 50V range
            }         
            if(vForce <= 50) {
              fvRng = 5; // 50V range
              mvRng = 5; // 50V range
            }

            int miCmrrDlogId(vRng * 10000 + 10000 + iRng * 100 +100 + testpoint * 10 + 11 + loop);
            int mvCmrrDlogId(vRng * 10000 + 10000 + (vRng+iRng) * 1000 +1000 + testpoint * 10 + 11 + loop);
            if (VI100_DcvUtil::MIRanges[iRng] > VI100_DcvUtil::r5mA)
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, 0.015, -0.015);
            //else if ((VI100_DcvUtil::MIRanges[iRng] == VI100_DcvUtil::r5uA) || (VI100_DcvUtil::MIRanges[iRng] == VI100_DcvUtil::r500nA)) {
            else if ((VI100_DcvUtil::MIRanges[iRng] < VI100_DcvUtil::r5mA)) {
              // Ramp up in a higher current range for the smallest I Ranges
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
              Cosmos::MicroSecDelay::wait(100000);//100ms delay
              VI.SetClampsI(viAPins, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);
              VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);              
            }
            else
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);

            if(verbose == 3) {
              FloatM1D mvRangee(viAPins.GetNumPins());
              mvRangee = VI.GetMeasureVRange(viAPins);
              std::cout << "vForce: " << vForce << std::endl;
              std::cout << "FV Range: " << VI100_DcvUtil::MVRanges[fvRng] << std::endl;
              std::cout << "MV Range: " << VI100_DcvUtil::MVRanges[mvRng] << std::endl;
              std::cout << "MV Range Actual: " << mvRangee[SITE_1][0] << std::endl;
            }

            VI.Wait(viAPins);
            VI.Gate(viAPins, VI_GATE_ON);
            VI.Wait(viAPins);

#ifdef DEBUG_DELAY
            Cosmos::MicroSecDelay::wait(30000);//30ms delay
#endif
            VI.MeasureVAverage(viAPins, measureVM1D, simM);
            VI.MeasureIAverage(viAPins, measureIM1D, simM);

            if (loop == 0) {
              cmrrCalculateI[SITE_1][testpoint] = measureIM1D[SITE_1];
              cmrrCalculateV[SITE_1][testpoint] = measureVM1D[SITE_1];
            }
            else {
              cmrrCalculateI2[SITE_1][testpoint] = measureIM1D[SITE_1];
              cmrrCalculateV2[SITE_1][testpoint] = measureVM1D[SITE_1];
            }
            measureVDlogMsg.str("");
            measureVDlogMsg << "Force "<< vForce << "V MV " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range";
            measureIDlogMsg.str("");
            measureIDlogMsg << "Force "<< vForce << "V MI " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range";

            if (dcvMode == DCV::checker){
              double miOffsetSpec(0.0);
              double cmrrSpec(0.0);
              limitName.str("");
              limitName << "Mi_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) ;
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), cmrrSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);         
              limitName.str("");
              limitName << "MiOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), miOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
              loLim = -miOffsetSpec - (cmrrSpec * abs(vForce)) ;
              hiLim =  miOffsetSpec + (cmrrSpec * abs(vForce)) ;
            }
            if (dcvMode == DCV::calibrate){
              double fiGainSpec(0.0);
              double fiOffsetSpec(0.0);
              double miGainSpec(0.0);
              double miOffsetSpec(0.0);
              double cmrrSpec(0.0);
              limitName.str("");
              limitName << "Mi_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) ;
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), cmrrSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);         
              limitName.str("");
              limitName << "FiGainSpec";
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), fiGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
              limitName.str("");
              limitName << "FiOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRng]);
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), fiOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
              limitName.str("");
              limitName << "MiGainSpec";
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), miGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
              limitName.str("");
              limitName << "MiOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), miOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
              loLim = -miOffsetSpec - (cmrrSpec * abs(vForce)) ;
              hiLim =  miOffsetSpec + (cmrrSpec * abs(vForce)) ;
              if(verbose == 3) {
                std::cout << "fiGainSpec: " << fiGainSpec << std::endl;
                std::cout << "fiOffsetSpec: " << fiOffsetSpec << std::endl;
                std::cout << "miGainSpec: " << miGainSpec << std::endl;
                std::cout << "miOffsetSpec: " << miOffsetSpec << std::endl;
                std::cout << "cmrrSpec: " << cmrrSpec << std::endl;
                std::cout << "loLim: " << loLim << std::endl;
                std::cout << "hiLim: " << hiLim << std::endl;
              }

            }

            if(dcvMode == DCV::verify) {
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
            }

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
              if(dcvMode == DCV::checker) {
                loLim = expectValue - fabs(expectValue) * mvTol;
                hiLim = expectValue + fabs(expectValue) * mvTol;
              }
              if(dcvMode == DCV::calibrate) {
                double gainSpec(0.0);
                double offsetSpec(0.0);
                limitName.str("");
                limitName << "Mi_Cmrr_MV_Gain";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), gainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "Mi_Cmrr_MV_Offset";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), offsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                loLim = vForce - (fabs(vForce) * gainSpec + offsetSpec);
                hiLim = vForce + (fabs(vForce) * gainSpec + offsetSpec);
              }

              if(dcvMode == DCV::verify) {
                double fvGainSpec(0.0);
                double fvOffsetSpec(0.0);
                double mvGainSpec(0.0);
                double mvOffsetSpec(0.0);
                limitName.str("");
                limitName << "FvGainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FvOffsetSpec_" << VI100_DcvUtil::MVRanges[fvRng] << "V" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MvGainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MvOffsetSpec_" << VI100_DcvUtil::MVRanges[mvRng] << "V" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                loLim = vForce - (fabs(vForce) * fvGainSpec + fvOffsetSpec) - (fabs(vForce) * mvGainSpec + mvOffsetSpec);
                hiLim = vForce + (fabs(vForce) * fvGainSpec + fvOffsetSpec) + (fabs(vForce) * mvGainSpec + mvOffsetSpec);
                if(verbose == 3) {
                  std::cout << "fvGainSpec: " << fvGainSpec << std::endl;
                  std::cout << "fvOffsetSpec: " << fvOffsetSpec << std::endl;
                  std::cout << "mvGainSpec: " << mvGainSpec << std::endl;
                  std::cout << "mvOffsetSpec: " << mvOffsetSpec << std::endl;
                  std::cout << "loLim: " << loLim << std::endl;
                  std::cout << "hiLim: " << hiLim << std::endl;
                }
              }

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
          } // for loops
          if(dcvMode == DCV::verify) {
            cmrrCalculateVerify[SITE_1][testpoint] = (cmrrCalculateI[SITE_1][testpoint] - cmrrCalculateI2[SITE_1][testpoint]) / (cmrrCalculateV[SITE_1][testpoint] - cmrrCalculateV2[SITE_1][testpoint]);
            limitName.str("");
            limitName << "MI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectValue, loLim, hiLim, 0.0, 0.0, 0.0);                
            if(VI100_DcvUtil::isSim())
              cmrrCalculateVerify[SITE_1] = expectValue;
            std::stringstream cmeDlogMsg;
            cmeDlogMsg << "Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "/" << vrfPoints[testpoint] << "V (A/V)";
            int miCmrrDlogId(vRng * 10000 + 10000 + iRng * 100 +100 + testpoint * 10 + 10);              

            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ miCmrrDlogId,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ cmrrCalculateVerify[SITE_1][testpoint],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ cmeDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }
        } // for testpoint
        VI.ForceV(viAPins, 0);
        if(dcvMode == DCV::calibrate) {
          int pinIdx(0);
          for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            std::stringstream miCmrrDlogMsg;
            std::stringstream miOffsetDlogMsg;

            if((selectRange != 0) && (VI100_DcvUtil::MIRanges[iRng] != selectRange))
              continue;
            int cmrrDlogId(vRng * 10000 + 10000 + iRng * 100 +100 + 40);
            limitName.str("");
            limitName << "Mi_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
            vexpect = 0;
            double cmrr = (cmrrCalculateI[SITE_1][1][pinIdx] - cmrrCalculateI[SITE_1][2][pinIdx]) / (cmrrCalculateV[SITE_1][1][pinIdx] - cmrrCalculateV[SITE_1][2][pinIdx]);
            if (verbose > 1) {
              std::cout << "Icp: " << cmrrCalculateI[SITE_1][1][pinIdx] << std::endl;
              std::cout << "Icn: " << cmrrCalculateI[SITE_1][2][pinIdx] << std::endl;
              std::cout << "Vcp: " << cmrrCalculateV[SITE_1][1][pinIdx] << std::endl;
              std::cout << "Vcn: " << cmrrCalculateV[SITE_1][2][pinIdx] << std::endl;
            }
            bool chCMRRPassed = true;
            miCmrrDlogMsg.str("");
            miCmrrDlogMsg << "Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range";
            if(VI100_DcvUtil::isSim())
              cmrr = vexpect;
            // CMRR log                
            chCMRRPassed &= GenericDlog::DLog(
                /* testID   */ cmrrDlogId,
                /* slot     */ slot, 
                /* chan     */ chan,
                /* value    */ cmrr,
                /* expected */ vexpect,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ miCmrrDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

            if(verbose > 2){
              // CMRR offset error calculation
              int cmrrOffErrDlogId = vRng + 1999;
              miOffsetDlogMsg.str("");
              miOffsetDlogMsg << "CMRR Offset Error (Slope-Int Form)";
              double cmrrOffErrCal = cmrrCalculateI[SITE_1][1][pinIdx] - cmrr*cmrrCalculateV[SITE_1][1][pinIdx];
              limitName.str("");
              limitName << "mi_cal_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_offset";
              DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
              if(VI100_DcvUtil::isSim())
                cmrrOffErrCal = vexpect;
              // CMRR Offset Error Cal log
              GenericDlog::DLog(
                  /* testID   */ cmrrOffErrDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan,
                  /* value    */ cmrrOffErrCal,
                  /* expected */ vexpect,
                  /* loLim    */ loLim,
                  /* hiLim    */ hiLim,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_AMP,
                  /* comment  */ miOffsetDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);
            }
            if(chCMRRPassed || forceCalSave) {
              cmrr = cmrr * -1;
              if (verbose > 1) std::cout << "cmrr: " << cmrr << std::endl;
              calData.adc.miCmrrSlope.accessElement()[iRng][chan-1].setD(cmrr);
              calData.adc.miCmrrH.accessElement()[iRng][chan-1].setD(cmrr);
              calData.adc.miCmrrL.accessElement()[iRng][chan-1].setD(cmrr);
              calData.dac.fiCmrrH.accessElement()[iRng][chan-1].setD(cmrr);
              calData.dac.fiCmrrL.accessElement()[iRng][chan-1].setD(cmrr);
              calData.dac.iClampCmrrH.accessElement()[iRng][chan-1].setD(-cmrr);
              calData.dac.iClampCmrrL.accessElement()[iRng][chan-1].setD(-cmrr);
            }
            testPassed &= chCMRRPassed;
          }
        }
    }
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Wait(viAPins);
    VI100_DcvUtil::SafeMode(viAPins);
    if (dcvMode == DCV::calibrate){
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
                calData.dac.fi.writeDataToHw(hwc);
                calData.adc.mi.writeDataToHw(hwc);
            }
        }
    }
    int slotStore(0);
    int bankStore(0);
    for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        //int chan = (*pinItr).GetBoardChannel() + 1;
        int bank = (*pinItr).GetBoardChannel()/4;
        PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
        if(bank != bankStore || slot != slotStore) {
            slotStore = slot;
            bankStore = bank;
            VI.SetRailsV(msrPins, 1.5, -1.5);
        }
    }
    VI.EnableAutomaticRails(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_MeasureCurrentCmrr::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
