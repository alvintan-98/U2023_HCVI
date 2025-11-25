/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1994, LTX Corporation
 *
 *
 *  AP_GLOBAL_DEFS.H --  contains globally used constants for the analog pin test module
 *
 * Revision History:  MM-DD-YY
 *
 *  03-09-94    bkd     Created this file my moving BITS_PER_LWORD, AP_MAX_BANK_NO,
 *                          AP_NO_CHANS, AP_MAX_CHAN_NO, AP_RET_SET_DIM, and 
 *                          AP_MAX_STATES from ap.h to here.  I did this so that 
 *                          these constants can be gotten by outside subsystems 
 *                          without needing to include all the other AP constants, 
 *                          structures, and macros.  This file is #included in ap.h, 
 *                          so that any source code already including ap.h will not 
 *                          need to be changed.
 */

#ifndef AP_GLOBAL_DEFS_H
#define AP_GLOBAL_DEFS_H

/**************************************************************/
/*******************  ANALOG PIN SYSTEM CONSTANTS    **********/
/**************************************************************/
            
#define NULL_AP     0       /* No AP control present */
#define QUAD_AP     1       /* Quad AP, in CRATE_PIN type crates */
#define OCTAL_AP    2       /* Octal AP, in CRATE_AP_96PIN type crates */

#define BITS_PER_LWORD          32      /* highly un-portable, but what else can you do !! */

#define AP_MAX_BANK_NO           6      /*  HPC: 6 banks * 24 pins_per_bank = 144 max pins !! */

#define AP_NO_CHANS              24     /* Actually used as # of AP channels per bank */

#define AP_MAX_CHAN_NO         (AP_MAX_BANK_NO * AP_NO_CHANS)

/* the following definition (analog pin return set dimension) determines how many 32 bit   */
/* long words are required to hold a bit string AP_MAX_CHAN_NO bits long, and handles the  */
/* fact that it may not be an even multiple of 32...it is used to determine how to fill in */
/* channel sets in answer packets, as well as how much storage to allocate in LCL_VARS for */
/* channel sets...                 */
#define AP_RET_SET_DIM          ((AP_MAX_CHAN_NO % BITS_PER_LWORD) == 0 ? \
                                    (AP_MAX_CHAN_NO / BITS_PER_LWORD) : \
                                    ((AP_MAX_CHAN_NO / BITS_PER_LWORD) + 1)) 

#define AP_MAX_STATES           3200    /* For use outside AP */

#define AP_OCTAL_MAX_STATES     3200
#define AP_QUAD_MAX_STATES       200

#endif
