
// *****************************************************************************************************************************
// **                                               TIMING CALIBRATION MAIN PROGRAM                                           **
// *****************************************************************************************************************************
//
//      UPDATES:
//          KSF CREATE   MAR    13 1985     Original release.
//          JNN 06-07-93 Removed references to CAL2_RELAY as per BS.
//          SHN  3-16-95 Updated for multisite, removed channel_xref[], modified restore_init_cond(), get_length_offsets(), save_init_cond()
//                       init_load_bd(), timing_calibrate(), did not update any of the D100 stuff.
//          06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
//
//    This is the main program for the Timing calibration process. 
//
//
//
//    max tpa offset  


#include "timcal.h"

//VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV//
//                                                                                           //
//                                                                                           //
//VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV//
