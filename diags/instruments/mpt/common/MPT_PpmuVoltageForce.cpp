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
/// \file     MTP_PpmuVoltage.cpp
/// \brief    MTP PPMU Voltage Force Tasks
//
// History:
//            2013/01/08  -nbg- Created.
//
//***************************************************************************


#include <iostream>
#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "MPT_PpmuVoltageForce.h"  //class definition.
#include "MPTDiagUtil.h"
#include "UDSDiagSupport.h"
#include "../cal//MPT_CalSupport.h" //InitCalData()
#include "MptPpmuTestSupport.h" 
#include "UnisonDiagnosticDrivers.h"
#include "genericDlog.h"              // for GenericDlog::
#include "../check/MPT_Check_TestID_Registry.h"  // for MPT_check_Registry
#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace UTL;
using LTXC::Cosmos::MicroSecDelay;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_PPMU_VOLTAGE_FORCE") != 0);
   return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_PpmuVoltageForce::InitParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageForce::InitParams(const utl_IPinML& iPins)" << std::endl;

   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FV_high_pt", FV_high_pt, 1.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FV_low_pt", FV_low_pt, -0.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FV_num_pts", FV_num_pts, 4);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_PpmuVoltageForce::GetParams() {//GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_PpmuVoltageForce::GetParams()" << std::endl;
   DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", TaskMode);
   DCVAPI::DiagSupportAPI::GetCharParameter("FV_high_pt", FV_high_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("FV_low_pt", FV_low_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("FV_num_pts", FV_num_pts);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_PpmuVoltageForce::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageForce::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   viDriverWorkaround(iPins);
//    std::cout<<"Task Setup"<<std::endl;
//    PpmuRegisterDump(iPins);
}

// PPMU Voltage Force Calibration is done by measuring the PPMU Force Voltage using the
// onboard ADC. Since there is one ADC per PE and 7 PE's we can test 7 pins on each card
// in parallel. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus
MPT_PpmuVoltageForce::Execute(const utl_IPinML& iPins) {
   GetParams();
   bool dlogPassed(true);
   
   if (debugPrint()) std::cout << "MPT_PpmuVoltageForce::Execute()" << std::endl;
   
   if (TaskMode == 0)//checker
      GenericDlog::useRegistry(MPT_ck_Registry);
   else if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);
   
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
   
   char  datastr[1024];
   char  testattr[64];
   
   int numTestPoints = FV_num_pts;

   float        max_limit  = 0.0;
   float        min_limit  = 0.0;
   
   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0) {
      MptPpmuFVCalfactors data;

      if (TaskMode == 1 && LoadDefaultCal)
         data.MptInitCal(iPins); //initialize and load calfactors
      
      int testIncr = 0;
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
      
      TornadoDcvUtil *DCV_AdcMeasUtil = TornadoDcvUtil::getInstance();
      Core::Resource rsrc;

      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements
      std::vector<double> expect1D; //std::vector double for expected values

      if (TaskMode == 2){//verify
	 DiagSupportLib::GetTaskLimits("LowFVRange", exp, specLo, specHi, 0, 0, 0);
	 DiagSupportLib::GetTaskLimits("WideFVRange", exp, specLoWide, specHiWide, 0.0, 0.0, 0.0);
      }else{
 	 DiagSupportLib::GetTaskLimits("FV", exp, specLo, specHi, 0, 0, 0);
      }

      DCV_AdcMeasUtil->init(iPins);

      if (FV_num_pts > 1) step = (FV_high_pt - FV_low_pt) / (FV_num_pts - 1);
      else step   = 0;
      
      for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through test points
	 testIncr++;
         expect1D.push_back(double(FV_low_pt + step * tstPtIndex)); //add an element
	 
	 max_limit = expect1D[tstPtIndex] + specHi;
	 min_limit = expect1D[tstPtIndex] + specLo;	 
	 if (TaskMode < 2){//verify
	    if ((expect1D[tstPtIndex] <= 3.0) & (expect1D[tstPtIndex] >= 0.0)){
	       max_limit = expect1D[tstPtIndex] + specHiWide;
	       min_limit = expect1D[tstPtIndex] + specLoWide;	 
	    }
	 }
	 max_limit = expect1D[tstPtIndex] + specHi;
	 min_limit = expect1D[tstPtIndex] + specLo;	 

	 if (debugPrint())  std::cout<<"exp = "<<exp<<"  specLo = "<<specLo<<"  specHi = "<<specHi<<std::endl; 

	 //force voltage with PPMU

	 VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);//this is a no-op according to Anthony
	 VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()),VI_TO_DUT, VI_MODE_REMOTE);
	 VIDIAG.ForceVDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), expect1D[tstPtIndex]);
	 TIME.Wait(relaySettlingDelay);
	 VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_ON);//this is a no-op according to Anthony
	 TIME.Wait(dutSettlingDelay);
	 
	 int vectorIdx = 0;
	 for (pePinOffset = 0; pePinOffset < MPT_MAX_PINS_PER_PE; pePinOffset++) {
	    PinGroupFilter filtByPeGrpPinOffset(iPins, MPT_MAX_PINS_PER_PE, pePinOffset); // use pin filter to get one pin per PE for testing.
	    utl_IPinML pinInfoByPeGrpPinOffset(filtByPeGrpPinOffset.PinMLGroup());
	    
	    if (pinInfoByPeGrpPinOffset.GetNumPins() >0 ){ 

	    sprintf(datastr, "  PPMU FV");
	    if (fabs(expect1D[tstPtIndex]) < 1.0) sprintf(testattr, "FV @ %6.3f mV", expect1D[tstPtIndex] * 1000);
	    else sprintf(testattr, "FV @ %6.3f V", expect1D[tstPtIndex]);
	   
	    FloatS1D simValueS1D(pinInfoByPeGrpPinOffset.GetNumPins(), expect1D[tstPtIndex]);	   	    	   
	    FloatS1D adcMeas1D(pinInfoByPeGrpPinOffset.GetNumPins());
	    MicroSecDelay::wait(50000);

            //make PPMU to CalBus internal connections
	    DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);//1 per channel
	    DCV_AdcMeasUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_CONNECT_EF_AND_ES);//1 per PEIC

	    TIME.Wait(settlingDelay);
	    //make measurement
	    DCV_AdcMeasUtil->readADCVoltageMeasure(pinInfoByPeGrpPinOffset, //pgid containing max 1 pin per ADC
						   numSamples, //number of samples averaged
						   adcMeas1D, //returned ADC measurements
						   simValueS1D);//sim value

	 //    std::cout<<"meas setup"<<std::endl;
// 	    PpmuRegisterDump(pinInfoByPeGrpPinOffset);
 	    if (debugPrint()){
	       PERegisterDump(pinInfoByPeGrpPinOffset);
	       PpmuRegisterDump(pinInfoByPeGrpPinOffset);
	       PpmuDacReferenceDump(pinInfoByPeGrpPinOffset);
	       PpmuCalfactorDump(pinInfoByPeGrpPinOffset);
 	    }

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
					   testIncr,    //testINumber
					   data.pinInfoStatusData1D[vectorIdx].slot,   //slot
					   data.pinInfoStatusData1D[vectorIdx].chNum,  //channel
					   data.pinInfoStatusData1D[vectorIdx].meas1D[tstPtIndex],   //value
					   data.pinInfoStatusData1D[vectorIdx].expect1D[tstPtIndex], //expected
					   min_limit,  //loLimit
					   max_limit,  //hiLimit
					   DCV::DLOG_SCALE_AUTO,  //displayScaling
					   DCV::DLOG_UNIT_VOLT,   //baseUnit
					   testattr,             //comment
					   DCV::DlogDefaultPrecision, //numDigits
					   DCV::STDF_RATIO_LINEAR
					   ))
	       {
                  data.pinInfoStatusData1D[vectorIdx].isPass = false;
               } else if (dlogPassed != false) dlogPassed = true;
               vectorIdx++;
            }
	    DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);
	    DCV_AdcMeasUtil->connectPpmuBustoPeCalBus(pinInfoByPeGrpPinOffset, TornadoDcvUtil::PPMU_DISCONNECT_EF_AND_ES);//1 per PEIC
	 
	    }
         } //end for(pinPeOffset...)
      } //end for(tstPtIndex through cal points)

//calculate calfactors
      if (TaskMode == 1)//Cal
	 data.MptCalcAndStoreCal(ClearCoeffs_C2_C3);
   } //end    if (iPins.GetNumPins() > 0)
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_PpmuVoltageForce::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageForce::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   viDriverWorkaround(iPins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_PpmuVoltageForce::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageForce::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
//  END PPMU VOLTAGE FORCE

