#ifndef EVM_INSTRUMENTSHADOW_H
#define EVM_INSTRUMENTSHADOW_H
#include "EVm_Include.h"

class FXInstrumentShadow;

// Shadow management for EVTC process
//////////////////////////////////////////////////////////////////////////////////

// Create a new msd instrument shadow shared memory or attach to existing one
// Will initialize the attached memory from msd object.
// Assumes the caller is the "master" of the segment
// To be used from evtc only
MSD_FX1_ETIC_API(MSD_STATUS msd_init_inst_shadow(int msdObjID = -1));


// Free all instrument shadow objects and clear all data structures that reference them.
// Shared memory segments can be removed safely after this call
MSD_FX1_ETIC_API(MSD_STATUS msd_close_inst_shadow());


// Shadow management for debugging tools and other processes
//////////////////////////////////////////////////////////////////////////////////

// Connect to existing msd instrument shadow shared memory
// for current msd object 
// Will NOT attempt to create a new shared memory segment
// Will NOT modify the attached shared memory
// Initialize process-private data in msd object from shadow
// To be used from debuging tools
MSD_FX1_ETIC_API(MSD_STATUS msd_connect_inst_shadow(int msdObjID = -1));


#endif
// EVM_INSTRUMENTSHADOW_H

