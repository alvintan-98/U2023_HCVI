/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation, Westwood, MA.
**
**  include/cbits.h  ---  Header file for the Cbits-64 driver.
**  
**      assumes:
**                  include/cbits_ops.h
**                  include/tc_tm_ss.h
**
** Revision History:
**  
**  01-02-01  bkd    SPR LTXun14164 - major overhaul of cbits driver as part of fix for
**                       gnu compiler bug (!) in cbits for suntc.  The problem was the
**                       ubiquitous CBITS_SHADOW union used ALIGN_WORD pragma, but the
**                       GNU compiler handled this incorrectly when it was embedded in
**                       the CBITS_REG_STRUCT, and incorrect data was being written.
**                       Removing the ALIGN_WORD resulted in bus errors, though, so I
**                       fixed the problem by changing CBITS_SHADOW to just be the word
**                       array portion, and converting all the LWORD references to WORD
**                       references, thus removing the unaligned lword access bus error 
**                       issues and also all the ALIGN_WORD issues.
**  10-10-94  bkd    Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                       enable correct struct alignment on SUNs.  Added 
**                       multiple inclusion protection.
**  12-09-91  FLB    Moved typedef of FPTR from here to cbits.c because it need
**                       only be static there.
**  09-12-90  FLB    Added macros to allow using separate bits to control debug
**                       output.
**                   Added conditional compilatin to the CBITS_DATA_SPACE register
**                       structure in order to remove the fields used only in the
**                       simulator.
**  09-04-90  FLB    Added field ss_tbl to CBITS_DATA_SPACE to support stored
**                       states.  This added the assumption that tc_tm_ss.h
**                       is also being included.
**  06-14-90  FLB    Added fields assigned_heads and cur_head to CBITS_DATA_SPACE
**                       so that the full muxed driver functionality can be
**                       implemented.  This will allow reinitialization when
**                       programs are unloaded.
**                   Added field alm_tst_strb to CBITS_REGS so that it would be
**                       available to the driver.
**                   Added definition of CBITS_ALARM_FLAG_MASK so that the alarm flag
**                       can be masked out of the status register.
**  06-27-89  FLB    Added field alarm_shadow to the data space so that the simulator
**                       would have a place to read its alarms from.
**  04-24-89  FLB    Altered STATUS_BUF to depend upon MAX_NO_CBITS which is now in
**                       cbits_ops.h so that the status page uses the same definition.
**                   Removed definitions of Cbits Statuses (CBITS_HI, CBITS_LO, and
**                       CBITS_ALM) since they are now in cbits_ops.h where the 
**                       status page routines can reference them.
**                   Changed CBITS_LEN from 4 to expression depending upon MAX_NO_BITS
**                       since that is what it actually gets derrived from.  All
**                       will be ok as long as bits are added at least one LWORD at
**                       a time.
**                   Changed union CBITS_SHADOW from using hard sizes to deriving
**                       the array sizes from CBITS_LEN.
**  04-20-89  FLB    Created the structure CBITS_DATA_SPACE to define the structure
**                       required for the cbits' data space.
**                   Removed the hardware address definitions since they must now
**                       be determined at run time rather than compile time.
**                   Created structure CBITS_REG_STRUCT to be used in mapping the
**                       hardware, or hardware simulation, into memory.
*/
#ifndef CBITS_H
#define CBITS_H

#include "ltx_std.h"
#include "cbits_ops.h"
#include "head_util.h"
#include "tc_tm_ss.h"

/*
** Length is the number of words at 8 bits per byte
*/
#define  CBITS_LEN  ((MAX_NO_CBITS / 8) / sizeof(WORD))


/*
** Cbits shadow.
*/
typedef struct
    {
    WORD w[CBITS_LEN];
    } CBITS_SHADOW;


/*
** Data buffer.
*/
typedef struct
    {
    LWORD size;
    CBITS_SHADOW data;
    } DATA_BUF;

/*
** Status buffer for communicating with status window.
**  Looks like a data buffer to the TC.
*/
typedef struct
    {
    LWORD size;
    BYTE cbit [MAX_NO_CBITS]; /* MAX_NO_CBITS is found in cbits_ops.h */
    } STATUS_BUF;

/*
** Cbits data space requirements
*/
typedef struct
    {
    HEAD_SET_TYPE   assigned_heads;
    HEAD_ID_TYPE    cur_head;
    TC_TM_SS_T      *ss_table;
    LWORD           *buffer_pointer;
    DATA_BUF        data_buffer;
    STATUS_BUF      status_buffer;
    CBITS_SHADOW    shadow;
        /* #if ! defined ( TCOS ) & ! defined(SUN_TCOS) */ /* The following are only used for alarms in the simulator */
    CBITS_SHADOW    alarm_shadow;
    WORD            status_reg;
        /* #endif */
    } CBITS_DATA_SPACE;

/*
** Hardware Mapping structure:
*/

typedef struct
    {
    WORD            rd_status    ;   /* (cbits_base + 0X0000) */
    WORD            alm_tst_strb ;   /* (cbits_base + 0X0002) */
    BYTE            pad_1[0X04]  ;   /* (cbits_base + 0X0004) */
    WORD            reset        ;   /* (cbits_base + 0X0008) */
    BYTE            pad_2[0X02]  ;   /* (cbits_base + 0X000A) */
    WORD            set_all      ;   /* (cbits_base + 0X000C) */
    WORD            wr_status    ;   /* (cbits_base + 0X000E) */
    WORD            clr_alarms   ;   /* (cbits_base + 0X0010) */
    BYTE            pad_3[0X80]  ;   /* (cbits_base + 0X0012) */
    CBITS_SHADOW    set          ;   /* (cbits_base + 0X0092) */
    BYTE            pad_4[0X08]  ;   /* (cbits_base + 0X009A) */
    CBITS_SHADOW    read         ;   /* (cbits_base + 0X00A2) */
    BYTE            pad_5[0X08]  ;   /* (cbits_base + 0X00AA) */
    CBITS_SHADOW    rd_alarms    ;   /* (cbits_base + 0X00B2) */
    } CBITS_REG_STRUCT;

/*
** Cbits status register masks
*/
#define CBITS_ALARM_FLAG_MASK   0x0100
#define CBITS_INT_PENDING_MASK  0x0200

/*
** Cbits debugging definitions
*/
#define CB_STATUS_DBG_MASK  0x002
#define CB_STATES_DBG_MASK  0x004
#define CB_MASK_DBG_MASK    0x008
#define CB_READ_DBG_MASK    0x010

#define DEBUG_CBITS_STATUS  ((debug_cbits & CB_STATUS_DBG_MASK) != 0)
#define DEBUG_CBITS_STATES  ((debug_cbits & CB_STATES_DBG_MASK) != 0)
#define DEBUG_CBITS_MASKING ((debug_cbits & CB_MASK_DBG_MASK)   != 0)
#define DEBUG_CBITS_READ    ((debug_cbits & CB_READ_DBG_MASK)   != 0)

#endif /* CBITS_H */
