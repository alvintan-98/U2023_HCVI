///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2008 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  tmuDefines.h
//
// Some basic Part Number and Rev definitions pertaining to FXTMU.
// Please do NOT include any other header files, which could introduce
// unnecessary dependencies for SysInventory.cpp.
//
// The "correct" value for minimum revision level is determined by looking at
// the ECO revision history for the given FPGA.  Only ECO's with
// implementation code "A" (mandatory field upgrade) should be considered, and
// this often means only the original product release ECO.  Anything less than
// a class A ECO is optional, as far as existing customers are concerned, and
// we don't want to see checker failures for optional firmware upgrades.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////
#ifndef   _TMU_DEFINES_H_
#define   _TMU_DEFINES_H_

//---------------------------------------------------------------------
// Limits for TMBD1 & digital path TMU .

// Baseboard
        // SPR 121735:  rev 38 is legal for assy 974-1010-00.
#define TMBD1_FPGA_MIN_REV       (38)
#define TMBD1_FPGA_MAX_REV       (255)

// rider card
	// SPR 122180:  rev 15 is legal for assy 956-1011-00.  See ECO WW1110131.
#define FXTMU_FPGA_MIN_REV          (15)
#define FXTMU_FPGA_MAX_REV          (255)

//---------------------------------------------------------------------
// Limits for the new FXTMP (aka "DIRECT TMU" or "DIRECT TMP") only.

// Baseboard
#define TMBD_DIR_FPGA_MIN_REV       (129)
#define TMBD_DIR_FPGA_MAX_REV       (255)

// rider card
#define FXTMP_FPGA_MIN_REV          (103)
#define FXTMP_FPGA_MAX_REV          (255)

//---------------------------------------------------------------------
// SysInventory.cpp does not distinguish between TMU and TMP, so here we will
// create definitions for "min of mins" and "max of maxs" that will apply to
// either type of TMBD / TMU.

#define TMU_MIN(a,b)   ((a) <= (b) ? (a) : (b))
#define TMU_MAX(a,b)   ((a) >= (b) ? (a) : (b))

#define TMBD1_OR_TMBD3_MIN_REVISION   TMU_MIN(TMBD1_FPGA_MIN_REV, TMBD_DIR_FPGA_MIN_REV)
#define TMBD1_OR_TMBD3_MAX_REVISION   TMU_MAX(TMBD1_FPGA_MAX_REV, TMBD_DIR_FPGA_MAX_REV)

#define TMU_OR_TMP_MIN_REVISION   TMU_MIN(FXTMU_FPGA_MIN_REV, FXTMP_FPGA_MIN_REV)
#define TMU_OR_TMP_MAX_REVISION   TMU_MAX(FXTMU_FPGA_MAX_REV, FXTMP_FPGA_MAX_REV)



#endif /* _TMU_DEFINES_H_ */
