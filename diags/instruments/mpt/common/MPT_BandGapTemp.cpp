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
/// \file     MPT_BandGapTemp.cpp
/// \brief    MPT Band-Gap Temperature Calibration Task
//
// History:
//            2013/06/05  -nbg- Created.
//
//***************************************************************************


#include <iostream>
#include "utl_PinML.h"               // for utl_IPinML
#include "MPT_BandGapTemp.h"  //class definition.
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "../common/MptPpmuTestSupport.h"
#include "include/user/UnisonDiag.h"
#include "genericDlog.h"              // for GenericDlog::
#include "MPTDiagUtil.h"
#include "../cal/MPT_Cal_TestID_Registry.h"  // for cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for verify Registry

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_MP1::SEG1;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool
debugPrint() {
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   static bool debug_enable = (getenv("MPT_BANDGAP TEMP") != 0);
   return debug_enable;
}

//-----------------------------------------------------------------------//
//               START PPMU VOLTAGE FORCE                                //
//-----------------------------------------------------------------------//
/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_BandGapTemp::InitParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_BandGapTemp::InitParams(const utl_IPinML& iPins)" << std::endl;

   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 1);
   DCVAPI::DiagSupportAPI::GetTaskParameter("OnOffTime", OnOffTime, 10);
   DCVAPI::DiagSupportAPI::GetTaskParameter("BG_TC_Adj_value1", BG_TC_Adj_value1, 0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("BG_TC_Adj_value2", BG_TC_Adj_value1, 30);
}


// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_BandGapTemp::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_BandGapTemp::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}
//MPT Bandgap Temperature Test
//Enable all channels PMU; IR5; FVMI mode; no load
//allow part to self heat
//measure at temperature 1
//--- BG-TC-Adj testpoint 1
//------ Set BG-TC-Adj = 0
//------ Set FV1 = 0.0V; measure Vout1(T1_BG1_Vout1)
//------ Set FV2 = 3.0V; measure Vout2(T1_BG1_Vout2)
//--- BG-TC-Adj testpoint 2
//------ Set BG-TC-Adj = 30
//------ Set FV1 = 0.0V; measure Vout1(T1_BG2_Vout1)
//------ Set FV2 = 3.0V; measure Vout2(T1_BG2_Vout2)

//Disable all channels except test channel PMU; IR5; FVMI mode; no load
//allow part to cool
//measure at temperature 2
//--- BG-TC-Adj testpoint 1
//------ Set BG-TC-Adj = 0
//------ Set FV1 = 0.0V; measure Vout1(T2_BG1_Vout1)
//------ Set FV2 = 3.0V; measure Vout2(T2_BG1_Vout2)
//--- BG-TC-Adj testpoint 2
//------ Set BG-TC-Adj = 30
//------ Set FV1 = 0.0V; measure Vout1(T2_BG2_Vout1)
//------ Set FV2 = 3.0V; measure Vout2(T2_BG2_Vout2)

//Calculations
LTXC::DCVAPI::DiagStatus
MPT_BandGapTemp::Execute(const utl_IPinML& iPins) {
   bool dlogPassed(true);
   double uSecDelay = 5.0e-6;

   if (debugPrint()) std::cout << "MPT_BandGapTemp::Execute()" << std::endl;

   if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   std::string testattr;

   float max_limit  = 0.0;
   float min_limit  = 0.0;

   // don't run if no pins are configured
   if (iPins.GetNumPins() > 0) {

      double exp = 0.0;
      double specLo = 0.0;
      double specHi = 0.0;

      MptBandGapCalfactors data;

      data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusDataMix()); //std::vector for slot, channel, test pass/fail results, and actual measurements

      if (TaskMode == 1) //cal
	 data.MptInitCal(iPins); //initialize and load calfactors

      //int adcInstance = 0;
      int vectorPinIdx = 0;
      int testIncr = 0;
      int tempPtIndex = 0;
      int vPtIndex = 0;
      int tstPtIndex = 0;
      const unsigned int numSamples = 100;
      const int numTempPts = 2;
      const int numVPts = 2;
      const int numBgPts = 2;
      double vPts[] = {0.0, 3.0};//from PE110 document
//       double vPts[] = {0.0, 2.5};//make sure we are in linear region
      unsigned int wrData = 0;
      double measIrange = 38.0e-3;
      double clampMax =  38.0e-3;
      double clampMin = -38.0e-3;

      //get 1 channel per PE for testing
      PinGroupFilter filtOnePinPerPE(iPins, MPT_MAX_PINS_PER_PE); // use pin filter to get one pin per PE for testing.
      utl_IPinML onePinPerPE_iPinML(filtOnePinPerPE.PinMLGroup());
      TornadoDcvUtil *DCV_AdcMeasUtil = TornadoDcvUtil::getInstance();

      DiagSupportLib::GetTaskLimits("BG", exp, specLo, specHi, 0.0, 0.0, 0.0);

      // Get HW context
      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

      // Get resources
      Core::Resource rsrc(onePinPerPE_iPinML.GetFilteredTesterBusResource());
      TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();

      Core::RsrcItemIter rItr(rsrc);//first resource
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());


      //take snapshot of powerdown registers for later restore
      unsigned int  pe_cen_pwr_ctl = reg.read(PAT::PE_CEN_PWR_CTL);
      unsigned int  pe_cen_mon_ctl = reg.read(PAT::PE_CEN_MON_CTL);
      unsigned int  pe_cen_pwr_dn1 = reg.read(PAT::PE_CEN_PWR_DN1);
      unsigned int  pe_cen_pwr_dn2 = reg.read(PAT::PE_CEN_PWR_DN2);
      unsigned int  pe_ch_pwr_dn1  = reg.read(PAT::PE_CH_PWR_DN1);
      unsigned int  pe_ch_pwr_dn2  = reg.read(PAT::PE_CH_PWR_DN2);
      unsigned int  pe_ch_pwr_dn3  = reg.read(PAT::PE_CH_PWR_DN3);


      //measure at temperature X. First all channels powered up. Second with all powered down,
      //except for test channel(1 per PE).
      for (tempPtIndex = 0; tempPtIndex < numTempPts; tempPtIndex++) { //two temperatures
	 int bgPtIdx = 0;
 	 for (bgPtIdx = 0; bgPtIdx < numBgPts; bgPtIdx++){
	    //------ Set BG-TC-Adj = 0(loop1)or 30(loop2)
	    wrData =   (bgPtIdx == 0) ? BG_TC_Adj_value1 : BG_TC_Adj_value2;
	    wrData = wrData | PAT::PE_CEN_BGTC_ADJ_BG_TC_ADJ_WE;

	    if (tempPtIndex == 0){ //powerup all channels
	       testattr.assign("PowerOn@BG_TC_Adj=");

	       rsrc = iPins.GetFilteredTesterBusResource();
	       for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		  // 	       for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
		  Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		  reg.setResource(hwc.getResource());

		  reg.write(PAT::PE_CEN_PWR_CTL, 0x04B004B0);
		  reg.write(PAT::PE_CEN_MON_CTL, 0x40404040);
		  reg.write(PAT::PE_CEN_PWR_DN1, 0x00220022);
		  reg.write(PAT::PE_CEN_PWR_DN2, 0x00AF00AF);

			// SPR 153351:  bits 13-14 of PE_CH_PWR_DN1 must always be set to zero.
		  reg.write(PAT::PE_CH_PWR_DN1, 0xFFFF9FFF);
		  reg.write(PAT::PE_CH_PWR_DN2, 0x307F307F);
		  reg.write(PAT::PE_CH_PWR_DN3, 0x101D101D);

		  reg.write(PAT::PE_CEN_BGTC_ADJ, wrData);
	       }
	    }else{ //power down channels other than single test channel  ----FIX THIS
	       testattr.assign("PowerOff@BG_TC_Adj=");

	       rsrc = iPins.GetFilteredTesterBusResource();
	       for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		  Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		  reg.setResource(hwc.getResource());

		  reg.write(PAT::PE_CEN_PWR_CTL, 0x04B00000);
		  reg.write(PAT::PE_CEN_MON_CTL, 0x40400000);
		  reg.write(PAT::PE_CEN_PWR_DN1, 0x00220000);
		  reg.write(PAT::PE_CEN_PWR_DN2, 0x00AF0000);

// 		  reg.write(PAT::PE_CH_PWR_DN1, 0xFFFF0008);//pmu on
		  reg.write(PAT::PE_CH_PWR_DN2, 0x307F0000);
		  reg.write(PAT::PE_CH_PWR_DN3, 0x101D0000);

		  reg.write(PAT::PE_CEN_BGTC_ADJ, wrData);
	       }
	    }
	    //wait to let temperature stabilize
	    LTXC::Cosmos::MicroSecDelay::wait(uSecDelay);
	    //------ Set FV1 = 0.0V; measure Vout1(T1_BG1_Vout1)
	    //------ Set FV2 = 3.0V; measure Vout2(T1_BG1_Vout2)
	    //------ Set FV1 = 0.0V; measure Vout1(T1_BG2_Vout1)
	    //------ Set FV2 = 3.0V; measure Vout2(T1_BG2_Vout2)
	    //------ Set FV1 = 0.0V; measure Vout1(T2_BG1_Vout1)
	    //------ Set FV2 = 3.0V; measure Vout2(T2_BG1_Vout2)
	    //------ Set FV1 = 0.0V; measure Vout1(T2_BG2_Vout1)
	    //------ Set FV2 = 3.0V; measure Vout2(T2_BG2_Vout2)
	    for (vPtIndex = 0; vPtIndex < numVPts; vPtIndex++) { //two voltages
	       max_limit = vPts[vPtIndex] + specHi;
	       min_limit = vPts[vPtIndex] + specLo;
	       vectorPinIdx = 0;

	       //force voltage with PPMU
	       VIDIAG.ForceDCV(UTL_GetPinMLFromPgid(onePinPerPE_iPinML.GetPgid()), VI_FORCE_V, vPts[vPtIndex],
			vPts[vPtIndex], measIrange, clampMax, clampMin, VI_FORCE_CONNECT);

	       dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_CONNECT_INT_ES);
	       dcvUtil->connectPpmuBustoPeCalBus(iPins, TornadoDcvUtil::PPMU_CONNECT_ES);

	       //measure with ADC
	       // (T1_BG1_Vout1, T1_BG1_Vout2, T1_BG2_Vout1, T1_BG2_Vout2,
	       //  T2_BG1_Vout1, T2_BG1_Vout2, T2_BG2_Vout1, T2_BG2_Vout2 )
	       FloatS1D adcMeasS1D(onePinPerPE_iPinML.GetNumPins());
	       FloatS1D simValueS1D(onePinPerPE_iPinML.GetNumPins(), vPts[vPtIndex]);

	       //close relay path
	       DCV_AdcMeasUtil->readADCVoltageMeasure(onePinPerPE_iPinML, //pgid containing max 1 pin per ADC
						      numSamples, //number of samples averaged
						      adcMeasS1D, //returned ADC measurements
						      simValueS1D);//sim value

	       //      PpmuRegisterDump(onePinPerPE_iPinML);
	       //adcInstance = 0;
	       utl_IPinMLIter pinItr;
	       utl_IRFloatS1DIter adcMeasItr(adcMeasS1D, pinItr);
	       for (pinItr = onePinPerPE_iPinML.Begin(); !pinItr.End(); ++pinItr) {
		  if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
		  const Core::ResourceItem &pin_rsrc = pinItr->GetTesterBusResourceItem();
		  data.pinInfoStatusData1D[vectorPinIdx].slot = pin_rsrc.getSlotId();
		  data.pinInfoStatusData1D[vectorPinIdx].chNum = pin_rsrc.getInstrRelativeId();
		  data.pinInfoStatusData1D[vectorPinIdx].expect1D.push_back(wrData);

		  //      if (UTL_SYSTEMDIAG::IsSimulationMode()) {
		  //                   data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(vPts[vPtIndex]);
		  data.pinInfoStatusData1D[vectorPinIdx].meas1D.push_back(*adcMeasItr);

		  if (!DCV::GenericDlog::DLog(
					      testIncr,    //testINumber
					      data.pinInfoStatusData1D[vectorPinIdx].slot,   //slot
					      data.pinInfoStatusData1D[vectorPinIdx].chNum,  //channel
					      data.pinInfoStatusData1D[vectorPinIdx].meas1D[tstPtIndex],   //value
					      vPts[vPtIndex], //expected
					      min_limit,  //loLimit
					      max_limit,  //hiLimit
					      DCV::DLOG_SCALE_NONE,  //displayScaling
					      DCV::DLOG_UNIT_VOLT,   //baseUnit
					      testattr.c_str(),      //comment
					      DCV::DlogDefaultPrecision, //numDigits
					      DCV::STDF_RATIO_LINEAR
					      ))
		  {
		     data.pinInfoStatusData1D[vectorPinIdx].isPass = false;
		  } else if (dlogPassed != false) dlogPassed = true;
		  vectorPinIdx++;
	       }//pinItr
	       tstPtIndex++;
	    }//for (vPtIndex...)
	 }//bgPtIdx
      }//temperature loop

      VI.Gate(UTL_GetPinMLFromPgid(iPins.GetPgid()), VI_GATE_OFF_LOZ);
      VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(iPins.GetPgid()));
      dcvUtil->connectPpmuInternaltoPpmuBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_INT_ES);
      dcvUtil->connectPpmuBustoPeCalBus(iPins, TornadoDcvUtil::PPMU_DISCONNECT_ES);

      //restore powerdown registers

      // Iterate through each board represented in the pin list.
      // Translate utl_IPinML to Core::Resource

      // One per PEIC.
      PinGroupFilter filtGrpBy12(iPins, MPT_MAX_PINS_PER_PE);
      utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());
      const Core::Resource rsrcBy12(pinGrpBy12.GetFilteredTesterBusResource());

      //       // Define HWContext and register once, before writing to registers.
      //       Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      //       Core::Register &reg(hwc.getRegister());

      // Loop through all selected PEIC's.
      for (Core::RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
	 // Push resource into the hardware context for access.
	 Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	 reg.setResource(hwc.getResource());

	 reg.write(PAT::PE_CEN_PWR_CTL, pe_cen_pwr_ctl);
	 reg.write(PAT::PE_CEN_MON_CTL, pe_cen_mon_ctl);
	 reg.write(PAT::PE_CEN_PWR_DN1, pe_cen_pwr_dn1);
	 reg.write(PAT::PE_CEN_PWR_DN2, pe_cen_pwr_dn2);

	 reg.write(PAT::PE_CH_PWR_DN1, pe_ch_pwr_dn1);
	 reg.write(PAT::PE_CH_PWR_DN2, pe_ch_pwr_dn2);
	 reg.write(PAT::PE_CH_PWR_DN3, pe_ch_pwr_dn3);
      }


//       //calculate tcAdjCode and datalog(limits are that of the register)
      double tcAdjVal = 0.0;
      for (std::vector<PinInfoStatusDataMix>::iterator it = data.pinInfoStatusData1D.begin(); it != data.pinInfoStatusData1D.end(); ++it){
	 bool status  = CalculateBandgapTempAdj(*it, tcAdjVal);
	 std::cout<<"status = "<<status<<hex<<"   tcAdjVal = "<<tcAdjVal<<dec<<std::endl;
      }

      //calculate calfactors
      data.MptCalcAndStoreCal();
   } //end    if (iPins.GetNumPins() > 0)
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_BandGapTemp::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_BandGapTemp::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_BandGapTemp::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_BandGapTemp::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
//  END PPMU VOLTAGE FORCE

