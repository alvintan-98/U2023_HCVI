/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1986, LTX Corporation, Westwood, MA.
 */

/*
 *  tc_rdd.c  --  Read data from TMs.
 *
 *  Revision History:
 * 
 *  01-03-19    dlr     Added rd_txt case for rd_n_dim_packed_array. 
 *  11-16-91    FLB     Changed type of dst argument to read_data from DATA_PTR to
 *                          (VOID *) to make argument passing easier.  Changed name
 *                          from dst to dest to make change more transparent to the code.
 *  10-18-91    FLB     Converted code to be ANSI compliant.
 *  11-05-90    FLB     Modified read_data to check the 'tc_based' field first so 
 *                          that the proper routine is called for multiple tc_bsaed 
 *                          TMs.  The TM driver is expected to handle this as if its
 *                          a single TM.
 *  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  06-07-89    FLB     Added includes of head_util.h and tm_types.h since rrt.h
 *                          now requires them.
 *                      Altered the call to the TM's get_data routine for TC-based
 *                          TMs such that the TM's DEV_ENT pointer is now passed as
 *                          is now expected.
 *  08-02-88    Sumi    Changed IMPORT res_tab [] to *res_tab.
 *  07-25-88    Sumi    Fixed readback of sets from TC-based TMs.
 */
#include <stdio.h>
#include "include/intp.h"
#include "include/saps.h"

#include "include/tc_util.h"
#include "include/tm_data.ph"
#include "include/tc_pr.h"

/* Global Imports
extern                 COUNT           get_tmid();
 */


/*-h- LWORD read_data_new ( FAST DEV_ENT *tm, VOID *dest, LWORD dlen,
 *               WORD flags, TM_READ_ADDL_ARGS *addl_args, WORD swap_flag ) 
 * 
 *       *tm         -  tm entry in resource table  
 *       *dest       -  destination address         
 *       dlen        -  destination size in bytes   
 *       flags       -  read flags which specify the mode of reading
 *       *addl_args  -  Additional args to this function, depending upon flags
 *       swap_flag   - If endian swapping is needed, type to use (saps.h)
 * 
 *  Data of the type specified by the read flags is read from the
 *  specified tm into the destination area.  Up to (dlen) bytes are 
 *  read.  Returns the number of bytes put into the destination area.
 *  
 *  NOTE:  This routine calls other subroutines to read data from
 *         non-tc-based tms.  This was done to divide the TCOS and
 *         Simulator codes efficiently.
 */
LWORD read_data_new ( FAST DEV_ENT *tm, VOID *dest, LWORD dlen,
              WORD flags, TM_READ_ADDL_ARGS *addl_args, WORD swap_flag )
    {
    DATA_PTR     src ;
    DATA_PTR     dst ;
    FAST LWORD   len ;
    FAST STRING *str ;
    FAST LWORD   elem_size ;
    FAST WORD   *wptr;
    FAST LWORD  *end ;
    WORD         junk  = 0 ;
    LCOUNT       ct ;
    FAST LCOUNT  n ;
    FAST LCOUNT slen ;
    LWORD temp;
    
    dst.bptr = (BYTE *)dest ;

#ifdef DEBUG_ON
        /* Debug messages. */
    COUNT        tmid ;
    if (debug_rdd)
        {
        tmid = get_tmid (tm) ;
        pr (P_LOG,"Read data from %s (tmid = %d): \n", tmid_to_tmname (tmid), tmid) ;
        pr (P_LOG,"\tdata type:  %s (flags = 0x%04x)\n", rd_txt (flags), flags) ;
        pr (P_LOG,"\tdst addr :  %0*p\n", (2 + int((sizeof(void*)<<1))), dst.bptr) ;  //32_to_64_porting
        pr (P_LOG,"\tdst size :  %ld\n", dlen) ;
        }
#endif

/* --- Non-TC-based TM ---
 *
 * Call other routines to read data.
 */
    if (!tm->tc_based)
        {
        if (tm->multiple)
            return (0) ;
        else 
            return (rd_single_tm_new (tm, dst.bptr, dlen, flags, addl_args, swap_flag)) ;
        }

/* --- TC-based TM ---
 *
 * Call the "get_data" routine in the resource table which returns a pointer to
 * the data.  The first lword of the data is always the data length in bytes.
 */
    if (!(*( src.lptr = (*(tm->get_data)) (tm) )))
        {
#ifdef DEBUG_ON
        if (debug_rdd)
            pr (P_LOG,"\tTM had no data!\n") ;
#endif
        return (0) ;
        }

    switch (flags)
        {

/* Strings.  The first lword, which is the data length, is ignored.  The next word
 * of the data contains the two string length fields, (maxlen) and (len).  (Maxlen)
 * is ignored (masked off).
 */
        case RD_STRING:
            src.lptr++ ;    /* increment past data length */
            str = (STRING *)dst.bptr ;

            if ((str->len = *src.wptr++ & 0xff) > str->maxlen)
                str->len = str->maxlen ;

            cpw (str->len, src.wptr, (WORD *)str->txt) ;
            return ((str->len + 3) & WORD_ALLIGN) ;

/* Patterns.  The first two lwords are the pattern header length and the pattern data
 * length in bytes, respectively.  These two fields are included in the pattern.
 */
        case RD_PATTERN:
            if ((len = src.lptr[0] + src.lptr[1]) > dlen)
                len = dlen ;

            cpw (len, src.wptr, dst.wptr) ;
            return (len) ;

/* Sets.  Sets are right-justified so that the upper bits are truncated or filled
 * if necessary.  The set is first cleared.
 */
        case RD_SET:
            clear_word (dst.wptr, dlen/sizeof(WORD)) ;

            if ((len = *src.lptr++) > dlen)
                {
                src.bptr += (len - dlen) ;
                len = dlen ;
                }
            else if (dlen > len)
                dst.bptr += (dlen - len) ;

            cpw (len, src.wptr, dst.wptr) ;
            return (len) ;

        case RD_EXTM_SPARSE_ARRAY:
            if (*src.lptr == 2)
                {/* This is a special case for a boolean value that is to be copied to the array */
                len = *src.lptr++ ;
                
                for (ct = 0 ; ct < dlen ; dst.wptr++, ct+=2)
                    cpw (len, src.wptr, dst.wptr) ;
                
                return (len) ;
                }
            
            slen = *src.lptr++ ;    /* increment past data length */
            
            /* Read in the element size in bytes and convert to words.
            */
            elem_size = *src.lptr++ / sizeof(WORD) ;

            /* Convert the source length into word-size, decrementing it for
            * the first word read (the element size).  Calculate the end of
            * of the destination area.
            */
            slen = slen/sizeof(WORD) - 2 ;

            dlen /= sizeof(WORD);

            end  = (LWORD *)(dst.wptr + dlen );

            /* For each element, the index is read in and shifted by the
            * element size to determine the offset into the array.
            */
            for (ct = 0 ; slen > 0 ; slen -= (elem_size + 2))
                {
                // Read a lword value from the buf
                temp = *src.lptr++;
                wptr = dst.wptr + (temp * elem_size) ;

                /* no copy if the size is full */
                if (wptr >= (WORD *) end)
                    break;
                
                if ((LWORD *)(wptr + elem_size) <= end)
                    {
                    for (n = elem_size ; n ; n--, ct++)
                        {
                        *wptr++ = *src.wptr++ ;
                        }
                    }
                else  /* wptr < end < (wptr + elem_size) */
                    {
                    /* the principle is that if more data in the driver buffer than reuired, data will be truncated */
                    /* the following code seems wrong, it should copy the truncated data and advance the pointer */
                    /* but since it has been this way for a long time, so no change; otherwise current application */
                    /* may be broken. */
                    // continue; /* even so no change, still no need to do anything here */
					break;
                    for (n = elem_size ; n ; n--, ct++)
						{
                        junk |= *src.wptr++ ; /* The '|' is necessary to fool the MicroTec optomizer. */
						}
                    }
                }

            return (dlen) ;

        case RD_HTML_STATUS:
	  /* 10/25/02 RJN. This used to return zero if len>dlen.
           * changed to send back len in either case so we could
           * send back status of TC_HTML_STATUS_TOO_BIG along with 
           * the status buffer size to the editor. It will then get a 
           * buffer large enough and request the status again.
	   */
           
            if ((len = *src.lptr++) > dlen)
                return (len) ;
            else
                cpw (len, src.wptr, dst.wptr) ;
            return (len) ;

/* All other types.  The first lword is the data length, which is
 * not included in the data.
 */

        default:
            if ((len = *src.lptr++) > dlen)
                len = dlen ;

            cpw (len, src.wptr, dst.wptr) ;
            return (len) ;
        }
    }
            


