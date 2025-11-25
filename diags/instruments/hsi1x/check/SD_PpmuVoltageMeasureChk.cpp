//***************************************************************************
//* (c) Copyright 2013, LTX-Credence Corporation                            *
//*   This computer program includes Confidential, Proprietary Information  *
//*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
//*   writing by LTX-Credence, you have no license to use or exploit this   *
//*   program, and all use, disclosure, and/or reproduction is prohibited   *
//*   unless authorized in writing by an officer of LTX-Credence.           *
//*   All Rights Reserved.                                                  *
//***************************************************************************
//
/// \file     MTP_PpmuVoltageMeasure.cpp
/// \brief    MTP PPMU Voltage Measure Tasks
//
// History:
//            2013/01/08  -nbg- Created.
//
//***************************************************************************


#include <iostream>
#include <math.h>
#include "Unison.h"
#include "shmem_struct.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "dev/PinGroupFilter.h"
#include "SD_PpmuVoltageMeasureChk.h"  //class definition.
#include "common/SD_PpmuUtil.h"
#include "UDSDiagSupport.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "common/SD_PpmuTestSupport.h"  //DC specs and global vars
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "DcvPmu.h"
#include "DcvMeter.h"                      //SYSTEM DMM
#include "genericDlog.h"              // for GenericDlog::
#include "check/SD1_Check_TestID_Registry.h"  // for MPT_check_Registry
///#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
///#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#include "PinSupport.h"
#include "vi/diag/VIDiag.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
//using namespace UTL; 

const int FIRST_THCTL_SLOT=30;
const int SECOND_THCTL_SLOT=62;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("HSI2x_PPMU_VOLTAGE_MEASURE") != 0);
  return debug_enable;
}

//-----------------------------------------------------------------------//
//               START PPMU VOLTAGE MEASURE                              //
//-----------------------------------------------------------------------//
/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
SD_PpmuVoltageMeasureChk::InitParams(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "SD_PpmuVoltageMeasureChk::InitParams(const utl_IPinML& iPins)" << std::endl;

  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", taskMode, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("MvHighPt", mvHighPt, 1.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("MvLowPt",  mvLowPt, -0.5);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumTestPoints", numTestPoints, 3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
SD_PpmuVoltageMeasureChk::GetParams() {//GetCharParameter gets value from gui
  if (debugPrint()) std::cout << "SD_PpmuVoltageMeasureChk::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DCVAPI::DiagSupportAPI::GetCharParameter("MvHighPt", mvHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("MvLowPt",  mvLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumTestPoints", numTestPoints);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
SD_PpmuVoltageMeasureChk::TaskSetup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "SD_PpmuVoltageMeasureChk::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
  dcvUtil->setDutsafe(iPins, false);
}
// PPMU Voltage Measure Calibration is done by measuring the PPMU Measure Voltage using the
// onboard ADC. Since there is one ADC per PE and 7 PE's we can test 7 pins on each card
// in parallel. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus
SD_PpmuVoltageMeasureChk::Execute(const utl_IPinML& iPins) {
  GetParams();
  using namespace UTL;
  bool dlogPassed(true);

  const unsigned int numSamples = 100;
  //   const double iZero = 0.0;

  if (debugPrint()) std::cout << "SD_PpmuVoltageMeasureChk::Execute()" << std::endl;

  GenericDlog::useRegistry(SD1_ck_Registry);
  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  //   char  datastr[1024];
  char mvDlogMsg[64];

  int numPins(0);

  double mvMaxLimit(0.0);
  double mvMinLimit(0.0);

  PinGroupFilter filtPins(iPins, 1);
  utl_IPinML filtIPinML(filtPins.PinMLGroup());
  PinML filtPinMLstage2(UTL_GetPinMLFromPgid(filtIPinML.GetPgid()));
  int mvDlogId(0);
  int tstPtIndex(0);

  // don't run if no pins are configured
  numPins = filtIPinML.GetNumPins();

  if (numPins > 0) {
    PpmuMVCalfactors data;

    double step = 0.0;
    utl_IPinML pin;

    float gpmu_i = 100.0e-3;

    Core::Resource rsrc;
    PpmuDcvUtil *DCV_AdcMeasUtil = PpmuDcvUtil::getInstance();

    data.pinInfoStatusData1D.assign(numPins, DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

    if (numTestPoints > 1)
      step = (mvHighPt - mvLowPt) / (numTestPoints - 1);
    else
      step   = 0;
  
    SlotIPinMLMap slotPinGrpMap(filtPins.SlotPinMLGroupMap()); // pins sorted by slot
    SlotIPinMLMap::iterator slotItr;
    CageIPinMLMap cagePinGrpMap(filtPins.CagePinMLGroupMap()); // pins sorted by cage
    CageIPinMLMap::iterator cageItr;

    double testPt = 0.0;
    double exp = 0.0;
    double specLo = 0.0;
    double specHi = 0.0;
    int gpmuSlot = 0;

    DiagSupportLib::GetTaskLimits("MV", exp, specLo, specHi, 0, 0, 0);

    for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //loop through test points
      ++mvDlogId;

      testPt = mvLowPt + (step * tstPtIndex);

      if (fabs(testPt) < 1.0)
        sprintf(mvDlogMsg, "DMM Meas THCTL FV @ %6.3f mV", testPt * 1000);
      else
        sprintf(mvDlogMsg, "DMM Meas THCTL FV @ %6.3f V", testPt);
         
      mvMaxLimit = testPt + specHi;
      mvMinLimit = testPt + specLo;

      double dmmMeas(0.0);
      //force V with g_pmu
      int dataIdx = 0;
      for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++) {  //loop through all cages under test
        utl_IPinML thisCageIPinMl = ((*cageItr).second); // this contains all the pins for this cage
        utl_IPinMLIter pinIter(thisCageIPinMl.Begin()); // this contains the first pin in this cage
        gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;
        g_pmu->init(gpmuSlot);

        //close relays on THCTL using OPTO switches
        UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHS_BHF", true); //manually switch K41 (THCTL). Connects CalBus HS to CalBus HF.
        UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLS_BLF", true); //manually switch K44 (THCTL). Connects CalBus LS to CalBus LF.

        //force Voltage with THCTL
        g_pmu->force(gpmuSlot, 1, testPt, testPt, gpmu_i, gpmu_i, DcvPmu::ForceVoltage);
        g_pmu->close_relay_cal_bus(gpmuSlot, 1);
        g_pmu->gate_on(gpmuSlot, 1);

        dmmMeas = 0.0;

        dmmMeas = testPt;
      
        if (UTL_SYSTEMDIAG::IsSimulationMode()) {
          dmmMeas = testPt;
        }

        //STAGE 2
        if (thisCageIPinMl.GetNumPins() > 0) {
          ++mvDlogId;

          PinML thisCagePinMl(UTL_GetPinMLFromPgid(thisCageIPinMl.GetPgid()));
      
          if (fabs(testPt) < 1.0)
            sprintf(mvDlogMsg, "MV @ %6.3f mV", testPt * 1000);
          else
            sprintf(mvDlogMsg, "MV @ %6.3f V", testPt);
            
          PpmuDriverControl ppmuDriverControl;

          VIDIAG.ConnectDCV(thisCagePinMl, VI_TO_DUT, VI_MODE_VM);

          //connect MPT backplane relays - Guard,HS,LS
          DCV_AdcMeasUtil->connectCalBusToBackplane(thisCageIPinMl, PpmuDcvUtil::CAL_BUS_CONNECT);
      
          //connect ppmu bus to cal bus
          DCV_AdcMeasUtil->connectPpmutoCalBus(thisCageIPinMl, PpmuDcvUtil::PPMU_CONNECT);    
      
          //connect internal ES/EF (per PEIC)
          DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(thisCageIPinMl, PpmuDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);

          UTL::FloatM simVal = testPt;
          FloatM1D result;

          //open internal range select relays of PEIC which isolates the driver from the PPMU output(must restore at end of test)
          ppmuDriverControl.Disconnect(thisCageIPinMl);

          PpmuDcvUtil::getInstance()->checkLevelsBusy(thisCageIPinMl, settlingDelay);

          //use ppmu to measure
          VIDIAG.StartMeasureDCV(
            thisCagePinMl, //PinML
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            MAX_VFORCE_RANGE, // voltage force range
            numSamples, //number of samples averaged
            0.1); //delay
      

          VIDIAG.ReadMeasureAverage(thisCagePinMl, result, simVal);
            
          double dmmShift = dmmMeas - testPt;//for datalogging

          int vectorIdx = 0;
          for (utl_IPinMLIter pinIter(thisCageIPinMl.Begin()); !pinIter.End(); ++pinIter) {
            if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
            rsrc = pinIter->GetTesterBusResourceItem();
            data.pinInfoStatusData1D[dataIdx].slot = rsrc.getSlotId();
            data.pinInfoStatusData1D[dataIdx].chNum = rsrc.getInstrRelativeId();
            data.pinInfoStatusData1D[dataIdx].expect1D.push_back(dmmMeas); //if pass set expect to dmm meas
            data.pinInfoStatusData1D[dataIdx].meas1D.push_back(result[SITE_1][vectorIdx]);

            if (!DCV::GenericDlog::DLog(
              mvDlogId,    //testINumber
              data.pinInfoStatusData1D[dataIdx].slot,   //slot
              data.pinInfoStatusData1D[dataIdx].chNum+1,  //channel
              data.pinInfoStatusData1D[dataIdx].meas1D[tstPtIndex] + dmmShift,   //value
              testPt, //expected
              mvMinLimit,  //loLimit
              mvMaxLimit,  //hiLimit
              DCV::DLOG_SCALE_AUTO,  //displayScaling
              DCV::DLOG_UNIT_VOLT,   //baseUnit
              mvDlogMsg,             //comment
              DCV::DlogDefaultPrecision, //numDigits
              DCV::STDF_RATIO_LINEAR
              ))
            {
              data.pinInfoStatusData1D[dataIdx].isPass = false;
              dlogPassed = false;
            } else {
              if (dlogPassed != false) {
                dlogPassed = true;
              }
            }
            ++vectorIdx;
            ++dataIdx;
          }//pinItr
          ppmuDriverControl.Restore(thisCageIPinMl); //need to move this to cleanup

          VIDIAG.DisconnectDCV(thisCagePinMl);
        }//thisCageIPinMl

        g_pmu->open_relay_cal_bus(gpmuSlot, 1);
        g_pmu->gate_off(gpmuSlot, 1);
      } //cageItr
    } //end for(tstPtIndex through cal points)

  } //if(numPins)
  
  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
SD_PpmuVoltageMeasureChk::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint()) std::cout << "SD_PpmuVoltageMeasureChk()" << std::endl;

  int gpmuSlot = 0;
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();

  PinGroupFilter filtPins(iPins, 1);
  CageIPinMLMap::iterator cageItr;
  CageIPinMLMap cagePinGrpMap(filtPins.CagePinMLGroupMap()); // pins sorted by cage

  for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++) {  //loop through all cages under test
    gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;
    //disconnect Voltage with THCTL
    g_pmu->gate_off(gpmuSlot, 1);
    g_dcv_meter->DisconnectDVM(gpmuSlot); // disconnect meter
    g_pmu->init(gpmuSlot); 
  }
  dcvUtil->init(iPins);

  dcvUtil->setDutsafe(iPins, true);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
SD_PpmuVoltageMeasureChk::UpdateCharParams(const utl_IPinML& iPins)
{
   if (debugPrint()) std::cout << "SD_PpmuVoltageMeasureChk::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
} // END PPMU VOLTAGE MEASURE
