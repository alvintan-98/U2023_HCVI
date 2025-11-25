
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
/// \file     MTP_PpmuCurrentForce.cpp
/// \brief    MTP PPMU Current Force Checker, Calibration, Verification Tasks
///
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <math.h>
#include "Unison.h"
#include "utl_PinML.h"               // for utl_IPinML
#include "MPT_PpmuCurrentForce.h"  //class definition.
#include "UDSDiagSupport.h"
#include "MPTDiagUtil.h"
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "MptPpmuTestSupport.h"
// These header files include various API's useful for diagnostics.

#include "genericDlog.h"              // for GenericDlog::
#include "../cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for MPT_verify_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace LTXC::PHX_MP1::SEG1::PAT;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_PPMU_CURRENT_FORCE") != 0);
   return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

void setChMonCtlToVMForIF(const utl_IPinML & iPins)
{
  Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources: regFmt=0, bus register, set the right segment
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    reg.write(PE_CH_MON_CTL, PE_CH_MON_CTL_SEL_AUX_MON_N_WE | PE_CH_MON_CTL_SEL_AUX_MON_P_WE);
  }
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_PpmuCurrentForce::InitParams(const utl_IPinML& iPins) {//GetTaskParameter gets value from xml
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForce::InitParams(const utl_IPinML& iPins)" << std::endl;
   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FI_high_pt", FI_high_pt, 20.0e-3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FI_low_pt", FI_low_pt, -20.0e-3);
   DCVAPI::DiagSupportAPI::GetTaskParameter("FI_num_pts", FI_num_pts, 4);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
   DCVAPI::DiagSupportAPI::GetTaskParameter("DebugBitEnable", DebugBitEnable, 0x0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("AddMeasDelay", AddMeasDelay, 0.0);
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_PpmuCurrentForce::GetParams() {//GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForce::GetParams()" << std::endl;
   DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", TaskMode);
   DCVAPI::DiagSupportAPI::GetCharParameter("FI_high_pt", FI_high_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("FI_low_pt", FI_low_pt);
   DCVAPI::DiagSupportAPI::GetCharParameter("FI_num_pts", FI_num_pts);
   DCVAPI::DiagSupportAPI::GetCharParameter("FI_num_samps", FI_num_samps);
   DCVAPI::DiagSupportAPI::GetTaskParameter("LoadDefaultCal", LoadDefaultCal, true);
   DCVAPI::DiagSupportAPI::GetTaskParameter("ClearCoeffs_C2_C3", ClearCoeffs_C2_C3, false);
   DCVAPI::DiagSupportAPI::GetCharParameter("DebugBitEnable", DebugBitEnable);
   DCVAPI::DiagSupportAPI::GetCharParameter("AddMeasDelay", AddMeasDelay);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_PpmuCurrentForce::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForce::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   
   digitalDrvModeM1D = DIGITAL.GetDriveMode(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   DIGITAL.SetDriveMode(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DRV_MODE_OFF);
   digitalLoadModeM1D = DIGITAL.GetLoadMode(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   DIGITAL.SetLoadMode(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_LD_MODE_OFF);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));

   setChMonCtlToVMForIF(iPins);
   //   viDriverWorkaround(iPins);
}

// PPMU Current Force Calibration is done by forcing a current through the cal resistor 
// with the PPMU and measuring the resultant voltage across the resistor with the ADC. 
// Since there are only one set of cal resistors, only one pin per card can be tested
// at a time. All cards will be done in parallel.
LTXC::DCVAPI::DiagStatus
MPT_PpmuCurrentForce::Execute(const utl_IPinML& iPins) {
   GetParams();
   using namespace UTL;
   bool dlogPassed(true);
   const int MAX_ISRC_ISNK_INDEX = 2; //Isrc,Isnk

   if (debugPrint()) std::cout << "MPT_PpmuCurrentForce::Execute()" << std::endl;

   //   char  datastr[1024];
   char  testattr[64];
   std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

   double iRange = 0.0;
   float specIRange = 0.0;
   int taskRng = LTXC::MP1::RANGEI_40_mA;
   if(taskName.find("Range A") != std::string::npos){ taskRng = LTXC::MP1::RANGEI_40_mA; iRange = 40.96e-3; specIRange = 40.0e-3;}
   else if(taskName.find("Range B") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_4_mA; iRange = 4.096e-3; specIRange = 4.0e-3;}
   else if(taskName.find("Range C") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_400_uA; iRange = 409.6e-6;specIRange = 400.0e-6;}
   else if(taskName.find("Range D") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_40_uA; iRange = 40.96e-6;specIRange = 40.0e-6;}
   else if(taskName.find("Range E") != std::string::npos ){ taskRng = LTXC::MP1::RANGEI_4_uA; iRange = 4.096e-6;specIRange = 4.0e-6;}

   utl_IPinMLIter pinItr(iPins.Begin());
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());  //Used for register access
   reg.setResource(pinItr->GetTesterBusResourceItem());  //Set reg to current resource
   int peicRev((reg.read(LTXC::PHX_MP1::SEG1::PAT::PE_CEN_CHIP_ID) & LTXC::PHX_MP1::SEG1::PAT::PE_CEN_CHIP_ID_DIE_REV) >> LTXC::PHX_MP1::SEG1::PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);

   //Don't run 4uA verify for Rev 5 PEICs
   if ((taskRng == LTXC::MP1::RANGEI_4_uA) && (TaskMode > 1) && (peicRev< 7))
   {
       return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
   }

   if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);


   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
 
   int numTestPoints = FI_num_pts;

   float max_limit  = 0.0;
   float min_limit  = 0.0;
   double exp = 0.0;
   double specLo = 0.0;
   double specHi = 0.0;
  
   if ((TaskMode == 2) && (peicRev < 7))  //if verify use different limits for older parts
   {
//       printf("Found peic rev %d\n", peicRev);
       DiagSupportLib::GetTaskLimits("FI_Percent_Rev5", exp, specLo, specHi, 0, 0, 0);
//       printf("Spec limit lo = %e, hi = %e\n", specLo, specHi);
   }
   else
       DiagSupportLib::GetTaskLimits("FI_Percent", exp, specLo, specHi, 0, 0, 0);

   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0) {
      ResValMap resValMap;
      GetResistorValueMap(iPins, resValMap);

   int testIncr = 0;

   int isrcIsnkSelect = 0;
   
   //used for cal to generate 2 sets of unique calfactors one for Isrc and one for Isnk
   for(isrcIsnkSelect = 0; isrcIsnkSelect < MAX_ISRC_ISNK_INDEX; isrcIsnkSelect++){
      MptPpmuFICalfactors data(taskRng, isrcIsnkSelect);
      
      if (TaskMode == 1 && LoadDefaultCal)
        data.MptInitCal(iPins); //initialize and load calfactors
 
      testIncr = 10000 * isrcIsnkSelect;

      int tstPtIndex = 0;
      double tstPt = 0.0;

      double step = 0.0;
      utl_IPinML pin;

      const unsigned int numSamples = FI_num_samps;  //100;
      bool vCalConnected = false;
      bool connectVcal = false;
      
      TornadoDcvUtil *DCV_Util = TornadoDcvUtil::getInstance();

      Core::Resource rsrc;

      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData()); //std::vector for slot, channel, test pass/fail results, and actual measurements

      if (FI_num_pts > 1) step = (FI_high_pt - FI_low_pt) / (FI_num_pts - 1);
      else step   = 0;

 
      for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through test points
	 testIncr++;
	 int vectorIdx = 0;

	 tstPt = FI_low_pt + (step * tstPtIndex);

	 if(isrcIsnkSelect == 1){//Isnk
	    tstPt = -tstPt;
	 }

	 max_limit = tstPt + ((specHi/100.0)*specIRange);
	 min_limit = tstPt + ((specLo/100.0)*specIRange);

	 if (taskRng < LTXC::MP1::RANGEI_4_mA) 
	    connectVcal = true;
	 else if (tstPt < 0.0)  connectVcal = true;
	 else connectVcal = false;

	 if((vCalConnected != connectVcal) || (tstPtIndex == 0)){
	    switch(taskRng){
	    case LTXC::MP1::RANGEI_40_mA:
	       DCV_Util->connectResistorToCalBus(iPins,//pins
						 TornadoDcvUtil::CAL_RESISTOR_10_OHM,//cal resistor select
						 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
	       break;
	    case LTXC::MP1::RANGEI_4_mA:
	       DCV_Util->connectResistorToCalBus(iPins,//pins
						 TornadoDcvUtil::CAL_RESISTOR_100_OHM,//cal resistor select
						 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
	       break;
	    case LTXC::MP1::RANGEI_400_uA:
	       DCV_Util->connectResistorToCalBus(iPins,//pins
						 TornadoDcvUtil::CAL_RESISTOR_1K_OHM,//cal resistor select
						 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
	       break;
	    case LTXC::MP1::RANGEI_40_uA:
 	       DCV_Util->connectResistorToCalBus(iPins,//pins
						 TornadoDcvUtil::CAL_RESISTOR_10K_OHM,//cal resistor select
						 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
	       break;
	    case LTXC::MP1::RANGEI_4_uA:
	       DCV_Util->connectResistorToCalBus(iPins,//pins
						 TornadoDcvUtil::CAL_RESISTOR_100K_OHM,//cal resistor select
						 connectVcal ? (TornadoDcvUtil::VREF2_AND_BD_CAL_LS) : (TornadoDcvUtil::BD_CAL_LF_GND_AND_BD_CAL_LS));//low-side connection
	       break;
	    default:
	       break;
	    }
 	    TIME.Wait(vref2RelaySettlingDelay);
	    vCalConnected = connectVcal;
	 }
	 
	 int chOffset = 0;
         for (chOffset = 0; chOffset < MPT_MAX_PINS_PER_SLOT; chOffset++) {
	    PinGroupFilter filtOnePinPerSlot(iPins, MPT_MAX_PINS_PER_SLOT, chOffset);// use pin filter to get one pin per slot for testing.
	    utl_IPinML onePinPerSlot(filtOnePinPerSlot.PinMLGroup());

	    if (onePinPerSlot.GetNumPins() > 0) {

	    //connect PPMU to CALBUS
	    DCV_Util->connectADCToCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT);//1 per channel
	    DCV_Util->connectPpmuBustoPeCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT_EF);
	    DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, TornadoDcvUtil::PPMU_CONNECT_INT_EF);//1 per channel

	    VI.SetMeasureIRange(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), iRange); 
	    VI.Force(
		     UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
		     VI_FORCE_I,
		     tstPt,//value
		     iRange, // current force range
		     MAX_VCLAMP,
		     MIN_VCLAMP);
	    TIME.Wait(relaySettlingDelay * 5);
            VI.Connect(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), VI_TO_DUT, VI_MODE_REMOTE);
 	    TIME.Wait(dutSettlingDelay * 5);

	    if (fabs(tstPt) < 1.0e-6) sprintf(testattr, "FI @ %4.4f nA", tstPt * 1.0e9);
	    else if (fabs(tstPt) < 1.0e-3) sprintf(testattr, "FI @ %4.4f uA", tstPt * 1.0e6);
	    else sprintf(testattr, "FI @ %4.4f mA", tstPt * 1.0e3);

	    TIME.Wait(iRngSettlingDelay[taskRng]+AddMeasDelay);

	    FloatS1D adcMeasS1D(onePinPerSlot.GetNumPins()); 
	    FloatS1D simValueS1D(onePinPerSlot.GetNumPins(), /*defaultResistorValue */ tstPt );
	    DCV_Util->readADCCurrentMeasure(onePinPerSlot, //pgid containing max 1 pin per ADC
					    numSamples, //number of samples averaged
					    adcMeasS1D, //returned ADC measurements
					    simValueS1D,//sim value
					    dutSettlingDelay);

	    if(DebugBitEnable & 0x1)
	       PpmuRegisterDump(onePinPerSlot);
	    if(DebugBitEnable & 0x10)
	       PpmuCalfactorDump(onePinPerSlot);
	    if(DebugBitEnable & 0x100)
	       PERegisterDump(onePinPerSlot);
	    if(DebugBitEnable & 0x1000)
	       dumpRawAdcMeasMem(onePinPerSlot, numSamples);
	    if(debugPrint()){
	       PERegisterDump(onePinPerSlot);
	       PpmuDacReferenceDump(onePinPerSlot);
	       PpmuCalfactorDump(onePinPerSlot);
	    }

	    utl_IPinMLIter pinIter;
	    utl_IRFloatS1DIter adcMeasItr(adcMeasS1D, pinIter);

	    for (pinIter = onePinPerSlot.Begin(); !pinIter.End(); ++pinIter) {  //change to iterate on vector
	       if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
	       rsrc = pinIter->GetTesterBusResourceItem();
	       data.pinInfoStatusData1D[vectorIdx].slot = rsrc.getSlotId();
	       data.pinInfoStatusData1D[vectorIdx].chNum = rsrc.getInstrRelativeId();
	       data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(tstPt);

	       data.pinInfoStatusData1D[vectorIdx].meas1D.push_back((*adcMeasItr) / (resValMap.find(rsrc.getSlotId())->second[taskRng]));
	       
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
	    }//pinIter

	    //Disconnect FI
	    VI.Force(
		     UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()), //PinML
		     VI_FORCE_I,
		     0.0,//value
		     iRange, // current force range
		     MAX_VCLAMP,
		     MIN_VCLAMP);
            VI.Disconnect(UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid()));
	   
	    DCV_Util->connectPpmuInternaltoPpmuBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT_INT_EF);//1 per channel
	    DCV_Util->connectPpmuBustoPeCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT_EF);
	    DCV_Util->connectADCToCalBus(onePinPerSlot, TornadoDcvUtil::PPMU_DISCONNECT);//1 per channel
	    }
	 } //end for(chOffset)
      } //end for(tstPtIndex through cal points)
      DCV_Util->connectResistorToCalBus(iPins, TornadoDcvUtil::CAL_RESISTOR_DISCONNECT, TornadoDcvUtil::RESISTOR_LOW_DEFAULT);  
      DCV_Util->resetAdcInput(iPins);  
      
      if (TaskMode == 1)
         data.MptCalcAndStoreCal(ClearCoeffs_C2_C3); // Calculate calibration factors   
   } 
   }//if(numPins > 0)
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_PpmuCurrentForce::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForce()" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   DIGITAL.SetLoadMode(UTL_GetPinMLFromPgid(iPins.GetPgid()), digitalLoadModeM1D);
   DIGITAL.SetDriveMode(UTL_GetPinMLFromPgid(iPins.GetPgid()), digitalDrvModeM1D);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));

   //   viDriverWorkaround(iPins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_PpmuCurrentForce::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_PpmuCurrentForce::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;

}//  END PPMU Current FORCE

