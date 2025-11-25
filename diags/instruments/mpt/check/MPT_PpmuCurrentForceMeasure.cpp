
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     MTP_PpmuCurrentForceMeasure.cpp
/// \brief    MTP PPMU Current Force/Measure Checker Task
///
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "MPT_PpmuCurrentForceMeasure.h"  //class definition.
#include "UDSDiagSupport.h"
#include "../common/MPTDiagUtil.h"
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "../common/MptPpmuTestSupport.h"
#include "include/user/UnisonDiag.h"
// These header files include various API's useful for diagnostics.

#include "genericDlog.h"              // for GenericDlog::
#include "../check/MPT_Check_TestID_Registry.h"  // for MPT_check_Registry

using LTXC::Cosmos::MicroSecDelay;

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
//   using namespace UTL;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_PPMU_CURRENT_FORCEMEASURE") != 0);
   return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_PpmuCurrentForceMeasure::InitParams(const utl_IPinML& iPins) {//GetTaskParameter gets value from xml
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForceMeasure::InitParams(const utl_IPinML& iPins)" << std::endl;
   DCVAPI::DiagSupportAPI::GetTaskParameter("FIMI_high_pt", FIMI_high_pt, 20.0e-3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FIMI_low_pt", FIMI_low_pt, -20.0e-3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FIMI_num_pts", FIMI_num_pts, 4);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_PpmuCurrentForceMeasure::GetParams() {//GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForceMeasure::GetParams()" << std::endl;
   DCVAPI::DiagSupportAPI::GetCharParameter("FIMI_high_pt", FIMI_high_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("FIMI_low_pt", FIMI_low_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("FIMI_num_pts", FIMI_num_pts);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_PpmuCurrentForceMeasure::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForceMeasure::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// PPMU Current Force Calibration is done by forcing a current through the cal resistor 
// with the PPMU and measuring the resultant voltage across the resistor with the ADC. 
// Since there are only one set of cal resistors, only one pin per card can be tested
// at a time. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus
MPT_PpmuCurrentForceMeasure::Execute(const utl_IPinML& iPins) {
   PpmuInitialize(iPins);
   GetParams();
   bool dlogPassed(true);
   double iRange = 0.0;
   float specIRange = 0.0;

   if (debugPrint()) std::cout << "MPT_PpmuCurrentForceMeasure::Execute()" << std::endl;

   //   char  datastr[1024];
   char  testattr[64];
   std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

   int taskRng = LTXC::MP1::RANGEI_40_mA;
   if(taskName.find("Range A") != std::string::npos){ taskRng = LTXC::MP1::RANGEI_40_mA; iRange = 40.96e-3; specIRange = 40.0e-3;}
   else if(taskName.find("Range B") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_4_mA; iRange = 4.096e-3; specIRange = 4.0e-3;}
   else if(taskName.find("Range C") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_400_uA; iRange = 409.6e-6;specIRange = 400.0e-6;}
   else if(taskName.find("Range D") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_40_uA; iRange = 40.96e-6;specIRange = 40.0e-6;}
   else if(taskName.find("Range E") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_4_uA; iRange = 4.096e-6;specIRange = 4.0e-6;}

   GenericDlog::useRegistry(MPT_ck_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   int numTestPoints = FIMI_num_pts;

   float max_limit  = 0.0;
   float min_limit  = 0.0;
   double exp = 0.0;
   double specLo = 0.0;
   double specHi = 0.0;
  
   TornadoDcvUtil *DCV_AdcMeasUtil = TornadoDcvUtil::getInstance();

   DiagSupportLib::GetTaskLimits("FIMI_Percent", exp, specLo, specHi, 0, 0, 0);
   if (debugPrint())  std::cout<<"exp = "<<exp<<"  specLo = "<<specLo<<"  specHi = "<<specHi<<std::endl; 
  
   // need at least 2 pins to test
   if (iPins.GetNumPins() > 0) {

      MptPpmuFICalfactors data(taskRng, 0);

      int testIncr   = 0;
      int tstPtIndex = 0;
      double tstPt   = 0.0;
      double step    = 0.0;
      float loadPinV = 0.0;

      const unsigned int numSamples = 100;

      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

      PinGroupFilter evenPinFilter(iPins, EvenPins);
      PinGroupFilter oddPinFilter (iPins, OddPins );
      
      utl_IPinML evenPins(evenPinFilter.PinMLGroup());
      utl_IPinML oddPins(oddPinFilter.PinMLGroup());
      utl_IPinML *testIpinML;
      utl_IPinML *loadIpinML;

      if (FIMI_num_pts > 1) step = (FIMI_high_pt - FIMI_low_pt) / (FIMI_num_pts - 1);
      else step   = 0;
      
      for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through test points
	 testIncr++;
	 tstPt = FIMI_low_pt + (step * tstPtIndex);
	 max_limit = tstPt + ((specHi/100.0)*specIRange);
	 min_limit = tstPt + ((specLo/100.0)*specIRange);
 	 loadPinV = (tstPt < 0)	? 3.0 : -0.25;
	 UTL::FloatM simVal = tstPt;
	 
	 int vectorIdx = 0;
	    
	 int numEvenPins = evenPins.GetNumPins();
	 int numOddPins = oddPins.GetNumPins();
	 PpmuDriverControl dcvPmuControl;
	 
	 if ( (numEvenPins != 0) || (numOddPins != 0) ){
	    if (numEvenPins != numOddPins){
	       cout<<"Must select neighboring even/odd pin pairs for testing"<<endl;
	       return  DCVAPI::DIAGSTATUS_FAIL;
	    }
	    
	    int ii = 0;
	    for (ii = 0; ii < 2; ii++) {  //test even pins then odd pins
	       if (ii == 0){ testIpinML = &evenPins; loadIpinML = &oddPins;  }
	       else   { testIpinML = &oddPins;  loadIpinML = &evenPins; }
	       
	       DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_CONNECT_INT_EF_AND_ES);//1 per channel
	       
	       
	       // TEMPORARY CODE UNTIL DRIVER GETS FIXED //
	       VI.Gate(UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), VI_GATE_OFF_LOZ);
	       VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), VI_TO_DUT, VI_MODE_REMOTE);
	       VI.SetMeasureIRange(UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), iRange); //should not need this

	       VIDIAG.ForceDCV(
			UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), //PinML
			VI_FORCE_I,
			tstPt,//value
			iRange, // current force range
			MAX_VCLAMP,
			MIN_VCLAMP
			);	
	       VI.SetMeasureIRange(UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), iRange); //should not need this
	       VI.Gate(UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), VI_GATE_ON);
	       FloatM1D resultsM1D; 
	       VI.MeasureIAverage(UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), //PinML
				  resultsM1D,
				  simVal //simulated_value
				  );
	       
	       //           END TEMPORARY CODE           //
	       
	       VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
	       VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_TO_DUT, VI_MODE_REMOTE);
	       
	       VI.SetMeasureIRange(UTL_GetPinMLFromPgid(iPins.GetPgid()), iRange); //should not need this
	       
	       //Force voltage on load pins
	       VIDIAG.ForceDCV(
			UTL_GetPinMLFromPgid((*loadIpinML).GetPgid()), //PinML
			VI_FORCE_V,
			loadPinV,//value
			MAX_VFORCE_RANGE, // voltage force range
			MAX_ICLAMP, //clamp hi
			MIN_ICLAMP  //clamp lo
			);
	       VI.SetMeasureIRange(UTL_GetPinMLFromPgid(iPins.GetPgid()), iRange); //should not need this
	       
	       //Force current with test pins
	       VIDIAG.ForceDCV(
			UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), //PinML
			VI_FORCE_I,
			tstPt,//value
			iRange, // current force range
			MAX_VCLAMP,
			MIN_VCLAMP
			);	
	       VI.SetMeasureIRange(UTL_GetPinMLFromPgid(iPins.GetPgid()), iRange); //should not need this
	       
	       dcvPmuControl.SetFeedbackType(*loadIpinML, PpmuDriverControl::DCV_PPMU_FB_TIGHT);
	       TIME.Wait(relaySettlingDelay);
	       VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_ON);
	       
	       TIME.Wait(dutSettlingDelay);
	       
	       
	       if (fabs(tstPt) < 1.0e-6) sprintf(testattr, "FI/MI @ %4.4f nA", tstPt * 1.0e9);
	       else if (fabs(tstPt) < 1.0e-3) sprintf(testattr, "FI/MI @ %4.4f uA", tstPt * 1.0e6);
	       else sprintf(testattr, "FI/MI @ %4.4f mA", tstPt * 1.0e3);
	       
	       //Measure current with test pins
	       // 		  FloatM1D resultsM1D; 
	       // 		  VI.SetMeasureIRange(UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), iRange); 
	       VI.SetMeasureSamples(UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), numSamples); 
	       // 		  MicroSecDelay(1e3);
	       VI.MeasureIAverage(UTL_GetPinMLFromPgid((*testIpinML).GetPgid()), //PinML
				  resultsM1D,
				  simVal //simulated_value
				  );
	       
	       if (debugPrint()){
		  std::cout<<"testpin setup"<<std::endl;
		  //   PERegisterDump(*testIpinML);
		  PpmuRegisterDump(*testIpinML, false);
		  PpmuDacReferenceDump(*testIpinML, false);
		  std::cout<<"loadpin setup"<<std::endl;
		  //    PERegisterDump(*loadIpinML);
		  PpmuRegisterDump(*loadIpinML, false);
		  PpmuDacReferenceDump(*loadIpinML, false);
	       }
	       
	       int measIdx = 0;
	       for (utl_IPinMLIter pinItr = (*testIpinML).Begin(); !pinItr.End(); ++pinItr) {
		  if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
		  const Core::ResourceItem &rsrc(pinItr->GetTesterBusResourceItem());
		  data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
		  data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();
		  data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(tstPt);
		  
		  data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(resultsM1D[SITE_1][measIdx]);
 		  
		  if (!DCV::GenericDlog::DLog(
					      testIncr,    //testINumber
					      data.pinInfoStatusData1D[vectorIdx].slot,   //slot
					      data.pinInfoStatusData1D[vectorIdx].chNum,  //channel
					      data.pinInfoStatusData1D[vectorIdx].meas1D[tstPtIndex],   //value
					      data.pinInfoStatusData1D[vectorIdx].expect1D[tstPtIndex], //expected
					      min_limit,  //loLimit
					      max_limit,  //hiLimit
					      DCV::DLOG_SCALE_AUTO,  //displayScaling
					      DCV::DLOG_UNIT_AMP,   //baseUnit
					      testattr,             //comment
					      DCV::DlogDefaultPrecision, //numDigits
					      DCV::STDF_RATIO_LINEAR
					      ))
		  {
		     data.pinInfoStatusData1D[vectorIdx].isPass = false;
		  } else if (dlogPassed != false) dlogPassed = true;
		  vectorIdx++;
		  measIdx++;
	       }//pinIter

	       //cleanup
	       VI.ForceV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0);
	       VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
	       VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
	       
	       DCV_AdcMeasUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF_AND_ES);//1 per channel
	    }//for(ii...)
	 }//numpins	    
      }//end for(tstPtIndex)
   }//if(numPins > 0)
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_PpmuCurrentForceMeasure::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForceMeasure::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
   VI.ForceV(UTL_GetPinMLFromPgid(iPins.GetPgid()), 0.0);
   VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
   VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   viDriverWorkaround(iPins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_PpmuCurrentForceMeasure::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForceMeasure::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;

}//  END PPMU Current FORCE

