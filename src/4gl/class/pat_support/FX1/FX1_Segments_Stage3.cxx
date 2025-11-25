/* *****************************************************************************
   File:	        Segments_Stage3.cxx
   Created:	        04-15-2003  Henk Zantman
   Purpose:	        Source file for Segment related objects

   ***************************************************************************** */
#if defined (PHASE_EXEC_LIB)
#include <TestProg_TRIL.hxx>
#endif

#include <Segments.hxx>
#include <tester_config.h>

#if defined (PHASE_EXEC_LIB) || defined (TPA)
#include "IDrivers.h"
#endif

#if defined (TPA)
#endif

//==============================================================================================
// EV_SegmentTrigObj - This object contains the trigger setups assigned for this segment
//		       based on segid.
//==============================================================================================

extern int PecfxGetPhysicalSlot (int virtual_slot); // in Pecfx.cpp

// index is virtual pec slot, value in the index is physical pec slot.
int VirtToPhysPecPerCage[] = { 3, 4, 2, 5, 1, 6, 0, 7 };
int MX20C_VirtToPhysPecPerCage[] = { 3, 4, 2, 5, 6, 1, 7, 0 };

//--------------------------------------------------------------------
