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
/// \file     GX1_CalfileTask.cpp
/// \brief    GX1 calfile mandatory tasks
//
// History:
//            2013/06/21   Created.
//
//***************************************************************************

#include "GX1_CalfileTask.h"  //class definition.
#include <iostream>
#include <string>
// // These header files include various API's useful for diagnostics.
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"

#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"//LTXC::Core::TesterBus::ThreadInfo
#include "core/testerbus/resource/SlotRsrcIter.h"
    
//#include "cosmos/cosmlib/time/MicroSecDelay.h"
#include "genericDlog.h"										// for GenericDlog::
#include "instruments/gx1/t_cal/GX1_TCal_Support.h"	// for GX1_LoadTimingCal
#include "check/GX1_Check_TestID_Registry.h"
   
#define LOAD_TCAL 1		// ==1 ==> Load timing cal values with the Timing Cal Applicator

using namespace LTXC;
using namespace DCV;
//using namespace DCVAPI;

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus GX1_LoadDefaultCal::Execute(const utl_IPinML& iPins) {
  // Log test title
  GenericDlog::useRegistry(GX1_ck_Registry);
  GenericDlog::DLogTestTitle("LoadDefaultCal"); 

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    LTXC::PHX_GX1::GX1BoardCalData *calData = 0;
    
    //	    std::cout<<"GX1_LoadDefaultCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;
    
	// Levels Cal
    calData = &PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL);
    calData = &PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
    calData->writeDefaultsToHw(hwc);//defaults written to HW, calstruct not modified.

	DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }

#if LOAD_TCAL
  // Load all default Timing Cal values.
  DCV::GX1::GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, true, true);
	// The Pattern Test in checkers needs Timing cal to ensure its stable, smooth, reliable performance.
#endif
  
  return  DCVAPI::DIAGSTATUS_PASS ;
}

// Load Calibration. This is called at the beginning of the Calibration and the verify flow as a
// mandatory task
LTXC::DCVAPI::DiagStatus GX1_LoadCal::Execute(const utl_IPinML& iPins) {
  // Log test title
  GenericDlog::useRegistry(GX1_ck_Registry);
  GenericDlog::DLogTestTitle("LoadCal"); 

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    LTXC::PHX_GX1::GX1BoardCalData *calData = 0;
    
    //    std::cout<<"GX1_LoadCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;

          //	LTXC::Cosmos::MicroSecDelay::wait(500000); // Generous but not a problem; 600nS should be enough
  
    calData = &PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL);
    calData = &PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
    calData->writeDataToHw(hwc);//defaults written to HW, calstruct not modified.

	DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }

#if LOAD_TCAL
  // Load all default Timing Cal values.
  DCV::GX1::GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, true);
	// Many Timing and Verify Cal tasks need this.
#endif
  
  return  DCVAPI::DIAGSTATUS_PASS ;
}

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
// NOTE: This method has nothing to do with the Timing Cal Applicator.
LTXC::DCVAPI::DiagStatus GX1_SaveCal::Execute(const utl_IPinML& iPins) {

  // Log test title
  GenericDlog::useRegistry(GX1_ck_Registry);
  GenericDlog::DLogTestTitle("SaveCal"); 
  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    LTXC::PHX_GX1::GX1BoardCalData *calData = 0;
    
    //	    std::cout<<"GX1_SaveCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;
    
    calData = &PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
    calData->save();//defaults written to HW, calstruct not modified.
	  DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }
  
  return  DCVAPI::DIAGSTATUS_PASS ;
}

