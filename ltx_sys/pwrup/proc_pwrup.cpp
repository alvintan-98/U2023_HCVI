//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup.cxx  --  
//
// This file contains functions that deal with power up the tester.
//
// Note: all files under the pwrup directory are tester/simulator independent, i.e.
// no code is conditionally compiled, instead, a runtime flag "using_sim" is used
// to tell if it's for simulator or tester. It's for this reason that extreme care
// must be taken when to include TC subsystem header files(e.g tc_ph.h), where a
// constant definition has different values defined for the SIM and SUNTC version,
// we have to take use of those constants in a different way
//////////////////////////////////////////////////////////////////////

//standard include
#include  <stdio.h>
#include  <stdlib.h>
#include  <unistd.h>
#include  <math.h>  
#include  <errno.h>
#include <ctype.h>

#include "mtplib/mtp_client.hxx"

//ltx library include
#include  "include/debug.hxx" //for DEBUG, TRACE
#include  "include/tmid.h"
#include  "include/ltx_names.h"

//general tc utility include
#include  "include/ps.h"
#include  "include/ps.ph"
#include  "include/tc_ph.h"
#include  "include/tc_fixrrt.ph"
#include  "include/tc_init.ph"
//local include
#include  "include/inv_uth_def_database.h"
#include  "include/pr_libs.hxx"
#include  "include/proc_libs.hxx"
#include  "include/proc_pwrup_config.hxx"
#include  "include/proc_args.hxx"
#include  "include/bd_utils.hxx"
#include  "pwrup/proc_pwrup_tabs.h"
#include  "include/tm_load_config.hxx"
#include  "include/tester_board_database.hxx"



 
//this is the PS data for synchro crates used in pwrup, 
static CRATE_PS_DATA   *crate_ps_data[CRATE_DATA_TBL_SIZE] = {0};

BOOL         ph_ok   = {NO} ;
BOOL         powerup_ok = YES ;

 BOOL        tm_configured[TM_TABLE_SIZE];
 MTM_CONFIG  mtm_table[MTM_TBL_SIZE] ;

BOOL  partial_powerup = NO; /* for partial powerup - set to true when do a partial power up*/
POWER_HDWR ppu_hdwr;
WORD  driver_reloaded_cnt = 0;
WORD  driver_reloaded_tm[TM_TABLE_SIZE] = {0}; //TM's that have their drivers reloaded
static  BOOL th_powerup_async = NO; /* asyn power up command from tc ocs */

static BOOL check_if_legal (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue);
static BOOL check_hss_entry(CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue);
static BOOL power_hss_crate_after_th = NO;

//eeprom data for simulator
static WORD sim_load_eeproms ();
static VOID sim_find_eeprom_data ( SIM_EEPROM_DATA * &cur_eeprom_data, COUNT ctab_index);
static VOID sim_build_eeprom_data ( SIM_EEPROM_DATA * &cur_eeprom_data, SLOT_DATA *board, COUNT ctab_index );
//static functions and variables
static VOID count_tms ( CRATE_DATA *crate );
static BOOL  cooler_in_system = NO;

//global variables
 COUNT tm_sims_started_count = 0; //how many TM simulators are started
 COUNT tm_sims_connected_count = 0; //how many TM simulators are connected
//count for all types of TMs for the maximum number of TM simulators to start for each one
 COUNT ld_tm_count [ TM_LAST_INDEX ] = { 0 };

//global simulator eeprom data, defined in sim_comm.c, which is only for
//simulated TC, so it won't compile for SUNTC, we need to address the issue
SIM_EEPROM_DATA *sim_eeprom_data = NULL;
WORD             sim_eeprom_number_of_slots = 0;

//those are useful global variables
// WORD  split_memory = 0; //default no
 LWORD vx_baseline = 2; //default vx baseline?
 LWORD hvdp_farm = 1024; //default first hvdp farm number
EVX_DIGITAL_CRATE_TYPE digitalCrateType = EVX_VX250; //default

BOOL proc_pwr_cmd = NO; //default not partial pwrup

#define  BTXT(b)           ((b) ? "YES" : " NO")
#define  P5V_TOLERANCE     3.8 

/* static prototypes */
static VOID send_tc_res_ent (COUNT cc, TMID_CONFIG *tm, COUNT tmen);
static VOID send_new_mtm_entries ();
static BOOL is_a_user_slot ( TH_USER_SLOT_DATA *tab, COUNT ct, WORD bkpln_id,
                              WORD bkpln_var, WORD bd_slot );
static VOID print_dig_sts( CRATE_DATA *crate, LWORD sts ) ;
static VOID check_fusion_crate (CRATE_DATA *crate, VOID **err_queue );
static BOOL Is_fusion_crate_on (CRATE_DATA *crate) ;
static VOID powerup_hss_message (CRATE_DATA *crate, VOID **err_queue );
static BOOL check_if_hss_match (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue);

//some extern functions
extern LWORD read_psc_sts( COUNT crate_num, WORD setup ) ;
extern BOOL is_a_uth_entry ( INT which_db, TEXT *board, WORD id, WORD var );

/***********************************************************************************/
/* These functions are used to get/set power supply information for synchro crates
 * used in power up process. The data (crate_ps_data) is separated out from the old
 * overall "crate_data" because those data is only used in pwrup process and not need
 * to add to the overall structure to make things more complicated
 */

/* This function set the PS data for crate "cn", the parameter "CRATE_INFO" data is
 * from the global pwrup table.
 * This function is to be called from proc_pwrup_config.cxx - init_crate
 */
VOID set_crate_ps_data(WORD cn, CRATE_INFO *crate_info)
    {
    if (!crate_info)
        return;
    if (crate_ps_data[cn])
        free_crate_ps_data(cn);
    crate_ps_data[cn] = (CRATE_PS_DATA *)calloc(1, sizeof(CRATE_PS_DATA));
    crate_ps_data[cn]->pwr_lines = crate_info->pwr_lines;
    crate_ps_data[cn]->psctrl_ct   = crate_info->psctrl_ct ;
    crate_ps_data[cn]->ps_ct       = crate_info->ps_ct ;
    crate_ps_data[cn]->psctrl_data = ( PS_DATA *)calloc (crate_ps_data[cn]->psctrl_ct, sizeof(PS_DATA)) ;
    crate_ps_data[cn]->ps_data     = ( PS_DATA *)calloc (crate_ps_data[cn]->ps_ct, sizeof(PS_DATA)) ;

    //init ps ctrl data
    int n = 0;
    PS_DATA    *ps = 0;
    PS_INFO    *ps_info = 0;
    for ( n = crate_ps_data[cn]->psctrl_ct, ps = crate_ps_data[cn]->psctrl_data,
              ps_info = crate_info->psctrl_info ; n ; n--, ps++, ps_info++ )
        {
        ps->vm   = ps_info->vm ;
        ps->info = ps_info ;
        }

    //init ps data
    for ( n = crate_ps_data[cn]->ps_ct, ps = crate_ps_data[cn]->ps_data,
              ps_info = crate_info->ps_info ; n ; n--, ps++, ps_info++ )
        {
        ps->vm   = ps_info->vm ;
        ps->info = ps_info ;
        }
    }

/* This function frees the PS data for the given crate*/
VOID free_crate_ps_data(WORD cn)
    {
    if (crate_ps_data[cn])
        {
        free (crate_ps_data[cn]->psctrl_data);
        free (crate_ps_data[cn]->ps_data);
        free (crate_ps_data[cn]);
        crate_ps_data[cn] = NULL;
        }
    }
/** CRATE  PS DATA table access functions **/

/* This function returns the pwr line of a given crate */
inline LINES * get_crate_ps_pwrlines (WORD cn)
    {
    return (crate_ps_data[cn] ? crate_ps_data[cn]->pwr_lines : NULL);
    }

/* This function returns the psctrl_data of a given crate */
inline PS_DATA * get_crate_ps_ctrl_data(WORD cn)
    {
    return (crate_ps_data[cn] ? crate_ps_data[cn]->psctrl_data : NULL);
    }

/* This function returns the number of psctrl_data for a given crate */
inline COUNT get_crate_ps_ctrl_ct(WORD cn)
    {
    return (crate_ps_data[cn] ? crate_ps_data[cn]->psctrl_ct : 0);
    }

/* This function returns the ps_data of a given crate */
inline PS_DATA * get_crate_ps_data(WORD cn)
    {
    return (crate_ps_data[cn] ? crate_ps_data[cn]->ps_data : NULL);
    }

/* This function returns the number of ps_data for a given crate */
inline COUNT get_crate_ps_ct(WORD cn)
    {
    return (crate_ps_data[cn] ? crate_ps_data[cn]->ps_ct : 0);
    }

/*-h- BOOL powerup (TEXT *config_file, VOID **err_queue)
 *
 *          TEXT *config_file ;    - configuration file
 *
 *  Called when powerup command is found in the system powerup file.
 *.....................................................................
 */
BOOL powerup(const char *config_file, VOID **err_queue)
    {
    COUNT       n = 0;
    BOOL        dig_crate_pwrup = NO ;

    TRACE trace("powerup");

	if (partial_powerup && !PPU_AND_INV &&  MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr ( P_BTUP, "\nTester Powerup -- Using %s.\n\n", config_file ) ;

    //read user config takes care of figuring out the user defined tester config
    if(!partial_powerup || PPU_AND_INV)
        {
        if ( !read_user_config ( config_file, err_queue))
            {
            pr ( P_BTUP, "Tester powerup unsuccessful - error(s) found in config file.\n\n" ) ;
            pr_queue_add (err_queue, P_BTUP,
                          "Tester powerup unsuccessful - error(s) found in config file.\n\n" );
        
            return ( NO ) ;
            }
    
        if ( ! post_process_user_config() )
            {
            pr ( P_BTUP, "Tester powerup unsuccessful - error(s) found in config file.\n\n" ) ;
            pr_queue_add (err_queue, P_BTUP,
                          "Tester powerup unsuccessful - error(s) found in config file.\n\n" );
        
            return ( NO ) ;
            }
        }
    //there's a set_current_head call that is to set the current active head,
    //this is called when load tp, or we can do at the end of power up to
    //make sure
    
    /*
     * Powerup FUSION Cooler crate before
     * all other non-head crates
     */
    CRATE_DATA *crate = get_crate(COOLER_CRATE_NUM);
    if ( crate )
        {
        cooler_in_system = YES ;
        }
    
    if(!partial_powerup || PPU_AND_INV)
        {
        //for all extm crate, no actual power up necessary, controlled by a switch, this only
        //print out some messages
        for ( n = EXTM_FIRST_CRATE ; n <= EXTM_LAST_CRATE; n++ )
            {
            crate = get_crate(n);
            if ( crate) 
                powerup_extm_message (crate, err_queue );
            }
    
        /* HSS crate */   
        /* Need to do HSS crate after Testhead is powered up, SPR LTXun26930 
        vx_gto was added to CX tester, modified powerup order SPR 89093*/
        
        if ( get_crate(HSS_BUS_CRATE) )
            {
            if ( cx_tester_flag )         
                powerup_hss_message (get_crate(HSS_BUS_CRATE), err_queue );
            else 
                power_hss_crate_after_th = YES;
            }

        }
    //power up Fusion digital crates
    for ( n = FIRST_DIG_CRATE ; n <= LAST_DIG_CRATE; n++ )
        {                       /* for all fusion digital crates */
        crate = get_crate(n);
        if ( crate )
            {
            if ( Is_fusion_crate_on ( crate ) )
                {
                // DIG crate has already on -> SKIP powerup_fusion_crate
                crate->powerup = YES;
                crate_message(crate, "already powered on.\n");
                }
            else
                {
                // DIG crate has not on     -> Turn it on -> moved this line down if the crate is really powered up
                //dig_crate_pwrup = YES ; //flag indicating powering up digital crates
                //we'll just power up digital crate without checking the boards, we
                //can check the boards after that to get initial inventory for print
                //tester_status file
                if (crate->powerup)
                    dig_crate_pwrup = YES ; //flag indicating powering up digital crates
                }
            }
        }

    if ( dig_crate_pwrup )
        {
        /*
         * Wait 20 seconds after all digital crates have been powered up and
         * check for errors
         */
        if ( using_sim )
            {
            //pr ( P_BTUP, "\nVirtual wait for digital crates to powerup.\n\n" ) ;
            }
        else
            {
            //this 20 seconds wait is really not necessary because many times I found
            //even if the digital crate is powered up, it still says the power voltage
            //is not ok, need to figure it out
            pr ( P_BTUP, "\nWaiting 20 seconds for digital crates to powerup.\n\n" ) ;
            sleep ( 20 ) ; //The TMs should be ready during this time
            }
        
        }
    else //digital crates already on
        { 
        if(!using_sim)
            {
            if(!cx_tester_flag && !proc_pwr_cmd) /* Don't need to wait on repower_tester */
                {
                /* We need to wait at least 8 seconds in order to wait for the PPC TMs to be */
                /* ready to accept the driver download. See LTXun09759 for details.          */
                pr (P_BTUP, "\nWaiting 8 seconds for powerup completion.\n\n");
                sleep(8); //this time should not be necessary if we know the TMs are ready?
                }
            }
        }

    //check digital crate power
    for ( n = FIRST_DIG_CRATE ; n <= LAST_DIG_CRATE; n++ )
        {
        crate = get_crate(n);/* for all fusion digital crates */
        if ( crate )
            check_fusion_crate ( crate, err_queue ) ;
        }            

    //check TM simulators
    if ( using_sim )
        if ( debug_pwrup )
            {
            pr ( P_BTUP | P_OCS, "sets of tm's:\n" );
            for ( n = 0 ; n < TM_LAST_INDEX ; n++ )
                {
                pr ( P_BTUP | P_OCS, "\t%s: %x\n", tm_sim_names[n], ld_tm_count[n] );
                }
            pr ( P_BTUP | P_OCS, "\n" );
            }

    if ( !powerup_ok )
        {
        pr ( P_BTUP, "Tester powerup unsuccessful - error(s) found in required crate(s).\n\n" ) ;
        pr_queue_add (err_queue, P_BTUP,
                      "Tester powerup unsuccessful - error(s) found in required crate(s).\n\n" ) ;
        
        return ( NO ) ;
        }

    //power up ok, inventory digital crates to get the settings
    for ( n = FIRST_DIG_CRATE ; n <= LAST_DIG_CRATE; n++ )
        {
        /* for all fusion digital crates */
        crate = get_crate(n);
        if ( crate )
            {
            inventory_fusion_crate (crate);
            check_fusion_inventory(crate, err_queue);
            count_tms(crate); //count dpro tm, either simulator or actual boards   
            }
        }
    

    //this is a good place to reboot dpro tms, the number is already counted by count_tms
    //and we only do the reboot for real hardware boards
    if (!cx_tester_flag) /* Removed CX tester problem with SystemFile */
        {
        if( !partial_powerup || PPU_AND_INV) //do not reboot dpro if it's a quick partial powerup
            reboot_dpro_tm();
        }


    make_resource_table () ;

    //make_status_file is moved into powerup_th, after the test head is powered up,
    //test head should be the last crate to power up
    return ( YES ) ;
    }    


/*-h- BOOL powerup_th (VOID **err_queue)
 *
 *
 *  Powerup a test head.
 *
 *.....................................................................
 */
BOOL powerup_th (VOID **err_queue)
{
    BOOL    any_heads_configured = NO ;
    COUNT   ctab_index = 0;
              
    TRACE trace("powerup_th") ;

    ctab_index = TH_Ctab_Index ;

    if ( !powerup_ok ) {
        pr ( P_BTUP, "Tester powerup unsuccessful - error(s) found in required crate(s).\n\n" ) ;
        pr_queue_add (err_queue, P_BTUP,
                      "Tester powerup unsuccessful - error(s) found in required crate(s).\n\n" ) ;
        
        return ( NO ) ;
    }

    //add test head resources
    th_resources () ;

    //this will do all crates - no need anymore, the .iu_all_output has everything
    // The checker_std.mod and checker_stdf.mod does some processing on this file.
    // This file is not needed, but if we take it out, we'll have to update everything 
    // that uses it currently.
    //Don't do this for partial_powrup
    if(!partial_powerup)
        make_status_file () ;

    if ( using_sim )
        sim_load_eeproms ();
  
    if ( power_hss_crate_after_th ) { 
        powerup_hss_message (get_crate(HSS_BUS_CRATE), err_queue );
        power_hss_crate_after_th = NO;
    }

    return ( YES ) ;
}


/*-h- VOID powerup_extm_message (CRATE_DATA * crate, VOID **err_queue )
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to powerup
 *
 *  Powers up specified extm crate.  Returns NO if specified crate is
 *  not configured.
 */
VOID powerup_extm_message (CRATE_DATA *crate, VOID **err_queue )
    {
    BOOL    crate_ok = YES, is_valid_drv = NO, is_no_drv = YES;
    LWORD   status = 0;
    COUNT   crt = 0 ,n = 0;
    WORD    extm_id = EXTM_FIRST_TM;
    SLOT_DATA *board = 0;
    
    TRACE trace("initialize_extm_crate");
    
    
    const TEXT *crate_name = get_crate_name(crate);
    
    if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
        pr ( P_BTUP, "Crate %s(%d) initialization\n", crate_name, crate->num); 
    if (crate)
        {
        if (debug_pwrup)
            pr ( P_BTUP, "Crate %s(%d) is configured\n", crate_name, crate->num); 
        /* check all slots */
        for ( n = crate->board_ct, board = crate->board_data; n ; n--, board++ )
            {
            if (board->config)
                {
                is_no_drv = FALSE;
                is_valid_drv = FALSE;
                if (debug_pwrup)
                    pr ( P_BTUP, "Crate %d, board %d is configured\n", crate->num, board->slot); 
                if ( ! (*board->extm_drvr_name) )
                    {
                    strcpy( board->extm_drvr_name, "n/a" );
                    }
                else
                    {
                    for (extm_id = EXTM_FIRST_TM; extm_id<=EXTM_LAST_TM; extm_id++)
                        {
                        if (*(board->extm_drvr_name) && strcmp (board->extm_drvr_name, EXTM_LIBS[extm_id - EXTM_FIRST_TM]) == 0)
                            {
                            if (debug_pwrup)
                                pr ( P_BTUP, "...Board name %s has valid driver name %s\n",board->brd_name,board->extm_drvr_name); 
                            is_valid_drv = TRUE; //has a valid driver
                            break;
                            }
                        }    
                    }    
                }
            }
        }
    else
        crate_ok = NO;
    
    if ( crate_ok )
        {
        crate->powerup = YES ;
        if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
            pr ( P_BTUP, "Crate %d %s initialization successful.\n\n",crate->num, crate_name); 
        }
    else  
        {
        powerup_ok = NO ;        
        pr ( P_BTUP, "Crate %d %s initialization unsuccessfull.\n\n",crate->num, crate_name);
        pr_queue_add(err_queue, P_BTUP, "Crate %d %s initialization unsuccessfull.\n\n",crate->num, crate_name);
        }
    
    return ;
    }

/*-h- VOID powerup_hss_message (CRATE_DATA * crate, VOID **err_queue )
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to powerup
 *
 *  Powers up specified hss crate.  Returns NO if specified crate is
 *  not configured.
 */
static VOID powerup_hss_message (CRATE_DATA *crate, VOID **err_queue )
    {
    BOOL     crate_ok=NO,is_valid_drv,is_no_drv;
    COUNT    n;
    WORD extm_id;
    SLOT_DATA *board;
           
    const TEXT *crate_name = get_crate_name(crate);
     
    crate_ok=YES;
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr ( P_BTUP, "Crate %d %s initialization\n",crate->num, crate_name); 
    configure_crate(crate, err_queue);

    if ( crate->fatal_error )
        {
        crate_message ( crate, "powerup unsuccessful.\n" ) ;
        pr_queue_add (err_queue, P_BTUP, "%s %d powerup unsuccessful.\n",
                      "Crate", crate->num );

        if ( crate->force_power )
            {
            crate_message ( crate, "cannot force power due to errors found.\n" ) ;
            pr_queue_add (err_queue, P_BTUP,
                          "%s %d cannot force power due to errors found.\n",
                          "Crate", crate->num );
            }
            
        crate_ok = NO ;
        }
    else if ( crate->error )
        {
        if ( crate->force_power )
            {
            crate_message ( crate, "powered up even though error(s) found." ) ;
            pr_queue_add (err_queue, P_BTUP,
                          "%s %d powered up even though error(s) found.",
                          "Crate", crate->num );
            crate->error = NO ;
            }
        else
            {
            crate_message ( crate, "powerup unsuccessful.\n" ) ;
            pr_queue_add (err_queue, P_BTUP,
                          "%s %d powerup unsuccessful.\n",
                          "Crate", crate->num );
            crate_ok = NO ;
            }
        }

    if (get_crate(crate->num))
        {
        //is this check necessary - if it is not configured, it won't be pwrup anyway?
        if (debug_extm_inventory) pr ( P_BTUP, "Crate %d is configured\n",crate->num); 
        /* check all slots */
        for ( n = crate->board_ct, board = crate->board_data; 
              n ; n--, board++ )
            {
            if (board->config)
                {
                is_no_drv =FALSE;
                is_valid_drv=FALSE;
                if (debug_extm_inventory) pr ( P_BTUP, "Crate %d, board %d is configured\n",crate->num,board->slot); 
                if ( ! (*board->extm_drvr_name) )
                    {
                    is_no_drv = TRUE;
                    pr ( P_BTUP, " ...WARNING: Board in Slot %d, Not Configured with a driver name:\n",board->slot);
                    pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Board not Configured with a driver name:\n");
                    }
                else
                    {
                    for (extm_id = EXTM_FIRST_TM; extm_id<=EXTM_LAST_TM; extm_id++)
                        {
                        if (*(board->extm_drvr_name) && strcmp (board->extm_drvr_name,EXTM_LIBS[extm_id-EXTM_FIRST_TM]) == 0)
                            {
                            if (debug_extm_inventory) pr ( P_BTUP, "...Board name %s has valid driver name %s\n",board->brd_name,board->extm_drvr_name); 
                            is_valid_drv = TRUE;
                            break;
                            }
                        }    
                    }    
                if ( !is_valid_drv  && !is_no_drv)
                    { 
                    pr (P_BTUP, " ...WARNING: Board in Slot %d, Configured with an unknown driver name: %s\n",board->slot,board->extm_drvr_name);
                    pr_queue_add (err_queue,P_BTUP, crate->num, board->slot, "Board in configured with an unknown driver name: %s\n     .....(This board will not be added to IU database)\n",board->extm_drvr_name);
#if 0
                    if (board->extm_drvr_name)
                        delete [] board->extm_drvr_name;
                    board->extm_drvr_name = NULL; //free memory and set as NULL
#else
					memset( board->extm_drvr_name, 0, sizeof( board->extm_drvr_name ) );
#endif
                    //in new process model this name is a pointer, if it's NULL then not set, we don't rely on 'Unknown'
                    //as in the old process model
                    }
                }
            }
        }
    else
        crate_ok=NO;
    
    if ( crate_ok )
        {
        crate->powerup = YES ;
		if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
			pr ( P_BTUP, "Crate %d %s initialization successful.\n\n",crate->num, crate_name); 
        }
    else  
        {
        powerup_ok = NO ;
        pr ( P_BTUP, "Crate %d %s initialization unsuccessfull.\n\n",crate->num, crate_name);
        pr_queue_add (err_queue, P_BTUP, "Crate %d %s initialization unsuccessfull.\n\n",crate->num, crate_name);
        }

    return ;
    }


/*-h- VOID check_fusion_crate (CRATE_DATA * crate, VOID **err_queue )
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to powerup
 *
 *  Checks specified fusion crate for errors.
 */
static VOID check_fusion_crate (CRATE_DATA *crate, VOID **err_queue )
    {
    const char   *fail_string = NULL;
    WORD          setup = 0;
    LWORD         status = 0;

    if (using_sim)
        {
        return;
        }
           
    TRACE trace("check_fusion_crate");

    /* Set up the failure output constants */

    if ( crate->num == COOLER_CRATE_NUM )
        fail_string = "FUSION_L2L_COOLER" ;
    else if ( crate->num == VX250_DIG0_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            fail_string = "VX250_DIG0" ;
        else if (digitalCrateType == EVX_VX500)
            fail_string = "VX500_DIG0";
        }
    else if ( crate->num == VX250_DIG1_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            fail_string = "VX250_DIG1" ;
        else if (digitalCrateType == EVX_VX500)
            fail_string = "VX500_DIG1";
        }
    else if ( crate->num == VX250_DIG2_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            fail_string = "VX250_DIG2" ;
        else if (digitalCrateType == EVX_VX500)
            fail_string = "VX500_DIG2";
        }
    else if ( crate->num == VX250_DIG3_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            fail_string = "VX250_DIG3" ;
        else if (digitalCrateType == EVX_VX500)
            fail_string = "VX500_DIG3";
        }
    
    
    /* Ask TC if PS_CONTROL for crate is present.
     */
    setup = (IN7 | SEL7 | POS) ;
    status = read_psc_sts(crate->num, setup);;

    if ( (status & DIG_PS_FAULT_) == 0 )
        {
        crate_message ( crate, "Digital fault found." ) ;
        print_dig_sts ( crate, status ) ;
        pr_queue_add (err_queue, P_BTUP,
                      "%s Digital fault found.\n",
                      fail_string ) ;
        crate->error = YES ;

        crate_message ( crate, "powerup unsuccessful - turning power off.\n" ) ;
        pr_queue_add (err_queue, P_BTUP,
                      "%s powerup unsuccessful - turning power off.\n",
                      fail_string ) ;
   
        crate_power_off ( crate ) ; 

        if ( !crate->optional )
            powerup_ok = NO ;
        }

    return ;
    }

/*-h- BOOL Is_fusion_crate_on (CRATE_DATA * crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to powerup
 *
 *  Checks specified fusion crate for powerup status.
 */

static BOOL Is_fusion_crate_on (CRATE_DATA *crate)
    {
    WORD          setup = 0;
    LWORD         status = 0;
    BOOL          r_v = NO;
    FLOAT         meas = 0.0;

    if (using_sim)
        {
        return NO;
        }
           
    TRACE trace("Is_fusion_crate_on");

    /* Ask TC if PS_CONTROL for crate is present.
     */
    setup = (IN7 | SEL7 | POS) ;
    status = read_psc_sts( crate->num, setup ) ;

    if (debug_pwrup)
        pr (P_BTUP | P_OCS,"Is_fusion_crate_on(): crate: %d status = %x\n", crate->num, status);

    //Check crate power cable SPR_LTXun15908
    
    if ( (status & 0xFF000000) != 0 )
        r_v = NO;
    
    // Check Crate Power switch
    else if ( (status & DIG_CRATE_POWER_SWITCH) == 0)
        // Power switch was off           CRATE Off
        r_v = NO ;
    else
        {
        // Check the exsistance of FAULT on PS_CONTROLL
        if ( (status & DIG_PS_FAULT_) == 0 )
            // PS_COTROL was faulted      CRATE OFF
            r_v = NO ;
        else
            {
            // Check the voltage value of certain power suplly
            // P5V board is taken as a sample

            //I found that many times even if we know the digital crate power
            //is on, the power voltage level read back is not in the P5V_TOLERANCE,
            //I'm not sure what's the best solution here - try read 5 times
            int max_retries = 5;
            setup  = (IN7 | SEL0 | R8V | POS) ;
            while (max_retries--) {
            status = read_psc_sts(crate->num, setup ) ;

            meas = (FLOAT)(status >> 24) ; 
            meas = meas * 8 /256 ;
            
            if (debug_pwrup)
                pr (P_BTUP | P_OCS,"Is_fusion_crate_on(): P5V measured value %f V\n", meas);

            if (meas < P5V_TOLERANCE )
                // Power Supply was off   CRATE OFF
                r_v = NO ;
            else
                {
                // Power Supply was on    CRATE ON
                r_v = YES ;
                break;  //ok now
                }
            }
            
            }
        }
        
    if (debug_pwrup)
        pr (P_BTUP | P_OCS,"Is_fusion_crate_on(): %s\n", (r_v)? "YES" : "NO" );

    return ( r_v ) ;
    }


/*-h- VOID print_dig_sts( CRATE_DATA *crate, LWORD sts )
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to read
 *          LWORD       sts     status returned from digital crate ps_control
 *
 *  Build and print crate message for DIGITAL status.
 */
static VOID print_dig_sts( CRATE_DATA *crate, LWORD sts )
    {
    TEXT  buff[1024] = "";


    if ((sts & DIG_CRATE_POWER_SWITCH) != 0)
        crate_message ( crate, "POWER_SWITCH is ON") ;
    else
        crate_message ( crate, "POWER_SWITCH is OFF") ;

    
    if ((sts & DIG_SYS_COOLING_OK) == 0)
        crate_message ( crate,"SYSTEM_COOLING NOT OK!") ;
    

    strcpy(buff, "LATCHED_FAILURES[") ;
            
    if ((sts & DIG_PS_FAULT_) == 0)
        strcat(buff, " PS_FAULT,") ;
    if ((sts & DIG_LTCHD_P5V_FAULT_) == 0)
        strcat(buff, " P5V,") ;
    if ((sts & DIG_LTCHD_P3_3V_FAULT_)== 0)
        strcat(buff, " P3.3V,") ;
    if ((sts & DIG_LTCHD_P15V_FAULT_) == 0)
        strcat(buff, " P15V,") ;
    if ((sts & DIG_LTCHD_PS_TEMP_FAULT_) == 0)
        strcat(buff, " TEMP_FAULT,") ;
    if ((sts & DIG_LTCHD_N2V_FAULT_) == 0)
        strcat(buff, " N2V,") ;
    if ((sts & DIG_LTCHD_5_2V_FAULT_) == 0)
        strcat(buff, " N5.2V,") ;
    if ((sts & DIG_LTCHD_N15V_FAULT_) == 0)
        strcat(buff, " N15V,") ;
    if ((sts & DIG_LTCHD_TEMP_FAULT_) == 0)
        strcat(buff, " TEMP_FAULT,") ;
    if ((sts & DIG_LTCHD_PS1_OVR_I_) == 0)
        strcat(buff, " PS1_OVER_I,") ;
    if ((sts & DIG_LTCHD_PS2_OVR_I_) == 0)
        strcat(buff, " PS2_OVER_I,") ;
    if ((sts & DIG_LTCHD_PS3_OVR_I_) == 0)
        strcat(buff, " PS3_OVER_I,") ;
    if ((sts & DIG_LTCHD_PS4_OVR_I_) == 0)
        strcat(buff, " PS4_OVER_I,") ;
    if ((sts & DIG_LTCHD_PS5_OVR_I_) == 0)
        strcat(buff, " PS5_OVER_I,") ;
    if ((sts & DIG_LTCHD_PS6_OVR_I_) == 0)
        strcat(buff, " PS6_OVER_I,") ;
    if ((sts & DIG_LTCHD_PS1_ISHARE_FAIL_) == 0)
        strcat(buff, " PS1_ISHARE,") ;
    if ((sts & DIG_LTCHD_PS3_ISAHRE_FAIL_) == 0)
        strcat(buff, " PS3_ISHARE,") ;
    if ((sts & DIG_LTCHD_PS5_ISHARE_FAIL_) == 0)
        strcat(buff, " PS5_ISHARE,") ;


    if (strcmp(&buff[strlen(buff)-1], "[") == 0)
        strcat(buff, " NONE ]\n") ;
    else
        strcat(buff, " ]\n") ;

    crate_message ( crate, buff) ;
    }
/*-h- VOID configure_crate (CRATE_DATA *crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to configure
 */
VOID configure_crate (CRATE_DATA *crate, VOID **err_queue)
    {
    TRACE trace("configure_crate");
    //this is the first time that the software try to read all crate eeprom
    inventory_crate ( crate ) ;
    check_inventory ( crate, err_queue ) ;  

    return ;
    }

/*-h- VOID inventory_crate (CRATE_DATA *crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to inventory
 *
 *  Sends command to the TC to inventory the specified crate.
 *  It actually just get the board part number(from eeprom on board) for
 *  all the boards in each crate
 */
VOID inventory_crate (CRATE_DATA *crate)
    {
    SLOT_DATA   *board = 0;
    COUNT        n = 0;
    int i = 0; //general index
              
    TRACE trace("inventory_crate");
    if ( debug_pwrup )
        {
        if ( Is_TH_Crate(crate->num) ) 
            pr ( P_BTUP, ".. Inventory TH %d.\n", crate->head ) ;
        else
            pr ( P_BTUP, ".. Inventory crate %d.\n", crate->num ) ;
        }

    if (using_sim)
        {           /* use config inventory */
        for (n = crate->board_ct, board = crate->board_data ; n ; n--, board++ )
            {
            if (board->config)
                {
#if 0
                //yux: free old mem
                if (board->data)    free(board->data);
                board->data = ( BOARD_DATA *)calloc (1, sizeof(BOARD_DATA)) ;
                *(board->data) = board->config->board_spec ;
#else
                board->data = board->config->board_spec ;
#endif
                }
            }
        }
    else            /* use inventory from real hardware */
        {
        //how to get the BOARD_DATA(part number) for each board? it needs three
        //information
        // 1. crate num(crate->num)
        // 2. how many board(crate->board_ct)
        // 3. for each board, it's EEPROM enable mask(to read eeprom bus)
        if (Is_TH_Crate(crate->num) && digitalCrateType < EVX_VX4)
            {
            for (i = 0, board = crate->board_data ; i < crate->board_ct; i++, board++)
                {
                if (board->slot < SLOT_J2001) //pec cards
                    ++n; //increase synchro board number
                else
                    break;  //we know the slot number is ordered
                }
            }
        else
            {
            n = crate->board_ct; //for VX4, everything in test head is EEPROM based
            }
        //note that for VX250/VX500 digital, all PEC cards are not EEPROM based and
        //we need to inventory it in a different way

        //create the mask list
        WORD *masks = (WORD *)malloc(n * sizeof(WORD)); //now n represents synchro boards that are EEPROM based
        //create the slot list
        COUNT *slots = (COUNT *)malloc(n * sizeof(COUNT));
        //create the hssbox list
        WORD *hssboxes = (WORD *)malloc(n * sizeof(WORD));
        for ( i = 0, board = crate->board_data ; i < n; i++, board++ )
            {
            *(masks + i) = board->info->eeprom;
            *(slots + i) = board->info->slot;
            if (board->config)
                *(hssboxes + i) = board->config->hssbox;
            else
                *(hssboxes + i) = BAD_HSS_BOX_OR_SLOT;
            }

        //create the return board_data array
        BOARD_DATA *all_data = (BOARD_DATA *) calloc (n, sizeof(BOARD_DATA));
        //call function to get part numbers, pass the pre-created array/lists

        /* For SPR 84340 added block of SIGPOLL to HSS Driver Threads */
        if (crate->num == HSS_BUS_CRATE)
            sig_thread_block(TRUE);

        ps_all_crate (crate->num, n, slots, masks, hssboxes, all_data) ;

        if (crate->num == HSS_BUS_CRATE)
            sig_thread_block(FALSE);
  
#ifdef DEBUG_EE //debug eeprom read
        if (debug_pwrup)
            {
            printf ("    ") ;
            for (i = 0 ; i < n ; i++)
                {
                printf ("%5d,", all_data[i].id) ;
                if ( ((i + 1) % 10) == 0 )  /* place only 10 numbers on a line */
                    printf ("\n    ") ;
                }
            printf ("\n") ;
            }
#endif
        for ( i = 0, board = crate->board_data ; i < n ; i++, board++ )
            {
            /******************************************
                                                      *  What about an unprogrammed eeprom?    *
                                                      *                                        *
                                                      * There should be a get_board_data which *
                                                      * can be shared with inventory_crate.    *
                                                      ******************************************/
            //don't do it if nothing in slot
            if ( all_data[i].id != EMPTY_SLOT )
                {
#if 0
					//yux
                if (board->data)    free(board->data);
                board->data = ( BOARD_DATA *)calloc (1, sizeof(BOARD_DATA)) ;
                *(board->data) = *(all_data + i); //copy value
#endif
                board->data = *(all_data + i); //copy value
                //make sure they have the right prefix
				if (board->config && board->config->board_spec.pn_pfx > 0)
                    board->data.pn_pfx = board->config->board_spec.pn_pfx;
                else
                    board->data.pn_pfx = 865; //all mainframe boards have the same prefix
                }
            }
        //free memory
        free (masks);
        free (all_data);
        //for PECHF cards in test head, we delay the inventory until it's powered up
        }
    return ;
    }

/*-h- VOID inventory_fusion_crate (CRATE_DATA *crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to inventory
 *
 *  Get Fusion HF digital crate inventory
 */
VOID inventory_fusion_crate (CRATE_DATA *crate)
    {
        // NOOP in Unison.
    }

/*-h- VOID check_inventory (CRATE_DATA *crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to check
 */
VOID check_inventory (CRATE_DATA *crate, VOID **err_queue)
    {
    //this function include the special handling for SCM/DutBoard modules on testhead
    SLOT_DATA *board = 0;
    COUNT      n = crate->board_ct;
    int i = 0;

    TRACE trace("check_inventory");
    if (! (HSS_BUS_CRATE == crate->num))  // skip crate for hss
        {
		SLOT_DATA *bp_data = bp_brd_slot(crate);
		if ( !check_if_crate_match ( crate, bp_data, err_queue ))
            crate->error = YES ;
    
		if ( !check_if_legal ( crate, bp_data, err_queue ))
            crate->error = YES ;
        }

    //for VX250/VX500 test head, we can not inventory PECHF cards until it's powered up
    if (!using_sim && Is_TH_Crate(crate->num) && digitalCrateType < EVX_VX4)
        {
        for (i = 0, board = crate->board_data + n - 1; i < crate->board_ct; i++, board--)
            {
            if (board->slot >= SLOT_J2001) //pec cards
                --n; //decrease synchro board number
            else
                break;  //we know the slot number is ordered
            }
        }
    //now 'n' is the number of boards in this crate that can be inventoried
    for ( board = crate->board_data ; n ; n--, board++ )
        { 
        switch (board->slot)
            {
            /* any part number is legal for socket adapters, swap blocks, and socket modules, so
             * skip any checking
             */
            case SLOT_SA:
            case SLOT_SB:
            case SLOT_SM1:
            case SLOT_SM2:
            case SLOT_SM3:
            case SLOT_SM4:
            case SLOT_SM5:
            case SLOT_SM6:
            case SLOT_SM7:
            case SLOT_SM8:
                //set pseudo config for the  socket adapters, swap blocks, and socket modules, so
                //if hardware exists they will be inventoried (they can not be configured in user_config)
                if (board->data.id)
                    set_board_pseudo_config(board); //if board exists, set pseudo config

                //special case for handling SCM DC_VERIFY (865-2818-00)
                if (board->slot == SLOT_SB && board->data.id == 2818)
                    {
                    //add the same data at slot SLOT_SA (duplicate it for slot 1001)
                    //in order to not fail directed cal
#if 0
                    SLOT_DATA dup_slot = NULL_INIT_SLOT_DATA;
                    dup_slot.slot = SLOT_SA;
                    dup_slot.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
                    *(dup_slot.data) = *(board->data); //copy data
#else
					SLOT_DATA dup_slot;
					memset( &dup_slot, 0, sizeof( dup_slot ) );
                    dup_slot.slot = SLOT_SA;
                    dup_slot.data = board->data; //copy data
#endif
                    set_board_pseudo_config(&dup_slot); //set pseudo config
                    add_slot_sorted(crate->num, &dup_slot); //add this duplicated slot
                    }
                break;

            default:
                if (!(crate->num == HSS_BUS_CRATE))  // if non-hss crates
                    {
                    if (!check_if_match( crate, board, err_queue ))
                        crate->error = YES;
                    }
                else  
                    {
                    // hss crate: guser_config uses "box #" instead of slot, so make error messages match
                    if (!check_if_hss_match( crate, board, err_queue ))
                        crate->error = YES;
                    }
            
                if ( !check_if_legal ( crate, board, err_queue ))
                    crate->fatal_error = YES ;  /*** Changed from error to fatal_error , Ross ***/

                if (!check_hss_entry ( crate, board, err_queue ))
                    crate->fatal_error = YES ;

                break;
            }
        }

    return ;
    }

static BOOL check_hss_entry(CRATE_DATA *crate, SLOT_DATA *board, VOID ** err_queue)
    {
    BOOL sts_ok = TRUE;
    
    /* if there is no user_config entry, don't do any checking */
    if ( board->config )
        {
        /* There is only an error if we have declared an HSS box we dont have */
        if ( ( board->config->hssbox   != BAD_HSS_BOX_OR_SLOT) &&
             ( board->data.hss_ptr    == NULL               ) &&
             ( ! using_sim                                 )  )
            {
            pr ( P_BTUP, "ERROR - Crate %d: Slot %d: Declared HSS hardware missing part %d box %d\n",
                 crate->num, board->slot, board->data.id, board->config->hssbox ) ;
            pr_queue_add ( err_queue, P_BTUP, crate->num, board->slot, "Declared HSS hardware missing part %d box %d\n",
                           board->data.id, board->config->hssbox ) ;
            board->dev_type = DEV_UNCONFIGURED ;
            if( board->config->optional != TRUE )  sts_ok = FALSE;
            }
        }
    return sts_ok;
    }

/*-h- VOID check_fusion_inventory (CRATE_DATA *crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to check
 *
 *  check the slots in a fusion HF digital crate
 */
VOID check_fusion_inventory (CRATE_DATA *crate, VOID **err_queue)
    {
    SLOT_DATA *board = 0;
    COUNT      n = 0;
              
    TRACE trace("check_fusion_inventory");

    //no backplane check
    for ( n = crate->board_ct, board = crate->board_data ; n ; n--, board++ )
        { 
        if ( !check_if_match ( crate, board, err_queue ))
            crate->error = YES ;
            
        if ( !check_if_legal ( crate, board, err_queue ))
            crate->fatal_error = YES ;  /*** Changed from error to fatal_error , Ross ***/
        }

    return ;
    }
/*-h- BOOL check_if_crate_match (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue)
 *
 * Checks to see that the board id and variation match the user
 * configured board data.  Checks the serial number but ignores
 * unmatched serial numbers.
 *....................................................................
 */
BOOL check_if_crate_match (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue)
    {
    BOARD_DATA *config = 0;      
    WORD        crate_rev_level = 0;
    WORD        found_rev_level = 0;
    BOARD_DATA *data = 0;
              
    TRACE trace("check_if_crate_match");

	printf ( "   check_if_crate_match : slot %d  config %p\n", board->slot, board->config ); 

    /* If unconfigured board, make note if board present.*/
    if ( !board->config )
        {
        if ( board->data.id )
            {
            pr ( P_BTUP, "Note - Slot %d: Unconfigured crate (part number %d) found.\n",
                 board->slot, board->data.id ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Unconfigured crate (part number %d) found.\n",
                          board->data.id ) ;
            board->dev_type = DEV_UNCONFIGURED ; //user did not configure the slot(but found)
            }
        else
            {
            board->dev_type = DEV_MISSING ;//not configured and not found(empty slot)
            }
        return ( YES ) ;
        }

    /* If board not present, return NO unless optional. */
    config = &(board->config->board_spec) ;
    data   = &(board->data) ;

    if ( !data )
        {
        board->dev_type = DEV_MISSING ; //not found (configured)

        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Optional part # %d not found.\n",
                 board->slot, config->id ) ;
            pr_queue_add ( err_queue, P_BTUP, crate->num, board->slot, "Optional part # %d not found.\n",
                           config->id ) ;
            return ( YES ) ; //for optional slot, it's ok to miss
            }
        else
            {
            if ( board->slot != SLOT_BP )
                {
                /* pr ( P_BTUP | P_OCS | P_ERROR, "ERROR - Slot %d: Required part # %d not found.\n",
                 */
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Required part # %d not found.\n",
                     board->slot, config->id ) ;
                pr_queue_add ( err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Required part # %d not found.\n",
                               config->id ) ;
                }
            return ( NO ) ;
            }
        }

    /*  Until a smarter check can be added, set the slot's dev_type equal to its
     *  configured type.  Second comment start flags this kluge.
     */
    board->dev_type = board->config->dev_type ;

    /* If crate rev level and user_config rev level do not match give warning */             
    crate_rev_level = crate->crate_rev_level ;
    found_rev_level = major_rev_id (data->rev_level) ;
    
    if ( crate_rev_level != found_rev_level)
        {
	char cr_rev[3], fd_rev[3];

	cr_rev[0] = crate_rev_level >> 8;
	cr_rev[1] = crate_rev_level & 0xff;
	cr_rev[2] = 0x00;

	fd_rev[0] = found_rev_level >> 8;
	fd_rev[1] = found_rev_level & 0xff;
	fd_rev[2] = 0x00;

        pr ( P_BTUP, "Warning - Crate %d: Expected rev level %.2s instead found %.2s.\n",
             crate->num, &cr_rev, &fd_rev );
        pr_queue_add ( err_queue, P_BTUP, crate->num, board->slot, "Expected rev level %.2s instead found %.2s.\n",
                       &cr_rev, &fd_rev );
        }


    /* If board ids or variations do not match, return NO unless optional. */
    if ( config->id != data->id ) //part number not match
        {
        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Expected optional part # %d, found %d.\n",
                 board->slot, config->id, data->id ) ;
            pr_queue_add ( err_queue, P_BTUP, crate->num, board->slot, "Expected optional part # %d, found %d.\n",
                           config->id, data->id ) ;
            }
        else
            {
            if ( board->slot == SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Backplane: Expected part # %d, found %d.\n",
                     config->id, data->id ) ;
                pr_queue_add ( err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Backplane: Expected part # %d, found %d.\n",
                               config->id, data->id ) ;
                }
            else
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Expected required part # %d, found %d.\n",
                     board->slot, config->id, data->id ) ;
                pr_queue_add ( err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Expected required part # %d, found %d.\n",
                               config->id, data->id ) ;
                }
            return ( NO ) ;
            }
        }

    if ( config->variation != data->variation )
        {
        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Expected optional part variation # %d, found %d.\n",
                 board->slot, config->variation, data->variation ) ;
            pr_queue_add ( err_queue, P_BTUP, crate->num, board->slot, "Expected optional part variation # %d, found %d.\n",
                           config->variation, data->variation ) ;
            }
        else
            {
            if ( board->slot == SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Backplane: Expected variation # %d, found %d.\n",
                     config->variation, data->variation ) ;
                pr_queue_add ( err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Backplane: Expected variation # %d, found %d.\n",
                               config->variation, data->variation ) ;
                }
            else
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Expected variation # %d, found %d.\n",
                     board->slot, config->variation, data->variation ) ;
                pr_queue_add ( err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Expected variation # %d, found %d.\n",
                               config->variation, data->variation ) ;
                }
            return ( NO ) ;
            }
        }

    /* If serial numbers do not match, make note. */
    if (( config->snum != WILDCARD ) && ( config->snum != data->snum ))
        {
	char cchar = config->snum >> 24;
	char dchar = data->snum >> 24;

        if ( board->slot == SLOT_BP )
            {
            pr ( P_BTUP, "Note - Backplane: Expected serial number %c%d found %c%d.\n",
                 isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                 isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            pr_queue_add(err_queue, P_BTUP, crate->num, board->slot, "Backplane: Expected serial number %c%d found %c%d.\n",
                         isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                         isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            }
        else
            {
            pr ( P_BTUP, "Note - Slot %d: Expected serial number %c%d found %c%d.\n",
                 board->slot,
                 isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                 isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Expected serial number %c%d found %c%d.\n",
                          isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                          isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            }
        }
    return ( YES ) ;
    }

/*-h- BOOL check_if_match (SLOT_DATA *board)
 *
 *      SLOT_DATA   *board ;
 *
 * Checks to see that the board id and variation match the user
 * configured board data.  Checks the serial number but ignores
 * unmatched serial numbers.
 *
 * Added crate information for debug error
 *....................................................................
 */
BOOL check_if_match (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue)
    {
    BOARD_DATA *config = 0;
    BOARD_DATA *data = 0;
              
    TRACE trace("check_if_match");


	printf ( "   check_if_match : slot %d  config %p\n", board->slot, board->config ); 

    /* If unconfigured board, make note if board present.*/
    if ( !board->config ) //not configured
        {
        if ( board->data.id ) //present
            {
            pr ( P_BTUP, "Note - Slot %d: Unconfigured board (part number %d) found.\n",
                 board->slot, board->data.id ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Unconfigured board (part number %d) found.\n",
                          board->data.id ) ;
            board->dev_type = DEV_UNCONFIGURED ; //not configured but exist
            }
        else
            {
            board->dev_type = DEV_MISSING ; //not configured and does not exist
            }
        return ( YES ) ;
        }
    
    /* If board not present, return NO unless optional. */
    config = &(board->config->board_spec) ;
    data   = &(board->data) ;

    if ( !data )
        {
        board->dev_type = DEV_MISSING ; //configured but does not exist

        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Optional part # %d not found.\n",
                 board->slot, config->id ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Optional part # %d not found.\n",
                          config->id ) ;
            return ( YES ) ;
            }
        else
            {
            if ( board->slot != SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Required part # %d not found.\n",
                     board->slot, config->id ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Required part # %d not found.\n",
                              config->id ) ;
                }
            return ( NO ) ;
            }
        }
    
    /*  Until a smarter check can be added, set the slot's dev_type equal to its
     *  configured type.  Second comment start flags this kluge.
     */
    board->dev_type = board->config->dev_type ; //configured and exist - check it
   
    /* If board ids or variations do not match, return NO unless optional.*/
    if ( config->id != data->id ) 
        {
        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Expected optional part # %d, found %d.\n",
                 board->slot, config->id, data->id ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Expected optional part # %d, found %d.\n",
                          config->id, data->id ) ;
            }
        else
            {
            if ( board->slot == SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Backplane: Expected part # %d, found %d.\n",
                     config->id, data->id ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Backplane: Expected part # %d, found %d.\n",
                              config->id, data->id ) ;
                }
            else
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Expected required part # %d, found %d.\n",
                     board->slot, config->id, data->id ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Expected required part # %d, found %d.\n",
                              config->id, data->id ) ;
                }
            return ( NO ) ;
            }
        }

    if ( config->variation != data->variation )
        {
        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Expected optional part variation # %d, found %d.\n",
                 board->slot, config->variation, data->variation ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Expected optional part variation # %d, found %d.\n",
                          config->variation, data->variation ) ;
            }
        else
            {
            if ( board->slot == SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Backplane: Expected variation # %d, found %d.\n",
                     config->variation, data->variation ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Backplane: Expected variation # %d, found %d.\n",
                              config->variation, data->variation ) ;
                }
            else
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Expected variation # %d, found %d.\n",
                     board->slot, config->variation, data->variation ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Expected variation # %d, found %d.\n",
                              config->variation, data->variation ) ;
                }
            return ( NO ) ;
            }
        }

    /* If serial numbers do not match, make note.*/
    if (( config->snum != WILDCARD ) && ( config->snum != data->snum ))
        {
	char cchar = config->snum >> 24;
	char dchar = data->snum >> 24;

        if ( board->slot == SLOT_BP )
            {
            pr ( P_BTUP, "Note - Backplane: Expected serial number %c%d found %c%d.\n",
                 isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                 isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            pr_queue_add(err_queue, P_BTUP, crate->num, board->slot, "Backplane: Expected serial number %c%d found %c%d.\n",
                         isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                         isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            }
        else
            {
            pr ( P_BTUP, "Note - Slot %d: Expected serial number %c%d found %c%d.\n",
                 board->slot,
                 isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                 isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Expected serial number %c%d found %c%d.\n",
                          isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                          isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            }
        }
    return ( YES ) ;
    }

/*-h- BOOL check_if_hss_match (SLOT_DATA *board)
 *
 *      SLOT_DATA   *board ;
 *
 * Checks to see that the board id and variation match the user
 * configured board data.  Checks the serial number but ignores
 * unmatched serial numbers.
 *....................................................................
 */
BOOL check_if_hss_match (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue)
    {
    BOARD_DATA *config = 0;
    BOARD_DATA *data = 0;
              
    TRACE trace("check_if_hss_match");


	printf ( "   check_if_hss_match : slot %d  config %p\n", board->slot, board->config ); 

    /* If unconfigured board, make note if board present.*/
    if ( !board->config ) //not configured
        {
        if ( board->data.id) //present
            {
	    if (SLOT_TO_HSS_BOX(board->slot) != 256) /* Don't flag SSBI board */
	    	{
            	pr ( P_BTUP, "Note - Box %d: Unconfigured board (part number %d) found.\n",
                 	SLOT_TO_HSS_BOX(board->slot), board->data.id ) ;        
            	pr_queue_add (err_queue, P_BTUP, crate->num,SLOT_TO_HSS_BOX(board->slot), "Unconfigured board (part number %d) found.\n",
                          board->data.id ) ;
		}
            board->dev_type = DEV_UNCONFIGURED ; //not configured but exist
            }
        else
            {
            board->dev_type = DEV_MISSING ; //not configured and does not exist
            }
        return ( YES ) ;
        }
    
    /* If board not present, return NO unless optional. */
    config = &(board->config->board_spec) ;
    data   = &(board->data) ;

    if ( !data )
        {
        board->dev_type = DEV_MISSING ; //configured but does not exist

        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Optional part # %d not found.\n",
                 SLOT_TO_HSS_BOX(board->slot), config->id ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, SLOT_TO_HSS_BOX(board->slot), "Optional part # %d not found.\n",
                          config->id ) ;
            return ( YES ) ;
            }
        else
            {
            if ( board->slot != SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Required part # %d not found.\n",
                     SLOT_TO_HSS_BOX(board->slot), config->id ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, SLOT_TO_HSS_BOX(board->slot), "Required part # %d not found.\n",
                              config->id ) ;
                }
            return ( NO ) ;
            }
        }
    
    /*  Until a smarter check can be added, set the slot's dev_type equal to its
     *  configured type.  Second comment start flags this kluge.
     */
    board->dev_type = board->config->dev_type ; //configured and exist - check it
   
    /* If board ids or variations do not match, return NO unless optional.*/
    if ( config->id != data->id ) 
        {
        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Expected optional part # %d, found %d.\n",
                 SLOT_TO_HSS_BOX(board->slot), config->id, data->id ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, SLOT_TO_HSS_BOX(board->slot), "Expected optional part # %d, found %d.\n",
                          config->id, data->id ) ;
            }
        else
            {
            if ( board->slot == SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Backplane: Expected part # %d, found %d.\n",
                     config->id, data->id ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, SLOT_TO_HSS_BOX(board->slot), "Backplane: Expected part # %d, found %d.\n",
                              config->id, data->id ) ;
                }
            else
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Expected required part # %d, found %d.\n",
                     SLOT_TO_HSS_BOX(board->slot), config->id, data->id ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, SLOT_TO_HSS_BOX(board->slot), "Expected required part # %d, found %d.\n",
                              config->id, data->id ) ;
                }
            return ( NO ) ;
            }
        }

    if ( config->variation != data->variation )
        {
        if ( board->config->optional )
            {
            pr ( P_BTUP, "Note - Slot %d: Expected optional part variation # %d, found %d.\n",
                 SLOT_TO_HSS_BOX(board->slot), config->variation, data->variation ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, SLOT_TO_HSS_BOX(board->slot), "Expected optional part variation # %d, found %d.\n",
                          config->variation, data->variation ) ;
            }
        else
            {
            if ( board->slot == SLOT_BP )
                {
                pr ( P_BTUP | P_OCS, "ERROR - Backplane: Expected variation # %d, found %d.\n",
                     config->variation, data->variation ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, SLOT_TO_HSS_BOX(board->slot), "Backplane: Expected variation # %d, found %d.\n",
                              config->variation, data->variation ) ;
                }
            else
                {
                pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Expected variation # %d, found %d.\n",
                     SLOT_TO_HSS_BOX(board->slot), config->variation, data->variation ) ;
                pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, SLOT_TO_HSS_BOX(board->slot), "Expected variation # %d, found %d.\n",
                              config->variation, data->variation ) ;
                }
            return ( NO ) ;
            }
        }

    /* If serial numbers do not match, make note.*/
    if (( config->snum != WILDCARD ) && ( config->snum != data->snum ))
        {
	char cchar = config->snum >> 24;
	char dchar = data->snum >> 24;

        if ( board->slot == SLOT_BP )
            {
            pr ( P_BTUP, "Note - Backplane: Expected serial number %c%d found %c%d.\n",
                 isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                 isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            pr_queue_add(err_queue, P_BTUP, crate->num, board->slot, "Backplane: Expected serial number %c%d found %c%d.\n",
                         isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                         isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            }
        else
            {
            pr ( P_BTUP, "Note - Slot %d: Expected serial number %c%d found %c%d.\n",
                 board->slot,
                 isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                 isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            pr_queue_add (err_queue, P_BTUP, crate->num, board->slot, "Expected serial number %c%d found %c%d.\n",
                          isprint(cchar) ? (cchar) : ' ', config->snum & SNUM_MASK,
                          isprint(dchar) ? (dchar) : ' ', data->snum & SNUM_MASK ) ;
            }
        }
    return ( YES ) ;
    }

/*-h- static BOOL check_if_legal (CRATE_DATA *crate, SLOT_DATA *board)
 *
 *          SLOT_DATA *board ;
 *
 *  Check if board is a legal board for the slot.  If legal board,
 *  return YES. 
 *.....................................................................
 */
static BOOL check_if_legal (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue)
    {
    COUNT    n = 0;
    WORD   *type = 0;
    WORD    id = 0;
    WORD    var = 0;
    BOOL    is_bp = NO;
    WORD    bkpln_id = 0;
    WORD    bkpln_var = 0;
    TEXT   *bd_name = NULL;

    TRACE trace("check_if_legal");
    if ( !board->data.id )      
        {
        return ( YES ) ;
        }

    id  = board->data.id;
    var = board->data.variation;
    is_bp = ( board->slot == SLOT_BP || board->slot == SLOT_J2000 ); /* Test for HFi Digital BP's */
    

    for ( n = board->info->ct, type = board->info->legal_type ;
          n ; n--, type += 2 )
        {
        if (TYPE_ANY_BOARD_OK == type[0])
            {
            return (YES) ;
            }
        if (id == type[0])
            {
            if (is_bp)
                {

                if ((type[1] & EXACT_MATCH_REQUIRED) == 0)
                    {
                    /* allow board variation >= table value */
                    if (var >= type[1])
                        {
                        return (YES) ;
                        }
                    }
                /* otherwise, we need an exact match on variation */
                else 
                    {
                    if (var == ( type[1] & ~EXACT_MATCH_REQUIRED ))
                        {
                        return (YES) ;
                        }
                    }
                }             
            /* 10/01/93, pk - fixed SPR #4042 (see note at top of file), by
             *      explicitly looking for the PSH_3X_24V board type, and only
             *      allowing an exact variation match to be legal if CRATE is
             *      an AC, or HPC test head crate; if an HT TH CRATE, allow -00,
             *      or higher
             */
            else if (id == TYPE_PSH_3X_24V)
                {
                switch (crate->crate_type)
                    {
                    case CRATE_TH_SM:
                    case CRATE_TH_HPC:
                    case CRATE_TH_HPC_240:
                        if (var == type[1])
                            {
                            return(YES);
                            }
                        break;

                    default:
                        if (var >= type[1])
                            {
                            return (YES) ;
                            }
                        break;
                    }
                }
            else
                {
                if (var >= type[1])
                    {
                    return (YES) ;
                    }
                }
            }
        }

    /* The entry is about to fail here.  Let's check the user test head table
     * in the powerup tables to see if this is a user card slot.  If it is, then
     * check in the user test head card databases to see if it is present.
     */
	SLOT_DATA *bp_data = bp_brd_slot(crate);
	if ( bp_data && bp_data->data.id )
		{
		bkpln_id  = bp_data->data.id;
		bkpln_var = bp_data->data.variation;
		}

    if ( crate->board_data )
        {
        bd_name = board->brd_name;
        }

    /* If this is a testhead crate, a user card slot, and if there is an entry in
     * one of the user testhead card databases that matches name, id, and var, then
     * live and let live.
     */
    if ( Is_TH_Crate(crate->num) &&
         is_a_user_slot ( user_slot_tab, user_slot_ct, bkpln_id, bkpln_var, board->slot ) &&
         ( is_a_uth_entry (  LTX_UTH_DEF_TAB,  bd_name, id, var ) ||  //this requires the uth table be created before
           is_a_uth_entry (  USER_UTH_DEF_TAB, bd_name, id, var )  ))
        {
        return (YES) ;
        }

    //if we reach here - it's illegal device
    board->dev_type = DEV_ILLEGAL ;

    if ( is_bp && (board->slot == SLOT_J2000) )
        {
		pr ( P_BTUP | P_IO, "ERROR - HFi TH CRATE: %s, Slot %d: Illegal Dig Backplane found (%d-%02d).\n",get_crate_name(crate), board->slot, id, var ) ;
        pr_queue_add (err_queue, P_BTUP | P_IO, crate->num, board->slot, "ERROR - HFi TH CRATE: Illegal Dig Backplane found (%d-%02d).\n", id, var ) ;
        }
    else if ( is_bp )
        {
        pr ( P_BTUP | P_OCS, "ERROR - Backplane: Illegal board found (%d-%02d).\n", id, var ) ;
        pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Backplane: Illegal board found (%d-%02d).\n", id, var ) ;
        }
    else
        {
        pr ( P_BTUP | P_OCS, "ERROR - Slot %d: Illegal board found (%d-%02d).\n", 
             board->slot, id, var ) ;
        pr_queue_add (err_queue, P_BTUP | P_OCS, crate->num, board->slot, "Illegal board found (%d-%02d).\n", 
                      id, var ) ;
        }

    return ( NO ) ;
    }

/*-h- VOID crate_power_off (CRATE_DATA *crate)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to power off
 *
 *  Sends command to TC to turn crate power off.
 */    
VOID crate_power_off (CRATE_DATA *crate)
    {
    WORD         mask = 0;
    
    TRACE trace("crate_power_off");
    if ( using_sim || crate->num == TC_CRATE_NUM ) //is VME crate always power on?
        {
        return ;
        }

    /* Determine enable mask for this crate */
    if ( Is_TH_Crate(crate->num) )
        mask = 0 ;
    else
        {
        LINES *pwr_lines = get_crate_ps_pwrlines(crate->num);        
        mask = pwr_lines->power_ff_clk + pwr_lines->other_ena ;
        }

    //no return result
    return ;
    }

/*-h- VOID crate_message (CRATE_DATA *crate, TEXT *msg)
 *
 *          CRATE_DATA *crate   pointer to CRATE_DATA struct for crate to talk about
 *          TEXT *msg ;
 */
VOID crate_message(CRATE_DATA *crate, const char *msg)
    {
    TRACE trace("crate_message");
    if ( crate->num == TC_CRATE_NUM )
        pr ( P_BTUP, "TC %s\n", msg ) ;
    else if ( Is_TH_Crate(crate->num) )
        {
        if ( (digitalCrateType >= EVX_VX4) )
            pr ( P_BTUP, "HFi Digital TH %d %s\n", crate->head, msg ) ;
        else    
            pr ( P_BTUP, "TH %d %s\n", crate->head, msg ) ;
        }
    else if ( crate->num == COOLER_CRATE_NUM )
        pr ( P_BTUP, "FUSION_L2L_COOLER %s\n", msg ) ;
    else if ( crate->num == VX250_DIG0_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            pr ( P_BTUP, "VX250_DIG0 %s\n", msg ) ;
        else if (digitalCrateType == EVX_VX500)
            pr ( P_BTUP, "VX500_DIG0 %s\n", msg ) ;
        }
    else if ( crate->num == VX250_DIG1_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            pr ( P_BTUP, "VX250_DIG1 %s\n", msg ) ;
        else if (digitalCrateType == EVX_VX500)
            pr ( P_BTUP, "VX500_DIG1 %s\n", msg ) ;
        }
    else if ( crate->num == VX250_DIG2_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            pr ( P_BTUP, "VX250_DIG2 %s\n", msg ) ;
        else if (digitalCrateType == EVX_VX500)
            pr ( P_BTUP, "VX500_DIG2 %s\n", msg ) ;
        }
    else if ( crate->num == VX250_DIG3_CRATE_NUM )
        {
        if (digitalCrateType == EVX_VX250)
            pr ( P_BTUP, "VX250_DIG3 %s\n", msg ) ;
        else if (digitalCrateType == EVX_VX500)
            pr ( P_BTUP, "VX500_DIG3 %s\n", msg ) ;
        }
    else 
        pr ( P_BTUP, "Crate %d(%s) %s\n", crate->num,
			 get_crate_name(crate),
             msg ) ;

    return ;
    }


/*-h- VOID make_resource_table ()
 *
 *  Send to the TC information neccessary to create the resource
 *  table for the system.
 *....................................................................
 */
VOID make_resource_table ()
    { 
    CRATE_DATA *crate = 0;
    COUNT       cr = 0;
              
    TRACE trace("make_resource_table");
    if ( debug_pwrup )
        pr ( P_BTUP, "\n.. Creat resource table entries.\n" ) ;

    for ( cr = 0 ; cr <= MAX_CRATE_NUM ; cr++ )
        {
        /* Check if crate configured and powered up.
         */
        crate = get_crate(cr);
        if ( crate )
            {
            if ( crate->powerup )
                {
                install_crate_resources (crate) ;
                }
            }
        }
    send_new_mtm_entries () ;
                                     
    }

/*-h- BOOL tmid_present (COUNT tmid)
 *
 *  Check if TM with the given tmid exists.  Returns YES if found. NO otherwise.
 */
BOOL tmid_present (COUNT tmid)
    {
    //the treat for DPRO is special, because it is not a regular cadence
    //TM(i.e. not TC related); it is a digital TM and has no crate/board
    //configuration information on cadence side, take it as present

    //this may change now, actually in the new process model, dpro board information is available
    //at power up - yux 06/10/2003
    //if (tmid == TM_DPRO)
    //    return TRUE;
    
    CRATE_DATA *crate = 0;
    SLOT_DATA  *board = 0;
    COUNT       n = 0, cr = 0;
    
    TRACE trace("tmid_present");
    if ( debug_pwrup )
        pr ( P_BTUP, ".. looking for tmid %d\n", tmid );

    for ( cr = 0 ; cr < CRATE_DATA_TBL_SIZE ; cr++ )
        {
        if ( !( crate = get_crate(cr) ))
            continue ;

        for ( n = crate->board_ct, board = crate->board_data ;
              n ; n--, board++ )
            {
            if (board->tm_config && board->data.id )
                {
                if ( board->tm_config->tmid == tmid )
                    {
                    if ( debug_pwrup )
                        pr ( P_BTUP, "  .. found tmid %d\n", board->tm_config->tmid );

                    return (YES);
                    }
                }
            }
        }                 
    for (n = 0; n < MTM_TBL_SIZE; n++)
        {
        if (tmid == mtm_table[n].mtmid)
            {
            if ( debug_pwrup )
                {
                pr ( P_BTUP, "  .. found mtmid %d, which %s sent to tc.\n", 
                     mtm_table[n].mtmid, 
                     (mtm_table[n].sent_to_tc ? "was" : "was not")
                     );
                }
            if (mtm_table[n].sent_to_tc)
                {
                return (YES) ;
                }
            }
        }
    return (NO);
    }

/*-h- BOOL tmid_found (COUNT tmid)
 *
 *  Calls tmid_present() to see that TM with tmid is found.
 *  Returns YES if found. NO otherwise.
 */
BOOL tmid_found (COUNT tmid)
    {
    return (tmid_present (tmid));
    }

/*-h- VOID th_resources ()
 *
 *      COUNT   head_no         which head to add...
 *   
 *  Add the test head tm's to the TC resource table.
 */
VOID th_resources ()
    { 
    CRATE_DATA *crate ;
            
    TRACE trace("th_resources");
    if ( debug_pwrup )
        pr ( P_BTUP, ".. Creat TH resources for head\n") ;

    /* Check if test head is configured. */

    crate = get_crate(TH_Ctab_Index);
    if ( crate )
        {
        install_crate_resources (crate) ;
        send_new_mtm_entries () ;
        }
                              
    return ;
    }

/*-h- VOID install_crate_resources (CRATE_DATA *crate)
 *
 *  For all possible head sets, inform the TC of all TMs which exist
 *  in the given crate for that set.
 *  
 *........................................................................
 *                                                                       :
 *  Note that the time this routine takes to run increases exponentially :
 *  with head_count so that as more heads are added to the system, this  :
 *  routine will need improving.                                         :
 *                                                                       :
 *.......................................................................:
 */
VOID install_crate_resources (CRATE_DATA *crate)
    {
    BOOL            tc_chan_open = NO;
    COUNT           n = 0 ;
    SLOT_DATA       *board = 0;
    WORD            head_set = 1; //hard coded

    TRACE trace("install_crate_res");
    /* Check if crate configured and powered up. */

    if ( (crate != NULL) && (crate->powerup) )
        {
            {
            tc_chan_open = NO ;

            /* for all boards in crate */

            for ( n = crate->board_ct, board = crate->board_data ;
                  n ; n--, board++ )
                {
                /* If tmid assigned and board exists, send resource table entry. */

                if ( board->tm_config && board->data.id && (board->head == head_set) )
                    {
                    /* following "if" block added so that async_th_powerup does not re-init
                     * the th_matrix and wipe out the th matrix stored states (spr #3560) */
                    if ( !(board->tm_config->mtm_ctrl_id == TM_TH_MATRIX && th_powerup_async) )
                        {
                        //install the board resource directly instead of sending info
                        send_tc_res_ent ( crate->num, board->tm_config, board->info->addr.tm_en ) ;
                        check_tm_for_mult (board->tm_config) ;
                        }

                    if ( board->tm_config->tmid == TM_PH_CONTROL )
                        {
                        ph_ok = YES ;
                        }
                    }
                } /* end for all boards in crate */
            }  /* end for all head sets */
        }
    }

/*-h- VOID send_tc_res_ent (COUNT cc, TMID_CONFIG *tm, COUNT tmen)
 *
 *          COUNT         cc ;        - crate controller number
 *          TMID_CONFIG  *tm ;        - tm configuration entry
 *          COUNT         tmen ;      - tm enable
 *
 * Send a resource table entry to the TC.
 *....................................................................
 */
static VOID send_tc_res_ent (COUNT cc, TMID_CONFIG *tm, COUNT tmen)
    {
    RRT_ENTRY_HDR  entry ;
    WORD           cctm ;
              
    TRACE trace("send_tc_res_ent");

    entry.tmid        = tm->tmid ;
    entry.tc_based    = tm->tc_based ;
    entry.use_socket  = tm->use_socket ;
    entry.is_multiple = NO ;
    entry.bank        = tm->ctrl_number ;
    
    if ( (cc == NO_CRATE) || (tmen == NO_EN) )
        cctm = 0 ;
    else
        cctm = Built_CCTM (cc, tmen) ;

    //call fixrrt directly - see tc/tc_fixrrt.c
    fixrrt_sgl(entry, cctm);
    
    if ( debug_pwrup )
        {
        pr ( P_BTUP, ".. added TM %d to rtab\n", tm->tmid );
        printf ("........crate %d, tmen %d ==> cctm 0x%.8x\n", cc, tmen, cctm) ;
        printf ("............tc_based %s, bank %d\n", BTXT(tm->tc_based), tm->ctrl_number) ;
        }

    return ;
    }


/*-h- VOID check_tm_for_mult (TMID_CONFIG *tm)
 *
 *          TMID_CONFIG    *tm ;    - tm's configuration
 *
 * Checks if the tm is a multiple type tm.  If it is, adds the
 * entry to its multiple tm entry.
 *....................................................................
 */
VOID check_tm_for_mult (TMID_CONFIG *tm)
    {
    COUNT           n = 0;
    HEAD_ID_TYPE    hd = 0;

    TRACE trace("check_tm_for_mult");
    
    if (tm->mtm_ctrl_id != TM_ILLEGAL)
        {                               /* this is a multiple tm member */
        n = 0 ;
        while ( (mtm_table[n].mtmid != TM_ILLEGAL)
                && (mtm_table[n].mtmid != tm->mtm_ctrl_id)
                && (n < MTM_TBL_SIZE)
                )
            {
            n++ ;
            }
        if (mtm_table[n].mtmid == TM_ILLEGAL) //found an empty space
            {
            mtm_table[n].mtmid      = tm->mtm_ctrl_id ;
            mtm_table[n].tc_based   = tm->tc_based ;
            }
        if (mtm_table[n].mtmid != tm->mtm_ctrl_id) //table full and can't add more
            {
            /* The multiple entry will not be added, but power up can continue.
             * The TC will be short the multiple entry, but will otherwise be ok.
             */
            panic (NO, NULL, "mtm_table too small to add mtm %d to support tm %d\n",
                   tm->mtm_ctrl_id, tm->tmid );
            }
        else
            {
            mtm_table[n].tmid_list[tm->ctrl_number - 1] = tm->tmid ;
            }
        }
    }

/*-h- VOID send_new_mtm_entries ()
 *
 *  
 *  Send multiple type tm resource table entries.
 *...................................................................
 */
static VOID send_new_mtm_entries ()
    {
    RRT_ENTRY_HDR   entry ;
    MTM_CONFIG     *mtm = 0;
    COUNT           n = 0, i = 0;
    COUNT           b = 0;
    WORD            mtm_c[MAX_MTM_MEM_CT+1] = {0}; //the list
    
    TRACE trace("send_new_mtm_entries");

    entry.is_multiple = YES ;
    entry.bank        = NO_BANK ;

    for (n = 0, mtm = mtm_table ; n < MTM_TBL_SIZE ; n++, mtm++)
        {
        if ( (mtm->mtmid != TM_ILLEGAL) && (! mtm->sent_to_tc) )
            {
            entry.tmid      = mtm->mtmid ;
            entry.tc_based  = mtm->tc_based ;
            i = 0;
            for (b = 0 ; b < MAX_MTM_MEM_CT ; b++)
                {
                if (mtm->tmid_list[b] != TM_ILLEGAL)
                    {
                    mtm_c[i++] = mtm->tmid_list[b];
                    }
                }
            //zero the last word
            mtm_c[i] = 0;
            //call fixrrt to do it
            fixrrt_mult(entry, mtm_c);
            mtm->sent_to_tc = YES ;
            }
        } /* end for entire table */
        
    return ;
    }

/*-h- VOID make_status_file ()
 *
 *  Create tester status file.
 *.....................................................................
 */
VOID make_status_file ()
    {
    CRATE_DATA *crate = 0;
    FILE       *fv = 0;
    COUNT       n = 0;
    COUNT       cr = 0;
    COUNT       tmid = 0;
    SLOT_DATA  *board = 0;
    TEXT tester_status_file[MAX_PNAME] = "";

    TRACE trace("make_status_file");

    /* create the path to the tester's status file */
    strcpy (tester_status_file, tester_dir);
    strcat (tester_status_file, "/pwrup/tester_status");
    if ( debug_pwrup ) 
        pr ( P_BTUP, ".. Making tester status file: %s.\n", tester_status_file ) ;

    if ( !( fv = fopen ( tester_status_file, "w" )))
        {
        pr ( P_BTUP | P_OCS, "ERROR - Cannot open tester status file: %s.\n", tester_status_file ) ;
        return ;
        }

    //print all existing crates - synchro, digital, extm
    for ( cr = 0 ; cr < CRATE_DATA_TBL_SIZE ; cr++ )
        {
        if ( !( crate = get_crate(cr) ))
            continue ;

		SLOT_DATA *bp_data = bp_brd_slot(crate);

        fprintf ( fv, "\ncrate %2d : %20s  %4d  %s \n",
				  cr, bp_data->brd_name, bp_data->data.id,
                  ( crate->powerup ? " on" : "off" )
                  ) ;

        for ( n = crate->board_ct, board = crate->board_data ;
              n ; n--, board++ )
            {
#if 0
            if ( board->data )
#endif
                {
                tmid = ((board->tm_config) ? board->tm_config->tmid : TM_ILLEGAL) ;
                fprintf ( fv, "   slot %3d : %20s  %4d  %3d %s%s\n",
                          board->slot, board->brd_name ? board->brd_name : "unknown board name",
                          board->data.id, tmid,
                          ((tmid == TM_ILLEGAL) ? "" : "-- "), //comment for tm name
                          ((tmid == TM_ILLEGAL) ? "" : tmid_to_tmname(tmid))
                          ) ;
                }
            }
        }

    fclose ( fv ) ;
    return ;
    }


/*-h- VOID count_tms ( CRATE_DATA *crate )
 *
 *  Counts the number of tm's
 *
 */

VOID count_tms ( CRATE_DATA *crate )

    {
    SLOT_DATA          *board = 0;
    WORD                board_no = 0;

    for ( board = crate->board_data, board_no = 0 ;
          board_no < crate->board_ct ;
          board_no++ , board++ )
        {
        if (!board)
            continue; //just to be safe
        switch( board->dev_type )
            {
            case DEV_AP_CONTROL:
                if ( board->tm_config )
                    {
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS,"crate %d slot %d head %d ctrl_number %d configured as an ap controller\n", crate->num, board->slot, board->head, board->tm_config->ctrl_number);
                    if ( board->head & 1 )
                        ld_tm_count [ TM_AP_INDEX ] |= ( 1 << (board->tm_config->ctrl_number-1) );
                    }
                break;

            case DEV_DPS_CONTROL:
                if ( board->tm_config )
                    {
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS,"crate %d slot %d ctrl_number %d configured as a dps controller\n", crate->num, board->slot, board->tm_config->ctrl_number);
                    ld_tm_count [ TM_DPS_INDEX ] |= ( 1 << (board->tm_config->ctrl_number-1) );
                    }
                break;
    
            case DEV_MS_CONTROL:
                ld_tm_count [ TM_MS_INDEX  ] = 1;
                break;

            case DEV_CPS_CONTROL:
            case DEV_PPS_CONTROL:
            case DEV_CPS_CONTROL_800:
            case DEV_PPS_CONTROL_800:
                ld_tm_count [ TM_PPS_INDEX ] = 1;
                break;

            case DEV_PVI_CONTROL:
                ld_tm_count [ TM_PVI_INDEX ] = 1;
                break;

            case DEV_RF3G_CONTROL:
                ld_tm_count [ TM_RF3G_INDEX ] = 1;
                break;

            case DEV_RFP_CONTROL:
                ld_tm_count [ TM_RFP_INDEX ] = 1;
                break;
            
            case DEV_RFMP_CONTROL:
                ld_tm_count [ TM_RFMP_INDEX ] = 1;
                break;

            case DEV_PPC603_CONTROL:
                ld_tm_count [ TM_PPC603_INDEX ] = 1;
                break;

            case DEV_SMS_DIGITAL:
            case DEV_SMS_DIGITAL_PPMC750:
                ld_tm_count [TM_SMS_INDEX] |= ( 1 << ( board->tm_config->ctrl_number - 1 ) );
                break;

            case DEV_TMU_CONTROL:
                ld_tm_count [ TM_TMU_INDEX ] = 1;
                break;

            case DEV_DPROL: //dpro-lite board - board->config->mult_ctr is used as bank number
                //if it's simulator, always count it; if hardware, requires actual board present
                if (using_sim || board->data.id)
                    ld_tm_count [ TM_DPROL_INDEX] |= (1 << ( board->config->mult_ctr) );
                break;
            case DEV_DPROPL: //dpro-plus board - board->config->mult_ctr is used as bank number
                //if it's simulator, always count it; if hardware, requires actual board present
                if (using_sim || board->data.id)
                    ld_tm_count [ TM_DPROPL_INDEX] |= (1 << ( board->config->mult_ctr) );
                break;    
            default:
                break;
            }
        }

    }

/* -h- static WORD sim_load_eeproms ( )
 * 
 *      WORD head )
 *
 *      find simulated eeprom data to load
 *
 *      Note: we'll revisit this function later after we finalized the process model
 * 
 */ 

static WORD sim_load_eeproms (  )
    {
    SLOT_DATA          *board = 0;
    WORD                board_count = 0;
    COUNT               ctab_index = 0;
    COUNT               eeprom_index = 0;
    COUNT               n = 0;
    CRATE_DATA         *check = 0;

    ctab_index = TH_Ctab_Index;
    check = get_crate(ctab_index);
    if ( (! check) ||
         (! check->board_data) ||
         (! check->board_ct) )
        {
        return 0;
        }

    //board on head
    for ( board = check->board_data,
              n = check->board_ct ; n ; n--, board++ )
        {
        if ( board->data.id )
            board_count++;
        }

    if ( board_count )
        board_count++;  //for the test head itself?
    else
        return ( board_count ); //no board installed

    for ( ctab_index = TC_CRATE_NUM ; ctab_index <= TH_CC_BASE /*MAX_CRATE_NUM*/ ; ctab_index++ )
        {                       /* for all non-head crates,//modified to include all digial/extm crates */
    if ( Not_Fusion_Pseudo_Crate(ctab_index) && (check = get_crate(ctab_index)) != NULL )
        {
        board_count++; //for backplane
        for ( board = check->board_data,
                  n = check->board_ct ; n ; n--, board++ )
            {
            if ( board->data.id )
                board_count++;
            }
        }
        }

    //create simulated eeprom data
    if ( board_count )
        {
        if (sim_eeprom_data)
            free(sim_eeprom_data);
        sim_eeprom_data = ( SIM_EEPROM_DATA *) calloc ( sizeof( SIM_EEPROM_DATA ), board_count);
        sim_eeprom_number_of_slots = board_count;

        //save it's start pointer, pass by reference 
        SIM_EEPROM_DATA *first_eeprom_data = &sim_eeprom_data[0];

        //modified to include all digial/extm crates
        for ( ctab_index = TC_CRATE_NUM ; ctab_index <= TH_CC_BASE /*MAX_CRATE_NUM*/ ; ctab_index++ )
            {                       /* for all non-head crates */
            if ( Not_Fusion_Pseudo_Crate(ctab_index) && get_crate(ctab_index) )
                {
                sim_find_eeprom_data ( first_eeprom_data, ctab_index);
                }
            }

        //for test head
        ctab_index = TH_CC_HEAD_1;
        sim_find_eeprom_data ( first_eeprom_data, ctab_index);
        }
    else
        printf ( "NO EEPROM INFO!\n" );

    return ( board_count );
    }

/* -h- static VOID sim_find_eeprom_data ( COUNT ctab_index)
 * 
 *      COUNT ctab_index
 *
 *      find the simulated eeprom data to send to the tc
 * 
 */ 

static VOID sim_find_eeprom_data ( SIM_EEPROM_DATA * &cur_eeprom_data, COUNT ctab_index)
    {
    CRATE_DATA         *crate = get_crate(ctab_index);
    SLOT_DATA          *board = 0;
    COUNT               n = 0;

    if (!crate)
        return;
    
    //then do it for all boards in the crate
    for ( board = crate->board_data,
              n = crate->board_ct ; n ; n--, board++ )
        {
        sim_build_eeprom_data( cur_eeprom_data, board, ctab_index );
        }
    return;
    }

/* -h- static VOID sim_build_eeprom_data ( SLOT_DATA *board, COUNT ctab_index )
 * 
 *      SLOT_DATA *board
 *      COUNT ctab_index
 *
 *      build the simulated eeprom data to send to the tc
 * 
 */ 

static VOID sim_build_eeprom_data ( SIM_EEPROM_DATA * &cur_eeprom_data, SLOT_DATA *board, COUNT ctab_index )
    {
    COUNT               ckn = 0;
    BYTE               *ptr = 0;

    if ( board->data.id )
        {
        cur_eeprom_data->crate_slot    = ( ctab_index << 16 ) + board->info->slot;

        cur_eeprom_data->board_id     = board->data.id;
        cur_eeprom_data->rev_level    = board->data.rev_level;
        if (~(board->data.snum))
            cur_eeprom_data->serial_num   = board->data.snum;
        else
            cur_eeprom_data->serial_num   = 0x20000000; /*  space zero */
        cur_eeprom_data->variation    = board->data.variation;
        //note: there are no good values for these, so leave it blank (0)
        cur_eeprom_data->store_count  =
            cur_eeprom_data->trans_num_hi =
            cur_eeprom_data->trans_num_lo =
            cur_eeprom_data->manuf_date   =
            cur_eeprom_data->ee_spare_1   =
            cur_eeprom_data->ee_spare_2   =
            cur_eeprom_data->ltx_error_hi =
            cur_eeprom_data->ltx_error_lo =
            cur_eeprom_data->error_date   =
            cur_eeprom_data->software_rev = 0;
        cur_eeprom_data->rework_center = 0;

        cur_eeprom_data->ck_sum_1 =
            cur_eeprom_data->ck_sum_2 = 1;

        ptr = (BYTE *) cur_eeprom_data;
        for ( ckn = 0 ; ckn <  9 ; ckn++ )
            cur_eeprom_data->ck_sum_1 += ptr [ ckn ];

        for ( ckn = 0 ; ckn < 31 ; ckn++ )
            cur_eeprom_data->ck_sum_2 += ptr [ ckn ];

#ifdef DEBUG_EEPROM
        if ( debug_pwrup )
            printf ( "cur_eeprom_data->crate_slot = %lx    board_id, etc = %d %x %lx %x\n",
                     cur_eeprom_data->crate_slot,
                     cur_eeprom_data->board_id,
                     cur_eeprom_data->rev_level,
                     cur_eeprom_data->serial_num,
                     cur_eeprom_data->variation );
#endif

        cur_eeprom_data++;
        }
    return;
    }


/*-h- static BOOL is_a_user_slot ( TH_USER_SLOT_DATA *tab, COUNT ct, WORD bkpln_id,
 *                                  WORD bkpln_var, WORD bd_slot ) 
 * 
 *       tab       - The address of the table to check
 *       ct        - The number of entries in the table
 *       bkpln_id  - The id of the backplane - used for matching a table entry
 *       bkpln_var - The variation of the backplane - used for matching a table entry
 *       bd_slot   - The slot number of the particular board
 *
 *  This routine determines whether the specified slot in the specified crate
 *  type is a user card slot.  It returns TRUE if it is a user card slot, and
 *  false if not.
 */
static BOOL is_a_user_slot ( TH_USER_SLOT_DATA *tab, COUNT ct, WORD bkpln_id,
                              WORD bkpln_var, WORD bd_slot )
    {
    COUNT i = 0;
    COUNT j = 0;

    for ( i = 0; i < ct; i++ )
        {
        if ( bkpln_id == tab[i].bkpln_id )
            {
            if ( ( bkpln_var >= tab[i].var_min ) &&
                 ( bkpln_var <= tab[i].var_max ) )
                {
                for ( j = 0; j < tab[i].num_slots; j++ )
                    {
                    if ( bd_slot == tab[i].user_slots[j] )
                        return TRUE;
                    }
                }
            }
        }
    return FALSE;
    }

