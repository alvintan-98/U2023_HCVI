/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_dealloc.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#include <stdlib.h>
#include "rtts_stubs.h"
#include "reg_exceptions.h"


/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
void 
ev_PT_dealloc (int32 pid)
{
    RTTS_TRACE1 (EV_PT_DEALLOC, "ev_PT_dealloc(%d)", pid);
    if ((EVr_VALID_PID (pid)) && (cxt != NULL)) {
	// remove the UIRefs from any pattern that is using the PID which is going away
	auto *gpid_ptr_array = GpidObject::GpidPtrArray().GetArray ();
	if (gpid_ptr_array != NULL) {
	    int num_gpids = cxt->GpidArray.LargestDefined()+1;
	    for (int ii=0; ii<num_gpids; ii++) {
		int gpid = cxt->GpidArray [ii];
		GpidObject *gpidptr = (GpidObject *) gpid_ptr_array [gpid];
		if (gpidptr != NULL) {
		    gpidptr->RemoveUIRefs (pid);
		}
	    }
	}

	// Delete the pattern
	GlobalAllocator::DeletePattern (pid);
	// Extract the pattern type
	int32 pattern_type = PatternManagement::GetPidType (pid);
	if (pattern_type == EVr_CPM) {
	    // Remove the referance from the GpidArray by Zapping with default value
	    int gpid = cxt -> GpidArray [pid];
	    // reset to default value
	    (cxt -> GpidArray).Zap(pid);
	    auto *gpid_ptr_array = GpidObject::GpidPtrArray().GetArray ();
	    if (gpid_ptr_array != NULL) {
		GpidObject *gpidptr = (GpidObject *) gpid_ptr_array [gpid];
		// Check if the object still exist and is not destroyed yet
		if (gpidptr != NULL) {
		    if (inside_tp_rec_t_destructor == FALSE) {
			// Remove the pattern from memory by replacing it with other one
			// before calling GpidObject's destructor.
			gpidptr -> RemoveFromMemory ();
		    }
		    // Delete the GpidObject
		    delete gpidptr;	// This will deallocate all the OverlayBlock memory as well
		    gpidptr = NULL;
		    GpidObject::GpidPtrArray().Zap (gpid);	/* Reset the gpid index to default value */
		}
	    }
	}
    }

    RTTS_TRACE0 (EV_PT_DEALLOC, "ev_PT_dealloc complete");
}
