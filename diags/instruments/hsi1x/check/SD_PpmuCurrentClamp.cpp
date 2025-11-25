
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
/// \file     SD_PpmuCurrentClamp.cpp
/// \brief    HSI2x PPMU Current Clamp Tasks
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
#include "SD_PpmuCurrentClamp.h"  //class definition.
#include "common/SD_PpmuUtil.h"
#include "UDSDiagSupport.h"
#include "cal/SD_PpmuCalSupport.h" //InitCalData()
#include "common/SD_PpmuTestSupport.h"  //DC specs and global vars
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"

#include "genericDlog.h"              // for GenericDlog::
#include "check/SD1_Check_TestID_Registry.h"
#include "cal/SD1_Cal_TestID_Registry.h"
#include "verify/SD1_Verify_TestID_Registry.h"
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "vi/diag/VIDiag.h"
#include "DcvDlogControl.h"  //
#include "common/SD1_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace UTL;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("HSI2x_PPMU_CURRENT_CLAMP") != 0);
  return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void SD_PpmuCurrentClamp::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentClamp::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode",  taskMode,    0     );
  DCVAPI::DiagSupportAPI::GetTaskParameter("IchHighPt", ichHighPt,  20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("IchLowPt",  ichLowPt,    8.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("IchNumPts", ichNumPts,   4     );
  DCVAPI::DiagSupportAPI::GetTaskParameter("IclHighPt", iclHighPt,  -8.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("IclLowPt",  iclLowPt,  -20.0e-3);
  DCVAPI::DiagSupportAPI::GetTaskParameter("IclNumPts", iclNumPts,   4     );
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void SD_PpmuCurrentClamp::GetParams()
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentClamp::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode",  taskMode );
  DCVAPI::DiagSupportAPI::GetCharParameter("IchHighPt", ichHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("IchLowPt",  ichLowPt );
  DCVAPI::DiagSupportAPI::GetCharParameter("IchNumPts", ichNumPts);
  DCVAPI::DiagSupportAPI::GetCharParameter("IclHighPt", iclHighPt);
  DCVAPI::DiagSupportAPI::GetCharParameter("IclLowPt",  iclLowPt );
  DCVAPI::DiagSupportAPI::GetCharParameter("IclNumPts", iclNumPts);
  DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", loadDefaultCal, true);
  DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffsC2C3", clearCoeffsC2C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void SD_PpmuCurrentClamp::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint())
    std::cout << "SD_PpmuCurrentClamp::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   
  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
  dcvUtil->init(iPins);

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  VI.Initialize(pins);
  dcvUtil->setDutsafe(iPins, false);
}

// The current clamp calibration will be performed on half of the card pins at a time
// in parallel. The even pins will be set to force a voltage into the odd pins. The
// odd pins will be set to a voltage higher or lower than the even pins depending on
// whether the high clamp or low clamp is being calibrated. The resultant current will
// be measured by the PPMU measure current circuit. The roles of the even and odd pins
// will then be reversed and the above procedure repeated.  This is done for each of
// the five current ranges.  Multiple MPT boards will be run in parallel.
LTXC::DCVAPI::DiagStatus SD_PpmuCurrentClamp::Execute(const utl_IPinML& iPins)
{
  bool dlogPassed(true);
  GetParams();

  if (debugPrint())
    std::cout << "SD_PpmuCurrentClamp::Execute()" << std::endl;

  char  testattr[64];
  double specIRange = 0;

  if (taskMode == 1)//checker
    GenericDlog::useRegistry(SD1_ck_Registry);
  else if (taskMode == 2)//cal
    GenericDlog::useRegistry(SD1_cal_Registry);
  else//verify
    GenericDlog::useRegistry(SD1_vrf_Registry);
  std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  double iRange = 0.0;
  int taskRng = LTXC::Helios::RANGEI_25_mA;
  if (taskName.find("Range A") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_25_mA;
    iRange = 25.00e-3;
    specIRange = 25.0e-3;
  } else if (taskName.find("Range B") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_4_mA;
    iRange = 4.096e-3;
    specIRange = 4.0e-3;
  } else if (taskName.find("Range C") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_400_uA;
    iRange = 409.6e-6;
    specIRange = 400.0e-6;
  } else if (taskName.find("Range D") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_40_uA;
    iRange = 40.96e-6;
    specIRange = 40.0e-6;
  } else if (taskName.find("Range E") != std::string::npos) {
    taskRng = LTXC::Helios::RANGEI_4_uA;
    iRange = 4.096e-6;
    specIRange = 4.0e-6;
  }

  float        max_limit  = 0.0;
  float        min_limit  = 0.0;

  // don't run if no pins are configured
  if (iPins.GetNumPins() > 0) {
    int testIncr = 0;
    int tstPtIndex = 0;
    int clampType = 0;
    int numTestPoints = 0;
    int numAverages = 100;
    double tstPt = 0.0;
    double step = 0.0;
    double iclampHighPt = 0.0;
    double iclampLowPt  = 0.0;
    double exp = 0.0;
    double specLo = 0.0;
    double specHi = 0.0;

    PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
    Core::Resource rsrc;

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
    PpmuDriverControl dcvPmuControl;

    DiagSupportLib::GetTaskLimits("CI_Percent", exp, specLo, specHi, 0, 0, 0);

    //only cal ISRC mode. check and verify both modes.
    if (taskMode == 2) //cal
      clampType = ISRC_CLAMP;
    else 
      clampType = ISNK_CLAMP;

    for (; clampType < CLAMP_MAX_TYPE; clampType++) {
      numTestPoints = (clampType == ISRC_CLAMP) ? ichNumPts : iclNumPts;
      iclampHighPt = (clampType == ISRC_CLAMP) ? ichHighPt : iclHighPt;
      iclampLowPt  = (clampType == ISRC_CLAMP) ? ichLowPt  : iclLowPt;
      testIncr = 100000 * clampType;

      float loadPinV = (clampType == ISRC_CLAMP) ? -1.0 :  3.25;
      float testPinV = (clampType == ISRC_CLAMP) ?  3.25 : -1.0;
   
      PpmuCICalfactors data(taskRng);
      if (taskMode == 2 && loadDefaultCal)
        data.PpmuInitCal(iPins); //initialize and load calfactors
      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements


      if (numTestPoints > 1)
        step = (iclampHighPt - iclampLowPt) / (numTestPoints - 1);
      else
        step   = 0;

      int numEvenPins = evenPins.GetNumPins();
      int numOddPins = oddPins.GetNumPins();
      if ( (numEvenPins != 0) || (numOddPins != 0) ) {
        if (numEvenPins != numOddPins) {
          cout<<"Must select neighboring even/odd pin pairs for testing"<<endl;
          return  DCVAPI::DIAGSTATUS_FAIL;
        }

        //connect PPMU load pins to PEIC internal calbus
        dcvUtil->connectPpmuInternaltoPpmuBus(iPins, PpmuDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);
   
        VIDIAG.DisconnectDCV( UTL_GetPinMLFromPgid(iPins.GetPgid()) );
   
        VI.SetMeasureIRange (UTL_GetPinMLFromPgid(iPins.GetPgid()), iRange);      
        VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()),VI_TO_DUT, VI_MODE_REMOTE);

        for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through test points
          testIncr++;
          int ii = 0;

          tstPt = iclampLowPt + (step * tstPtIndex);

          if ((taskMode == 1) && (tstPt < 0.0))//checker
            DcvDlogControl::SetStdfEnable(false);
          else
            DcvDlogControl::SetStdfEnable(true);

          if (fabs(tstPt) < 1.0e-6)
            sprintf(testattr, "Iclamp @ %4.4f nA", tstPt * 1.0e9);
          else if (fabs(tstPt) < 1.0e-3)
            sprintf(testattr, "Iclamp @ %4.4f uA", tstPt * 1.0e6);
          else
            sprintf(testattr, "Iclamp @ %4.4f mA", tstPt * 1.0e3);
      
          max_limit = tstPt + ((specHi/100.0)*specIRange);
          min_limit = tstPt + ((specLo/100.0)*specIRange);
        
          UTL::FloatM simVal = tstPt;
          int vectorPinIdx = 0;
      
          for (ii = 0; ii < 2; ii++) {  //test even pins then odd pins 
            utl_IPinML *loadIPinML = (ii == 0) ? &oddPins  : &evenPins;
            utl_IPinML *testIPinML = (ii == 0) ? &evenPins : &oddPins;
            
            //Force voltage on load pins
            VIDIAG.ForceDCV(
              UTL_GetPinMLFromPgid((*loadIPinML).GetPgid()), //PinML
              VI_FORCE_V,
              loadPinV,//value
              MAX_VFORCE_RANGE, // voltage force range
              MAX_ICLAMP, //clamp hi
              MIN_ICLAMP  //clamp lo
            );
      
            //Force voltage on test pins
            VIDIAG.ForceDCV(
              UTL_GetPinMLFromPgid((*testIPinML).GetPgid()), //PinML
              VI_FORCE_V,
              testPinV,//value
              MAX_VFORCE_RANGE, // voltage force range
              fabs(tstPt), //clamp hi
              -fabs(tstPt) //clamp lo
            );
      
            VI.SetMeasureIRange (UTL_GetPinMLFromPgid(iPins.GetPgid()), iRange);      
            VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()),VI_TO_DUT, VI_MODE_REMOTE);

            //measure current with PPMU
            FloatM1D resultM1D;
            dcvPmuControl.SetFeedbackType(*loadIPinML, PpmuDriverControl::DCV_PPMU_FB_TIGHT);
            dcvPmuControl.SetFeedbackType(*testIPinML, PpmuDriverControl::DCV_PPMU_FB_REMOTE);

            VI.SetMeasureSamples(UTL_GetPinMLFromPgid((*testIPinML).GetPgid()), numAverages);
            PpmuDcvUtil::getInstance()->checkLevelsBusy(iPins, dutSettlingDelay+iRngSettlingDelay[taskRng]);
            VI.MeasureIAverage(UTL_GetPinMLFromPgid((*testIPinML).GetPgid()), resultM1D, simVal);
      
            int measIdx = 0;
            for (utl_IPinMLIter pinIter((*testIPinML).Begin()); !pinIter.End(); ++pinIter) {
              if (tr_sp->reset_flag != EVs_RUN_MODE)
                return DCVAPI::DIAGSTATUS_NO_STATUS;
              rsrc = pinIter->GetTesterBusResourceItem();
              data.pinInfoStatusData1D[vectorPinIdx].slot = rsrc.getSlotId();
              data.pinInfoStatusData1D[vectorPinIdx].chNum = rsrc.getInstrRelativeId();
              data.pinInfoStatusData1D[vectorPinIdx].expect1D.push_back(tstPt);
              data.pinInfoStatusData1D[vectorPinIdx].meas1D.push_back(resultM1D[SITE_1][measIdx]);
         
              if (!DCV::GenericDlog::DLog(
                testIncr,  //testINumber
                data.pinInfoStatusData1D[vectorPinIdx].slot,    // slot
                data.pinInfoStatusData1D[vectorPinIdx].chNum+1,   //channel
                data.pinInfoStatusData1D[vectorPinIdx].meas1D[tstPtIndex],  //value
                data.pinInfoStatusData1D[vectorPinIdx].expect1D[tstPtIndex], //expected
                min_limit,                 //loLimit
                max_limit,                 //hiLimit
                DCV::DLOG_SCALE_AUTO,  //displayScaling
                DCV::DLOG_UNIT_AMP,   //baseUnit
                testattr,             //comment
                DCV::DlogDefaultPrecision, //numDigits
                DCV::STDF_RATIO_LINEAR
              ))
              {
                data.pinInfoStatusData1D[vectorPinIdx].isPass = false;
              } else if (dlogPassed != false)
                dlogPassed = true;
              vectorPinIdx++;
              measIdx++;
            } //pinIter
          }// even/odd pins   
        } //end for(tstPtIndex through test points)
        //cleanup
        VIDIAG.ForceVDCV( UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0 );
        VIDIAG.DisconnectDCV( UTL_GetPinMLFromPgid(iPins.GetPgid()) );
        //1 per channel
        dcvUtil->connectPpmuInternaltoPpmuBus(iPins, PpmuDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);     
      }//numPins()
      // Calculate  calibration factors        
      if (taskMode == 2)//Cal
        data.PpmuCalcAndStoreCal(clearCoeffsC2C3, loadDefaultCal);
    } //clampType
  } //if(numPins > 0)
  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
SD_PpmuCurrentClamp::TaskCleanup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "SD_PpmuCurrentClamp()" << std::endl;

  DcvDlogControl::SetStdfEnable(true);

  PpmuDriverControl dcvPmuControl;
  dcvPmuControl.SetFeedbackType(iPins, PpmuDriverControl::DCV_PPMU_FB_REMOTE);

  PpmuDcvUtil *dcvUtil = PpmuDcvUtil::getInstance();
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
SD_PpmuCurrentClamp::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "SD_PpmuCurrentClamp::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;

} //  END PPMU Current Clamp


