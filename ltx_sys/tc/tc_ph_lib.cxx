/*
 *  This source file is the property of LTX Corporation.
 *              Copyright 1985, LTX Corporation.
 */
    
/*
 *  tc_ph_lib.c  --  PH Control test head and EEPROM Routines.
 */

/*
 *
 *  Revisions:
 *
 *  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
 *  04-19-02    son     Used TC_EEPROM_INIT_T struct instead of EE_INIT_DATA
 *                      int th_ee_init function, LTXun20600
 *  02-04-05    phud    Uncommented function call statements in default case of
 *                      tc_ph_cmd().
 *  01-28-00    dlr     Disabled TH Interrupts, due to conflict with GLBIF and Ultra AXMP NIC.
 *
 */

#include <stdio.h>

#include "include/tc_main.ph"
#include "include/pwrup.h"
#include "include/global_opcodes.h"
#include "include/ph_ops.h"
#include "include/tc_delay.ph"

#include "include/tc_ph_lib.ph"
#include <sys/types.h>


WORD            tc_ph_control_flag = PH_CONTROL_NO ;

TC_PH_CTRL_REG     tc_ph ;                                        /* PH registers    */
TC_PH_STATUS_T     tc_ph_status       = { 0, 0, 0 } ;

static WORD_ARR_BUFFER word_arr_buffer = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } ;
static EE_DATA_BUFFER  ee_data_buffer  = { 0, 0, 0, 0, 0, 0, 0, NULL } ;
static WORD_BUFFER     word_buffer     = { 0, 0 } ;
static INT_BUFFER      int_buffer      = { 0, 0 } ;
static STR_BUFFER      str_buffer      = { 0, 0, 0, 0 } ;

static LWORD tc_ph_eeprom_reg_addr = (LWORD)TH1_EEPROM_REG;

extern BOOL using_sim;

/*-h- VOID tc_ph_init ()
 *                 
 *  Initialize PH globals.
 *.....................................................................
 */

VOID tc_ph_init ( )
    {      
    if (!using_sim)
        tc_ph.eeprom       = tc_ph_eeprom_reg_addr + pVmeOffset ;
    else
        tc_ph.eeprom       = tc_ph_eeprom_reg_addr;
    return ;
    }


/*-h- VOID tc_ph_cmd ()
 *                 
 *  TC PH command dispatcher.
 *.....................................................................
 */

VOID tc_ph_cmd ( WORD cmd, WORD *data, COUNT len)
    {
    tc_ph_init ( );
    
    /* Dispatch to appropriate routine.
     */
    switch ( cmd )
        {
        case TH_EE_INIT:
            th_ee_init ( data, len) ;
            break;

        case TH_WR_EE_ADDR:
            th_wr_ee_addr ( data, len ) ;
            break;

        case PHEE_WR_SOCKET_ADAP:
            ee_wr_socket_adapter ( data, len ) ;
            break;

        case PHEE_WR_SWAP_BLOCK:
            ee_wr_swap_block ( data, len ) ;
            break;

        default:
            /* This is not really a dsp_msg command */ 
            /* gobble_data () ; */
            /* bad_command ( (DSP_HDR *)cmd ) ; */
            printf("Error: in tc_ph_cmd(), invalid command received: %d \n", (int) cmd);  
        } 
	    
    }


/*-h- VOID th_ee_init ()
 * 
 *  Initialize eeproms with given data.
 *.....................................................................
 */

VOID th_ee_init ( WORD *data, COUNT len )
    {
    EE_INIT_DATA   *ee_data ;
    FAST WORD       ee ;
    WORD            chksum1 ;
    WORD            chksum2 ;
    FAST BYTE      *ptr ;
    FAST COUNT      n ;

    /* data is actually a pointer pointing to TC_EEPROM_INIT_T, which
       is the same as EE_INIT_DATA */
    ee_data = (CAST_OK EE_INIT_DATA *)data ;
    data  += sizeof(EE_INIT_DATA)/2 ;

    ee = ee_data->eeprom_mask ;
   
/* Clean up data which is only a byte.
 */
    ee_data->var       <<= 8 ;
    ee_data->rework    <<= 8 ;
    ee_data->soft_vers <<= 8 ;
    ee_data->soft_rev   &= 0xff ;
 
/* Calculate first checksum.
 */

#ifndef	LINUX_TARGET
    for ( n = 9, chksum1 = 0, ptr = ( BYTE *)&(ee_data->id) ; n ; n-- )
	{
        chksum1 += *ptr++ ;
	}
#else
    for ( n = 8, chksum1 = 0, ptr = ( BYTE *)&(ee_data->id) ; n ; n-- )
	{
        chksum1 += *ptr++ ;
	}
    chksum1 += (ee_data->var >> 8);
#endif
    chksum1 = ( chksum1 + 1 ) & 0xff ;
    ee_data->var += chksum1 ;
   
/* Calculate second checksum.
 */
    for ( n = 29, chksum2 = 0, ptr = ( BYTE *)&(ee_data->id) ; n ; n-- )
        chksum2 += *ptr++ ;
    chksum2 = ( chksum2 + 1 ) & 0xff ;
    ee_data->rework += chksum2 ;
	
#if 0
	pr( P_BTUP, "\n   --->> th_ee_init :  Part %4d %#06X  : var %4d %#06X  :  rev %4d %#06x :  snum %8ld %#010X\n", 
			ee_data->id, ee_data->id, ee_data->var >> 8, ee_data->var >> 8, ee_data->rev, ee_data->rev, 
			ee_data->snum & 0x00FFFFFF, ee_data->snum );
	pr( P_BTUP, "                       MfgDate  %4d / %#06X  : Checksum1 %4d / %#06X  : Checksum2 %4d / %#06X\n", 
				ee_data->man_date, ee_data->man_date, ee_data->var, ee_data->var, ee_data->rework, ee_data->rework );
	pr( P_BTUP, "                       MfgDate  %2d / %2d / %4d\n",
				(ee_data->man_date >> 5) & 0xF, ee_data->man_date & 0x1F, ((ee_data->man_date >> 9) & 0xF) + 1980 ); 
#endif

    ee_command ( ee, EE_RECALL ) ;
    ee_command ( ee, EE_WREN   ) ;

    ee_command ( ee, EE_STORE ); 

    return ;
    }


/*-h- VOID th_wr_ee_addr ()
 *
 *  Write to specified word in test head eeprom id.
 *....................................................................
 */

VOID th_wr_ee_addr ( WORD *data, COUNT len )
    {
    WORD en_mask ;
    WORD addr ;
    WORD ee_data ;
               
    en_mask = *data++ ;
    addr    = *data++ ;
    ee_data    = *data++ ;

    ee_command ( en_mask, EE_RECALL ) ;
    ee_command ( en_mask, EE_WREN   ) ;
    ee_command ( en_mask, EE_STORE ) ; 
    return ;
    }


/*-h- VOID ee_wr_socket_adapter ()
 *
 *  Write to socket adapter eeprom.
 *.....................................................................
 */

VOID ee_wr_socket_adapter ( WORD *data, COUNT len )
    {
    WORD addr ;

    addr = ( *data++ & 0xf ) << 3 ;

    ee_command ( EE_SA_SEL, EE_RECALL ) ;
    ee_command ( EE_SA_SEL, EE_WREN ) ;
    ee_command ( EE_SA_SEL, EE_STORE ) ;
 
    return ;
    }

/*-h- VOID ee_wr_swap_block ()
 *
 *  Write to swap block eeprom.
 *.....................................................................
 */

VOID ee_wr_swap_block ( WORD *data, COUNT len )
    {
    WORD addr ;

    addr = ( *data++ & 0xf ) << 3 ;

    ee_command ( EE_SB_SEL, EE_RECALL ) ;
    ee_command ( EE_SB_SEL, EE_WREN ) ;
    ee_command ( EE_SB_SEL, EE_STORE ) ;
 
    return ;
    }



     
/*-h- VOID ee_command ( sel, cmd )
 *
 *          WORD sel ;       - eeprom select mask 
 *          WORD cmd ;       - command to send
 *
 *  Send eeprom command to the specified eeprom.  Chip enable is
 *  set low at the end of the command.
 *.....................................................................
 */

VOID ee_command 
    (
    WORD sel,
    WORD cmd
    )
    {
    COUNT n ;                             
        
    
    if(!using_sim)/* SPR 74879 */
	{
        tc_us_delay(100);
        // tc_us_delay(1000);
        if ( cmd == EE_STORE )   /* STORE command requires delay. >= 10 ms */
            {
			tc_us_delay(11000);
            }
	}
    else
        {
        if ( cmd == EE_STORE )   /* STORE command requires delay. */
            {
            for ( n = 3000 ; n ; n-- )
                ;
            }
        }

    return ;
    }

