/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-2001, LTX Corporation, Westwood, MA.
**
**  cbits.c
**
**      Cbits-64 driver.  
**      This driver is written for both the hardware and the simulator.
**      Compiler switches have been put in to compile dummy registers 
**      for the simulator.
**
**  Revision History:
**
**  02-12-04  son    Alignment project: removed TCOS-related codes
**  02-04-04  phu    Added CAST_OK to several pointer conversions.
**  01-02-27  dlr    SPR LTXun15649 - Fixed cb_read_alarms_flag for suntc and sim.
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
**  00-12-06   ll    SPR LTXun14338 - The driver wasn't releasing all TC memory when stored
**                       state size was set to 0.
**  00-11-02  bkd    SPR LTXun14100 - Fix cbit set bug due to LTX12490 fix for suntc
**                       alignment probs
**  99-08-04  dlr    SPR 05588 - Fixed SPR LTXun05588. The close cbits [set] on <:list:> was
**                       affecting cbits outside of the list. The open cbits was also broken.
**                       Changed the cb_close() and cb_open(), so that the mask was cleared prior 
**                       to calling cb_make_mask().
**  99-05-19  aday   Cadence / Envision speedup project
**  97-05-16  ras    SPR 10347 - Modifcations to SRP 8796 changes, put set cbits back
**                       to previous method so as not to break existing cadence programs
**  96-05-15  pk     SPR 8796 - fix set cbits to <int>, fix read cbits into
**                       <set_expr> on <:list_expr:>
**  94-07-27  RTP    SPR 5421 pass tm_id to tc_tm_state
**  10-23-92  tga    Fixed cb_set_mask() to convert integer or lword cbit numbers into
**                       a bit position. Fixed cbits_ap ptr in cb_set_on_list(), it 
**                       was being moved 1 word too far past end of the list (spr #3341).
**  12-05-91  HCM    ANSI Conversion
**  09-27-90  AMM    Added macro calls to conditionaly compile debug code for final configuration
**                       Added tc_dbg_macros.h to include list
**  09-13-90  FLB    Made changes to allow status register access during simulation.
**  09-04-90  FLB    Altered routine cbits_init to deallocate the state table
**                       if it exists.
**                   Created routines cb_store_state and cb_load_state so that
**                       stored states can be supported.
**                   Altered routine cbits_global_ops to handle storing and
**                       restoring of stored states.
**                   Added macros CBITS_Alarm_reg_ptr and CBITS_Read_reg_ptr to
**                       help simplify the code in routines where the different
**                       register was used for these purposes in hardware verses
**                       the simulator.
**                   Reordered routines in file and made all internal routines
**                       static.  This required moving the dispatch table
**                       cbits_funcs[] to a location following the function
**                       routines so that the Whitesmith's linker could find the
**                       addreesses to fill into the table.
**  06-14-90  FLB    Modified routine cbits_global_ops so that it now processes
**                       opcodes TM_EXEC_COOKIE, TM_SET_ACTIVE_HEAD, TM_ASSIGN_HEAD,
**                       and implemented cookie CK_REINITIALIZE, so that the
**                       hardware can be guaranteed to be reinitialized when
**                       a program is unloaded.
**                   Changed action packet dispatch routine cbit to handle multiple
**                       function packets in the same action packet.
**                   Added routines cb_read_sts_reg, cb_read_alarm_flag and 
**                       cb_alarm_test so that this functionality will now be 
**                       available.
**  05-07-90  FLB    Replaced use of debug_drvr with use of debug_cbits so that
**                       debugging can be more specific.
**                   Deleted all uses of '#ifdef DEBUG' so that this driver would
**                       easily debugged like all the other TC based drivers.
**  06-27-89  FLB    Added all uses of '#ifdef TCOS' so that the driver will work in
**                       the simulator again.
**  06-07-89  FLB    Added include of head_util.h and moved tm_types.h from after
**                       rrt.h since they are now both needed by rrt.h.
**  04-25-89  FLB    Added comment explaining scope and use of object cbits_ap.
**                   Made cbits_ap and cbits_funcs static rather than ed.
**                   Deleted objects cbits_shadow, data_buf, status_buf, and
**                       cbits_data_ptr since they must now reside in
**                       the data_space of the device entry for each cbits card.
**                   Deleted all hardware and simulator register address definitions
**                       since they must be determined at runtime based upon the
**                       base address rather than being determined at compile time.
**                   Added the include of rrt.h and added the dev argument to all
**                       FUNCTION ROUTINES.  Many changes were needed in all of
**                       these routines to support the changes, described above, to 
**                       the objects previously exported here.
**                   Added the include of status.h and tc_sts.h so that the init
**                       routine can properly set the device's fault code field.
**  03-22-89  FLB    Changed routine cb_make_mask to only clear the mask when
**                       the list is null.
**                   Added routine cb_clr_bit and its use in cb_make_mask.
**  07/19/88  Sumi   Added hardware status.
**  05/17/88  Sumi   Revised to run in the simulator with dummy registers.
**                       Alarm code added.
*/

#include  <stdio.h>

#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/tc_tm_ss.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/global_opcodes.h"
#include "include/cbits_ops.h"
#include "include/rrt.h"
#include "include/cbits.h"
#include "include/intp.h"
#include "include/cbits_sts.blt.h"
#include "include/tm_alarm.h"
#include "include/tc_dbg_macros.h" 
#include "include/tc_util.h"

#include "include/apdisp.ph" 
#include "include/tc_mm.h"    
#include "include/tc_runtimes.ph"
#include "include/tc_setdbg.ph" 
#include "include/tc_timer_lib.ph"
#include "include/tc_tm_ss.ph"
#include "include/cbits.ph"
 #include "include/tc_pr.h"


#define AP_WORD(src, dst)    (dst) = *src++
#define AP_LWORD(src, dst)   cpw(4, src++, &dst)
#define AP_FLOAT(src, dst)   cpw(4, src++, &dst)
#define AP_DOUBLE(src, dst)   cpw(8, src++, &dst)



/* Function pointers.
 */
typedef VOID (*CBITS_FPTR)(DEV_ENT *);


/*  static FUNCTIONS  */

static VOID cb_set_bit(WORD *wmask, COUNT bit_num);
static VOID cb_clr_bit(WORD *wmask, COUNT bit_num);
static VOID cb_make_mask(CBITS_SHADOW *msk, WORD *set, WORD set_len, WORD *list, WORD list_len);
static BOOL cb_get_bit(CBITS_SHADOW *msk, WORD bit_num);
static VOID cb_set_mask(CBITS_SHADOW *dst);
static VOID cb_set_on_list(CBITS_SHADOW *dst);
static VOID cb_read_bits(CBITS_SHADOW *src, CBITS_SHADOW *dst);
static LWORD cb_read_on_list(CBITS_SHADOW *src, CBITS_SHADOW *dst);
static BOOL convert_list_into_ss_mask(WORD *list, CBITS_SHADOW *mask_ptr);
static VOID move_masked_state(CBITS_SHADOW *from_state, CBITS_SHADOW *to_state, CBITS_SHADOW *mask_ptr);
static WORD cbits_status_val(DEV_ENT *dev);
static VOID cb_status(DEV_ENT *dev);
static VOID cb_set_nl(DEV_ENT *dev);
static VOID cb_set(DEV_ENT *dev);
static VOID cb_close_nl(DEV_ENT *dev); 
static VOID cb_close(DEV_ENT *dev);
static VOID cb_open_nl(DEV_ENT *dev);
static VOID cb_open(DEV_ENT *dev);
static VOID cb_read_nl(DEV_ENT *dev);  
static VOID cb_read(DEV_ENT *dev);
static VOID cb_clear_alarms(DEV_ENT *dev);
static VOID cb_read_alms_nl(DEV_ENT *dev);
static VOID cb_read_alms(DEV_ENT *dev);
static VOID cb_sim_alarms(DEV_ENT *dev);
static VOID cb_diag(DEV_ENT *dev);
static VOID cb_read_sts_reg(DEV_ENT *dev);
static VOID cb_read_alarm_flag(DEV_ENT *dev); 
static VOID cb_alarm_test(DEV_ENT *dev);  
static VOID cb_allot_ss(DEV_ENT *dev); 
static BOOL cb_move_state(CBITS_SHADOW *from_state, CBITS_SHADOW *to_state);
static VOID cb_store_state(DEV_ENT *dev);
static VOID cb_restore_state(DEV_ENT *dev);
static BOOL cbits_global_ops(WORD opcode, DEV_ENT *dev);  
static VOID cbits(WORD *apk, DEV_ENT *dev);
static LWORD *cbits_data(DEV_ENT *dev);

extern BOOL using_sim;

/* The following allows the cbits driver code to determine the address of the alarm
 * register to use without cluttering the routine with the conditional compilation
 * code.  Alarms are read from a shadow register in the simulator, or from the
 * hardware in the tester.
 */
//#if defined( SUN_TCOS )
#define CBITS_Alarm_reg_ptr_SIM(dev)  ( &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->rd_alarms) )
//#else
#define CBITS_Alarm_reg_ptr_SUN_TCOS(dev)  ( &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->alarm_shadow) )
//#endifclt co 

/* The following allows the cbits driver code to determine the address of the readback
 * register to use without cluttering the routine with the conditional compilation
 * code.  Data is read from a shadow register in the simulator, or from the
 * hardware in the tester.
 */
//#if defined( SUN_TCOS )
#define CBITS_Read_reg_ptr_SIM(dev)  ( &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->read) )
//#else
#define CBITS_Read_reg_ptr_SUN_TCOS(dev)  ( &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow) )
//#endif

/***********************************************************************************
 *
 *  Globals
 *
 ***********************************************************************************
 */

/* Global action packet pointer.
 *                      Used only by routines called from cbits routine and is valid
 *                      only during the scope of that call.
 */
static DATA_PTR cbits_ap = {0} ;

/************************************************************************************
 *
 *  Function Dispatch Table
 *
 ************************************************************************************
 */

/* Cbits dispatch table.
 */
static CBITS_FPTR cbits_funcs [] 
= {
    (CBITS_FPTR)NULL    /*  0      */
    ,cb_set             /*  1 (64) */
    ,cb_set_nl          /*  2 (65) */
    ,cb_close           /*  3 (66) */
    ,cb_close_nl        /*  4 (67) */
    ,cb_open            /*  5 (68) */
    ,cb_open_nl         /*  6 (69) */
    ,cb_read            /*  7 (70) */
    ,cb_read_nl         /*  8 (71) */
    ,cb_clear_alarms    /*  9 (72) */
    ,cb_read_alms       /* 10 (73) */
    ,cb_read_alms_nl    /* 11 (74) */
    ,cb_status          /* 12 (75) */
    ,cb_sim_alarms      /* 13 (76) */
    ,cb_diag            /* 14 (77) */
    ,cb_read_sts_reg    /* 15 (78) */
    ,cb_read_alarm_flag /* 16 (79) */
    ,cb_alarm_test      /* 17 (80) */
} ;

/************************************************************************************
 *
 *  Library Routines which support function opcodes.
 *
 ************************************************************************************
 */





/*-h- static VOID cb_set_bit 
**      (
**      WORD *wmask,    pointer to 64-bit mask 
**      COUNT  bit_num  bit number             
**      )
**
**  Sets the appriate bit in the mask to (1).  Bits are numbered from right to left,
**  starting with bit number 1.  Bit numbers greater than 64 are ignored.
**
*/
static VOID cb_set_bit(WORD *wmask, COUNT bit_num)
    {
    COUNT n;

    /* Check that the bit number is valid.
     */
    if (bit_num > MAX_NO_CBITS)
        return;

    /*
    ** If the bit number is greater than 48, the bit is in the first word of
    ** the mask, second word for 33-48, third word for 17-32, fourth for 1-16
    */
    if ((n = bit_num - 48) > 0)
        {
        wmask[0] |= bit[n];
        }
    else if ((n = bit_num - 32) > 0)
        {
        wmask[1] |= bit[n];
        }
    else if ((n = bit_num - 16) > 0)
        {
        wmask[2] |= bit[n];
        }
    else
        {
        wmask[3] |= bit[bit_num];
        }
    }


/*-h- static VOID cb_clr_bit
**      (
**      WORD *wmask,    pointer to 64-bit mask 
**      COUNT  bit_num  bit number            
**      )
**
**  Sets the apropriate bit in the mask to (0).  Bits are numbered from right to left,
**  starting with bit number 1.  Bit numbers greater than 64 are ignored.
**
*/
static VOID cb_clr_bit(WORD *wmask, COUNT bit_num)
    {
    COUNT n;

    /* Check that the bit number is valid.
     */
    if (bit_num > MAX_NO_CBITS)
        return;

    /*
    ** If the bit number is greater than 48, the bit is in the first word of
    ** the mask, second word for 33-48, third word for 17-32, fourth for 1-16
    */
    if ((n = bit_num - 48) > 0)
        {
        wmask[0] &= ~bit[n];
        }
    else if ((n = bit_num - 32) > 0)
        {
        wmask[1] &= ~bit[n];
        }
    else if ((n = bit_num - 16) > 0)
        {
        wmask[2] &= ~bit[n];
        }
    else
        {
        wmask[3] &= ~bit[bit_num];
        }
    }

/*-h- static VOID cb_make_mask 
**      (
**      WORD   *mask,     destination for 64-bit mask       
**      WORD   *set,      pointer to set                    
**      WORD    set_len,  set length in words               
**      WORD   *list,     pointer to list (null if no list) 
**      WORD    list_len  number of elements in list        
**      )
**
**  This routine creates a 64-bit mask by mapping the set onto the list to determine
**  which cbits are to be included in the mask.  The set elements are used to index
**  into the list for the cbit number.  Out of bounds list indices and cbit numbers
**  are ignored.  The mask area is first cleared.
**
*/
static VOID cb_make_mask(CBITS_SHADOW *msk, WORD *set, WORD set_len, WORD *list, WORD list_len)
    {
    COUNT index;
    LWORD m;
    WORD *mask = &(msk->w[0]);

    DEBUG_CODE( if (DEBUG_CBITS_MASKING) )
        DEBUG_CODE( show_mask_info (mask, set, set_len, list, list_len));

    if (!list)
        /*
        ** Optimize for the no list case.  Up to 64 bits of the set is copied into the
        ** mask.  The set and mask pointers are adjusted so that right boundary (lowest
        ** order bits) line up.
        */
        {
        /*
        ** Clear mask.
        */
        for (m = 0; m < CBITS_LEN; m++)
            {
            msk->w[m] = 0;
            }
        mask = &(msk->w[0]);

        /*
        ** Start at the end of the set and mask.
        */
        set  += set_len;
        mask += CBITS_LEN;

        /*
        ** Ensure that the set length is not too large.
        ** Beginning of the set will be ignored if it is too large.
        */
        if (set_len > CBITS_LEN)
            {
            set_len = CBITS_LEN;
            }
        /*
        ** Copy the correct portion of the set into the mask.
        */
        while (set_len--)
            {
            *(--mask) = *(--set);
            }
        }
    else    /* there is a list */
        {
        /*
        ** Start at the beginning of the set (right-most bit).  If the set element is true (1),
        ** then the set element is used to index into the list to determine the cbit number.
        ** If the index becomes greater than the list length, return immediately.
        */
        for (set += set_len-1, index=0;  set_len;  set_len--, set--)
            {
            for (m=1;  m <= 0x8000;  m <<= 1, index++)
                {
                if (index >= list_len)
                    return ;
    
                if (*set & m)
                    {
                    cb_set_bit(mask, list[index]);
                    }
                else
                    {
                    cb_clr_bit(mask, list[index]);
                    }
                }
            }
        }
    }


/*-h- static BOOL cb_get_bit
**      (
**      LWORD  *mask,       64-bit mask
**      FAST WORD bit_num   bit number
**      )
**
**  Return the status of the specified bit in the mask.  Bits are
**  numbered from 1.  Returns YES if the bit is set, NO if not.
**  Ignores bit numbers greater than 64.
**
*/
static BOOL cb_get_bit(CBITS_SHADOW *msk, WORD bit_num)
    {
    WORD   *mask = &(msk->w[0]);
    COUNT   n ;

    /* Renumber bit to start at 0.  Check that it is a valid bit number.
     */
    if (bit_num > 64)
        return (NO) ;

    /*
    ** If the bit number is greater than 48, the bit is in the first word of
    ** the mask, second word for 33-48, third word for 17-32, fourth for 1-16
    */
    if ((n = bit_num - 48) > 0)
        {
        return (mask[0] & bit[n] ? YES : NO);
        }
    else if ((n = bit_num - 32) > 0)
        {
        return (mask[1] & bit[n] ? YES : NO);
        }
    else if ((n = bit_num - 16) > 0)
        {
        return (mask[2] & bit[n] ? YES : NO);
        }
    else
        {
        return (mask[3] & bit[bit_num] ? YES : NO);
        }
    }


/*-h- static VOID cb_set_mask
**      (
**      CBITS_SHADOW *dst destination to set
**      )
**
**  This routine gets a 32-bit or 64-bit value from the action pack
**  and puts it at the destination.  A 32-bit value is right justified
**  into the destination.
**
*/
static VOID cb_set_mask(CBITS_SHADOW *dst)
    {
    LWORD cbit_num;

    if (*cbits_ap.wptr++ == CB_SET)
        {
        cbits_ap.wptr++ ;  /* skip over the set size */
        AP_WORD(cbits_ap.wptr, dst->w[0]);
        AP_WORD(cbits_ap.wptr, dst->w[1]);
        AP_WORD(cbits_ap.wptr, dst->w[2]);
        AP_WORD(cbits_ap.wptr, dst->w[3]);
        }
    else
        {
        /* ap.lptr now points to a number equal to the value of the
         * cbit to be set; need to convert this into a bit position */
        AP_LWORD(cbits_ap.lptr, cbit_num);
        if ((cbit_num < 1) || (cbit_num > 64))
            {
            dst->w[0] = 0;
            dst->w[1] = 0;
            dst->w[2] = 0;
            dst->w[3] = 0;
            }        
        else if (cbit_num > 48)
            {
            dst->w[0] = 1 << (cbit_num - 49);
            dst->w[1] = 0;
            dst->w[2] = 0;
            dst->w[3] = 0;
            }
        else if (cbit_num > 32)
            {
            dst->w[0] = 0;
            dst->w[1] = 1 << (cbit_num - 33);
            dst->w[2] = 0;
            dst->w[3] = 0;
            }
        else if (cbit_num > 16)
            {
            dst->w[0] = 0;
            dst->w[1] = 0;
            dst->w[2] = 1 << (cbit_num - 17);
            dst->w[3] = 0;
            }
        else
            {
            dst->w[0] = 0;
            dst->w[1] = 0;
            dst->w[2] = 0;
            dst->w[3] = 1 << (cbit_num - 1);
            }
        }

    DEBUG_CODE( if (DEBUG_CBITS_MASKING) )
        DEBUG_CODE( show_cbits_shadow ("  cb_set_mask:", dst));
    }


/*-h- static VOID cb_set_on_list
**      (
**      CBITS_SHADOW *dst   destination to set
**      )
**
**  This routine maps a set into the destination area using a list.  The set and
**  the list are found in the action packet.
**
*/
static VOID cb_set_on_list(CBITS_SHADOW *dst)
    {
    WORD *set;
    WORD size;
    WORD *list;    

    /*
    ** Get the set or value from the action packet.
    */
    if (*cbits_ap.wptr++ == CB_SET)
        {
        size = (*cbits_ap.wptr++ + 15)/16; /* 1-4 words */
        set  = cbits_ap.wptr;  /* points to set in apk */
        cbits_ap.wptr += size;
        }
    else
        {
        /* don't use AP_LWORD here since cbits_ap.lptr is not dereferenced */
        set = (WORD *)cbits_ap.lptr++;
        size = 2;
        }

    /*
    ** Get the list from the action packet.
    */
    if (*cbits_ap.wptr++ == CB_C_LIST)
        {
        list = cbits_ap.wptr++;  /* points to list in apk */
        cbits_ap.wptr += *list;  /* move apk ptr past the list */
        }
    else
        {
        AP_LWORD(cbits_ap.lptr, list);
        }

    /*
    ** Map the set into the destination using the list.
    */
    cb_make_mask(dst, set, size, list + 1, *list);

    DEBUG_CODE( if (DEBUG_CBITS_MASKING) )
        DEBUG_CODE( show_cbits_shadow ("  cb_set_on_list (mask):", dst));
    }


/*-h- static VOID cb_read_bits 
**      (
**      CBITS_SHADOW *src,  where to read
**      CBITS_SHADOW *dst   destination for data
**      )
**
**  Reads 64 bits from the source and puts the data into the destination
**  area.  If reading the hardware, inverts the bits.
**
*/
static VOID cb_read_bits(CBITS_SHADOW *src, CBITS_SHADOW *dst)
    {
    dst->w[0] = src->w[0];
    dst->w[1] = src->w[1];
    dst->w[2] = src->w[2];
    dst->w[3] = src->w[3];

    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
    /* Hardware is inverted, simulator is not */
    dst->w[0] = ~dst->w[0];
    dst->w[1] = ~dst->w[1];
    dst->w[2] = ~dst->w[2];
    dst->w[3] = ~dst->w[3];
        }
    /* #endif */

#ifdef DEBUG_ON
    if (DEBUG_CBITS_READ)
        {
        show_cbits_shadow("> cb_read_bits:", dst);
        }
#endif
    }


/*-h- static LWORD cb_read_on_list
**      (
**      CBITS_SHADOW *src,  source register
**      CBITS_SHADOW *dst   destination for data
**      )
**
**  This routine reads the source and maps the bits into the destination area
**  using a list from the action packet.  Flags indicating the destination 
**  type and list type are found in the action packet.  The routine assumes that
**  the global Cbits action packet pointer is pointing to the destination type
**  flag when this routine is called.
**  Returns the destination size in bytes.
**
*/
static LWORD cb_read_on_list(CBITS_SHADOW *src, CBITS_SHADOW *dst)
    {
    WORD  *list;
    WORD   list_len;
    WORD  *set;
    LWORD  size;
    LWORD  n;
    COUNT  index;
    LWORD  mask;
    CBITS_SHADOW status;

    /*
    ** Reset the destination.
    */
    dst->w[0] = 0;
    dst->w[1] = 0;
    dst->w[2] = 0;
    dst->w[3] = 0;

    /*
    ** Get the flag indicating the destination type from the action packet.  If the
    ** destination is a value then use the upper lword, otherwise use all four words.
    ** 'size' is the number of words.
    */
    size = (*cbits_ap.wptr++ == CB_VALUE ? 2 : 4) ;  /* CB_VALUE is #defined as 1 */
    set  = &dst->w[size-1] ;

    /*
    ** Get the list from the action packet.  It may be passed by value or by
    ** reference.
    */
    if (*cbits_ap.wptr++ == CB_C_LIST)
        {                           /* list is passed by value */
        list = cbits_ap.wptr ;
        cbits_ap.wptr += (*list + 1) ;
        }
    else    /* list is passed by reference */
        {
        AP_LWORD(cbits_ap.lptr, list);
        }

    /*
    ** Read the bits.
    */
    cb_read_bits(src, &status);

    /*
    ** The list is used to map the status bits into the set.  The list specifies
    ** the status bit number to be put into the set.  The set is built from the
    ** right-most bit (element 1) in the order specified by the list.  The first
    ** word of the list is its length.
    */
    for (n = size, list_len = *list++, index = 0;  n;  n--, set--)
        {
        for (mask = 1;  (mask <= 0x8000) && (index < list_len);  mask <<= 1, index++)
            {
            if (cb_get_bit(&status, list [index]))
                {
                *set |= (WORD)mask; /* bounded by mask <= 0x8000 */
                }
            }
        }

    return (size * sizeof(WORD));
    }


/*-h- static BOOL convert_list_into_ss_mask
**      (
**      FAST WORD          *list,       list of bits to set in mask
**      FAST CBITS_SHADOW  *mask_ptr    location for shadow mask   
**      )
**
**  This routine clears the mask, then sets the bits indicated by the entries
**  in the list.
**
*/
static BOOL convert_list_into_ss_mask(WORD *list, CBITS_SHADOW *mask_ptr)
    {
    WORD bit_num;
    WORD b;
    COUNT n;
    BOOL result = YES;

    mask_ptr->w[0] = 0;
    mask_ptr->w[1] = 0;
    mask_ptr->w[2] = 0;
    mask_ptr->w[3] = 0;

    DEBUG_CODE( if (DEBUG_CBITS_MASKING) )
        DEBUG_CODE(pr (P_LOG,"> Cbits: converting list to ss mask...\n"));

    for (b = *list++; b > 0; b--)
        {
        bit_num = *list++ ;
        DEBUG_CODE( if (debug_cbits) )
            DEBUG_CODE(pr (P_LOG,"      : setting bit %d in mask.\n", bit_num));

        /*
        ** First, check if bit_num is in proper range, then:
        ** If the bit number is greater than 48, the bit is in the first word of
        ** the mask, second word for 33-48, third word for 17-32, fourth for 1-16
        */
        if ((bit_num < 1) || (bit_num > MAX_NO_CBITS))
            {
            gen_fault(CBITS_BAD_BIT_IN_LIST, NO) ;
            result = NO ;
            }
        else if ((n = bit_num - 48) > 0)
            {
            mask_ptr->w[0] |= bit[n];
            }
        else if ((n = bit_num - 32) > 0)
            {
            mask_ptr->w[1] |= bit[n];
            }
        else if ((n = bit_num - 16) > 0)
            {
            mask_ptr->w[2] |= bit[n];
            }
        else
            {
            mask_ptr->w[3] |= bit[bit_num];
            }
        }

#ifdef DEBUG_ON
    if (DEBUG_CBITS_MASKING)
        {
        show_cbits_shadow ("       : resulting mask is ", mask_ptr);
        pr (P_LOG,"    ...: conversion returning result '%s'.\n", ( result ? "OK" : "BAD" ));
        }
#endif

    return (result);
    }


/*-h- static VOID move_masked_state
**      (
**      FAST CBITS_SHADOW   *from_state,    state to mask and move
**      FAST CBITS_SHADOW   *to_state,      state to move bits into
**      FAST CBITS_SHADOW   *mask_ptr       mask indicating which bits to move
**      )
**
**  This routine clears the bits to be moved from the state being moved into,
**  then sets the indicated bits from one state to the other.
**
*/
static VOID move_masked_state(CBITS_SHADOW *from_state, CBITS_SHADOW *to_state,
                               CBITS_SHADOW *mask_ptr)
    {
    WORD i;

#ifdef DEBUG_ON
    if (DEBUG_CBITS_STATES)
        {
        pr (P_LOG,"> CBITS move_masked_state:\n");
        show_cbits_shadow("                         : to    ", to_state);
        show_cbits_shadow("                         : from  ", from_state);
        show_cbits_shadow("                         : mask  ", mask_ptr);
        }
#endif

    for (i = 0; i <= 3; i++)
        {
        to_state->w[i] &= ~(mask_ptr->w[i]);
        to_state->w[i] |= (from_state->w[i]) & (mask_ptr->w[i]);
        }

#ifdef DEBUG_ON
    if (DEBUG_CBITS_STATES)
        {
        show_cbits_shadow("                         : result", to_state);
        }
#endif
    }


/*-h- static WORD cbits_status_val
**      (
**      DEV_ENT *dev    The CBITS device status is being requested from
**      )
**
**  This function reads the cbits status register and returns its value.
**  This is done differently in hardware than in the simulator.
**
*/
static WORD cbits_status_val(DEV_ENT *dev)
    {
    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
        CBITS_REG_STRUCT *cbits_regs = (CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr) ;

        /* Clock the status into the status register */
        cbits_regs->wr_status = 0;

        /* Return the value in the status register to the caller */
        return (cbits_regs->rd_status) ;
        }
    /* #else */
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space) ;

    return (cbits_data->status_reg);
    /* #endif */
    }


/*
**
**  Function Opcode Routines
**
*/


/*-h- static VOID cb_status
**      (
**      DEV_ENT *dev    The CBITS device status is being requested from
**      )
**
**  CBITS_STATUS opcode.
**  This function reads the cbits and the cbits alarms and puts the
**  current status into the device's status buffer.
**
*/
static VOID cb_status(DEV_ENT *dev)
    {
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    STATUS_BUF *status_buf_ptr = &(cbits_data->status_buffer);

    CBITS_SHADOW status;
    CBITS_SHADOW alarms;

    BYTE *cbit;
    COUNT n;

    /*
    ** Read the current cbits status and its hardware alarms.
    */
    if( using_sim)
        {
    cb_read_bits(CBITS_Read_reg_ptr_SIM(dev), &status);
    cb_read_bits(CBITS_Alarm_reg_ptr_SIM(dev), &alarms);
        }
    else
        {
    cb_read_bits(CBITS_Read_reg_ptr_SUN_TCOS(dev), &status);
    cb_read_bits(CBITS_Alarm_reg_ptr_SUN_TCOS(dev), &alarms);
        }

    /*
    ** For each cbit, check if alarming.  If not, check if open or closed.
    */
    for (n = 1, cbit = &(status_buf_ptr->cbit[0]) ; n <= MAX_NO_CBITS ; n++)
        {
        if (cb_get_bit(&alarms, n))
            *cbit++ = CBITS_ALM;
        else
            *cbit++ = cb_get_bit(&status, n);
        }

    status_buf_ptr->size = MAX_NO_CBITS;
    cbits_data->buffer_pointer = (CAST_OK LWORD *)status_buf_ptr;

#ifdef DEBUG_ON
    if (DEBUG_CBITS_STATUS)
        {
        pr (P_LOG,"Status: \n");
        for (n = 1, cbit = &(status_buf_ptr->cbit[0]) ; n <= MAX_NO_CBITS ; n++)
            {
            pr (P_LOG,"%d ", *cbit++);
            if (!(n % 16))
                pr (P_LOG,"\n");
            }
        }
#endif
    }




/*-h- static VOID cb_set_nl
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_SET_NL Opcode.
**  This function sets the cbits to the value specified in the action
**  packet.  The value may be a 32 or 64-bit value.
**
*/
static VOID cb_set_nl(DEV_ENT *dev)
    {
    CBITS_SHADOW *cbits_shadow = &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow);
    CBITS_SHADOW *cbits_set    = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);

    /*
    ** Setup shadow register per value in action packet
    */
    cb_set_mask (cbits_shadow);

    /* #if defined( SUN_TCOS ) */
    /*
    ** Set cbits hardware
    */
    if( !using_sim )
        {
    cbits_set->w[0] = cbits_shadow->w[0];
    cbits_set->w[1] = cbits_shadow->w[1];
    cbits_set->w[2] = cbits_shadow->w[2];
    cbits_set->w[3] = cbits_shadow->w[3];
        }
    /* #endif */

#ifdef DEBUG_ON
    if (debug_cbits)
        {
        show_cbits_shadow("> cb_set_nl (now):", cbits_shadow);
        }
#endif
    }


/*-h- static VOID cb_set
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
** 
**  CBITS_SET Opcode.
**  This function sets the cbits to a set determined by using a list to map
**  a set.  The list and the set are found in the action packet.
**
*/
static VOID cb_set(DEV_ENT *dev)
    {
    CBITS_SHADOW *cbits_shadow = &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow);
    CBITS_SHADOW *cbits_set    = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);

    /*
    ** Setup shadow register per action packet
    */
    cb_set_on_list(cbits_shadow);

    /* #if defined( SUN_TCOS ) */
    /*
    ** Set cbits hardware
    */
    if( !using_sim )
        {
    cbits_set->w[0] = cbits_shadow->w[0];
    cbits_set->w[1] = cbits_shadow->w[1];
    cbits_set->w[2] = cbits_shadow->w[2];
    cbits_set->w[3] = cbits_shadow->w[3];
        }
    /* #endif */
    
    DEBUG_CODE( if (debug_cbits) )
        DEBUG_CODE( show_cbits_shadow ("> cb_set (now):", cbits_shadow));
    }


/*-h- static VOID cb_close_nl
**      (
**      DEV_ENT *dev   device to be used for execution
**      )
**
**  CBITS_CLOSE_NL Opcode.
**  This function closes the cbits specified by a 32 or 64-bit value in
**  the action packet.  All other cbits are unchanged.
**
*/
static VOID cb_close_nl(DEV_ENT *dev) 
    {
    CBITS_SHADOW *cbits_shadow = &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow);
    CBITS_SHADOW *cbits_set    = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);
    CBITS_SHADOW mask;

    /*
    ** Get the mask from the action packet and OR into the shadow registers.
    */
    cb_set_mask(&mask);

    cbits_shadow->w[0] |= mask.w[0];
    cbits_shadow->w[1] |= mask.w[1];
    cbits_shadow->w[2] |= mask.w[2];
    cbits_shadow->w[3] |= mask.w[3];

    /* #if defined( SUN_TCOS ) */

    /*
    ** Set cbits hardware
    */
    if( !using_sim )
        {
    cbits_set->w[0] = cbits_shadow->w[0];
    cbits_set->w[1] = cbits_shadow->w[1];
    cbits_set->w[2] = cbits_shadow->w[2];
    cbits_set->w[3] = cbits_shadow->w[3];
        }

    /* #endif */
  
    DEBUG_CODE( if (debug_cbits))
        DEBUG_CODE( show_cbits_shadow ("> cb_close_nl (now):", cbits_shadow));
    }


/*-h- static VOID cb_close
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_CLOSE Opcode.
**  This function closes the cbits specified by using the list to map the
**  set.  The list and the set are found in the action packet.
**  All other cbits are unchanged.
**
*/
static VOID cb_close(DEV_ENT *dev)
    {
    CBITS_SHADOW *cbits_shadow = &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow);
    CBITS_SHADOW *cbits_set    = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);
    CBITS_SHADOW  mask;

    /*
    ** Initialize (clear) the mask to zero.
    */
    mask.w[0] = 0;
    mask.w[1] = 0;
    mask.w[2] = 0;
    mask.w[3] = 0;
    
    /*
    ** Determine the mask and OR into the shadow register.
    */
    cb_set_on_list(&mask);

    cbits_shadow->w[0] |= mask.w[0];
    cbits_shadow->w[1] |= mask.w[1];
    cbits_shadow->w[2] |= mask.w[2];
    cbits_shadow->w[3] |= mask.w[3];

    /* #if defined( SUN_TCOS ) */

    /*
    ** Set cbits hardware
    */
    if( !using_sim )
        {
    cbits_set->w[0] = cbits_shadow->w[0];
    cbits_set->w[1] = cbits_shadow->w[1];
    cbits_set->w[2] = cbits_shadow->w[2];
    cbits_set->w[3] = cbits_shadow->w[3];
        }

    /* #endif */

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE( show_cbits_shadow ("> cb_close (now):", cbits_shadow));
    }


/*-h- static VOID cb_open_nl
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_OPEN_NL Opcode.
**  This function opens the cbits specified by a 32 or 64-bit value in the
**  action packet.  All other cbits are unchanged.
**
*/
static VOID cb_open_nl(DEV_ENT *dev)
    {
    CBITS_SHADOW *cbits_shadow = &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow);
    CBITS_SHADOW *cbits_set    = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);
    CBITS_SHADOW  mask;

    /*
    ** Get the value from the action packet and clear the bits in the shadow register.
    */
    cb_set_mask(&mask);

    cbits_shadow->w[0] &= ~mask.w[0];
    cbits_shadow->w[1] &= ~mask.w[1];
    cbits_shadow->w[2] &= ~mask.w[2];
    cbits_shadow->w[3] &= ~mask.w[3];

    /* #if defined( SUN_TCOS ) */

    /*
    ** Set cbits hardware
    */
    if( !using_sim )
        {
    cbits_set->w[0] = cbits_shadow->w[0];
    cbits_set->w[1] = cbits_shadow->w[1];
    cbits_set->w[2] = cbits_shadow->w[2];
    cbits_set->w[3] = cbits_shadow->w[3];
        }

    /* #endif */

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE( show_cbits_shadow ("> cb_open_nl (now):", cbits_shadow));
    }


/*-h- static VOID cb_open
**      (
**      DEV_ENT *dev   device to be used for execution
**      )
**
**  CBITS_OPEN Opcode.
**  This function open the cbits specified by using the list to map the list.
**  The list and the set are found in the action packet.  All other cbits are
**  unchanged.
**
*/
static VOID cb_open(DEV_ENT *dev)
    {
    CBITS_SHADOW *cbits_shadow = &(((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->shadow);
    CBITS_SHADOW *cbits_set    = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);
    CBITS_SHADOW  mask;
    
    /*
    ** Initialize (clear) the mask to zero.
    */
    mask.w[0] = 0;
    mask.w[1] = 0;
    mask.w[2] = 0;
    mask.w[3] = 0;
    
    /*
    ** Determine the mapped set and clear those cbits.
    */
    cb_set_on_list(&mask);

    cbits_shadow->w[0] &= ~mask.w[0];
    cbits_shadow->w[1] &= ~mask.w[1];
    cbits_shadow->w[2] &= ~mask.w[2];
    cbits_shadow->w[3] &= ~mask.w[3];

    /* #if defined( SUN_TCOS ) */

    /*
    ** Set cbits hardware
    */
    if( !using_sim )
        {
    cbits_set->w[0] = cbits_shadow->w[0];
    cbits_set->w[1] = cbits_shadow->w[1];
    cbits_set->w[2] = cbits_shadow->w[2];
    cbits_set->w[3] = cbits_shadow->w[3];
        }

    /* #endif */

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE(show_cbits_shadow ("> cb_open (now):", cbits_shadow));
    }


/*-h- static VOID cb_read_nl
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_READ_NL Opcode.
**  This functions reads the cbits into a 32 or 64-bit buffer.
**
*/
static VOID cb_read_nl(DEV_ENT *dev)  
    {
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    CBITS_SHADOW     *cbits_rd   = (using_sim ? CBITS_Read_reg_ptr_SIM(dev) :  CBITS_Read_reg_ptr_SUN_TCOS(dev));
    DATA_BUF         *data_buf   = &(cbits_data->data_buffer);

    /*
    ** Read cbits.
    */
    cb_read_bits(cbits_rd, &(data_buf->data));

    /*
    ** If only reading a value (32 bits), move lower 32-bits into the
    ** upper 32-bits.
    */
    if (*cbits_ap.wptr++ == CB_VALUE)
        {
        data_buf->data.w[0] = data_buf->data.w[2];
        data_buf->data.w[1] = data_buf->data.w[3];
        data_buf->size = sizeof(LWORD);
        }
    else
        {
        data_buf->size = 2 * sizeof(LWORD);
        }

    /*
    ** Set the buffer pointer to point to the correct buffer
    */
    cbits_data->buffer_pointer = (CAST_OK LWORD *)(data_buf);
    }


/*-h- static VOID cb_read 
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_READ Opcode.
**  This function reads the cbits and maps them into a 32 or 64-bit buffer 
**  using a list.  The list is found in the action packet.
**
*/
static VOID cb_read(DEV_ENT *dev)
    {
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    CBITS_SHADOW     *cbits_rd   = (using_sim ? CBITS_Read_reg_ptr_SIM(dev) :  CBITS_Read_reg_ptr_SUN_TCOS(dev));
    DATA_BUF         *data_buf   = &(cbits_data->data_buffer);

    /*
    ** Read cbits.
    */
    data_buf->size = cb_read_on_list(cbits_rd, &(data_buf->data));

    /*
    ** Set the buffer pointer to point to the correct buffer
    */
    cbits_data->buffer_pointer = (CAST_OK LWORD *)(data_buf);
    }


/*-h- static VOID cb_clear_alarms 
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_CLR_ALMS Opcode.
**  This function clears cbits hardware alarms.
**
*/
static VOID cb_clear_alarms(DEV_ENT *dev)
    {
    static WORD zero = 0;

    //#if defined( SUN_TCOS )
    if( !using_sim )
        {
    CBITS_REG_STRUCT *cbits_regs = (CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr);

    cbits_regs->clr_alarms  = zero;
    tc_wait(1);
        }
    //#else
    else
        {
    CBITS_DATA_SPACE *data_ptr = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);

    data_ptr->alarm_shadow.w[0] = CBITS_HI;
    data_ptr->alarm_shadow.w[1] = CBITS_HI;
    data_ptr->alarm_shadow.w[2] = CBITS_HI;
    data_ptr->alarm_shadow.w[3] = CBITS_HI;

    data_ptr->status_reg &= ~CBITS_ALARM_FLAG_MASK;
        }
    //#endif
    }


/*-h- static VOID cb_read_alms_nl 
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_READ_ALMS_NL Opcode.
**  This function reads cbits alarms into a 32 or 64-bit buffer.
**
*/
static VOID cb_read_alms_nl(DEV_ENT *dev)
    {
    CBITS_SHADOW     *cbits_rd_alms = (using_sim ? CBITS_Alarm_reg_ptr_SIM(dev) : CBITS_Alarm_reg_ptr_SUN_TCOS(dev));
    CBITS_DATA_SPACE *cbits_data    = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    DATA_BUF         *data_buf      = &(cbits_data->data_buffer);

    /*
    ** Read alarms.
    */
    cb_read_bits(cbits_rd_alms, &(data_buf->data));

    /*
    ** If only reading a value (32 bits), move lower 32-bits into the
    ** upper 32-bits.
    */
    if (*cbits_ap.wptr++ == CB_VALUE)
        {
        data_buf->data.w[0] = data_buf->data.w[2];
        data_buf->data.w[1] = data_buf->data.w[3];
        data_buf->size = sizeof(LWORD);
        }
    else
        {
        data_buf->size = 2 * sizeof(LWORD);
        }

    /*
    ** Set the buffer pointer to point to the correct buffer
    */
    cbits_data->buffer_pointer = (CAST_OK LWORD *)(data_buf);
    }


 
/*-h- static VOID cb_read_alms 
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_READ_ALMS Opcode.
**  This functions reads cbits alarms and maps them into a 32 or 64-bit set
**  using a list.  The list is found in the action packet.
**
*/
static VOID cb_read_alms(DEV_ENT *dev)
    {
    CBITS_SHADOW     *cbits_rd_alms;
    CBITS_DATA_SPACE *cbits_data    = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    DATA_BUF         *data_buf      = &(cbits_data->data_buffer);

    if( using_sim )
        cbits_rd_alms = CBITS_Alarm_reg_ptr_SIM(dev);
    else
        cbits_rd_alms = CBITS_Alarm_reg_ptr_SUN_TCOS(dev);
    /*
    ** Read cbits alarms.
    */
    data_buf->size = cb_read_on_list (cbits_rd_alms, &(data_buf->data));

    /*
    ** Set the buffer pointer to point to the correct buffer
    */
    cbits_data->buffer_pointer = (CAST_OK LWORD *)(data_buf);
    }


/*-h- static VOID cb_sim_alarms 
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  CBITS_SIM_ALARM Opcode.
**  Simulates alarms.
**  
**  In the hardware, the bit pattern found in the action packet is consumed
**  
**  In the simulator version the dummy shadow register for alarms is set
**  to the bit pattern found in the action packet. 
**
*/
static VOID cb_sim_alarms(DEV_ENT *dev)
    {
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    CBITS_SHADOW     *bits;
    CBITS_SHADOW     *cbits_alarms;

    if( using_sim )
        cbits_alarms = CBITS_Alarm_reg_ptr_SIM(dev);
    else
        cbits_alarms = CBITS_Alarm_reg_ptr_SUN_TCOS(dev);
    bits = (CAST_OK CBITS_SHADOW *)cbits_ap.wptr;
    cbits_ap.wptr += CBITS_LEN;

    //#if ! defined( SUN_TCOS )
    if( !using_sim )
        return;
    cbits_alarms->w[0] = bits->w[0];
    cbits_alarms->w[1] = bits->w[1];
    cbits_alarms->w[2] = bits->w[2];
    cbits_alarms->w[3] = bits->w[3];

    if ((bits->w[0] | bits->w[1] | bits->w[2] | bits->w[3]) != 0)
        {
        cbits_data->status_reg |= CBITS_ALARM_FLAG_MASK;
        }
    else
        {
        cbits_data->status_reg &= ~CBITS_ALARM_FLAG_MASK;
        }
    //#endif
    }


/*-h- static VOID cb_diag
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  Cbits diagnostic.
**
*/
static VOID cb_diag(DEV_ENT *dev)
    {
    *dev = *dev;    /* dev set equal to itself because C++ compiler */
    /* warning: dev not used                        */
    }


/*-h- static VOID cb_read_sts_reg
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  Returns the value found in the status register.
**
*/
static VOID cb_read_sts_reg(DEV_ENT *dev)
    {
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    DATA_BUF         *data_buf   = &(cbits_data->data_buffer);

    /*
    ** Set the buffer pointer to point to the correct buffer
    */
    cbits_data->buffer_pointer = (CAST_OK LWORD *)(data_buf);

    /*
    ** Set the size of the data being returned.
    */
    data_buf->size = sizeof(WORD);

    /*
    ** Put the value in the status register into the data buffer.
    */
    data_buf->data.w[0] = cbits_status_val(dev);
    }


/*-h- static VOID cb_read_alarm_flag
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  Returns the value of the alarm flag found in the status register.
**
*/
static VOID cb_read_alarm_flag(DEV_ENT *dev) 
    {
    CBITS_REG_STRUCT *cbits_regs = (CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr);
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    DATA_BUF         *data_buf   = &(cbits_data->data_buffer);

    /*
    ** Set the buffer pointer to point to the correct buffer
    */
    cbits_data->buffer_pointer = (CAST_OK LWORD *)(data_buf);

    /*
    ** Set the size of the data being returned.
    */
    data_buf->size = sizeof(WORD);

    /*
    ** Put the masked value of the status register into the data buffer.
    */
    data_buf->data.w[0] = (cbits_status_val(dev) & CBITS_ALARM_FLAG_MASK) ? TRUE : FALSE;
    }


/*-h- static VOID cb_alarm_test
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  Strobes the CBITS alarm test to cause an alarm on all bits which are set.
**  This is done to create an alarm condition to test the alarm circuitry.
**
*/
static VOID cb_alarm_test(DEV_ENT *dev)  
    {
    //#if defined( SUN_TCOS )
    if( !using_sim )
        {
    CBITS_REG_STRUCT *cbits_regs = (CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr);

    cbits_regs->alm_tst_strb = 1;
    tc_wait(1);
    cbits_regs->alm_tst_strb = 0;
        return;
        }
    //#else
    CBITS_SHADOW     *cbits_alarms;
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    if( using_sim )
        cbits_alarms = CBITS_Alarm_reg_ptr_SIM(dev);
    else
        cbits_alarms = CBITS_Alarm_reg_ptr_SUN_TCOS(dev);

    cbits_alarms->w[0] |= cbits_data->shadow.w[0];
    cbits_alarms->w[1] |= cbits_data->shadow.w[1];
    cbits_alarms->w[2] |= cbits_data->shadow.w[2];
    cbits_alarms->w[3] |= cbits_data->shadow.w[3];

    if ((cbits_alarms->w[0] | cbits_alarms->w[1] | cbits_alarms->w[2] | cbits_alarms->w[3]) != 0)
        {
        cbits_data->status_reg |= CBITS_ALARM_FLAG_MASK;
        }
    else
        {
        cbits_data->status_reg &= ~CBITS_ALARM_FLAG_MASK;
        }
    //#endif
    }


/*
**
**  Global Opcode Functions
**
*/


/*-h- static VOID cb_allot_ss
**      (
**      DEV_ENT *dev    The CBITS device status is being requested from
**      )
**
**  TM_STORE_STATE opcode.
**  This function stores the set of cbits into the indicated state.
**  The action packet format is a follows:
**                                          opcode
**                                cbits_ap->state_count ;number of states to allot
**
*/
static VOID cb_allot_ss(DEV_ENT *dev) 
    {
    WORD             state_count;
    CBITS_SHADOW     init_state;
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    TC_TM_SS_T       *ss_table;

    state_count = *cbits_ap.wptr++;

    if (state_count > CBITS_MAX_STATES)
        {
        dev->flt_code = CBITS_BAD_USE_STATES;
        }
    else
        {
        if (cbits_data->ss_table != NULL)
            {
            tcfree(cbits_data->ss_table);
            cbits_data->ss_table = NULL;
            }

        ss_table = NULL;
        if (state_count > 0)
            {
            ss_table = allot_tc_tm_ss_tbl(sizeof(CBITS_SHADOW), state_count);
            }

        DEBUG_CODE(if (debug_cbits))
            DEBUG_CODE(pr (P_LOG,"> cbits: allotted %d states at 0x%08lx\n", state_count, (LWORD)ss_table));

        if (state_count > 0)
            {
            if (ss_table == NULL)
                {                               /* error occurred allocating table */
                dev->flt_code = CBITS_OUT_OF_MEMORY;
                }
            else
                {
                cbits_data->ss_table = ss_table;
                init_state.w[0] = 0;
                init_state.w[1] = 0;
                init_state.w[2] = 0;
                init_state.w[3] = 0;
                init_tc_tm_ss_table(ss_table, &(init_state.w[0]));
                }
            }
        }

    if (dev->flt_code != STS_OK)
        {
        gen_fault(dev->flt_code, NO);
        }

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE(pr (P_LOG,"> cb_allot_ss returning with code 0x%08lx\n", dev->flt_code));
    }


/*-h- static BOOL cb_move_state
**      (
**      CBITS_SHADOW   *from_state, shadow state should be moved from
**      CBITS_SHADOW   *to_state    shadow state should be moved to
**      )
**
**  TM_STORE_STATE and TM_RESTORE_STATE opcodes use the same action packet format.
**  This function determines how to mask the state then moves the masked state into
**  the appropriate state structure.  The caller is responsible for everything else.
**  It returns YES if all went ok, and NO if there was an error.  Routine gen_fault
**  is used to report the error and return it via intp_err.
**  The action packet format is a follows:
**                opcode
**                state_num      ; state being addressed
**      cbits_ap->type_indicator ; type of data which follows to use to create mask
**      
**          type = ALL_BITS ->           ; no data follows
**          type = CB_SET   ->  set_size ; number of bits in the set
**                              msb..lsb ; words of set value data
**          type = CB_C_LIST -> list_size; number of words in list following
**                              list[]   ; list of cbits to store
**          type = CB_V_LIST -> list_addr; address of list to use
**
*/
static BOOL cb_move_state(CBITS_SHADOW *from_state, CBITS_SHADOW *to_state)
    {
    CBITS_SHADOW mask;
    BOOL         result = YES;
    WORD        *list;
    WORD         data_type;
    COUNT        set_size;
    COUNT        w;

    data_type = *cbits_ap.wptr++;

    if ((from_state == NULL) || (to_state == NULL))
        {                               /* error occurred getting state */
        result = NO;
        }
    else
        {
        switch (data_type)  /* determine how state should be masked */
            {
            case CB_ALL_BITS:  /* use all bits, no data follows */
                mask.w[0] = 0xFFFF;
                mask.w[1] = 0xFFFF;
                mask.w[2] = 0xFFFF;
                mask.w[3] = 0xFFFF;
                break;

            case CB_SET:
                set_size = *cbits_ap.wptr++;
                /* convert set size into words */
                set_size = (set_size + (8 * sizeof(WORD)) -1) / (8 * sizeof(WORD));
                                                
                for (w = 0; w <= (3 - set_size); w++)  /* clear bits not in the set */
                    {
                    mask.w[w] = 0;
                    }
                for ( ;w < 4; w++)   /* move bits in the set into the mask */
                    {                   
                    mask.w[w] = *cbits_ap.wptr++;
                    }
                break;

            case CB_V_LIST:
                AP_LWORD(cbits_ap.lptr, list);
                result = convert_list_into_ss_mask(list, &mask);
                break;

            case CB_C_LIST:
                list = cbits_ap.wptr++;
                cbits_ap.wptr += (*list + 1);
                result = convert_list_into_ss_mask(list, &mask);
                break;

            default:
                mask.w[0] = 0;
                mask.w[1] = 0;
                mask.w[2] = 0;
                mask.w[3] = 0;
                gen_fault(CBITS_BAD_DATA_FLAG, NO);
                result = NO;
                break;
            }
        }

    if (result)
        {
        move_masked_state(from_state, to_state, &mask);
        }

    return (result);
    }


/*-h- static VOID cb_store_state
**      (
**      DEV_ENT *dev    The CBITS device status is being requested from
**      )
**
**  TM_STORE_STATE opcode.
**  This function stores the set of cbits into the indicated state.
**  The action packet format is a follows:
**  
**                  opcode
**        cbits_ap->state_num       ; state to restore from
**                  type_indicator  ; type of data to map bits
**                                  ; data map follows depending upon above indicator
**
*/
static VOID cb_store_state(DEV_ENT *dev)
    {
    WORD              state_num;
    CBITS_SHADOW     *state;
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    CBITS_REG_STRUCT *cbits_regs = (CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr);

    state_num = *cbits_ap.wptr++;
    state = (CAST_OK CBITS_SHADOW *)tc_tm_state(cbits_data->ss_table, state_num, TM_CBITS);

    /* Be sure not to store a state with alarms */
    if ((cbits_status_val(dev) & CBITS_ALARM_FLAG_MASK) != 0)
        {
        dev->flt_code = CBITS_ALARMED_STATE;
        gen_fault(CBITS_ALARMED_STATE, NO);
        }
    else if (!cb_move_state(&(cbits_data->shadow), state))
        {
        dev->flt_code = tc_glb_err;
        }
    }


/*-h- static VOID cb_restore_state
**      (
**      DEV_ENT *dev    The CBITS device status is being requested from
**      )
**
**  TM_RESTORE_STATE opcode.
**  This function restores the set of cbits from the indicated state.
**  The action packet format is a follows:
**  
**                  opcode
**        cbits_ap->state_num       ; state to restore from
**                  type_indicator  ; type of data to map bits
**                                  ; data map follows depending upon above indicator
**
*/
static VOID cb_restore_state(DEV_ENT *dev)
    {
    WORD              state_num;
    CBITS_SHADOW     *state;
    CBITS_DATA_SPACE *cbits_data = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
    CBITS_SHADOW      *cbits_set = &(((CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr))->set);

    state_num = *cbits_ap.wptr++;
    state = (CAST_OK CBITS_SHADOW *)tc_tm_state(cbits_data->ss_table, state_num, TM_CBITS);

    if (!cb_move_state (state, &(cbits_data->shadow)))
        {
        dev->flt_code = tc_glb_err;
        }
    else
        {
        //#if defined( SUN_TCOS )
        if( using_sim )
            return;
        /* update hardware if this is the tester */
        cbits_set->w[0] = cbits_data->shadow.w[0];
        cbits_set->w[1] = cbits_data->shadow.w[1];
        cbits_set->w[2] = cbits_data->shadow.w[2];
        cbits_set->w[3] = cbits_data->shadow.w[3];
        //#endif
        }
    }


/*
**
**  Global Opcode Dispatcher
**
*/


/*-h- static BOOL cbits_global_ops
 *      (
 *      WORD        opcode, opcode to be executed
 *      DEV_ENT    *dev     device to be used for execution
 *      )
 */
static BOOL cbits_global_ops(WORD opcode, DEV_ENT *dev)  
    {
    WORD cky;
    BOOL result = YES;

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE(pr (P_LOG,"> CBITS:  global opcode = %d\n", opcode));

    switch (opcode)
        {
        case TM_SET_ACTIVE_HEAD:
            ((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->cur_head
                = (HEAD_ID_TYPE)(*cbits_ap.wptr++);
            break;

        case TM_ASSIGN_HEAD:
            ((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->assigned_heads 
                = (HEAD_SET_TYPE)(*cbits_ap.wptr++);
            break;

        case TM_EXEC_COOKIE:
            cky = *cbits_ap.wptr++;
            
            switch (cky)
                {
                case CK_REINITIALIZE:
                    cbits_init(dev);
                    break;

                default:
                    DEBUG_CODE(if (debug_cbits))
                        DEBUG_CODE(pr (P_LOG,"> CBITS: cookie = %d not supported.\n", cky));
                    break;
                }
            break;

        case TM_ALLOT_SS:
            cb_allot_ss(dev);
            break;

        case TM_SET_DEBUG_FLAG:
            debug_cbits = *cbits_ap.wptr++;
            print_debug_switch("debug_cbits", debug_cbits);
            break;

        case TM_STORE_STATE:
            cb_store_state(dev);
            break;
        
        case TM_RESTORE_STATE:
            cb_restore_state(dev);
            break;
        
        default:
            DEBUG_CODE(if (debug_cbits))
                DEBUG_CODE(pr (P_LOG,"> CBITS: global opcode = %d not supported.\n", opcode));
            result = NO; /* don't know if all data has been removed from apk */
            break;
        }

    return (result);
    }


/*
**
**  Driver Entry Points
**
*/


/*-h- VOID cbits_init
**      (
**      DEV_ENT     *dev    device to be used for execution
**      )                   
**
**  Initialization routine called from the TC at powerup.
**  The board is reset and the alarms cleared.
**
*/
VOID cbits_init(DEV_ENT *dev)
    {
    static WORD zero = 0;

    CBITS_DATA_SPACE *data_ptr;
    CBITS_REG_STRUCT *cbits_regs = (CAST_OK CBITS_REG_STRUCT *)(dev->base.bptr);
    BOOL             new_ds;

    COUNT i;

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE(pr (P_LOG,"> CBITS:  Initialization\n"));

    //#if defined( SUN_TCOS )
    /*
    ** Reset the board and clear alarms.
    */
    if( !using_sim )
        {
    cbits_regs->reset = zero;
    cbits_regs->wr_status = zero;

    tc_wait(10);

    cbits_regs->clr_alarms = zero;

    tc_wait(1);
        }
    //#endif

    /*
    ** Allocate the device's data space
    */
    if (!dev->data_space) /* if not already allocated */
        {
        dev->data_space = (BYTE *)tcalloc (sizeof(CBITS_DATA_SPACE), 1);
        new_ds = YES;
        }
    else
        {
        new_ds = NO;
        }

    if (!dev->data_space)
        {
        dev->flt_code = TC_OUT_OF_MEMORY;
        }
    else
        {
        data_ptr = (CAST_OK CBITS_DATA_SPACE *)(dev->data_space);
        /*
        ** Reset the shadow registers.
        */                                     
        data_ptr->shadow.w[0] = CBITS_HI;
        data_ptr->shadow.w[1] = CBITS_HI;
        data_ptr->shadow.w[2] = CBITS_HI;
        data_ptr->shadow.w[3] = CBITS_HI;
        //#if ! defined( SUN_TCOS )
        if( using_sim )
            {
        data_ptr->alarm_shadow.w[0] = CBITS_HI;
        data_ptr->alarm_shadow.w[1] = CBITS_HI;
        data_ptr->alarm_shadow.w[2] = CBITS_HI;
        data_ptr->alarm_shadow.w[3] = CBITS_HI;
            }
        //#endif

        /*
        ** Initialize the communications buffers
        */
        data_ptr->data_buffer.size = CBITS_LEN * sizeof(WORD);
        data_ptr->data_buffer.data.w[0] = CBITS_HI;
        data_ptr->data_buffer.data.w[1] = CBITS_HI;
        data_ptr->data_buffer.data.w[2] = CBITS_HI;
        data_ptr->data_buffer.data.w[3] = CBITS_HI;

        data_ptr->status_buffer.size = MAX_NO_CBITS;

        for (i=MAX_NO_CBITS; i; i--)
            {
            data_ptr->status_buffer.cbit[i] = CBITS_HI;
            }

        data_ptr->buffer_pointer = NULL;

        /*
        ** Initialize the pointer to the stored state table
        */
        if (!new_ds)
            {
            /*
            ** if the data space already existed,
            ** the stored state table must be freed
            ** before the pointer is NULLed.
            */
            tcfree(data_ptr->ss_table);
            }
        
        data_ptr->ss_table = NULL;

        /*
        ** Initialize the remainder of the device entry
        */
        dev->ckdisp    = tctm_ckdisp;
        dev->apdisp    = cbits;
        dev->get_data  = cbits_data;
        /* dev->rd_alarms =    NOT USED */
        dev->flt_code = STS_OK;
        }
    }


/*-h- static VOID cbits
**      (
**      DATA_PTR  ap,   pointer to action packet to be dispatched 
**      DEV_ENT  *dev   device to be used for execution 
**      )
**
**  Cbits-64 function dispatcher.  Receives all action packets.
**
*/
static VOID cbits(WORD *apk, DEV_ENT *dev)
    {
    WORD ap_len;
    WORD op;

    cbits_ap.wptr = apk;
    ap_len = *cbits_ap.wptr++;

    DEBUG_CODE(if (debug_cbits))
        DEBUG_CODE(show_ap(apk, "CBITS"));

    dev->flt_code = STS_OK;   /* clear any previous fault */
    while ((dev->flt_code == STS_OK) && ((op = *cbits_ap.wptr++) != TM_EOAP))
        {
        if (op <= TM_MAX_GLOBAL_OP)
            {
            if (!cbits_global_ops(op, dev))
                {
                return;
                }
            }
        else if (op <= MAX_CBITS_OP)
            {
            (*cbits_funcs[op - TM_MAX_GLOBAL_OP])(dev);
            }
        else
            {
            gen_fault(CBITS_BAD_OPCODE_FOUND, NO);
            dev->flt_code = CBITS_BAD_OPCODE_FOUND;
            }
        }
    }


/*-h- static LWORD *cbits_data
**      (
**      DEV_ENT *dev    device to be used for execution
**      )
**
**  Called by the TC to read data from the cbits driver.
**  Returns pointer to the data buffer or the status buffer.
**
*/
static LWORD *cbits_data(DEV_ENT *dev)
    {
    LWORD *cbits_data_ptr = ((CAST_OK CBITS_DATA_SPACE *)(dev->data_space))->buffer_pointer;
    COUNT n;
    WORD *ptr;

#ifdef DEBUG_ON
    if (DEBUG_CBITS_READ) 
        {
        pr (P_LOG,"> cbits_data: \n");
        pr (P_LOG,"     address:  0x%08lx\n", (LWORD)cbits_data_ptr);
        pr (P_LOG,"     size   :  %ld \n", *cbits_data_ptr);

        pr (P_LOG,"     data   :  ");
        for (n = 0, ptr = (WORD *)(cbits_data_ptr + 1) ; n < (*cbits_data_ptr)/sizeof(WORD) ; n++) 
            {
            pr (P_LOG,"%04x ", *ptr++);
            }
        pr (P_LOG,"\n");
        }
#endif

    return (cbits_data_ptr);
    }


