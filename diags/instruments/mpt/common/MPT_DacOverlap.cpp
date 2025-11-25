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
/// \file     MPT_DacOverlap.cpp
/// \brief    MTP DAC Overlap Task
//
// History:
//            2013/06/05  -nbg- Created.
//
//***************************************************************************


#include <iostream>
// #include <math.h>
#include "MPT_DacOverlap.h"  //class definition.
#include "utl_PinML.h"               // for utl_IPinML
     //#include "../common/MPTDiagUtil.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h" 
#include "../cal/MPT_CalSupport.h" //InitCalData()
#include "../common/MptPpmuTestSupport.h"  //global vars
#include "include/user/UnisonDiag.h"
// // These header files include various API's useful for diagnostics.
#include "genericDlog.h"              // for GenericDlog::
#include "../cal/MPT_Cal_TestID_Registry.h"  // for cal_Registry
#include "../verify/MPT_Verify_TestID_Registry.h"  // for verify Registry
#include "MPTDiagUtil.h"

#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/SegmentRsrcIter.h"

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
   static bool debug_enable = (getenv("MPT_DAC_OVERLAP") != 0);
   return debug_enable;
}

static void microSecDelay(const utl_IPinML& iPins, int waitMicroSec)
{
    PinGroupFilter	filtGrpBySlot(iPins, 1);	// Select all available channels on the slot
    utl_IPinML 		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
    SlotIPinMLMap	pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext()); 

    SlotIPinMLMap::iterator slotItr;
    for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); slotItr++)
    {
        int	slot_id	= ((*slotItr).first);   

        LTXC::Core::TesterBus::InstrumentTable &iTbl(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable());
        LTXC::Core::Instrument *inst(iTbl.getInstrument(slot_id));
        if (inst)
        {
            const Core::Resource rsrc(inst->getInstrInfo().getRsrcId());
            LTXC::Core::HWContext::ResourcePusher push(hwc, rsrc);

            //queue delays for all segments
            for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
            {
                hwc.getRegister().setRegisterBus(*(segItr->currRegisterBus()));
                Core::Register &reg(hwc.getRegister());  //Used for register access
                hwc.usDelay() |= reg.getTag((int)waitMicroSec).get(); 
            }
        }
    }
    hwc.usDelay().wait(); 
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_DacOverlap::InitParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_DacOverlap::InitParams(const utl_IPinML& iPins)" << std::endl;

   DCVAPI::DiagSupportAPI::GetTaskParameter("MEAS_DELAY", MeasDelay, 0.0);
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_SWING_RANGE_CHK", DAC_Swing_Range_Chk, false);
   DCVAPI::DiagSupportAPI::GetTaskParameter("TaskMode", TaskMode, 1);
   // This initialization is not required but keep it here for documentation.
   // When adding new DAC Overlap points, must update mpt/mpt_cal.xml
   // set 1
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_1",  DAC_CODE_1,  32512);//0x7F00
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_2",  DAC_CODE_2,  32767);//0x7FFF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_3",  DAC_CODE_3,  32768);//0x8000
   // set 2
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_4",  DAC_CODE_4,  24320);//0x5F00
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_5",  DAC_CODE_5,  24575);//0x5FFF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_6",  DAC_CODE_6,  24576);//0x6000
   // set 3
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_7",  DAC_CODE_7,  28416);//0x6F00
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_8",  DAC_CODE_8,  28671);//0x6FFF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_9",  DAC_CODE_9,  28672);//0x7000
   // set 4
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_10", DAC_CODE_10, 30464);//0x7700
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_11", DAC_CODE_11, 30719);//0x77FF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_12", DAC_CODE_12, 30720);//0x7800
   // set 5
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_13", DAC_CODE_13, 31488);//0x7B00
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_14", DAC_CODE_14, 31743);//0x7BFF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_15", DAC_CODE_15, 31744);//0x7C00
   // set 6
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_16", DAC_CODE_16, 32000);//0x7D00
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_17", DAC_CODE_17, 32255);//0x7DFF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_18", DAC_CODE_18, 32256);//0x7E00
   // set  7
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_19", DAC_CODE_19, 32256);//0x7E00
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_20", DAC_CODE_20, 32511);//0x7EFF
   DCVAPI::DiagSupportAPI::GetTaskParameter("DAC_CODE_21", DAC_CODE_21, 32512);//0x7F00
}
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
void
MPT_DacOverlap::GetParams() {//GetCharParameter gets value from gui
   if (debugPrint()) std::cout << "MPT_DacOverlap::GetParams()" << std::endl;
   DCVAPI::DiagSupportAPI::GetCharParameter("MEAS_DELAY", MeasDelay);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_SWING_RANGE_CHK", DAC_Swing_Range_Chk);
   DCVAPI::DiagSupportAPI::GetCharParameter("TaskMode", TaskMode);
   // set 1
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_1",  DAC_CODE_1);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_2",  DAC_CODE_2);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_3",  DAC_CODE_3);
   // set 2
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_4",  DAC_CODE_4);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_5",  DAC_CODE_5);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_6",  DAC_CODE_6);
   // set 3
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_7",  DAC_CODE_7);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_8",  DAC_CODE_8);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_9",  DAC_CODE_9);
   // set 4
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_10", DAC_CODE_10);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_11", DAC_CODE_11);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_12", DAC_CODE_12);
   // set 5
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_13", DAC_CODE_13);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_14", DAC_CODE_14);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_15", DAC_CODE_15);
   // set 6
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_16", DAC_CODE_16);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_17", DAC_CODE_17);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_18", DAC_CODE_18);
   // set 7
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_19", DAC_CODE_19);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_20", DAC_CODE_20);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_CODE_21", DAC_CODE_21);
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_DacOverlap::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_DacOverlap::TaskSetup(const utl_IPinML& iPins)" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   DIGITAL.Disconnect(UTL_GetPinMLFromPgid(iPins.GetPgid()), DIGITAL_DCL_TO_DUT);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   //   viDriverWorkaround(iPins);
}


LTXC::DCVAPI::DiagStatus
MPT_DacOverlap::Execute(const utl_IPinML& iPins) {
   GetParams();
   const unsigned int testPts[] = {
      DAC_CODE_1,  DAC_CODE_2,  DAC_CODE_3,  // set 1
      DAC_CODE_4,  DAC_CODE_5,  DAC_CODE_6,  // set 2
      DAC_CODE_7,  DAC_CODE_8,  DAC_CODE_9,  // set 3
      DAC_CODE_10, DAC_CODE_11, DAC_CODE_12, // set 4 
      DAC_CODE_13, DAC_CODE_14, DAC_CODE_15, // set 5
      DAC_CODE_16, DAC_CODE_17, DAC_CODE_18, // set 6 
      DAC_CODE_19, DAC_CODE_20, DAC_CODE_21, // set 7 
   };
   const unsigned int numTestPoints(sizeof(testPts)/sizeof(testPts[0]));

   bool dlogPassed(true);

   if (debugPrint()) std::cout << "MPT_DacOverlap::Execute()" << std::endl;

   if (TaskMode == 1)//cal
      GenericDlog::useRegistry(MPT_cal_Registry);
   else//verify
      GenericDlog::useRegistry(MPT_vrf_Registry);

   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   char  testattr[64];
   float max_limit  = 0.0;
   float min_limit  = 0.0;

 //   // don't run if no pins are configured
   if (iPins.GetNumPins() == 0) return DCVAPI::DIAGSTATUS_FAIL;
   double exp = 0.0;
   double specLo = 0.0;
   double specHi = 0.0;
   int dacIndex = 0;
   int testIncr = 0;
   int tstPtIndex = 0;
   utl_IPinML pin;
   
   unsigned int dacSelect[MPT_MAX_DAC] = {0x8, 0x9, 0xB};//F0, F1, F2
   unsigned int dacAddr[MPT_MAX_DAC] = {PAT::PE_CH_F0_LVL, PAT::PE_CH_F1_LVL, PAT::PE_CH_F2_LVL};
   const unsigned int numSamples = 1024;
   
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());
   
   DiagSupportLib::GetTaskLimits("MV", exp, specLo, specHi, 0.0, 0.0, 0.0);

   MptDacCalfactors data;
   
   if (TaskMode == 1)  data.MptInitCal(iPins); //initialize and load calfactors
   
   data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusDataMix()); //std::vector for slot, channel, test pass/fail results, and actual measurements
   
   //take snapshot of registers for restore
   unsigned int  pe_ch_mon_ctl  = reg.read(PAT::PE_CH_MON_CTL);
   unsigned int  pe_ch_diag     = reg.read(PAT::PE_CH_DIAG);
   unsigned int  cal_switch_ctl = reg.read(PAT::CAL_SWITCH_CTL);

   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *sItr);
      reg.setResource(hwc.getResource());
      
      //connect An-Diag to Aux-Mon
      reg.write(PAT::PE_CH_MON_CTL, 
		PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |  //DG
		PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x7 << PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET)    //An-Diag
		);
      
      //Connect the Aux-Mon to ADC
      reg.write(PAT::CAL_SWITCH_CTL, PAT::CAL_SWITCH_CTL_CCAL_WE | (0x0 << PAT::CAL_SWITCH_CTL_CCAL_OFFSET));
   }     
   
   microSecDelay(iPins, 2000);	// Add time delay to make sure all setups are settled down. SPR 166198

   int measIdx = 0;
   for (dacIndex = 0; dacIndex < MPT_MAX_DAC; dacIndex++){ //test each of the dacs
      
      for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
	 Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	 reg.setResource(hwc.getResource());

	 //connect DAC output to An-Diag
	 reg.write(PAT::PE_CH_DIAG, PAT::PE_CH_DIAG_SEL_AD_WE | (dacSelect[dacIndex] << PAT::PE_CH_DIAG_SEL_AD_OFFSET));
      }      
      
      for (tstPtIndex = 0; tstPtIndex < numTestPoints; tstPtIndex++) { //tstPtIndex through DAC values
	 testIncr++;
	 int vectorIdx = 0;
	 
	 DiagSupportLib::GetTaskLimits("MV", exp, specLo, specHi, 0, 0, 0);
	 
	 for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
	    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	    reg.setResource(hwc.getResource());
	    //program DAC value
	    reg.write(dacAddr[dacIndex], static_cast<unsigned int>(testPts[tstPtIndex]));
	 }	    
	 
	 sprintf(testattr, "DacNum=%1d DacCode=0x%4x",dacIndex, testPts[tstPtIndex]);
	    
	 double   expectVal = convertDacValToFloat(static_cast<unsigned int>(testPts[tstPtIndex]));
	 bool     relayControlActive = false;
	 
	 max_limit = expectVal + specHi;
	 min_limit = expectVal + specLo;
	 
	 int pePinOffset(0);
	 for (pePinOffset = 0; pePinOffset < MPT_MAX_PINS_PER_PE; pePinOffset++) {
	    //get 1 channel per PE for testing
	    PinGroupFilter filtOnePinPerPe(iPins, MPT_MAX_PINS_PER_PE, pePinOffset); // use pin filter to get one pin per PE for testing.
	    utl_IPinML onePinPerPe(filtOnePinPerPe.PinMLGroup());
	    
	    if (onePinPerPe.GetNumPins() == 0) continue;//skip to next pePinOffset if no pins
	    
	    FloatS1D results(onePinPerPe.GetNumPins(), 0.0);
	    FloatS1D simVal(onePinPerPe.GetNumPins(), expectVal);
	    FloatS1D maxSample(onePinPerPe.GetNumPins(), 0.0);
	    FloatS1D minSample(onePinPerPe.GetNumPins(), 0.0);
	    double   addMeasDelay = MeasDelay;
	    //measure voltage on AUX_MON using ADC
		
        if ((!DiagSupportLib::GetFactoryMode()) || (!DAC_Swing_Range_Chk))
		{
	       dcvUtil->readADCVoltageMeasure(onePinPerPe,
					   numSamples,
					   results, 
					   simVal,
					   addMeasDelay,
					   relayControlActive); 
		}
		else
		{
           if (TaskMode == 1)
		   {  // Cal
	          dcvUtil->readADCVoltageMeasure(onePinPerPe,
		 			   numSamples,
					   results, 
					   simVal,
					   addMeasDelay,
					   relayControlActive); 
		   }
		   else
		   {  // Verify
              dcvUtil->readADCVoltageMeasureAndMaxMin(onePinPerPe,
					   numSamples,
					   results, 
					   simVal,
					   maxSample,
					   minSample,
					   addMeasDelay,
					   relayControlActive );
		   }
		}

	    utl_IPinMLIter pinItr;
	    utl_IRFloatS1DIter adcMeasItr(results, pinItr);	    

		int diff_index = 0;
	    
	    for (pinItr = onePinPerPe.Begin(); !pinItr.End(); ++pinItr) {
	       if (tr_sp->reset_flag != EVs_RUN_MODE) {return DCVAPI::DIAGSTATUS_NO_STATUS; }
		   const Core::ResourceItem &pin_rsrc = pinItr->GetTesterBusResourceItem();
	       data.pinInfoStatusData1D[vectorIdx].slot = pin_rsrc.getSlotId();
	       data.pinInfoStatusData1D[vectorIdx].chNum = pin_rsrc.getInstrRelativeId();
	       data.pinInfoStatusData1D[vectorIdx].expect1D.push_back(static_cast<unsigned int>(testPts[tstPtIndex]));
	       
	       data.pinInfoStatusData1D[vectorIdx].meas1D.push_back(*adcMeasItr);
               
	       //log each meas with loose limits
	       if (!DCV::GenericDlog::DLog(
					   testIncr,    //testINumber
					   data.pinInfoStatusData1D[vectorIdx].slot,   //slot
					   data.pinInfoStatusData1D[vectorIdx].chNum,  //channel
					   data.pinInfoStatusData1D[vectorIdx].meas1D[measIdx],   //value
					   expectVal, //expected -- need to fix
					   min_limit,  //loLimit
					   max_limit,  //hiLimit
					   DCV::DLOG_SCALE_NONE, //displayScaling
					   DCV::DLOG_UNIT_VOLT,  //baseUnit
					   testattr,             //comment
					   DCV::DlogDefaultPrecision+4, //numDigits
					   DCV::STDF_RATIO_LINEAR
					   )){
		  data.pinInfoStatusData1D[vectorIdx].isPass = false;
	       } else if (dlogPassed != false) dlogPassed = true;

           if (DiagSupportLib::GetFactoryMode() && (TaskMode != 1) && DAC_Swing_Range_Chk)
		   {
	          DCV::GenericDlog::DLog(
					   testIncr + 200,    //testINumber
					   data.pinInfoStatusData1D[vectorIdx].slot,   //slot
					   data.pinInfoStatusData1D[vectorIdx].chNum,  //channel
					   maxSample[diff_index] - minSample[diff_index],
					   0.003,
					   0.001,
					   0.007,
					   DCV::DLOG_SCALE_NONE, //displayScaling
					   DCV::DLOG_UNIT_VOLT,  //baseUnit
					   "Max - Min",             //comment
					   DCV::DlogDefaultPrecision+4, //numDigits
					   DCV::STDF_RATIO_LINEAR
					   );
              diff_index++;
		   }
	       vectorIdx++;
	    }//pinItr
	 }//end onePinPerPe
	 measIdx++;
      } //end for(testPts...)
   }//for (dacIndex...) 

   dcvUtil->init(iPins);
   //restore registers
   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *sItr);
      reg.setResource(hwc.getResource());
      reg.write(PAT::PE_CH_MON_CTL, 
		PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_WE | 
		PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_WE | 
		pe_ch_mon_ctl
		);
      reg.write(PAT::CAL_SWITCH_CTL, PAT::CAL_SWITCH_CTL_CCAL_WE | cal_switch_ctl);
      reg.write(PAT::PE_CH_DIAG, PAT::PE_CH_DIAG_SEL_AD_WE | pe_ch_diag);
   }
   //   PpmuRegisterDump(iPins);
   //calculate calfactors
   if (TaskMode == 1)//Cal
      data.MptCalcAndStoreCal();   
   else if (TaskMode == 2)//verify
      data.MptDacOverlapVerify();
   return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_DacOverlap::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_DacOverlap::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
   TornadoDcvUtil *dcvUtil = TornadoDcvUtil::getInstance();
   dcvUtil->init(iPins);
   VI.Initialize(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   //   viDriverWorkaround(iPins);
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_DacOverlap::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_DacOverlap::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
//  END PPMU VOLTAGE FORCE

