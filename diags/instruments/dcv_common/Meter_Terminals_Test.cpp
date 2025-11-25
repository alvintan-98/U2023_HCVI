/*************************************************************************\
* (c) Copyright 2015-2015 Xcerra Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Xcerra  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Xcerra  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: Meter_Terminals_Test.cpp
// Description:
//    Definition of classes for meter front/rear terminals check.
//
// History:
//    2015/09/30  B. White    Created
//    yyyy/mm/dd  Name        ...
//
//////////////////////////////////////////////////////////////////////////////////////

#include "Pgid.hxx"
#include "Meter_Terminals_Test.h"
#include "dmm/diag/DMMDiag.h"
#include "genericDlog.h"        // for GenericDlog
//#include "dev/PinGroupFilter.h" // from /vobs/diags/include
#include "dev/PinSupport.h"
#include "dev/DcvApiDiagSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter

using namespace LTXC;

using namespace UTL;

static DiagRegistry Common_ck_Registry[]
= {
   //////////////////////////////////////////////////////////////////////////
   // Description                                         First           Last+1
   // ------------------------------------------          -----           ------
   { "DMM Rear Terminals Chk",                            900000,       910000 },
   { "DMM Rear Terminals Cal",                            910000,       920000 },
   { "DMM Rear Terminals Vrf",                            920000,       930000 },
   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

static int DLOG_INCREMENT = 10;


DCVAPI::DiagStatus Meter_Terminals_Test::Execute(utl_IPinML const &iPins)
{
  bool foundDmm(false);
  DCV::GenericDlog::useRegistry(Common_ck_Registry);
  // TODO:  Read title string from DiagSupportLib::GetExternalName,
  // and add all appropriate name strings to the registry above.
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
  Core::Resource sysDmmRrc("SYSTEM_DMM");
  if (!sysDmmRrc.empty()) {
	// Define the Unison PinM object for the system meter.  This pin object
	// is needed for all calls to the Unison DMM driver.	
	int dmmSlot(sysDmmRrc.getFirstResourceItem().getSlotId());
	std::string diagDmmPinName("Slot" + std::to_string(dmmSlot) + "Pins");  
    PinML sysDmmPins(diagDmmPinName.c_str());
    for (PinMLIter pItr = sysDmmPins.Begin(); !pItr.End(); ++pItr) {
      foundDmm = true;
      static bool sysDmmInitialized = false;
      if (! sysDmmInitialized) {
        DMMDIAG.Initialize(*pItr);
        sysDmmInitialized = true;
      }
      bool rear = DMMDIAG.UsingRearTerminals((*pItr), true/*simValue*/);
      // Read from the DMM using the DMM pin, but dlog against the instrument
      // slot for the currently selected checker / cal / verify group.  This is
      // to prevent "slot 208" from appearing in the diag summary, which is
      // confusing.  Must Dlog against all instrument slots, or the SMC+ will
      // display the "cal expired" triangle for the untested slots.
      int slot = -1;
      int previousSlot = -2;
      for (utl_IPinMLIter iPinItr = iPins.Begin(); !iPinItr.End(); ++iPinItr) {
        int slot = (*iPinItr).GetBoardSlot();
        if (slot != previousSlot) {
          DCV::GenericDlog::DLog(10, slot, 0,
            rear,
            true, true, true,
            DCV::DLOG_SCALE_NONE,
            DCV::DLOG_UNIT_BOOL, "SYSTEM_DMM using rear terminals", 0);
            previousSlot = slot;
        }
      }  // for iPins
    }  // for dmm pins
  }
  if (!foundDmm) {
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
      int const slot(slotItr.getSlotId());
      DCV::GenericDlog::DLogFailMessage(slot, 0, 12, "Meter Terminals", " DMM is required to be connected.");
    }
  }

  return DCVAPI::DIAGSTATUS_DONE;
}
