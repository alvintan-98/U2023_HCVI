/*
**      This source file is the property of LTX Corporation
**              Copyright 1987, LTX Corporation, Westwood, MA.
**
**  tm_data.c  ---  Routines to read data from non-TC-based TMs
**                  for the TCOS.
**
**  Revision History:
**
**  02-12-04    son     Alignment project: removed TCOS-related codes
**  02-04-18    phu     Fixed suspicious pointer casts to LWORD*.
**  00-10-20    bkd     Changed tc_resynch_all_tm() to check restab_p->here before
**                          derefing base.bptr to avoid a segv when that tm is not there
**  99-05-25    bkd     Add some debug printfs
**  99-04-23    aday    Cadence / Envision speedup project - sun based TC
**  96-02-19    bnk     SPR 5207: Added routine tc_resynch_all_tm.
**  95-03-22    bkd     Changed TM_STATUS loop usages to TM_STATUS_WAIT, to vastly
**                          reduce polling (and thus, CPU-time usage).
**  11-23-93    pk      SPR #2807 - make rd_tm_set() external
**  08-03-92    pk      Make *hs VOLATILE in rd_single_tm()
**  04-21-92    FLB     Changed routine rd_tm_blk_data to declare hs volatile so that
**                          it would be updated each time arround the loop.
**  04-07-92    FLB     Changed routines rd_tm_set and rd_tm_sparse_array to operate
**                          on the data being read into 'junk' from '*src' in order
**                          to get arround a bug in the MicroTec optomizer.
**  11-20-91    FLB     Changed all routines to allow LCOUNT as the type indicating the
**                          amount of data being transferred.
**  11-19-91    FLB     Changed routine rd_tm_pattern_hdr to accept dst as a (WORD *)
**                          rather than a DATA_PTR.
**                      Changed routine[ rd_tm_blk_data to accept tm as a (WORD *)
**                          rather than a DATA_PTR.
**  11-15-91    FLB     Changed routine rd_single_tm to accept a (VOID *) rather than a
**                          (DATA_PTR) and routine rd_multiple_tm to accept a (VOID *)
**                          rather than a (WORD *) for their dst argument because it
**                          makes more sense this way.
**                      Changed routine rd_tm_sparse_array to accept a (WORD *) rather
**                          than a DATA_PTR for its dst argument.
**  10-21-91    FLB     Converted code to be ANSI compliant.
**  10-04-91    FLB     Used conditional to cancel the merge because it broke the
**                          tester and there wasn't time to fix it.
**  10-03-91    FLB     Made all routines except rd_single_tm and rd_multiple_tm
**                          private in order to determine if they are used outside
**                          this file.
**                      Merged code from sim_tm_data.c into here because it was
**                          basically the same and rd_multiple_tm needed to be simulated.
**                          Interfaces to all private routines were changed to accept
**                          a (DEV_ENT *) rather than a (WORD *) to make them compatible
**                          with the simulator versions.
**                          In all cases the register used was PROC_MEM_DATA.
**                      Obsolete code in rd_multiple_tm calulates 
**                          (tm->base + PROC_MEM_DATA) from the 'cctm' found in the
**                          order field.  Since it is now guaranteed that the next
**                          list is in order, the new code uses the next list to
**                          accomplish the same result.
**                      Removed include of tc_dbg_macros.h since it serves no useful
**                          purpose.
**  06-21-91    FLB     Changed routine rd_single_tm to complete its handshake when
**                          tm returns data len of zero.
**  06-04-91    FLB     Altered routine rd_single_tm so that RD_SET clears the dst
**                          based upon dlen rather than len.
**  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  06-06-89    FLB     Added includes of files head_util.h and tm_types.h
**                          since they are now needed by rrt.h.
*/
#include <string.h>
#include <stdio.h>

#include "include/saps.h"
#include "include/cbus_if.h"
#include "include/intp_sts.h"
#include "include/tm_sts.h"
#include "include/tc_tm_comm.h"

#include "include/tm_reg_defs.h"

#include "include/tm_data.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_runtimes.ph"
#include "include/tm_dma.ph"
#include "include/tc_util.h"
#include "include/tc_dbg_macros.h"
#include "include/tc_pr.h"

#include "mtplib/bswap.h"
#include <sys/types.h>

extern BOOL using_sim;

    /* The new code works fine in the simulator.  Looks like the
    *  Microtek compiler can't handle the complexity of the macros
    */
//const int USE_PRE_MERGE_CODE = 1; //equals 1 only if suntc


    /*** static prototypes ***/
static LCOUNT rd_tm_string 
    (
    VOID        *src,
    FAST STRING *dst
    );
static LCOUNT rd_tm_sparse_array 
    (
    FAST VOID  *src,
    FAST LCOUNT slen,
    WORD       *dst,
    LCOUNT      dlen,
    WORD        swap_flag = 0 /* default to no swapping */
    );
static LCOUNT new_rd_tm_sparse_array 
    (
    FAST VOID  *src,
    FAST LCOUNT slen,
    WORD       *dst,
    LCOUNT      dlen,
    WORD        swap_flag = 0 /* default to no swapping */
    );
static LCOUNT rd_tm_blk_data 
    (
    DEV_ENT *tm,
    LCOUNT   slen,
    WORD    *dst,
    LCOUNT   dlen,
    WORD     swap_flag = 0
    );

static LCOUNT rd_tm_Nd_array
    (
    VOID *tm,
    LCOUNT slen,
    WORD *dst,
    TM_READ_ADDL_ARGS *addl_args,
    WORD swap_flag = 0 /* default to no swapping */
    );

static LCOUNT read_tm_array_data 
    ( 
    VOID *tm, 
    WORD *dst, 
    BOOL gobble_data,
    TM_N_DIM_ARRAY *var_dims, 
    TM_N_DIM_ARRAY *tm_dims,
    LWORD *status,
    WORD swap_flag = 0 /* default to no swapping */
    );





/*-h- LCOUNT rd_single_tm_new(FAST DEV_ENT *tm, VOID *dst, FAST LWORD dlen, WORD flags, TM_READ_ADDL_ARGS *addl_args) 
** 
**       *tm        - tm entry in resource table   
**       *dst       - destination address          
**       dlen       - destination size in bytes    
**       flags      -  read flags which specify the mode of reading
**       *addl_args -  Additional args to this function, depending upon flags
**       swap_flag   - If endian swapping is needed, type to use (saps.h)
** 
**  Reads data from the specified tm into the destination area.
**  Returns number of bytes read.
*/
LCOUNT rd_single_tm_new(FAST DEV_ENT *tm, VOID *dest, FAST LWORD dlen,
                               WORD flags, TM_READ_ADDL_ARGS *addl_args, WORD swap_flag)
    {
    FAST VOLATILE WORD  *hs = NULL, hs_status;
    WORD       *src ;
    FAST LWORD len ;
    DATA_PTR    dptr;
    DATA_PTR    dst ;
    FAST WORD   tm_sts ;
    WORD   t ;

#ifdef DEBUG
    if (debug_rdd) 
        printf ("Reading data from single non-TC-based TM %d.\n", tm->tmid) ; 
#endif

/* Set up the TM register addresses.  Hanshake for the TM ready.
 */
    if (!using_sim)
        {
        hs  = (WORD *)((BYTE *) tm->base.bptr + STATUS_HS) ;
        src = (WORD *)((BYTE *) tm->base.bptr + PROC_MEM_DATA) ;
        }
    else
        dst.bptr = (BYTE *)dest ;

    /*
    ** The sun tc can potentially go for a long period before the NMI interrupt
    ** makes its way up to us, during which time we might be reading the hs reg.
    ** As noted in the SPR mentioned below (LTXun03390), the TM_MEM_RDY_BIT can
    ** be set in a fault situation causing us to fall through and try to read
    ** the fault code as data.  So we also spin on the NMI bit so that if the
    ** TM starts faulting, we will remain spinning until the interrupt handler
    ** has time to catch up to us and set intp_err so we will fail gracefully
    ** out of here.  
    */
    if (!using_sim)
        {
        hs_status = *hs;
        
#ifdef NEED_SOFT_SWAP /* Intel platform. Need to covert big endian to small endian */
        hs_status = SWAPS(hs_status);
#endif
        
        while ((hs_status & NMI_BIT) || !(hs_status & TM_MEM_RDY_BIT))
            {
            if (evtc_is_resetting || tc_glb_err)
                {
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = tm->tmid;
                    pr (P_FILE, ">> User requested reset while waiting for tm %s TM_MEM_RDY!\n", tmid_to_tmname(hanging_tm));
                    }
#ifdef NEED_SOFT_SWAP /* Intel platform */
                *hs = SWAPS(RESYNCH_MASK);
#else /* Sun Sparc platform */
                *hs = RESYNCH_MASK;
#endif
                return (0) ;
                }

            /* Note: Do not use register in the macros since it can be accessed multiple times.
               For example: this statement below
                    hs_status = SWAPS(*hs);
                    would cause multiple reads from the hs register and therefore should be voided. */
            hs_status = *hs;
#ifdef NEED_SOFT_SWAP /* Intel platform */
            hs_status = SWAPS(hs_status);
#endif
            }
        
        /* check one more time tc_glb_err since it is possible (LTXun03390) to have
           the bit TM_MEM_RDY_BIT set while having fault situation */
        if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = tm->tmid;
                pr (P_FILE, ">> User requested reset while waiting for tm %s TM_MEM_RDY!\n", tmid_to_tmname(hanging_tm));
                }

#ifdef NEED_SOFT_SWAP /* Intel platform */
            *hs = SWAPS(RESYNCH_MASK);
#else /* Sun Sparc platform */
            *hs = RESYNCH_MASK;
#endif
            return 0;
            }

        /*
        ** The first lword value of the data is the data length in bytes.
        */ 
        len  = *src << 16 ;
        len += *src ;
#ifdef NEED_SOFT_SWAP /* Intel platform */
        len  = SWAPL(len);
#endif

        DEBUG_CODE( if (debug_rdd) )
            DEBUG_CODE( printf ("\tdata length = %ld bytes\n", len) ; )

            /*
            **    if (!len)
            **        return (0) ;
            **
            **  The above was changed to that below to ensure that the required handshake completes
            */
            if (len)
                {
                /* Read the data.
                 */
                switch (flags)
                    {

                    /* Block data.  The final handshake is done in "rd_tm_blk_data".
                     */
                    case RD_RCV_BLOCK:
                        DEBUG_CODE( if (debug_rdd) )
                            DEBUG_CODE( printf ("\tread %ld bytes of block data at tm_base %lx\n", len,(LWORD)tm->base.bptr) ; )
                            return (rd_tm_blk_data (tm, len, (WORD *)dest, dlen, swap_flag)) ;

                            /* Patterns are read in as a pattern header and block data.
                             * The final handshake is done in "rd_tm_block".
                             */
                    case RD_PATTERN: /* byte swapping is not needed for this type ? */
                        dptr.bptr = (BYTE *)dest;
                        len  = 0;
                        len += rd_tm_blk_data    (tm, dptr.lptr[1], 
                                                  (WORD *)&(dptr.bptr[len]), dlen - len) ;
                        DEBUG_CODE( if (debug_rdd) )
                            DEBUG_CODE( printf ("\tread %ld bytes into destination\n", len) ; )
                            return (len) ;

                            /* Strings.
                             */
                    case RD_STRING:
                        len = rd_tm_string (src, (STRING *)dest) ;
                        break ;

                        /* Sets are cleared out first because the data is or'ed in.
                         */
                    case RD_SET:
                        clear_word ((WORD *)dest, dlen/sizeof(WORD)) ;
                        len = rd_tm_set (src, len, (WORD *)dest, dlen) ;
                        break ;

                    case RD_SPARSE_ARRAY:
                        len = rd_tm_sparse_array (src, len, (WORD *)dest, dlen, swap_flag) ;
                        break ;

                    case NEW_RD_SPARSE_ARRAY:
                        len = new_rd_tm_sparse_array (src, len, (WORD *)dest, dlen, swap_flag) ;
                        break ;

                    case RD_N_DIM_PACKED_ARRAY:
                        len = rd_tm_Nd_array ( src, len, (WORD *)dest, addl_args, swap_flag );
                        break ;
              
                        /* Non-aggregate types.  Check the lengths and truncate if
                         * necessary.
                         */
                    case RD_SINGLE_VAL:
                    case RD_PACKED_ARRAY:
                    case RD_BOOLEAN:
                        if (len > dlen)
                            len = dlen ;
#ifdef LINUX_TARGET /* Intel platform */
                        tc_dma ((WORD *)dest, src, len/sizeof(WORD), swap_flag) ;
#else /* Sun Sparc platform */
                        tc_dma ((WORD *)dest, src, len/sizeof(WORD)) ;
#endif
                        break ;

                    default:
                        gen_fault (INTP_BAD_RD_TYPE, NO) ;
#ifdef NEED_SOFT_SWAP /* Intel platform */
                        *hs = SWAPS(RESYNCH_MASK) ;
#else
                        *hs = RESYNCH_MASK ;                        
#endif
                        return (0) ;
                    }
                }/* end if len not zero */

            /* With the exception of block data and patterns, the final
             * handshake is always TM_MEM_USED.
             */
#ifdef NEED_SOFT_SWAP /* Intel platform */
            *hs = SWAPS(TM_MEM_USED) ;
#else /* Sun Sparc platform */
            *hs = TM_MEM_USED ;
#endif

            DEBUG_CODE( if (debug_rdd) )
                {
                DEBUG_CODE( printf ("\tput %ld bytes into destination\n", len) ; )
                    DEBUG_CODE( printf ("\tsent handshake (0x%04x)\n", TM_MEM_USED) ; )
                        }
        }    
    else
        {
        /* Hanshake for the TM ready.
         */
        while ( ! ((tm_sts = TM_STATUS_WAIT (tm)) & (TM_MEM_RDY_BIT | TM_BAD_BIT)) )
            {
            if (evtc_is_resetting || tc_glb_err)
                {
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = tm->tmid;
                    pr (P_FILE, ">> User requested reset while waiting for tm %s TM_MEM_RDY!\n", tmid_to_tmname(hanging_tm));
                    }
#ifdef DEBUG
                if (debug_rdd)
                    {
                    printf ("> Aborted in 'rd_single_tm' waiting for TM_MEM_RDY_BIT.\n") ;
                    printf ("    TM     :     %s\n", tmid_to_tmname (tm->tmid)) ;
                    printf ("    Status :     0x%04x\n", tm_sts) ;
                    }
#endif
                TM_SEND_CMD (tm, RESYNCH_MASK);
                return (0);
                }
            }
        /* check one more time just in case */
        if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = tm->tmid;
                pr (P_FILE, ">> User requested reset while waiting for tm %s TM_MEM_RDY!\n", tmid_to_tmname(hanging_tm));
                }
#ifdef DEBUG
            if (debug_rdd)
                {
                printf ("> Aborted in 'rd_single_tm' waiting for TM_MEM_RDY_BIT.\n") ;
                printf ("    TM     :     %s\n", tmid_to_tmname (tm->tmid)) ;
                printf ("    Status :     0x%04x\n", tm_sts) ;
                }
#endif
            TM_SEND_CMD (tm, RESYNCH_MASK);
            return (0);
            }
    
        /* TM_BAD_BIT need not be checked for here since the remainder of the code
             * must be prepared for the TM crashing between the above wait and the
             * remainder of this routine.
             */
#ifdef DEBUG
        if (debug_rdd)
            printf ("    TM's status was 0x%04x\n", tm_sts) ;
#endif
        /* The first lword value of the data is the data length in bytes.
         */
        /* this code has an endian issue with small endian in intel architecture!
        TM_GET_WORD(tm, PROC_MEM_DATA, t);
        len = t << 16 ;
        TM_GET_WORD(tm, PROC_MEM_DATA, t);
        len += t ;
        */
        WORD lw[2];
        TM_GET_DATA(tm, PROC_MEM_DATA, lw, sizeof(lw)/sizeof(WORD));
        len = *(LWORD *)lw;

#ifdef DEBUG
        if (debug_rdd)
            printf ("    data length = %ld bytes\n", len) ;
#endif

        /*
        **    if (!len)
        **        return (0) ;
        **
        **  The above was changed to that below to ensure that the required handshake completes
        */
        if (len)
            {
            /* Read the data.
             */
            switch (flags)
                {

                /* Block data.  The final handshake is done in "rd_tm_blk_data".
                 */
                case RD_RCV_BLOCK:
                    return (rd_tm_blk_data (tm, len, dst.wptr, dlen)) ;

                    /* Patterns are read in as a pattern header and block data.
                     * The final handshake is done in "rd_tm_block".
                     */
                case RD_PATTERN:
                    len  = 0;
                    len += rd_tm_blk_data    (tm, dst.lptr[1], 
                                              &dst.wptr[len/sizeof(WORD)], dlen - len) ;
#ifdef DEBUG
                    if (debug_rdd)
                        printf ("\tread %ld bytes into destination\n", len) ;
#endif
                    return (len) ;

                    /* Strings.
                     */
                case RD_STRING:
                    len = rd_tm_string (tm, dst.strptr) ;
                    break ;

                    /* Sets are cleared out first because the data is or'ed in.
                     */
                case RD_SET:
                    clear_word (dst.wptr, dlen/sizeof(WORD)) ;
                    len = rd_tm_set (tm, len, dst.wptr, dlen) ;
                    break ;

                case RD_SPARSE_ARRAY:
                    len = rd_tm_sparse_array (tm, len, dst.wptr, dlen) ;
                    break ;

                case NEW_RD_SPARSE_ARRAY:
                    len = new_rd_tm_sparse_array (tm, len, dst.wptr, dlen) ;
                    break ;

                case RD_N_DIM_PACKED_ARRAY:
                    len = rd_tm_Nd_array ( tm, len, dst.wptr, addl_args );
                    break ;

                    /* Non-aggregate types.  Check the lengths and truncate if
                     * necessary.
                     */
                case RD_SINGLE_VAL:
                case RD_PACKED_ARRAY:
                case RD_BOOLEAN:
                    if (len > dlen)
                        len = dlen ;
                    TM_GET_DATA (tm, PROC_MEM_DATA, dst.wptr, len/sizeof(WORD)) ;
                    break ;

                default:
                    gen_fault (INTP_BAD_RD_TYPE, NO) ;
                    TM_SEND_CMD(tm, RESYNCH_MASK) ;
                    return (0) ;
                }
            }/* end if len not zero */

        /* With the exception of block data and patterns, the final
         * handshake is always TM_MEM_USED.
         */
        TM_SEND_CMD(tm, TM_MEM_USED) ;

        }

    return (len) ;
    }


/*-h- static LCOUNT rd_tm_string (src, dst)
**
**      WORD   *src ;           - source register address
**      STRING *dst ;           - destination for string
**
**  Reads in a string from a tm and puts it at the destination.
**  Characters are read only up to the destination string size, 
**  overflows are not read!   Returns the number of bytes put into
**  the destination area.
*/
static LCOUNT rd_tm_string(VOID *from, FAST STRING *dst)
    {
    
/* Read in the first two bytes which are (maxlen) and (len).  (maxlen)
 * can be ignored (masked off).  If the source string is too long for
 * the destination string, truncate to the destination string size.
 */
    DEV_ENT *tm_dev;
    WORD *src, t {};
    BYTE *bptr;
    if (using_sim)
        {
        tm_dev = (DEV_ENT *)from;
        TM_GET_WORD (tm_dev, PROC_MEM_DATA, t);
        // Note: 1st byte = maxlen, 2nd byte = len
        bptr = (BYTE *)&t;
        dst->len = *(++bptr);  // read the second byte
        if (dst->len > dst->maxlen)
            dst->len = dst->maxlen ;
        /* Read in the rest of the string up to the destination size.
         * (Overflows are not read.)
         */
        TM_GET_DATA (tm_dev, PROC_MEM_DATA, (WORD *)(&dst->txt[0]), ((dst->len + 1) & ~1) / sizeof (WORD)) ;
        }
    else
        {
        src = (WORD *)from;
        // Note: 1st byte = maxlen, 2nd byte = len
        t = *src;
        bptr = (BYTE *)&t;
        dst->len = *(++bptr);  // read the second byte
        if (dst->len > dst->maxlen)
            dst->len = dst->maxlen ;
        /* Read in the rest of the string up to the destination size.
         * (Overflows are not read.)
         */
        tc_dma ((WORD *)(dst->txt), src, (dst->len + 1)/2) ;
        }


/* Return the number of bytes read which is the string length, word
 * alligned plus the two length fields.
 */
    return ((dst->len + 3) & WORD_ALLIGN) ;
    }


/*-h- LCOUNT rd_tm_set (src, slen, dst, dlen)
**
**      WORD  *src ;         - source register address
**      LCOUNT slen ;        - source length in bytes
**      WORD  *dst ;         - destination address
**      LCOUNT dlen ;        - destination size in bytes
**
**  Reads in a set from a TM and puts it at the destination,
**  truncating it if necessary.  The upper set elements are discarded
**  if truncated.  The set data is ORed into the destination area,
**  right justified.
**  It is assumed that sets are on word boundaries.
**  Returns the number of bytes put into the destination area.
*/
LCOUNT rd_tm_set(FAST VOID *from, FAST LCOUNT slen, FAST WORD *dst, FAST LCOUNT dlen)
    {
    FAST LCOUNT ct ;
    WORD       junk = 0 ;

/* Calculate size in words.
 */
    slen /= sizeof(WORD) ;
    dlen /= sizeof(WORD) ;

    if (using_sim)
        {
        DEV_ENT *tm_dev = (DEV_ENT *)from;
        /* If the destination is too small, read and discard the overflow.  If the
         * destination is larger than the data, increment the destination pointer to
         * right-justify the data.
         */
        if (dlen < slen)
            {
            for ( ; dlen < slen ; slen--)
                {
                TM_GET_WORD(tm_dev, PROC_MEM_DATA, junk);
                }
            }
        else
            dst += (dlen - slen) ;

        /* Read in the rest of the data and OR into the destination area.
         */
        for (ct = slen ; ct ; ct--)
            {
            TM_GET_WORD(tm_dev, PROC_MEM_DATA, junk);
            *dst++ |= junk ;
            }
        }
    else
        {
        WORD *src = (WORD *)from;
        /* If the destination is too small, read and discard the overflow.  If the
         * destination is larger than the data, increment the destination pointer to
         * right-justify the data.
         */
        if (dlen < slen)
            {
            for ( ; dlen < slen ; slen--)
                junk |= *src ; /* The '|' is necessary to fool the MicroTec optomizer. */
            }
        else
            dst += (dlen - slen) ;

        /* Read in the rest of the data and OR into the destination area.
         */
        for (ct = slen ; ct ; ct--)
            {
            // ENDIAN_ISSUE: no need to swap Cadence Set
            *dst++ |= *src ;
            }
        }

    return (slen * sizeof(WORD)) ;
    }


/*-h- static LCOUNT rd_tm_sparse_array (src, slen, dst, dlen, swap_flag)
**
**      WORD     *src ;             - source register address
**      LCOUNT   slen ;             - source length in bytes
**      DATA_PTR dst ;              - destination address
**      LCOUNT   dlen ;             - destination size
**      WORD     swap_flag ;        - byte swapping option
**
**  Read in a sparse array from a tm into the destination area at
**  the index specified by the tm.  The tm sends the array element
**  size in bytes followed by pair(s) of [array index, element].
**  The array elements are guaranteed to be 2, 4 or 8 bytes long.
**  The routine checks that the element will fit at the specified
**  index, discarding it if it does not.  Returns the number of
**  bytes put into the destination area.
*/
static LCOUNT rd_tm_sparse_array(FAST VOID *from, FAST LCOUNT slen, WORD *dst, LCOUNT dlen, WORD swap_flag)
    {
    WORD   elem_size {} ;
    FAST WORD   *ptr ;
    WORD        *tptr ;
    FAST WORD   *end ;
    WORD        junk  = 0 ;
    WORD   t ;
    LCOUNT      ct ;
    FAST LCOUNT n ;

    if (using_sim)
        {
        DEV_ENT *tm_dev = (DEV_ENT *)from;
        /* Read in the element size in bytes and convert to words.
         */
        TM_GET_WORD (tm_dev, PROC_MEM_DATA, elem_size);
        elem_size /= sizeof(WORD) ;

        /* Convert the source length into word-size, decrementing it for
         * the first word read (the element size).  Calculate the end of
         * of the destination area.
         */
        slen = slen/sizeof(WORD) - 1 ;
        end  = dst + dlen ;

        /* For each element, the index is read in and shifted by the
         * element size to determine the offset into the array.
         */
        for (ct = 0 ; slen > 0 ; slen -= (elem_size + 1))
            {
            TM_GET_DATA(tm_dev, PROC_MEM_DATA, &t, sizeof(WORD)/sizeof(WORD)) ;
            ptr = dst + ((t << elem_size)/sizeof(WORD)) ;

            if (ptr + elem_size <= end)
                {
                for (n = elem_size ; n ; n--, ct++)
                    {
                    TM_GET_WORD(tm_dev, PROC_MEM_DATA, t) ;
                    *ptr++ = t ;
                    }
                }
            else
                {
                for (n = elem_size ; n ; n--)
                    TM_GET_WORD(tm_dev, PROC_MEM_DATA, t) ;
                }
            }
        }
    else
        {
        WORD *src = (WORD *)from;
        /* Read in the element size in bytes and convert to words.
         */
        elem_size = *src / sizeof(WORD) ;
#ifdef NEED_SOFT_SWAP /* Intel platform */
        elem_size = SWAPS(elem_size);
#endif

        /* Convert the source length into word-size, decrementing it for
         * the first word read (the element size).  Calculate the end of
         * of the destination area.
         */
        slen = slen/sizeof(WORD) - 1 ;
        end  = dst + dlen ;

        /* For each element, the index is read in and shifted by the
         * element size to determine the offset into the array.
         */
        WORD wval;
        for (ct = 0 ; slen > 0 ; slen -= (elem_size + 1))
            {
            wval = *src;
            
#ifdef NEED_SOFT_SWAP /* Intel platform */
            wval = SWAPS(wval);
#endif
            tptr = ptr = dst + ((wval << elem_size)/sizeof(WORD)) ;

            if (ptr + elem_size <= end)
                {
		for (n = elem_size ; n ; n--, ct++)
		    *ptr++ = *src;

#ifdef LINUX_TARGET /* Intel platform */
                switch (swap_flag)
                    {
                    case VD_SWAP_NONE: /* no swapping */
                    /* case VD_SWAP_16: no swapping */
                        break;
		    case VD_SWAP_8:
			 AP_ISWAPSTRA(*tptr,elem_size<<1);
			 break;
		     case VD_SWAP_32:
			 AP_ISWAPIA(*tptr,elem_size>>1);
			 break;
		     case VD_SWAP_64:
			 AP_ISWAPDA(*tptr,elem_size>>2);
			 break;
                    default:
                        fprintf(stderr, "Envision error: rd_tm_sparse_array(): invalid swapping type (%d)\n", swap_flag);
                        break;
                    }
#endif /* #ifdef LINUX_TARGET */
                }   
            else
                for (n = elem_size ; n ; n--)
                    junk |= *src ; /* The '|' is necessary to fool the MicroTec optomizer. */
            }
        }

    return (ct * sizeof(WORD)) ;
    }


/*-h- static LCOUNT new_rd_tm_sparse_array (src, slen, dst, dlen, swap_flag)
**
**      WORD     *src ;             - source register address
**      LCOUNT   slen ;             - source length in bytes
**      DATA_PTR dst ;              - destination address
**      LCOUNT   dlen ;             - destination size
**      WORD     swap_flag          - type of swapping
**
**  Read in a sparse array from a tm into the destination area at
**  the index specified by the tm.  The tm sends the array element
**  size in bytes followed by pair(s) of [array index, element].
**  The array elements are guaranteed to be 2, 4 or 8 bytes long.
**  The routine checks that the element will fit at the specified
**  index, discarding it if it does not.  Returns the number of
**  bytes put into the destination area.
*/
static LCOUNT new_rd_tm_sparse_array(FAST VOID *from, FAST LCOUNT slen, WORD *dst, LCOUNT dlen, WORD swap_flag)
    {
    WORD   elem_size {};
    WORD        *tptr ;
    FAST WORD   *ptr ;
    FAST WORD   *end ;
    WORD        junk  = 0 ;
    WORD   t ;
    LCOUNT      ct ;
    FAST LCOUNT n ;
    WORD   wval;

    if (using_sim)
        {
        DEV_ENT *tm_dev = (DEV_ENT *)from;
        /* Read in the element size in bytes and convert to words.
         */
        TM_GET_WORD (tm_dev, PROC_MEM_DATA, elem_size);
        elem_size /= sizeof(WORD) ;

        /* Convert the source length into word-size, decrementing it for
         * the first word read (the element size).  Calculate the end of
         * of the destination area.
         */
        slen = slen/sizeof(WORD) - 1 ;
        dlen /= sizeof(WORD);

        end  = dst + dlen ;

        /* For each element, the index is read in and shifted by the
         * element size to determine the offset into the array.
         */
        for (ct = 0 ; slen > 0 ; slen -= (elem_size + 1))
            {
            TM_GET_DATA(tm_dev, PROC_MEM_DATA, &t, sizeof(WORD)/sizeof(WORD)) ;
            ptr = dst + (t * elem_size);

            if (ptr + elem_size <= end)
                {
                for (n = elem_size ; n ; n--, ct++)
                    {
                    TM_GET_WORD(tm_dev, PROC_MEM_DATA, t) ;
                    *ptr++ = t ;
                    }
                }
            else
                {
                for (n = elem_size ; n ; n--)
                    TM_GET_WORD(tm_dev, PROC_MEM_DATA, t) ;
                }
            }
        }
    else
        {
        WORD *src = (WORD *)from;
        /* Read in the element size in bytes and convert to words.
         */
        elem_size = *src / sizeof(WORD) ;
#ifdef NEED_SOFT_SWAP /* Intel platform */
        elem_size = SWAPS(elem_size);
#endif

        /* Convert the source length into word-size, decrementing it for
         * the first word read (the element size).  Calculate the end of
         * of the destination area.
         */
        slen = slen/sizeof(WORD) - 1 ;
        dlen /= sizeof(WORD);

        end  = dst + dlen ;

        /* For each element, the index is read in and shifted by the
         * element size to determine the offset into the array.
         */
        for (ct = 0 ; slen > 0 ; slen -= (elem_size + 1))
            {
            wval = *src;
#ifdef NEED_SOFT_SWAP /* Intel platform */
            wval = SWAPS(wval);
#endif
            tptr = ptr = dst + (wval * elem_size) ;
            
            if (ptr + elem_size <= end)
                {
                for (n = elem_size ; n ; n--, ct++)
                    *ptr++ = *src ;

#ifdef LINUX_TARGET /* Intel platform */
                switch (swap_flag)
                    {
                    case VD_SWAP_NONE: /* no swapping */
                    /* case VD_SWAP_16: no swapping */
                        break;
		    case VD_SWAP_8:
			 AP_ISWAPSTRA(*tptr,elem_size<<1);
			 break;
		     case VD_SWAP_32:
			 AP_ISWAPIA(*tptr,elem_size>>1);
			 break;
		     case VD_SWAP_64:
			 AP_ISWAPDA(*tptr,elem_size>>2);
			 break;
                    default:
                        fprintf(stderr, "Envision error: rd_tm_sparse_array(): invalid swapping type (%d)\n", swap_flag);
                        break;
                    }
#endif /* #ifdef LINUX_TARGET */
                }
            else
                for (n = elem_size ; n ; n--)
                    junk |= *src ; /* The '|' is necessary to fool the MicroTec optomizer. */
            }
        }
    
    return (ct * sizeof(WORD)) ;
    }

                
/*-h- static LCOUNT rd_tm_blk_data (tm, slen, dst, dlen, swap)
**
**      WORD    *tm ;               - tm base address
**      LCOUNT   slen ;             - source length in bytes
**      WORD     *dst ;             - destination address   
**      LCOUNT   dlen ;             - destination size in bytes
**      WORD     swap_flag ;        - byte swapping option
**
**  Read block data from a tm into the destination area.
**  Handshakes with the tm to determine which memory to read the
**  data from then reads up to (dlen) bytes by dma.  Returns the
**  number of bytes read.
*/
static LCOUNT rd_tm_blk_data(DEV_ENT *tm_dev, LCOUNT slen, WORD *dst, LCOUNT dlen, WORD swap_flag)
    {
    FAST VOLATILE WORD      *hs ;
    FAST WORD       status ;
    DATA_PTR   src ;
    FAST WORD src_reg = 0;

#ifdef DEBUG_ON
    if (debug_rdd)
        pr (P_LOG,"\tread block data...\n") ;
#endif

/* Check the source length against the destination size.
 */
    if (slen > dlen)
        slen = dlen ;

/* Resynch with the tm then wait for it to be ready.
 */

    if (using_sim)
        {
        /* Resynch with the tm then wait for it to be ready.
         */
        TM_SEND_CMD (tm_dev, RESYNCH_MASK);
        for (; !(TM_STATUS_WAIT(tm_dev) & (RCV_RDY_BIT | TM_BAD_BIT)) ; )
            {
            if (evtc_is_resetting || tc_glb_err)
                {
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = tm_dev->tmid;
                    pr (P_FILE, ">> User requested reset while waiting for tm %s RCV__RDY!\n", tmid_to_tmname(hanging_tm));
                    }
                TM_SEND_CMD(tm_dev, RESYNCH_MASK) ; 
                return (0) ;
                }
            }

        /* Determine which to memory to read the data from the 
         * status/handshake bits.  Read the data via dma and handshake
         * when complete.
         */
        status = TM_STATUS (tm_dev) & ((MEMORY_BITS) | TM_BAD_BIT) ;

#ifdef DEBUG
        if (debug_rdd)
            printf ("    received handshake (0x%04x)\n", status) ;
#endif

        if (status == RCV_RDY_BIT)
            {
            /* Get data from receive memory */
            src_reg = RCV_MEM_DATA ;
            status  = RCV_EMPTIED ;
            }
        else
            {
            switch (status &= ~RCV_RDY_BIT)
                {
                case TM_MEM_RDY_BIT:
                    src_reg = PROC_MEM_DATA ;
                    break ;

                case SEND_RDY_BIT:
                    src_reg = SEND_MEM_DATA ;
                    break ;

                case AP_RDY_BIT:
                    src_reg = ACTION_PKT_DATA ;
                    break ;

                case TM_BAD_BIT:
                    break ;     /* This is being ignored in the simulator */

                default:
                    gen_fault (TM_BAD_RD_FLAGS, NO) ;
                    TM_SEND_CMD(tm_dev, RESYNCH_MASK) ;
                    return (0) ;
                }
            }
        /* TM_BAD_BIT need not be checked for here since the remainder of the code
         * must be prepared for the TM crashing after the above test.
         * The TCOS has already done a partial test of the TM_BAD_BIT.
         */
        TM_GET_DATA (tm_dev, src_reg, dst, slen/sizeof(WORD)) ;
        TM_SEND_CMD (tm_dev, status) ;
        }
    else
        {
        WORD *tm = (WORD *)tm_dev->base.bptr;
        status = 0;
#ifdef NEED_SOFT_SWAP /* if on Intel platform */
        for ( *(hs = tm) = SWAPS(RESYNCH_MASK) ; !(status & RCV_RDY_BIT) ; )
#else /* Sun Sparc platform */
        for ( *(hs = tm) = RESYNCH_MASK ; !(status & RCV_RDY_BIT) ; )
#endif
            {
            status = *hs;
#ifdef NEED_SOFT_SWAP /* if on Intel platform */
            status = SWAPS(status) ;
#endif
            if (evtc_is_resetting || tc_glb_err)
                {
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = tm_dev->tmid;
                    pr (P_FILE, ">> User requested reset while waiting for tm %s RCV_RDY!\n", tmid_to_tmname(hanging_tm));
                    }
#ifdef NEED_SOFT_SWAP /* if on Intel platform */
                *hs = SWAPS(RESYNCH_MASK) ;
#else /* Sun Sparc platform */
                *hs = RESYNCH_MASK ;
#endif
                return (0) ;
                }
            }

        /* Determine which to memory to read the data from the 
         * status/handshake bits.  Read the data via dma and handshake
         * when complete.
         */
        status = *hs & MEMORY_BITS ;
#ifdef NEED_SOFT_SWAP /* if on Intel platform */
        status = SWAPS(status);
#endif

#ifdef DEBUG_ON
        if (debug_rdd) 
            printf ("\treceived handshake (0x%04x)\n", status) ;
#endif

        if (status == RCV_RDY_BIT)
            {
            src.bptr = ((BYTE *)tm) + RCV_MEM_DATA ;
            status = RCV_EMPTIED ;
            }
        else
            {
#ifdef DEBUG
            if (debug_rdd) 
                printf ("\tStatus=%x\n", status) ;
#endif
            switch (status &= ~RCV_RDY_BIT)
                {
                case TM_MEM_RDY_BIT:
                    src.bptr = ((BYTE *)tm) + PROC_MEM_DATA ;
                    break ;

                case SEND_RDY_BIT:
                    src.bptr = ((BYTE *)tm) + SEND_MEM_DATA ;
                    break ;

                case AP_RDY_BIT:
                    src.bptr = ((BYTE *)tm) + ACTION_PKT_DATA ;
                    break ;

                default:
                    gen_fault (TM_BAD_RD_FLAGS, NO) ;
#ifdef NEED_SOFT_SWAP /* if on Intel platform */
                    *hs = SWAPS(RESYNCH_MASK) ;
#else /* Sun Sparc platform */
                    *hs = RESYNCH_MASK ;
#endif
                    return (0) ;
                }
            }

        tc_dma (dst, src.wptr, slen/sizeof(WORD), swap_flag) ;
#ifdef NEED_SOFT_SWAP /* if on Intel platform */
        *hs = SWAPS(status) ;
#else /* Sun Sparc platform */
        *hs = status ;
#endif
        }
#ifdef DEBUG_ON
    if (debug_rdd) 
         pr (P_LOG,"\tsent handshake (0x%04x)\n", status) ;
#endif
    return (slen) ;
    }


/*-h- static LCOUNT rd_tm_Nd_array(VOID *from, FAST LCOUNT slen, WORD *dst,
**                                  TM_READ_ADDL_ARGS *addl_args, WORD swap_flag)
** 
**       *src       - source register address, bumps up when read to next data item 
**       slen       - source length in bytes    
**       *dst       - destination address       
**       *addl_args - additional required arguments
**       swap_flag  - byte swapping option
**
**  This routine reads data from a tm into a N-dimension(up to MAX_TM_NUM_DIMS)
**  variable.  If the data coming back from the tm is too highly dimensioned on
**  either dimension, it will be truncated.  If it is smaller than the dimensions of
**  the receiving variable, only the portion of the data that the tm sends will be
**  written into the variable.  If the tm returns data of a different number of
**  dimensions, then the status variable is set to a non-STS_OK value.  Note that we
**  do the read from the TM regardless of the validity of the data to make sure that
**  the queue from the TM to the TC is cleared.
**  
**  
**  Example:
**      CALLING ROUTINE SETS THIS UP:
**      -----------------------------
**      Receiving variable is WORD A[3][2];
**          dst = A
**          var_dims->elem_size    = sizeof(WORD)
**          var_dims->num_dims     = 2
**          var_dims->dims         = { 3, 2 }
**
**      A(entering) =  | 0   0 |
**                     | 0   0 |
**                     | 0   0 |
**
**      The TM sends back six pieces of data dimensioned at WORD TM_DATA[2][3]
**
**      TM_DATA = | 1   2   3 |
**                | 4   5   6 |
**
**      'A' returned will be:
**
**       A(returned) = | 1   2 |
**                     | 4   5 |
**                     | 0   0 |
*/
static LCOUNT rd_tm_Nd_array(VOID *from, LCOUNT , WORD *dst,
                              TM_READ_ADDL_ARGS *addl_args, WORD swap_flag)
    {
    TM_N_DIM_ARRAY     tm_dims;
    LCOUNT             buf[MAX_TM_NUM_DIMS];
    LCOUNT             n;
    LCOUNT             bytes_read = 0;
    BOOL               gobble_flag;
    LWORD              min_var_dim = 0;
    LWORD              *status;
    TM_N_DIM_ARRAY     *var_dims;

    /* Initialize */
    tm_dims.dims = buf;
    status       = &(addl_args->status);
    var_dims     = addl_args->dim_args;
    gobble_flag  = addl_args->gobble_data;
    
    if ( ( NULL == from ) || ( NULL == dst ) || ( NULL == var_dims ) )  return 0;

    if (using_sim)
        {
        DEV_ENT *tm = (DEV_ENT *)from;
        /* Element size and dimensions from the TM */
        TM_GET_DATA ( tm, PROC_MEM_DATA, (WORD *)&tm_dims.elem_size, sizeof(LCOUNT)/sizeof(WORD) );
        bytes_read += sizeof (LCOUNT);
        if ( tm_dims.elem_size != var_dims->elem_size )
            {
            KEEP_FIRST_BAD_STS( *status, TM_WRONG_DATA_TYPE );
            gobble_flag = DO_GOBBLE_DATA;
            }

        /* Number of array dimensions from the TM */
        TM_GET_DATA ( tm, PROC_MEM_DATA, (WORD *)&tm_dims.num_dims, sizeof(LCOUNT)/sizeof(WORD) );
        bytes_read += sizeof (LCOUNT);
        if ( MAX_TM_NUM_DIMS < tm_dims.num_dims )
            {
            KEEP_FIRST_BAD_STS( *status, TM_VAR_HAS_MAXED_DIMS );
            gobble_flag = DO_GOBBLE_DATA;
            }

        DEBUG_CODE(printf("TM data has %ld dimensions\n", tm_dims.num_dims));

        /* Get the specific array dimensions from the TM */
        tm_dims.dims[0] = 0;   /* Init for scalar */
        for ( n = 0; n < tm_dims.num_dims; n++ )
            {
            TM_GET_DATA ( tm, PROC_MEM_DATA, (WORD *)&tm_dims.dims[n], sizeof(LCOUNT)/sizeof(WORD) );
            min_var_dim++;
            DEBUG_CODE(printf("  dim[%ld] = %ld\n", n, tm_dims.dims[n]));
            }
        bytes_read += tm_dims.num_dims * sizeof (LCOUNT);

        /*
        ** Check the dimensions.  There must be a dimension for every
        ** tm variable dimension greater than 0.  For scalars, we didn't
        ** increment the max dimension required.
        */
        if ( var_dims->num_dims != min_var_dim )
            {
            DEBUG_CODE(printf("var_dims->num_dims (%ld) does not match  min_var_dim (%ld)\n",
                              var_dims->num_dims, min_var_dim));
            gobble_flag = DO_GOBBLE_DATA;
            if ( var_dims->num_dims > min_var_dim )
                {
                KEEP_FIRST_BAD_STS( *status, TM_VAR_HAS_TOO_MANY_DIMS );
                }
            else     /* too many tm dimensions */
                {
                KEEP_FIRST_BAD_STS( *status, TM_VAR_HAS_TOO_FEW_DIMS );
                }
            }
    
        /* Put it to the worker bee routine */
        bytes_read += read_tm_array_data ( tm, (WORD *)dst, gobble_flag,
                                           var_dims, &tm_dims, status );
        }
    else
        {
        WORD *src = (WORD *)from;
        /* Element size and dimensions from the TM */
#ifdef LINUX_TARGET /* Intel platform */
        tc_dma ( (WORD *)&tm_dims.elem_size, src, sizeof(LCOUNT)/sizeof(WORD), VD_SWAP_32 );
#else /* Sun Sparc platform */
        tc_dma ( (WORD *)&tm_dims.elem_size, src, sizeof(LCOUNT)/sizeof(WORD) );
#endif
        bytes_read += sizeof (LCOUNT);
        if ( tm_dims.elem_size != var_dims->elem_size )
            {
            KEEP_FIRST_BAD_STS( *status, TM_WRONG_DATA_TYPE );
            gobble_flag = DO_GOBBLE_DATA;
            }

        /* Number of array dimensions from the TM */
#ifdef LINUX_TARGET /* Intel platform */
        tc_dma ( (WORD *)&tm_dims.num_dims, src,  sizeof(LCOUNT)/sizeof(WORD), VD_SWAP_32 );
#else /* Sun Sparc platform */
        tc_dma ( (WORD *)&tm_dims.num_dims, src,  sizeof(LCOUNT)/sizeof(WORD) );
#endif
        bytes_read += sizeof (LCOUNT);
        if (tm_dims.num_dims >  MAX_TM_NUM_DIMS)
            {
            KEEP_FIRST_BAD_STS( *status, TM_VAR_HAS_MAXED_DIMS );
            gobble_flag = DO_GOBBLE_DATA;
            }

        DEBUG_CODE(printf("TM data has %ld dimensions\n", tm_dims.num_dims));

        /* Get the specific array dimensions from the TM */
        tm_dims.dims[0] = 0;   /* Init for scalar */
        for ( n = 0; n < tm_dims.num_dims; n++ )
            {
#ifdef LINUX_TARGET /* Intel platform */
            tc_dma ( (WORD *)&tm_dims.dims[n], src, sizeof(LCOUNT)/sizeof(WORD), VD_SWAP_32 );
#else /* Sun Sparc platform */
            tc_dma ( (WORD *)&tm_dims.dims[n], src, sizeof(LCOUNT)/sizeof(WORD) );
#endif
            min_var_dim++;
            DEBUG_CODE(printf("  dim[%ld] = %ld\n", n, tm_dims.dims[n]));
            }
        bytes_read += tm_dims.num_dims * sizeof (LCOUNT);

        /*
        ** Check the dimensions.  There must be a dimension for every
        ** tm variable dimension greater than 0.  For scalars, we didn't
        ** increment the max dimension required.
        */
        if ( var_dims->num_dims != min_var_dim )
            {
            DEBUG_CODE(printf("var_dims->num_dims (%ld) does not match  min_var_dim (%ld)\n",
                              var_dims->num_dims, min_var_dim));
            gobble_flag = DO_GOBBLE_DATA;
            if ( var_dims->num_dims > min_var_dim )
                {
                KEEP_FIRST_BAD_STS( *status, TM_VAR_HAS_TOO_MANY_DIMS );
                }
            else     /* too many tm dimensions */
                {
                KEEP_FIRST_BAD_STS( *status, TM_VAR_HAS_TOO_FEW_DIMS );
                }
            }
    
        /* Put it to the worker bee routine */
        bytes_read += read_tm_array_data ( src, (WORD *)dst, gobble_flag,
                                           var_dims, &tm_dims, status, swap_flag );
        }

    return bytes_read;
    }


/*-h- static LCOUNT read_tm_array_data ( WORD *src, WORD *dst, BOOL gobble_data, 
**                                        TM_N_DIM_ARRAY *var_dims,
**                                        TM_N_DIM_ARRAY *tm_dims, LWORD *status, WORD swap_flag ) 
** 
**       *src        - source register address, bumps up when read to next data item
**       *dst        - destination address     
**       gobble_data - flag which dictates if data is written to memory or gobbled
**       *var_dims   - The dimension array of the target variable
**       *tm_dims    - The dimension array read from the tm
**       swap_flag   - byte swapping option
**
**   This routine recursively reads data from a TM.  It returns the number of
**   bytes read.
*/
static LCOUNT read_tm_array_data ( VOID *from, WORD *dst, BOOL gobble_data,
                                    TM_N_DIM_ARRAY *var_dims,
                                    TM_N_DIM_ARRAY *tm_dims, LWORD *status, WORD swap_flag )
    {
    TM_N_DIM_ARRAY new_var_dims;
    TM_N_DIM_ARRAY new_tm_dims;
    LCOUNT         this_elem_size;
    LCOUNT         this_memory_hop;
    LCOUNT         this_var_dim;
    LCOUNT         this_tm_dim;
    LCOUNT         tm_var_dim_diff;
    WORD           junk;
    
    LCOUNT num_words;
    LCOUNT num_to_gobble = 0;
    LCOUNT num_to_store  = 0;
    LCOUNT i;
    LCOUNT bytes_read = 0;

    /* Change a scalar to a 1-d array */
    this_tm_dim    = tm_dims->dims[0];
    this_var_dim   = var_dims->dims[0];
    if ( this_tm_dim == 0 )    this_tm_dim  = 1;
    if ( this_var_dim == 0 )   this_var_dim = 1;

    this_elem_size  = tm_dims->elem_size;  /* var and tm should be the same */
    tm_var_dim_diff = this_tm_dim - this_var_dim;

    WORD *src = 0;
    DEV_ENT *tm = 0;

    if (using_sim)
        tm = (DEV_ENT *)from;
    else
        src = (WORD *)from;
    
    /* If the number of tm_dimensions is less than 2, then this is the last 
    *  recursive call.  Do the direct read from the TM.
    */
    if ( tm_dims->num_dims < 2 )
        {
        num_words = (tm_dims->elem_size * ( this_tm_dim ) )/sizeof (WORD);

        /* Figure out how many pieces of tm data to gobble, and
         * how many to store in the variable.
         */
        if ( DO_GOBBLE_DATA == gobble_data )  /* Gobble all tm data */
            {
            num_to_gobble = num_words;
            }
        else  /* Save some/all data to memory */
            {
            if ( this_var_dim < this_tm_dim )  /* Gobble some */
                {
                num_to_store = (this_elem_size * ( this_var_dim ) )/sizeof (WORD);
                num_to_gobble = num_words - num_to_store;
                }
            else    /* Save all the tm data */
                {
                num_to_store  = num_words;
                num_to_gobble = 0;
                }
            if (using_sim)
                TM_GET_DATA ( tm, PROC_MEM_DATA, dst, num_to_store );
            else
                tc_dma ( dst, src, num_to_store, swap_flag );
            }

        /* Gobble the amount of data specified. This is always due to the
        *  Cadence variable being dimensioned too low
        */
        if ( num_to_gobble != 0 )
            {
            KEEP_FIRST_BAD_STS( *status, TM_NOT_ENOUGH_DIMENSIONS );
            for ( i = 0; i < num_to_gobble; i++ )
                {
                if (using_sim)
                    TM_GET_DATA ( tm, PROC_MEM_DATA, &junk, 1 );
                else
                    tc_dma ( &junk, src, 1 );
                }
            }
        
        bytes_read = num_words * sizeof(WORD);
        }
    /* Otherwise, take a step down the dimension array and recursively call
     * this function
     */
    else
        {
        /* Get the memory hop size for this element.  The hop size is the number
         * of WORDS that we hop in memory for each data read. We get this by
         * getting the multiplicative sum of all the dimensions below this one.
         * If one of the dimensions is 0 (scalar), make it a 1
         */
        this_memory_hop = this_elem_size / sizeof(WORD);
        for ( i = 1; i < var_dims->num_dims; i++ )
            {
            if ( var_dims->dims[i] != 0 )
                {
                this_memory_hop *= var_dims->dims[i];
                }
            }

        /* Bump the dimension arrays 1 dimension down */
        new_var_dims.elem_size = this_elem_size;
        new_var_dims.num_dims  = var_dims->num_dims - 1;
        new_var_dims.dims      = &(var_dims->dims[1]);

        new_tm_dims.elem_size = this_elem_size;
        new_tm_dims.num_dims  = tm_dims->num_dims - 1;
        new_tm_dims.dims      = &(tm_dims->dims[1]);

        /* Make the recursive call, using the hop distance per loop */
        for ( i = 0; i < this_var_dim; i++ )
            {
            /* If we have data to receive from the TM.  Else just skip the read. */
            if ( i < this_tm_dim )
                {
                bytes_read += read_tm_array_data ( using_sim ? (VOID *)tm : (VOID *)src, dst, gobble_data,
                                  &new_var_dims, &new_tm_dims, status, swap_flag );
                }
            dst += this_memory_hop;

            /* If the tm returns more data than is requested, gobble it */
            if ( tm_var_dim_diff > 0 )
                {
                for ( i = 0; i < tm_var_dim_diff ; i++ )
                    {
                    bytes_read += read_tm_array_data ( using_sim ? (VOID *)tm : (VOID *)src, dst, DO_GOBBLE_DATA,
                                      &new_var_dims, &new_tm_dims, status, swap_flag );
                    }
                }
            }
        }
    return bytes_read;
    }







