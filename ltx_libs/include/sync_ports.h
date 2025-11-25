/*
 *  include/sync_ports.h  --  include file for sync panel driver.
 *
 *  assumes:
 *          "include/head_util.h"
 *          "include/tc_tm_ss.h"
 *
 * Revision History:
 *
 *  98-03-25    cheil   Added definition for SYNC_PM_BASE_OFFSET.
 *  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
 *                          enable correct struct alignment on SUNs.
 *  12-10-91    FLB     Added multiple inclusion protection.
 *                      Moved FPTR to sync_ports.c because there is no need for it
 *                          to be public.
 *                      Moved SYNC_CONNECT_T from here to sync_ops.h so that the
 *                          action packet structure would be documented here where
 *                          the opcode is defined.
 *  10-08-90    FLB     Added field ss_table_ptr to the SYNC_DATA_SPACE struct to
 *                          support stored states.
 *                      Added field cur_head to the SYNC_DATA_SPACE so that there
 *                          would be a location to store it when the opcode is received.
 *  09-13-90    FLB     Moved definitions of MAX_TRIG and MAX_PORT from here to
 *                          sync_ops.h where they have been changed to MAX_SYNC_TRIGS
 *                          and MAX_SYNC_PORTS respectively so that they are now 
 *                          available to the compiler.
 *  05-03-89    FLB     Added definitions for SYNC_PORTS_CLEAR and SYNC_TRIG_CLEAR
 *                          so that the hardware could be easily set to a known state.
 *                      Added definition of SYNC_REG_STRUCT to make it easier to
 *                          access the hardware from the device's base address.
 *                      Added the definition of SYNC_PH_BASE_OFFSET to preserve the
 *                          offset of the sync ports registers from the PH's base
 *                          address.
 *                      Deleted objects SYNC_PORT_CONNECT and SYNC_PORT_TRIG since
 *                          these offsets are now implicit in the SYNC_REG_STRUCT.
 *                          the value of SYNC_PH_BASE_OFFSET is that which 
 *                          SYNC_PORT_CONNECT had.
 *                      Added definitions for HI_SIG_ID, LO_SIG_ID, PM_CLK_SIG_ID(cnum),
 *                          PM_EVT_SIG_ID(enum), SFT_TRG_SIG_ID(tnum), and 
 *                          SFT_TRG_PORT_MASK(tnum) to help make the software more
 *                          readable.
 *                      
 ******************************************************************************
 *
 *      The sync panel has three ports onto which any of the
 *      following signals may be muxed:
 *
 *              Pacemaker clock lines 1-8
 *              Software triggers 1-3
 *              Pacemaker events 1-3
 *
 *      To connect any of these signals to the sync port, a setup
 *      mask must be written to the "port connect" register.  The
 *      mask has four bits dedicated to each sync port:
 *
 *              bits [0:3]  -   port 1
 *              bits [4:7]  -   port 2
 *              bits [8:11] -   port 3
 *
 *      Each of these four bits specify which signal is to be
 *      muxed to the corresponding port:
 *
 *              0000  -   software trigger 1
 *              0001  -   software trigger 2
 *              0010  -   software trigger 3
 *              0011  -   pacemaker event 1
 *              0100  -   pacemaker event 2
 *              0101  -   pacemaker event 3
 *              0110  -   logic "0"
 *              0111  -   logic "1"
 *              1000  -   pacemaker clock 1
 *              1001  -   pacemaker clock 2
 *              1010  -   pacemaker clock 3
 *              1011  -   pacemaker clock 4
 *              1100  -   pacemaker clock 5
 *              1101  -   pacemaker clock 6
 *              1110  -   pacemaker clock 7
 *              1111  -   pacemaker clock 8
 *
 *      The state of any of the software triggers may be changed
 *      by writing to the "port trigger" register with the
 *      following mask:
 *
 *              bit 0  -  software trigger 1
 *              bit 1  -  software trigger 2
 *              bit 2  -  software trigger 3
 */
#ifndef SYNC_PORTS_H
#define SYNC_PORTS_H

#include "include/head_util.h"
#include "include/tc_tm_ss.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
#define SYNC_PH_BASE_OFFSET     0x0100
#define SYNC_PM_BASE_OFFSET     0x01E0

/* Masks */
#define SETUP_MASK              0x000f
#define MASK1                   0x000f
#define MASK2                   0x00f0
#define MASK3                   0x0f00
#define SHIFT1                  0
#define SHIFT2                  4 
#define SHIFT3                  8

#define PULSE_WIDTH             100         /* milliseconds */
#define TRIG                    (-1)        /* trig 1  = 0000 */
#define EVT                     2           /* event 1 = 0011 */
#define CLK                     7           /* clk 1   = 1000 */

#define HI_SIG_ID               7           /* 0111 */
#define LO_SIG_ID               6           /* 0110 */

#define PM_CLK_SIG_ID(cnum)     (cnum + CLK)    /* assumes cnum in 1..8 */
#define PM_EVT_SIG_ID(enum)     (enum + EVT)    /* assumes enum in 1..3 */
#define SFT_TRG_SIG_ID(tnum)    (tnum + TRIG)   /* assumes tnum in 1..3 */

#define SFT_TRG_PORT_MASK(tnum) (1 << (tnum-1)) /* assumes tnum in 1..3 */

#define SYNC_TRIG_CLEAR     ((WORD) 0)
#define SYNC_PORTS_CLEAR    ((WORD) (  (LO_SIG_ID << SHIFT3) \
                                     | (LO_SIG_ID << SHIFT2) \
                                     | (LO_SIG_ID << SHIFT1) \
                            )       )
                      
#define MAX_PM_CLK              8
#define MAX_PM_EVT              127

/* Hardware Mapping structure:
 */


typedef struct
    {
    WORD    connect ;   /* (sync_base + 0x0000) */
    WORD    trigger ;   /* (sync_base + 0x0002) */
    } SYNC_REG_STRUCT ;


/* Data space requirements
 */

typedef struct
    {
    SYNC_REG_STRUCT cur_state ;
    HEAD_SET_TYPE   assigned_heads ;    /* from head_util.h */
    HEAD_ID_TYPE    cur_head ;          /* from head_util.h */
    TC_TM_SS_T     *ss_table_ptr ;      /* from tc_tm_ss.h  */
    } SYNC_DATA_SPACE ;


/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* SYNC_PORTS_H */

