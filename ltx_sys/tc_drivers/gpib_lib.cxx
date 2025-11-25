/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1985, LTX Corporation
 *
 *
 *  gpib_lib.c - GPIB library functions
 *
 *
 *  Revision History:
 *
 *  02-12-04    son     Alignment project: removed TCOS-related codes
 *  02-04-05    phud    Added CAST_OK to GPIB_REGS pointer conversions.
 *  00-09-20    jjl     Changed gp_get_string() case COUNT_BYTES to release hold-off
 *                      so the controller will not drop the next character sent from
 *                      talking device when listening fro more the 255 bytes. See LTXun12449
 *  98-12-29    cheil   Put fix in for when BI is not detected but EOI is.
 *  96-10-01    ctucker added functions for tc based tm's to inteface with the gpib bus
 *  05-13-92    FLB     Made timeout messages in gp_get_byte and gp_put_byte 
 *                          conditional.
 *                      Changed gp_get_byte and gp_put_byte to not reset 
 *                          gpib_ds->gp_tout but to use it so that when one call
 *                          times out, future calls will be considered timed out upon
 *                          entry.
 *                          The dispatcher will now clear this flag so that the entire
 *                          action packet will time out much faster.
 *  12-06-91    HCM     ANSI Conversion
 *  12-17-90    AMM     Changed gp_get_string to return what was read before a
 *                          timeout instead of clearing it any time a timeout
 *                          occured.
*                      Removed CR-LF combination since it inteferes with
*                          certain instruments.
*  10-30-90    AMM     Deleted wait at the end of string_send since it is no longer
*                          needed.  This is because a handshake and a CR-LF are sent
*                          with END.
*  10-08-90    AMM     Changed gp_get_string so it clears buffer before a read and
*                          made functions stop when a timeout occurs.
*  09-28-90    AMM     Changed delay at the end of gp_send_string from 15ms to 2ms, this
*                          seems to be an acceptable delay found through tester
*                          experiments.  THE DRIVER DOES NOT WORK WITHOUT IT!
*  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
*                          Added tc_dbg_macros.h to include list
*  08-24-90    AMM     Modified gp_get_string EOS_CHARACTER routine, now it
*                          works in simulated and real modes.
*                      Added PATTERN match routine to gp_get_string.  The syntax
*                          hasn't been implemented yet.
*  08-23-90    AMM     Added conditional simulator code.
*  08-16-90    AMM     Changed global variables to GPIB_DATA_SPACE structure
*                          members.
*  04-17-90    FLB     Changed routines gp_put_byte and gp_get_byte from using hard 
*                          coded delay loop factor of 1000000.0 to using routine 
*                          tc_loops_to_wait to calculate the number of loops until timeout
 *                          so that the code will work at different processing speeds.
 *                      Changed routine gp_delay to simply call tc_ms_delay
 *                          so that the code will work at different processing speeds.
 *              ???     Original Code.
 */
#include  <stdio.h>
#include  <string.h>

#include "include/ltx_std.h"
#include "include/gpib.h"
#include "include/gpib_cmds.h"
#include "include/tc_dbg_macros.h"

#include "include/tc_setdbg.ph" 
#include "include/gpib_global_data.ph" 
#include "include/gpib_lib.ph"
#include "include/gpib_fct.ph"
#include "include/tc_delay.ph" 
#include "include/tc_resources.ph" 
#include "include/tc_timer_lib.ph" 
#include "include/tc_businit.ph"
#include "include/tc_pr.h"
#include "include/tmid.h"
#include "include/tc_main.ph"
#include "include/align.hxx"

extern BOOL using_sim;

/* #if ! defined( SUN_TCOS ) */ /* special simulator definitions */

static TEXT    gpib_sim_data[] = "Simulated Read Data." ;
static WORD    gpib_sim_index  = 0 ;

#define Next_GPIB_Byte          gpib_sim_data[gpib_sim_index++]
#define Last_GPIB_Byte          '.'
#define Reset_GPIB_Sim_Input    gpib_sim_index = 0

/* #endif */


#define GPIB_CMD_TIMEOUT .5

/**************************************************************
 *-f- BOOL    gp_wait_output_ready(void)
 *
 *   Function to wait until BO bit has been set in ISR0
 *   indicating that gpib chip is ready to accept next data byte
 *   in its output register.
 *
 *   It checks the system status flag tc_glb_err and aborts if it is not empty.
 *
 *   Checks for timeout and returns GPIB_STS_OK when BO available
 *   and GPIB_STS_BAD if a timeout occurs. Also sets gpib_ds->gp_tout
 *
 *   In simulator, skips over everything and returns TRUE.
 ***********************************************************
 */

static BOOL gp_wait_output_ready(INT t)
    {
    BOOL sts = GPIB_STS_OK;

    if( using_sim )
        return(sts);
    /* #if defined (SUN_TCOS) */

    /* Wait until BO true or timeout or tc_glb_err*/

    while (!(gp_regs->port.gp_rd.status_0 & BYTE_OUTPUT_READY))
        {
        if (tc_time_out(t))
            {
            gpib_ds->gp_tout = TRUE;
            sts = GPIB_STS_BAD;
            break;
            }
        else if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = TM_USER_GPIB;
                pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_OUTPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                }
            sts = GPIB_STS_BAD;
            break;
            }
        }/*end while*/

    /* #endif */ /* end TCOS and SUNT_COS */
    return(sts);
    }

/*-h- static BOOL gp_wait_input_ready(INT time, BYTE *isr0) 
 * 
 *       time  - time val generated from a start_tc_timer()
 *       *isr0 - pointer to a byte to read ISR0 status into
 *
 *       Read status from the ISR0 register
 *       Abort on timeout or tc_glb_err
 *       Return when BI bit set.
 */
static BOOL gp_wait_input_ready(INT time, BYTE *isr0)
    {
    BOOL sts = GPIB_STS_OK;
    FAST BYTE status;
    
    if( using_sim )
        return(sts);
    /* #if defined (SUN_TCOS) */
    
    /* Wait until BO true or timeout or tc_glb_err*/
    do
        {
        status = gp_regs->port.gp_rd.status_0;
    
        if (tc_time_out(time))
            {
            gpib_ds->gp_tout = TRUE;
            sts = GPIB_STS_BAD;
            break;
            }
        else if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = TM_USER_GPIB;
                pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                }
            sts = GPIB_STS_BAD;
            break;
            }
        } while (!((*isr0 = status) & BYTE_INPUT_READY));/*end while*/

    /* #endif */ /* end TCOS and SUNT_COS */
    return(sts);
    }


/*-h- void gp_wait_for_cic(void) 
 * 
 *       wait for the controller to become a controller-in-charge(CIC)
 *       this is necessary after taking control(TCA) coming from standby(GTS)
 * 
 */
static void gp_wait_for_cic(void)
    {
    /* #if defined (SUN_TCOS) */
    if( using_sim )
        return;

    int   t;

    /* wait for CIC */
    /* initialize appropriate timer*/
    t = start_tc_timer(gpib_ds->gp_time);
    while (!(gp_regs->port.gp_rd.addr & CIC))
        {
        if (tc_time_out(t))
            {
            gpib_ds->gp_tout = TRUE;
            break;
            }
        else if (evtc_is_resetting || tc_glb_err)
	    {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = TM_USER_GPIB; 
                pr (P_FILE, ">> User requested reset while waiting for tm %s CIC!\n", tmid_to_tmname(hanging_tm));
                }
            break; //break on reset
	    }
        }
    stop_tc_timer(t);
    /* #endif */ /* end TCOS and SUNT_COS */
    }    

/*********************************************************************
 *                     DATA TRANSFER ROUTINES                        *
 *********************************************************************
 */

/*-f- BYTE gp_put_byte ( data )
 *
 *          BYTE data           - data to be sent
 *
 *  This function will send one byte of data to the data_out register of 
 *  the TMS9914A write register.
 *
 *  It calls gp_wait_output_ready to:
 *    Check the status register to see when it is ready to output a byte.
 *   It checks the system status flag tc_glb_err and aborts if it is not empty.
 *   If the gpib times out, the global gp_tout is set.
 */

BYTE gp_put_byte (BYTE data, BOOL eoi)
    {
    BYTE status = GPIB_STS_OK;
    BOOL is_err;
    
    /* #if defined (SUN_TCOS) */
    if( !using_sim )
        {
    int time;

    /* initialize appropriate timer*/
    time = start_tc_timer(gpib_ds->gp_time);

    if(eoi)
        gp_command (FEOI);
    gp_regs->port.gp_wr.out = data;

    is_err = gp_wait_output_ready(time);
    if (is_err)
        {
        status = GPIB_STS_BAD;
#ifdef DEBUG_ON        
        if(debug_gpib && gpib_ds->gp_tout)  
            pr (P_LOG,"TIMEOUT: gp_put_byte(0x%x) (%c)\n",data,data);       
        else
            pr (P_LOG,"ERROR: tc_glb_err out of gp_wait_output_ready()\n");
#endif        
        }
    
    stop_tc_timer(time);
        }
    
    /* #else */ /* If simulator */
    else
        gp_regs->port.gp_wr.out = data;     
    /* #endif */
    
    return status;
    }
    
/*-h- BYTE gp_get_byte ( flag )
 * 
 *    Get byte -- returns data byte and sets flag YES if end of
 *    string.  It checks the system status flag and aborts if it is
 *    not empty.  Timeout either by countdown sets the global gp_tout.
 *    If the system status flag is set, the routine aborts.
 */

BYTE gp_get_byte (BOOL *flag)
    {
    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
    FAST BYTE status ;
    WORD data=0;

    int t;

    t = start_tc_timer(gpib_ds->gp_time);

    *flag = FALSE;
    for (status = gp_regs->port.gp_rd.status_0;
         !(status & (BYTE_INPUT_READY | END_OF_STRING));
         status = gp_regs->port.gp_rd.status_0)
        {
        if (tc_time_out(t))
            {
            gpib_ds->gp_tout = TRUE;
            break;
            }
        else if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = TM_USER_GPIB;
                pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                }
            break;
            }
        }
    
    if (status & BYTE_INPUT_READY || status & END_OF_STRING)
        {
        if(status & END_OF_STRING)
            *flag = TRUE;
        data=gp_regs->port.gp_rd.in;
        }

    stop_tc_timer(t);

#ifdef DEBUG_ON    
    if(debug_gpib && gpib_ds->gp_tout)  
	    pr (P_LOG,"TIMEOUT: gp_get_byte\n");
#endif    

    return(data);
        }
	
    /* #else */	/* SIM */
    else
        {
	*flag = FALSE;
	gp_regs->port.gp_rd.in = Next_GPIB_Byte ;
	if (gp_regs->port.gp_rd.in == Last_GPIB_Byte)
	    {
	    *flag = TRUE;                        
	    Reset_GPIB_Sim_Input ;
	    }
	return(gp_regs->port.gp_rd.in);
        }
        /* #endif */
    }


/*-h- VOID gp_send_string ()
 *  
 *  GPIB send data string.  Checks for gp_tout and for system status.
 */

VOID gp_send_string ( BYTE status )
    {
    FAST STRING *str = NULL;
    FAST LWORD n ;
    LWORD       data_len  = 0 ;
    TEXT        *data_ptr = NULL ;
    BOOL        str_flag  = TRUE;
    WORD        flag;


    flag = *gp_ap++;

    if ( GP_BIN_TALK == flag )
      {
        flag     = *gp_ap++;
        str_flag = FALSE;
      }

/* String/binary passed by reference --- REFERENCE (1) */
                             
    if ( flag )
        {
        if ( TRUE == str_flag )
            {
            /* #ifdef SUN_TCOS */
            if( !using_sim )
                {
            /* string talk... */
                str = (STRING *)alignGetLong( gp_ap );
                }
            /* #else */
            else
                {
                str = (STRING *)( *( LWORD *)gp_ap ) ;
                }
            /* #endif */
            gp_ap += 2 ;
            }
        else
            {
            /* binary talk... */
            data_len = *(LWORD *)gp_ap ;
            gp_ap   += 2 ;

            /* #if defined (SUN_TCOS) */
            if( !using_sim )
                {
                data_ptr = (TEXT *)alignGetLong( (LWORD *)gp_ap ) ;
                }
            /* #else */
            else
                {
                data_ptr = (TEXT *)( *( LWORD *)gp_ap ) ;
                }
            /* #endif */
            gp_ap   += 2 ;
            }
        }

/* String/binary in action packet --- IMMEDIATE (0) */

    else
        {
        if ( TRUE == str_flag )
            {
            /* string talk... */
            str = (STRING *)gp_ap ;
            gp_ap += ( str->maxlen + 1 )/2 + 1 ;
            }
        else
            {
            /* binary talk... */
            data_len = *(LWORD *)gp_ap ;
            gp_ap   += 2 ;

            data_ptr = (TEXT *)gp_ap;
            gp_ap   += data_len;
            }
        }

    /* CHK - jrm / * gp_wait_output_ready();*/
    
    if ( TRUE == str_flag )
        {
        /* With END */
        if (*gp_ap++)
            {
            for(n = 0 ; n < str->len - 1 ; n++)
                {
            if (GPIB_STS_OK == status) status = gp_put_byte ( str->txt[n],FALSE ) ;
                if(evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
		    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_OUTPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    return;
		    }
                }

            /* need to send last character with EOI enabled*/
        if (GPIB_STS_OK == status) status = gp_put_byte ( str->txt[n],TRUE ) ;

            }
        /* Without END */
        else
            {
            for(n = 0 ; n < str->len ; n++)
                {
                if (GPIB_STS_OK == status) status = gp_put_byte ( str->txt[n], FALSE) ;
                if(evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
		    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_OUTPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    return;
		    }
                }    
            }
        }
    else
        {
        /* With END */
        if (*gp_ap++)
            {
            if (data_len > 0)
                {
                for (n = 0 ; n < (data_len - 1) ; n++, data_ptr++)
                    {
                    if (GPIB_STS_OK == status) status = gp_put_byte ( *data_ptr,FALSE ) ;
                    if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
		        {
                        if (evtc_is_resetting && hanging_tm < 0)
                            {
                            hanging_tm = TM_USER_GPIB;
                            pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_OUTPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                            }
                        return;
			} 
                    }

                /* need to send last character with EOI enabled*/
                if (GPIB_STS_OK == status) status = gp_put_byte ( *data_ptr,TRUE ) ;

                }
            }
        /* Without END */
        else
            {
            for (n = 0 ; n < data_len ; n++, data_ptr++)
                {
                if (GPIB_STS_OK == status) status = gp_put_byte ( *data_ptr, FALSE) ;
                if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
		    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_OUTPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    return;
		    }
                }    
            }
        }
	return ;	
	}


/*-h- BOOL gp_get_string (BYTE status)
 *
 *  GPIB get data string.
 */

BOOL gp_get_string ( BYTE status ) 

    {

    FAST STRING *str, *search ;
    FAST BYTE   search_index;
    FAST LWORD n = 0;
         BOOL  eoi_flag ;
         BOOL  flag ;
         BYTE  ch ;
         BYTE  eos_char ;
    FAST WORD  count ;
         LWORD  lcount ;
         TEXT  *bin_data_ptr ;
         LWORD *lw_ptr ;
         BOOL   bin_unlisten_flag = TRUE;

    
    gpib_ds->gp_last_data = GP_STR_BUF ;

    str = &gpib_ds->gp_buffer ;  
    strcpy( str->txt, "" ) ;   /*   clear out string buffer */
    str->len = str->maxlen = 0 ;
    switch ( *gp_ap++ )
        {
        case DEFAULT  :
        case EOI_FLAG :
            {
            for ( n = 0, eoi_flag = FALSE ; 
                  n < MAX_STR_LEN-1  &&  eoi_flag == FALSE 
                  && gpib_ds->gp_tout == NO ; n++ )
                {
                if (GPIB_STS_OK == status)  str->txt[n] = gp_get_byte ( &eoi_flag ) ;
                if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
                    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    n--;
                    break;
                    }
                else if (eoi_flag == FALSE)/* if we haven't rcv'd the eoi then RHDF to get next char */
                   gp_command( RHDF ); 
                
                }
            if ((eoi_flag == FALSE)&& !(evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout))
                {
                /* if we haven't rcv'd the eoi w/o err/tout yet, get the final char and no RHDF */
                if (GPIB_STS_OK == status)  str->txt[n++] = gp_get_byte ( &eoi_flag ) ;
                }

            str->maxlen =str->len = (BYTE)n ;
            break ;
            }
        case EOS_CHARACTER :
            {
            /* #ifdef SUN_TCOS */
            if( !using_sim )
                {
                search = (STRING *)alignGetLong( gp_ap );
                }
            /* #else */
            else
                {
                search = ( STRING *)( *( LWORD *)gp_ap ) ;
                }
            /* #endif */
            gp_ap += 2 ;
            eos_char = search->txt[0] ;

            for ( n = 0, flag = NO ; 
                  n < MAX_STR_LEN-1  &&  flag == NO
                  && gpib_ds->gp_tout == NO ; n++ )
                {
                if (GPIB_STS_OK == status)    ch = gp_get_byte ( &eoi_flag ) ;
                str->txt[n] = ch ;
                if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
                    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    flag = YES;
                    n--;
                    }
                else if (ch == eos_char )
                    flag = YES;
                else
                   gp_command( RHDF ); 
                }
            if (flag == NO)/* if we haven't rcv'd the char(or err/tout) were looking for yet
                            * get the final char and no RHDF */
                {
                if (GPIB_STS_OK == status)  str->txt[n++] = gp_get_byte ( &eoi_flag ) ;
                else                        str->txt[n++] = ' ';
                }
            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                {
                Reset_GPIB_Sim_Input ;
                }
            /* #endif */
            str->maxlen = str->len = (BYTE)n;
            break ;
            }
        case COUNT_BYTES :
            {
            count = *gp_ap++ ;
            count = (count < MAX_STR_LEN ? count : MAX_STR_LEN);
            for ( n = 0 ; n < (count - 1) && gpib_ds->gp_tout == NO ; n++ )
                {
                if (GPIB_STS_OK == status)  str->txt[n] = gp_get_byte ( &eoi_flag ) ;
                gp_command( RHDF );
                if (gpib_ds->gp_tout || evtc_is_resetting || tc_glb_err)
		    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    break;
		    }
                }
            /* accept the last byte in this pass */
            if (GPIB_STS_OK == status)  str->txt[n++] = gp_get_byte ( &eoi_flag ) ;
            else                        str->txt[n++] = ' ';

            /* #if	! defined( SUN_TCOS ) */
            if( using_sim )
                {
                Reset_GPIB_Sim_Input ;
                }
            /* #endif */
            str->maxlen = str->len = (BYTE)n ;
            break ;
            }
        case PATTERN :
            {
            /* #ifdef SUN_TCOS */
            if( !using_sim )
                {
                search = (STRING *)alignGetLong( gp_ap );
                }
            /* #else */
            else
                {
                search = ( STRING *)( *( LWORD *)gp_ap ) ;
                }
            /* #endif */
            gp_ap += 2 ;
            for ( search_index = 0, n = 0, flag = NO ; 
                  n < MAX_STR_LEN  &&  flag == NO
                  && gpib_ds->gp_tout == NO ; n++ )
                {
                if (GPIB_STS_OK == status)  ch = gp_get_byte ( &eoi_flag ) ;
                str->txt[n] = ch ;
                if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
                    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = TM_USER_GPIB;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    flag = YES;
                    n--;
                    }
                else if (ch == search->txt[search_index] )
                        {
                        search_index++ ;
                        if( search_index == search->len )
                            flag = YES ;
                        }
                     else
                        search_index = 0 ;
                }
            /* #if	! defined( SUN_TCOS ) */
            if( using_sim )
                {
                Reset_GPIB_Sim_Input ;
                }
            /* #endif */
            str->maxlen = str->len = (BYTE)n ;
            break ;
            }

/*****************************************************************************/
        case BIN_COUNT_BYTES:
            {
            lcount = *(LWORD *)gp_ap ;
            gp_ap += 2 ;

            bin_unlisten_flag = *gp_ap++;

            /* Size must be even...
             */
            if (TRUE == gp_bin_buffer_alloc_ok( (lcount + 1) & (LWORD) ~1))
                {
                /* LED requires data in buffer to be in the format: 
                 * LWORD length, TEXT data1, TEXT data2, ... , TEXT data_end
                 */ 
                bin_data_ptr          = Gpib_Bin_Dat_Buf_Ptr + sizeof(LWORD);
                lw_ptr                = (LWORD *) Gpib_Bin_Dat_Buf_Ptr;

                gpib_ds->gp_last_data = GP_BIN_BUF;
                }
            else
                {
                n = 1;
                break;
                }

            if (lcount > 0)
                {
                for (n = 0 ; n < (lcount - 1) && gpib_ds->gp_tout == NO ;
                     n++, bin_data_ptr++)
                    {
                    *bin_data_ptr = gp_get_byte ( &eoi_flag ) ;
                    gp_command( RHDF );
                    if (gpib_ds->gp_tout || evtc_is_resetting || tc_glb_err)
		        {
                        if (evtc_is_resetting && hanging_tm < 0)
                            {
                            hanging_tm = TM_USER_GPIB;
                            pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                            }
                        break;
		        }
                    }

                /* accept the last byte in this pass */
                *bin_data_ptr = gp_get_byte ( &eoi_flag ) ;
                }
            

            /* #if	! defined( TCOS ) & ! defined( SUN_TCOS ) */
            if( using_sim )
                {
                Reset_GPIB_Sim_Input ;
                }
            /* #endif */
            *lw_ptr = ++n ;
            break ;
            }

/*****************************************************************************/
        case BIN_EOS_CHARACTER:
            {
            /* #if defined (SUN_TCOS) */
            if( !using_sim )
                {
                search = (STRING *)alignGetLong( (LWORD *)gp_ap );
                }
            /* #else */
            else
                {
                search = (STRING *)( *( LWORD *)gp_ap ) ;
                }
            /* #endif */
            gp_ap   += 2 ;
            eos_char = search->txt[0] ;

            lcount   = *(LWORD *)gp_ap ;
            gp_ap   += 2 ;

            bin_unlisten_flag = *gp_ap++;

            /* Size must be even...
             */
            if (TRUE == gp_bin_buffer_alloc_ok( (lcount + 1) & (LWORD) ~1))
                {
                /* LED requires data in buffer to be in the format: 
                 * LWORD length, TEXT data1, TEXT data2, ... , TEXT data_end
                 */ 
                bin_data_ptr          = Gpib_Bin_Dat_Buf_Ptr + sizeof(LWORD);
                lw_ptr                = (LWORD *) Gpib_Bin_Dat_Buf_Ptr;

                gpib_ds->gp_last_data = GP_BIN_BUF;
                }
            else
                {
                n = 1;
                break;
                }

            if (lcount > 0)
                {
                for (n = 0, flag = NO ; 
                     n < (lcount - 1)  &&  flag == NO && gpib_ds->gp_tout == NO ; 
                     n++, bin_data_ptr++)
                    {
                    ch = gp_get_byte ( &eoi_flag ) ;
                    *bin_data_ptr = ch ;
                    if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
                        {
                        if (evtc_is_resetting && hanging_tm < 0)
                            {
                            hanging_tm = TM_USER_GPIB;
                            pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                            }
                        flag = YES;
                        n--;
                        bin_data_ptr--;
                        }
                    else if (ch == eos_char)
                        flag = YES;
                    else
                        gp_command( RHDF ); 
                    }

                if (flag == NO)/* if we haven't rcv'd the char(or err/tout) were looking for yet
                                * get the final char and no RHDF */
                    {
                    *bin_data_ptr = gp_get_byte ( &eoi_flag ) ;
                    n++ ;
                    }
                }

            /* #if	! defined( TCOS ) & ! defined( SUN_TCOS ) */
            if( using_sim )
                {
                Reset_GPIB_Sim_Input ;
                }
            /* #endif */
            *lw_ptr = n ;
            break ;
            }

/*****************************************************************************/
        case BIN_EOI_FLAG:
            {
            lcount = *(LWORD *)gp_ap ;
            gp_ap += 2 ;

            bin_unlisten_flag = *gp_ap++;

            /* Size must be even...
             */
            if (TRUE == gp_bin_buffer_alloc_ok( (lcount + 1) & (LWORD) ~1))
                {
                /* LED requires data in buffer to be in the format: 
                 * LWORD length, TEXT data1, TEXT data2, ... , TEXT data_end
                 */ 
                bin_data_ptr          = Gpib_Bin_Dat_Buf_Ptr + sizeof(LWORD);
                lw_ptr                = (LWORD *) Gpib_Bin_Dat_Buf_Ptr;

                gpib_ds->gp_last_data = GP_BIN_BUF;
                }
            else
                {
                n = 1;
                break;
                }

            if (lcount > 0)
                {
                for (n = 0, eoi_flag = FALSE ; 
                     n < (lcount - 1)  &&  eoi_flag == FALSE && gpib_ds->gp_tout == NO ; 
                     n++, bin_data_ptr++)
                    {
                    *bin_data_ptr = gp_get_byte ( &eoi_flag ) ;
                    if (evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout)
                        {
                        if (evtc_is_resetting && hanging_tm < 0)
                            {
                            hanging_tm = TM_USER_GPIB;
                            pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                            }
                        n--;
                        bin_data_ptr--;
                        break;
                        }
                    else if (eoi_flag == FALSE)/* if we haven't rcv'd the eoi then RHDF to get next char */
                        gp_command( RHDF );

                    }
                if ((eoi_flag == FALSE)&& !(evtc_is_resetting || tc_glb_err || gpib_ds->gp_tout))/* if we haven't rcv'd the eoi w/o err/tout yet, get the final char and no RHDF */
                    {
                    *bin_data_ptr = gp_get_byte ( &eoi_flag ) ;
                    n++;
                    }

                *lw_ptr = n ;
                break ;
                }
            }
        }

    if( gpib_ds->gp_tout == YES && n < 1 ) /*AMM*/
        {
        strcpy( str->txt, "" ) ;
        str->maxlen = str->len = 0 ;
        }
    return (bin_unlisten_flag);
    }


/*-p-
 *********************************************************************
 *                       COMMAND ROUTINES                            *
 *********************************************************************
 */

/*-f- VOID gp_command ( cmd )
 *
 *          BYTE cmd        - auxiliary command to send
 *
 *  Sends command to the auxiliary command register.
 */

VOID gp_command (BYTE cmd)
    {
    /* #if	defined( SUN_TCOS ) */
    if( using_sim )
        return ;
    gp_regs->port.gp_wr.aux_cmd = (WORD)cmd ;
    if ((glbif_flag == GLBIF_YES) && (cmd == TCA))
        gp_wait_for_cic();
    /* #endif */
    return ;
    }

    

/*-h- VOID gp_device ( mode, dev ) 
 *
 *      BYTE mode       - mode ; TALK or LISTEN
 *      BYTE dev        - device address
 *
 *  Sends talk or listen address over the bus.
 */       

VOID gp_device (BYTE mode,BYTE dev)
    {

    if ( mode == TALK )
        dev = ( dev & 0x1F ) | TAG ;/* Use definitions 0x40 ;*/
    else
        dev = ( dev & 0x1F ) | LAG ;/* Use definitions 0x20 ;*/

    gp_put_byte ( dev, FALSE ) ;

    return ;
    }


/*-h- VOID gp_delay ( n )
 *
 *      LCOUNT n        - number of mili-seconds to delay
 *
 *  This function will delay for n ms.
 */

VOID gp_delay (LCOUNT n)
    {
    tc_ms_delay ( n ) ;
    }
/* aws_gpib.c */

FLOAT to = 10.0;



/* set the address of the gpib registers */
VOID set_gpib_reg (WORD /*head*/)
	{
    DEV_ENT *gpib;
	GPIB_REGS *mvme300;
    gpib = &(resources.restab[TM_USER_GPIB]);	
    mvme300 =(CAST_OK GPIB_REGS *)gpib->base.bptr;
    /* #if	defined( SUN_TCOS ) */
    if( !using_sim )
        {
        if (glbif_flag == GLBIF_YES)
            {
            gp_regs = (CAST_OK GPIB_REGS *)GLBIF_GPIB0_BASE_SUN_TCOS;
            }
        else
            gp_regs = (CAST_OK GPIB_REGS *) (gpib->base.bptr) ;
        }
    /* #endif */
    else
        gp_regs = (CAST_OK GPIB_REGS *) (gpib->base.bptr) ;
    }


INT spoll (WORD addr, TEXT *spb)
{
    BYTE status = GPIB_STS_OK;
    BOOL eoi_flag;
    FLOAT save_to = gpib_ds->gp_time;

    gpib_ds->gp_time = GPIB_CMD_TIMEOUT;
    gpib_ds->gp_tout=NO;

    if (GPIB_STS_OK == status) status = gp_put_byte (UNL, FALSE);		
    if (GPIB_STS_OK == status) status = gp_put_byte (UNT, FALSE);		
    if (GPIB_STS_OK == status) status = gp_put_byte (SPE, FALSE);		
    if (GPIB_STS_OK == status) gp_command (LON);

    if (GPIB_STS_OK == status) gp_device (TALK, addr);
    if (GPIB_STS_OK == status) gp_command (GTS);

    *spb=gp_get_byte (&eoi_flag);
    if (GPIB_STS_OK == status) gp_command(LONC);
    if (GPIB_STS_OK == status) gp_command(TCA);

    if (GPIB_STS_OK == status) status = gp_put_byte (SPD, FALSE);		
    if (GPIB_STS_OK == status) status = gp_put_byte (UNL, FALSE);		
    if (GPIB_STS_OK == status) status = gp_put_byte (UNT, FALSE);		

    gpib_ds->gp_time = save_to;

    return (gpib_ds->gp_tout == TRUE) ? GPIB_STS_BAD : GPIB_STS_OK;
}

