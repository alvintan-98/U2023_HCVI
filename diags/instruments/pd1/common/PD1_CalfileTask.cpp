//***************************************************************************
//* (c) Copyright 2014-2015, LTX-Credence Corporation                 	    *
//*   This computer program includes Confidential, Proprietary Information  *
//*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
//*   writing by LTX-Credence, you have no license to use or exploit this   *
//*   program, and all use, disclosure, and/or reproduction is prohibited   *
//*   unless authorized in writing by an officer of LTX-Credence.           *
//*   All Rights Reserved.                                                  *
//***************************************************************************
//
/// \file     PD1_CalfileTask.cpp
/// \brief    PD1 calfile mandatory tasks
//
// History:
//            10/13/2014  Anthony T. Created.
//
//***************************************************************************


#include <iostream>
#include <string>
#include "manager/ThreadInfo.h"  //LTXC::Core::TesterBus::ThreadInfo
#include "PD1_CalfileTask.h"  //class definition.
#include "include/dev/PinSupport.h"
// // These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "config/phx_pd1/PD1CalData.h"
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
PD_CalfileTask::InitParams(const utl_IPinML& iPins) {
    if (debugPrint()) std::cout << "PD_CalfileTask::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware.
// It is called once per task execution.
void
PD_CalfileTask::TaskSetup(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "PD_CalfileTask::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

LTXC::DCVAPI::DiagStatus
PD_CalfileTask::Execute(const utl_IPinML& iPins) {

    bool status(true);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    if (debugPrint()) std::cout << "PD_CalfileTask::Execute()" << std::endl;
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    if (taskName.compare("Save Calfile") == 0)
        DCV::GenericDlog::DLogTestTitle("Save Calfile");
   
    Core::Resource const rsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
        LTXC::PD::PDCalData *calData = 0;
        tm_rslt ret = PASS;
        if (debugPrint())
            std::cout<<"PD_CalfileTask::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;

        if(taskName.compare("Load Calfile") == 0){
            //calfile mode needs to be changed in order to force reload from file
            calData = &PD::PDCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true);
            DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
        }
        else if (taskName.compare("Save Calfile") == 0) {
            int slot = slotItr.getSlotId();
            calData = &PD::PDCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
            // Any exception that occurs during CalData::save will be treated as a failure
            // to save for the current slot and not re-thrown, so that save can be attempted
            // for the remaining slots.
            try {
                // Mark the 2.5V and 5V measure voltage ranges as inactive
                // (unused) in the cal file.  They are unused for both PD1 and
                // PD2.  The mark is necessary to prevent false error messages
                // from the cal expiration checker.  For PD1, the 20V MV range
                // is inactive.  Also mark the resistor values as inactive.
                // None of the resistors are currently calibrated.
                std::ostringstream slotBuff;
                slotBuff << "Slot" << slot;
                Core::Resource slotRsrc(slotBuff.str());
                Core::Resource allPD1("PD1");
                if (allPD1.hasIntersect(slotRsrc))
                  calData->ppmu.mv.accessElement()[PD::RANGEV_20V].markForUpdate(CalData::Element::Inactive);
                calData->ppmu.resistor.accessElement()[PD::LOAD_CONTINUITY].markForUpdate(CalData::Element::Inactive);
                calData->ppmu.resistor.accessElement()[PD::LOAD_LEAKAGE   ].markForUpdate(CalData::Element::Inactive);
                calData->ppmu.mv.accessElement()[PD::RANGEV_2p5V].markForUpdate(CalData::Element::Inactive);
                calData->ppmu.mv.accessElement()[PD::RANGEV_5V  ].markForUpdate(CalData::Element::Inactive);

                calData->save();
            } catch ( std::exception &e )
            {
                try {
                  // Dlog a fail, so the diag summary shows the slot as
                  // failing, but do not allow the datalogger to throw another
                  // exception.
                  DCV::GenericDlog::DLogFailMessage(slot, 0, 0, e.what(), "");
                }
                catch (...) {
                }
                ret = FAIL;
            }
            status &= DCV::GenericDlog::DLog(
                1000,                    //const int testID
                slotItr.getSlotId(),     //const int slot
                0,                       //const int channel
                ret,                     //const double value
                PASS,                    //const double expected
                PASS,                    //const double loLimit
                PASS,                    //const double hiLimit
                DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
                DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
                "Cal File Save Status",  //const char *comment
                0                        //const int numDigits=6,
            );
        }
        else if (taskName.compare("LoadCalfileV") == 0){
            calData = &PD::PDCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, true);
        }     
    }  //slot loop

   return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void
PD_CalfileTask::TaskCleanup(const utl_IPinML& iPins) {
    if (debugPrint()) std::cout << "PD_CalfileTask::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void
PD_CalfileTask::UpdateCharParams(const utl_IPinML& iPins) {
    if (debugPrint()) std::cout << "PD_CalfileTask::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
