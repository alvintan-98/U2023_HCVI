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
#include "MPT_PpmuVoltageMeasure.h"  //class definition.
#include "MPTDiagUtil.h"
#include "UDSDiagSupport.h"
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "MptPpmuTestSupport.h"  //DC specs and global vars
#include "include/user/UnisonDiag.h"
// These header files include various API's useful for diagnostics.
#include "DcvPmu.h"
#include "DcvMeter.h"                      //SYSTEM DMM
#include "genericDlog.h"              // for GenericDlog::
#include "../check/MPT_Check_TestID_Registry.h"  // for MPT_check_Registry
#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry
#include "utl_PinML.h"               // for utl_IPinML

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
//using namespace UTL; 

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_PPMU_VOLTAGE_MEASURE") != 0);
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
MPT_PpmuVoltageMeasure::InitParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageMeasure::InitParams(const utl_IPinML& iPins)" << std::endl;

   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("MV_high_pt", MV_high_pt, 1.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("MV_low_pt", MV_low_pt, -0.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("MV_num_pts", MV_num_pts, 3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_PpmuVoltageMeasure::GetParams() {//GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_PpmuVoltageMeasure::GetParams()" << std::endl;
   DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", TaskMode);
   DCVAPI::DiagSupportAPI::GetCharParameter("MV_high_pt", MV_high_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("MV_low_pt", MV_low_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("MV_num_pts", MV_num_pts);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_PpmuVoltageMeasure::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageMeasure::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   viDriverWorkaround(iPins);
}
// PPMU Voltage Measure Calibration is done by measuring the PPMU Measure Voltage using the
// onboard ADC. Since there is one ADC per PE and 7 PE's we can test 7 pins on each card
// in parallel. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus
MPT_PpmuVoltageMeasure::Execute(const utl_IPinML& iPins) {
   GetParams();
   using namespace UTL;
   bool dlogPassed(true);

   const unsigned int numSamples = 100;
   //   const double iZero = 0.0;

   if (debugPrint()) std::cout << "MPT_PpmuVoltageMeasure::Execute()" << std::endl;

   if (TaskMode == 0)//checker
      GenericDlog::useRegistry(MPT_ck_Registry);
   else if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   //   char  datastr[1024];
   char  testattr[64];

   int numPins = 0;
   int numTestPoints = MV_num_pts;

   float        max_limit  = 0.0;
   float        min_limit  = 0.0;

   PinGroupFilter filtPins(iPins, 1);
   utl_IPinML filtIPinML(filtPins.PinMLGroup());
   PinML filtPinMLstage2(UTL_GetPinMLFromPgid(filtIPinML.GetPgid()));
   int testIncr = 0;
   int tstPtIndex = 0;

   // don't run if no pins are configured
   numPins = filtIPinML.GetNumPins();

   if (numPins > 0) {
      MptPpmuMVCalfactors data;

      if (TaskMode == 1 && LoadDefaultCal)
	 data.MptInitCal(iPins); //initialize and load calfactors


      if(TaskMode > 0){ //cal,ver
	 g_dcv_meter->meter_reset();
	 double m_resolution = 0.0001;
	 g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_NULL_RANGE, DcvMeter::DCVM_FAST_RATE, m_resolution); //need to set range based on test_pt
      }

      double step = 0.0;
      utl_IPinML pin;

      float gpmu_i = 100.0e-3;

      Core::Resource rsrc;
      TornadoDcvUtil *DCV_AdcMeasUtil = TornadoDcvUtil::getInstance();

      data.pinInfoStatusData1D.assign(numPins, DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

      if (numTestPoints > 1) step = (MV_high_pt - MV_low_pt) / (numTestPoints - 1);
      else step   = 0;
  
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
	 testIncr++;

         testPt = MV_low_pt + (step * tstPtIndex);

	 if (fabs(testPt) < 1.0) sprintf(testattr, "DMM Meas THCTL FV @ %6.3f mV", testPt * 1000);
	 else sprintf(testattr, "DMM Meas THCTL FV @ %6.3f V", testPt);
         
	 max_limit = testPt + specHi;
	 min_limit = testPt + specLo;

	 double dmmMeas(0.0);
	 //force V with g_pmu
	 int dataIdx = 0;
         for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++) {  //loop through all cages under test
            utl_IPinML thisCageIPinMl = ((*cageItr).second); // this contains all the pins for this cage
            utl_IPinMLIter pinIter(thisCageIPinMl.Begin()); // this contains the first pin in this cage
            gpmuSlot = ((*cageItr).first) ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;
            g_pmu->init(gpmuSlot);

	    //TODO change to use OPTO

	    //close relays on THCTL using OPTO switches
            UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHS_BHF", true); //manually switch K41 (THCTL). Connects CalBus HS to CalBus HF.
            UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLS_BLF", true); //manually switch K44 (THCTL). Connects CalBus LS to CalBus LF.

	    if (TaskMode > 0){ //cal,ver
	       UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BHF_DHF", true); //manually switch K42 (THCTL). Connects CalBus HF to DMM HF.
	       UTL::SYSTEMDIAG.SetRelay(gpmuSlot, "R_BLF_DLF", true); //manually switch K43 (THCTL). Connects CalBus LF to DMM LF.
	    }	    
	    //force Voltage with THCTL
            g_pmu->force(gpmuSlot, 1, testPt, testPt, gpmu_i, gpmu_i, DcvPmu::ForceVoltage);
	    g_pmu->close_relay_cal_bus(gpmuSlot, 1);
	    g_pmu->gate_on(gpmuSlot, 1);

	    dmmMeas = 0.0;

	    if (TaskMode > 0){ //cal,ver
	      //take dmm Meas
	      TIME.Wait(settlingDelay);
	       g_dcv_meter->make_meter_measurement(dmmMeas, testPt);
	    } else{
	       dmmMeas = testPt;
	    }
	    
	    if (UTL_SYSTEMDIAG::IsSimulationMode()) {
	       dmmMeas = testPt;
	    }

	    //dlog measurement
 	    if (TaskMode > 0){
               char dlogMsg[256];
               std::string const statusStr((dmmMeas >= min_limit && dmmMeas <= max_limit) ? "PASS" : "FAIL");
               snprintf(dlogMsg, sizeof(dlogMsg), "Slot %-2d: "
                  "GPMU Measured: %0.2fV, Expected: %0.2fV, "
                  "Low Limit: %0.2fV, High Limit: %0.2fV, Status: %s", 
                  gpmuSlot, dmmMeas, testPt, min_limit, max_limit, statusStr.c_str());
               DCV::GenericDlog::DLogTestMessage(0, dlogMsg);
	    }

            //STAGE 2
            if (thisCageIPinMl.GetNumPins() > 0) {
               testIncr++;

               PinML thisCagePinMl(UTL_GetPinMLFromPgid(thisCageIPinMl.GetPgid()));
	    
	       if (fabs(testPt) < 1.0) sprintf(testattr, "MV @ %6.3f mV", testPt * 1000);
	       else sprintf(testattr, "MV @ %6.3f V", testPt);
            
	       PpmuDriverControl ppmuDriverControl;

	       VIDIAG.ConnectDCV(thisCagePinMl, VI_TO_DUT, VI_MODE_VM);

	       //connect MPT backplane relays - Guard,HS,LS
	       DCV_AdcMeasUtil->connectCalBusToBackplane(thisCageIPinMl, TornadoDcvUtil::CAL_BUS_CONNECT);
	    
	       //connect ppmu bus to cal bus
	       DCV_AdcMeasUtil->connectPpmutoCalBus(thisCageIPinMl, TornadoDcvUtil::PPMU_CONNECT);    
	    
	       //connect internal ES/EF (per PEIC)
	       DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(thisCageIPinMl, TornadoDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);

               UTL::FloatM simVal = testPt;
	       FloatM1D result;

	       //open internal range select relays of PEIC which isolates the driver from the PPMU output(must restore at end of test)
	       ppmuDriverControl.Disconnect(thisCageIPinMl);

	       TIME.Wait(settlingDelay);

               //use ppmu to measure
	       VIDIAG.StartMeasureDCV(
				thisCagePinMl, //PinML
				VI_MEASURE_V,
				VI_MEASURE_AVERAGE,
				MAX_VFORCE_RANGE, // voltage force range
				numSamples, //number of samples averaged
				0.1); //delay
	    

	       VIDIAG.ReadMeasureAverage(thisCagePinMl, result, simVal);
	    	    
	       if (debugPrint()){
	          std::cout<<"setup"<<std::endl;
	          dumpRawAdcMeasMem(thisCageIPinMl, 10);
	          PERegisterDump(thisCageIPinMl);
	          PpmuRegisterDump(thisCageIPinMl);
	          PpmuDacReferenceDump(thisCageIPinMl);
	          PpmuCalfactorDump(thisCageIPinMl);
	       }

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
					      testIncr,    //testINumber
					      data.pinInfoStatusData1D[dataIdx].slot,   //slot
					      data.pinInfoStatusData1D[dataIdx].chNum,  //channel
					      data.pinInfoStatusData1D[dataIdx].meas1D[tstPtIndex] + dmmShift,   //value
					      testPt, //expected
					      min_limit,  //loLimit
					      max_limit,  //hiLimit
					      DCV::DLOG_SCALE_AUTO,  //displayScaling
					      DCV::DLOG_UNIT_VOLT,   //baseUnit
					      testattr,             //comment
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

            //g_pmu->force(gpmuSlot, 1, 0.0, 0.0, gpmu_i, gpmu_i, DcvPmu::ForceVoltage);
	    g_pmu->open_relay_cal_bus(gpmuSlot, 1);
	    g_pmu->gate_off(gpmuSlot, 1);
	 } //cageItr
      } //end for(tstPtIndex through cal points)

      if (TaskMode == 1){ //cal
	 data.MptCalcAndStoreCal(ClearCoeffs_C2_C3);// Calculate calibration factors
      }
   } //if(numPins)
  
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_PpmuVoltageMeasure::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageMeasure()" << std::endl;

   int gpmuSlot = 0;
   TornadoDcvUtil *DCV_AdcMeasUtil = TornadoDcvUtil::getInstance();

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
   DCV_AdcMeasUtil->init(iPins);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   viDriverWorkaround(iPins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_PpmuVoltageMeasure::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageMeasure::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
} // END PPMU VOLTAGE MEASURE
