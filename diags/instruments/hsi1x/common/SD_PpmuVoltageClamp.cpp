//***************************************************************************
//* (c) Copyright 2018, Cohu Corporation                                    *
//*   This computer program includes Confidential, Proprietary Information  *
//*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
//*   writing by LTX-Credence, you have no license to use or exploit this   *
//*   program, and all use, disclosure, and/or reproduction is prohibited   *
//*   unless authorized in writing by an officer of LTX-Credence.           *
//*   All Rights Reserved.                                                  *
//***************************************************************************
//
/// \file     MTP_PpmuVoltageClamp.cpp
/// \brief    MTP PPMU Voltage Clamp Tasks
//
// History:
//            2018/09/30  -hmoghada- Created.
//
//***************************************************************************

#include <iostream>
#include <math.h>
#include "Unison.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "SD_PpmuVoltageClamp.h"  //class definition.
#include "SD_PpmuUtil.h"
#include "UDSDiagSupport.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "SD_PpmuTestSupport.h"  //DC specs and global vars
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "DcvMeter.h"                      //SYSTEM DMM
#include "genericDlog.h"              // for GenericDlog::
#include "check/SD1_Check_TestID_Registry.h"
#include "cal/SD1_Cal_TestID_Registry.h"
#include "verify/SD1_Verify_TestID_Registry.h"
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#include "PinSupport.h"
#include "vi/diag/VIDiag.h"

using namespace LTXC;
using namespace DCV;  //for DLOG

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("HSI2x_PPMU_VOLTAGE_CLAMP") != 0);
  return debug_enable;
}

//-----------------------------------------------------------------------//
//               START PPMU VOLTAGE CLAMP                                //
//-----------------------------------------------------------------------//
//The voltage clamp will be calibrated by programming the clamp value and
//then forcing a small current into an open circuit. The resultant voltage
//will be measured using the PPMU measure voltage circuit. There is only
//one 8-bit DAC used for ClampHi and ClampLo. All pins will be done in
//parallel. Multiple MPT boards will be run in parallel.
//
//Note:
// The Clamp-P and Clamp-N have different ranges: Clamp-P is used for voltage
// clamps 1.5 V and above and Clamp-N is used for voltage clamps 1.5 V and
// below. P and N are symmetrical around An-V-Ref. You have to view clamp-P
// and clamp-N as one DAC that covers the entire voltage range and switch back
// and forth between the two when the voltage you want to clamp crosses An-V-Ref.
//-----------------------------------------------------------------------//


/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

SD_PpmuVoltageClamp::SD_PpmuVoltageClamp()
{
  loadDefaultCal = true;
  clearCoeffsC2C3 = false;

  c0DlogId = 1;
  c1DlogId = c0DlogId + 10;
  vcDlogIdBase = c1DlogId + 10;
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void SD_PpmuVoltageClamp::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageClamp::InitParams(const utl_IPinML& iPins)" << std::endl;

  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", taskMode, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("VcRgnUpprHighPt", vcRgnUpprHighPt, 3.0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("VcRgnUpprLowPt",  vcRgnUpprLowPt,  1.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("VcRgnLwrHighPt",  vcRgnLwrHighPt,  0.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("VcRgnLwrLowPt",   vcRgnLwrLowPt,  -0.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumTestPoints", numTestPoints,  2);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void SD_PpmuVoltageClamp::GetParams()
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageClamp::GetParams()" << std::endl;

  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DCVAPI::DiagSupportAPI::GetCharParameter("VcRgnUpprHighPt", vcRgnUpprHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("VcRgnUpprLowPt",  vcRgnUpprLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("VcRgnLwrHighPt",  vcRgnLwrHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("VcRgnLwrLowPt",   vcRgnLwrLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumTestPoints", numTestPoints);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void SD_PpmuVoltageClamp::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageClamp::TaskSetup(const utl_IPinML& iPins)" << std::endl;

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
}

LTXC::DCVAPI::DiagStatus SD_PpmuVoltageClamp::Execute(const utl_IPinML& iPins)
{
  using namespace UTL;
  bool dlogPassed(true);
  GetParams();
  if (debugPrint())
    std::cout << "SD_PpmuVoltageClamp::Execute()" << std::endl;

  if (taskMode == 1)//checker
    GenericDlog::useRegistry(SD1_ck_Registry);
  else if (taskMode == 2)//cal
    GenericDlog::useRegistry(SD1_cal_Registry);
  else//verify
    GenericDlog::useRegistry(SD1_vrf_Registry);  

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  std::vector <CoeffDlogInfo> coeffDlogInfoVec;
  if (taskMode == 2) {
    CoeffDlogInfo c0;
    DiagSupportLib::GetTaskLimits("Offset", c0.expect, c0.loLimit, c0.hiLimit, 0.0, 0.0, 0.0);
    std::stringstream c0DlogMsg;
    c0DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Offset";
    c0.dlogId  = c0DlogId;
    c0.dlogMsg = c0DlogMsg.str();
    coeffDlogInfoVec.push_back(c0);

    CoeffDlogInfo c1;
    DiagSupportLib::GetTaskLimits("Gain", c1.expect, c1.loLimit, c1.hiLimit, 0.0, 0.0, 0.0);
    std::stringstream c1DlogMsg;
    c1DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Gain";
    c1.dlogId  = c1DlogId;
    c1.dlogMsg = c1DlogMsg.str();
    coeffDlogInfoVec.push_back(c1);
  }

  char  vcDlogMsg[64];

  double vcMaxLimit(0.0);
  double vcMinLimit(0.0);

  double exp = 0.0;
  double specLo = 0.0;
  double specHi = 0.0;
   
  DiagSupportLib::GetTaskLimits("CV", exp, specLo, specHi, 0, 0, 0);

  // don't run if no pins are configured
  if (iPins.GetNumPins() > 0) {
    int vcDlogId(0);
    int tstPtIndex = 0;
    int clampType  = 0;
    int region     = 0;
    int numRegions = 0;
    double step  = 0.0;
    double fiVal = 380.0e-6;//200e-6
    double iRange = 380.0e-6;
    double vclampHighPt = 0.0;
    double vclampLowPt  = 0.0;
    double expect = 0.0;
    const unsigned int numSamples = 100;

    //only cal ISRC mode. check and verify both modes.
    if (taskMode == 2) //cal
      numRegions = Helios::CV_REGION_MAX;
    else 
      numRegions = 1;


    PpmuCVCalfactors data(0);
    //std::vector for slot, channel, test pass/fail results, and actual measurements
    data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());

    if (taskMode == 2 && loadDefaultCal) //cal
      data.PpmuInitCal(iPins); //initialize and load calfactors

    if (taskMode == 2)
      data.setCoeffDlogInfo(coeffDlogInfoVec);

    for (region = 0; region < numRegions; region++) {
      for ((clampType = (taskMode == 2) ? ISRC_CLAMP : ISNK_CLAMP); clampType < CLAMP_MAX_TYPE; clampType++) {//Isrc/Isnk
        vclampHighPt = (region == Helios::CV_UPPER) ? vcRgnUpprHighPt : vcRgnLwrHighPt;
        vclampLowPt  = (region == Helios::CV_UPPER) ? vcRgnUpprLowPt : vcRgnLwrLowPt;;
   
        vcDlogId = vcDlogIdBase + (20000 * clampType) + (region * 100);

        if (numTestPoints > 1)
          step = (vclampHighPt - vclampLowPt) / (numTestPoints - 1);
        else
          step   = 0;

        for (tstPtIndex = 0; tstPtIndex < numTestPoints; ++tstPtIndex, ++vcDlogId) { //tstPtIndex through test points
          expect = double(vclampLowPt + step * tstPtIndex);
          vcMaxLimit = expect + specHi;
          vcMinLimit = expect + specLo;
          double const vClampMax((expect <  0) ? (-expect) : expect);
          double vClampMin(expect);
          if (expect < MIN_VCLAMP || expect > (-MIN_VCLAMP))
            vClampMin = MIN_VCLAMP;
          else if (expect >= 0)
            vClampMin = -expect;
          else
            vClampMin = expect;
     
          if (debugPrint()) {
            std::cout << "fiVal = " << fiVal
              << ", expect = " << expect
              << ", clampType==ISRC_CLAMP = " << (clampType == ISRC_CLAMP)
              << ", vClampMax = " << vClampMax
              << ", vClampMin = " << vClampMin
              << std::endl;
          }
          VIDIAG.ForceDCV(
            UTL_GetPinMLFromPgid(iPins.GetPgid()),//pins
            VI_FORCE_I,//force type
            (expect >= 0.0) ? fiVal : -fiVal,//value
            iRange,//current force range
            vClampMax,//voltage clamp value
            vClampMin//voltage clamp value
          );

          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, relaySettlingDelay);
          VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_LOCAL);
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);

          //measure voltage with ppmu
          FloatM1D results;
          UTL::FloatM simVal = expect;
          VI.SetMeasureSamples(UTL_GetPinMLFromPgid(iPins.GetPgid()), numSamples);
          VI.MeasureVAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()), results, expect);

          sprintf(vcDlogMsg, (clampType == ISRC_CLAMP ? "PPMU VClamp(Isrc)" : "PPMU VClamp(Isnk)"));

          Core::Resource rsrc;
          int vectorIdx = 0;
          for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter) {
            rsrc = pinIter->GetTesterBusResourceItem();
            data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
            data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();
            data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(expect);
            data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(results[SITE_1][vectorIdx]);

            if (!DCV::GenericDlog::DLog(
              vcDlogId,    //testINumber
              data.pinInfoStatusData1D[vectorIdx].slot,   //slot
              data.pinInfoStatusData1D[vectorIdx].chNum+1,  //channel
              results[SITE_1][vectorIdx],   //value
              expect, //expected
              vcMinLimit,  //loLimit
              vcMaxLimit,  //hiLimit
              DCV::DLOG_SCALE_AUTO,  //displayScaling
              DCV::DLOG_UNIT_VOLT,   //baseUnit
              vcDlogMsg,             //comment
              DCV::DlogDefaultPrecision, //numDigits
              DCV::STDF_RATIO_LINEAR
              ))
            {
              data.pinInfoStatusData1D[vectorIdx].isPass = false;
            } else if (dlogPassed != false)
              dlogPassed = true;
            vectorIdx++;
          }
          //Disconnect FI
          VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        } //end for(tstPtIndex through cal points)

      }//clampType
    }//region

    if (taskMode == 2) { //cal
      // Calculate  calibration factors        
      data.PpmuCalcAndStoreCal(clearCoeffsC2C3, loadDefaultCal);//calculate and store calfactors
    }

  } //end    if (iPins.GetNumPins() > 0)
  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void SD_PpmuVoltageClamp::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageClamp::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
   
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VIDIAG.ForceIDCV(pins, 0.0);
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
  VI.Initialize(pins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void SD_PpmuVoltageClamp::UpdateCharParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageClamp::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}

