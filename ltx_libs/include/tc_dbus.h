/*
** Copyright 1984-1994, LTX Corporation, Westwood, MA
**
**  tc_dbus.h -- header file which defines structures of all tc
**               to dsp80 communications by way of DBIF.  It 
**               includes the addresses and definition of the
**
** Revision History:
**  
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-18-91    FLB     Added multiple inclusion protection.
**  06-21-91    FLB     Added typedef for GBL_DATA_PTR to help resolve prototyping and
**                          linking problems with MicroTec compiler and TC_ROM.
*/
#ifndef TC_DBUS_H
#define TC_DBUS_H

#include "include/dsp_msg.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/* Definitions for Tracks left in the global data area defined below.
 */

#define TRACKS        10
#define SIGNATURE     0x1234

#define TRACK_1       1
#define TRACK_2       2
#define TRACK_3       3
#define TRACK_4       4
#define TRACK_5       5
#define TRACK_6       6
#define TRACK_7       7
#define TRACK_8       8
#define TRACK_9       9

/*  The following structure defines the global data which are needed
 *  in TC_ROM and by TCOS after it is loaded.
 */

typedef struct 
    {
    WORD    dbif_intrpt ;
    LWORD   dbif_mem_siz ;
    BOOL    timer_int ;
    WORD    eeprom_image ;
    DSP_HDR msg_hdr ;
    WORD    Tracks[TRACKS] ;
    } GBL_DATA;


typedef GBL_DATA    *GBL_DATA_PTR;

typedef struct
    {
    WORD tc_cmd ;         /* 00 -   W - Tc command register         */
    WORD clr_int ;        /* 02 -   w - Clear interrupt register    */
    WORD stat_hs ;        /* 04 - r/w - Status / handshake register */
    WORD dsp_cmd ;        /* 06 - r   - Dsp80 command register      */
    WORD int_reg ;        /* 08 - r   - Interrupt register          */
    WORD eeprom ;         /* 0A   r/w - bit 0 - clock, bit 1 - data */
    } DBIF_REGS_T;


/* loop count for 5 microsecond loop */
#define ONE_HALF_SEC 1250000   

#define CLEAR_INT   1
#define MEMORY_A 1
#define MEMORY_B 2    


//
//typedef struct
//    {
//    LWORD dsp80_int ALIGN_WORD;       /*  E0  380 */
//    LWORD hs_int ALIGN_WORD;          /*  E1  384 */
//    LWORD lvl7_int ALIGN_WORD;        /*  E2  388 */
//    LWORD dsp80_down ALIGN_WORD;      /*  E3  38C */
//    LWORD dbif_timer_int ALIGN_WORD;  /*  E4  390 */
//    } DBIF_VECTOR_SET;
//


/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* TC_DBUS_H */



