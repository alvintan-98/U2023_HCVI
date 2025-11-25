//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_load_config.cxx  --  
//
// This file contains functions that deal with load and config TMs
//////////////////////////////////////////////////////////////////////

//standard UNIX include

//ltx include
#include "include/tmid.h"
#include "include/ltx_names.h" //for LTX_SYS
#include "include/files.h"
#include "include/status_msg.h"
#include "include/strlib.h"
#include "include/debug.hxx" //for DEBUG/TRACE

#include "include/tm_setup_cmds.ph"
#include "include/tc_sts.h"

#include "include/global_opcodes.h"
#include "include/ap_global_defs.h"
#include "include/tmux_ops.h"
#include "include/tc_main.ph"

//local include
#include "include/proc_args.hxx"
#include "include/tm_load_config.hxx"
#include "include/pr_libs.hxx"
#include "include/proc_libs.hxx"
#include "include/tester_board_database.hxx"
#include "tm_loadnames.h"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h" //for byte swapping functionality
#include <sys/types.h>
#include "mtplib/mtp_client.hxx"

#define LOADED_TEXT     ((using_sim) ? "load file defined as:" : "loaded with:")

/*-h- BOOL load_tm (TEXT *fname, COUNT tmid, LWORD *status, VOID **err_queue)
 *
 *      TEXT    *fname  - ffp file 
 *      COUNT   tmid    - id of tm to load
 *      LWORD   *status - return status
 * 
 *      Load_tm loads a tm.  Puts the response to the load in rpl and 
 *      returns YES if successful, NO if not.
 */
BOOL load_tm (TEXT *fname, COUNT tmid, LWORD *status, VOID **err_queue)
    {
    TRACE trace("load_tm");
    
    //Reset tc_glb_err so a previous TM load fail won't step on this one SPR 83584
    tc_glb_err = STS_OK;

    //although DPRO(officially called DSP Receive) is also a PowerPC TM, it
    //works in completely different way than other cadence TMs(it is actually an
    //enVision TM), we treat it specially
    if (tmid == TM_DPRO)
        {
	  if (load_dpro_tm(fname, status, err_queue))
            {
              if (fname)
                  add_tm_loadname (tmid, NULL, fname);
	      return YES;
	    }
	  else
	    {
	      pr_queue_add(err_queue, P_BTUP, 
			   "Unable to load %s driver\n", tmid_to_tmname(TM_DPRO));
	      pr(P_BTUP | P_OCS, 
		 "Unable to load %s driver\n", tmid_to_tmname(TM_DPRO));
	      return NO;
	    }
        }

    //don't print this message for dpro driver, it is done inside load_dpro_tm
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_BTUP | P_OCS, "Loading %s driver ...\n", tmid_to_tmname (tmid));
    
    BOOL            accepted = NO;
    BOOL            cmd_sent = NO;
    TEXT            default_name[MAX_PNAME] = "";
    TEXT            new_file[MAX_PNAME] = "";
    TEXT            *pname = 0;
    

    cpy_str (default_name, MAX_PNAME, LTX_SYS, "/", leafname (fname), NULL);
    if (strstr (leafname (fname), "dbg") != NULL)
        pr (P_BTUP | P_OCS, "Warning - using debug driver: %s\n", fname);
    
    pname = find_file (new_file, MAX_PNAME, fname, tester_dir, LTX_SYS, NULL);

    /* If we are running the simulator and the required driver file */
    /* is unavailable ...                                           */
    //Note the logic here: if on real tester, it should load the TM driver; if
    //it's for a simulator, it just starts a simulator here.
    if (using_sim) //???
        {
        //there's no need to do anything with the driver file, call the function directly
        //with empty data - the reason we need to call the function is that so it can
        //setup some resource table about this TM
        accepted = proc_ld_tm_drvr(tmid, 0, 0, 0, status);
        }                 
    else                                
        {
        if (!pname)
            {
            pr (P_LTX_ALL, "Couldn't find file: %s\n", fname);
            if (status)
                *status = TC_FILE_NOT_OPEN; //can't open file
            return NO;
            }

        if (show_warnings)
            {
            if (strcmp (pname, default_name) != 0)
                {
                pr (P_MSG, "Warning - using: %s\n", pname);
                pr (P_MSG, "     instead of: %s\n", default_name);
                }
            }
        //for real tester, cmd is TC_LOAD_TM, tmid is 'tmid'
        accepted = proc_load_file (tmid, TC_LOAD_TM, pname, status);
        }
        

    if (accepted)
        {
        //we'll take care of this later
        add_tm_loadname (tmid, NULL, fname);
        if (!using_sim)
            pr (P_BTUP | P_OCS, " ...%s %s %s\n", tmid_to_tmname (tmid), LOADED_TEXT, fname);
        return YES;
        }
    else 
        {
        pr (P_BTUP | P_OCS, " ...%s load failed: %s\n", tmid_to_tmname (tmid));
        return NO;
        }
    }       


//TM config routines
/* static Prototypes */
static BOOL config_sms (WORD tmid, LWORD *status);
static BOOL config_tmu(WORD tmid, LWORD *status);
static BOOL config_ap (WORD tmid, LWORD *status);
static BOOL config_octal_ap(WORD tmid, LWORD *status);
static BOOL config_pps(WORD tmid, LWORD *status);
static BOOL config_pvi(WORD tmid, LWORD *status);
static BOOL config_rf3g(WORD tmid,LWORD *status);
static BOOL config_rfp(WORD tmid, LWORD *status);
static BOOL config_rfmp(WORD tmid, LWORD *status);
static BOOL config_ph (WORD tmid, LWORD *status);
static BOOL tm_dev_type_present ( COUNT dev_type );

/*-h- BOOL send_config_apk (WORD tmid, WORD *apk_ptr, LWORD *status)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *      BYTE           *apk_ptr;     * pointer to action packet to be sent       *
 *      LWORD          *status;      * return status
 *  
 *  Sends a configuration action packet to the indicated TM.
 *  Assumes that the indicated apk_size is no self inclusive, and not contained
 *  at the location pointed to by apk_ptr.
 *  If the apk_size is zero or the apk_ptr is NULL then nothing is sent, but the
 *  Returns YES if successful, NO if not.
 */
BOOL send_config_apk (WORD tmid, WORD *apk_ptr, LWORD *status)
    {
    //this one needs to reimplement, it becomes a direct call
    return ( proc_tm_apk (tmid, apk_ptr, status) );
    }


/*-h- BOOL(WORD tmid)
**
** This routine tells the TC to install the TMUX driver when the TMU is present.
**
** NOTE: The TMUX driver is installed regardless of whether the TMUX hardware is present,
** because the driver is necessary in order to fault the TMUX syntax if the hardware
** isn't present.
*/
static BOOL config_tmu(WORD tmid, LWORD *status)
    {
    //send action packet
    WORD apk[4+MAX_HEAD_NUM] = {0}, i = 0, j=0;
    WORD tmux_hw_set = 0;
    COUNT tmux_en[MAX_HEAD_NUM] = {0, 0};
    BOOL tmux_ok = TRUE, tmu_ok = TRUE;
    HEAD_ID_TYPE head_num = 1; //hard coded here
    CRATE_DATA *crate = 0;
    SLOT_DATA *board = 0;

    /*
    ** The TMUX driver needs to know if the TMUX board is present in
    ** the test heads in its head set.  The code below searches through
    ** each head crate in the head set looking for this hardware.
    ** The TMUX driver needs to know this information at installation time,
    ** so sending a config apk after install_tc_tm() is too late.
    ** Instead, we use the otherwise-unused base address field to pass the
    ** tmux_present_set to the driver.
    */
    if (head_num == 1) /* for all heads in set */ //default head_set is 1
        {
        crate = get_crate(TH_Ctab_Index);
		SLOT_DATA* bp_slot = bp_brd_slot(crate); 
        if ((crate != NULL) && bp_slot!=NULL && (bp_slot->dev_type) && (bp_slot->config != NULL))
            {
            switch (bp_slot->config->dev_type)
                {
                case CRATE_TH_96:       //these are the heads we don't support anymore?
                case CRATE_TH_AC_96_BC:
                case CRATE_TH_AC_160:
                case CRATE_TH_AC_160_BC:
                case CRATE_TH_SM:
                    for (i = crate->board_ct, board = crate->board_data; i; i--, board++)
                        {
                        if ((board != NULL)  && board->dev_type == DEV_TH_SM_TMU_MUX)
                            {
                            tmux_hw_set |= 1<<(head_num-1);
                            tmux_en[head_num-1] = (board->info->addr.tm_en >> 1);
                            }
                        }
                    break;
                default:
                    break;
                }
            }
        }

    /* install TMUX tc_based TM on same head set as TMU */
    if (debug_pwrup)
        {
        pr (P_BTUP | P_OCS, "    Installing TMUX driver ...\n");
        }

    /* build and send config apk to TMUX driver */    
    apk[1] = TMUX_HW_INFO;
    apk[2] = tmux_hw_set;
    for (j = 0; j < MAX_HEAD_NUM; j++)
        {
        apk[j+3] = (WORD)tmux_en[j];
        }
    apk[j+3] = TM_EOAP;
    apk[0] = 4 + MAX_HEAD_NUM; //fill in apk length
    /* no Bi-Endian swap for TMU */
    tmux_ok = send_config_apk (TM_TMUX, apk, status);

    if (debug_pwrup)
        {
        if (!tmux_ok)
            pr (P_BTUP | P_OCS, "%s config failed\n", tmid_to_tmname (TM_TMUX) );
        }

    /* build and send action packet to TMU */
    apk[1] = TM_CONFIGURATION; /* 1st word is TMU opcode */
    apk[2] = tmux_hw_set;      /* tell TMU which heads have TMUX board */
    apk[3] = TM_EOAP;          /* Last word is TM_EOAP marker */
    apk[0] = 4; //fill in apk length

    /* no Bi-Endian swap for TMU */
    tmu_ok = send_config_apk(tmid, apk, status);

    if (debug_pwrup)
        {
        if (tmu_ok)
            {
            pr (P_BTUP | P_OCS, "%s driver config complete\n", tmid_to_tmname (tmid));
            }
        else 
            {
            pr (P_BTUP | P_OCS, "%s config failed: %s\n", tmid_to_tmname (tmid),
                status ? dsp_status_msg(*status) : "unknown error");
            }
        }

    if (!tmux_ok)
        return (tmux_ok);
    else
        return (tmu_ok);
    }


/*-h- BOOL config_ap (WORD tmid)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the Analog Pin TMs to the correct pin type.
 *  JUST A STUB TO USE AS A TEMPLATE UNTIL CONFIG CODE IS WRITTEN. 
 *  Returns YES if successful, NO if not.+
 */
static BOOL config_ap (WORD tmid, LWORD *status)
    {
    BOOL            all_ok = YES;
    
    if (debug_pwrup)
        pr (P_BTUP | P_OCS, "Configuring %s driver ...\n", tmid_to_tmname (tmid));

    all_ok = config_octal_ap(tmid, status); //defined local here

    if (debug_pwrup)
        {
        if (all_ok)
            {
            pr (P_BTUP | P_OCS, "%s driver config complete.\n", tmid_to_tmname (tmid));
            }
        else 
            {
            pr (P_BTUP | P_OCS, "%s config failed: %s\n", tmid_to_tmname (tmid),
                status ? dsp_status_msg(*status) : "unknown error");
            }
        }
    return (all_ok);
    }


/*-h- BOOL config_octal_ap (tmid)
 *                                                                               *
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *                                                                               *
 *  Searches all crates for CRATE_PINs and CRATE_AP_96PINs, builds a table for   *
 *      this info, and sends it out to all the AP's.                             *
 *                                                                               *
 *  The Action Packet format is as follows:                                      *
 *                                                                               *
 *              [ TM_CONFIGURATION      ]                                        *
 *              [ # of words to follow  ]                                        *
 *              [ WORD ARRAY ap_type[max heads][max banks] ]                     *
 *              [ TM_EOAP               ]                                        *
 *                                                                               *
 *  Returns YES if successful, NO if not.                                        *
 */
static BOOL config_octal_ap(WORD tmid, LWORD *status)
    {
    CRATE_DATA *crate = 0;
    SLOT_DATA  *board = 0;
    WORD        cr = 0, i = 0, j = 0; 
    COUNT       cr_type = 0;
    WORD        bank_num = 0, head_num = 0;
    WORD        ap_type[MAX_HEAD_NUM][AP_MAX_BANK_NO] = {{0}};
    WORD        apk[4 + (sizeof(ap_type)/sizeof(WORD))] = {0};
    BOOL        all_ok = YES, quad_found = NO, oct_found = NO;

    if (debug_pwrup)
        pr (P_BTUP | P_OCS, "\tChecking for Octal AP...\n");
                        
    /* Initialize ap_type table to NULL_AP */
    for (i = 0; i < MAX_HEAD_NUM; i++)
        for (j = 0; j < AP_MAX_BANK_NO; j++)
            ap_type[i][j] = NULL_AP;                 

    /* we must search ALL crates for CRATE_PIN and CRATE_AP_96PIN type crates. */
    for (cr = TC_CRATE_NUM; cr <= MAX_CRATE_NUM ; cr++)    /* for all non-head crates */
        {  
        if (!(crate = get_crate(cr)))     /* NULL crate ? */
            continue ;
       
        cr_type = crate->crate_type;   

        if (cr_type == CRATE_PIN)     /* search pin crates for APCs */
            {
            if (debug_pwrup)
                {
                //pr (P_BTUP | P_OCS, "\t Crate #%d, Crate type = %d (pin crate).\n", cr, cr_type);
                }
            /* loop through all slots (boards) in crate */
            for (i = crate->board_ct, board = crate->board_data; i ; i--, board++)
                {
                if (board->dev_type == DEV_AP_CONTROL)   /* look at AP_CONTROL board */
                    { 
                    head_num = board->head;
                    bank_num = board->config->mult_ctr;
                    if (debug_pwrup)  
                        {
                        //pr (P_BTUP | P_OCS, "\t  Found AP_CONTROL in slot #%d \n", board->slot);
                        //pr (P_BTUP | P_OCS, "\t\thead: %d \tbank: %d (QUAD)\n", head_num, bank_num);
                        } 
                    ap_type[head_num-1][bank_num-1] = QUAD_AP;  /* regular AP */
                    quad_found = YES;
                    }
                }
            } 
        else if ( (cr_type == CRATE_AP_96PIN) || (cr_type == CRATE_SCANAII) ) /* search Octal AP crates for APCs */
            {
            if (debug_pwrup)
                {
                //pr (P_BTUP | P_OCS, "\t Crate #%d, Crate type = %d (pin crate).\n", cr, cr_type);
                }
            /* loop through all slots (boards) in crate */
            for (i = crate->board_ct, board = crate->board_data; i ; i--, board++)
                {
                if (board->dev_type == DEV_AP_CONTROL)   /* look at AP_CONTROL board */
                    { 
                    head_num = board->head;
                    bank_num = board->config->mult_ctr;
                    if (debug_pwrup)  
                        {
                        //pr (P_BTUP | P_OCS, "\t  Found AP_CONTROL in slot #%d \n", board->slot);
                        //pr (P_BTUP | P_OCS, "\t\thead: %d \tbank: %d (OCTAL)\n", head_num, bank_num);
                        } 
                    ap_type[head_num-1][bank_num-1] = OCTAL_AP;  /* regular AP */
                    oct_found = YES;
                    }
                }
            }
        }                                                              
     
    /*
    ** If we have both quad_found and oct_found, we have a mixed 
    ** quad & octal AP system, and must force all AP's to act like 
    ** quad AP's, so that only 200 stored states are valid on all 
    ** pins.  Otherwise, states over 200 would be valid on some pins,
    ** and invalid on others, causing potentailly large problems.
    */
    if (quad_found && oct_found)
        {
        pr (P_BTUP | P_OCS, "WARNING: Both Octal and Quad AP crates found in system -\n");
        pr (P_BTUP | P_OCS, "         Restricting all APs to Quad functionality.\n");
        /* must set all OCTAL_AP's to QUAD_AP's */
        for (i = 0; i < MAX_HEAD_NUM; i++)  
            {
            for (j = 0; j < AP_MAX_BANK_NO; j++)
                {
                if (ap_type[i][j] == OCTAL_AP)
                    {
                    ap_type[i][j] = QUAD_AP;
                    }
                }
            }
        }

    /* build action packet to send to AP's */
    apk[1] = TM_CONFIGURATION;                    /* 1st word is ap opcode */
    apk[2] = sizeof(ap_type)/sizeof(WORD) + 1;    /* 2nd word is remaining # of words */
    apk[(sizeof(apk)/sizeof(WORD)) - 1] = TM_EOAP;  /* Last word is TM_EOAP marker */

    /* Now copy data from ap_type into apk */
    //move_words(&(apk[2]), &(ap_type[0][0]), (sizeof(ap_type)/sizeof(WORD)));
    memcpy(&(apk[3]), &(ap_type[0][0]), sizeof(ap_type));

    apk[0] = sizeof(apk); //fill in apk length
    /* ap is built, send it to AP */
    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (i=0; i<(apk[0]/sizeof(WORD)); i++)
            apk[i] = SWAPS(apk[i]);
        }
    all_ok = send_config_apk(tmid, apk, status);

    if (debug_pwrup)
        {
        if (all_ok)
            {
            pr (P_BTUP | P_OCS, "\tOctal AP check complete.\n");
            }
        else 
            {
            pr (P_BTUP | P_OCS, "\tOctal AP check failed: %s - %s\n", tmid_to_tmname (tmid),
                status ? dsp_status_msg(*status) : "unknown error");
            }
        }
    return (all_ok);
    }



/*-h-static BOOL config_pvi(WORD tmid)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the PVI TM to the correct hardware configuration. The Action Packet
 *      format is as follows:
 *
 *              [ TM_VALIDATE_CONFIG    ]   
 *              [ # of words to follow  ]
 *              [ # of Altor supplies   ]  
 *              [ Mux Board Type        ]
 *              [ Head # (1)            ]
 *              [ Hd 1 Channel 1   Type ]
 *              [ Hd 1 Channel 2   Type ]
 *              [ Hd 1 Channel 'n' Type ]
 *              [ Hd 1 ...              ]
 *              [ Hd 1 Channel 16  Type ]
 *              [ Head # (2)            ]
 *              [ Hd 2 Channel 1   Type ]
 *              [ Hd 2 Channel 2   Type ]
 *              [ Hd 2 Channel 'n' Type ]
 *              [ Hd 2 ...              ]
 *              [ Hd 2 Channel 16  Type ]
 *              [ TM_EOAP               ]
 *                                             
 *      
 *  Returns YES if successful, NO if not.
 */             
#define PVI_CONFIG_APK_SIZE     40  /* Entire CONFIG action packet plus TM_EOAP */
#define PVI_CONFIG_APK_LENGTH   37  /* length of PVI config data */
#define PVI_HEAD_AMP_BASE_SLOT  500 /* head amps, return amps in slots P501 -> P510 */

static BOOL config_pvi(WORD tmid, LWORD *status)
    {
    HEAD_ID_TYPE        hd = 1;  //hard code
    CRATE_DATA          *crate = 0;
    SLOT_DATA           *board = 0;

    WORD                *pckt = 0, board_no = 0, i = 0; 
    WORD                mux_type = 0, cr = 0, num_pwr_supplies = 0, num_muxes = 0;
    WORD                pvi_packet[PVI_CONFIG_APK_SIZE+1] = {0}; //include the length field
    BOOL                found_pvi = NO, all_ok = YES;
    TM_CC_T_LIST        *hp_list = 0, *lp_list = 0, *ret_amp_list = 0;

    if (debug_pwrup)
        pr (P_BTUP | P_OCS, "Configuring %s driver ...\n", tmid_to_tmname (tmid));

    /* initialize the control fields of the action packet buffer */
    pvi_packet[1] = TM_CONFIGURATION;
    pvi_packet[2] = PVI_CONFIG_APK_LENGTH;
    pvi_packet[PVI_CONFIG_APK_SIZE] = TM_EOAP;

    for ( cr =  TC_CRATE_NUM, num_pwr_supplies = 0, num_muxes = 0; cr <= MAX_CRATE_NUM ; cr++ )
        {                          /* for all non-head crates */
        if ( !( crate = get_crate(cr) ))
            continue ;

        if ((crate->crate_type == CRATE_OPTION) || (crate->crate_type == CRATE_SCANA))
            {
            if (debug_pwrup)
                {
                //pr (P_BTUP | P_OCS, "Crate #%d, Crate type is %d\n", cr, crate->crate_type);
                //pr (P_BTUP | P_OCS, "total boards in crate is %d\n", crate->board_ct);
                }
            for ( i = crate->board_ct, board = crate->board_data ;
                i ; i--, board++ )
                {
                if (board->dev_type == DEV_PVI_CONTROL)
                    {
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  found PVI_CONTROL in slot #%d \n", board->slot);
                    found_pvi = YES;
                    }                                    
                else if (board->dev_type == DEV_PVI_PSC)
                    {
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  found PVI_PSC in slot #%d \n", board->slot);
                    }                                    
                else if (board->dev_type == DEV_PVI_PS_120_25)
                    {                              
                    ++num_pwr_supplies;
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  found PVI_PS_120_25 #%d in slot #%d \n", num_pwr_supplies, board->slot);
                    }                                    
                else if (board->dev_type == DEV_PVI_UMUX_240_50)
                    {
                    mux_type = DEV_PVI_UMUX_240_50;
                    ++num_muxes;
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  found PVI_UMUX_240_50  #%d in slot #%d \n", num_muxes, board->slot);
                    }
                else if (board->dev_type == DEV_PVI_NMUX_240_50)
                    {                              
                    mux_type = DEV_PVI_NMUX_240_50;
                    ++num_muxes;
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  found PVI_NMUX_240_50  #%d in slot #%d \n", num_muxes, board->slot);
                    }                                      
                }   /* end of for (i = crate-> ) */
            }   /* end of if (crate->crate_type) */
        }   /* end of for (cr = TC_CRATE_NUM) */

    /* fill in the power supply, mux control fields */
    pvi_packet[3] = num_pwr_supplies;
    pvi_packet[4] = mux_type;
    pvi_packet[5] = num_muxes;

    if (hd == 1)
        {
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            pckt = &pvi_packet[6];
            *pckt = hd;

            pr (P_BTUP | P_OCS, "\nChecking PVI Config for head %d\n", hd);

            for (board = crate->board_data, board_no = 0 ;
                    board_no < crate->board_ct ;board_no++ , board++)
                {
                if (board->dev_type == DEV_TH_PVI_20A_PIN)
                    {
                    *(pckt + (board->slot - PVI_HEAD_AMP_BASE_SLOT)) = DEV_TH_PVI_20A_PIN;
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  board in slot # %d is a 20 Amp pin board\n", board->slot);
                    }
                else if (board->dev_type == DEV_TH_PVI_RET_AMP)
                    {
                    *(pckt + (board->slot - PVI_HEAD_AMP_BASE_SLOT)) = DEV_TH_PVI_RET_AMP;
                    if (debug_pwrup)
                        pr (P_BTUP | P_OCS, "  board in slot # %d is a Return Amp board\n", board->slot);
                    }
                }   /* end of for (board = ) loop */
            }   /* end of if (crate_data = ) */
        }   /* end of if (head) */
    if (found_pvi == YES)
        {
        if (debug_pwrup)
            {
            //pr (P_BTUP | P_OCS, "\nPVI Configuration Action packet, Opcode= %u\n", pvi_packet[0]);
            //pr (P_BTUP | P_OCS, "Number of Power supplies is %d\n", pvi_packet[2]);
            //pr (P_BTUP | P_OCS, "Mux Type is %d / Number of muxes is %d\n", pvi_packet[3], pvi_packet[4]);
            //if (pvi_packet[5] == 1) //head 1
            //  {
            //  pr (P_BTUP | P_OCS, "Head 1 Channel Types are:\n");
            //  for (i = 1, pckt = &pvi_packet[5]; i <= 16; ++i)
            //      {
            //      pr (P_BTUP | P_OCS, "\t\tChannel %d, Type is %d\n", i, *(pckt + i));
            //      }
            //  }
            /*if (pvi_packet[22] == 2)
                {
                pr (P_BTUP | P_OCS, "Head 2 Channel Types are:\n");
                for (i = 1, pckt = &pvi_packet[22]; i <= 16; ++i)
                    {
                    pr (P_BTUP | P_OCS, "\t\tChannel %d, Type is %d\n", i, *(pckt + i));
                    }
                    }*/ //no support for head 2
            }

        pvi_packet[0] = sizeof(pvi_packet); //fill in length
        /* no Bi-Endian swap for PVI */
        all_ok = send_config_apk (tmid, pvi_packet, status);
        }
    
    if (debug_pwrup)
        {
        if (all_ok)
            {
            pr ( P_BTUP | P_OCS, "%s driver config complete\n", tmid_to_tmname (tmid));
            }
        else 
            {
            pr ( P_BTUP | P_OCS, "%s config failed: %s\n", tmid_to_tmname (tmid),
                 status ? dsp_status_msg(*status) : "unknown error");
            }
        }
    return (all_ok);
    }


/*-h- BOOL config_ph (WORD tmid)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the Ph Controls method of handling TH Powerup Interrupt 
 *  based upon TH CRATE TYPE.
 *  Returns YES if successful, NO if not.
 *
 *  Note: this is not supported on Fusion HF?
 */
static BOOL config_ph (WORD tmid, LWORD *status)
    {
    WORD            apk[5] = {0};
    BOOL            all_ok   = YES;
    HEAD_ID_TYPE    head_num = 1;
    CRATE_DATA      *th_crate = 0;

#define PH_TH_PWRUP_RB_INDEX    3
#define PH_TH_PWRUP_RB_DEFAULT  NO
    
    apk[1] = TM_CONFIGURATION;
    apk[2] = 1;     /* number of words to follow */
    apk[4] = TM_EOAP;
    
    if (debug_pwrup)
        pr ( P_BTUP | P_OCS, "Configuring %s driver ...\n", tmid_to_tmname (tmid));

            /* create data for action packet(s) to be sent */
            /* The PH Control is not muxed so a separate packet is sent to each head */

    if (head_num == 1) /* for all heads in set */
        {
        th_crate = get_crate(TH_Ctab_Index);
        
        if (th_crate != NULL)
            {
			SLOT_DATA* bp_slot = bp_brd_slot(th_crate); 
			switch (bp_slot->config->dev_type)
                {
                case CRATE_TH:
                case CRATE_TH_96:
                case CRATE_TH_96_HMS:
                    apk[PH_TH_PWRUP_RB_INDEX] = !PH_TH_PWRUP_RB_DEFAULT;
                    break;
                default:
                    apk[PH_TH_PWRUP_RB_INDEX] = PH_TH_PWRUP_RB_DEFAULT;
                    break;
                }
            }
        else
            {
            apk[PH_TH_PWRUP_RB_INDEX] = PH_TH_PWRUP_RB_DEFAULT;
            }
        apk[0] = 5; //fill in length
        /* no Bi-Endian swap for PH */
        all_ok = send_config_apk (tmid, apk, status);
        }
    /* end for all action packets to be sent */

    if (debug_pwrup)
        {
        if (all_ok)
            {
            pr ( P_BTUP | P_OCS, "%s driver config complete\n", tmid_to_tmname (tmid));
            }
        else 
            {
            pr ( P_BTUP | P_OCS, "%s config failed: %s\n", tmid_to_tmname (tmid), 
                 status ? dsp_status_msg (*status): "unknown reason");
            }
        }
    return (all_ok);
    }




/*-h-static BOOL config_pps(WORD tmid)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the PPS TM to the correct hardware configuration. The Action Packet
 *      format is as follows:

 *              [ TM_CONFIGURATION         ]
 *    AP_PTR->  [ size of this struct      ]
 *              [ controller Type          ]
 *              [ controller variation     ]

 *              [ (WORD) 1 Hd 1            ]
 *              [ dummy                    ]
 *              [ Hd 1 Chan 1..4   Type    ]
 *              [ Hd 1 Chan 5..8   Type    ]
 *              [ Hd 1 ...                 ]
 *              [ Hd 1 Chan 29..32 Type    ]
 *              [ Hd 1 Chan 1..4   var     ]
 *              [ Hd 1 Chan 5..8   var     ]
 *              [ Hd 1 Chan 9..12  var     ]
 *              [ Hd 1 ...                 ]
 *              [ Hd 1 Chan 29..32 var     ]
 *              [ Hd 1 Chan 1..4   Type    ]
 *              [ Hd 1 Chan 5..8   Type    ]
 *              [ Hd 1 ...                 ]
 *              [ Hd 1 Chan 29..32 Type    ]
 *              [ Hd 1 Chan 1..4   var     ]
 *              [ Hd 1 Chan 5..8   var     ]
 *              [ Hd 1 Chan 9..12  var     ]
 *              [ Hd 1 ...                 ]
 *              [ Hd 1 Chan 29..32 var     ]

 *              [ (WORD) 2 Hd 2            ]
 *              [ dummy                    ]
 *              [ Hd 2 Chan 1..4   id      ]
 *              [ Hd 2 Chan 5..8   id      ]
 *              [ Hd 2 ...                 ]
 *              [ Hd 2 Chan 29..32 id    ]
 *              [ Hd 2 Chan 1..4   var     ]
 *              [ Hd 2 Chan 5..8   var     ]
 *              [ Hd 2 ...                 ]
 *              [ Hd 2 Chan 29..32 var     ]
 *              [ Hd 2 Chan 1..4   rev     ]
 *              [ Hd 2 Chan 5..8   rev     ]
 *              [ Hd 2 ...                 ]
 *              [ Hd 2 Chan 29..32 rev     ]
 *              [ Hd 2 Chan 1..4   snum    ]
 *              [ Hd 2 Chan 5..8   snum    ]
 *              [ Hd 2 ...                 ]
 *              [ Hd 2 Chan 29..32 snum    ]

 *              [ EOAP                  ]
 *                                             
 *      
 *  Returns YES if successful, NO if not.
 */             
#define PPS_HEAD_AMP_BASE_SLOT  500 /* head amps in slots P501 -> P508 */

static BOOL config_pps(WORD tmid, LWORD *status)
    {
    //SPR LTXun15638 - Purify UMR error. Initialize all local data before
    //using. - yux 02/22/2001
    HEAD_ID_TYPE        hd = 1;  //hard coded here
    CRATE_DATA         *crate = NULL;
    SLOT_DATA          *board = NULL;

    PPS_CONFIG_PKT pps_ap;
    
    WORD                board_no = 0;
    WORD                i = 0;
    WORD                h = 0;
    WORD                cr = 0;
    PPS_CONFIG_PKT      *pps_packet = &pps_ap;
    PPS_CONFIG_DATA    *pps_cnfg_data = NULL;
    PPS_HD_CFG_DATA    *pps_hd_data = NULL;
    BOOL                found_pps = NO;
    BOOL                all_ok = YES;

    BOOL endian_swap = FALSE;
    if(need_swap(tmid))
        endian_swap = TRUE;
    //initialize pps_packet
    memset(&pps_ap, 0, sizeof(PPS_CONFIG_PKT));
           
    if (debug_pwrup)
        pr ( P_BTUP | P_OCS, "Configuring %s driver ...\n", tmid_to_tmname (tmid));

    /* initialize the control fields of the action packet buffer */
    if(endian_swap)
        {
        pps_packet->tm_cnfg_opcode = SWAPS(TM_CONFIGURATION);
        pps_packet->eoap           = SWAPS(TM_EOAP);
        }
    else
        {
        pps_packet->tm_cnfg_opcode = TM_CONFIGURATION;
        pps_packet->eoap           = TM_EOAP;
        }
    pps_cnfg_data             = &(pps_packet->data);

    for ( cr =  TC_CRATE_NUM; ( cr <= MAX_CRATE_NUM ) && !found_pps ; cr++ )
        {                          /* for all non-head crates */
        if ( !( crate = get_crate(cr) ))
            continue ;

        if ((crate->crate_type == CRATE_OPTION) || (crate->crate_type == CRATE_SCANA)
            || (crate->crate_type == CRATE_SCANAII))
            {
            if (debug_pwrup)
                {
                //pr ( P_BTUP, "Crate #%d, Crate type is %d\n", cr, crate->crate_type);
                //pr ( P_BTUP, "total boards in crate is %d\n", crate->board_ct);
                }
            for ( i = crate->board_ct, board = crate->board_data ;
                i && !found_pps; 
		i--, board++ )
                {
		if( ( board->dev_type == DEV_PPS_CONTROL )     || ( board->dev_type == DEV_CPS_CONTROL )     || 
		    ( board->dev_type == DEV_PPS_CONTROL_800 ) || ( board->dev_type == DEV_CPS_CONTROL_800 ) )
		    {
                    //we already powered up the crate, so we should already have the data
		    if( ( board->data.id == TYPE_PPS_CONTROL )     || ( board->data.id == TYPE_CPS_CONTROL )     || 
		        ( board->data.id == TYPE_PPS_CONTROL_800 ) || ( board->data.id == TYPE_CPS_CONTROL_800 ) )
			{
                        if(endian_swap)
                            {
                            pps_cnfg_data->controller_type 	= SWAPS(board->data.id);
                            pps_cnfg_data->controller_var       = SWAPS(board->data.variation);
                            pps_cnfg_data->controller_rev_level = SWAPS(board->data.rev_level);
                            }
                        else
                            {
                            pps_cnfg_data->controller_type 	= board->data.id;
                            pps_cnfg_data->controller_var       = board->data.variation;
                            pps_cnfg_data->controller_rev_level = board->data.rev_level;
                            }
			if (debug_pwrup)
           {
           if( (board->dev_type == DEV_PPS_CONTROL) || (board->dev_type == DEV_CPS_CONTROL) ) 
                pr ( P_BTUP, "found %s_CONTROL in slot #%d \n", (board->data.id == TYPE_PPS_CONTROL)?"PPS":"CPS", board->slot);
           else
                pr ( P_BTUP, "found %s_CONTROL_800 in slot #%d \n", (board->data.id == TYPE_PPS_CONTROL_800)?"PPS":"CPS", board->slot);
           }
			found_pps = YES;
			}
		    }
                 }   /* end of for (i = crate-> ) */
            }   /* end of if (crate->crate_type) */
        }   /* end of for (cr = TC_CRATE_NUM) */

    /* fill in the power supply, mux control fields */
    if(endian_swap)
        pps_cnfg_data->data_size    = SWAPS(sizeof(PPS_CONFIG_DATA));
    else
        pps_cnfg_data->data_size    = sizeof(PPS_CONFIG_DATA);

    if  (hd == 1)
        {
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            if (hd == 1/* || hd == 2*/) //no support for head 2 now
                {
                pps_hd_data           = &pps_cnfg_data->head_data[hd-1];
                if(endian_swap)
                    pps_hd_data->head_num =  SWAPS(hd);
                else
                    pps_hd_data->head_num =  hd;

                pr(P_LOG, "\nChecking PPS Config for head %d\n", hd);

                for (board = crate->board_data, board_no = 0 ;
                        board_no < crate->board_ct ;board_no++ , board++)
                    {
                    if ((board->dev_type == DEV_TH_PPS_5A_PIN)
                        || (board->dev_type == DEV_TH_CPS_5A_PIN)
                        || (board->dev_type == DEV_TH_ECPS_60A_PIN)
                        || (board->dev_type == DEV_TH_ECPS_PROTO_PIN))
                        {
			if( ( board->data.id == TYPE_TH_PPS_5A_PIN ) ||
                            ( board->data.id == TYPE_TH_CPS_5A_PIN ) ||
                            ( board->data.id == TYPE_TH_ECPS_60A_PIN ) ||
                            ( board->data.id == TYPE_TH_ECPS_PROTO_PIN ))
			    {
                            if(endian_swap)
                                {
                                pps_hd_data->head_amp_dev_type [(board->info->assoc_first)/4] = SWAPS(board->data.id);
                                pps_hd_data->head_amp_variation[(board->info->assoc_first)/4] = SWAPS(board->data.variation);
                                pps_hd_data->head_amp_rev_level[(board->info->assoc_first)/4] = SWAPS(board->data.rev_level);
                                pps_hd_data->head_amp_snum [(board->info->assoc_first)/4] = SWAPL(board->data.snum);
                                }
                            else
                                {
                                pps_hd_data->head_amp_dev_type [(board->info->assoc_first)/4] = board->data.id;
                                pps_hd_data->head_amp_variation[(board->info->assoc_first)/4] = board->data.variation;
                                pps_hd_data->head_amp_rev_level[(board->info->assoc_first)/4] = board->data.rev_level;
                                pps_hd_data->head_amp_snum [(board->info->assoc_first)/4] = board->data.snum;
                                }
			    if (debug_pwrup)
				pr ( P_BTUP, "board in slot # %d is a 5 Amp %s pin board, var %d, rev %d, snum %h\n",
				     board->slot, (board->data.id == TYPE_TH_PPS_5A_PIN)?"PPS":((board->data.id == TYPE_TH_CPS_5A_PIN) ? "CPS" : "ECPS"),
					 board->data.variation, board->data.rev_level, board->data.snum);
			    }
			}
                    }   /* end of for (board = ) loop */
                }   /* end of if (head == 1 || head == 2) */
            }   /* end of if (crate_data = ) */
        }   /* end of while (head) */
    if (found_pps == YES)
        {
        //the size of the action packet is the size of the whole structure minus the tailing padding WORD
        if(endian_swap)
            pps_ap.apk_len = SWAPS(sizeof(pps_ap)/sizeof(WORD) - 1);
        else
            pps_ap.apk_len = sizeof(pps_ap)/sizeof(WORD) - 1;
        all_ok = send_config_apk (tmid, (WORD *)&pps_ap, status);
        }
    if (debug_pwrup)
        {
        if (all_ok)
            pr (P_BTUP, "%s driver config complete\n", tmid_to_tmname (tmid));
        else 
            pr (P_BTUP, "%s config failed: %s", tmid_to_tmname (tmid),
                status ? dsp_status_msg(*status) : "unknown reason");
        }
    return (all_ok);
    }



//depends on head num
#define SMS_CONFIG_APK_SIZE        (4 + MAX_HEAD_NUM)
#define SMS_CONFIG_APK_LENGTH      (2)  //one head (MAX_HEAD_NUM retains 2)
#define SMS_HD1_OFFSET             (3)
#define SMS_HD2_OFFSET             (4)

static BOOL config_sms (WORD tmid, LWORD *status)
    {
    CRATE_DATA *crate = 0;
    //SLOT_DATA *board = 0;

    WORD   sms_packet[SMS_CONFIG_APK_SIZE] = {0};
    //WORD   board_no = 0;
    HEAD_ID_TYPE head_num = 1; //hard coded here
    BOOL   all_ok = NO;
    
    /* initialize the control fields of the action packet buffer */
    sms_packet[0] = SMS_CONFIG_APK_SIZE; //fill in the size
    sms_packet[1] = TM_CONFIGURATION;
    sms_packet[2] = SMS_CONFIG_APK_LENGTH;
    sms_packet[SMS_HD1_OFFSET] = sms_packet[SMS_HD2_OFFSET] = 0;
    sms_packet[SMS_CONFIG_APK_SIZE - 1] = TM_EOAP;

    if (head_num == 1)
        {
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            sms_packet[SMS_HD1_OFFSET] = head_num;
            }   /* end of if (crate_data = ) */
        }

    
    /* install SMS_DIST tc_based TM on same head set as SMS */
    if (debug_pwrup)
        {
        pr(P_LTX_ALL, "    Installing SMS_DIST driver ...\n");
        }

    if (debug_pwrup)
        {
        //pr (P_BTUP,"\nSMS Configuration Action packet, Opcode= %u\n", sms_packet[0]);
        }
    //head_num = NO_HEAD;
    //head_num =  next_head(head_set,head_num);
    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (WORD i=0; i<SMS_CONFIG_APK_SIZE; i++)
            sms_packet[i] = SWAPS(sms_packet[i]);
        }
    all_ok = send_config_apk (tmid, sms_packet, status);
    if (debug_pwrup)
        {
        if (all_ok)
            {
            pr (P_LTX_ALL, "%s driver config complete\n", tmid_to_tmname (tmid));
            }
        else 
            {
            pr (P_LTX_ALL, "%s config failed: %s\n", tmid_to_tmname (tmid),
                status ? dsp_status_msg(*status) : "unknown reason");
            }
        }

    return all_ok;
    }   





/*-h- BOOL config_tm (WORD tmid, LWORD *status)
 *  
 *      WORD            tmid;        * id of tm to configure                     *
 *      LWORD           status;      * where to put final reply from tc          *
 *  
 *  Determines which routine to call to configure the indicated TM.
 *  If no configuration routine exists for the TM then YES is returned.
 *  Returns YES if successful, NO if not.
 */
BOOL config_tm (WORD tmid, LWORD *status)
    {
    BOOL    accepted = YES;

    if (tmid != TM_LASER && tmid != TM_DPRO) //no init on dpro tm
        {
        //for all TMs except LASER, init TM first
        //we want to avoid the name conflict with tc, which has init_tm
        if (!proc_init_tm (tmid, status))
            return(NO);
        }

    switch (tmid)
        {
        case TM_ANALOG_PIN:
        case TM_ANALOG_PIN_1:
        case TM_ANALOG_PIN_2:
        case TM_ANALOG_PIN_3:
        case TM_ANALOG_PIN_4:
        case TM_ANALOG_PIN_5:
        case TM_ANALOG_PIN_6:
        case TM_ANALOG_PIN_7:
        case TM_ANALOG_PIN_8:
        case TM_ANALOG_PIN_9:
        case TM_ANALOG_PIN_10:
        case TM_ANALOG_PIN_11:
        case TM_ANALOG_PIN_12:
        case TM_ANALOG_PIN_13:
        case TM_ANALOG_PIN_14:
        case TM_ANALOG_PIN_15:
        case TM_ANALOG_PIN_16:
            accepted = config_ap(tmid, status);
            break;

        case TM_PH_CONTROL:
            accepted = config_ph(tmid, status);
            break;

        case TM_DPC:
            break;

        case TM_PVI:
            accepted = config_pvi(tmid, status);
            break;

        case TM_RF3G:
            accepted = config_rf3g(tmid, status);
            break;

        case TM_RFP:
            accepted = config_rfp(tmid, status);
            break;
 
        case TM_RFMP:
            accepted = config_rfmp(tmid, status);
            break;

        case TM_PPS:
            accepted = config_pps(tmid, status);
            break;

        case TM_TMU:    /* Need to start TM_TMUX when TMU loaded */
        case TM_TMU_1:  /* Provision for multiple TMU's */
        case TM_TMU_2:  /* Provision for multiple TMU's */
            accepted = config_tmu(tmid, status);
            break;

        case TM_MS:    /* Need to send DVM cal file down to MS. */
        case TM_MS_1:  /* Provision for multiple MS's */
        case TM_MS_2:  /* Provision for multiple MS's */
            break;

        case TM_SMS:
        case TM_SMS_1:
        case TM_SMS_2:
        case TM_SMS_3:
        case TM_SMS_4:
        case TM_SMS_5:
        case TM_SMS_6:
        case TM_SMS_7:
        case TM_SMS_8:
        case TM_SMS_9:
        case TM_SMS_10:
        case TM_SMS_11:
        case TM_SMS_12:
        case TM_SMS_13:
        case TM_SMS_14:
        case TM_SMS_15:
        case TM_SMS_16:
            accepted = config_sms(tmid, status);
            break;

        case TM_DPRO:
            {//from the old Ghost.cxx config_DPRO call
            //can not do config dpro until envision is initialized
            //extern void config_DPRO(int pass);
            //config_DPRO(1);
            accepted = YES; //hardcode
            }
            break;
        default: //other unknown TMs?
            accepted = send_config_apk(tmid, NULL, status);
            break;
        }

    return (accepted);
    }

//this function is not used anymore
#ifdef DONT_NEED_THIS_ANYMORE
/*-h- static BOOL config_rf3g(WORD tmid, LWORD *status)
 *  
 *       WORD            tmid;        * id of tm to configure (in case I care)    *
 *
 *  Configures the RF3G TM to the correct hardware configuration. The Action Packet
 *      format is as follows:
 *
 *              [ TM_VALIDATE_CONFIG    ]   
 *              [ # of words to follow  ]
 *              [ Head # (1)            ]
 *              [ Head # (2)            ]
 *              [ TM_EOAP               ]
 *                                             
 *      
 *  Returns YES if successful, NO if not.
 */             
#define RF3G_CONFIG_APK_SIZE     5  /* Entire CONFIG action packet plus TM_EOAP */
#define RF3G_CONFIG_APK_LENGTH	 2
#define RF3G_HD1_OFFSET		 2	 
#define RF3G_HD2_OFFSET		 3
static BOOL config_rf3g(WORD tmid, LWORD *status)
    {
    HEAD_ID_TYPE        hd = 1; //hard coded
    CRATE_DATA          *crate = 0;
    SLOT_DATA           *board = 0;

    WORD                *pckt = 0, board_no = 0, i = 0; 
    WORD                mux_type = 0, cr = 0, num_pwr_supplies = 1, num_muxes = 0;
    WORD                rf3g_packet[RF3G_CONFIG_APK_SIZE] = {0};
    BOOL                found_rf3g = NO, all_ok = YES;
    TM_CC_T_LIST        *hp_list = 0, *lp_list = 0, *ret_amp_list = 0;

    if (debug_pwrup)
        pr (P_BTUP, "Configuring %s driver ...\n", tmid_to_tmname (tmid));

    /* initialize the control fields of the action packet buffer */
    rf3g_packet[0] = TM_CONFIGURATION;
    rf3g_packet[1] = RF3G_CONFIG_APK_LENGTH;
    rf3g_packet[RF3G_CONFIG_APK_SIZE - 1] = TM_EOAP;

    for ( cr =  TC_CRATE_NUM, num_pwr_supplies = 0, num_muxes = 0; cr <= MAX_CRATE_NUM ; cr++ )
        {                          /* for all non-head crates */
        if ( !( crate = get_crate(cr) ))
            continue ;

        if ((crate->crate_type == CRATE_OPTION) || (crate->crate_type == CRATE_SCANA))
            {
            if (debug_pwrup)
                {
                pr (P_BTUP,"Crate #%d, Crate type is %d\n", cr, crate->crate_type);
                pr (P_BTUP,"total boards in crate is %d\n", crate->board_ct);
                }
            for ( i = crate->board_ct, board = crate->board_data ;
                i ; i--, board++ )
                {
                if (board->dev_type == DEV_RF3G_CONTROL)
                    {
                    if (debug_pwrup)
                        pr (P_BTUP,"found RF3G_CONTROL in slot #%d \n", board->slot);
                    found_rf3g = YES;
                    }                                    
                }   /* end of for (i = crate-> ) */
            }   /* end of if (crate->crate_type) */
        }   /* end of for (cr = TC_CRATE_NUM) */

    if  (hd == 1)
        {
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            pckt = &rf3g_packet[RF3G_HD1_OFFSET];
            *pckt = hd;
            pr (P_BTUP,"\nChecking RF3G Config for head %d\n", hd);

            for (board = crate->board_data, board_no = 0 ;
                    board_no < crate->board_ct ;board_no++ , board++)
                {
                }   /* end of for (board = ) loop */
            }   /* end of if (crate_data = ) */
        }
    if (found_rf3g == YES)
        {
        if (debug_pwrup)
            {
            pr (P_BTUP,"\nRF3G Configuration Action packet, Opcode= %u\n", rf3g_packet[0]);
            }
        //hd = NO_HEAD;
        //hd =  next_head(head_set,hd);
        /* no Bi-Endian swap for RF3G */
        all_ok = send_config_apk (tmid, rf3g_packet, status);
        }
    
    if (debug_pwrup)
        {
        if (all_ok)
            {
            pr (P_LTX_ALL, "%s driver config complete\n", tmid_to_tmname (tmid));
            }
        else 
            {
            pr (P_LTX_ALL, "%s config failed: %s\n", tmid_to_tmname (tmid), 
                status ? dsp_status_msg (*status): "unknown reason");
            }
        }
    return (all_ok);
    }
#endif /* DONT_NEED... */


/*-h- static BOOL config_rfp(WORD tmid, LWORD *status)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the RFP TM to the correct hardware configuration. The Action Packet
 *      format is as follows:
 *
 *              [ TM_CONFIGURATION               ]
 *              [ # of words in apk              ]
 *              [ first  head num (if present)   ]
 *              [ second head num (if present)   ]
 *              [ TM_EOAP                        ]
 *                                             
 *      
 *  Returns YES if successful, NO if not.
 */             
#define RFP_CONFIG_APK_MAX_SIZE    10  /* Entire CONFIG action packet plus TM_EOAP */
static BOOL config_rfp(WORD tmid, LWORD *status)
    {
    HEAD_ID_TYPE        hd = 1; //hard coded
    CRATE_DATA          *crate = 0;

    WORD                rfp_packet[RFP_CONFIG_APK_MAX_SIZE] = {0};
    BOOL                all_ok = YES;
    WORD                opcode = TM_CONFIGURATION;
    WORD                ap_wd = 1; //start from 1, 0 reserved for size
    WORD                hd_index = 0;


    if (debug_pwrup)
        {
        pr (P_LTX_ALL, "Configuring %s driver", tmid_to_tmname (tmid));
        pr (P_LTX_ALL, " on head %d ...\n", hd );
        }

    /* If there is no rfp controller in the crate tables, exit */
    if ( NO ==  tm_dev_type_present( DEV_RFP_CONTROL ) )
        {
        if (status)
            *status = TC_TM_NOT_PRESENT;
        return FALSE;
        }
    
    /* initialize the control fields of the action packet buffer */
    rfp_packet[ap_wd++] = opcode;

    /* Save pointer to number of heads and init to 0 */
    hd_index  = ap_wd++; 
    rfp_packet[hd_index] = 0;
    
    /* Pack heads into action packet */
    if  (hd == 1)
        {
        if (debug_pwrup) pr (P_LTX_ALL, "Head is %d ...\n", hd );
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            rfp_packet[ap_wd++] = hd;
            rfp_packet[hd_index]++;
            }   /* end of if (crate_data = ) */
        }
    if (debug_pwrup)
        {
        pr(P_LTX_ALL, "\nRFP Configuration Action packet, Opcode= %d\n", rfp_packet[1]);
        }
    
    rfp_packet[ap_wd++] = TM_EOAP;

    if (debug_pwrup) pr (P_LTX_ALL, "Number of heads is %d, apk len is %d\n", rfp_packet[hd_index], ap_wd );
    //fill in the length of the apk
    rfp_packet[0] = ap_wd;
    all_ok = send_config_apk (tmid, rfp_packet, status);

    if (debug_pwrup)
        {
        if (all_ok) pr (P_LTX_ALL, "%s driver config complete\n", tmid_to_tmname (tmid));
        else 
            {
            pr (P_LTX_ALL, "%s config failed: %s\n", tmid_to_tmname (tmid), 
                status ? dsp_status_msg (*status): "unknown reason");
            }
        }
    return (all_ok);
    }

/*-h- static BOOL config_rfmp(WORD tmid, LWORD *status)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the RFMP TM to the correct hardware configuration. The Action Packet
 *      format is as follows:
 *
 *              [ TM_CONFIGURATION               ]
 *              [ # of words in apk              ]
 *              [ first  head num (if present)   ]
 *              [ second head num (if present)   ]
 *              [ TM_EOAP                        ]
 *                                             
 *      
 *  Returns YES if successful, NO if not.
 */             
#define RFMP_CONFIG_APK_MAX_SIZE    10  /* Entire CONFIG action packet plus TM_EOAP */
static BOOL config_rfmp(WORD tmid, LWORD *status)
    {
    HEAD_ID_TYPE        hd = 1; //hard coded
    CRATE_DATA          *crate = 0;

    WORD                rfmp_packet[RFMP_CONFIG_APK_MAX_SIZE] = {0};
    BOOL                all_ok = YES;
    WORD                opcode = TM_CONFIGURATION;
    WORD                ap_wd = 1; //start from 1, 0 reserved for length
    WORD                hd_index = 0;

    if (debug_pwrup)
        {
        pr (P_LTX_ALL, "Configuring %s driver", tmid_to_tmname (tmid));
        pr (P_LTX_ALL, " on head %d ...\n", hd );
        }

    /* If there is no rfmp controller in the crate tables, exit */
    if ( NO ==  tm_dev_type_present( DEV_RFMP_CONTROL ) )
        {
        if (status)
            *status = TC_TM_NOT_PRESENT;
        return FALSE;
        }
    
    BOOL endian_swap = FALSE;
    if(need_swap(tmid))
        endian_swap = TRUE;

    /* initialize the control fields of the action packet buffer */
    if(endian_swap)
        rfmp_packet[ap_wd++] = SWAPS(opcode);
    else
        rfmp_packet[ap_wd++] = opcode;

    /* Save pointer to number of heads and init to 0 */
    hd_index  = ap_wd++; 
    rfmp_packet[hd_index] = 0;
    
    /* Pack heads into action packet */
    if  (hd == 1)
        {
        if (debug_pwrup) pr (P_LTX_ALL, "Head is %d ...\n", hd );
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            if(endian_swap)
                rfmp_packet[ap_wd++] = SWAPS(hd);
            else
                rfmp_packet[ap_wd++] = hd;
            rfmp_packet[hd_index]++;
            if(endian_swap)
                rfmp_packet[hd_index] = SWAPS(rfmp_packet[hd_index]);
            }   /* end of if (crate_data = ) */
        }

    /* install RFMP_QUAD_PORT tc_based TM on same head set as RFMP */
    if (debug_pwrup)
        {
        pr(P_LTX_ALL, "    Installing RFMP_QUAD_PORT driver ...\n");
        }

    if (debug_pwrup)
        {
        pr(P_LTX_ALL, "\nRFMP Configuration Action packet, Opcode= %d\n", rfmp_packet[0]);
        }

    if(endian_swap)
        rfmp_packet[ap_wd++] = SWAPS(TM_EOAP);
    else
        rfmp_packet[ap_wd++] = TM_EOAP;

    if (debug_pwrup) pr (P_LTX_ALL, "Number of heads is %d, apk len is %d\n", rfmp_packet[hd_index], ap_wd );
    if(endian_swap)
        rfmp_packet[0] = SWAPS(ap_wd); //fill in the length
    else
        rfmp_packet[0] = ap_wd; //fill in the length
    all_ok = send_config_apk (tmid, rfmp_packet, status);

    if (debug_pwrup)
        {
        if (all_ok) pr (P_LTX_ALL, "%s driver config complete\n", tmid_to_tmname (tmid));
        else 
            {
            pr (P_LTX_ALL, "%s config failed: %s\n", tmid_to_tmname (tmid), 
                status ? dsp_status_msg (*status) : "unknown error");
            }
        }
    return (all_ok);
    }


/*-h- static BOOL config_rf3g(WORD tmid, LWORD *status)
 *  
 *      WORD            tmid;        * id of tm to configure (in case I care)    *
 *  
 *  Configures the RF3G TM to the correct hardware configuration. The Action Packet
 *      format is as follows:
 *
 *              [ TM_CONFIGURATION               ]
 *              [ # of words in apk              ]
 *              [ first  head num (if present)   ]
 *              [ second head num (if present)   ]
 *              [ TM_EOAP                        ]
 *                                             
 *      
 *  Returns YES if successful, NO if not.
 */             
#define RF3G_CONFIG_APK_MAX_SIZE    10  /* Entire CONFIG action packet plus TM_EOAP */
static BOOL config_rf3g(WORD tmid, LWORD *status)
    {
    HEAD_ID_TYPE        hd = 1; //hard coded
    CRATE_DATA          *crate = 0;

    WORD                rf3g_packet[RF3G_CONFIG_APK_MAX_SIZE] = {0};
    BOOL                all_ok = YES;
    WORD                opcode = TM_CONFIGURATION;
    WORD                ap_wd = 1;  //start from 1, 0 reserved for length
    WORD                hd_index = 0;

    if (debug_pwrup)
        {
        pr (P_LTX_ALL, "Configuring %s driver", tmid_to_tmname (tmid));
        pr (P_LTX_ALL, " on head %d ...\n", hd );
        }

    /* If there is no rf3g controller in the crate tables, exit */
    if ( NO ==  tm_dev_type_present( DEV_RF3G_CONTROL ) )
        {
        if (status)
            *status = TC_TM_NOT_PRESENT;
        return FALSE;
        }
    
    /* initialize the control fields of the action packet buffer */
    rf3g_packet[ap_wd++] = opcode;

    /* Save pointer to number of heads and init to 0 */
    hd_index  = ap_wd++; 
    rf3g_packet[hd_index] = 0;
    
    /* Pack heads into action packet */
    if  (hd == 1)
        {
        if (debug_pwrup) pr (P_LTX_ALL, "Head is %d ...\n", hd );
        if ((crate = get_crate(TH_Ctab_Index)) != NULL)
            {
            rf3g_packet[ap_wd++] = hd;
            rf3g_packet[hd_index]++;
            }   /* end of if (crate_data = ) */
        }
    if (debug_pwrup)
        {
        pr(P_LTX_ALL, "\nRF3G Configuration Action packet, Opcode= %d\n", rf3g_packet[0]);
        }
    
    rf3g_packet[ap_wd++] = TM_EOAP;

    if (debug_pwrup) pr (P_LTX_ALL, "Number of heads is %d, apk len is %d\n", rf3g_packet[hd_index], ap_wd );
    rf3g_packet[0] = ap_wd; //fill in the length
    /* no Bi-Endian swap for RF3G */
    all_ok = send_config_apk (tmid, rf3g_packet, status);

    if (debug_pwrup)
        {
        if (all_ok) pr (P_LTX_ALL, "%s driver config complete\n", tmid_to_tmname (tmid));
        else 
            {
            pr (P_LTX_ALL, "%s config failed: %s\n", tmid_to_tmname (tmid), 
                status ? dsp_status_msg (*status) : "unknown error");
            }
        }
    return (all_ok);
    }




/*-h- static BOOL tm_dev_type_present ( COUNT dev_type ) 
 * 
 *       dev_type - The device type from pwrup_types.h
 * 
 *  This routine tells if the controller is present in the crate tables
 */
static BOOL tm_dev_type_present ( COUNT dev_type )
    {
    CRATE_DATA          *crate = 0;
    SLOT_DATA           *board = 0;
    WORD                cr = 0;
    WORD                i = 0; 
    BOOL                found_dev = NO;

    for ( cr =  TC_CRATE_NUM; cr <= MAX_CRATE_NUM ; cr++ )
        {                          /* for all non-head crates */
        if ( !( crate = get_crate(cr) ))     continue ;

        if (debug_pwrup)
            {
            pr (P_BTUP,"Crate #%d, Crate type is %d\n", cr, crate->crate_type);
            pr (P_BTUP,"total boards in crate is %d\n", crate->board_ct);
            }
        for ( i = crate->board_ct, board = crate->board_data ;
              i ; i--, board++ )
            {
            if (board->dev_type == dev_type)
                {
                if (debug_pwrup)
                    {
                    pr (P_BTUP,"found device #%d in slot #%d \n", dev_type, board->slot);
                    }
                found_dev = YES;
                break;
                }                                    
            }   /* end of for (i = crate-> ) */
        if ( YES == found_dev ) break;
        }   /* end of for (cr = TC_CRATE_NUM) */

    return found_dev;
    }


//
// Local Variables:
// c-file-style: "ltx"
// End:
//

