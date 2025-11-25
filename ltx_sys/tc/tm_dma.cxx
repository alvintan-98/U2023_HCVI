/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 */

/*
 *  tm_dma.c    ---     DMA Routines.
 *
 *  Revision History:
 *
 *  04-01-02    phud    Added CAST_OK to a bunch of pointer conversions
 *                      from hardcoded addresses
 *  08/03/92    pk      bint3, bint6, err must be volatile !!!!
 *  10-28-91    FLB     Converted code to be ANSI compliant.
 *  02-13-89    FLB     Moved the check for lenght of 1 from before the
 *                          check if DMA is turned of to after because the
 *                          decrementing of len was causing the non-dma transfers
 *                          to move 1 too few.  This change was made in both routines.
 */
#include <stdio.h>
#include <string.h>


#include "include/tc_setdbg.ph"
#include "include/tc_pr.h"
#include "include/saps.h"
#include "mtplib/bswap.h"  /* for byte swapping functionality */
#include <sys/types.h>

#define GLBIF_SEM_TEST      0xC1DE3000
#define GLBIF_XFR_LEN_MULT0 0xC1DE3004
#define GLBIF_XFR_LEN_MULT1 0xC1DE3008
#define GLBIF_XFR_TYPE      0xC1DE300C
#define GLBIF_LBIF_GO       0xC1DE3010
#define GLBIF_VME_ADDR      0xC1DE3014
#define GLBIF_MSTR_BLK_STS  0xC1DE301C

/*BIGGEST NUMBER OF WORDS LBIF CAN DMA IN ONE SHOT*/
static WORD lbif_biggest_dma_chunk = 0xFFFE; 

static VOID get_tm_data(WORD *dst, VOLATILE WORD *src, LWORD len, WORD swap_flag = 0);
static VOID send_tm_data(VOLATILE WORD *dst, WORD *src, LWORD len, WORD swap_flag = 0);

VOLATILE WORD	bus_exc[8];				//	fake exception handlers
		 LWORD	ic_enable = 0;

#define		spl2()			0
#define		_spl( c )		( c++ )

extern BOOL using_sim;

/*
 *  Data transfer between the TC and a TM via DMA is controlled 
 *  by the LBIF.  The process takes the following steps:
 *
 *      1.  Establish the TM address in the DMA controller by 
 *          transferring one word from the source to the destination 
 *          address explicitely.
 *
 *      2.  Establish the TC address in the DMA controller by writing 
 *          the TC address, shifted one bit to the right, to the DMA 
 *          Address register on the LBIF.
 *
 *      3.  Establish the data length by writing the two's complement
 *          of the total number of words to be transferred (including
 *          the word which was already transferred) to the DMA Counter
 *          register on the LBIF.
 *
 *      4.  Wait for either the DMA_DONE or DMA_ERROR interrupt,
 *          level 3 and 6 respectively, to be asserted to signal that
 *          the DMA process is done.
 *
 *  NOTE:   11/18/87  (Sumi) -- The dma transfer is controlled in
 *          hardware by a up-counter and hangs if the data length is 1.
 *          So instead of taking the two's complement of (len), (len)
 *          is predecremented and the one's complement is loaded
 *          into the count register which produces the same results.
 */

/*-h-  VOID get_tm_data(WORD *dst, WORD *src, LWORD len, WORD swap_flag)
 * 
 *      WORD *dst - buffer to hold data 
 *      WORD *src - tm address the lbif automaticaly increments this
 *      address.
 *      LWORD len - length of data to be transferred 
 *                  in words (2 BITES)
 *      WORD swap_flag - whether or not to swap data on the fly
 * 
 *      get_tm_data copies data from the lbif to the buffer dst.
 *
 */

VOID get_tm_data(WORD *dst, VOLATILE WORD *src, LWORD len, WORD swap_flag)
	{
	LCOUNT	num;

        WORD wval;
        switch (swap_flag)
            {
            case 0: /* no byte swapping needed */
            /* case VD_SWAP_16: */
                for( num = len; num; num-- )
                    *dst++ = *src;
                break;
            case VD_SWAP_8:
                for( num = len; num; num-- )
                    {
                    wval = *src;
                    *dst++ = AP_SWAPSTR(wval);
                    }
                break;
            case VD_SWAP_32:
                for ( num = len / 2; num ; num-- )
                    {
                    *(dst + 1) = *src;
                    *dst = *src;
                    dst += 2;
                    }
                break;
            case VD_SWAP_64:
                for ( num = len / 4; num ; num-- )
                    {
                    *(dst + 3) = *src;
                    *(dst + 2) = *src;
                    *(dst + 1) = *src;
                    *dst =  *src;
                    }
                break;
            default:
                fprintf(stderr, "Envision error: in get_tm_data(): invalid byte swapping type specified (%d)\n", swap_flag);
                break;
            }
	}
	
/*-h- VOID send_tm_data (dst, src, len, swap_flag) 
 * 
 *      WORD   *dst    - tm address (not incremented)
 *      WORD   *src    - source data address
 *      LWORD   len    - length of data to be transferred 
 *                       in words
 *      WORD swap_flag - whether or not to swap bytes for data to be sent to tm 
 * 
 *      Send_tm_data copies data to the TM from the source
 *      in a fast loop. 
 */
VOID send_tm_data(VOLATILE WORD *dst, WORD *src, LWORD len, WORD swap_flag)
	{
	LCOUNT	num;
        WORD   junk;

        switch (swap_flag)
            {
            case 0:  /* no byte swapping needed */
	    /* case VD_SWAP_16: */
                for( num = len; num; num-- )
                    *dst = *src++;
                break;
            case VD_SWAP_8:
                for ( num = len; num; num-- )
                    {
                    *dst = AP_SWAPSTR(*src); // Can't use src++ in macro SWAPS; it will be modified
                    src++;
                    }
                break;
            case VD_SWAP_32:
                for ( num = len / 2; num ; num-- )
                    {
                    *dst = *(src + 1);
                    *dst = *src;
                    src += 2;
                    }
                break;
            case VD_SWAP_64:
                for ( num = len / 4; num ; num-- )
                    {
                    *dst = *(src + 3);
                    *dst = *(src + 2);
                    *dst = *(src + 1);
                    *dst = *src;
                    src += 4;
                    }
                break;
            default:
                fprintf(stderr, "Envision error: in send_tm_data(): invalid byte swapping type specified (%d)\n", swap_flag);
                for( num = len; num; num-- )
                    junk = *src++;
                break;
            }
	}

VOID tm_dma(VOLATILE WORD *dst, WORD *src, LWORD len, WORD swap_flag)
    {
    if (using_sim) //simulator version
        return;
                
    if (len==0)
        return;

    /*if debug_no_dma is set in sys_pwr_up send bytes using progrmed io*/
    if(debug_no_dma) /* this is currently always the case */
        {
        send_tm_data(dst, src, len, swap_flag);
        return;
        }
    }


VOID tc_dma(WORD *dst, VOLATILE WORD *src, LWORD len, WORD swap_flag)
    {
    if (using_sim) //simulator version
        return;
            
    if(len==0)
        return;

    /* 06-10-2005, phu: debug_no_dma is always set to true */
    /*if debug_no_dma is set in sys_pwr_up send bytes using progrmed io*/
    if(debug_no_dma)
        {
        get_tm_data(dst, src, len, swap_flag);
        return;
        }
    }

