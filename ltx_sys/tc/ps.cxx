/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1985, LTX Corporation, Westwood, MA.
 */
/*
 *  ps.c  --  Powerup inventory and power control routines.
 *
 *  Revision History:
 *  
 *  03-02-24    dlr     Fixed inventory_crate() and ps_all_crate() hssboxes tc memory
 *                      errors, spr LTXun25804
 *  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
 *  00-03-23    bkd     removed SUN_TCOS ifdefs that made it use tc_ms_delay(1)
 *                          instead of tc_us_delay(300), causing whopping delays.
 *  99-04-21    aday    Cadence / Envision speedup project - sun based TC
 *  09-18-96    gjr     Added idee_wrapper to ship eeprom info to the tcif
 *  12-20-91    FLB     Added USE_MCC41E_WORK_ARROUND for compiler bug.
 *  11-21-91    FLB     Changed function ps_ee_init from to static because it
 *                          is not used elsewhere.
 *  10-28-91    FLB     Converted code to be ANSI compliant.
 *                      Deleted routine ps_set_head obsoleted 6-6-89.
 *  10-20-89    FLB     Changed routine crate_power to also clear the TC's side of the
 *                          test head reset line.
 *  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  04-17-90    FLB     Replaced hard coded delay loops with calls to tc_ms_delay
 *                          and tc_us_delay routines since the number of loops per
 *                          unit of time is no longer a constant.
 *  07-24-89    FLB     Altered routine inventory_crate to place only 10 entries
 *                          per line in the debug_pwrup printout.
 *  06-06-89    FLB     Added includes of files head_util.h, tm_types.h, cctm_conv.h,
 *                          rrt_conv.h and rrt.h
 *                          since they are now needed.
 *                      Changed routine ps_ee_init to use macro Is_TH_Crate rather
 *                          than a comparison to constants TH_CRATE_NUM and 
 *                          TH2_CRATE_NUM.
 *                      Eliminated check of head from ps_ee_init since the other
 *                          head should be able to be communicated with even during
 *                          a debug session of the other head.
 *                      Eliminated use of ps_set_head from routines get_crate_data,
 *                          inventory_crate, power_on_crate, power_off_crate and power_check
 *                          since the current head does not need to be set in order to
 *                          perform their function.  As a result the head set which the
 *                          request was made for is never validated, but the crate is
 *                          all that should be needed to perform the functions.
 *                      Added check of Is_TH_Crate in routine power_check since it is
 *                          not valid to perform this function for a TH crate.
 *                      Altered routines ps_ee_init, ps_all_crate, crate_power
 *                          to pass ph dev_ent pointer to routines ph_cmd, ph_data_cmd, ph_get_data
 *                          since they now expect this additional argument.
 *                      Altered routines ps_valid_crate, ps_backplane, crate_power
 *                          to use Is_TH_Crate rather than a comparison to TH_CRATE_NUM.
 *                      Altered routines ps_check_power, crate_power, read_adc
 *                          to use macro CC_Reg_Ptr rather than obsolete routine cc_reg_addr.
 *                      In routine crate_power moved statements
 *                                  crate_data[cr].powerup_ok = pwr_switch;
 *                                  crate_data[cr].active     = pwr_switch;
 *                          to after the logic for TH Crates since they are no longer
 *                          listed in the crate_data table.
 *  02-22-89    FLB     Changed routine current_head to set_current_head to
 *                          eliminate confusion about its function.
 *                      Replaced use of kluge_head with use of head in ps_ee_init.
 *  12-01-88    Dean    Restore code to back up TC_EEPROM_INIT cmd
 *  10-24-88    Dean    Set or clear powerup_ok and active flags
 *                        when switching crate power;
 *                      Allow power down on TH
 *  08-18-88    Sumi    Added two heads.
 *              Sumi    Original Code.
 */
#include <stdio.h>
#include <ctype.h>

#include "include/tc_runtimes.ph"
#include "include/tc_sts.h"

#include "include/ph_ops.h"
#include "include/ph_comm_lib.ph"

#include "include/global_opcodes.h"
#include "include/id_eeproms.h"
#include "include/rrt_conv.h"
#include "include/ps.ph"
#include "include/tc_crate_data.ph"
#include "include/pwrup_slots.h"
#include "include/pwrup.h"
#include "include/tc_delay.ph"
#include "include/tc_pr.h"
#include <sys/types.h>

#define CLR_MASK         0x0000
#define CEN_MASK         0x0008
#define DATA_READ        0x0002
#define STB_MASK         0x0004
#define ENB_MASK         0xFF00
#define CLK_MASK         0x00FF
#define CLK_ENB_MASK     0xFFFF
#define TRIG_ADC         0x10000

#define LIQUID_COOLER_PRESENT        0x00000010
#define DIG_CRATE_POWER_SWITCH       0x00000002

static WORD ee_lines[6][4] = {
  { 3, 2, 4, 0 },
  { 3, 2, 4, 1 },
  { 3, 2, 4, 2 },
  { 3, 2, 4, 3 },
  { 3, 2, 4, 4 },
  { 3, 2, 4, 5 }
} ;


#ifdef UNUSED_CADENCE
static VOID get_eeprom_init_data( TC_EEPROM_INIT_T *dest );
#endif // UNUSED_CADENCE
static BOOL hss_id_data     ( COUNT cr, WORD box, WORD mask, BOARD_DATA *dst );

#ifdef UNUSED_CADENCE
/*-h- VOID idee_wrapper ()
 *
 *  TC_READ_EEPROM Command
 *  This routine is a wrapper for idee_read so that it can be called
 *  with a dsp message
 */
VOID idee_wrapper ( VOID )
    {
    WORD       mask ;
    WORD       slot ;
    COUNT      crate ;
    BOARD_DATA dst = NULL_INIT_BOARD_DATA;
    ID_EEPROM  eeprom_contents = NULL_INIT_ID_EEPROM;
    BOOL       is_hss;
    STS        sts;
 
    /* Read in the crate number and verify that it is valid.
     */
    tc_msg.read_data (&crate, sizeof(COUNT), sts) ;

    if ( ! ps_valid_crate (crate, TC_R_READ_EEPROM) )
        {
        return ;
        }

    /* Read in the eeprom select mask & slot
     */
    tc_msg.read_data (&mask, sizeof(WORD), sts) ;
    tc_msg.read_data (&slot  , sizeof(WORD), sts) ;
    tc_msg.read_data (&is_hss, sizeof(BOOL), sts) ;

    /* Read the eeprom and return the data.     */
    if (TRUE == is_hss)
        {
        if ( ! hss_id_data(crate, (LWORD)SLOT_TO_HSS_BOX(slot), mask, &dst ) )
            {
            tc_msg.reply_nodata_cmd ( TC_R_READ_EEPROM, STS_BAD_STS) ;
            return;
            }
        }
    
    /* return both BOARD_DATA and ID_EEPROM since neither can contain the other */
    tc_msg.reply_nodata_cmd (TC_R_READ_EEPROM, DSP_OK, NO) ;
    tc_msg.write_data (&dst, sizeof(BOARD_DATA), sts) ;
    tc_msg.write_data (&eeprom_contents, sizeof(ID_EEPROM), sts) ;
    tc_msg.close_write (sts) ; 
    }


static BOOL ps_ee_init 
    (
    TC_EEPROM_INIT_T *data
    );


/*-h- VOID initialize_eeprom ()
 *
 *  TC_EEPROM_INIT Command.
 *
 *  Called when TC_EEPROM_INIT command is received.
 *  Initializes specified number of eeproms in any crate. 
 */
VOID initialize_eeprom ( VOID )
    {
    COUNT ct ;
    TC_EEPROM_INIT_T command ;
    COUNT date ;
    COUNT month ;
    BOOL    wrote_ok = YES;
    COUNT year ;
    STS   sts;
                    
    tc_msg.read_data ( &ct, sizeof(COUNT), sts ) ;

    while ( ct-- )
        {
        /* tc_msg.read_data ( &command, sizeof(TC_EEPROM_INIT_T) ) ;*/
        /* Since TC_EEPROM_INIT_T data sent in the message is packed (see
           init_eeprom.c), we have to read individual member data... */
        get_eeprom_init_data(&command);

/* Print out initialization data...
 */
        pr (P_LOG, "Initialize eeprom (%04x) in crate %lu: \n", 
                  command.eeprom_mask, command.crate_num ) ;
        pr (P_LOG, "   id       : %u \n",       command.id ) ;
        pr (P_LOG, "   rev      : 0x%04x \n", command.rev ) ;
        pr (P_LOG, "   snum     : 0x%08lx \n", command.snum ) ;
        pr (P_LOG, "   var      : %u \n",       command.var ) ;
        pr (P_LOG, "   store_ct : %u \n",       command.store_ct ) ;
        pr (P_LOG, "   tnum     : %lu \n",       command.tr_num ) ;
        pr (P_LOG, "   mfc  date: 0x%04x \n", command.man_date ) ;
            date  = command.man_date & 0x1f ;
            month = ( command.man_date >> 5 ) & 0xf ;
            year  = ( command.man_date >> 9 ) & 0x7f ;
            pr (P_LOG, "   ... %d / %d / %d \n", month, date, year ) ;
        pr (P_LOG, "   err code : %lu \n",       command.err_code ) ;
        pr (P_LOG, "   err date : 0x%04x \n", command.err_date ) ;
            date  = command.err_date & 0x1f ;
            month = ( command.err_date >> 5 ) & 0xf ;
            year  = ( command.err_date >> 9 ) & 0x7f ;
            pr (P_LOG, "   ... %u / %u / %u \n", month, date, year ) ;
        pr (P_LOG, "   soft vers: %u \n",       command.soft_vers ) ;
        pr (P_LOG, "   soft rev : %u \n",       command.soft_rev ) ;
        pr (P_LOG, "   rwk ctr  : %u \n",       command.rework ) ;

        wrote_ok = wrote_ok & ps_ee_init ( &command ) ;
        if (wrote_ok)
            pr (P_LOG, "Data written to EEPROM\n");
        else
            pr (P_LOG, "EEPROM write failed\n");
        }

    tc_msg.reply_nodata_cmd ( TC_R_EEPROM_INIT, wrote_ok ? STS_OK : EE_WRITE_FAILED );

    return ;
    }


/*-h- static BOOL ps_ee_init ( data )
 *
 *          TC_EEPROM_INIT_T *data ;      - pointer to data
 *
 *  Initializes specified eeprom in all crates (for test heads,
 *  only the active head!)
 */
static BOOL ps_ee_init 
    (
    TC_EEPROM_INIT_T *data
    )
    {
    ID_EEPROM   write_me ;

    if (!using_sim && Is_TH_Crate(data->crate_num)) 
        {
        LWORD   i;
        i = TH_CC_To_Head(data->crate_num);
        if (i == 1)
            {
            ph_data_cmd ( TH_EE_INIT, 
                        (WORD *)data, 
                        sizeof(TC_EEPROM_INIT_T)/2, 
                        &(resources.restab[TM_PH_CONTROL])
                ) ;
            return (YES); /* well, we don't really know that... */
            }
        else
            return NO;
        }
    else
        {
        write_me.id         = data->id;
        write_me.rev        = data->rev;
        write_me.snum       = data->snum;
        write_me.var        = data->var;
        write_me.store_ct   = data->store_ct;
        write_me.trnum      = data->tr_num;
        write_me.mf_date    = data->man_date;
        write_me.user_id    = 0;
        write_me.user_rev   = 0;
        write_me.user_var   = 0;
        write_me.status     = data->err_code;
        write_me.err_date   = data->err_date;
        write_me.soft_vers  = data->soft_vers;
        write_me.soft_rev   = data->soft_rev & 0xff;
        write_me.rwk_ctr    = data->rework;

        return (YES);
        }
    }

/*************************************************************************************
 *      Powerup Functions
 *************************************************************************************
 */

/*-h- VOID get_crate_data ()
 *
 *  TC_CRATE_DATA Command.
 *
 *  This routine reads the backplane ID eeprom for the crate specified in the
 *  command.  It returns ID information.
 */
VOID get_crate_data ( VOID )
    {
    BOARD_DATA  data ;
    COUNT       crate_num ;
    STS         sts;

/* Read in the crate number and verify that it is valid.
 */
    tc_msg.read_data (&crate_num, sizeof(COUNT), sts) ;
    if (!ps_valid_crate (crate_num, TC_R_CRATE_DATA))
        return ;

/* Read the backplane eeprom and return the data.
 */
    ps_backplane (crate_num, &data) ;
    tc_msg.reply_nodata_cmd (TC_R_CRATE_DATA, STS_OK, NO);
    tc_msg.write_data (&data, sizeof(BOARD_DATA), sts);
    tc_msg.close_write (sts);

    
    DEBUG_CODE( if (debug_pwrup) )
        DEBUG_CODE( pr (P_LOG,"> Crate %d backplane part number = %d.\n", crate_num, data.id) ; )
    }


/*-h- VOID inventory_crate ()
 *
 *  TC_INVENTORY_CRATE Command.
 *  This routine inventories the crate specified in the command.  The
 *  eeprom select masks are provided in the command.
 */
VOID inventory_crate ( VOID )
    {
    WORD       *masks    = NULL ;
    COUNT      *slots    = NULL ;
    WORD       *hssboxes = NULL ;
    BOARD_DATA *data ;
    COUNT      cr ;
    COUNT      ct ;
    COUNT      n ;
    STS        sts;

/* Read in the crate number and verify that it is valid.
 */
    tc_msg.read_data (&cr, sizeof(COUNT), sts) ;
    if (!ps_valid_crate (cr, TC_R_INVENTORY_CRATE))
        return ;

/* Read in the number of boards and allocate area for the eeprom select
 * masks and read them.
 */
    tc_msg.read_data (&ct, sizeof(COUNT), sts) ;
    if ( (!(masks    = (WORD  *) tcalloc (sizeof(WORD) , ct))) ||
         (!(slots    = (COUNT *) tcalloc (sizeof(COUNT), ct))) ||
         (!(hssboxes = (WORD *)  tcalloc (sizeof(WORD) , ct))) )
        {
        if (slots   ) tcfree(slots);
        if (masks   ) tcfree(masks);
        if (hssboxes) tcfree(hssboxes);
        
        tc_msg.reply_nodata_cmd (TC_R_INVENTORY_CRATE, TC_OUT_OF_MEMORY) ;
        tc_msg.gobble_data(sts);
        return ;
        }
    
#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        pr (P_LOG,"> inventory_crate %d (%d boards)\n", cr, ct) ;
        }
#endif
    for (n = 0 ; n < ct ; n++)
        {
        tc_msg.read_data (&(slots[n]   ), sizeof(COUNT), sts) ;
        tc_msg.read_data (&(masks[n]   ), sizeof(WORD ), sts) ;
        tc_msg.read_data (&(hssboxes[n]), sizeof(WORD), sts) ;
        }
    
/* Allocate area for the eeprom data.
 */
    if (!(data = (BOARD_DATA *) tcalloc (sizeof(BOARD_DATA), ct)))
        {
        tc_msg.reply_nodata_cmd (TC_R_INVENTORY_CRATE, TC_OUT_OF_MEMORY) ;
        tc_msg.gobble_data (sts) ;
        tcfree (slots   ) ;
        tcfree (masks   ) ;
        tcfree (hssboxes) ;
        return ;
        }
    /* For SPR 84340 added block of SIGPOLL to HSS Driver Threads */
    if (cr == HSS_BUS_CRATE)
        sig_thread_block(TRUE);

    /* Inventory the crate and return the data.*/
    ps_all_crate (cr, ct, slots, masks, hssboxes, data) ;

    if (cr == HSS_BUS_CRATE)
        sig_thread_block(FALSE);

#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        pr (P_LOG,"    ") ;
        for (n = 0 ; n < ct ; n++)
            {
            pr (P_LOG,"%5d,", data[n].id) ;
            if ( ((n + 1) % 10) == 0 )  /* place only 10 numbers on a line */
                pr (P_LOG,"\n    ") ;
            }
        pr (P_LOG,"\n") ;
        }
#endif
    tc_msg.reply_nodata_cmd (TC_R_INVENTORY_CRATE, DSP_OK, NO) ;
    tc_msg.write_data (&ct, sizeof(COUNT), sts) ;
    tc_msg.write_data (data, ct * sizeof(BOARD_DATA), sts) ;
    tc_msg.close_write (sts) ;

    tcfree (slots   ) ;
    tcfree (masks   ) ;
    tcfree (hssboxes) ;
    tcfree (data) ;
    }


/*-h- VOID power_on_crate ()
 *
 *  TC_CRATE_ON Command.
 *  This routine turns on crate power.
 */
VOID power_on_crate ( VOID )
    {
    COUNT cr ;
    WORD  mask ;
    STS   sts;

/* Read in the crate number and verify that it is valid.
 */
    tc_msg.read_data (&cr, sizeof(COUNT), sts) ;
    if (!ps_valid_crate (cr, TC_R_CRATE_ON))
        return ;

/* Read in the mask and turn on power.
 */
    tc_msg.read_data (&mask, sizeof(WORD), sts) ;

    /* added check for power, for spr LTXun25409 scana2 was not always powering */
    tc_ms_delay (150);  
    if (!Is_TH_Crate (cr))
        tc_msg.reply_nodata_cmd (TC_R_CRATE_ON, TC_POWER_FAIL) ;
    else
        tc_msg.reply_nodata_cmd (TC_R_CRATE_ON, STS_OK) ;

    DEBUG_CODE( if (debug_pwrup) )
        DEBUG_CODE( pr (P_LOG,"> Crate %d power ON.\n", cr) ; )
    }


/*-h- VOID power_off_crate ()
 *
 *  TC_CRATE_OFF Command.
 *  This routine turns on crate power.
 */
VOID power_off_crate ( VOID )
    {
    COUNT cr ;
    WORD  mask ;
    STS   sts;

/* Read in the crate number and verify that it is valid.
 */
    tc_msg.read_data (&cr, sizeof(COUNT), sts) ;
    if (!ps_valid_crate (cr, TC_R_CRATE_OFF))
        return ;

/* Read in the mask and turn on power.
 */
    tc_msg.read_data (&mask, sizeof(WORD), sts) ;
    tc_msg.reply_nodata_cmd (TC_R_CRATE_OFF, STS_OK) ;

    DEBUG_CODE( if (debug_pwrup) )
        DEBUG_CODE( pr (P_LOG,"> Crate %d power OFF.\n", cr) ; )
    }


/*-h- VOID power_check ()
 *
 *  TC_POWER_CHECK Command.
 *  Checks the power source levels for a crate.  The 8-bit A/D converter
 *  results are returned.
 */
VOID power_check ( VOID )
    {
    COUNT     cr ;
    COUNT     src_ct ;
    LINES     adc ;
    FAST BYTE *data ;
    FAST WORD *masks ;
    STS       sts;

/* Get the crate number and verify that it is valid.
 */
    tc_msg.read_data (&cr, sizeof(COUNT), sts) ;
    if (!ps_valid_crate (cr, TC_R_POWER_CHECK))
        return ;
    else if (Is_TH_Crate (cr))
        {
        DEBUG_CODE( if (debug_pwrup) )
            DEBUG_CODE( pr (P_LOG,"> (power_check) Invalid crate number (TH Crate): %d\n", cr) ; )

        tc_msg.reply_nodata_cmd (TC_R_POWER_CHECK, TC_BAD_CRATE) ;
        tc_msg.gobble_data (sts) ;
        return ;
        }

/* Get the source count and the select lines from the command.
 */
    tc_msg.read_data (&src_ct, sizeof(COUNT), sts) ;
    tc_msg.read_data (&adc,    sizeof(LINES), sts) ;

/* Allocate room for the a/d setup masks and read them in.
 */
    if (!(masks = (WORD *) tcalloc (sizeof(WORD), src_ct)))
        {
        tc_msg.reply_nodata_cmd (TC_R_POWER_CHECK, TC_OUT_OF_MEMORY) ;
        tc_msg.gobble_data (sts) ;
        return ;
        }
    tc_msg.read_data (masks, (src_ct * sizeof(WORD)), sts) ;

/* Allocate room for the results.
 */
    if (!(data = (BYTE *) tcalloc (sizeof(WORD), (src_ct + 1)/2)))
        {
        tc_msg.reply_nodata_cmd (TC_R_POWER_CHECK, TC_OUT_OF_MEMORY) ;
        tc_msg.gobble_data (sts) ;
        tcfree (masks) ;
        return ;
        }

/* Read the a/d and return the data.
 */
    ps_levels (cr, src_ct, &adc, masks, data) ;

    DEBUG_CODE( COUNT n = 0; )
    DEBUG_CODE( if (debug_pwrup) )
        {
        DEBUG_CODE( pr (P_LOG,"> Crate %d power check:  (%d sources)\n\t", cr, src_ct) ; )
        DEBUG_CODE( for (n = 0; n < src_ct; n++) )
            DEBUG_CODE( pr (P_LOG,"%02x ", data [n]) ; )
        DEBUG_CODE( pr (P_LOG,"\n") ; )
        }

    tc_msg.reply_nodata_cmd (TC_R_POWER_CHECK, DSP_OK, NO) ;
    tc_msg.write_data (&src_ct, sizeof(COUNT), sts) ;
    tc_msg.write_data (data, src_ct, sts) ;
    tc_msg.close_write (sts) ;

    tcfree (masks) ;
    tcfree (data) ;
    }
#endif // UNUSED_CADENCE

/************************************************************************************
 *      Library Routines
 ************************************************************************************
 */


/*-h- VOID ps_all_crate (cr, ct, slots, masks, hssboxes, dst)
 *
 *      COUNT      cr ;             - crate number
 *      COUNT      ct ;             - number of boards
 *      WORD       *slots ;         - slot number
 *      WORD       *masks ;         - eeprom select masks or kb_offset for hss
 *      WORD       *hssboxes ;      - hssbox number
 *      BOARD_DATA *dst ;           - destination for data
 *
 *  This routine reads the id eeprom of each board in the specified crate.
 */
VOID ps_all_crate ( COUNT cr, COUNT ct, COUNT *slots, WORD *masks,
                           WORD *hssboxes, BOARD_DATA *dst )
    {
    COUNT           idx;
    BOARD_DATA      buf = NULL_INIT_BOARD_DATA;
    FAST DEV_ENT    *ph_dev ;
    if (!using_sim && Is_TH_Crate(cr))
        {
        LWORD   i;
        i = TH_CC_To_Head(cr) ;
        if (i == 1)
            {
            ph_dev = &(resources.restab[TM_PH_CONTROL]) ;
            ph_data_cmd (TH_INVENTORY, masks, ct, ph_dev) ;
            }
        }
    else
        {
        for (idx = 0; idx < ct; idx++)
            {
            if (HSS_BUS_CRATE == cr)
                {
                hss_id_data(cr, (WORD)SLOT_TO_HSS_BOX(slots[idx]), masks[idx], &(dst[idx])) ;
                }
            else
                {
                ps_id_data (cr, masks[idx], &(dst[idx]));
                if (hssboxes[idx] != BAD_HSS_BOX_OR_SLOT)
                    {
                    /* If this is a board with an hssbox attached, get the hss addr */
                    hss_id_data(cr, hssboxes[idx], 0, &buf);
                    dst[idx].hss_ptr    = buf.hss_ptr;
                    dst[idx].hss_offset = buf.hss_offset;
                    }
                }
            }
        }
    }


#define MAX_HSS_BLK_STR   33
#define NUM_HSS_ID_FIELDS 64
/*-h- BOOL hss_id_data (cr, slot, kb_offset, dst) 
 *
 *      COUNT      cr ;         - crate number
 *      WORD       box ;        - box number
 *      WORD       kb_offset ;  - Contains KB offset
 *      BOARD_DATA *dst ;       - destination for id data
 *
 *  This routine reads the HSS ID eeprom for the specified crate and eeprom kb_offset
 *  and puts id information into the destination area.  It returns NO if
 *  the board is not present (i.e. the checksum is invalid.)
 *
 *  Note that if the crate is not the HSS crate, the box is instantiated, but
 *  there is no eeprom to read.  This happens when the board is on a real
 *  backplane, but uses the HSS for fast data transfer.  In this case, there is
 *  no eeprom info.
 */
static BOOL hss_id_data     ( COUNT cr, WORD box, WORD kb_offset, BOARD_DATA *dst )
    {
    /* suntc & sim only*/
    WORD   i;
    BOOL   board_present;
    unsigned int  readback;
    unsigned int  box_present_cmd   = 0x04;
    unsigned int  box_present_code  = 0x76543210;
    LWORD  eeprom_offset_adr = 0;
    static unsigned char buf[NUM_HSS_ID_FIELDS][MAX_HSS_BLK_STR]; /* static avoids stack issues */
    int  pfx,id,var;
    signed int ser;
    char serchar;
    char rev[2];
    int  vals;
    const char *LTX_EE_FMT="LTX EEPROM 1";
    
    ID_EEPROM data = NULL_INIT_ID_EEPROM ;

    dst->id = EMPTY_SLOT ;
    return(NO);  // Code nolonger used in Unison.
    }


/*-h- BOOL ps_id_data (cr, mask, dst) 
 *
 *      COUNT      cr ;         - crate number
 *      WORD       mask ;       - eeprom select mask
 *      BOARD_DATA *dst ;       - destination for id data
 *
 *  This routine reads the ID eeprom for the specified crate and eeprom mask
 *  and puts id information into the destination area.  It returns NO if
 *  the board is not present (i.e. the checksum is invalid.)
 */
BOOL ps_id_data 
    (
    COUNT cr,
    WORD  mask,
    BOARD_DATA *dst
    )
    {
    ID_EEPROM data = NULL_INIT_ID_EEPROM;

    dst->id        = data.id ;
    dst->rev_level = data.rev ;
    dst->snum      = data.snum ;
    dst->variation = data.var ;

    return (YES) ;
    }


/*-h- void id_eeprom_tc ( COUNT crate, COUNT slot, WORD *data )
 *
 *  crate - The crate number
 *  slot  - The slot number
 *  data  - Address to write the 16 words of eeprom info to.
 *          The memory for this must already be allocated.
 *
 *  This function is provided so an id_eeprom call can be from 
 *  inside the TC.
 * 
 *  Read the entire id eeprom on the specified board.  Boards are
 *  specified by crate number and slot number.  Slot number 0 is
 *  considered to be the backplane.  Crate 0 is the TC and crate 16
 *  is the test head crate.  Returns the 16 words of the id eeprom. Note 
 *  that this works regardless of whether the user_config line for a 
 *  slot is commented out.
 */
void id_eeprom_tc ( COUNT crate, COUNT slot, WORD *data )
    {
    LWORD status ;
    WORD  mask ;
    WORD  n;
    LWORD crate_slot;
    
    WORD               *sim_eeprom;
    SIM_EEPROM_DATA    *sim_eeprom_ptr;

    if(1)   /* do standard inventory */
        {

/* Determine the eeprom mask.
 */
        get_eeprom_enable (crate,slot,&mask,&status);
    
        if (status)
            {
            gen_fault (status, NO ) ;
            return ;
            }

        if(using_sim)
        {
            /* Determine which head the data is for from the crate number.  This is a big
 * kludge, but it will make this function always return information regardless
 * of the active head (which is what we want).
 */
            WORD  head_input;   
            if ( Is_TH_Crate( crate ) ) 
                {
                head_input = TH_CC_To_Head( crate );
                if (head_input != 1)
                    {
                    gen_fault(TC_BAD_HEAD_NUM, NO);
                    return;
                    }
                } 
    
            if ( sim_eeprom_data )
                {
                crate_slot = ( crate << 16 ) + slot;
                sim_eeprom_ptr = sim_eeprom_data;
                sim_eeprom = NULL;
                for ( n = 0 ; n < sim_eeprom_number_of_slots ; n++ )
                    {
                    if ( sim_eeprom_ptr->crate_slot == crate_slot )
                        {
                        sim_eeprom = (WORD *)sim_eeprom_ptr;
                        break;
                        }
                    sim_eeprom_ptr++;
                    }
                if ( sim_eeprom )
                    {
                    for ( n = 0 ; n < 16 ; n++ )
                        data [ n ] = sim_eeprom [ n ];
                    }
                }
        }
        }

    }

#ifdef UNUSED_CADENCE
/*-h- BOOL ps_read_psc_status ()
 *
 *  TC_READ_PSC_STATUS command.
 */
VOID ps_read_psc_status()
    {
    COUNT crate_no ;                 
    LWORD  status ;
    WORD  meas ;
    STS   sts;

/* Read in the crate number and measurement setup.
 */
    tc_msg.read_data (&crate_no, sizeof(COUNT), sts) ;
    tc_msg.read_data (&meas, sizeof(WORD), sts) ;
    status = read_psc_sts( crate_no, meas ) ;

    tc_msg.reply_nodata_cmd (TC_R_READ_PSC_STATUS, DSP_OK, NO) ;
    tc_msg.write_data (&status, sizeof(LWORD), sts) ;
    tc_msg.close_write (sts) ;
    return ;
    }
#endif // UNUSED_CADENCE


/*-h- LWORD read_psc_sts (COUNT crate_no, WORD measure_setup)
 *
 *      COUNT crate_no ;              - crate number
 *      WORD  measure_setup ;         - Vm setup values
 *
 *  Read the status of the PS_CONTROL for the crate after writing the measure value.
 */
LWORD read_psc_sts( COUNT crate_no, WORD measure_setup )    // M64BIT_UNUSED_CODE ??
    {
    tc_us_delay (300) ;
    
    return(0) ;
    }

#ifdef UNUSED_CADENCE
/*-h- static VOID get_eeprom_init_data()
 * This function is called to read TC_EEPROM_INIT data sent
 * in a tc_msg.  The reason is the data sent is currently
 * word-aligned.
 */
static VOID get_eeprom_init_data( TC_EEPROM_INIT_T *dest )
    {
    STS sts;
        tc_msg.read_data(&dest->crate_num, sizeof(LWORD), sts);
        tc_msg.read_data(&dest->eeprom_mask, sizeof(WORD), sts);
		SWAP_2_BYTES( dest->eeprom_mask );

        tc_msg.read_data(&dest->id, sizeof(WORD), sts);
        tc_msg.read_data(&dest->rev, sizeof(WORD), sts);
		SWAP_2_BYTES( dest->rev );

        tc_msg.read_data(&dest->snum, sizeof(LWORD), sts);
		SWAP_4_BYTES( dest->snum );

        tc_msg.read_data(&dest->var, sizeof(WORD), sts);
        tc_msg.read_data(&dest->store_ct, sizeof(WORD), sts);
        tc_msg.read_data(&dest->tr_num, sizeof(LWORD), sts);
        tc_msg.read_data(&dest->man_date, sizeof(WORD), sts);
		SWAP_2_BYTES( dest->man_date );

        tc_msg.read_data(&dest->err_code, sizeof(LWORD), sts);
        tc_msg.read_data(&dest->err_date, sizeof(WORD), sts);
        tc_msg.read_data(&dest->soft_vers, sizeof(WORD), sts);
        tc_msg.read_data(&dest->soft_rev, sizeof(WORD), sts);
        tc_msg.read_data(&dest->rework, sizeof(WORD), sts);


#if 0
		pr( P_BTUP, "\n     ====>>>> Get TC_EEPROM_INIT_T packet\n" );
		pr( P_BTUP, "                   crate %8ld / %#010lx\n", dest->crate_num, dest->crate_num );
		pr( P_BTUP, "             eeprom_mask %8d / %#010x\n", dest->eeprom_mask, dest->eeprom_mask );
		pr( P_BTUP, "                      id %8d / %#010x\n", dest->id, dest->id );
		pr( P_BTUP, "                     rev %8d / %#010x\n", dest->rev, dest->rev );
		pr( P_BTUP, "                    snum %8u / %#010lx\n", dest->snum & 0x00FFFFFF, dest->snum );
		pr( P_BTUP, "                     var %8d / %#010x\n", dest->var, dest->var );
		pr( P_BTUP, "                store_ct %8d / %#010x\n", dest->store_ct, dest->store_ct );
		pr( P_BTUP, "                  tr_num %8ld / %#010lx\n", dest->tr_num, dest->tr_num );
		pr( P_BTUP, "                man_date %8d / %#010x\n", dest->man_date, dest->man_date );
		pr( P_BTUP, "                err_code %8ld / %#010lx\n", dest->err_code, dest->err_code );
		pr( P_BTUP, "                err_date %8d / %#010x\n", dest->err_date, dest->err_date );
		pr( P_BTUP, "               soft_vers %8d / %#010x\n", dest->soft_vers, dest->soft_vers );
		pr( P_BTUP, "                soft_rev %8d / %#010x\n", dest->soft_rev, dest->soft_rev );
		pr( P_BTUP, "                  rework %8d / %#010x\n\n", dest->rework, dest->rework );

#endif
    }
#endif // UNUSED_CADENCE
        
