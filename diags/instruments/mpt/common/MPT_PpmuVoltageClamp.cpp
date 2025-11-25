//***************************************************************************
//* (c) Copyright 2013, LTX-Credence Corporation                       	    *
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
//            2013/02/26  -nbg- Created.
//
//***************************************************************************


#include <iostream>
#include <math.h>
#include "MPT_PpmuVoltageClamp.h"  //class definition.
#include "UDSDiagSupport.h"
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "MptPpmuTestSupport.h"  //DC specs and global vars
#include "include/user/UnisonDiag.h"
// These header files include various API's useful for diagnostics.
#include "genericDlog.h"              // for GenericDlog::
#include "../check/MPT_Check_TestID_Registry.h"  // for MPT_check_Registry
#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry
#include "utl_PinML.h"               // for utl_IPinML

using namespace LTXC;
using namespace DCV;  //for DLOG

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_PPMU_VOLTAGE_CLAMP") != 0);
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

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_PpmuVoltageClamp::InitParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageClamp::InitParams(const utl_IPinML& iPins)" << std::endl;

   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode",      TaskMode,       0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("VClampRgnUppr_highPt", VClampRgnUppr_highPt, 3.0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("VClampRgnUppr_lowPt",  VClampRgnUppr_lowPt,  1.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("VClampRgnLwr_highPt",  VClampRgnLwr_highPt,  0.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("VClampRgnLwr_lowPt",   VClampRgnLwr_lowPt,  -0.5);
   DCVAPI::DiagSupportAPI::GetTaskParameter("VClamp_numPts", VClamp_numPts,  2);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_PpmuVoltageClamp::GetParams() { //GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_PpmuVoltageClamp::GetParams()" << std::endl;

   DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode",      TaskMode);
   DCVAPI::DiagSupportAPI::GetCharParameter("VClampRgnUppr_highPt", VClampRgnUppr_highPt);
   DCVAPI::DiagSupportAPI::GetCharParameter("VClampRgnUppr_lowPt",  VClampRgnUppr_lowPt);
   DCVAPI::DiagSupportAPI::GetCharParameter("VClampRgnLwr_highPt",  VClampRgnLwr_highPt);
   DCVAPI::DiagSupportAPI::GetCharParameter("VClampRgnLwr_lowPt",   VClampRgnLwr_lowPt);
   DCVAPI::DiagSupportAPI::GetCharParameter("VClamp_numPts", VClamp_numPts);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_PpmuVoltageClamp::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageClamp::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   DIGITAL.SetDriveMode(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DRV_MODE_OFF);
   DIGITAL.SetDriveState(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DRV_STATE_OFF);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
}


LTXC::DCVAPI::DiagStatus
MPT_PpmuVoltageClamp::Execute(const utl_IPinML& iPins) {
   using namespace UTL;
   bool dlogPassed(true);
   GetParams();
   if (debugPrint()) std::cout << "MPT_PpmuVoltageClamp::Execute()" << std::endl;

   if (TaskMode == 0)//checker
      GenericDlog::useRegistry(MPT_ck_Registry);
   else if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);  

   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   char  testattr[64];

   float max_limit  = 0.0;
   float min_limit  = 0.0;

   double exp = 0.0;
   double specLo = 0.0;
   double specHi = 0.0;
   
   DiagSupportLib::GetTaskLimits("CV", exp, specLo, specHi, 0, 0, 0);

   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0) {

      int testIncr   = 0;
      int tstPtIndex = 0;
      int clampType  = 0;
      int region     = 0;
      int numTestPoints = 0;
      int numRegions = 0;
      double step  = 0.0;
      double fiVal = 380.0e-6;//200e-6
      double iRange = 380.0e-6;
      double Vclamp_highPt = 0.0;
      double Vclamp_lowPt  = 0.0;
      double expect = 0.0;
      const double An_V_Ref = 1.0; //reference voltage used for voltage clamps
      const unsigned int numSamples = 100;

     //only cal ISRC mode. check and verify both modes.
       if (TaskMode == 1) //cal
	  numRegions = MP1::CV_REGION_MAX;
       else 
	  numRegions = 1;
   for(region = 0; region < numRegions; region++) {
      for((clampType = (TaskMode == 1) ? ISRC_CLAMP : ISNK_CLAMP); clampType < CLAMP_MAX_TYPE; clampType++) {//Isrc/Isnk
	 numTestPoints = VClamp_numPts;
	 Vclamp_highPt = (region == MP1::CV_UPPER) ? VClampRgnUppr_highPt : VClampRgnLwr_highPt;
	 Vclamp_lowPt  = (region == MP1::CV_UPPER) ? VClampRgnUppr_lowPt : VClampRgnLwr_lowPt;;
	 
	 testIncr = (20000 * clampType) + (region * 100);

	 MptPpmuCVCalfactors data(region);
	 data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

	 if (TaskMode == 1 && LoadDefaultCal) //cal
	    data.MptInitCal(iPins); //initialize and load calfactors

	 if (numTestPoints > 1) step = (Vclamp_highPt - Vclamp_lowPt) / (numTestPoints - 1);
	 else step   = 0;

        // At command line before running launcher:
        // setenv SIM_TRACE_FILE "mySimTraceFile.txt"
        // setenv SIM_TRACE_ENABLE 0
        //
        // in  file:
        // LTXC::Core::TesterBusIf().enableLog();
        // LTXC::Core::TesterBusIf().disableLog();
	 
	 //         LTXC::Core::TesterBusIf().enableLog();

	 for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through test points
	    testIncr++;
	    expect = double(Vclamp_lowPt + step * tstPtIndex);
	    max_limit = expect + specHi;
 	    min_limit = expect + specLo;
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
	    VIDIAG.ForceDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()),//pins
		     VI_FORCE_I,//force type
		     (expect >= 0.0) ? fiVal : -fiVal,//value
		     iRange,//current force range
		     vClampMax,//voltage clamp value
		     vClampMin//voltage clamp value
		     );


	    TIME.Wait(relaySettlingDelay);
	    VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_REMOTE);
	    TIME.Wait(dutSettlingDelay);

	    //measure voltage with ppmu
	    FloatM1D results;
            UTL::FloatM simVal = expect;
	    VI.SetMeasureSamples(UTL_GetPinMLFromPgid(iPins.GetPgid()), numSamples);
	    VI.MeasureVAverage(UTL_GetPinMLFromPgid(iPins.GetPgid()), results, expect);


	    if (debugPrint())
	    {
	       std::cout<<"testpin setup"<<std::endl;
	       PERegisterDump(iPins);
	       PpmuRegisterDump(iPins);
	       PpmuDacReferenceDump(iPins);
	       PpmuCalfactorDump(iPins);
	       //std::cout<<"Power Status"<<std::endl;
	       //PpmuPowerStatusDump(iPins, false);
	    }

	    sprintf(testattr, (clampType == ISRC_CLAMP ? "PPMU VClamp(Isrc)" : "PPMU VClamp(Isnk)"));

	    Core::Resource rsrc;
	    int vectorIdx = 0;
	    for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter) {
	       rsrc = pinIter->GetTesterBusResourceItem();
	       data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
	       data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();

	       data.pinInfoStatusData1D[vectorIdx].expect1D.push_back((region == MP1::CV_UPPER) ? expect : (An_V_Ref - expect));

	       data.pinInfoStatusData1D[vectorIdx].meas1D.push_back((region == MP1::CV_UPPER) ? results[SITE_1][vectorIdx] : (An_V_Ref - results[SITE_1][vectorIdx]));

	       if (!DCV::GenericDlog::DLog(
					   testIncr,    //testINumber
					   data.pinInfoStatusData1D[vectorIdx].slot,   //slot
					   data.pinInfoStatusData1D[vectorIdx].chNum,  //channel
					   results[SITE_1][vectorIdx],   //value
					   expect, //expected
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

	    //Disconnect FI

	 } //end for(tstPtIndex through cal points)

	 // 	 LTXC::Core::TesterBusIf().disableLog();

	 if (TaskMode == 1){ //cal
	    // Calculate  calibration factors        
	    data.MptCalcAndStoreCal(ClearCoeffs_C2_C3);//calculate and store calfactors
	 }
      }//clampType
   }//region
   } //end    if (iPins.GetNumPins() > 0)
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_PpmuVoltageClamp::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageClamp::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
   
   VIDIAG.ForceIDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0);
//    VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
   VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
}
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_PpmuVoltageClamp::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuVoltageClamp::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
//  END PPMU VOLTAGE CLAMP
