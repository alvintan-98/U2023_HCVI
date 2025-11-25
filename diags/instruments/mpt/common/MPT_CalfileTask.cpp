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
/// \file     MPT_CalfileTask.cpp
/// \brief    MPT calfile mandatory tasks
//
// History:
//            2013/03/15  -nbg- Created.
//
//***************************************************************************


#include <iostream>
#include <string>
#include "manager/ThreadInfo.h"  //LTXC::Core::TesterBus::ThreadInfo
#include "../cal/MPT_CalSupport.h"
#include "MPT_CalfileTask.h"  //class definition.
// // These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/resource/SlotRsrcIter.h"

#include "genericDlog.h"              // for GenericDlog::

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;


//using namespace LTXC;

namespace {
  // Show additional information in the dataviewer window,
  // if the environment variable is set to non-zero
  bool debugPrint() {
    // static causes local variable to be "set on first call".
    // After first call, change this variable in the debugger
    static bool debug_enable = (getenv("LTXC_DEBUG_CALFILETASKS") != 0);
    return debug_enable;
  }
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void
MPT_CalfileTask::InitParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_CalfileTask::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
MPT_CalfileTask::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_CalfileTask::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

LTXC::DCVAPI::DiagStatus
MPT_CalfileTask::Execute(const utl_IPinML& iPins) {

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   if (debugPrint()) std::cout << "MPT_CalfileTask::Execute()" << std::endl;
   std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

   for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
       Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
       LTXC::MP1::MP1BoardCalData *calData = 0;

      if (debugPrint())
	    std::cout<<"MPT_CalfileTask::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;

       if (taskName.compare("LoadDefaultCal") == 0) {//Checker
	  calData = &MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true);
	  calData->writeDefaultsToHw(hwc);//defaults written to HW, calstruct not modified.
	  //FIX_ME  writeDefaultsToHw doesn't return a status
	  DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
       }
       else if(taskName.compare("LoadCalfile") == 0){
	  //calfile mode needs to be changed in order to force reload from file
	  calData = &MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true);
	  calData->writeDataToHw(hwc);  //cal data written to HW
	  //FIX_ME  writeDataToHw doesn't return a status
	  DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
       }
       else if (taskName.compare("SaveCalfile") == 0) {
	  calData = &MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
	  calData->save();
	  //FIX_ME  save doesn't return a status
	  DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
       }
       else if (taskName.compare("LoadCalfileV") == 0){
	  calData = &MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true);
	  calData->writeDataToHw(hwc);  //cal data written to HW
       }
   }  //slot loop

   if (taskName.compare("LoadDefaultCal") == 0) {//Checker
      // The block below is needed because writeDefaultsToHw does not update the SW calstruct.
      //These calfactors only reside in SW, therefore, they need to be initialized manually.
      int adcRange = 0;
      for(; adcRange < MP1::ADC_GAIN_MAX; adcRange++){
         MptADCTransferCalfactors MptAdcCalData(adcRange);
	 MptAdcCalData.MptInitCal(iPins);      //initialize and load default calfactors in SW
      }
      MptResistorCalfactors  MptResistorCalData;

      MptResistorCalData.MptInitCal(iPins); //initialize and load default calfactors in SW
   }

   if(debugPrint())
      PpmuCalfactorDump(iPins);//dump calfactors to dataviewer

   return DCVAPI::DIAGSTATUS_DONE;
}
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
MPT_CalfileTask::TaskCleanup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_CalfileTask::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
MPT_CalfileTask::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_CalfileTask::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
