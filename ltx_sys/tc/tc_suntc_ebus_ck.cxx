
/*
 *        This source file is property of LTX Corporation
 *
 *           Copyright 1988, LTX Corporation
 *
 * file:      tc_suntc_ebus_ck.c
 *
 * date:      02/09/12   Created (from service/bus_check.c) to support SunTC                               
 * author:    D. Ruhl
 *
 * function:  This program contains the functions to test the Fusion EBUS / TM 
 *            communication for Suntc based tester            
 *         
 *
 *  Revision History:
 *  
 */
#include <stdio.h>
#include <stdarg.h>

#include "include/tc_init.ph"
#include <sys/types.h>


BOOL   details = YES;
BOOL DATAVIEW = FALSE;

#define INT_TM_CMD  (0xC00006)          /* tm internal cmd address  */
#define INT_TM_STA  (0xC0000A)          /* tm internal sts address  */
#define INT_TM_HND  (0xC00004)          /* tm internal hs address   */

/*********/
#define CRATE_OFFSET  (0x2000)          /* crate offset  */
#define TM_OFFSET  (0x200)              /* tm offset  */

/************/
#define TM_DMA_CTR  (0x1A)              /* address counter offset  */
#define TM_RESET    (0x08)              /* reset address offset    */

#define NOT_NMI_BIT 0xFFFB              /* mask to ignore bit 2    */
#define GLBIF_IGNORE_BIT 0xFDFF         /* mask to ignore bit 9    */

 
extern WORD glbif_flag;

 LWORD   failed_n = 0;
 BOOL    failed_t;
 BOOL    loop = 0;


/*-h- TEXT *dataview_in ()
*
*   Get a character string from the DNIF input window
*
*   Returns a pointer to the first character of the string
*/


/*-h- BOOL show_s_r (WORD stim, WORD resp)
 *
 */
BOOL show_s_r 
(
WORD stim,
WORD resp
)
{
	BOOL    match;

	match = ( stim == resp );

	if ( ! ( details || failed_t || match ) )
		{
				if (DATAVIEW)
		dataview_out(" ***\n");
			else
			printf (" ***\n");
		failed_t = YES;
		}

	if ( details || ( ! match ) )
		{
				if (DATAVIEW)
		dataview_out("  S.. %4x   R.. %4x", stim, resp );
			else
			printf ("  S.. %4x   R.. %4x", stim, resp );
		}
	if ( ! match )
		{
				if (DATAVIEW)
		dataview_out("    **FAIL** \n");
			else
			printf ("    **FAIL** \n");
		}
	else if ( details )
		{
				if (DATAVIEW)
		dataview_out("    PASSED\n");

			else
			printf ("    PASSED\n");
		}

	return( match );
}


