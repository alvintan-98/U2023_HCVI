//***************************************************************************
//* (c) Copyright 2018, LTX-Credence Corporation                            *
//*   This computer program includes Confidential, Proprietary Information  *
//*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
//*   writing by LTX-Credence, you have no license to use or exploit this   *
//*   program, and all use, disclosure, and/or reproduction is prohibited   *
//*   unless authorized in writing by an officer of LTX-Credence.           *
//*   All Rights Reserved.                                                  *
//***************************************************************************
//
/// \file     SD_PpmuVoltage.cpp
/// \brief    HSI2x PPMU Voltage Force Tasks
//
//
//***************************************************************************


#include <iostream>
#include <math.h>
#include "Unison.h"
#include "shmem_struct.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "dev/PinGroupFilter.h"
#include "PinSupport.h"
#include "SD_PpmuVoltageForce.h"  //class definition.
#include "SD_PpmuUtil.h"
#include "UDSDiagSupport.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "SD_PpmuTestSupport.h" 
#include "dev/DcvApiDiagSupport.h"
#include "DcvMeter.h"                      //SYSTEM DMM
#include "genericDlog.h"              // for GenericDlog::
#include "check/SD1_Check_TestID_Registry.h"
#include "cal/SD1_Cal_TestID_Registry.h"
#include "verify/SD1_Verify_TestID_Registry.h"
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#include "vi/diag/VIDiag.h"
#include "SD1_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace UTL;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("HSI2x_PPMU_VOLTAGE_FORCE") != 0);
  return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

SD_PpmuVoltageForce::SD_PpmuVoltageForce() 
{
  loadDefaultCal = true;
  clearCoeffsC2C3 = false;

  c0DlogId = 1;
  c1DlogId = c0DlogId + 10;
  c2DlogId = c1DlogId + 10;
  c3DlogId = c2DlogId + 10;
  fvDlogIdBase = c3DlogId + 10;
};

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void SD_PpmuVoltageForce::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageForce::InitParams(const utl_IPinML& iPins)" << std::endl;

  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", taskMode, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FvHighPt", fvHighPt, 1.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FvLowPt", fvLowPt, -0.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumTestPoints", numTestPoints, 4);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void SD_PpmuVoltageForce::GetParams()
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageForce::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DCVAPI::DiagSupportAPI::GetCharParameter("FvHighPt", fvHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("FvLowPt", fvLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumTestPoints", numTestPoints);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void SD_PpmuVoltageForce::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageForce::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
  dcvUtil->setDutsafe(iPins, false);
}

// PPMU Voltage Force Calibration is done by measuring the PPMU Force Voltage using the
// onboard ADC. Since there is one ADC per PE and 7 PE's we can test 7 pins on each card
// in parallel. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus SD_PpmuVoltageForce::Execute(const utl_IPinML& iPins)
{
  GetParams();
  bool dlogPassed(true);
   
  if (debugPrint())
    std::cout << "SD_PpmuVoltageForce::Execute()" << std::endl;
   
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

    if (!clearCoeffsC2C3) {
      CoeffDlogInfo c2;
      DiagSupportLib::GetTaskLimits("C2", c2.expect, c2.loLimit, c2.hiLimit, 0.0, 0.0, 0.0);
      std::stringstream c2DlogMsg;
      c2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 2nd order coeff (C2)";
      c2.dlogId  = c2DlogId;
      c2.dlogMsg = c2DlogMsg.str();
      coeffDlogInfoVec.push_back(c2);

      CoeffDlogInfo c3;
      DiagSupportLib::GetTaskLimits("C3", c3.expect, c3.loLimit, c3.hiLimit, 0.0, 0.0, 0.0);
      std::stringstream c3DlogMsg;
      c3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 3rd order coeff (C3)";
      c3.dlogId  = c3DlogId;
      c3.dlogMsg = c3DlogMsg.str();
      coeffDlogInfoVec.push_back(c3);
    }
  }
   
  char  dataStr[1024];
  char  fvDlogMsg[64];
   
  double fvMaxLimit(0.0);
  double fvMinLimit(0.0);
   
  // don't run if no pins are configured
  if (iPins.GetNumPins() > 0) {
    PpmuFVCalfactors data;

    if (taskMode == 2 && loadDefaultCal)
      data.PpmuInitCal(iPins); //initialize and load calfactors

    if (taskMode == 2)
      data.setCoeffDlogInfo(coeffDlogInfoVec);
      
    int fvDlogId(fvDlogIdBase);
    int tstPtIndex = 0;
    int pePinOffset = 0;
    double step = 0.0;
    double exp = 0.0;
    double specLo = 0.0;
    double specHi = 0.0;
    double specLoWide = 0.0;
    double specHiWide = 0.0;

    utl_IPinML pin;

    const unsigned int numSamples = 100;
      
    PpmuDcvUtil *DCV_AdcMeasUtil = PpmuDcvUtil::getInstance();
    Core::Resource rsrc;

    //std::vector for slot, channel, test pass/fail results, and actual measurements
    data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); 
    std::vector<double> expect1D; //std::vector double for expected values

    if (taskMode == 3) {//verify
      DiagSupportLib::GetTaskLimits("LowFVRange", exp, specLo, specHi, 0, 0, 0);
      DiagSupportLib::GetTaskLimits("WideFVRange", exp, specLoWide, specHiWide, 0.0, 0.0, 0.0);
    } else {
      DiagSupportLib::GetTaskLimits("FV", exp, specLo, specHi, 0, 0, 0);
    }

    DCV_AdcMeasUtil->init(iPins);

    if (numTestPoints > 1)
      step = (fvHighPt - fvLowPt) / (numTestPoints - 1);
    else
      step   = 0;
      
    for (tstPtIndex = 0; tstPtIndex < numTestPoints; ++tstPtIndex, ++fvDlogId) { //tstPtIndex through test points
      expect1D.push_back(double(fvLowPt + step * tstPtIndex)); //add an element
   
      fvMaxLimit = expect1D[tstPtIndex] + specHi;
      fvMinLimit = expect1D[tstPtIndex] + specLo;   
      if (taskMode < 3) {//verify
        if ((expect1D[tstPtIndex] <= 3.0) & (expect1D[tstPtIndex] >= 0.0)) {
          fvMaxLimit = expect1D[tstPtIndex] + specHiWide;
          fvMinLimit = expect1D[tstPtIndex] + specLoWide;   
        }
      }
      fvMaxLimit = expect1D[tstPtIndex] + specHi;
      fvMinLimit = expect1D[tstPtIndex] + specLo;   

      if (debugPrint())
        std::cout<<"exp = "<<exp<<"  specLo = "<<specLo<<"  specHi = "<<specHi<<std::endl; 

      //force voltage with PPMU

      VIDIAG.ForceVDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), expect1D[tstPtIndex]);
      VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()),VI_TO_DUT, VI_MODE_REMOTE);
      PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
   
      int vectorIdx(0);
      for (pePinOffset = 0; pePinOffset < Helios::MAX_DUTCHANNELS_PER_PORT; pePinOffset++) {
        utl_IPinML pinInfoByPeGrpPinOffset(SD1DcvUtil::getPerPpmuIPinML(iPins, pePinOffset));
      
        if (pinInfoByPeGrpPinOffset.GetNumPins() > 0) {
          sprintf(dataStr, "  PPMU FV");
          if (fabs(expect1D[tstPtIndex]) < 1.0)
            sprintf(fvDlogMsg, "FV @ %6.3f mV", expect1D[tstPtIndex] * 1000);
          else
            sprintf(fvDlogMsg, "FV @ %6.3f V", expect1D[tstPtIndex]);
     
          FloatS1D simValueS1D(pinInfoByPeGrpPinOffset.GetNumPins(), expect1D[tstPtIndex]);                
          FloatS1D adcMeas1D(pinInfoByPeGrpPinOffset.GetNumPins());

          //make PPMU to CalBus internal connections
          DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, PpmuDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);//1 per channel
          DCV_AdcMeasUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, PpmuDcvUtil::PPMU_CONNECT_EF_AND_ES);//1 per PEIC

          //make measurement
          int writePE_CH_MON =
            PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
            PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) ;
          DCV_AdcMeasUtil->readADCVoltageMeasure(
            pinInfoByPeGrpPinOffset, //pgid containing max 1 pin per ADC
            numSamples,  //number of samples averaged
            adcMeas1D,   //returned ADC measurements
            simValueS1D, //sim value
            settlingDelay, // settlingDelay
            true,        // relayControlActive
            -1,          // writePE_CEN_MON
            -1,          // writePE_CH_DIAG
            writePE_CH_MON,
            taskMode == 1 ? false : true); // use default adc cal for ck but real cal for cal/vrf

          utl_IPinMLIter pinItr;
          utl_IRFloatS1DIter adcMeasItr(adcMeas1D, pinItr);
          for (pinItr = pinInfoByPeGrpPinOffset.Begin(); !pinItr.End(); ++pinItr) {  //change to iterate on vector?
            if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
         
            rsrc = pinItr->GetTesterBusResourceItem();
            data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
            data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();
            data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(expect1D.at(tstPtIndex));
            data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(*adcMeasItr);
               
            if (!DCV::GenericDlog::DLog(
              fvDlogId,    //testINumber
              data.pinInfoStatusData1D[vectorIdx].slot,   //slot
              data.pinInfoStatusData1D[vectorIdx].chNum+1,  //channel
              data.pinInfoStatusData1D[vectorIdx].meas1D[tstPtIndex],   //value
              data.pinInfoStatusData1D[vectorIdx].expect1D[tstPtIndex], //expected
              fvMinLimit,  //loLimit
              fvMaxLimit,  //hiLimit
              DCV::DLOG_SCALE_AUTO,  //displayScaling
              DCV::DLOG_UNIT_VOLT,   //baseUnit
              fvDlogMsg,             //comment
              DCV::DlogDefaultPrecision, //numDigits
              DCV::STDF_RATIO_LINEAR
            ))
            {
              data.pinInfoStatusData1D[vectorIdx].isPass = false;
            } else if (dlogPassed != false)
              dlogPassed = true;
            vectorIdx++;
          }
          DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, PpmuDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
          DCV_AdcMeasUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, PpmuDcvUtil::PPMU_DISCONNECT_EF_AND_ES);//1 per PEIC
        }
      } //end for(pinPeOffset...)
      VIDIAG.ForceVDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0);
      VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
    } //end for(tstPtIndex through cal points)

    //calculate calfactors
    if (taskMode == 2)//Cal
      data.PpmuCalcAndStoreCal(clearCoeffsC2C3, loadDefaultCal);
  } //end    if (iPins.GetNumPins() > 0)
  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void SD_PpmuVoltageForce::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageForce::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  dcvUtil->setDutsafe(iPins, true);
  VI.Initialize(pins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void SD_PpmuVoltageForce::UpdateCharParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuVoltageForce::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
//  END PPMU VOLTAGE FORCE

