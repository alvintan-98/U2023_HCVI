/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * inv_baseline_rtns.c  --  This file contains the bootup tm_baseline
 *                           routines for sending the TMs the baseline
 *                           info based upon the results of powerup and
 *                           inventory.
 * 
 *******************************************************************************
 */
#include <stdio.h>  
#include "include/ltx_std.h"
#include "include/status_msg.h"
#include "include/tmid.h"
#include "include/cadence_set.h"
#include "include/inv_bif_funct.h"          
#include "include/inventory_sts.h"
#include "include/strlib.h"
#include "include/global_opcodes.h"

#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"
#include "include/inv_pseudo_crates.hxx"

#include "include/tm_setup_cmds.ph"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h"
#include <sys/types.h>

//the invalid board handle - means all boards
#define NO_HANDLE ((WORD)~0)
/****************************************************************************
 * There are some things to note regarding baselines:
 *    * Baselines assumes that there is a vanilla IU named after the TM.
 *    * Baselines assumes that the controller is a board in the IU for the TM.
 *    * Baselines assumes that the controller has some definite channels
 *      associated with it in inventory ( [chans] HWCOMPONENT( ... ) ).
 ****************************************************************************
 */

static VOID send_board_baseline_to_tm ( WORD crate, SLOT_DATA *slot_data, VOID **err_queue );
static BOOL get_baseline_logic_ok ( WORD bl_inv, WORD bl_cfg,
                                     TM_BASELINE_MODE mode, WORD *bl_to_use );
static VOID get_inv_hw_chans ( TEXT *iuname, WORD crate, WORD slot, 
                                VOID **err_queue, INV_SET *chan_set );
static VOID get_hw_baseline ( TEXT *iuname, INV_SET chan_set,
                               WORD *bl_inv, VOID **err_queue );

static BOOL clear_hd_baseline_data(const char *tmname, WORD tmid, VOID **err_queue);
static BOOL add_hd_baseline_data(const char *tmname, WORD tmid, TEXT *iuname,
                                    WORD baseline, WORD chan_min, WORD chan_max, VOID **err_queue);
static BOOL done_hd_baseline_data (const char *tmname, WORD tmid, VOID **err_queue);
static BOOL done_all_baseline_data(const char *tmname, WORD tmid, VOID **err_queue);



/*-h- VOID send_baseline_info_to_tms ( VOID ) 
 *
 *  This routine sends baseline information to the TMs.
 *  It walks the crate_data table looking for tmid entries.
 *  If there is a tmid entry, it looks for a baseline entry.
 *  If there is no baseline entry, it sends the tm the results
 *  of inventory to the highest baseline possible.  Otherwise,
 *  it compares the user-input baseline entry to the inventory
 *  baseline entry.  The outcome of this comparison is sent to
 *  the tm.
 * 
 *       **err_queue - The error reporting buffer
 */
VOID send_baseline_info_to_tms ( VOID **err_queue, WORD flags)
    {
    WORD n = 0,i;
    CRATE_DATA *crate = NULL;
    BOOL loop = TRUE;
    const char *underline = "=======================================================";
    
    if ( ! do_baselines )
        {
        return;
        }

    pr ( flags, "Checking HW baseline information\n" );
    
    if ( debug_baselines )
        {
        /* Title Headings */
        printf ( "\n" );
        printf ( "BASELINE INFO SENT TO TMs\n" );
        printf ( "=========================\n" );
        printf ( "%20.20s, %4.4s, %40.40s, %16.16s, %9.9s )\n",
                 "TM", "HD", "IU", "CHANS", "BASELINE" );
        printf ( "%20.20s, %4.4s, %40.40s, %16.16s, %9.9s\n",
                 underline, underline, underline, underline, underline );
        }
    
    if(PPU_A_CRATE || PPU_TESTHEAD)
    {
        n = ppu_hdwr.crate_num;
        loop = FALSE;
    }
    else 
        n = TC_CRATE_NUM;


    /* for all non-head crates */
    do
    {
        crate = get_crate(n);
        if ( crate && crate->board_data )
            {
            /* For all boards in the crate */
            for ( i = 0; i < crate->board_ct; i++ )
                {
                send_board_baseline_to_tm ( n, &(crate->board_data[i]), err_queue );
                }
            }
    }while(loop && ++n <= MAX_CRATE_NUM);
    pr ( flags, "Finished Checking HW baseline information\n" );
    
    return;
    }

/*-h- static VOID send_board_baseline_to_tm ( SLOT_DATA *slot_data ) 
 * 
 *       *slot_data - The info for the board passed in
 *
 *  This routine takes in a board and :
 *      * For each baseline and head:
 *          * Gets the channels associated with the TM 
 *          * Looks up the maximum baseline for the iu specified for these channels.
 *          * Applies the rules depending upon -forcebase or -baseline
 *          * Sends the info on to the TM
 */
static VOID send_board_baseline_to_tm ( WORD crate, SLOT_DATA *slot_data, VOID **err_queue )
    {
    WORD tmid;
    const char *tmname;
    TEXT iuname[MAX_IU_STRING_LEN];
    WORD hd;
    WORD chan_min, chan_max;
    WORD baseline, bl_inv, bl_cfg;
    TM_BASELINE_MODE mode;
    BASELINE_LIST *bl = NULL;
    BASELINE_LIST *bl_next = NULL;
    SLOT_CONFIG   *cfg = NULL;
    WORD i,chan,max_chan_num;
    INV_SET chan_set = { 0, NULL };
    BOOL look_for_min;

    /* Keep purify happy */
    chan_set.set_size = 0;
    chan_set.set_data = NULL;
    baseline = 0;
    
    /* If it is not a controller, exit */
    if (NULL == slot_data)              return;
    if (NULL == slot_data->tm_config)   return;
    if (NULL == slot_data->config )		return;

    /* Capture the config and baseline ptrs */
    cfg = slot_data->config;

    /* Determine the tmid and tm name. If it is one controller of a
     * multi-controller, use the multi-controller name.  Exclude the
     * PH controller and tc-based drivers from the list of tms.  In all
     * cases, we are talking to a single control board.
     */
    tmid = slot_data->tm_config->tmid;
    if ( TM_PH_CONTROL == tmid )         
        {
        if ( debug_baselines )  printf ( "tmid is a ph controller, skip\n" );
        return;
        }
    if ( YES == slot_data->tm_config->tc_based )
        {
        if ( debug_baselines )  printf ( "tm is TC based, skip\n" );
        return;
        }
    if ( NO  == driver_is_present[tmid] ) 
        {
        if ( debug_baselines )  printf ( "driver for TM %s(%d) is not presented, skip\n",
                                         tmid_to_tmname(tmid), tmid );
        return;
        }

    do {

        if ( TM_ILLEGAL == slot_data->tm_config->mtm_ctrl_id )
            {
            /* Single controller */
            tmname = tmid_to_tmname ( tmid );
            }
        /* It is a single bank of a multi-tm  */
        else  tmname = tmid_to_tmname ( slot_data->tm_config->mtm_ctrl_id );


        hd = 1; //hard coded head num/* for each head */
            {
            /* If this head is not being considered, move on */
        
            /* If the tm is not configured on the head requested, continue */
            /* if CPS, then check for tm_config of TM_PPS                  */
            if ( ! tm_configured[ (TM_CPS==tmid)?TM_PPS:tmid ] ) continue;

            /* Make sure that if it is not a muxed head controller, that
             * we have the controller for the head specified.
             */
            if ( YES == slot_data->tm_config->sgl_head_only )
                {
                if ( hd != slot_data->head ) continue;
                if ( NO == driver_is_present[ (TM_CPS==tmid)?TM_PPS:tmid ] ) continue;
                }
                 
            /* First clear the baseline database for this tmid and head.
            *  Ignore the status since we want to continue on error
            *  NOTE : no need to clear if TM_CPS; CPS is done after PPS and we need to keep PPS info
            */
            if ( TM_CPS != tmid )
                {
                clear_hd_baseline_data ( tmname, tmid, err_queue );
                }

            /* Set bl to the starting point for each head loop */
            bl  = slot_data->config->bl_list;  

            /* For each possible baseline array element */
            for ( i = 0; i < MAX_BASELINE_ARRAY_ELEM; i++ )
                {
                /* Get the iu name, mode, and config baseline to look for.
                 * If there is no baseline list, then use the tm name as the default.
                 */
                if ( NULL == bl )
                    {
                    strcpy ( iuname, tmname );
                    mode = TM_NOBASE_BEHAV;
                    bl_cfg = 0;
                    bl_next = NULL;
                    }
                else
                    {
                    strcpy ( iuname, bl->iu_name );
                    mode = bl->mode;
                    bl_cfg = bl->baseline;
                    bl_next = bl->next;
                    }

                /* For each baseline entry, get an associated chan set, and baseline from inventory */
                get_inv_hw_chans ( iuname, crate, slot_data->slot, err_queue, &chan_set );
                if (chan_set.set_data == NULL) continue;  /* This IU has no channels on this head */

                /* Figure out the baseline we want from the logic rules for baselines */
                get_hw_baseline ( iuname, chan_set, &bl_inv, err_queue );
                if ( ! get_baseline_logic_ok ( bl_inv, bl_cfg, mode, &baseline ) )
                    {
                    pr_queue_add ( err_queue, P_BTUP,
                                   "Warning: Slot %d, Board %s, Head %d, IU \"%s\":\n           Baseline inventoried (%d) is lower than user-config (%d); Using %d for baseline\n",
                                   slot_data->slot, slot_data->brd_name, hd, iuname, bl_inv, bl_cfg, baseline );
                    pr           ( P_BTUP,
                                   "Warning: Slot %d, Board %s, Head %d, IU \"%s\":\n           Baseline inventoried (%d) is lower than user-config (%d); Using %d for baseline\n",
                                   slot_data->slot, slot_data->brd_name, hd, iuname, bl_inv, bl_cfg, baseline );
                    }

                /* Come up with a list of ( min,max ) chan pairs and send off each pair */
                max_chan_num = ltx_set_words ( chan_set ) * BITS(WORD);

                chan_min = 1;
                chan_max = 1;
                look_for_min = YES;
                for ( chan = chan_min; chan <= max_chan_num; chan++ )
                    {
                    if ( look_for_min )
                        {
                        if ( ltx_isset_element( &chan_set, (INT)chan ) )                        
                            {
                            chan_max = chan_min = chan;
                            look_for_min = NO;
                            }
                        }
                    else
                        {
                        if ( ltx_isset_element( &chan_set, (INT)chan ) ) chan_max = chan;
                        else
                            {
                            if ( debug_baselines )
                                {
                                printf ( "%20s, %4d, %40s, [%6d..%6d], %9d\n",
                                         tmname, hd, iuname, chan_min, chan_max,baseline );
                                }

                            /* Send the data to the tmid */
                            add_hd_baseline_data ( tmname, ( ( TM_CPS==tmid ) ? TM_PPS : tmid ), iuname, baseline,
                                                   chan_min, chan_max, err_queue );
                        
                            /* Set the mode to look for a new channel min/max pair */
                            look_for_min = YES;
                            }
                        }
                    }  /* end for ( chan ... ) */

                /* Clean up the channel set which was allocated in get_hw_chans... */
                if ( chan_set.set_data != NULL )  free ( chan_set.set_data );
                chan_set.set_data = NULL;
                chan_set.set_size = 0;

                /* Break if there is not another baseline entry.  If there is, advance
                 * to it.
                 */
                if ( NULL == bl_next )  break;
                else                    bl = bl_next;
                }  /* end for ( i ... ) */

            /* Inform the TM that we are done with this head */
            done_hd_baseline_data ( tmname, ( ( TM_CPS==tmid ) ? TM_PPS : tmid ), err_queue );
            }  /* end for ( hd ... ) */

        if ( TM_CPS == tmid )
            {
            tmid = TM_PPS;
            }
        else if ( TM_PPS == tmid )
            {
            tmid = TM_CPS;
            }
        
    } while ( TM_CPS == tmid );    /* do { */      //  IF PPS, REPEAT above for CPS
    
    /* Inform the TM that we are done with it. */
    done_all_baseline_data ( tmname, tmid, err_queue );
    }


/*-h- static WORD get_baseline_logic ( WORD bl_inv, WORD bl_cfg, TM_BASELINE_MODE mode ) 
 * 
 *       bl_inv    - The inventory baseline
 *       bl_cfg    - The user-config baseline
 *       mode      - The mode to act upon
 *       bl_to_use - The baseline returned as the answer.
 *
 *   This routine returns the baseline to send to a tm based upon the
 *   mode-specified rules.
 */
static BOOL get_baseline_logic_ok ( WORD bl_inv, WORD bl_cfg,
                                     TM_BASELINE_MODE mode, WORD *bl_to_use )
    {
    BOOL sts_ok = YES;
    WORD baseline = 0;

    switch ( mode )
        {
        case TM_NOBASE_BEHAV :
            baseline = bl_inv;
            break;
        case TM_BASELINE_BEHAV :
            baseline = bl_cfg;
            if ( bl_inv < bl_cfg )
                {
                baseline = bl_inv;
                sts_ok = NO;
                }
            break;
        case TM_FORCEBASE_BEHAV :
            baseline = bl_cfg;
            if ( bl_inv < bl_cfg )
                {
                sts_ok = NO;
                }
            break;
        default :   /* Should never happen */
            baseline = 0;
            break;
        }
    
    *bl_to_use = baseline;
    return sts_ok;
    }
        

/*-h- static VOID get_hw_chans_baseline ( TEXT *iuname, 
 *                                         INV_SET *chan_set, WORD *bl_inv ) 
 * 
 *       *iuname     - The iu name to query inventory for
 *       *chan_set  - The channel set which is allocated in this routine
 *
 *  This routine queries inventory on the channels of the IU that the driver
 *  'board' contributes to.  It then steps up the baselines from 1 to
 *  MAX_BASELINE to see if the same chans are present on the baseline.  As soon
 *  as the baseline channels start disappearing, we stop and return the last
 *  available baseline with all the chans of the driver board.
 *
 */
static VOID get_inv_hw_chans ( TEXT *iuname, WORD crate, WORD slot,
                                VOID **err_queue, INV_SET *chan_set )
    {
    WORD     ctl_words = 0;
    WORD     all_words = 0;
    WORD     max_words = 0;
    WORD     max_set_sz = 0;
    WORD     *set_ptr = NULL;
    const char *filter  = "control";
    WORD     i;
    LWORD    status   = STS_OK;
    INV_SET  allchans = { 0, NULL };
    INV_SET  ctlchans = { 0, NULL };
    WORD     bd_cr = 0, bd_sl = 0; //board crate/slot number
    BDB_REF  control_bd = ILLEGAL_BDB_REF;
    BDB_REF *bd_refs = NULL;
    BOOL newmem = TRUE;
    WORD count = 0;

    /* Specifically initialize so purify is happy */
    status   = STS_OK;
    control_bd = NO_HANDLE;
    set_ptr = NULL;
    allchans.set_size = 0;
    allchans.set_data = NULL;
    ctlchans.set_size = 0;
    ctlchans.set_data = NULL;
    
    /* Get all the control boards for this IU */
    bd_refs = inv_get_iu_board_refs ( iuname, &allchans, filter, &count, &newmem, &status );
    if ( STS_OK != status )
        {
        pr_queue_add ( err_queue, P_BTUP, "IU = %s, %s\n",
                       iuname, dsp_status_msg (status) );
        pr ( P_BTUP, "IU = %s, %s\n",
             iuname, dsp_status_msg (status) );
        if ( NULL != bd_refs && newmem) free(bd_refs);
        return;
        }

    /* If there are no control boards, then exit */
    if ( !bd_refs )
        return;
    
    /* Now get the board handle that matches this slot */
    for ( i = 0; i < count; i++ )
        {
        bd_cr = bdb_ref_to_crate_num(bd_refs[i]);
        bd_sl = bdb_ref_to_slot_num(bd_refs[i]);
        if ( (bd_sl == slot) && (bd_cr == crate) )
            {
            control_bd = bd_refs[i]; //found it
            break;
            }
        }

    /* We do not need the board list anymore. */
    if ( NULL != bd_refs && newmem) free(bd_refs);

    if ( ILLEGAL_BDB_REF == control_bd ) //didn't get one
        {
        pr_queue_add ( err_queue, P_BTUP,
                       "Error: IU \"%s\" head does not have a controller in slot %d\n",
                       iuname, slot );
        pr           (            P_BTUP, 
                       "Error: IU \"%s\" head does not have a controller in slot %d\n",
                       iuname, slot );
        return;
        }

    /* Now get the list of channels that the controller contributes to */
    inv_restricted_board_chans ( iuname, bdb_ref_to_board_handle(control_bd),
                                      &ctlchans, &status );
    if ( STS_OK != status )
        {
        pr_queue_add ( err_queue, P_BTUP, "IU = %s, %s\n",
                       iuname, dsp_status_msg (status) );
        pr           (            P_BTUP, "IU = %s, %s\n",
                       iuname, dsp_status_msg (status) );
        if ( NULL != ctlchans.set_data ) free ( ctlchans.set_data );
        return;
        }
    
    /* Get all the channels for this IU */
    inv_restricted_board_chans ( iuname, COMPLETE_IU_CHANS,
                                      &allchans, &status );
    if ( STS_OK != status )
        {
        pr_queue_add ( err_queue, P_BTUP, "IU = %s, %s\n",
                       iuname, dsp_status_msg (status) );
        pr           (            P_BTUP, "IU = %s, %s\n",
                       iuname, dsp_status_msg (status) );
        if ( NULL != ctlchans.set_data ) free ( ctlchans.set_data );
        if ( NULL != allchans.set_data ) free ( allchans.set_data );
        return;
        }

    /* If either the controller chans or the IU chans are 0,
     * then the baseline stays at 0.  Else, we will take the intersection
     * of the two.  This is done because:
     *    * The controller could well be set to [all].  In this
     *      case, we have to intersect it with the TM to make sure
     *      that we look for baselines on only those channels.
     *    * The controller might just consist of a few of the channels.
     *      In this case, we just want to look at those channels of the IU
     *      that this controller controls.
     *    * Only some of the channels might be present on the controller.
     *      By intersecting, we are looking for baselines on chans that are
     *      controlled by the controller that are present.
     */
    if ( (0 == ctlchans.set_size) || (0 == allchans.set_size) )
        {
        if ( NULL != ctlchans.set_data ) free ( ctlchans.set_data );
        if ( NULL != allchans.set_data ) free ( allchans.set_data );
        return;
        }

    /* Get the max allocated size of the two input sets */
    ctl_words = ltx_set_words ( ctlchans );
    all_words = ltx_set_words ( allchans );
    if ( ctl_words > all_words ) max_words = ctl_words;
    else                         max_words = all_words;

    /* Get the max possible non-extended element of both sets. */
    max_set_sz = max_words * BITS(WORD);
         
    /* Create a set of the correct size */
    chan_set->set_data = NULL;
    set_ptr   = (WORD *) calloc ( max_words, sizeof ( WORD ) );
    if ( set_ptr == NULL )
        {
        status = INVENTORY_ALLOCATION_ERROR;
        pr_queue_add ( err_queue, P_BTUP, "%s\n", dsp_status_msg (status) );
        pr           (            P_BTUP, "%s\n", dsp_status_msg (status) );
        if ( ctlchans.set_data  != NULL) free ( ctlchans.set_data );
        if ( allchans.set_data  != NULL) free ( allchans.set_data );
        if ( set_ptr            != NULL) free ( set_ptr   );
        return;
        }
    chan_set->set_data = set_ptr;
    chan_set->set_size = max_set_sz;

    if ( ! ltx_set_and ( ctlchans, allchans, chan_set ) )
        {
        status = STS_BAD_STS;
        pr_queue_add ( err_queue, P_BTUP, "%s\n", dsp_status_msg (status) );
        pr           (            P_BTUP, "%s\n", dsp_status_msg (status) );
        if ( NULL != set_ptr           ) free ( set_ptr   );
        chan_set->set_data = NULL;
        chan_set->set_size = 0;
        }
    
    if ( ctlchans.set_data != NULL ) free ( ctlchans.set_data );
    if ( allchans.set_data != NULL ) free ( allchans.set_data );
    return;
    }

/*-h- static VOID get_hw_baseline ( TEXT *iuname, INV_SET chan_set, WORD *bl_inv, VOID **err_queue ) 
 * 
 *       *iuname     - The IU name
 *       chan_set    - The channel set to look at
 *       *bl_inv     - The output baseline
 *       **err_queue - The error queue
 *
 *  This function performs an iu_present on the baseline IU for the channels
 *  in chan_set.  It increments the baseline until the baseline IU is no longer
 *  found.
 */
static VOID get_hw_baseline ( TEXT *iuname, INV_SET chan_set,
                               WORD *bl_inv, VOID **err_queue )
    {
    LWORD status = STS_OK;
    BOOL  iu_is_present;
    INT i;
    TEXT iu_baseline[MAX_IU_STRING_LEN];
    const char *bl_str = "_baseline_";
    WORD baseline = 0;  /* Everyone gets baseline 0 as a gimme */
    WORD number_index;

    /* Empty input sets are automatically the minimum baseline */
    if ( ltx_set_is_empty (chan_set) )
        {
        *bl_inv = 0;
        return;
        }
    
    /* Create the root of <IU>_baseline_ before adding the number suffix.  Leave
     *  3 empty spaces on the end of the string to append the baseline number.
     */
    strcpy ( iu_baseline, iuname );
    strncat ( iu_baseline, bl_str, (MAX_IU_STRING_LEN - strlen(iu_baseline)) - 3 );
    number_index = strlen(iu_baseline);

    for ( i = 1; i <= MAX_BASELINE; i++ )
        {
        itoa_ltx ( i, &iu_baseline[number_index], 10 );
        iu_is_present = inv_iu_present ( iu_baseline, &chan_set, &status );

        /* Override the fault on bad name, since we are auto-generating IU
         * names.  If a fault comes back, it simply means the IU is not present.
         * Fault on all other statuses.
         */
        if ( INVENTORY_BAD_IU_NAME == status )
            {
            status = STS_OK;
            iu_is_present = FALSE;
            }
        else if ( STS_OK != status )
            {
            pr_queue_add ( err_queue, P_BTUP, "IU = %s,%s\n",
                           iu_baseline, dsp_status_msg (status) );
            pr           (            P_BTUP, "IU = %s, %s\n",
                           iu_baseline, dsp_status_msg (status) );
            }

        /* If the IU is present, then increment the baseline and go until it is
         * no longer present.  Then subtract one and exit.
         */
        if ( ! iu_is_present )
            {
            baseline = i - 1;
            break;
            }
        }

    *bl_inv = baseline;
    }



/*-h- static BOOL clear_hd_baseline_data ( TEXT *tmname, WORD tmid 
 * 
 *       *tmname - The passed in name of the tm
 *       tmid    - The tmid (could be multi)
 *
 *  Sends off the action packet to clear the head baseline data.
 */
static BOOL clear_hd_baseline_data(const char *tmname, WORD tmid, VOID **err_queue)
    {
    WORD          apk[10]; /* Should be enough */
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;
    LWORD         status = STS_OK;
    WORD          ii;

    if ( debug_baselines )  printf ( "Clearing baselines for tm %s\n", tmname);
    pkt = 1; //the first word is the length
    apk[pkt++]   = TM_BASELINE_FUNCTIONS;
    apk[pkt++]   = TM_CLR_HD_BASELINE;
    apk[pkt++]   = 1; //hard coded
    apk[pkt++]   = TM_EOAP;
    apk[0] = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );
    if ( ! all_ok || status != STS_OK)
        {
        pr_queue_add ( err_queue, P_BTUP,
                       "Error sending baseline clear action packet to tmid %s\n",
                       tmname);
        pr           ( P_BTUP,
                       "Error sending baseline clear action packet to tmid %s\n",
                       tmname);
        }
    return all_ok;
    }


/*-h- static BOOL add_hd_baseline_data ( WORD tmid, TEXT *iuname, WORD baseline, WORD chan_min, WORD chan_max) 
 * 
 *       tmid     - the tmid number
 *       *iuname  - The name of the IU
 *       baseline - The baseline of the IU
 *       chan_min - The minimum channel this baseline applies to
 *       chan_max - The maximum channel this baseline applies to
 *
 *  This sends off an action packet which adds a baseline to a driver.
 */
static BOOL add_hd_baseline_data(const char *tmname, WORD tmid, TEXT *iuname,
                                    WORD baseline, WORD chan_min, WORD chan_max, VOID **err_queue)
    {
    BOOL          all_ok = TRUE;
    WORD          apk[(MAX_IU_STRING_LEN/2) + 10]; /* Should be enough */
    WORD          pkt = 0;
    LWORD         status = STS_OK;

    pkt = 1; //the first WORD is the length
    //init apk
    memset(apk, 0, sizeof(apk));
    if(need_swap(tmid))
        {
        apk[pkt++]   = SWAPS(TM_BASELINE_FUNCTIONS);
        apk[pkt++]   = SWAPS(TM_ADD_HD_BASELINE);
        apk[pkt++]   = SWAPS(1);  //hard coded
        apk[pkt++]   = SWAPS(baseline);
        apk[pkt++]   = SWAPS(chan_min);
        apk[pkt++]   = SWAPS(chan_max);
        /* Bi-Endian, no swap for string */
        pkt += put_string_into_word_array ( &apk[pkt], iuname, MAX_IU_STRING_LEN/2 );
        apk[pkt++]   = SWAPS(TM_EOAP);
        apk[0]       = SWAPS(pkt);
        }
    else
        {
        apk[pkt++]   = TM_BASELINE_FUNCTIONS;
        apk[pkt++]   = TM_ADD_HD_BASELINE;
        apk[pkt++]   = 1;  //hard coded
        apk[pkt++]   = baseline;
        apk[pkt++]   = chan_min;
        apk[pkt++]   = chan_max;
        pkt += put_string_into_word_array ( &apk[pkt], iuname, MAX_IU_STRING_LEN/2 );
        apk[pkt++]   = TM_EOAP;
        apk[0]       = pkt;
        }

    all_ok = proc_tm_apk ( tmid, apk, &status );
    if ( ! all_ok || status != STS_OK)
        {
        pr_queue_add ( err_queue, P_BTUP,
                       "Error sending baseline channel action packet to tmid %s, chans [%d..%d], IU %s\n",
                       tmname, chan_min, chan_max, iuname );
        pr           ( P_BTUP,
                       "Error sending baseline channel action packet to tmid %s, chans [%d..%d], IU %s\n",
                       tmname, chan_min, chan_max, iuname );
        }

    
    return all_ok;
    }

/*-h- static BOOL done_hd_baseline_data ( TEXT *tmname, WORD tmid ) 
 * 
 *       *tmname - The name of the tm
 *       tmid    - The tmid
 *
 *  Informs the tm board that we are done sending baseline data for this hd.
 */
static BOOL done_hd_baseline_data(const char *tmname, WORD tmid, VOID **err_queue)
    {
    WORD          apk[10]; /* Should be enough */
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;
    LWORD         status = STS_OK;
    WORD          ii;

    pkt = 1;  //the first WORD is the length
    apk[pkt++]   = TM_BASELINE_FUNCTIONS;
    apk[pkt++]   = TM_DONE_HD_BASELINE;
    apk[pkt++]   = 1; //hard coded
    apk[pkt++]   = TM_EOAP;
    apk[0] = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );
    if ( ! all_ok || status != STS_OK)
        {
        pr_queue_add ( err_queue, P_BTUP,
                       "Error sending baseline done action packet to tmid %s\n",
                       tmname);
        pr           ( P_BTUP,
                       "Error sending baseline done action packet to tmid %s\n",
                       tmname);
        }
    return all_ok;
    }

/*-h- static BOOL done_all_baseline_data ( TEXT *tmname, WORD tmid) 
 * 
 *       *tmname - tmname
 *       tmid    - tmid number
 *
 *  Informs the driver that all baselines are done for all heads.
 */
static BOOL done_all_baseline_data(const char *tmname, WORD tmid, VOID **err_queue)
    {
    WORD          apk[10]; /* Should be enough */
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;
    LWORD         status = STS_OK;
    WORD          ii;
    
    pkt = 1; //the first WORD is the length
    apk[pkt++]   = TM_BASELINE_FUNCTIONS;
    apk[pkt++]   = TM_DONE_ALL_BASELINE;
    apk[pkt++]   = TM_EOAP;
    apk[0] = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );
    if ( ! all_ok || status != STS_OK)
        {
        pr_queue_add ( err_queue, P_BTUP,
                       "Error sending baseline done action packet to tmid %s\n",
                       tmname);
        pr           ( P_BTUP,
                       "Error sending baseline done action packet to tmid %s\n",
                       tmname);
        }
    return all_ok;
    }
