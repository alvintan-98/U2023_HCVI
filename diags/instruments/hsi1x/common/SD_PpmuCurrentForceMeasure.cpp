
/*************************************************************************\
* (c) Copyright 2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     SD_PpmuCurrentForceMeasure.cpp
/// \brief    HSI2x PPMU Current Force/Measure Checker Task
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include "Unison.h"
#include "shmem_struct.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "dev/PinGroupFilter.h"
#include "PinSupport.h"
#include "SD_PpmuCurrentForceMeasure.h"  //class definition.
#include "UDSDiagSupport.h"
#include "common/SD_PpmuUtil.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "common/SD_PpmuTestSupport.h"
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "vi/diag/VIDiag.h"

#include "genericDlog.h"              // for GenericDlog::
#include "check/SD1_Check_TestID_Registry.h"  // for check_Registry
#include "verify/SD1_Verify_TestID_Registry.h"  // for verify_Registry
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "common/SD1_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
//   using namespace UTL;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("HSI2x_PPMU_CURRENT_FORCEMEASURE") != 0);
  return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void SD_PpmuCurrentForceMeasure::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForceMeasure::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", taskMode, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("Verbose", verbose, 0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("RangePctLimit", rangePctLimit, 0.4);
  DCVAPI::DiagSupportAPI::GetTaskParameter("TargetPctLimit", targetPctLimit, 0.0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FvLoadHighPt", fvLoadHighPt, 3.0);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FvLoadLowPt",  fvLoadLowPt, -0.25);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FimiHighPt", fimiHighPt, 20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("FimiLowPt",  fimiLowPt, -20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("NumTestPoints", numTestPoints, 4);
}

// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void SD_PpmuCurrentForceMeasure::GetParams()
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForceMeasure::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", taskMode);
  DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
  DCVAPI::DiagSupportAPI::GetTaskParameter("RangePctLimit", rangePctLimit, 0.4);
  DCVAPI::DiagSupportAPI::GetTaskParameter("TargetPctLimit", targetPctLimit, 0.0);
  DCVAPI::DiagSupportAPI::GetCharParameter("FvLoadHighPt", fvLoadHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("FvLoadLowPt", fvLoadLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("FimiHighPt", fimiHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("FimiLowPt", fimiLowPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("NumTestPoints", numTestPoints);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void SD_PpmuCurrentForceMeasure::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForceMeasure::TaskSetup(const utl_IPinML& iPins)" << std::endl;

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.ForceV(pins, 0.0);
  PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
  VI.Disconnect(pins);
}

// PPMU Current Force Calibration is done by forcing a current through the cal resistor 
// with the PPMU and measuring the resultant voltage across the resistor with the ADC. 
// Since there are only one set of cal resistors, only one pin per card can be tested
// at a time. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus SD_PpmuCurrentForceMeasure::Execute(const utl_IPinML& iPins)
{
  GetParams();
  bool dlogPassed(true);
  double iRange = 0.0;
  float specIRange = 0.0;

  if (debugPrint())
    std::cout << "SD_PpmuCurrentForceMeasure::Execute()" << std::endl;
  std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

  if(taskName.find("Range A") != std::string::npos) {
    iRange = 25.0e-3;
    specIRange = 25.0e-3;
  } else if(taskName.find("Range B") != std::string::npos ) {
    iRange = 4.096e-3;
    specIRange = 4.0e-3;
  } else if(taskName.find("Range C") != std::string::npos ) {
    iRange = 409.6e-6;
    specIRange = 400.0e-6;
  } else if(taskName.find("Range D") != std::string::npos ) {
    iRange = 40.96e-6;
    specIRange = 40.0e-6;
  } else if(taskName.find("Range E") != std::string::npos ) {
    iRange = 4.096e-6;
    specIRange = 4.0e-6;
  }

  //   char  datastr[1024];
  char  testattr[64];

  if (taskMode == 1) // check
    GenericDlog::useRegistry(SD1_ck_Registry);
  else if (taskMode == 3) // verify
    GenericDlog::useRegistry(SD1_vrf_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  float max_limit  = 0.0;
  float min_limit  = 0.0;
  double exp = 0.0;
  
  PpmuDcvUtil *DCV_AdcMeasUtil = PpmuDcvUtil::getInstance();

  // need at least 2 pins to test
  if (iPins.GetNumPins() > 0) {

    int testIncr   = 0;
    int tstPtIndex = 0;
    double tstPt   = 0.0;
    double step    = 0.0;
    float loadPinV = 0.0;

    const unsigned int numSamples = 100;

    vector<int> evenPinsList;
    vector<int> oddPinsList;

    for (int pairIdx = 0; pairIdx < Helios::MAX_DUTCHANNELS_PER_PORT*Helios::MAX_PORTS_PER_BOARD; ) {
      evenPinsList.push_back(PMU_CHANNEL_MAP[pairIdx]);
      oddPinsList.push_back(PMU_CHANNEL_MAP[pairIdx + 1]);
      pairIdx+=2;
    }

    PinGroupFilter evenPinFilter(iPins, evenPinsList);
    PinGroupFilter oddPinFilter (iPins, oddPinsList );

    utl_IPinML evenPins(evenPinFilter.PinMLGroup());
    utl_IPinML oddPins(oddPinFilter.PinMLGroup());
    utl_IPinML *testIpinML;
    utl_IPinML *loadIpinML;

    if (numTestPoints > 1)
      step = (fimiHighPt - fimiLowPt) / (numTestPoints - 1);
    else
      step   = 0;
      
    for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through test points
      testIncr++;
      tstPt = fimiLowPt + (step * tstPtIndex);
      max_limit = tstPt + (specIRange*rangePctLimit + fabs(tstPt)*targetPctLimit);
      min_limit = tstPt - (specIRange*rangePctLimit + fabs(tstPt)*targetPctLimit);
      loadPinV = (tstPt < 0)  ? fvLoadHighPt : fvLoadLowPt;
      UTL::FloatM simVal = tstPt;
   
      int vectorIdx = 0;
      
      int numEvenPins = evenPins.GetNumPins();
      int numOddPins = oddPins.GetNumPins();
      PpmuDriverControl dcvPmuControl;
   
      if ( (numEvenPins != 0) || (numOddPins != 0) ) {
        if (numEvenPins != numOddPins) {
          cout<<"Must select neighboring even/odd pin pairs for testing"<<endl;
          return  DCVAPI::DIAGSTATUS_FAIL;
        }

        VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
        VI.Connect(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_ON);

        for (int ii = 0; ii < 2; ii++) {  //test even pins then odd pins
          if (ii == 0) {
            testIpinML = &evenPins;
            loadIpinML = &oddPins;
          } else {
            testIpinML = &oddPins;
            loadIpinML = &evenPins;
          }
         
          // 1 per channel
          DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(iPins, PpmuDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);
         
          // Force 0 V on load pins to make sure the load pins are in the force voltage mode
          // since they are switched from the test pins.
          VI.Force(
            UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), //PinML
            VI_FORCE_V,
            0.0, //value
            MAX_VFORCE_RANGE, // voltage force range
            MAX_ICLAMP, //clamp hi
            MIN_ICLAMP); //clamp lo
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
         
          VI.SetMeasureIRange(UTL_GetPinMLFromPgid(iPins.GetPgid()), iRange);
         
          //Force current with test pins
          VI.Force(
            UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), //PinML
            VI_FORCE_I,
            tstPt,//value
            iRange, // current force range
            MAX_VCLAMP,
            MIN_VCLAMP);  
         
          //Force voltage on load pins
          VI.Force(
            UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), //PinML
            VI_FORCE_V,
            loadPinV, //value
            MAX_VFORCE_RANGE, // voltage force range
            MAX_ICLAMP, //clamp hi
            MIN_ICLAMP); //clamp lo
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
         
          if (taskMode == 1) // using tight loop for checker but not for verify
            dcvPmuControl.SetFeedbackType(*loadIpinML, PpmuDriverControl::DCV_PPMU_FB_TIGHT);
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
         
          if (fabs(tstPt) < 1.0e-6)
            sprintf(testattr, "FI/MI @ %4.4f nA, FV = %4.4f V", tstPt * 1.0e9, loadPinV);
          else if (fabs(tstPt) < 1.0e-3)
            sprintf(testattr, "FI/MI @ %4.4f uA, FV = %4.4f V", tstPt * 1.0e6, loadPinV);
          else
            sprintf(testattr, "FI/MI @ %4.4f mA, FV = %4.4f V", tstPt * 1.0e3, loadPinV);
         
          //Measure current with test pins
          VI.SetMeasureSamples(UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), numSamples); 
          FloatM1D resultsM1D;
          VI.MeasureIAverage(UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), resultsM1D, simVal);
         
          int measIdx = 0;
          for (utl_IPinMLIter pinItr = (*testIpinML).Begin(); !pinItr.End(); ++pinItr) {
            if (tr_sp->reset_flag != EVs_RUN_MODE) 
              return DCVAPI::DIAGSTATUS_NO_STATUS;
            const Core::ResourceItem &rsrc(pinItr->GetTesterBusResourceItem());
       
            dlogPassed &= DCV::GenericDlog::DLog(
              testIncr,    //testINumber
              rsrc.getSlotId(),   //slot
              rsrc.getInstrRelativeId()+1,  //channel
              resultsM1D[SITE_1][measIdx],   //value
              tstPt, //expected
              min_limit,  //loLimit
              max_limit,  //hiLimit
              DCV::DLOG_SCALE_AUTO, //displayScaling
              DCV::DLOG_UNIT_AMP,   //baseUnit
              testattr,             //comment
              DCV::DlogDefaultPrecision, //numDigits
              DCV::STDF_RATIO_LINEAR
              );
            vectorIdx++;
            measIdx++;
          }//pinIter

          //cleanup
          VI.Force(
            UTL_GetPinMLFromPgid((*testIpinML).GetPgid()),
            VI_FORCE_I,
            0.0,//value
            iRange, // current force range
            MAX_VCLAMP,
            MIN_VCLAMP);
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
          VI.Force(
            UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()),
            VI_FORCE_V,
            0.0, //value
            MAX_VFORCE_RANGE, // voltage force range
            MAX_ICLAMP, //clamp hi
            MIN_ICLAMP); //clamp lo
          VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
          PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
         
          //1 per channel
          DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(iPins, PpmuDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
        }//for(ii...)
      }//numpins      
    }//end for(tstPtIndex)
  }//if(numPins > 0)

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void SD_PpmuCurrentForceMeasure::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForceMeasure::TaskCleanup(const utl_IPinML& iPins)" << std::endl;

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.ForceV(pins, 0.0);
  PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay);
  VI.Disconnect(pins);
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void SD_PpmuCurrentForceMeasure::UpdateCharParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentForceMeasure::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}

