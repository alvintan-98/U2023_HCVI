/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_wrappers.cxx  -- Contains wrappers for unwrapping rfmp action packets and
 *                      sending data back to the TC.
 *******************************************************************************
 *
 *  Revision:
 *
 *  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  01-03-11    pssm    SPR LTXun14139 - fixed use of 'RFMP_TM_OBJECT::ltx_only_set_mod_type' in routine 'rfmp_ltx_mod_type'
 *                                     - included VxWorks files 'vxWorks.h' and 'sysLib.h'
 *  00-11-06    dlr     Added rfmp_add_cals_embedded
 *  00-08-07    dlr     Created from rfp_wrappers.cxx
 *  00-08-15    dlr     Added 5'th RF gen
 */


/* To Do List:
 * ===========
 *   * Put in inventory call to quad_port_list_to_port_list
 *   * Figure out problem with the action packet for a channel set. (34 is too high)
 */
#ifdef VXWORKS
#include "vxWorks.h"
#include "sysLib.h"
#endif /* VXWORKS */

#include "rfmp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "include/tm_util.h"
#include "include/rfmp.h"
#include "rfmp_wrappers.h"
#include "include/tm_macros.h"

#include "include/tm_util.h"
#include "include/status.h" 
#include "include/tm_status_page.h"
#include "include/tm_alarm.h"


#include "include/tm_data_xfer.h"
#include "include/tm_inventory_iudb.h"
#include "include/tm_data_types.h"
#include "include/directed_calibration.h"


#include "include/rfmp_sts.blt.h"

#include "rfmp_util.hxx"
#include "include/rfmp_init.ph"
#include "rfmp_local.hxx"

#include "include/tc_pinmap.h"
#include "../evx_include/tester_resource.h"

/* external (to the driver) prototype headers */
#include "include/tm_alarm_lib.ph"
#include "include/tm_malloc_lib.ph"
#include "include/tm_tbox_lib.ph"
#include "include/tm_gpib.h"
#ifdef DEBUG
#include "include/tm_dbx_lib.ph"
#endif

#include "rfmp_tm_object.hxx"
#include "include/rfmp_main.ph"
#include "include/rfmp_fcttab.h"
#include "include/tm_baselines.h"
#include "rfmp_resbw_mode_tab.hxx"

// This is used for status page, and for information for the sim.
RFMP_STATUS global_status_buf;

FLOAT glbl_carrier_lvl_dbm[RFMP_MAX_PORTS];
FLOAT glbl_bigass_buf[RFMP_MAX_IO_FLOATS];
BOOL  gbl_second_measure = FALSE;
RFMP_SERIAL_INTERNAL_VAR_TBL glbl_serial_tbl;
WORD generators_to_inventory = 0x0000;
bool need_init_driver = true;

EXPORT RFMP_LAST_CHAN_INFO  global_ch_info1;
EXPORT RFMP_LAST_CHAN_INFO  global_ch_info2;

// We need these two for rfp compatibility 
PRIVATE BOOL  global_lo_src[MAX_HEAD_NUM] = { FALSE } ;
PRIVATE BOOL  global_lo_src_st[MAX_HEAD_NUM][RF_MAX_STATES_PER_HD];

PRIVATE LWORD local_var_num;
PRIVATE LWORD local_var_num_1;

EXPORT  RFMP_LOCAL_MEASURE_VAR  m_local_measure[MAX_HEAD_NUM][RFMP_MAX_LOCAL_MEASURE_VARS]; 
EXPORT  APK_RET_TYPE rfmp_restore_state ( BOOL restore_all_gens );

PRIVATE LWORD rfmp_fct_baseline_chan_sts ( WORD reqd_baseline, WORD chan );
PRIVATE LWORD rfmp_fct_baseline_sts ( WORD reqd_baseline );
PRIVATE APK_RET_TYPE rfmp_set_meas_wbif_all(RFMP_MEASURE_MODE wbif_mode);
PRIVATE LWORD append_data_and_td_to_glbl_buf (WORD qport, WORD tm_port,
                                              LWORD data_pts, FLOAT *lcl_buf);
LWORD rfmp_dir_cal_add_calfactor( RFMP_CALFACTOR_TAB caltab, WORD num_data_typ,
                                 LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *factor );


EXPORT VOID set_global_lo_src( WORD hd, BOOL is_sourcing )
    {
    global_lo_src[hd-1] = is_sourcing;
    }

EXPORT BOOL get_global_lo_is_src( WORD hd )
    {
    return global_lo_src[hd-1];
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_clear_serial_buf(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_CLEAR_SERIAL_BUF ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_clear_serial_buf(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    
    DBX_BEGIN("rfmp_clear_serial_buf");
    glbl_serial_tbl.num_entries = 0;

    DBX_END();
    return(retval);
    }

PRIVATE LWORD append_data_and_td_to_glbl_buf (WORD qport, WORD tm_port,
                                              LWORD data_pts, FLOAT *lcl_buf)
    {
    LWORD sts = STS_OK;
    LWORD i;
    LWORD td_points;
    WORD  entry;
    WORD  hd;
    
    hd = get_current_head();

    if (RFMP_MAX_SAMPLES < data_pts)
        {
        sts_fail ( &sts, __FILE__, __LINE__,  RFMP_BAD_SAMPLES );
        return sts;
        }

    entry  = glbl_serial_tbl.num_entries + 1;
    if (RFMP_MAX_SERIAL_INTERNAL_VARS < entry)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        return sts;
        }

    /* Copy local data */
    glbl_serial_tbl.tbl[entry-1].qport    = qport;
    glbl_serial_tbl.tbl[entry-1].data_pts = data_pts;
    for (i = 0; i < data_pts; i++)
        {
        glbl_serial_tbl.tbl[entry-1].data_buf[i] = lcl_buf[i];
        }

    /* Get time domain data */
    if (STS_OK == sts) sts = rfmp_tm->get_last_time_domain_num_pts(&td_points);
    if (STS_OK == sts)
        {
        glbl_serial_tbl.tbl[entry-1].td_pts = td_points;
        sts = rfmp_tm->get_last_time_domain_data ( RFMP_VOLTS, glbl_serial_tbl.tbl[entry-1].td_volts,
                                                   td_points, rfmp_dig_map( hd, tm_port ) );
        }

    if (STS_OK == sts) glbl_serial_tbl.num_entries++;
    return sts;
    }

WORD rfmp_quad_port_to_tm_chan ( WORD quad_port, LWORD *sts )
    {
    WORD tm_chan = 0;
    
    if ( TRUE == quad_port_mod_is_present ( sts, FALSE ) )
         {
         tm_chan = rfmp_quad_port_to_tm_chan_map ( quad_port );
         }
    else tm_chan = quad_port;

    return tm_chan;
    }

/*-h- PRIVATE LWORD quad_port_list_to_port_list ( RFMP_QUAD_PORT_LIST *qplist, RFMP_PORT_LIST *plist) 
 * 
 *       *qplist - Quad port list input
 *       *plist  - Port list output
 *
 *   Returns a list of TM ports in which the ports are unique.
 */
PRIVATE LWORD quad_port_list_to_port_list ( RFMP_QUAD_PORT_LIST *qplist,
                                            RFMP_PORT_LIST *plist)
    {
    WORD i;
    BOOL chan_present[RFMP_MAX_PORTS];
    WORD tm_out_chan, tm_idx;
    LWORD sts = STS_OK;

    // zero out initially
    for (i = 0; i < RFMP_MAX_PORTS; i++) chan_present[i] = FALSE;

    // Count the unique instances of the channels returned.
    plist->length = 0;
    for (i = 0; i < qplist->length; i++)
        {
        tm_out_chan = rfmp_quad_port_to_tm_chan ( qplist->ports[i], &sts );
        if ( STS_OK != sts ) break;
        if ( (tm_out_chan > 0) && (tm_out_chan <= RFMP_MAX_PORTS) )
            {
            tm_idx = tm_out_chan - 1;
            
            // record only unique instances
            if (FALSE == chan_present[tm_idx])
                {
                plist->ports[plist->length] = tm_out_chan;
                plist->length++;
                chan_present[tm_idx] = TRUE;
                }
            }  //if tm_out ...
        else
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_INVALID_PORT_DATA );
            break;
            }
        }      // for ...
    return sts;
    }

/*-h- PRIVATE LWORD qplist_to_plist_per_qp ( RFMP_QUAD_PORT_LIST *qplist, RFMP_QUAD_PORT_LIST *plist) 
 * 
 *       *qplist - Quad port list input
 *       *plist  - Port list output
 *
 *   Returns a list of TM ports which has a 1 to 1 correspondence
 *   with the input quad ports.
 */
PRIVATE LWORD qplist_to_plist_per_qp ( RFMP_QUAD_PORT_LIST *qplist,
                                       RFMP_QUAD_PORT_LIST *plist)
    {
    WORD i;
    LWORD sts = STS_OK;

    // If it is a quad port scm, use the quad port to tm port mapping
    // to find the equivalent tm ports.
    plist->length = qplist->length;
    for (i = 0; i < qplist->length; i++)
        {
        plist->ports[i] = rfmp_quad_port_to_tm_chan ( qplist->ports[i], &sts );
        if ( STS_OK != sts ) break;
        }      // for ...
    return sts;
    }

/*-h- PRIVATE LWORD rfmp_fct_baseline_sts ( WORD reqd_baseline ) 
 * 
 *       reqd_baseline - The required baseline
 *
 *  This function checks the baseline level on user statements
 *  to make sure they should be allowed to run this functionality.
 *  It also clears the ltx-only error buffer.
 */
PRIVATE LWORD rfmp_fct_baseline_sts ( WORD reqd_baseline )
    {
    LWORD sts = STS_OK; 
    WORD  i;
    WORD  port = 0;

    sts_clear_err_buf();
    for ( i = 0; i < global_ch_info1.quad_ports.length; i++ )
        {
        port = global_ch_info1.quad_ports.ports[i];
        if (STS_OK == sts) sts = rfmp_fct_baseline_chan_sts ( reqd_baseline, port );
        }
    return sts;
    }

/*-h- PRIVATE LWORD rfmp_fct_baseline_sts ( WORD reqd_baseline, WORD chan ) 
 * 
 *       reqd_baseline - The required baseline
 *       chan          - The channel input
 *   This routine caches the rfmp baselines and returns status
 *   depending upon whether the baselines requirements are fulfilled.
 */
PRIVATE LWORD rfmp_fct_baseline_chan_sts ( WORD reqd_baseline, WORD chan )
    {
    WORD  hd;
    WORD  chan_baseline;
    LWORD sts = STS_OK;

    // Turn off baseline checking if 0x8000 flag is set.
    DEBUG_LB_( return sts; );
    
    // First get the current baseline on this channel.
    hd = get_current_head();
    chan_baseline = get_current_tm_baseline ( hd, "rfmp", chan );

    // Now make sure the reqd baseline is less than or equal to the actual baseline.
    if ( (NO_BASELINE_ENTRY == chan_baseline) ||
         (reqd_baseline > chan_baseline) )
        {
        switch (reqd_baseline)
            {
            case 0: sts = RFMP_BASELINE_0_HW_REQD; break;
            case 1: sts = RFMP_BASELINE_1_HW_REQD; break;
            case 2: sts = RFMP_BASELINE_2_HW_REQD; break;
            case 3: sts = RFMP_BASELINE_3_HW_REQD; break;
            case 4: sts = RFMP_BASELINE_4_HW_REQD; break;
            case 5: sts = RFMP_BASELINE_5_HW_REQD; break;
            default: return RFMP_SW_FAULT;
            }
        }
    else sts = STS_OK;

    return sts;
    }

PRIVATE BOOL local_fault_ck ( LWORD sts, WORD *ap_sts, INT line_no, TEXT *filenm = (TEXT *)__FILE__)
    {
    // Keep compiler happy
    INT junk; TEXT *junk2; junk = line_no; junk2 = filenm;
    BOOL faulted;

    if ( STS_OK != sts )
        {
        *ap_sts  = ABORT_AP;
        rfmp_set_fault(sts);
        DEBUG_(printf ( "Faulting line %d file %s\n", line_no, filenm ) );
        faulted = TRUE;
        }
    else
        {
        *ap_sts = CONT_AP;
        faulted = FALSE;
        }
    return faulted;
    }

PRIVATE LWORD pin_to_ipin(WORD pin_num, WORD * ipin)
    {
    PINMAP_STRUCT *pinmap_ptr;
    LWORD sts = STS_OK;
  
    DBX_BEGIN("pin_to_ipin");

    if(cur_active_head == NO_HEAD) 
        {
        sts = RFMP_INVALID_PIN_DATA;
        DBX_END();     
        return sts;
        }
    pinmap_ptr = &pinmap[cur_active_head-1];
    
    if ((!pinmap_ptr->data) ||
        (pin_num >= pinmap_ptr->n_pins) ||
        (evRFMP >= pinmap_ptr->n_instrs))
        {
        sts = RFMP_INVALID_PIN_DATA;
        DBX_END();     
        return sts;
        }

    *ipin=(pinmap_ptr->pin_instr_to_ipin_array + pinmap_ptr->n_instrs * pin_num)[evRFMP];
    if(*ipin >=pinmap_ptr->n_pins)
        {
        sts = RFMP_INVALID_PIN_DATA;
        DBX_END();     
        return sts;
        }
    DBX_END();
    return sts;
    }

PRIVATE LWORD ipin_to_port(WORD ipin, LWORD site, WORD * port)
    {
    PINMAP_STRUCT *pinmap_ptr;
    
    DBX_BEGIN("pin_to_ipin");
    
    pinmap_ptr = &pinmap[cur_active_head-1];
    *port=(pinmap_ptr->ipin_site_to_chan_array + pinmap_ptr->n_sites * ipin)[site];

    DBX_END();
    return STS_OK;
    }

PRIVATE LWORD pin_to_quad_port_list(WORD pin_num, WORD index,
                                    RFMP_QUAD_PORT_LIST *qlist)
    {
    WORD ipin, port, site;
    LWORD sts = STS_OK;

    DBX_BEGIN("pin_to_quad_port_list");

    sts =pin_to_ipin(pin_num, &ipin);
    if( (STS_OK != sts) || (is_pinmap_null_or_err(ipin)) )
        {
        DEBUG_(printf ("Error line %d file %s\n",__LINE__, __FILE__) );
        sts = RFMP_INVALID_PIN_DATA;
        DBX_END();
        return sts;
        }
    for(site = 0; site <pinmap[cur_active_head-1].n_sites; site++)
        {
        if(active_sites[(cur_active_head - 1)] & (1<<site))//Site active
            {
            sts=ipin_to_port(ipin, site, &port);
            if((STS_OK != sts) ||
               is_pinmap_null_or_err(port) ||
               (port == 0)|| (port > RFMP_MAX_QUAD_PORTS))
                {
                DEBUG_(printf ("Error line %d file %s\n",__LINE__, __FILE__) );
                sts = RFMP_INVALID_PIN_DATA;
                DBX_END();
                return sts;
                }
            else  qlist->ports[index++]=port;
            }
        }

    qlist->length = index;
    
    DBX_END();
    return sts;
    }


/*-h- EXPORT VOID dyn_default_alloc(void)
 *******************************************************************************
 *
 *               RF3G Specific DYN_DEFAULT_ALLOC
 *
 *  The toolbox routines don't set dyn_b_ptr correctly, so let's
 *      do it here!!
 *..............................................................................
 */
VOID  dyn_default_alloc(void) 
    { 

    DBX_BEGIN( "dyn_default_alloc (RF3G version)" ); 

    if (Is_Head_B(cur_active_head))
        {
        cur_dyn_ptr = dyn_b_ptr = dyn_b_start;
        }
    
    DBX_END();
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_set_ptrs()
 ******************************************************************************
 *
 *   Replaces ptrs_routine in tm_tbox (see rfmp_main)
 *
 *   Called from reinitialize in tm_tbox when REINITIALIZE cookies
 *     sent. This is caused by prog unload.
 *
 *   Called from clear_all_alarm_fault in TM_TBOX
 *
     RJN-Not sure what we should do with it, if anything??
 *.............................................................................
 */                                                                                       
EXPORT VOID rfmp_set_ptrs(void)
    {
    DBX_BEGIN("rfmp_set_ptrs");
    DBX_END();
    }


/*-h- EXPORT APK_RET_TYPE load_pinmap(VOID) 
 *
 *   Replaces load_pinmap in tm_tbox:
 *       Allocates memory for and loads pinmap data from
 *       TM_LOAD_PINMAP action packet. Fills in pointers in pinmap structure
 *       which is defined in tm_tbox.
 *
 *    AP_PTR ->[<word>]  n_pins
 *             [<word>]  n_instruments
 *             [<word>]  n_sites
 *             [<word>*n_pins*n_instrs]  pin_instr_to_ipin_array
 *             [<word>*n_pins*n_sites]  ipin_site_to_chan_array
 *             [<word>*n_pins]  pin_info_vector
 */
EXPORT APK_RET_TYPE load_pinmap(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    PINMAP_STRUCT * pinmap_ptr = &pinmap[(cur_active_head)-1];
    LWORD size_in_words, size_in_bytes;
    
    DBX_BEGIN("load_pinmap");

    pinmap_ptr->n_pins = AP_WORD();
    pinmap_ptr->n_instrs = AP_WORD();
    pinmap_ptr->n_sites=AP_WORD();
    pinmap_ptr->n_pin_groups=AP_WORD();
    pinmap_ptr->first_pin_group=AP_WORD();

    size_in_words=(pinmap_ptr->n_pins * pinmap_ptr->n_instrs) +
                  (pinmap_ptr->n_pins * pinmap_ptr->n_sites) +
                   pinmap_ptr->n_pins;
    size_in_bytes = size_in_words * sizeof(WORD);

    //Free existing buffer, if any
    if(pinmap_ptr->data != (WORD *)NULL)
        free(pinmap_ptr->data);

    if((pinmap_ptr->data = (WORD *) malloc(size_in_bytes)) == (WORD *)NULL)
        {
        local_fault_ck (RFMP_MEMORY_ERROR, &retval, __LINE__ );
        DBX_END();
        return(ABORT_AP);
        }
    memcpy(pinmap_ptr->data, ap_ptr.w, size_in_bytes);
    ap_ptr.w+= size_in_words;

    pinmap_ptr->pin_instr_to_ipin_array=pinmap_ptr->data;
    pinmap_ptr->ipin_site_to_chan_array= pinmap_ptr->pin_instr_to_ipin_array +
                                         (pinmap_ptr->n_pins * pinmap_ptr->n_instrs);
    pinmap_ptr->pin_info_vector = pinmap_ptr->ipin_site_to_chan_array +
                                         (pinmap_ptr->n_pins * pinmap_ptr->n_sites);
    pinmap_ptr->pin_activate_vector = (WORD *)NULL; //Not used in TM
    pinmap_ptr->pin_deactivate_vector = (WORD *)NULL; //Not used in TM
      
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE set_active_sites(VOID) 
 *
 *   Replaces set_active_sites in tm_tbox:
 *
 *    AP_PTR ->[LWORD] active sites
 *
 */

EXPORT APK_RET_TYPE set_active_sites(VOID)
{
  DBX_BEGIN("set_active_sites");

  active_sites[(cur_active_head)-1] = AP_LWORD();
  DBX_END();
  return(CONT_AP);
}

/*-h- EXPORT APK_RET_TYPE rfmp_gate(VOID) 
 * 
 *   AP_PTR ->[ WORD ] gate on or off
 */
EXPORT APK_RET_TYPE rfmp_gate(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFMP_GATE_MODES  gate_sts;

    DBX_BEGIN("rfmp_gate");

    gate_sts = (RFMP_GATE_MODES)AP_WORD();
    if(gate_sts & RFMP_GATE_LIST)
        {
        gate_sts = (RFMP_GATE_MODES)(gate_sts & ~RFMP_GATE_LIST); //turn off list bit
        for(WORD x=0; x<global_ch_info1.port_list.length; x++)
            {
            sts = rfmp_tm->gate_src_port ( global_ch_info1.port_list.ports[x], gate_sts );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
    else //Gate them all off
        {
        for(WORD x=1; x<= RFMP_MAX_PORTS; x++)
            {
            sts = rfmp_tm->gate_src_port (x, gate_sts );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
        
    DBX_END();
    return(retval);
    }

EXPORT APK_RET_TYPE call_tm_done_all_baseline ( VOID )
    {
    DBX_BEGIN("call_tm_done_all_baseline");

    rfmp_tm->init_hw_for_inventory();
    
    DBX_END();
    return CONT_AP;
    }


/*-h- EXPORT APK_RET_TYPE rfmp_get_inventory(VOID) 
 * 
 * FUNCTION PKT FORMAT:
 *   OP  [ RFMP_GET_INVENTORY ]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD ] size_in_bytes
 *   [ WORD ]  number of generators
 *   for i = 0 to num generators
 *       [ WORD ]  model of generator
 *       [ LWORD ] serial number of gen
 *   end_for
 *
 *  Uses the status page call to get the inventory of the
 *  generators in the TM and pass to the TC.
 */
EXPORT APK_RET_TYPE rfmp_get_inventory(VOID)
    {
    LWORD sts              = STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    RFMP_STATUS     local_sts;
    RFMP_GEN_STATUS *gen_sts = NULL;
    WORD       i;
    DBX_BEGIN("rfmp_get_inventory");

    sts = rfmp_tm->get_status ( &local_sts );

    if ( STS_OK == sts )
        {
        /* Send back number of gen */
        ANS_LEN(0);                // reset ans_loc
        ANS_WORD((RFMP_TOTAL_GEN));    // return the number of gens
        *ans_loc += sizeof(WORD);
        
        /* Now send info for each gen */
        for ( i = 0; i < NUM_RFMP_GEN; i++ )
            {
            gen_sts = &(local_sts.gen_status[i]);
            ANS_WORD((gen_sts->gen_model));  // return the gen model
            *ans_loc += sizeof(WORD);  
            ANS_LWORD((gen_sts->serial_no)); // return the serial number
            *ans_loc += sizeof(LWORD); 
            }

        /* Now send info for each clock gen */
        for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
            {
            gen_sts = &(local_sts.clk_status[i]);
            ANS_WORD((gen_sts->gen_model));  // return the gen model
            *ans_loc += sizeof(WORD);  
            ANS_LWORD((gen_sts->serial_no)); // return the serial number
            *ans_loc += sizeof(LWORD); 
            }

        ++ans_req;        // signal the tc we are ready with reply
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_ltx_only_set_resbw(VOID) 
 * 
 *   AP_PTR ->[ WORD ] resbw val to set
 * 
 */
EXPORT APK_RET_TYPE rfmp_ltx_only_set_resbw(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    RFMP_RESBW_MODE resbw;
    DBX_BEGIN("rfmp_ltx_only_set_resbw");

    resbw = (RFMP_RESBW_MODE)AP_WORD();

    sts = rfmp_tm->ltx_only_set_resbw ( resbw );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_save_chan_list(VOID) 
 * 
 *   OPCODE = RFMP_SAVE_CHAN_LIST
 *
 *  Saves the current channel list to the backup list.
 */
EXPORT APK_RET_TYPE rfmp_save_chan_list(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    DBX_BEGIN("rfmp_save_chan_list");

    global_ch_info2  = global_ch_info1 ;
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_set_oneport_vector(VOID) 
 *
 *   OPCODE = RFMP_SET_ONEPORT_VECT
 *   AP_PTR ->[ WORD    ]  Resbw value
 *            [ FLOAT   ]  level
 *            [ DOUBLE  ]  frequency
 *            [ WORD    ]  flags
 */
EXPORT APK_RET_TYPE rfmp_set_oneport_vector(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    DBX_BEGIN("rfmp_set_oneport_vector");
    WORD  reqd_baseline = 0;
    WORD  i;
    WORD  port, cal_port;

    RFMP_RESBW_MODE    resbw  = (RFMP_RESBW_MODE) AP_WORD();
    FLOAT         level       = AP_FLOAT();
    DOUBLE        freq        = AP_DOUBLE();
    RFMP_VOLTS_DBM level_flag = (RFMP_VOLTS_DBM) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    for ( i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        port     = global_ch_info1.port_list.ports[i];
        cal_port = global_ch_info1.quad_ports.ports[i];

        if ( STS_OK == sts ) sts = rfmp_tm->set_oneport_vector( port, cal_port, resbw, level,
                                                                freq, level_flag );
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_set_twoport_vector(VOID) 
 * 
 *   OPCODE = RFMP_SET_TWOPORT_VECT
 *   AP_PTR ->[ WORD    ]  Resbw value
 *            [ FLOAT   ]  level    
 *            [ WORD    ]  dut gain units
 *            [ FLOAT   ]  dut gain level
 *            [ DOUBLE  ]  frequency
 *            [ WORD    ]  flags  
 */
EXPORT APK_RET_TYPE rfmp_set_twoport_vector(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    WORD          reqd_baseline = 0;
    WORD          i;
    WORD          measport, srcport;
    WORD          calmeasport, calsrcport;
    DBX_BEGIN("rfmp_set_twoport_vector");

    RFMP_RESBW_MODE    resbw          = (RFMP_RESBW_MODE) AP_WORD();
    FLOAT         level          = AP_FLOAT();
    RFMP_VOLTS_DBM dut_gain_units = (RFMP_VOLTS_DBM) AP_WORD();
    FLOAT         dut_gain       = AP_FLOAT();
    DOUBLE        freq           = AP_DOUBLE();
    RFMP_VOLTS_DBM level_flag     = (RFMP_VOLTS_DBM) AP_WORD();

    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    if ( global_ch_info1.port_list.length != global_ch_info2.port_list.length )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MISMATCHED_NUMBER_OF_PORTS);
        }
    else
        {
        for ( i = 0; i < global_ch_info1.port_list.length; i++ )
            {
            srcport  = global_ch_info2.port_list.ports[i];
            measport = global_ch_info1.port_list.ports[i];

            calsrcport  = global_ch_info2.quad_ports.ports[i];
            calmeasport = global_ch_info1.quad_ports.ports[i];

            if ( STS_OK == sts )
                {
                sts = rfmp_tm->set_twoport_vector( measport, srcport,
                                                   calmeasport, calsrcport,
                                                   resbw, level, 
                                                   dut_gain_units, dut_gain,
                                                   freq, level_flag );
                }
            }
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfmp_meas_oneport_vector(VOID) 
 * 
 *   OPCODE = RFMP_MEAS_ONEPORT_VECT
 *   AP_PTR ->[ WORD   ]  RFMP_ONEPORT_VECT_MEAS type
 *            [ WORD   ]  flags        
 *            [ LWORD  ]  option ( avg )
 */
EXPORT APK_RET_TYPE rfmp_meas_oneport_vector(VOID)
    {
    LWORD sts              = STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    LWORD        num_meas  = 1;
    FLOAT        result[RFMP_MAX_PORTS][2];
    WORD         data_pts;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfmp_meas_oneport_vector");
#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfmp_tm->get_status(&global_status_buf);
#endif

    RFMP_ONEPORT_VECT_MEAS meas_type = (RFMP_ONEPORT_VECT_MEAS) AP_WORD();
    RFMP_MEASURE_FLAGS flags = (RFMP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
 
    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
         
    if(global_ch_info1.port_list.length == 0)
        {
        sts=RFMP_INVALID_PORT_DATA;
        }
    else
        {
        sts = rfmp_tm->meas_oneport_vector ( &global_ch_info1.port_list, flags, meas_type,
                                             num_meas, result );
        }

    if ( RFMP_STANDING_WAVE_RATIO == meas_type ) data_pts = 1;
    else                                         data_pts = 2;
        
    WORD x, y, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            if (RFMP_STANDING_WAVE_RATIO == meas_type)
                {
                var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE;
                for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                    {
                    qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                    tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                    var_ptr->data[qpidx].float_local = result[tm_pidx][0];
                    }
                }
            else
                {
                var_ptr->local_data_type = RFMP_LOCAL_ARRAY_2;
                for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                    {
                    qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                    tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                    for ( y = 0; y < data_pts; y++ )
                        {
                        var_ptr->data[qpidx].array_2_local[y] = result[tm_pidx][y];
                        }
                    }
                }               
            } // STS...
        } // flags & ...

    else /*not local, requires answer */
        {
        ANS_LEN(0);                // reset ans_loc
        if ( STS_OK == sts )   // If we have a bad status, send back nothing
            {
            // set the data length
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( data_pts );                          // dimensions
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);  
                if ( 2 == data_pts )
                    {
                    ANS_LCOUNT ( 2 );            // 2nd dim
                    *ans_loc += sizeof(LCOUNT);  
                    }
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                for ( y = 0; y < data_pts; y++ )
                    {
                    ANS_FLOAT( result[tm_pidx][y] );        // return the data
                    *ans_loc += sizeof(FLOAT);  
                    }
                }
            }
        ++ans_req;        // signal the tc we are ready with reply
        }  
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_meas_twoport_vector(VOID) 
 * 
 *   OPCODE = RFMP_MEAS_TWOPORT_VECT
 *   AP_PTR ->[ LWORD  ]  calc_type;
 *            [ WORD   ]  flags        
 *            [ LWORD  ]  option ( avg )
 */
EXPORT APK_RET_TYPE rfmp_meas_twoport_vector(VOID)
    {
    LWORD             sts      =STS_OK; 
    APK_RET_TYPE      retval    = CONT_AP;
    LWORD             num_meas  = 1;
    RFMP_LEVEL_CALCS   calc_type;
    RFMP_MEASURE_FLAGS flags;
    FLOAT             result[RFMP_MAX_PORTS][2][2][2];
    WORD hd = get_current_head()-1;
    RFMP_PORT_LIST *measports;
    RFMP_PORT_LIST *srcports;

    DBX_BEGIN("rfmp_meas_twoport_vector");

#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfmp_tm->get_status(&global_status_buf);
#endif

    // Gotta get the calc, flags and the number of measurements
    calc_type = (RFMP_LEVEL_CALCS)AP_LWORD();
    flags = (RFMP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
 
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();  

    if(global_ch_info1.port_list.length == 0)
        {
        sts=RFMP_INVALID_PORT_DATA;
        }
    else if (global_ch_info2.port_list.length == 0) 
        {
        sts=RFMP_INVALID_PORT_DATA;
        }
    else 
        {
        srcports  = &global_ch_info2.port_list;
        measports = &global_ch_info1.port_list;
        sts = rfmp_tm->meas_twoport_vector ( measports, srcports, 
                                            flags, calc_type,
                                            num_meas, result );
        }

    WORD x, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            var_ptr->local_data_type = RFMP_LOCAL_ARRAY_2x2x2;
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                for ( LWORD i = 0; i < 2; i++ )
                    {   
                    for ( LWORD j = 0; j < 2; j++ )
                        {
                        for ( LWORD k = 0; k < 2; k++ )
                            {
                            var_ptr->data[qpidx].array_2_2_2_local[i][j][k] = result[tm_pidx][i][j][k];
                            }
                        }   
                    }
                }   
            }               
        }  // flags & ...
    else /*not local, requires answer */
        {
        ANS_LEN(0);                // reset ans_loc
        if ( STS_OK == sts )   // If we have a bad status, send back nothing
            {
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( 4 );                          // dimensions
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( 2 );  // dim 2
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( 2 );  // dim 3
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( 2 );  // dim 4
                *ans_loc += sizeof(LCOUNT);
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                for ( LWORD i = 0; i < 2; i++ )
                    {   
                    for ( LWORD j = 0; j < 2; j++ )
                        {
                        for ( LWORD k = 0; k < 2; k++ )
                            {
                            ANS_FLOAT( result[tm_pidx][i][j][k] );        // return the data
                            *ans_loc += sizeof(FLOAT);
                            }
                        }
                    }
                }
            }
        ++ans_req;        // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_ltx_only_gate(VOID) 
 * 
 *   AP_PTR ->[ WORD ] gate on or off
 */
EXPORT APK_RET_TYPE rfmp_ltx_only_gate(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFMP_GATE_MODES  gate_sts;

    DBX_BEGIN("rfmp_gate");

    gate_sts = (RFMP_GATE_MODES)AP_WORD();
    if(gate_sts & RFMP_GATE_LIST)
        {
        gate_sts = (RFMP_GATE_MODES)(gate_sts & ~RFMP_GATE_LIST); //turn off list bit
        for(WORD x=0; x<global_ch_info1.port_list.length; x++)
            {
            sts = rfmp_tm->gate_ltx_only_src_port ( global_ch_info1.port_list.ports[x], gate_sts );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
    else //Gate them all off
        {
        for(WORD x=1; x<= RFMP_MAX_PORTS; x++)
            {
            sts = rfmp_tm->gate_ltx_only_src_port (x, gate_sts );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
        
    DBX_END();
    return(retval);
    }


/*-h- LWORD tm_dir_cal_del_calfactor( WORD hd, TEXT *cal_name ) 
 * 
 *       hd        - The head to delete the calfactors on.
 *       *cal_name - The type of calfactors to delete
 *
 *  This is called from tm_tbox/tm_fct_dir_cal.c, and is the
 *  global opcode to delete the mentioned calfactors.
 */
LWORD tm_dir_cal_del_calfactor( WORD hd, TEXT *cal_name )
    {
    RFMP_CALFACTOR_TAB caltab;
    HEAD_ID_TYPE save_active_head;
    LWORD sts = STS_OK;

    save_active_head = cur_active_head;
    cur_active_head  = hd;

    caltab = (RFMP_CALFACTOR_TAB)get_rfmp_str_to_CALFACTOR_TAB( cal_name );
    if (NO_ENTRY == caltab)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_CALFACTOR_NAME );
        printf ("Bad calfactor type %s\n", cal_name);
        }
    else   sts = rfmp_tm->clear_calfactors( caltab );
    
    cur_active_head = save_active_head;
    return sts;
    }

/*-h- LWORD tm_dir_cal_add_calfactor( WORD hd, TEXT *cal_name, WORD num_data_typ, LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *calfactor ) 
 * 
 *       hd           - The head we intend
 *       *cal_name    - The text name of the calfactor type
 *       num_data_typ - The number of data types in the cal
 *       *data_type   - The data types that are sent up
 *       *factor      - The calfactors that of the above data type
 *
 *  This call adds a calfactor to the driver.
 */
LWORD tm_dir_cal_add_calfactor( WORD hd, TEXT *cal_name, WORD num_data_typ,
                                LCOUNT *data_type,
                                DIR_CAL_CALFACTOR_DATA_PT *factor )
    {
    RFMP_CALFACTOR_TAB caltab;     /* All Calfactors */
    HEAD_ID_TYPE save_active_head;
    LWORD sts = STS_OK;

    save_active_head = cur_active_head;
    cur_active_head  = hd;
    
    caltab = (RFMP_CALFACTOR_TAB)get_rfmp_str_to_CALFACTOR_TAB( cal_name );
    if (NO_ENTRY == caltab)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_CALFACTOR_NAME );
        }
    else
        {
        sts = rfmp_dir_cal_add_calfactor( caltab, num_data_typ, data_type, factor );
        }
        
    cur_active_head = save_active_head;
    return sts;
    }

/*-h- LWORD rfmp_dir_cal_add_calfactor( RFMP_CALFACTOR_TAB caltab, WORD num_data_typ, LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *factor ) 
 * 
 *       num_data_typ - The number of data types in the cal
 *       *data_type   - The data types that are sent up
 *       *factor      - The calfactors that of the above data type
 *       caltab       - The caltab to add calfactors to
 *
 *  Adds a calfactor to the driver from directed cal
 */
LWORD rfmp_dir_cal_add_calfactor( RFMP_CALFACTOR_TAB caltab, WORD num_data_typ,
                                 LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *factor )
    {
    LWORD sts = STS_OK;
    FLOAT             calfactor[NUM_RFMP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    WORD              srcpath;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFMP_TONE_TYPE     tone_type;  /* Vector Only */
    WORD              i;
    WORD              num_data_types;
    LCOUNT           *data_typ_ptr;
    /*                              port     path     freq       calfactor */
    LCOUNT  scalar_data_arr[]   = { TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT };

    /*                              port     measpath srcpath  tone     err_term  freq      cf_real   cf_imag */
    LCOUNT  oneport_data_arr[]  = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };

    /*                              portmeas portsrc  measpath srcpath  tone     err_term  freq      cf_real   cf_imag */
    LCOUNT  twoport_data_arr[]  = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };

    if ( RFMP_IS_SCALAR_PATH(caltab) )
        {
        num_data_types = sizeof(scalar_data_arr)/sizeof(LCOUNT);
        data_typ_ptr   = scalar_data_arr;
        }
    else if ( RFMP_IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        if ( RFMP_IS_TWOPORT_PATH(caltab) )
            {
            num_data_types = sizeof(twoport_data_arr)/sizeof(LCOUNT);
            data_typ_ptr   = twoport_data_arr;
            }
        else /* oneport */
            {
            num_data_types = sizeof(oneport_data_arr)/sizeof(LCOUNT);
            data_typ_ptr   = oneport_data_arr;
            }
        }
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_CALFACTOR_NAME );
        return sts;
        }
            
    /* Check to make sure we have the right number of params */
    if (num_data_types != num_data_typ)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_NUM_CALFACTOR_PARAMS );
        return sts;
        }
    
    /* Check to make sure each param is of the correct data type */
    for (i = 0; i < num_data_typ; i++)
        {
        if (data_typ_ptr[i] != data_type[i])
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_TYPE_CALFACTOR_PARAM );
            return sts;
            }
        }
    
    /* If we are here, then we have good data to add */
    if ( RFMP_IS_SCALAR_PATH(caltab) )
        {
        sts = rfmp_tm->add_calfactor ( caltab,  factor[0].wd, factor[1].wd,
                                      factor[2].dbl, factor[3].flt );
        }
    else if ( RFMP_IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        if ( RFMP_IS_TWOPORT_PATH(caltab) )
            {
            calfactor[0] = factor[7].flt;
            calfactor[1] = factor[8].flt;
            measpath     = factor[2].wd ;
            srcpath      = factor[3].wd ;
            tone_type    = (RFMP_TONE_TYPE)factor[4].wd ;
            sts = rfmp_tm->add_twoport_calfactor( caltab, factor[0].wd, factor[1].wd,
                                                 measpath, tone_type, srcpath,
                                                 factor[5].wd, factor[6].dbl, calfactor );
            }
        else  /* Oneport */
            {
            calfactor[0] = factor[6].flt;
            calfactor[1] = factor[7].flt;
            measpath     = factor[1].wd ;
            srcpath      = factor[2].wd ;
            tone_type    = (RFMP_TONE_TYPE)factor[3].wd ;
            sts = rfmp_tm->add_oneport_calfactor( caltab, factor[0].wd,
                                                 measpath, tone_type, srcpath,
                                                 factor[4].wd, factor[5].dbl, calfactor );
            }
        }
    
    return sts;
    }

/*-h- EXPORT APK_RET_TYPE rfmp_clear_cals(VOID) 
 * 
 *   AP_PTR ->[ WORD ] cal table to clear
 */
EXPORT APK_RET_TYPE rfmp_clear_cals(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    DBX_BEGIN("rfmp_clear_cals");
    sts = rfmp_tm->clear_calfactors( (RFMP_CALFACTOR_TAB)AP_WORD() );
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_add_gen_calfactor(VOID) 
 * 
 *    AP_PTR ->[ WORD   ]  Which generator
 *             [ WORD   ]  Which generator mode
 *             [ DOUBLE ]  Which gen output level
 *             [ FLOAT  ]  calfactor
 * 
 */
EXPORT APK_RET_TYPE rfmp_add_gen_calfactor(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD gen;
    WORD mode;
    DOUBLE level;
    FLOAT  calfactor;
    
    DBX_BEGIN("rfmp_add_gen_calfactor");
    gen       = AP_WORD();
    mode      = AP_WORD();
    level     = AP_DOUBLE();
    calfactor = AP_FLOAT();

    sts = rfmp_tm->add_calfactor ( RFMP_GEN_LEVEL_CAL, gen, mode, level, calfactor );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return (retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_read_gen_calfactor(VOID) 
 * 
 *    AP_PTR ->[ WORD   ]  Which generator
 *             [ WORD   ]  Which generator mode
 *             [ DOUBLE ]  Which gen output level
 * 
 */
EXPORT APK_RET_TYPE rfmp_read_gen_calfactor(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD gen;
    WORD mode;
    DOUBLE level;
    FLOAT  calfactor;
    RFMP_CALFACTOR_SOURCE calsrc;
    
    DBX_BEGIN("rfmp_read_gen_calfactor");
    gen    = AP_WORD();
    calsrc = (RFMP_CALFACTOR_SOURCE)AP_WORD();
    mode   = AP_WORD();
    level  = AP_DOUBLE();

    sts = rfmp_tm->get_calfactor ( RFMP_GEN_LEVEL_CAL, gen, mode, level,
                                  calsrc, &calfactor );
             
    local_fault_ck ( sts, &retval, __LINE__ );
    ANS_LEN(sizeof(FLOAT));
    ANS_FLOAT(calfactor);
    ++ans_req;
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return (retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_add_cals(VOID) 
 *
 *    OPCODE   [RFMP_ADD_CAL] 
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ DOUBLE ]  frequency
 *             if ( RFMP_IS_SCALAR_PATH(caltab) )
 *                 [ WORD   ]  src/meas path
 *                 [ FLOAT  ]  calfactor
 *             else // VECTOR PATH
 *                 [ WORD  ] measure rfpath 
 *                 [ LWORD ] onetone or twotone src path
 *                 [ WORD  ] source path
 *                 [ WORD  ] error term
 *                 [ LWORD ]  NULL        
 *        VD_PTR-> [ FLOAT  ]  calfactor[0]
 *                 [ FLOAT  ]  calfactor[1]
 * Adds a calfactor
 */
EXPORT APK_RET_TYPE rfmp_add_cals(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    FLOAT             calfactor[NUM_RFMP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    RFMP_CALFACTOR_TAB caltab;     /* All Calfactors */
    DOUBLE            freq;       /* All Calfactors */
    WORD              path;       /* Scalar Only */
    WORD              port;       /* Scalar & 1-port vector */
    WORD              srcpath;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFMP_TONE_TYPE     tone_type;  /* Vector Only */
    WORD              err_term;   /* Vector Only */
    LWORD             junk;       /* Vector Only */
    WORD              srcport;    /* 2-Port Vector Only */
    WORD              measport;   /* 2-Port Vector Only */

    DBX_BEGIN("rfmp_add_cals");

    caltab = (RFMP_CALFACTOR_TAB)AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((global_ch_info1.port_list.length == 0) || (global_ch_info1.port_list.length >1)) sts = RFMP_INVALID_PORT_DATA ;
    else if ( RFMP_IS_SCALAR_PATH(caltab) )
        {
        /* Use quad port reference for scalar ports */
        port = global_ch_info1.quad_ports.ports[0];
        path       = AP_WORD();
        calfactor[RFMP_REAL_NUM] = AP_FLOAT();
        sts = rfmp_tm->add_calfactor ( caltab, port, path, freq, calfactor[RFMP_REAL_NUM] );
        }
    else if ( RFMP_IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        measpath   = AP_WORD();
        tone_type  = (RFMP_TONE_TYPE)AP_LWORD();
        srcpath    = AP_WORD();
        err_term   = AP_WORD();
        junk       = AP_LWORD();
        calfactor[RFMP_REAL_NUM] = VD_FLOAT();
        calfactor[RFMP_IMAG_NUM] = VD_FLOAT();

        if ( RFMP_IS_TWOPORT_PATH(caltab) )
            {
            measport  = global_ch_info1.port_list.ports[0];
            srcport = global_ch_info2.port_list.ports[0];
            sts = rfmp_tm->add_twoport_calfactor ( caltab, measport, srcport, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calfactor );
            }
        else /* Oneport */
            {
            port  = global_ch_info1.port_list.ports[0];
            sts = rfmp_tm->add_oneport_calfactor ( caltab, port, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calfactor );
            }
       }
    else  sts = RFMP_BAD_CALFACTOR_TYPE;
            
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_add_cals_embedded(VOID) 
 *
 *    OPCODE   [RFMP_ADD_CAL_EMBEDDED] 
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ WORD  ] ltx_only or embedded all rfpaths?
 *             [ DOUBLE ]  frequency
 *              If embedded LTX_INTERNAL_USE_ONLY Specified meas rfpath
 *                 [ WORD  ] measure rfpath
 *              Else Embedded all meas rfpath's
 *                 [ LWORD ]  NULL        
 *        VD_PTR-> [ FLOAT  ]  calfactor[0]
 *                 [ FLOAT  ]  calfactor[1]
 *                 [ FLOAT  ]  calfactor[2]
 *                 [ FLOAT  ]  calfactor[3]
 *                 [ FLOAT  ]  calfactor[4]
 *                 [ FLOAT  ]  calfactor[5]
 *                 [ FLOAT  ]  calfactor[6]
 *                 [ FLOAT  ]  calfactor[7]
 *
 * Adds an embedded VECTOR calfactor
 */

EXPORT APK_RET_TYPE rfmp_add_cals_embedded(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    FLOAT             calfactor[NUM_RFMP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    FLOAT             calfactor_emb[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM] = {{0.0,0.0},{0.0,0.0},{0.0,0.0},{0.0,0.0}}; /* dB */
    RFMP_CALFACTOR_TAB caltab;     /* All Calfactors */
    DOUBLE            freq;       /* All Calfactors */
    WORD              srcpath=RFMP_VECTOR_SRCPATH;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFMP_TONE_TYPE    tone_type=RFMP_ONETONE;  /* Vector Only */
    WORD              err_term;   /* Vector Only */
    LWORD             junk;       /* Vector Only */
    WORD              port=0;     /* 1-Port Vector Only */
    WORD              srcport=0;  /* 2-Port Vector Only */
    WORD              measport=0; /* 2-Port Vector Only */
    WORD              emb_flag;   /* flag measpath */
    WORD              twotone_flag = 0;   /* flag 1= twotone */
    WORD              path,start,finish = 0;
    
    DBX_BEGIN("rfmp_add_cals_embedded");

    caltab = (RFMP_CALFACTOR_TAB)AP_WORD();
    if (RFMP_SRC_TO_DUT  == caltab) twotone_flag = AP_WORD();

    emb_flag = AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((global_ch_info1.port_list.length == 0) || (global_ch_info1.port_list.length >1)) sts = RFMP_INVALID_PORT_DATA ;
    else if ( RFMP_IS_USER_VECTOR_CALTAB(caltab) ) /* VECTOR CALFACTOR */
        {
        if (RFMP_IS_USER_TWOPORT_CALTAB(caltab))
            {
            measport  = global_ch_info1.port_list.ports[0];
            srcport   = global_ch_info2.port_list.ports[0];
            }
        else  port = global_ch_info1.port_list.ports[0];
        
        if ( emb_flag ) /* All meas rfpaths's */
            {
            start  = 0;
            finish = (NUM_MEAS_GAIN_SUBPATHS - 1);
            }
        else  // If the path is specified, use it for the start and finish
            {
            start    = AP_WORD();
            finish   = start;
            }
        junk       = AP_LWORD();              
        for (err_term = RFMP_04_S11; err_term <= RFMP_04_S22; err_term++)
            {
            calfactor_emb[err_term][RFMP_REAL_NUM] = VD_FLOAT();
            calfactor_emb[err_term][RFMP_IMAG_NUM] = VD_FLOAT();
            }  

        /* Do all measure rfpaths */
        for (measpath = start; measpath <= finish; measpath++)
            {                        
            for (err_term = RFMP_04_S11; err_term <= RFMP_04_S22; err_term++)
                {       
                calfactor[RFMP_REAL_NUM]= calfactor_emb[err_term][RFMP_REAL_NUM];
                calfactor[RFMP_IMAG_NUM]= calfactor_emb[err_term][RFMP_IMAG_NUM];
                if (RFMP_IS_USER_TWOPORT_CALTAB(caltab))
                    {
                    sts = rfmp_tm->add_twoport_calfactor ( caltab, measport, srcport, measpath,
                                                           tone_type, srcpath, err_term+1,
                                                           freq, calfactor );
                    }
                else
                    {
                    sts = rfmp_tm->add_oneport_calfactor ( caltab, port, measpath,
                                                           tone_type, srcpath, err_term+1,
                                                           freq, calfactor );
                    }
                }      
            }
        }
    else if (RFMP_IS_USER_SCALAR_CALTAB(caltab))
        // Source or Measure user caltabs
        {
        port = global_ch_info1.port_list.ports[0];
        if ( emb_flag ) /* All paths */
            {
            start  = 0;
            if (RFMP_SRC_TO_DUT  == caltab)
                {
                if (1 == twotone_flag)
                    {
                    finish  = (NUM_RFMP_SRC_TWOTONE_PATHS - 1);
                    finish += RFMP_SRC_TO_DUT_TWOTONE_INCR;
                    start   = RFMP_SRC_TO_DUT_TWOTONE_INCR;
                    }
                else  finish = (NUM_RFMP_SRC_PATHS - 1);
                }
            else if (RFMP_DUT_TO_MEAS == caltab)  finish = (NUM_MEAS_GAIN_SUBPATHS - 1);
            }
        else  // If the path is specified, use it for the start and finish
            {
            if ((RFMP_SRC_TO_DUT == caltab) && (1 == twotone_flag) )
                {
                start    = AP_WORD() + RFMP_SRC_TO_DUT_TWOTONE_INCR;
                finish   = start;
                }
            else
                {
                start    = AP_WORD();
                finish   = start;
                }
            }
        
        calfactor[RFMP_REAL_NUM] = AP_FLOAT();
        for (path = start; path <= finish; path++)
            {
            sts = rfmp_tm->add_calfactor ( caltab,
                                           port, path, freq, calfactor[RFMP_REAL_NUM] );
            }
        }
    else  sts = RFMP_BAD_CALFACTOR_TYPE;
            
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_prepare_cals(VOID) 
 * 
 *   Nothin' but opcode, baby!
 */
EXPORT APK_RET_TYPE rfmp_prepare_cals(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfmp_prepare_cals");
    sts = rfmp_tm->prepare_calfactors();
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_enable_cal_mode(VOID) 
 * 
 * 
 */
EXPORT APK_RET_TYPE rfmp_enable_cal_mode(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfmp_enable_cal_mode");
    sts = rfmp_tm->enable_cal_mode(get_current_head());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_nop(VOID) 
 * 
 *   This routine is used to block on the previous statement from Cadence
 */
EXPORT APK_RET_TYPE rfmp_nop(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    DBX_BEGIN("rfmp_nop");
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_read_err_buf(VOID) 
 * 
 *       Returns the contents of the global error buffer
 * 
 */
EXPORT APK_RET_TYPE rfmp_read_err_buf(VOID)
    {
    DBX_BEGIN("read_err_buf");
    BYTE len;
    TEXT local_err_buf[RFMP_ERR_BUF_SZ];

    /* First, copy the error buffer to the local buf */
    strncpy(local_err_buf, global_err_buf, RFMP_ERR_BUF_SZ);
    local_err_buf[RFMP_ERR_BUF_SZ - 1] = '\0';  /* Ensure null termination for strlen */
    len = (BYTE)strlen(local_err_buf);
    
    /* Push the total data size */
    ANS_LEN( sizeof (BYTE) +  sizeof (BYTE) + len );

    /* Push the len and maxlen */
    ANS_BYTE(RFMP_ERR_BUF_SZ - 1);
    ANS_BYTE(len);

    /* Now push the data */
    strcpy((TEXT *)ans_ptr.b, local_err_buf);
    ans_req++;      /* Note that an answer was requested */

    DBX_END();
    return (CONT_AP);
    }

/*-h- EXPORT APK_RET_TYPE read_status(VOID) 
 * 
 *   read_status fills in and returns the status display info for the RFMP.     :
 *   OPCODE = RFMP_RD_STATUS  
 * 
 */
EXPORT APK_RET_TYPE read_status(VOID)
    {
    LWORD sts              =STS_OK; 
    RFMP_STATUS	*s = &global_status_buf; 
    WORD i;
    WORD hd;

    DBX_BEGIN("read_status");

    hd = get_current_head();

    for (i = 0; i<NUM_RFMP_GEN; i++)  global_status_buf.gen_status[i].is_valid  = FALSE;
    
    ANS_LEN(sizeof(RFMP_STATUS));
    s = (RFMP_STATUS *) ans_ptr.b;

    /* First clear the status struct and get the TM status */
    sts = rfmp_tm->get_status(s);
    if (sts != STS_OK )     /* no active head/status to report */
        rfmp_memcpy((BYTE *)s, (BYTE *)&global_status_buf, sizeof(RFMP_STATUS));
    
    /* Now get the baseline status */
    for ( i = 0; i < RFMP_MAX_QUAD_PORTS; i++ )
        {
        s->rfmp_baselines[i] = get_current_tm_baseline ( hd, "rfmp", i+1 );
        }

    /* Get the tm quad port inventory status */
    if(STS_OK == sts)
        {
        s->quad_port_present = quad_port_mod_is_present( &sts, FALSE );
        }
    
    
    ans_req++;      /* Note that an answer was requested */

    DBX_END();
    return (CONT_AP);
    }
/*-h-   EXPORT APK_RET_TYPE rfmp_reset()
 *
 *  Disconnect all the RFMP connections.
 *
 ..............................................................................
 :                                                                            :
 :             [ RFMP_RESET ]                                                 :
 :  AP_PTR  -> [<WORD>] = Type reset; rfmp, generator, or all                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_reset()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFMP_RESET_TYPE type;

    DBX_BEGIN("rfmp_reset");

    type = (RFMP_RESET_TYPE)AP_WORD();

    sts = rfmp_tm->reset_rfmp(type);
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_lo_src()
 *
 *  Wrapper for "enable rfmp lo to source" statement 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFMP_ENABLE_LO_SRC ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_lo_src()
    {
    LWORD sts           =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;


    DBX_BEGIN("rfmp_lo_src");

    // Inactive in this driver
    // sts=rfmp_tm->enable_lo(USE_AS_SOURCE);  
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_lo_meas()
 *
 *  Wrapper for "enable rfmp lo to measure" statement 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFMP_ENABLE_LO_MEAS ]                                         :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_lo_meas()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfmp_lo_meas");

    // Inactive in this driver
    //sts=rfmp_tm->enable_lo(USE_AS_MEASURE);
    
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_port_wd()
 *
 *  Wrapper to process a port number passed as a word. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [ RFMP_PORT_WORD ]                                             :
 :  AP_PTR->   [ port num       ]                                             :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_port_wd ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    DBX_BEGIN("rfmp_port_wd");

    global_ch_info1.data_type = TM_WORD;
    global_ch_info1.quad_ports.length   = 1;
    global_ch_info1.quad_ports.ports[0] = AP_WORD();
    if(global_ch_info1.quad_ports.ports[0] <=0 || global_ch_info1.quad_ports.ports[0] > RFMP_MAX_QUAD_PORTS)
        {
        DEBUG_(printf("### Bad Port Number (%d) specified\n",global_ch_info1.quad_ports.ports[0]));
        sts = RFMP_INVALID_PORT_DATA;
        RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
        }
    else
        {
        if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                          &global_ch_info1.plist_per_qp );
        if (STS_OK == sts) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports,
                                                               &global_ch_info1.port_list );
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DEBUG_(printf("length=%d quad port=%d retval=%d\n",global_ch_info1.quad_ports.length, global_ch_info1.quad_ports.ports[0],retval));
    DEBUG_(printf("length=%d TM port/qp=%d retval=%d\n",global_ch_info1.plist_per_qp.length, global_ch_info1.plist_per_qp.ports[0],retval));
    DEBUG_(printf("length=%d TM port=%d retval=%d\n",global_ch_info1.port_list.length, global_ch_info1.port_list.ports[0],retval));
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_port_set()
 *
 *  Wrapper to process a set of port numbers. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_PORT_SET                                        :
 :  AP_PTR  -> [set length  ]                                                 :
 :  ANS_PTR -> [set word    ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
#define RFMP_MAX_SET_WORDS    (1+((RFMP_MAX_QUAD_PORTS-1)/BITS(WORD)))
EXPORT APK_RET_TYPE rfmp_port_set ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    WORD chan, i;
    
    WORD set_data[RFMP_MAX_SET_WORDS];
    WORD set_length, x, mask, index;

    DBX_BEGIN("rfmp_port_set");

    // Get the set of ports, which come in in reverse order.
    global_ch_info1.data_type = TM_SET;

    set_length  = AP_WORD();
    for ( i = RFMP_MAX_SET_WORDS; i; i-- )  set_data[i-1] = AP_WORD();
    
    if((set_length == 0) || (set_length > RFMP_MAX_QUAD_PORTS) ||
       (set_data == 0))
        {
        DEBUG_(printf("### NULL Port set or Port set to large specified\n"));
        sts = RFMP_INVALID_PORT_DATA;
        RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
        }
    else
        {
        index = 0;
        chan  = 0;
        for ( i = 0; i < RFMP_MAX_SET_WORDS; i++ )
            {
            for(x=0; x < BITS(WORD); x++)
                {
                chan++;
                mask = 1 << x;
                if(set_data[i] & mask) global_ch_info1.quad_ports.ports[index++] = chan;
                }
            }
        global_ch_info1.quad_ports.length =index;
        if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                          &global_ch_info1.plist_per_qp );
        if (STS_OK == sts) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports,
                                                               &global_ch_info1.port_list );
        }

    DEBUG_(printf("setLength=%d port length=%d\n",set_length, global_ch_info1.quad_ports.length));
    DEBUG_(printf("    Quad Ports: %d\n",global_ch_info1.quad_ports.length);)
    DEBUG_(for(x=0; x < global_ch_info1.quad_ports.length; x++)  printf("    %d\n",global_ch_info1.quad_ports.ports[x]);)
    DEBUG_(printf("    TM Ports/qp: %d\n",global_ch_info1.plist_per_qp.length);)
    DEBUG_(for(x=0; x < global_ch_info1.plist_per_qp.length; x++)  printf("    %d\n",global_ch_info1.plist_per_qp.ports[x]);)
    DEBUG_(printf("    TM Ports: %d\n",global_ch_info1.port_list.length);       )
    DEBUG_(for(x=0; x < global_ch_info1.port_list.length; x++)   printf("    %d\n",global_ch_info1.port_list.ports[x]);  )
        
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);}

/*-h-   EXPORT APK_RET_TYPE rfmp_port_list_c()
 *
 *  Wrapper to process a list of port numbers passed as constants. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_PORT_LIST_C]                                    :
 :  AP_PTR  -> [<word>] no_lements                                              
 :             [<word>] elem #1                                             :
 :             [<word>]   .   
 :             [<word>] elem #n     
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_port_list_c ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD list_length, x;

    DBX_BEGIN("rfmp_port_list_c");
    
    global_ch_info1.data_type = TM_LIST;
    list_length = AP_WORD();

    if((list_length == 0) || (list_length > RFMP_MAX_QUAD_PORTS))
        {
        DEBUG_(printf("### NULL Port list or Port list to large specified\n"));
        sts = RFMP_INVALID_PORT_DATA;
        RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
        }
    else
        {           
        global_ch_info1.quad_ports.length =list_length; 
        for(x=0; x < list_length; x++)
            {        
            global_ch_info1.quad_ports.ports[x] = AP_WORD();
            if((global_ch_info1.quad_ports.ports[x] <=0) || (global_ch_info1.quad_ports.ports[x] >
                                            RFMP_MAX_QUAD_PORTS))
                {
                DEBUG_(printf("### Bad Port Number (%d) specified\n",global_ch_info1.quad_ports.ports[x]));
                sts = RFMP_INVALID_PORT_DATA;
                RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
                break;
                }
            }
        if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                          &global_ch_info1.plist_per_qp );
        if (STS_OK == sts) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports,
                                                               &global_ch_info1.port_list );
        }

    DEBUG_(printf("Quad Port list_length=%d ports:\n",list_length)) ;
    DEBUG_(for(x=0; x < global_ch_info1.quad_ports.length; x++) printf("%d\n",global_ch_info1.quad_ports.ports[x]));
    DEBUG_(printf("TM Port list_length=%d ports:\n",global_ch_info1.port_list.length)) ;
    DEBUG_(for(x=0; x < global_ch_info1.port_list.length; x++) printf("%d\n",global_ch_info1.port_list.ports[x]));
        
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_port_list_v()
 *
 *  Wrapper to process a list of port numbers passed as VD data. Updates port_list.
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_PORT_LIST_V  ]                                                 :
 :  AP_PTR  -> [Dummy Word       ]                                                 :
 :  ANS_PTR -> [Dummy Word       ]                                                 :
 :
 :   VD_DATA   [num of elements  ] 
 :             [element #1       ]
 :             [       .         ]
 :             [element #n       ]
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_port_list_v ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD list_length, x;
    
    DBX_BEGIN("rfmp_port_list_v");
    x           = AP_WORD();/* pop off dummies */
    x           = AP_WORD();
    list_length = VD_WORD();

    global_ch_info1.data_type = TM_LIST;
    if((list_length == 0) || (list_length > RFMP_MAX_QUAD_PORTS))
        {
        DEBUG_(printf("### NULL Port list or Port list to large specified\n"));
        sts = RFMP_INVALID_PORT_DATA;
        RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
        }
    else
        {           
        global_ch_info1.quad_ports.length =list_length; 
        for(x=0; x < list_length; x++)
            {
            global_ch_info1.quad_ports.ports[x] = VD_WORD();
            if((global_ch_info1.quad_ports.ports[x] <=0) || (global_ch_info1.quad_ports.ports[x] >
                                            RFMP_MAX_QUAD_PORTS))
                {
                DEBUG_(printf("### Bad Port Number (%d) specified\n",global_ch_info1.quad_ports.ports[x]));
                sts = RFMP_INVALID_PORT_DATA;
                local_fault_ck ( sts, &retval, __LINE__ );
                RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
                break;
                }
            }
        if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                          &global_ch_info1.plist_per_qp );
        if (STS_OK == sts) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports,
                                                               &global_ch_info1.port_list );
        }

    DEBUG_(printf("Quad Port list_length=%d ports:\n",list_length)) ;
    DEBUG_(for(x=0; x < global_ch_info1.quad_ports.length; x++) printf("%d\n",global_ch_info1.quad_ports.ports[x]));
    DEBUG_(printf("TM Port list_length=%d ports:\n",global_ch_info1.port_list.length)) ;
    DEBUG_(for(x=0; x < global_ch_info1.port_list.length; x++) printf("%d\n",global_ch_info1.port_list.ports[x]));
        
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_pin()
 *
 *  Calls pin_to_port to convert pin number into list of RFMP ports.
 *  List of ports is stored in port_list.ports[]
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_PIN]                                                 :
 :  AP_PTR  -> [<word>]Pin Number                                             :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_pin ()
    {
    WORD retval = CONT_AP;
    WORD pin_num;
    LWORD        sts = STS_OK;

    DBX_BEGIN("rfmp_pin");
    
    pin_num = AP_WORD();

    global_ch_info1.data_type = TM_PIN;
    global_ch_info1.pin_list.length  = 1;
    global_ch_info1.pin_list.pins[0] = pin_num;

    retval = pin_to_quad_port_list(pin_num, 0, &global_ch_info1.quad_ports);
    if(!global_ch_info1.quad_ports.length)
        {
        sts = RFMP_INVALID_PIN_DATA;
        RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
        }
    else
        {
        if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                          &global_ch_info1.plist_per_qp );
        if (STS_OK == sts) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports,
                                                               &global_ch_info1.port_list );
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
    if(retval==CONT_AP)
        {
        DEBUG_NF(WORD x);
        DEBUG_(printf("Pin is: %d : ",pin_num));
        DEBUG_(printf("Quad Ports are: "));
        DEBUG_(for(x=0; x < global_ch_info1.quad_ports.length; x++) printf("%d, ",global_ch_info1.quad_ports.ports[x]));
        DEBUG_(printf("TM Ports are: "));
        DEBUG_(for(x=0; x < global_ch_info1.port_list.length; x++) printf("%d, ",global_ch_info1.port_list.ports[x]));
        DEBUG_(printf("\n"));
        }

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_pin_list_c()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_PIN_LIST_C]                                                 :
 :  AP_PTR  -> [<word>] no_elements                                                 :
 :             [<word>] Pin #1
 :             [<word>]   .
 :             [<word>] Pin #n                                                               :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_pin_list_c ()
    {
    LWORD        sts = STS_OK;
    APK_RET_TYPE retval = CONT_AP;
    WORD list_length;
    WORD x, i;
    WORD pin;

    DBX_BEGIN("rfmp_pin_list_c");

    global_ch_info1.data_type = TM_PIN_LIST;
    list_length = AP_WORD();

    if(list_length == 0)
        {
        DEBUG_(printf("### NULL Pin list specified\n"));
        local_fault_ck (RFMP_INVALID_PIN_DATA, &retval, __LINE__ );
        }
    else
        {
        global_ch_info1.pin_list.length = list_length;
        global_ch_info1.quad_ports.length=0;//Used as starting index into global_ch_info1.port_list.ports[]
                                // in pin_to_quad_port_list()
        for ( i = 0; i < list_length; i++)
            {
            pin = AP_WORD();
            global_ch_info1.pin_list.pins[i] = pin;
            retval=pin_to_quad_port_list(pin,
                                         global_ch_info1.quad_ports.length,
                                         &global_ch_info1.quad_ports);
            if(retval == ABORT_AP)       break;
            }
        }

    if(retval==CONT_AP)//Check for valid RFMP ports
        {
        if((global_ch_info1.quad_ports.length <=0) || (global_ch_info1.quad_ports.length > RFMP_MAX_QUAD_PORTS))
             {
             DEBUG_(printf("### No Ports or too many ports specified\n"));
             sts = RFMP_INVALID_PIN_DATA;
             RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
             }
         else
             {
             for(x = 0; x<global_ch_info1.quad_ports.length; x++)
                 {
                 if((global_ch_info1.quad_ports.ports[x] == 0) || global_ch_info1.quad_ports.ports[x] > RFMP_MAX_QUAD_PORTS)
                     {
                     DEBUG_(printf("### Illegal port numberspecified %d\n",global_ch_info1.quad_ports.ports[x]));
                     sts = RFMP_INVALID_PIN_DATA;
                     RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
                    break;
                     }
                 }
            }
        if ( STS_OK != sts ) local_fault_ck ( sts, &retval, __LINE__ );
        }

    if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                      &global_ch_info1.plist_per_qp );
    if ( STS_OK == sts ) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports, 
                                                             &global_ch_info1.port_list );
    local_fault_ck ( sts, &retval, __LINE__ );
    if(retval==CONT_AP)
        {
        DEBUG_(printf("Pin list len: %d : ",list_length));
        DEBUG_(printf("Quad Ports are: "));
        DEBUG_(for(x=0; x < global_ch_info1.quad_ports.length; x++) printf("%d, ",global_ch_info1.quad_ports.ports[x]));
        DEBUG_(printf("TM Ports are: "));
        DEBUG_(for(x=0; x < global_ch_info1.port_list.length; x++) printf("%d, ",global_ch_info1.port_list.ports[x]));
        DEBUG_(printf("\n"));
        }
        

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_pin_list_v ()
 *
 *  
 :                                                                            :
 :             [RFMP_PORT_LIST_V  ]                                                 :
 :  AP_PTR  -> [<word>] dummy                                                
 :             [<word>] dummy                                                 :
 :
 :   VD_DATA   [<word>] num of pins   
 :             [<word>] pin #1       
 :             [<word>]   .         
 :             [<word>] pin  #n       
 :............................................................................:
 *
 *
 */
EXPORT APK_RET_TYPE rfmp_pin_list_v ()
    {
    APK_RET_TYPE retval = CONT_AP;
    WORD list_length;
    WORD x, i;
    WORD pin;
    LWORD sts = STS_OK;
    
    DBX_BEGIN("rfmp_pin_list_v");

    global_ch_info1.data_type = TM_PIN_LIST;
    x           = AP_WORD();/* pop off dummies */
    x           = AP_WORD();
    list_length = VD_WORD();

    if(list_length == 0)
        {
        DEBUG_(printf("### NULL Pin list specified\n"));
        local_fault_ck (RFMP_INVALID_PIN_DATA, &retval, __LINE__ );
        }
    else
        {
        global_ch_info1.pin_list.length = list_length;
        global_ch_info1.quad_ports.length=0;//Used as starting index into global_ch_info1.quad_ports.ports[]
                           // in pin_to_quad_port_list()
        for( i = 0; i < list_length; i++ )
            {
            pin = VD_WORD();
            global_ch_info1.pin_list.pins[i] = pin;
            retval=pin_to_quad_port_list(pin,
                                         global_ch_info1.quad_ports.length,
                                         &global_ch_info1.quad_ports);
            if(retval == ABORT_AP)       break;
            }
        }

    if(retval==CONT_AP)//Check for valid RFMP ports
        {
         if((global_ch_info1.quad_ports.length <=0) || (global_ch_info1.quad_ports.length > RFMP_MAX_QUAD_PORTS))
             {
             DEBUG_(printf("### No Ports or too many ports specified\n"));
             local_fault_ck (RFMP_INVALID_PIN_DATA, &retval, __LINE__ );
             RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
             }
         else
             { 
             for(x = 0; x<global_ch_info1.quad_ports.length; x++)
                 {
                 if((global_ch_info1.quad_ports.ports[x] == 0) || global_ch_info1.quad_ports.ports[x] > RFMP_MAX_QUAD_PORTS)
                     {
                     DEBUG_(printf("### Illegal port numberspecified %d\n",global_ch_info1.quad_ports.ports[x]));
                     local_fault_ck (RFMP_INVALID_PIN_DATA, &retval, __LINE__ );
                     RFMP_CLEAR_LAST_CHAN_INFO_PTR(&global_ch_info1);
                     break;
                     }
                 }
            }
        }

    if(retval==CONT_AP)
        {
        if (STS_OK == sts) sts = qplist_to_plist_per_qp ( &global_ch_info1.quad_ports,
                                                          &global_ch_info1.plist_per_qp );
        if (STS_OK == sts) sts = quad_port_list_to_port_list ( &global_ch_info1.quad_ports,
                                                               &global_ch_info1.port_list );
        local_fault_ck ( sts, &retval, __LINE__ );
        
        DEBUG_(printf("Pin list len: %d : ",list_length));
        DEBUG_(printf("Quad Ports are: "));
        DEBUG_(for(x=0; x < global_ch_info1.quad_ports.length; x++) printf("%d, ",global_ch_info1.quad_ports.ports[x]));
        DEBUG_(printf("TM Ports are: "));
        DEBUG_(for(x=0; x < global_ch_info1.port_list.length; x++) printf("%d, ",global_ch_info1.port_list.ports[x]));
        DEBUG_(printf("\n"));
        }
        
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process
 *    'wait for rfmp to settle [timeout of <fexpr> [status into <bool>] ]'
 *
 */
EXPORT APK_RET_TYPE rfmp_wait ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    BOOL is_settled = FALSE;
    FLOAT timeout = 300.0;  /* limit of 300 sec */
    RFMP_MISC_FLAGS flags;

    DBX_BEGIN("rfmp_wait");

    flags = (RFMP_MISC_FLAGS)AP_WORD();
    if ( flags & FL_TIMEOUT_SPECIFIED ) timeout = AP_FLOAT();
    
    sts = rfmp_tm->wait_to_settle ( timeout, &is_settled );
    local_fault_ck ( sts, &retval, __LINE__ );

    if ( flags & FL_RETURN_STATUS )
        {
        /* Return the settle status */
        ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
        ANS_WORD ( (WORD)is_settled );
        ++ans_req;                 // signal the tc we are ready with reply
        }

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_settled ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    BOOL is_settled = FALSE;
    
    DBX_BEGIN("rfmp_settled");
    sts = rfmp_tm->get_settle_status ( &is_settled );

    /* Return the settle status */
    ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
    ANS_WORD ( (WORD)is_settled );
    ++ans_req;                 // signal the tc we are ready with reply
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                 
 :  AP_PTR->   [ RFMP_SET_SETTLE_TIME ]            
 :             [ settle time (sec)    ] FLOAT      
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_settle_time ()
    {
    LWORD sts          =STS_OK; 
    WORD  retval       = CONT_AP;
    FLOAT settle_time;           /* seconds */
    DBX_BEGIN("rfmp_set_settle_time");

    settle_time = AP_FLOAT();
    DEBUG_(printf("Setting RFMP settle time to %f ms\n", settle_time * 1000));
    sts = rfmp_tm->set_settle_time( settle_time );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }
    

/*-h-   EXPORT APK_RET_TYPE rfmp_connect_src()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_CONN_SRC ]                                                 :
 :  AP_PTR  -> [ options     ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_connect_src ()
    {
    LWORD sts              =STS_OK; 
    WORD   retval = CONT_AP;
    RFMP_CONN_SRC_OPTIONS options;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfmp_connect_src");
    options = (RFMP_CONN_SRC_OPTIONS)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    for(WORD x=0; x<global_ch_info1.port_list.length; x++)
        {
        if ( STS_OK == sts ) sts = rfmp_tm->conn_source(options, global_ch_info1.port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }

    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_connect_meas()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_CONN_MEAS ]                                                 :
 :  AP_PTR  -> [ options      ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_connect_meas ()
    {
    LWORD sts              =STS_OK; 
    WORD  retval = CONT_AP;
    RFMP_CONN_MEAS_OPTIONS options;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfmp_connect_meas");

    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    options = (RFMP_CONN_MEAS_OPTIONS)AP_WORD();
    for(WORD x=0; x<global_ch_info1.port_list.length; x++)
        {
        if ( STS_OK == sts ) sts = rfmp_tm->conn_meas(options, global_ch_info1.port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
    
    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE rfmp_disconnect_all ()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_DISCONNECT_ALL  ]                                                 :
 :  AP_PTR  -> [ options           ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_disconnect_all()
    {
    LWORD sts              =STS_OK; 
    WORD x, retval =CONT_AP; ;
    RFMP_CONNECT_TYPE option;
    
    DBX_BEGIN("rfmp_disconnect_all");
    option =(RFMP_CONNECT_TYPE) AP_WORD();

    for(x=0; x < RFMP_MAX_PORTS; x++)
        {
        sts = rfmp_tm->disconnect(option, x+1);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
        
    
    DEBUG_(printf("option=%d\n",option));
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE  rfmp_disconnect_ports ()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_DISCONNECT_PORTS  ]                                                 :
 :  AP_PTR  -> [options            ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_disconnect_ports ()
    {
    LWORD sts              =STS_OK; 
    WORD x,  retval=CONT_AP ;
    RFMP_CONNECT_TYPE options;

    DBX_BEGIN("rfmp_disconnect_ports");
    options = (RFMP_CONNECT_TYPE) AP_WORD();

    for(x=0; x < global_ch_info1.port_list.length; x++)
        {
        sts = rfmp_tm->disconnect(options, global_ch_info1.port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
        
    
    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_set_src_phase( VOID ) 
 * 
 *  Wrapper to process set rfmp N source output phase <unit> to <fexpr> [on aux gen[erator]]
 *
 :                                                                            :
 :             [RFMP_SET_SRC_PHASE ]                                                 :
 :  AP_PTR->   [ <float>  ] -- phase
 :             [ <WORD>   ] -- phase units (deg/rad)
 :             [ <WORD>   ] -- gen (any,rf,aux)
 * 
 */
EXPORT APK_RET_TYPE rfmp_set_src_phase( VOID )
    {
    LWORD sts =STS_OK; 
    WORD  retval=CONT_AP ;
    RFMP_ANGLE_UNITS units;
    SHORT_GEN_TYPE  gen_type;
    FLOAT           phase;
    WORD            i;
    WORD            port;
    
    DBX_BEGIN("rfmp_set_src_phase");
    phase    = AP_FLOAT();
    units    = (RFMP_ANGLE_UNITS) AP_WORD();
    gen_type = (SHORT_GEN_TYPE)  AP_WORD();

    for ( i = 0; i < global_ch_info1.port_list.length; i++)
        {
        if ( STS_OK != sts )  break;
        
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->set_src_phase(port, gen_type, units, phase);
        }
    
    local_fault_ck ( sts, &retval, __LINE__ ) ;

    DBX_END();
    return(retval);
    }




/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_fast()
 *
 *  Wrapper to process (set rfmp <port> source to fast range) syntax
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_FAST ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --mode    
 :             [ <float> ] --max level
 :             [ <WORD>  ] --max level flag(dbm, volts, or NO_ENTRY)
 :             if ( max_level_flag != NO_ENTRY )
 :                 {
 :                 [ <float> ] --min level
 :                 [ <word>  ] --min level flag (dbm or volts)
 :                 }                                                           :
 :                                                                            :
 :............................................................................:
 *
 *  Note that the max_units argument is overloaded.  NO_ENTRY on this argument
 *  implies the use of the default arguments.  Note that this statement can control
 *  either onetone, or twotone with aux at the default.
 */
EXPORT APK_RET_TYPE rfmp_set_src_fast ( VOID )
    {
    WORD retval = CONT_AP;
    LWORD sts = STS_OK;
    FLOAT max, min = 0;
    RFMP_RANGE_MODE mode;
    RFMP_VOLTS_DBM  max_flag, min_flag;
    WORD            reqd_baseline = 0;
    WORD            port;
    
    DBX_BEGIN("rfmp_set_src_fast");

    mode     = (RFMP_RANGE_MODE) AP_WORD();
    max      = AP_FLOAT();
    max_flag = (RFMP_VOLTS_DBM) AP_WORD();
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );
    
    if ( NO_ENTRY != max_flag )
        {
        // Defaults for l2 params 
        min      = AP_FLOAT();
        min_flag = (RFMP_VOLTS_DBM) AP_WORD();
        if      ( RFMP_DBM   == max_flag ) max = max; // Do nothing
        else if ( RFMP_VOLTS == max_flag ) max = voltsToDbm ( max );
        else
            {
            if ( STS_OK == sts ) sts = RFMP_SW_FAULT;
            local_fault_ck ( sts, &retval, __LINE__ );
            return retval;
            }
        
        if      ( RFMP_DBM   == min_flag ) min = min; // Do nothing
        else if ( RFMP_VOLTS == min_flag ) min = voltsToDbm ( min );
        else
            {
            if ( STS_OK == sts ) sts = RFMP_SW_FAULT;
            local_fault_ck ( sts, &retval, __LINE__ );
            return retval;
            }
        }
    

    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = global_ch_info1.port_list.ports[i];
        if ( NO_ENTRY == max_flag )
            {
            // Tell the tm fast mode to use l1 and l2 defaults
            sts = rfmp_tm->fast_mode(port, NO, NO, mode,0.0,0.0,0.0,0.0);
            }
        else 
            {
            // Tell the tm fast mode to use specified l1, but use l2 default
            sts = rfmp_tm->fast_mode(port, YES, NO, mode,max,0.0,min,0.0);
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_fast_tt()
 *
 *  Wrapper to process (set rfmp <port> source to fast range) syntax
 *       with two tone specified.
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_FAST_TT ]                                                 :
 :  AP_PTR->   [ <word>  ] --Gen flag
 :             [ <float> ] --max level l1
 :             [ <WORD>  ] --max level flag flag(dbm, volts, or NO_ENTRY)
 :             [ <float> ] --max level l2
 :             [ <float> ] --min level l1
 :             [ <word>  ] --min flags (dbm or volts)
 :             [ <float> ] --min level l2                                                :
 :                                                                            :
 :............................................................................:
 *  If we are here, it means that both max/min l1 and l2 were specified.
 */

EXPORT APK_RET_TYPE rfmp_set_src_fast_tt ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    RFMP_RANGE_MODE gen_flag;
    RFMP_VOLTS_DBM max_flag, min_flag;
    FLOAT max, min, max_l2, min_l2;
    WORD  reqd_baseline = 0;
    WORD  i, port;
    
    DBX_BEGIN("rfmp_set_src_fast_tt");

    gen_flag = (RFMP_RANGE_MODE) AP_WORD(); 
    max      = AP_FLOAT();
    max_flag = (RFMP_VOLTS_DBM) AP_WORD();
    max_l2   = AP_FLOAT(); 
    min      = AP_FLOAT();
    min_flag = (RFMP_VOLTS_DBM) AP_WORD();
    min_l2   = AP_FLOAT();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    if      ( RFMP_DBM   == max_flag ) max = max; // Do nothing
    else if ( RFMP_VOLTS == max_flag )
        {
        max    = voltsToDbm ( max    );
        max_l2 = voltsToDbm ( max_l2 );
        }
    else
        {
        if ( STS_OK == sts ) sts = RFMP_SW_FAULT;
        local_fault_ck ( sts, &retval, __LINE__ );
        return retval;
        }
        
    if      ( RFMP_DBM   == min_flag ) min = min; // Do nothing
    else if ( RFMP_VOLTS == min_flag )
        {
        min    = voltsToDbm ( min    );
        min_l2 = voltsToDbm ( min_l2 );
        }
    else
        {
        if ( STS_OK == sts ) sts = RFMP_SW_FAULT;
        local_fault_ck ( sts, &retval, __LINE__ );
        return retval;
        }

    // Tell tm fast mode to use specified l2 and l1
    for ( i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts )  break;
        
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->fast_mode(port, YES,YES,gen_flag,max,max_l2,min,min_l2);
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
     
    
    DEBUG_(printf("Gen Flag =%x max_flags=%x Max_level=%.7f Max_l2=%.7f",
                  gen_flag, max_flag, max, max_l2));
    DEBUG_(printf(" Min_flags=%x Min level=%.7f Min l2=%.7f\n",
                  min_flag, min, min_l2));
      
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_std ()
 *
 *  Wrapper to process set rfmp <word_set_list> source to standard range
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_STD  ]                                                 :
 :   No arguments                                                                         :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_src_std ()
    {
    LWORD sts = STS_OK;
    WORD retval     = CONT_AP;
    RFMP_VOLTS_DBM x =RFMP_VOLTS; /* To keep compiler happy*/ 
    WORD          reqd_baseline = 0;
    WORD          port, i;
    
    DBX_BEGIN("rfmp_set_src_std");

    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->standard_mode(port, NO, NO, x, 0, 0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_std_max()
 *
 *  Wrapper to process set rfmp <word_set_list> source to standard range
 *       with max parameter
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_STD_MAX ]                                                 :
 :  AP_PTR->   [ <float> ] --Max level                                                              :
 :             [ <word>  ] --Flags(dbm or volts)
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_src_std_max ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max;
    RFMP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    WORD  port, i;
    
    DBX_BEGIN("rfmp_set_src_std_max");

    max   = AP_FLOAT();
    flags = (RFMP_VOLTS_DBM) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        port = global_ch_info1.port_list.ports[i];
        
        if ( STS_OK == sts ) sts=rfmp_tm->standard_mode(port, YES, NO, 
                                                        flags, max, 0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        

    DEBUG_(printf("Flags=%x Max=%.7f\n",flags,max));
      
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_std_tt()
 *
 *  Wrapper to process set rfmp <word_set_list> source to standard range
 *       with max parameter and F2 parameter
 *
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_STD_TT ]                                                 :
 :   AP_PTR->  [ <float> ] --Max level
 :             [ <word>  ] --Flags(dbm or volts)
 :             [ <float> ] --l2 level                                                                  :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_src_std_tt ()
    {
    LWORD sts = STS_OK; 
    WORD retval = CONT_AP;
    FLOAT max, l2;
    RFMP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    WORD  port, i;
    
    
    DBX_BEGIN("rfmp_set_src_std_tt");
    max   = AP_FLOAT();
    flags = (RFMP_VOLTS_DBM) AP_WORD();
    l2    =AP_FLOAT(); 
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    for ( i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        port = global_ch_info1.port_list.ports[i];
        if ( STS_OK == sts ) sts = rfmp_tm->standard_mode(port, YES, YES,
                                                          flags, max, l2);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DEBUG_(printf("Flags=%x Max=%.7f L2=%.7f\n",flags,max,l2));
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_gen()
 *
 *  Wrapper to process "set rfmp <port> source to level <fexpr> freq.........
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_GEN]                                                 :
 :  AP_PTR->   [ <float>  ] --max level                                              :
 :             [ <word>   ] --max level flag (dbm or volts)
 :             [ <double> ] --freq
 :           
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_src_gen ()
    {
    WORD retval = CONT_AP;
    LWORD sts = STS_OK;
    FLOAT max;
    DOUBLE freq;
    RFMP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    WORD  port, cal_port;
    
    DBX_BEGIN("rfmp_set_src_gen");

    max   = AP_FLOAT();
    flags = (RFMP_VOLTS_DBM) AP_WORD();
    freq  = AP_DOUBLE(); 
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        port     = global_ch_info1.port_list.ports[i];
        cal_port = global_ch_info1.quad_ports.ports[i];
        
        if ( STS_OK == sts ) sts = rfmp_tm->src_lev_freq(port, cal_port, flags, NO,NO,
                                                         max, 0, freq,0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_src_gen_tt()
 *
 *  Wrapper to process "set rfmp <port> source to level <fexpr> freq...
 *         if two tone specified (f2)
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_SRC_GEN_TT]                                                 :
 :  AP_PTR->   [ <float>  ] --max level
 :             [ <word>   ] --max level flag (dbm or volts)                                                :
 :             [ <float>  ] --l2 level
 :             [ <double> ] --freq
 :             [ <WORD>   ] --f2 flag (freq or offset)
 :             [ <double> ] --f2_freq                                                :
 :                                :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_src_gen_tt ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    WORD f2_flag;
    FLOAT max, max_l2;
    DOUBLE freq, freq_f2;
    RFMP_VOLTS_DBM level_flag;
    WORD          reqd_baseline = 0;
    WORD  port, cal_port;
    
    DBX_BEGIN("rfmp_set_src_gen_tt");
    max        = AP_FLOAT();
    level_flag = (RFMP_VOLTS_DBM) AP_WORD();
    max_l2     = AP_FLOAT(); 
    freq       = AP_DOUBLE();
    f2_flag    = AP_WORD(); 
    freq_f2    = AP_DOUBLE();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port     = global_ch_info1.port_list.ports[i];
        cal_port = global_ch_info1.quad_ports.ports[i];

     
        sts = rfmp_tm->src_lev_freq(port, cal_port, level_flag,
                                    (f2_flag == RFMP_F2_IS_FREQ),
                                    (f2_flag==RFMP_F2_IS_OFFSET),
                                    max, max_l2, freq, freq_f2);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
   
    DEBUG_(printf("Level_flag=%x Max=%.7f max_l2=%.7f",
                  level_flag,max,max_l2));
    DEBUG_(printf(" freq=%.7f f2_flag%x f2_freq=%.7f\n",freq, f2_flag, freq_f2));

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_shift_src ()
    {
     
    WORD retval = ABORT_AP;//Not implemented

    DBX_BEGIN("rfmp_shift_src");

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_shift_src_tt ()
    {
    
    WORD retval = ABORT_AP;//Not implemented

    DBX_BEGIN("rfmp_shift_src_tt");

    DBX_END();
    return(retval);
    }

    
/*-h-   PRIVATE APK_RET_TYPE generic_meas_mode_set (RFMP_MEASURE_MODE  meas_mode)
 *
 *  Wrapper to process "set rfmp <port> measure to ......
 *
 ..............................................................................
 :                                                                            :
 :  AP_PTR->   [ <word>   ] --resbw                                                :
 :             [ <float>  ] --max level                                                              :
 :             [ <word>   ] --level flag (dbm or volts)                                                              :
 :             [ <double> ] --freq                                                              :
 :             [ <word>   ] --mode flag                                                              :
 :                                                                            :
 :............................................................................:
 *
 */
PRIVATE APK_RET_TYPE generic_meas_mode_set (RFMP_MEASURE_MODE  meas_mode)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max_level;
    DOUBLE freq;
    RFMP_RESBW_MODE resbw;
    RFMP_VOLTS_DBM level_flag;
    RFMP_ATTEN_PATH_MODE mode_flag;
    WORD          reqd_baseline = 0;

    DBX_BEGIN("generic_meas_mode_set");

    resbw      = (RFMP_RESBW_MODE) AP_WORD();
    max_level  = AP_FLOAT();
    level_flag = (RFMP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
    mode_flag  = (RFMP_ATTEN_PATH_MODE) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );
    
    WORD port, cal_port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port     = global_ch_info1.port_list.ports[i];
        cal_port = global_ch_info1.quad_ports.ports[i];
        
        sts = rfmp_tm->set_digitizer_meas(port, cal_port, resbw, level_flag,
                                          max_level, freq,mode_flag,
                                          MEAS_SCALAR, meas_mode );
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DEBUG_(printf("resbw=%x Max=%.7f level_flag=%x freq =%.7f mode_flag=%x\n",
                  resbw, max_level, level_flag, freq, mode_flag));

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_meas_scal()
 *
 *  Wrapper to process "set rfmp <port> measure to scalar......
 :    opcode->         [RFMP_SET_MEAS_SCAL ]                                                 :
 */
EXPORT APK_RET_TYPE rfmp_set_meas_scal ()
    {
    return ( generic_meas_mode_set ( MM_SCALAR  ) );
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_set_meas_freq()
 *
 *  Wrapper to process "set rfmp <port> measure to frequency......
 *
 ..............................................................................
 :                                                                            :
 :     opcode->             [RFMP_SET_MEAS_FREQ ]                                                 :
 *
 */

EXPORT APK_RET_TYPE rfmp_set_meas_freq ()
    {
    WORD retval = CONT_AP;
    DBX_BEGIN("rfmp_set_meas_freq");

    retval = generic_meas_mode_set ( MM_FREQUENCY );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_meas_phase_noise(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_SET_MEAS_PHASE_NOISE ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_set_meas_phase_noise(VOID)
    {
    WORD retval = CONT_AP;
    DBX_BEGIN("rfmp_set_meas_phase_noise");

    retval = generic_meas_mode_set ( MM_PHASE_NOISE );
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_meas_noise()
 *
 *  Wrapper to process "set rfmp <port> measure to noise.....
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_MEAS_NOISE ]                                          :
 :  AP_PTR->   [ <WORD>   ] --option (figure or factor)                       :
 :             [ <FLOAT>  ] --dut level         RFMP_VOLTS or  RFMP_DBM         :
 :             [ <WORD>   ] --dut level flag (dbm or volts)                   :
 :             [ <DOUBLE> ] --frequency                                       :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_set_meas_noise ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT dut_level;
    DOUBLE freq;
    RFMP_NOISE_CALCS option;
    RFMP_VOLTS_DBM level_flag;
    WORD  reqd_baseline = 0;
    
    DBX_BEGIN("rfmp_set_meas_noise");
    option     = (RFMP_NOISE_CALCS) AP_WORD();
    dut_level  = AP_FLOAT(); 
    level_flag = (RFMP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
     
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    WORD port, cal_port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port     = global_ch_info1.port_list.ports[i];
        cal_port = global_ch_info1.quad_ports.ports[i];

        sts = rfmp_tm->set_noise_meas(port, cal_port, option,
                                      level_flag, dut_level, freq);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
     
    DEBUG_(printf("option=%x Max=%.7f level_flag=%x freq =%.7f\n",
                  option, dut_level, level_flag, freq));

    DBX_END();
    return(retval);

    }

/*-h- EXPORT APK_RET_TYPE rfmp_set_clk_modulation(VOID) 
 * 
 :             [ RFMP_SET_CLK_MODULATION ]            
 :  AP_PTR->   [ <WORD>   ] -- clock gen #
 :             [ <WORD>   ] -- modulation type (iq/off)
 */
EXPORT APK_RET_TYPE rfmp_set_clk_modulation(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfmp_set_clk_modulation");

    RFMP_CLK_GEN_TYPE     clk_gen  = (RFMP_CLK_GEN_TYPE) AP_WORD();
    RFMP_MODULATION_TYPES mod_typ  = (RFMP_MODULATION_TYPES) AP_WORD();

    sts = rfmp_tm->set_clk_modulation( clk_gen, mod_typ );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_set_clk_lvl_freq(VOID); 
 * 
 :             [ RFMP_SET_CLK_LVL_FREQ ]            
 :  AP_PTR->   [ WORD    ] -- clock gen #
 *             [ FLOAT   ] -- level
 *             [ DOUBLE  ] -- frequency
 *             [ WORD    ] -- flags
 * 
 */
EXPORT APK_RET_TYPE rfmp_set_clk_lvl_freq(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfmp_set_clk_lvl_freq");

    RFMP_CLK_GEN_TYPE clk_gen    = (RFMP_CLK_GEN_TYPE) AP_WORD();
    FLOAT             level      = AP_FLOAT();
    DOUBLE            freq       = AP_DOUBLE();
    RFMP_VOLTS_DBM    level_flag = (RFMP_VOLTS_DBM) AP_WORD();

    sts = rfmp_tm->set_clk_lvl_freq( clk_gen, level, freq, level_flag );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfmp_set_clk_pa(VOID) 
 * 
 :             [ RFMP_SET_CLK_PA ]            
 :  AP_PTR->   [ <WORD>   ] -- clock gen #
 :             [ <WORD>   ] -- PA mode (on/standby)
 */
EXPORT APK_RET_TYPE rfmp_set_clk_pa(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfmp_set_clk_pa");

    RFMP_CLK_GEN_TYPE clk_gen = (RFMP_CLK_GEN_TYPE) AP_WORD();
    RFMP_PA_MODES     pa_mode = (RFMP_PA_MODES) AP_WORD();

    sts = rfmp_tm->set_clk_pa( clk_gen, pa_mode );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_set_meas_wbif()
 *
 *  Wrapper to process  "set rfmp <port> measure to wbif.
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_SET_MEAS_SCAL ]                                                 :
 :  AP_PTR->   [ <word>   ] --lo/if flag
 :             [ <double> ] --lo/if freq
 :             [ <float>  ] --max level                                                              :
 :             [ <word>   ] --level flag (dbm or volts)                                                              :
 :             [ <double> ] --freq                                                              :
 :             [ <word>   ] --mode flag                                                              :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_set_meas_wbif  ()
    {
    APK_RET_TYPE retval = rfmp_set_meas_wbif_all ( MM_WBIF );
    return retval;
    }

APK_RET_TYPE rfmp_set_meas_wbif_all(RFMP_MEASURE_MODE wbif_mode)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max_level;
    DOUBLE freq, lo_freq;
    WBIF_IF_SPEC lo_if_flag;
    RFMP_VOLTS_DBM level_flag;
    RFMP_ATTEN_PATH_MODE mode_flag;
    WORD          reqd_baseline = 0;
   
    
    
    DBX_BEGIN("rfmp_set_meas_wbif");
    lo_if_flag      = (WBIF_IF_SPEC) AP_WORD();
    lo_freq   = AP_DOUBLE();
    max_level = AP_FLOAT();
    level_flag = (RFMP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
    mode_flag  = (RFMP_ATTEN_PATH_MODE) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    WORD port, cal_port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port     = global_ch_info1.port_list.ports[i];
        cal_port = global_ch_info1.quad_ports.ports[i];

        rfmp_tm->set_wbif_meas(port, cal_port, lo_if_flag, lo_freq,
                               level_flag, max_level,
                               freq, mode_flag, wbif_mode);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
        
    
    DEBUG_(printf("lo/if_flag=%x lo_Freq=%.7f Max=%.7f level_flag=%x freq =%.7f mode_flag=%x\n",
                  lo_if_flag, lo_freq, max_level, level_flag, freq, mode_flag));


    DBX_END();
    return(retval);
    }
 
/*-h-   EXPORT APK_RET_TYPE rfmp_read_wbif_gain()
 *
 *  Wrapper to process "read rfmp 
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_READ_WBIF_GAIN ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_read_wbif_gain ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK;
    FLOAT path_gain = 0.0;
    WORD  reqd_baseline = 0;
    
    DBX_BEGIN("rfmp_read_wbif_gain");

    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    WORD    port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->get_wbif_path_gain ( port, &path_gain );
        }
    
    // Send back level regardless of the status to not hang.
    ANS_LEN(0);                // reset ans_loc
    ANS_FLOAT((path_gain));    // return the level
    *ans_loc += sizeof(FLOAT); // return the number of bytes
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_read_wbif_gain()
 ..............................................................................
 :                                                                            :
 :             [RFMP_GET_WBIF_OUTPUT_LEVEL ]                                                 :
 :  AP_PTR->   [LWORD ]  volts or dbm                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_get_wbif_output_level (VOID)
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK;
    FLOAT max_output = 0.0;
    FLOAT local_level;
    WORD  reqd_baseline = 0;
    RFMP_VOLTS_DBM units;
    
    DBX_BEGIN("rfmp_get_wbif_output_level");

    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    units = (RFMP_VOLTS_DBM)AP_LWORD();

    WORD    port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->get_wbif_output_level ( port, units, &local_level );
        if ( (0==i) || (local_level > max_output) ) max_output = local_level;
        }
    
    // Send back level regardless of the status to not hang.
    ANS_LEN(0);                      // reset ans_loc
    ANS_FLOAT((max_output));         // return the level
    *ans_loc += sizeof(FLOAT);       // return the number of bytes
    ++ans_req;                       // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :  AP_PTR->   [ [WORD]                       ] flags                       :
 :             [ <LWORD>                      ] option ( avg )              :
 :             [                              ]                             :
 :                                                                          :
 :............................................................................:
 *
 */
PRIVATE APK_RET_TYPE rfmp_meas_mode ( RFMP_MEASURE_MODE mode )
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFMP_MEASURE_FLAGS flags;
    RFMP_LEVEL_CALCS   calc = RFMP_NUM_LEVEL_CALCS;
    FLOAT  level[RFMP_MAX_PORTS] ;
    LWORD  num_meas = 1;
    WORD hd = get_current_head()-1;
    BOOL is_serial_meas;
    DBX_BEGIN("rfmp_meas_mode");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif
  
    flags = (RFMP_MEASURE_FLAGS)AP_WORD();
   
    if      (flags & FL_SCALAR_LEVEL    )  calc = RFMP_LEVEL;
    else if (flags & FL_SCALAR_DBMLEVEL )  calc = RFMP_DBMLEVEL;
    else if (flags & FL_SCALAR_WATTS    )  calc = RFMP_WATTLEVEL;
    else if (flags & FL_SCALAR_RMS      )  calc = RFMP_TOTAL_RMS;
    else if (flags & FL_SCALAR_RMS_DBM  )  calc = RFMP_TOTAL_RMS_DBM;
    else if (flags & FL_SCALAR_RMS_WATTS)  calc = RFMP_TOTAL_RMS_WATTS;
    else    sts = RFMP_SW_FAULT;
  

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD();
  
    // Gotta get the number of measurements or number of points
    if      ( flags & FL_AVERAGE      )   num_meas = AP_LWORD();
   
    sts = rfmp_tm->meas_scalar ( &global_ch_info1.port_list, mode, calc, level, num_meas, 1 );

    WORD x, tm_pidx, qpidx,qport,port;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = NULL;
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        {
        is_serial_meas = (RFMP_QUAD_SERIAL_LOCAL_VAR & local_var_num);
        local_var_num  &= ~RFMP_QUAD_SERIAL_LOCAL_VAR;
        local_var_num--;
        var_ptr = &m_local_measure[hd][local_var_num];
        if ( STS_OK == sts ) 
            {
            if ( is_serial_meas ) // serial measure
                {
                qport = global_ch_info1.quad_ports.ports[0]; /* only 1 port at a time for serial meas */
                port  = global_ch_info1.port_list.ports[0];  /* only 1 port at a time for serial meas */
                sts = append_data_and_td_to_glbl_buf (qport,port,0,NULL);
                }
            
            var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE;    
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                var_ptr->data[qpidx].float_local = level[tm_pidx];
                }
            }
        }
    else /*not local, requires answer */
        {
         if ( STS_OK != sts ) 
             {
             ANS_LEN(0);       // reset ans_loc
             ++ans_req;        // signal the tc we are ready with reply
             }
         else
             {
             // Send back level 
             ANS_LEN(0);
             if (TM_WORD != global_ch_info1.data_type)
                 {
                 // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                 ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                 *ans_loc += sizeof(LCOUNT);  
                 ANS_LCOUNT ( 1 );                                 // dimensions
                 *ans_loc += sizeof(LCOUNT);  
                 ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                 *ans_loc += sizeof(LCOUNT);  
                 }

             for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                 {
                 tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                 ANS_FLOAT((level[tm_pidx]));        // return the level
                 *ans_loc += sizeof(FLOAT);
                 }
             ++ans_req;        // signal the tc we are ready with reply
             }
        }

    local_fault_ck ( sts, &retval, __LINE__ );      
    DBX_END();
    return(retval);
    }
    

/*-h- EXPORT APK_RET_TYPE rfmp_meas_scalar() 
 *
 * opcode -> RFMP_MEAS_SCALAR
 *
 */
EXPORT APK_RET_TYPE rfmp_meas_scalar()
    {
    APK_RET_TYPE retval = CONT_AP;
    retval = rfmp_meas_mode ( MM_SCALAR );
    return retval;
    }

/*-h- EXPORT APK_RET_TYPE rfmp_meas_noise_scalar() 
 * 
 * opcode -> RFMP_MEAS_NOISE_SCAL
 * 
 */
EXPORT APK_RET_TYPE rfmp_meas_noise_scalar()
    {
    WORD retval = CONT_AP;
    retval = rfmp_meas_mode ( MM_NOISE );
    return retval;
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_meas_phase_noise_scalar(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_MEAS_PHASE_NOISE_SCAL ]                                        :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_meas_phase_noise_scalar(VOID)
    {
    WORD retval = CONT_AP;
    retval = rfmp_meas_mode ( MM_PHASE_NOISE );
    return retval;
    }


/*
 ..............................................................................
 :                                                                            :
 :             [ RFMP_GET_SCALAR_PHASE  ]                                      :
 :  AP_PTR->   [ [WORD]                ] flags                                :
 :             [                  ]                                           :
 :                                                                            :
 :............................................................................:
 */
 EXPORT APK_RET_TYPE rfmp_get_scalar_phase()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    BOOL  units_degrees = TRUE;
    FLOAT phase[RFMP_MAX_PORTS];     
    RFMP_MEASURE_FLAGS flags;
    WORD hd = get_current_head()-1;
    
    DBX_BEGIN("rfmp_get_scalar_phase");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    flags = (RFMP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE_1 )  local_var_num_1 = AP_LWORD()-1; /*Pop second var*/
         
    if      (flags & FL_RADIANS  )     units_degrees = FALSE;
    else if (flags & FL_DEGREES  )     units_degrees = TRUE;
    else    sts = RFMP_SW_FAULT;

    
    WORD port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->get_scalar_phase ( port, &phase[port-1], units_degrees );
        }
  
    WORD x, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num_1];
    if  (flags & FL_LOCAL_MEASURE_1)/*if local, store results into local variables */ 
        { 
        if ( STS_OK == sts ) 
            {
            var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE ;
             for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                var_ptr->data[qpidx].float_local = phase[tm_pidx];
                }
            }
        }
    else /*not local, requires answer */
        {
        ANS_LEN(0);                // reset ans_loc
        if ( STS_OK == sts )
            {        
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( 1 );                                 // dimensions
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);  
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                ANS_FLOAT((phase[tm_pidx]));        // return the level
                *ans_loc += sizeof(FLOAT);
                }
            }          
        ++ans_req;        // signal the tc we are ready with reply
        }/* end skip */

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE ()
 *
 ............................................................
 :                                                                  :
 :  AP_PTR->   [ [WORD]                            ] flags          :
 :             [ <LWORD>                           ] option ( avg ) :
 :             [                                   ]                :
 :                                                                  :
 *   Returns the spectrum of some measurement.
 */
PRIVATE APK_RET_TYPE rfmp_meas_scal_spec_mode (RFMP_MEASURE_MODE mode)
    {
    WORD retval = CONT_AP;
    LWORD sts              =STS_OK; 
    RFMP_MEASURE_FLAGS flags;
    RFMP_LEVEL_CALCS   calc = RFMP_NUM_LEVEL_CALCS;
    LWORD  data_pts;
    LWORD  num_meas = 1;
    FLOAT *lcl_buf[RFMP_MAX_PORTS];
    WORD  qport;

    DBX_BEGIN("rfmp_meas_scal_spec_mode");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    // Overlay lcl_buf ptrs over glbl_bigass_buf
    if ( RFMP_MAX_IO_FLOATS < (RFMP_MAX_PORTS * RFMP_MAX_SAMPLES) )
        {
        printf ( "\nInternal variable not big enough: ");
        local_fault_ck ( RFMP_SW_FAULT, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }
    for (LWORD idx = 0; idx < RFMP_MAX_PORTS; idx++)
        {
        lcl_buf[idx] = &glbl_bigass_buf[idx * RFMP_MAX_SAMPLES];
        }
    
    flags = (RFMP_MEASURE_FLAGS)AP_WORD();
    if      (flags & FL_SPECTRUM       )  calc = RFMP_SPECTRUM;
    else if (flags & FL_MAG_SPEC       )  calc = RFMP_MAG_SPECTRUM;
    else if (flags & FL_DBM_MAG_SPEC   )  calc = RFMP_DBM_MAG_SPECTRUM;
    else if (flags & FL_WATTS_MAG_SPEC )  calc = RFMP_WATTS_MAG_SPECTRUM;
    else   sts = RFMP_SW_FAULT;


    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD();
   
    // Gotta get the number of measurements or number of points
    if   ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
   
    sts = rfmp_tm->meas_spectrum ( &global_ch_info1.port_list, mode,
                                   calc, lcl_buf, &data_pts, num_meas, 1 );
    
    WORD x, tm_pidx,port;
    WORD hd = get_current_head()-1;
    if  (flags & FL_LOCAL_MEASURE) 
        {
        /* If local, throw a fault here, except for the special case where
        *  the passed local var is RFMP_INTERNAL_LOCAL_VAR.  In this case, we
        *  are just using the local var mechanism a bit to save some data
        *  internally for serial measure.  This is done in tc_drivers/rfmp... .
        */
        local_var_num  &= ~RFMP_QUAD_SERIAL_LOCAL_VAR;
        local_var_num--;
        if ( (local_var_num+1) != RFMP_INTERNAL_LOCAL_VAR )
            {
            if ( STS_OK == sts )  sts = RFMP_CANT_USE_LOCAL_VAR_HERE;
            }
        else
            {
            RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];
            var_ptr->local_data_type = RFMP_LOCAL_ARR_INDETERM;
            qport = global_ch_info1.quad_ports.ports[0]; /* only 1 port at a time for serial meas */
            port  = global_ch_info1.port_list.ports[0];  /* only 1 port at a time for serial meas */
            
            sts = append_data_and_td_to_glbl_buf (qport,port,data_pts,lcl_buf[port-1]);
            }
        }
    else /*not local, requires answer */
        {
        ANS_LEN(0);                // reset ans_loc
        if ( STS_OK == sts )
            {        
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( 2 );                          // dimensions
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( data_pts );  // dim 2
                *ans_loc += sizeof(LCOUNT);  
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    ANS_FLOAT( lcl_buf[tm_pidx][i] );        // return the data
                    *ans_loc += sizeof(FLOAT);
                    }
                }
            }
        ++ans_req;            // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_meas_scal_spec () 
 * 
 :      opcode ->         [ RFMP_MEAS_SCALAR_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfmp_meas_scal_spec ()
    {
    APK_RET_TYPE retval = CONT_AP;
    retval = rfmp_meas_scal_spec_mode ( MM_SCALAR );
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_meas_noise_spec () 
 * 
 :       opcode ->      [ RFMP_MEAS_NOISE_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfmp_meas_noise_spec ()
    {
    WORD retval = CONT_AP;
    retval = rfmp_meas_scal_spec_mode ( MM_NOISE );
    return(retval);
    }

/*  EXPORT APK_RET_TYPE rfmp_meas_phase_noise_spec(VOID)
 :       opcode ->      [ RFMP_MEAS_NOISE_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfmp_meas_phase_noise_spec(VOID)
    {
    WORD retval = CONT_AP;
    retval = rfmp_meas_scal_spec_mode ( MM_PHASE_NOISE );
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_GET_TIME_DOM ]                                                 :
 :  AP_PTR->   [<WORD> ] flags
 :             [<LWORD>] optional #data points                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_get_time_domain ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFMP_MEASURE_FLAGS flags;
    LWORD  num_pts = 0;
    RFMP_VOLTS_DBM units = (RFMP_VOLTS_DBM)NO_ENTRY;
    WORD hd = get_current_head();
    
    DBX_BEGIN("rfmp_get_time_domain");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif
    
    num_pts = AP_LWORD();
    if ( RFMP_MAX_IO_FLOATS < num_pts ) sts = RFMP_TOO_MANY_DATA_PTS_REQUESTED;
    else if(global_ch_info1.port_list.length == 0) sts=RFMP_INVALID_PORT_DATA;
    else      //    if ( STS_OK == sts )
        {
        flags = (RFMP_MEASURE_FLAGS)AP_WORD();
    
        // if requested, send back the time_domain data as volts or dbm
        if      ( flags & FL_TD_LEVEL    ) units = RFMP_VOLTS;
        else if ( flags & FL_TD_DBMLEVEL ) units = RFMP_DBM;
        else if ( flags & FL_TD_WATTLEVEL) units = RFMP_WATTS;
        else    sts = RFMP_SW_FAULT;
        }

    
    WORD x, tm_pidx, qpidx, dig, port;
    LWORD j;
    FLOAT local_data_pt;
    ANS_LEN(0);                // reset ans_loc
    if ( STS_OK == sts )
        {
        if (TM_WORD != global_ch_info1.data_type)
            {
            // Formatted for tc/tm_data.c:rd_tm_Nd_array()
            ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
            *ans_loc += sizeof(LCOUNT);  
            ANS_LCOUNT ( 2 );                          // dimensions
            *ans_loc += sizeof(LCOUNT);  
            ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
            *ans_loc += sizeof(LCOUNT);  
            ANS_LCOUNT ( num_pts );  // dim 2
            *ans_loc += sizeof(LCOUNT);  
            }
        for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
            {
            qpidx = global_ch_info1.quad_ports.ports[x] - 1;
            port = global_ch_info1.plist_per_qp.ports[x];
            tm_pidx = port-1;
            dig = rfmp_dig_map( hd, port );

            if ( STS_OK == sts )
                {
                if ( TRUE == RFMP_IS_SERIAL_MSR((&global_ch_info1)) )
                    {
                    if ( (RFMP_MAX_SERIAL_INTERNAL_VARS <= x) ||
                         ((glbl_serial_tbl.tbl[x].qport - 1) != qpidx) )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
                        break;
                        }
                    for (j = 0; j < num_pts; j++)
                        {
                        if (j >= glbl_serial_tbl.tbl[0].td_pts) glbl_bigass_buf[j] = 0;
                        else
                            {
                            local_data_pt = glbl_serial_tbl.tbl[x].td_volts[j];
                            
                            // If they want dbm or watts, do the conversion.  Else, just copy the data out.
                            if      ( RFMP_DBM   == units ) glbl_bigass_buf[j] = voltsToDbm   ( local_data_pt );
                            else if ( RFMP_WATTS == units ) glbl_bigass_buf[j] = voltsToWatts ( local_data_pt );
                            else                            glbl_bigass_buf[j] = local_data_pt;
                            }
                        }
                    }
                else  // Normal case
                    {
                    sts = rfmp_tm->get_last_time_domain_data (units,
                                                              glbl_bigass_buf,
                                                              num_pts, dig );
                    }
                }

            for ( LWORD i = 0; i < num_pts; i++ )
                {
                // debug only ANS_FLOAT ( (FLOAT)port + ((FLOAT)i / 10000.0) );
                ANS_FLOAT((glbl_bigass_buf[i]));
                *ans_loc += sizeof(FLOAT);
                }
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_MEAS_RAW ]                                                 :
 :  AP_PTR->   [<WORD> ] flags
 :             [<LWORD>] optional #data points                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_meas_raw ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFMP_MEASURE_FLAGS flags;
    LWORD points=0;
    WORD i;
    LWORD sample_num;
    LWORD *data = (LWORD *)glbl_bigass_buf;
    
    DBX_BEGIN("rfmp_meas_raw");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    flags = (RFMP_MEASURE_FLAGS)AP_WORD();
    if(flags & FL_RAW_POINTS)          points = AP_LWORD();

    // Only 1 port is allowed as input
    WORD    port = global_ch_info1.port_list.ports[0];
    sts  = rfmp_tm->ltx_only_get_measure_raw_data( port, &sample_num, data);

    if ( STS_OK == sts )
        {
        ANS_LEN(0);
        for(i=0; i < sample_num; i++)
            {
            ANS_LWORD( data[i] );
            *ans_loc += sizeof(LWORD);
            }
        ++ans_req;
        }
    else
        {
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        }
    
    if (flags & FL_RAW_POINTS)
        {
        ANS_LWORD((LWORD) sample_num );
        *ans_loc += sizeof(LWORD);
        ++ans_req;
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_READ_LOCAL_VAR]                                                 :
 :  AP_PTR->   [<WORD>] RFMP_AP_LOCAL_DATA_TYPES -- NO_ENTRY for automatch
 :             [<LWORD>] local variable #                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_read_local_var ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFMP_AP_LOCAL_DATA_TYPES local_type;
    WORD data_sz;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfmp_read_local_var");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    local_type = (RFMP_AP_LOCAL_DATA_TYPES)AP_WORD();
    local_var_num = AP_LWORD()-1;
    if (local_var_num >= RFMP_MAX_LOCAL_MEASURE_VARS)         
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_INVALID_LCL_MEAS_VAR );
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }  
    
    WORD x, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];

    /* NO_ENTRY causes an automatic match */
    if (local_type == NO_ENTRY) local_type = var_ptr->local_data_type;
    
    if (local_type != var_ptr->local_data_type)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LOCAL_DATA_MISMATCH );
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }

    if      ( local_type == RFMP_LOCAL_FLOAT_TYPE   )  { data_sz = sizeof(FLOAT ); }
    else if ( local_type == RFMP_LOCAL_DOUBLE_TYPE  )  { data_sz = sizeof(DOUBLE); }
    else if ( local_type == RFMP_LOCAL_ARRAY_2      )  { data_sz = sizeof(FLOAT ); }
    else if ( local_type == RFMP_LOCAL_ARRAY_2x2x2  )  { data_sz = sizeof(FLOAT ); }
    else if ( local_type == RFMP_LOCAL_ARR_INDETERM )  { data_sz = sizeof(FLOAT ); }
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }

    ANS_LEN(0);                // reset ans_loc
    if (TM_WORD != global_ch_info1.data_type)
        {
        // Formatted for tc/tm_data.c:rd_tm_Nd_array()
        ANS_LCOUNT ( data_sz );
        *ans_loc += sizeof(LCOUNT);
        
        // dimensions
        if      (RFMP_LOCAL_ARRAY_2x2x2  == local_type) ANS_LCOUNT ( 4 );
        else if (RFMP_LOCAL_ARRAY_2      == local_type) ANS_LCOUNT ( 2 );
        else if (RFMP_LOCAL_ARR_INDETERM == local_type) ANS_LCOUNT ( 2 );
        else                                            ANS_LCOUNT ( 1 );
        *ans_loc += sizeof(LCOUNT);
        
        ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
        *ans_loc += sizeof(LCOUNT);
        if (RFMP_LOCAL_ARRAY_2x2x2 == local_type)
            {
            ANS_LCOUNT ( 2 );                          // 2nd dim
            *ans_loc += sizeof(LCOUNT);
            ANS_LCOUNT ( 2 );                          // 3rd dim
            *ans_loc += sizeof(LCOUNT);
            ANS_LCOUNT ( 2 );                          // 4th dim
            *ans_loc += sizeof(LCOUNT);
            }
        else if (RFMP_LOCAL_ARRAY_2 == local_type) 
            {
            ANS_LCOUNT ( 2 );                          // 2nd dim
            *ans_loc += sizeof(LCOUNT);
            }
        else if (RFMP_LOCAL_ARR_INDETERM == local_type) 
            {
            // This is the same for all the entries
            ANS_LCOUNT ( glbl_serial_tbl.tbl[0].data_pts );  // 2nd dim
            *ans_loc += sizeof(LCOUNT);
            }
        else /* do nothing */;
        }
    for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
        {
        qpidx = global_ch_info1.quad_ports.ports[x] - 1;
        if      ( local_type == RFMP_LOCAL_FLOAT_TYPE  )
            {
            ANS_FLOAT (( var_ptr->data[qpidx].float_local));
            *ans_loc += sizeof(FLOAT);
            }
        else if ( local_type == RFMP_LOCAL_DOUBLE_TYPE )
            {
            ANS_DOUBLE (( var_ptr->data[qpidx].double_local));
            *ans_loc += sizeof(DOUBLE);
            }
        else if ( local_type == RFMP_LOCAL_ARRAY_2     )
            {
            for ( LWORD i = 0; i < 2; i++ )
                {
                ANS_FLOAT(var_ptr->data[qpidx].array_2_local[i] ); // return the data
                *ans_loc += sizeof(FLOAT);
                }
            }
        else if ( local_type == RFMP_LOCAL_ARR_INDETERM )
            {
            /* If there are too many chans, or they do not match up, err */
            if ( (RFMP_MAX_SERIAL_INTERNAL_VARS <= x) ||
                 ((glbl_serial_tbl.tbl[x].qport - 1) != qpidx) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
                break;
                }
            for ( LWORD i = 0; i < glbl_serial_tbl.tbl[0].data_pts; i++ )
                {
                ANS_FLOAT(glbl_serial_tbl.tbl[x].data_buf[i] ); // return the data
                *ans_loc += sizeof(FLOAT);
                }
            }
        else if ( local_type == RFMP_LOCAL_ARRAY_2x2x2 )
            {
            for ( LWORD i = 0; i < 2; i++ )
                {
                for ( LWORD j = 0; j < 2; j++ )
                    {
                    for ( LWORD k = 0; k < 2; k++ )
                        {
                        ANS_FLOAT( var_ptr->data[qpidx].array_2_2_2_local[i][j][k] );  // return the data
                        *ans_loc += sizeof(FLOAT);
                        }
                    }
                }
            }
        }
    ++ans_req;        // signal the tc we are ready with reply
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_meas_scal_spec_td ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfmp_meas_scal_spec_td");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_meas_scal_noise ()
    {
    LWORD sts    = STS_OK;
    RFMP_MEASURE_FLAGS flags;
    RFMP_NOISE_CALCS   calc = RFMP_NOISE_FIGURE;
    LWORD  num_meas = 1;
    FLOAT  level[RFMP_MAX_PORTS];
    WORD  retval = CONT_AP;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfmp_meas_scal_noise");
    
#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfmp_tm->get_status(&global_status_buf);
#endif
  
    flags    = (RFMP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE) local_var_num = AP_LWORD()-1;
     
    if ( STS_OK == sts )
        {
        if      (flags & FL_NOISE_FIGURE )  calc = RFMP_NOISE_FIGURE;
        else if (flags & FL_NOISE_FACTOR )  calc = RFMP_NOISE_FACTOR;
        else    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        }

    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
  
    sts = rfmp_tm->meas_noise ( &global_ch_info1.port_list, calc, level, num_meas, 1 );
  
    WORD x, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE ;
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                var_ptr->data[qpidx].float_local = level[tm_pidx];
                }
            }
        }
    else /*not local, requires answer */
        {
        ANS_LEN(0);                // reset ans_loc
        if ( STS_OK == sts )
            {
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( 1 );                          // dimensions
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);  
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                ANS_FLOAT(level[tm_pidx]);        // return the level
                *ans_loc += sizeof(FLOAT);
                }
            }
        ++ans_req;        // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_meas_scal_noise_td ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfmp_meas_scal_noise_td");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             
 :  AP_PTR->   [<WORD> ] flags
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_meas_scal_freq ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFMP_MEASURE_FLAGS flags;
    LWORD  num_meas = 1;
    DOUBLE freq[RFMP_MAX_PORTS];
    WORD hd = get_current_head()-1;
    
    DBX_BEGIN("rfmp_meas_scal_freq");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    flags    = (RFMP_MEASURE_FLAGS)AP_WORD();
    /* If local measurent,get local variable # to store into */
    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
    
    if ( flags & FL_LOCAL_MEASURE_1 ) 
        {         
        local_var_num_1 = AP_LWORD()-1;
        gbl_second_measure =  TRUE;
        }
         
    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();

    if(global_ch_info1.port_list.length == 0) 
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_INVALID_PORT_DATA );
        }
   
    sts = rfmp_tm->meas_freq ( &global_ch_info1.port_list, freq, num_meas, 1 ); 
 
    WORD x, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            var_ptr->local_data_type = RFMP_LOCAL_DOUBLE_TYPE ;
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                var_ptr->data[qpidx].double_local = freq[tm_pidx];
                }
            }
        }
    else /*not local, requires answer */
        {
        ANS_LEN(0);                // reset ans_loc
     
        if ( STS_OK == sts )
            {        
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(DOUBLE) );                     // Element size
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( 1 );                          // dimensions
                *ans_loc += sizeof(LCOUNT);  
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);  
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                ANS_DOUBLE((freq[tm_pidx]));         // return the freq
                *ans_loc += sizeof(DOUBLE);  
                }
            }
        ++ans_req;        // signal the tc we are ready with reply
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFMP_MEAS_FREQ_LEVEL ]   opcode                                              :
 :  AP_PTR->   [ LWORD               ]   units         
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_meas_scal_freq_level ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFMP_VOLTS_DBM units;
    FLOAT level[RFMP_MAX_PORTS];
    WORD hd = get_current_head()-1; 

    DBX_BEGIN("rfmp_meas_scal_freq_level");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    units = (RFMP_VOLTS_DBM)AP_LWORD();
    WORD port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->get_scalar_level(port, &level[port-1], units);
        }
    
    WORD x, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num_1];
    if (gbl_second_measure == TRUE) /* Store local measure var #1, Don't answer*/
        {
        var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE ;
        for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
            {
            qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
            tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
            var_ptr->data[qpidx].float_local = level[tm_pidx];
            }
        gbl_second_measure = FALSE; /* Reset 2'nd measure flag */
        }
    else 
        {
        ANS_LEN(0);                // reset ans_loc
        if ( STS_OK == sts )
            {        
            if (TM_WORD != global_ch_info1.data_type)
                {
                // Formatted for tc/tm_data.c:rd_tm_Nd_array()
                ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( 1 );                                 // dimensions
                *ans_loc += sizeof(LCOUNT);
                ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
                *ans_loc += sizeof(LCOUNT);
                }
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                ANS_FLOAT((level[tm_pidx]));         // return the level
                *ans_loc += sizeof(FLOAT);
                }
            }
        ++ans_req;                  // signal the tc we are ready with reply
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_disconnect_pm ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfmp_disconnect_pm");
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_add_cal_comment ()
 ..............................................................................
 :                                                                            :
 :             [ ]                                                            :
 :  VD_PTR->   [ LWORD[ RFMP_CAL_HDR_COMMENT_BUF_SZ ] ]                        :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_add_cal_comment ()
    {
    LWORD sts    = STS_OK; 
    WORD  retval = CONT_AP;
    LWORD *comment = NULL;

    DBX_BEGIN("rfmp_add_cal_comment");

    comment = new ( LWORD[RFMP_CAL_HDR_COMMENT_BUF_SZ] );
    if ( NULL == comment )
        {
        sts = RFMP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }
    
    AP_LWORD();  /* Pop the null off the NON-VD stack */
    for ( LWORD i = 0; i < RFMP_CAL_HDR_COMMENT_BUF_SZ; i++ )
        {
        comment[i] = VD_LWORD();
        }
    sts = rfmp_tm->put_cal_comment (comment);

    if ( NULL != comment ) delete[] comment;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);                     
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_get_cal_comment ()
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_get_cal_comment ()
    {
    LWORD sts    = STS_OK; 
    WORD  retval = CONT_AP;
    LWORD *comment = NULL;
    
    DBX_BEGIN("rfmp_get_cal_comment");

    comment = new ( LWORD[RFMP_CAL_HDR_COMMENT_BUF_SZ] );
    if ( NULL == comment )
        {
        sts = RFMP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }

    sts = rfmp_tm->get_cal_comment (comment);

    // You get answers whether you want them or not.
    ANS_LEN( (sizeof(LWORD) * RFMP_CAL_HDR_COMMENT_BUF_SZ) );
    for ( LWORD i = 0; i < RFMP_CAL_HDR_COMMENT_BUF_SZ; i++ )
        {
        ANS_LWORD(comment[i]);
        }
    ++ans_req;
    
    if ( NULL != comment ) delete[] comment;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfmp_read_calpath () 
 * 
 *    AP_PTR ->[ WORD  ]      -- RFMP_CAL_PATH_TYPE
 *
 *    Returns calpath
 */
EXPORT APK_RET_TYPE rfmp_read_calpath ()
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD              calpath = (WORD)NO_ENTRY;
    WORD              port;
    RFMP_CAL_PATH_TYPE calpath_type;

    DBX_BEGIN("rfmp_read_calpath");
    port         = global_ch_info1.port_list.ports[0];
    calpath_type = (RFMP_CAL_PATH_TYPE)AP_WORD();

    // If the port list is ok, then make the call
    if ( STS_OK == sts )
        {
        if((global_ch_info1.port_list.length == 0) || (global_ch_info1.port_list.length >1))
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_INVALID_PORT_DATA);
            }
        else     sts = rfmp_tm->get_calpath ( port, calpath_type, &calpath );
        }
             
    local_fault_ck ( sts, &retval, __LINE__ );
    ANS_LEN(sizeof(WORD));
    ANS_WORD( calpath );
    ++ans_req;
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_read_cal_factor()
 *
 *    OPCODE   [ RFMP_READ_CAL ]
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ DOUBLE ]  frequency
 *             if ( RFMP_IS_SCALAR_PATH(caltab) )
 *                 [ WORD   ]  src/meas path
 *                 return ( float )
 *             else // VECTOR PATH
 *                 [ WORD  ] measure rfpath 
 *                 [ LWORD ] onetone or twotone src path
 *                 [ WORD  ] source path
 *                 [ WORD  ] error term
 *                 return ( float[2] )
 *
 *   Returns calfactor.
 */
EXPORT APK_RET_TYPE rfmp_read_cal_factor ()
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    RFMP_CALFACTOR_SOURCE calsrc;
    FLOAT                calfactor[NUM_RFMP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    RFMP_CALFACTOR_TAB    caltab;     /* All Calfactors */
    DOUBLE               freq;       /* All Calfactors */
    WORD                 path;       /* Scalar Only */
    WORD                 port;       /* Scalar & 1-port vector */
    WORD                 srcpath;    /* Vector Only */
    WORD                 measpath;   /* Vector Only */
    RFMP_TONE_TYPE        tone_type;  /* Vector Only */
    WORD                 err_term;   /* Vector Only */
    WORD                 srcport;    /* 2-Port Vector Only */
    WORD                 measport;   /* 2-Port Vector Only */
    
    DBX_BEGIN("rfmp_read_cal_factor");

    calsrc = (RFMP_CALFACTOR_SOURCE)AP_WORD();
    caltab = (RFMP_CALFACTOR_TAB)AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((global_ch_info1.port_list.length == 0) || (global_ch_info1.port_list.length >1)) sts = RFMP_INVALID_PORT_DATA ;
    else if ( RFMP_IS_SCALAR_PATH(caltab) )
        {
        /* Use quad port reference for scalar ports */
        port = global_ch_info1.quad_ports.ports[0];
        path      = AP_WORD();

        sts = rfmp_tm->get_calfactor ( caltab, port, path, 
                                      freq, calsrc, &calfactor[RFMP_REAL_NUM] );
        }
    else if ( RFMP_IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        measpath      = AP_WORD();
        tone_type     = (RFMP_TONE_TYPE)AP_LWORD();
        srcpath       = AP_WORD();
        err_term      = AP_WORD();

        if ( RFMP_IS_TWOPORT_PATH(caltab) )
            {
            measport  = global_ch_info1.port_list.ports[0];
            srcport = global_ch_info2.port_list.ports[0];
            sts = rfmp_tm->get_twoport_calfactor ( caltab, measport, srcport, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calsrc, calfactor );
            }
        else /* Oneport */
            {
            port  = global_ch_info1.port_list.ports[0];
            sts = rfmp_tm->get_oneport_calfactor ( caltab, port, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calsrc, calfactor );
            }
       }
    else  sts = RFMP_BAD_CALFACTOR_TYPE;

    /* Separated this out so that an answer will be returned even if an error occurs */
    if ( RFMP_IS_SCALAR_PATH(caltab) )
        {
        ANS_LEN(sizeof(FLOAT));
        ANS_FLOAT(calfactor[RFMP_REAL_NUM]);
        }
    else 
        {
        ANS_LEN( (2 * sizeof(FLOAT)) );
        ANS_FLOAT(calfactor[RFMP_REAL_NUM]);
        ANS_FLOAT(calfactor[RFMP_IMAG_NUM]);
        }
    ++ans_req;
 
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_load_cals()
 *
 *  AP_PTR ->[ WORD ] cal table to load
 */
EXPORT APK_RET_TYPE rfmp_load_cals ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfmp_load_cals");
    sts = rfmp_tm->load_calfactors((RFMP_CALFACTOR_TAB)AP_WORD());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_write_cals()
 *
 *  AP_PTR ->[ WORD ] cal table to write
 */
EXPORT APK_RET_TYPE rfmp_write_cals ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfmp_write_cals");

    sts = rfmp_tm->write_calfactors((RFMP_CALFACTOR_TAB)AP_WORD());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_set_reg()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only register
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_SET_REG]
 :  AP_PTR     [ <WORD> ] --reg_flag: Which registers
 :             [ <WORD> ] --mask_flag (does FP contain mask or not)
 :             [ <LWORD> ] --register number
 :             [ <LWORD> ] --Data
 :  (optional) [ <LWORD> ] --Mask
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_set_reg ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    WORD  mask_flag;
    LWORD reg, data, mask =0xffffffff ;
    RFMP_SET_REGISTER_TYPE reg_flag;
    

    DBX_BEGIN("rfmp_ltx_set_reg");
    reg_flag  = (RFMP_SET_REGISTER_TYPE)AP_WORD();
    mask_flag = AP_WORD();
    reg       = AP_LWORD();
    data      = AP_LWORD();
    if(mask_flag==RFMP_MASK_YES)
        mask = AP_LWORD();

    sts=rfmp_tm->ltx_only_reg_write(reg_flag, reg, data, mask);
    
    DEBUG_(printf("reg_flag=%x mask_flag=%x reg=%lx data=%lx mask=%lx\n",
                  reg_flag, mask_flag, reg, data,mask));

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_set_gen()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only generator
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_SET_GEN]                                                 :
 :  AP_PTR     [ <WORD>   ] --contains generator number
 :             [ <FLOAT>  ] --level
 :             [ <WORD>   ] --Flag for level (volts or dbm)
 :             [ <DOUBLE> ] --Freq
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_set_gen ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    FLOAT level;
    DOUBLE freq;
    RFMP_GEN_TYPE gen_no;
    RFMP_VOLTS_DBM lev_flg;
    DBX_BEGIN("rfmp_ltx_set_gen");

    gen_no  = (RFMP_GEN_TYPE) AP_WORD();
    level   = AP_FLOAT();
    lev_flg = (RFMP_VOLTS_DBM) AP_WORD();
    freq    = AP_DOUBLE();

    sts = rfmp_tm->ltx_only_gen_set(gen_no,lev_flg, level, freq); 
    DEBUG_(printf("gen#=%x level=%.7f lev_flg=%x freq=%.7f\n",
                  gen_no, level, lev_flg, freq));

    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_set_path()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only path
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_SET_PATH]                                                 :
 *  AP_PTR     [<WORD>] Type "0=RF, 1=AUX, 2,3,4=measure"
 *             [<WORD>]  Flag: components or path; 0=components 1=path
 *
 *If components option and rf or aux
 *             [<WORD>] pre path 
 *             [<WORD>] post path 
 *
 *If components option and measure
 *             [<WORD>] port measure path
 *             [<WORD>] measure module path
 *             [<WORD>] IF/WBIF path gains
 *                       0x0040 = IF #1 lo & #2 lo
 *                       0x0041 = IF #1 hi & #2 lo
 *                       0x0042 = IF #1 lo & #2 hi
 *                       0x0043 = IF #1 hi & #2 hi
 *                       0x0080 = WBIF lo
 *                       0x0081 = WBIF hi
 *             [<WORD>] Gain inside Control board (only present if IF)
 *                      1=x1, 2=x2, 4=x4, 8=x8
 *If not component option
 *             [<WORD>] Path number
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_set_path ()
    {
    APK_RET_TYPE ret = CONT_AP;
    LWORD sts = STS_OK;
    WORD x;
    RFMP_SRC_GAIN_COMPONENT pre_path, post_path;
    WORD type, flag;
    WORD full_path_number;
    RFMP_MEAS_GAIN_COMPONENT port_path, meas_path, pga_gain, A2_gain, A3_gain;
    RFMP_MEAS_GAIN_COMPONENT A9_gain;
    WORD if_path; 

    DBX_BEGIN("rfmp_ltx_set_path");

    
    
    type     = AP_WORD(); /*rf, aux, wbif, or measure*/   
    if ( (type == RFMP_LTX_WBIF_OUTPUT_PORT_PATH) ||
         (type == RFMP_LTX_WBIF_DIGITIZER_PATH  ) )
        {
        for(x=0; x<global_ch_info1.port_list.length; x++)
            {
            sts =rfmp_tm->ltx_only_set_wbif_path(global_ch_info1.port_list.ports[x], type );
            if (STS_OK != sts) break;
            }
        local_fault_ck ( sts, &ret, __LINE__ );
        DBX_END();
        return(ret);
        }

    flag     = AP_WORD(); /*Components or single word*/

    if(flag==1)/* only lword path */
        {
        full_path_number =AP_WORD();
        if(type >1)/*measure*/
            {
            if(global_ch_info1.port_list.length >1)
                sts=RFMP_INVALID_PORT_DATA;
            else
                sts = rfmp_tm->ltx_only_set_measure_path(global_ch_info1.port_list.ports[0] , full_path_number);
            }
        else/*src*/
            {
            for(x = 0; x < global_ch_info1.port_list.length; x++)
                {
                sts = rfmp_tm->ltx_only_set_src_path(global_ch_info1.port_list.ports[x] ,
                                               type, full_path_number);
                }
            }
        }
    else if(type>1)/*Get measure components*/
        {
        port_path = (RFMP_MEAS_GAIN_COMPONENT) AP_WORD();
        meas_path =(RFMP_MEAS_GAIN_COMPONENT)AP_WORD();
        if_path=AP_WORD();
        if(if_path & 0x0040)
            {
            if(if_path & 1)
                A2_gain = IF_A2_POS_18DB;
            else
                A2_gain = IF_A2_0DB;
            if(if_path & 2)
                A3_gain =IF_A3_POS_24DB;
            else
                A3_gain = IF_A3_0DB;
                
            pga_gain    = (RFMP_MEAS_GAIN_COMPONENT)AP_WORD();
            if(global_ch_info1.port_list.length >1)
                sts=RFMP_INVALID_PORT_DATA;
            else
                sts         = rfmp_tm->ltx_only_set_component_measure_path_if(global_ch_info1.port_list.ports[0], port_path,
                                                                         meas_path,A2_gain,
                                                                         A3_gain, pga_gain);
            }
        else
            {
            if(if_path & 1)
                A9_gain = IF_A9_POS_18DB;
            else
                A9_gain = IF_A9_POS_6DB; 
            if(global_ch_info1.port_list.length >1)
                sts=RFMP_INVALID_PORT_DATA;
            else
                sts = rfmp_tm->ltx_only_set_component_measure_path_wbif(global_ch_info1.port_list.ports[0],
                                                                   port_path,
                                                                   meas_path,
                                                                   A9_gain);
            }
        }
    else/*get src components*/
        {
        pre_path  = (RFMP_SRC_GAIN_COMPONENT)AP_WORD();
        post_path = (RFMP_SRC_GAIN_COMPONENT)AP_WORD();
        for(x=0; x<global_ch_info1.port_list.length; x++)
            sts       =rfmp_tm->ltx_only_set_component_src_path(global_ch_info1.port_list.ports[x], pre_path, post_path); 
        }
           
    //        ret =rfmp_tm->ltx_only_path_set(global_ch_info1.port_list.ports[0], gen_no,in_path,gain_path); 
    local_fault_ck ( sts, &ret, __LINE__ );
    
    DBX_END();
    return(ret);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_set_fifo()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only fifo
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_SET_FIFO]                                                 :
 *  AP_PTR     [<WORD>] Flag RFMP_LTX_FIFO
 *             [<LWORD>] Samples if specified
 *             [<LWORD>] Divider if specified
 *
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_set_fifo(VOID)
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFMP_LTX_FIFO flag;
    LWORD samples=0, divider=0;

    flag=(RFMP_LTX_FIFO)AP_WORD();
    if(flag & SAMPLES_FLAG)
        samples=AP_LWORD();
    if(flag & DIVIDER_FLAG)
        divider = AP_LWORD();

     WORD    port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts=rfmp_tm->ltx_only_set_fifo(port, flag, samples, divider);
        }
    
    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }
/*-h-   EXPORT APK_RET_TYPE rfmp_store_cal_factor()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_STORE_CAL ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --Flag (Type: lword, float, double)
 :             [ <?>     ] --Data (Type lword or float or double)
 :             [ <LWORD> ] --Address                                                             :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_store_cal_factor ()
    {
    WORD retval = CONT_AP;
    
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_enable_cals()
 *
 *   AP_PTR -> [ WORD ] source of cals (nominal,null,flash)
 *             [ WORD ] cal table to enable
 */
EXPORT APK_RET_TYPE rfmp_enable_cals ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    
    RFMP_CALFACTOR_SOURCE src;
    RFMP_CALFACTOR_TAB    caltab;
    
    DBX_BEGIN("rfmp_enable_cals");
    src    = (RFMP_CALFACTOR_SOURCE) AP_WORD();
    caltab = (RFMP_CALFACTOR_TAB)    AP_WORD();
    sts = rfmp_tm->enable_calfactors ( src, caltab );
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_rd_reg()
 *
 *  Wrapper to process "read rfmp ltx_internal_use_only register...
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_RD_REG ]
 :  AP_PTR->   [ <WORD> ] flag: register type
 :             [ <LWORD> ] --Register number                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_rd_reg()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    LWORD reg, data;
    RFMP_SET_REGISTER_TYPE reg_type;

    DBX_BEGIN("rfmp_ltx_rd_reg");
    reg_type = (RFMP_SET_REGISTER_TYPE)AP_WORD();
    reg =AP_LWORD(); 

    sts=rfmp_tm->ltx_only_reg_read(reg_type, reg, &data);
    ANS_LEN(sizeof(LWORD));
    ANS_LWORD(data);
    ++ans_req;


    DEBUG_(printf("reg_type=%x reg=%lx data=%lx\n",reg_type,reg, data));

   
    /* RJN Need to create code  in rfmp_util.c */

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

 /*-h-   EXPORT APK_RET_TYPE rfmp_read_quad_measure()
 *
 *  Wrapper to process "read rfmp ltx_internal_use_only site...
 *
 ..............................................................................
 :                                                                            :
 :             [RFMP_READ_QUAD_MEASURE]
 :  AP_PTR->   [ <WORD> ]  site
 :             [ <LWORD> ] points                                               :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfmp_read_quad_measure()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    RFMP_SITE_NUMBER site;
    LWORD points;
    FLOAT         read_val[RFMP_RESULT_BUFFER_SIZE][RFMP_MAX_DIGITIZER];
    WORD  i, j;

    DBX_BEGIN("rfmp_read_quad_measure");
    
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    site = (RFMP_SITE_NUMBER)AP_WORD();
    points = AP_LWORD(); 

    if (site > RFMP_QUAD_SITE_ALL) sts = RFMP_QUAD_SITE_ILLEGAL_VALUE;
    DEBUG_(printf ("site # = %d\n",site));
    DEBUG_(printf ("points = %ld\n",points));
   
    if (STS_OK == sts)
        {
        sts = rfmp_tm->ltx_only_read_quad_measure ( site, points, read_val); 
        if (site == RFMP_QUAD_SITE_ALL )
            {
            ANS_LEN( (points * RFMP_MAX_DIGITIZER * sizeof(FLOAT)) );

            /*ANS_LEN( (RFMP_MAX_TWOPORT_MEASUREMENTS * NUM_RFMP_COMPLEX_NUM * sizeof(FLOAT)) ); */
            for ( i = 0; i < points ; i++ )
                {
                for ( j = 0; j < RFMP_MAX_DIGITIZER; j++)
                    {
                    ANS_FLOAT( read_val[i][j] );
                    }
                }
            ++ans_req;
            }
        else   /*Single Site */
            {
            ANS_LEN( (points  * sizeof(FLOAT)) );

            /*ANS_LEN( (RFMP_MAX_TWOPORT_MEASUREMENTS * NUM_RFMP_COMPLEX_NUM * sizeof(FLOAT)) ); */
            for ( i = 0; i < points ; i++ )
                {
                ANS_FLOAT( read_val[i][site-1] );
                }
            ++ans_req;
            }
        }
    else   /*Sts is NOT OK! */
        {
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE rfmp_gp_talk()
 *
 *  Wrapper to process "talk to rfmp gpib <chan> adr <adr> with <string> [end]
 *
 ..............................................................................
 :                                                                            :
 :             [ RFMP_GP_TALK ]                                            :
 :  AP_PTR  -> [ <word>   ] --Gpib channel number (1 or 2)                        :
 :             [ <word>   ] --Gpib address(which device)
 :             [ <word>   ] --VD flag(YES=VD data, NO=in AP)
 :  If no VD   [ <word>   ] --Length
 :             [ <string> ] --String data
 :             [   ..     ]
 :             [ <string> ] --Last string word
 :             [ <word>   ] --End flag
 :
 :
 :  If VD Data [ <lword>  ] --NULL string
               { <word>   ] --End flag
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_gp_talk()
    {        

    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    WORD adr, vd_flag, end_flag, len_fields;
    WORD max_len, len, text_word, temp;
    WORD n;
    RFMP_GPIB_CHAN gpib_no;
    BOOL end;
    
    TEXT buffer[TM_MAX_GPIB_CMD_LENGTH];


    DBX_BEGIN("rfmp_gp_talk");

    gpib_no = (RFMP_GPIB_CHAN) AP_WORD();
    adr     = AP_WORD();
    vd_flag = AP_WORD();

    if (vd_flag == YES)
        {
        len_fields = VD_WORD();
        temp       = AP_LWORD(); /* Pop null string off the NON-VD stack */
        }
    else
        len_fields = AP_WORD();

    max_len = len_fields >> 8; /* ignore for now */
    len     = len_fields & 0xff; 
    
    for (n = 0; n < len; n = n+2)
        {
        if (vd_flag == YES)   text_word = VD_WORD();
        else                  text_word = AP_WORD();

        buffer[n]   = text_word >> 8;
        buffer[n+1] = text_word & 0xff;
        }

    buffer[len] = '\0';

    end_flag = AP_WORD(); 
    if (end_flag==YES)
        end = YES;
    else
        end = NO;

    DEBUG_(printf("Talk Wrapper: Gpib#=%d, Adr=%d, vd_flag=%d, string=%s, End_flag=%d\n",
                  gpib_no, adr, vd_flag, buffer, end));

    rfmp_tm->ltx_only_gpib_talk(gpib_no,adr,buffer,  end);

           
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_gp_listen() 
 *
 *  Syntax: "listen to rfmp gpib <word> adr <word> into <string> for <word> bytes"
 ..............................................................................
 :                                                                            :
 :             [RFMP_GP_LISTEN ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --Which gpib
 :             [ <WORD>  ] --Which gpib address
 :             [ <WORD>  ] --How many chars to return.
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_gp_listen()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;
    TEXT  buffer[TM_MAX_GPIB_CMD_LENGTH+1] = "";
    RFMP_GPIB_CHAN gpib;
    WORD  bus_adr;
    WORD  max_char;
    WORD  buflen;
    WORD  ret_char;
    BYTE  len;
    
    DBX_BEGIN("rfmp_gp_listen");

    /* Pop the arguments */
    gpib     = (RFMP_GPIB_CHAN)AP_WORD();
    bus_adr  = AP_WORD();
    max_char = AP_WORD();
    if (max_char > TM_MAX_GPIB_CMD_LENGTH) max_char = TM_MAX_GPIB_CMD_LENGTH;
    DEBUG_(printf ("listen to rfmp gpib %d adr %d into <str> for %d bytes\n", gpib, bus_adr, max_char ) );

    if ( gpib >= RFMP_MAX_GPIB_CHANS ) sts = RFMP_GPIB_ILLEGAL_CHANNEL;
    else  sts = rfmp_tm->ltx_only_gpib_listen ( gpib, bus_adr, max_char, buffer );
    
    if ( STS_OK == sts )
        {
        buffer[TM_MAX_GPIB_CMD_LENGTH] = '\0';  // Null ending for safety
        buflen = strlen( buffer );
        if ( max_char < buflen ) ret_char = max_char;
        else                     ret_char = buflen;

        // We do this because the TC reads in a WORD, and ignores
        // the high byte.  The low byte is the string length
        len    = (BYTE)ret_char;
        
        ANS_LEN(0);                // reset ans_loc
        ANS_BYTE(0);
        ANS_BYTE(len);
        *ans_loc += 2 * sizeof ( BYTE );
        for ( WORD i = 0; i < ret_char; i++ )
            {
            ANS_BYTE( (buffer[i]) );
            }
        // If an odd number of bytes is returned, the last one is dropped
        // so we make sure it is even.
        if ( 1 == (ret_char & 1) )  // If an odd number of chars returned
            {
            ANS_BYTE( '\0' );
            ret_char++;
            }
        *ans_loc += ret_char * sizeof(BYTE);
        ++ans_req;        // signal the tc we are ready with reply
        }
    else
        {
        ANS_LEN(0);                // reset ans_loc
        ++ans_req;                 // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_gp_dev_clear()
 *
 *  Syntax: "send rfmp gpib <wexpr> device clear [to adr <wexpr>]"
 ..............................................................................
 :                                                                            :
 :             [RFMP_GP_DEV_CLR ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <WORD>  ] -- Is there an address or is this global dev_clr
 :             [ <WORD>  ] -- If so, which address
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_gp_dev_clear()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFMP_GPIB_CHAN gpib;
    WORD  adr_on_the_way;
    WORD  bus_adr = 0;

    DBX_BEGIN("rfmp_gp_dev_clear");

    /* Pop the arguments */
    gpib           = (RFMP_GPIB_CHAN)AP_WORD();
    adr_on_the_way = (BOOL)AP_WORD();
    if ( adr_on_the_way )
        {
        bus_adr = AP_WORD();
        DEBUG_(printf ("send rfmp gpib %d device clear to adr %d\n", gpib, bus_adr ) );
        }
    else DEBUG_(printf ("send rfmp gpib %d device clear\n", gpib ) );

    if ( gpib >= RFMP_MAX_GPIB_CHANS ) sts = RFMP_GPIB_ILLEGAL_CHANNEL;
    else if ( adr_on_the_way )        sts = rfmp_tm->ltx_only_gpib_dev_clr ( gpib, bus_adr );
    else                              sts = rfmp_tm->ltx_only_gpib_glbl_dev_clr ( gpib );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_gp_untalk_unl()
 *
 *  Syntax: "send rfmp gpib <wexpr> untalk unlisten"
 ..............................................................................
 :                                                                            :
 :             [RFMP_GP_UNTALK_UNL ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_gp_untalk_unl()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFMP_GPIB_CHAN gpib;

    DBX_BEGIN("rfmp_gp_untalk_unl");

    /* Pop the arguments */
    gpib           = (RFMP_GPIB_CHAN)AP_WORD();
    DEBUG_(printf ("send rfmp gpib %d untalk unlisten\n", gpib ) );

    if ( gpib >= RFMP_MAX_GPIB_CHANS ) sts = RFMP_GPIB_ILLEGAL_CHANNEL;
    else                              sts = rfmp_tm->ltx_only_gpib_untalk_unlisten( gpib );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_gp_remote_enable()
 *
 *  Syntax: "send rfmp gpib <wexpr> remote enable on/off"
 ..............................................................................
 :                                                                            :
 :             [RFMP_GP_REMOTE_ENABLE ]                                        :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <WORD>  ] -- Is remote enable on?
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_gp_remote_enable()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFMP_GPIB_CHAN gpib;
    WORD  rem_enable_on;

    DBX_BEGIN("rfmp_gp_remote_enable");
    
    /* Pop the arguments */
    gpib          = (RFMP_GPIB_CHAN)AP_WORD();
    rem_enable_on = (BOOL)AP_WORD();
    DEBUG_(printf ("send rfmp gpib %d remote enable %s\n", gpib, rem_enable_on?"ON":"OFF") );
    
    if ( gpib >= RFMP_MAX_GPIB_CHANS ) sts = RFMP_GPIB_ILLEGAL_CHANNEL;
    else              sts = rfmp_tm->ltx_only_gpib_remote_enable( gpib, rem_enable_on );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_gp_timeout()
 *
 *  Syntax: "send rfmp gpib <wexpr> timeout of <fexpr>"
 ..............................................................................
 :                                                                            :
 :             [RFMP_GP_TIMEOUT ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <FLOAT> ] -- timeout value
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfmp_gp_timeout()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFMP_GPIB_CHAN gpib;
    FLOAT timeout;
    
    DBX_BEGIN("rfmp_gp_timeout");

    /* Pop the arguments */
    gpib           = (RFMP_GPIB_CHAN)AP_WORD();
    timeout        = AP_FLOAT();
    DEBUG_(printf ("send rfmp gpib %d timeout of %f\n", gpib, timeout ) );
    
    if ( gpib >= RFMP_MAX_GPIB_CHANS ) sts = RFMP_GPIB_ILLEGAL_CHANNEL;
    else              sts = rfmp_tm->ltx_only_gpib_timeout ( gpib, timeout );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_mod_type()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_MOD_TYPE]                                                 :
 *  AP_PTR     [<WORD>] Generator Type
 *             [<WORD>] Modulation Type
 *             [<DOUBLE>] Depth Percentage
 *             [<DOUBLE>] AF Frequency
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_mod_type(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    FLOAT depth;
    DOUBLE af_freq;
    
    
    RFMP_MODULATION_TYPES mod_type;
    RFMP_GEN_TYPE gen_type;
    
    gen_type = (RFMP_GEN_TYPE)AP_WORD();
    mod_type =(RFMP_MODULATION_TYPES)AP_WORD();
 
    if (mod_type == AM_INTERNAL)
        {
        depth = AP_FLOAT();
        af_freq = AP_DOUBLE();    
        sts=rfmp_tm->ltx_only_set_mod_type(gen_type,mod_type,depth,af_freq);
        }
    else if (mod_type == AM_EXTERNAL)
        {
        depth = AP_FLOAT();
        sts=rfmp_tm->ltx_only_set_mod_type(gen_type,mod_type,depth,0.0);
        }
    
    else
        sts=rfmp_tm->ltx_only_set_mod_type(gen_type,mod_type,0.0,0.0);
   
    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }
    
    return(retval);
 
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_mod_input()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_MOD_INPUT]                                                 :
 *  AP_PTR     [<WORD>] Generator type
 *             [<WORD>] Modulation input mode
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_mod_input(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
 
    
    RFMP_MODULATION_INPUTS mod_input;
    RFMP_GEN_TYPE gen_type;
    
    gen_type = (RFMP_GEN_TYPE)AP_WORD();
    mod_input =(RFMP_MODULATION_INPUTS)AP_WORD();

    sts=rfmp_tm->ltx_only_set_mod_input(gen_type,mod_input);
 
    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_mod_power_input()
 *
 *  Wrapper to process "set rfmp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFMP_LTX_MOD_POWER_INPUT]                                                 :
 *  AP_PTR     [<WORD>] Generator type
 *             [<WORD>] Modulation power input mode
 *
 */

EXPORT APK_RET_TYPE rfmp_ltx_mod_power_input(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    RFMP_MODULATION_POWER_INPUTS  power_input;
    RFMP_GEN_TYPE gen_type;

    gen_type = (RFMP_GEN_TYPE)AP_WORD();
    power_input =(RFMP_MODULATION_POWER_INPUTS)AP_WORD();
     
    sts=rfmp_tm->ltx_only_set_mod_power_input(gen_type, power_input);

    if(sts != STS_OK)
        {
        rfmp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_get_carrier_level(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_GET_CARRIER_LEVEL ]                                        :
 :  AP_PTR->   [LWORD] -- units
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_get_carrier_level(VOID)
    {
    APK_RET_TYPE   retval        = CONT_AP;
    LWORD          sts           = STS_OK;        
    RFMP_VOLTS_DBM  units;
    FLOAT          carrier_lvl[RFMP_MAX_PORTS] ;
    WORD hd=get_current_head()-1;
    WORD x, tm_pidx, qpidx;

    DBX_BEGIN("rfmp_get_carrier_level");

    units = (RFMP_VOLTS_DBM) AP_LWORD();
    
    for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
        {
        tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
        if      (RFMP_VOLTS == units) carrier_lvl[tm_pidx] = dbmToVolts (glbl_carrier_lvl_dbm[tm_pidx]);
        else if (RFMP_DBM   == units) carrier_lvl[tm_pidx] = glbl_carrier_lvl_dbm[tm_pidx];
        else if (RFMP_WATTS == units)
            {
            carrier_lvl[tm_pidx] = dbmToVolts (glbl_carrier_lvl_dbm[tm_pidx]);
            carrier_lvl[tm_pidx] = voltsToWatts (carrier_lvl[tm_pidx]);
            }
        else
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
            break;
            }
        }
      
 
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num_1];
    if (gbl_second_measure) /*Store second local variable */
        {
        var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE;
        for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
            {
            qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
            tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
            var_ptr->data[qpidx].float_local = carrier_lvl[tm_pidx];
            }
        gbl_second_measure = FALSE; /*reset 2'nd measure flag */
        }
    else /* Not local, send back answer */
        { 
        ANS_LEN( 0 );   // set the data length
        if (TM_WORD != global_ch_info1.data_type)
            {
            // Formatted for tc/tm_data.c:rd_tm_Nd_array()
            ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
            *ans_loc += sizeof(LCOUNT);
            ANS_LCOUNT ( 1 );                                 // dimensions
            *ans_loc += sizeof(LCOUNT);
            ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
            *ans_loc += sizeof(LCOUNT);
            }
        for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
            {
            tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
            ANS_FLOAT(carrier_lvl[tm_pidx]);     // return the level
            *ans_loc += sizeof(FLOAT);
            }
        ++ans_req;                  // signal the tc we are ready with reply
        }        // Send back level regardless of the status to not hang.
 
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_load_user_window(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_LOAD_USER_WINDOW ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_load_user_window(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    
    DBX_BEGIN("rfmp_load_user_window");

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_get_lo_freq(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_GET_LO_FREQ ]                                        :
 :  AP_PTR->   [   ] 
 :
 :  Returns the lo frequency 
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_get_lo_freq(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    LWORD        sts    = STS_OK;        
    DOUBLE       freq   = 0;
    
    DBX_BEGIN("rfmp_get_lo_freq");

    sts = rfmp_tm->get_gen_freq ( RFMP_LOCAL_OSC, &freq );
    
    // return an answer regardless of status
    ANS_LEN(0);                 // reset ans_loc
    ANS_DOUBLE((freq));         // return the level
    *ans_loc += sizeof(DOUBLE); // return the number of bytes
    ++ans_req;                  // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_meas_phase_noise(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_MEAS_PHASE_NOISE ]                                        :
 :  AP_PTR->   [DOUBLE   ] -- offset freq
 :             [WORD     ] -- window type
 :             [WORD     ] -- flags
 :                if ( flags & FL_AVERAGE )  [LWORD] -- average
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_meas_phase_noise(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    RFMP_MEASURE_FLAGS flags;
    FLOAT        ph_noise[RFMP_MAX_PORTS] ;  //dBc/Hz
    DOUBLE       offset_freq;
    LWORD        num_meas = 1;
    RFMP_FILTER_WINDOW window;
    WORD hd = get_current_head()-1; 

    DBX_BEGIN("rfmp_meas_phase_noise");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfmp_tm->get_status(&global_status_buf);
#endif

    // Get arguments
    offset_freq = AP_DOUBLE();
    window      = (RFMP_FILTER_WINDOW)AP_WORD();
    flags       = (RFMP_MEASURE_FLAGS)AP_WORD();
  

    if ( flags & FL_LOCAL_MEASURE) local_var_num = AP_LWORD()-1;
 
    if ( flags & FL_AVERAGE ) num_meas = AP_LWORD();

    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    sts = rfmp_tm->meas_phase_noise ( &global_ch_info1.port_list, offset_freq, window, num_meas,
                                      ph_noise, glbl_carrier_lvl_dbm );

    WORD x, tm_pidx, qpidx;
    RFMP_LOCAL_MEASURE_VAR *var_ptr = &m_local_measure[hd][local_var_num];
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            var_ptr->local_data_type = RFMP_LOCAL_FLOAT_TYPE ;
            for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
                {
                qpidx   = global_ch_info1.quad_ports.ports[x] - 1;
                tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
                var_ptr->data[qpidx].float_local = ph_noise[tm_pidx];
                }
            }
        }
    else /*not local, requires answer */
        {
        ANS_LEN( 0 );   // set the data length
        if (TM_WORD != global_ch_info1.data_type)
            {
            // Formatted for tc/tm_data.c:rd_tm_Nd_array()
            ANS_LCOUNT ( sizeof(FLOAT) );                     // Element size
            *ans_loc += sizeof(LCOUNT);
            ANS_LCOUNT ( 1 );                          // dimensions
            *ans_loc += sizeof(LCOUNT);
            ANS_LCOUNT ( global_ch_info1.quad_ports.length ); // 1st dim
            *ans_loc += sizeof(LCOUNT);
            }
        for (x = 0; x < global_ch_info1.quad_ports.length; x++ )
            {
            tm_pidx = global_ch_info1.plist_per_qp.ports[x] - 1;
            ANS_FLOAT(ph_noise[tm_pidx]);       // return the phase_noise
            *ans_loc += sizeof(FLOAT);
            }
        ++ans_req;        // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_enable_twoport_cal_type(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_ENABLE_TWOPORT_CAL_TYPE ]                                        :
 :  AP_PTR->   [LWORD] -- caltab
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_enable_twoport_cal_type(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    RFMP_CALFACTOR_TAB caltab;
    
    DBX_BEGIN("rfmp_enable_twoport_cal_type");
    
    caltab = (RFMP_CALFACTOR_TAB) AP_LWORD();
    sts = rfmp_tm->ltx_only_twoport_cal_type_set ( caltab );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_read_twoport_cal_type(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_READ_TWOPORT_CAL_TYPE ]                                        :
 :  AP_PTR->   [LWORD] -- caltab
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_read_twoport_cal_type(VOID)
    {
    APK_RET_TYPE      retval        = CONT_AP;
    LWORD             sts           = STS_OK;        
    RFMP_CALFACTOR_TAB caltab;
    BOOL              is_match = NO;
    
    DBX_BEGIN("rfmp_read_twoport_cal_type");

    caltab = (RFMP_CALFACTOR_TAB) AP_LWORD();
    sts = rfmp_tm->ltx_only_twoport_cal_type_match ( caltab, &is_match );
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN(sizeof(LWORD));
    ANS_LWORD( (LWORD)is_match );
    ++ans_req;

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_read_last_twoport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_LTX_READ_LAST_TWOPORT ]                                        :
 :  AP_PTR->   [LWORD] -- RFMP_VOLTS_DBM type
 :              
 :  Takes in volts/watts/dbm and returns 8x2 float array of measurements
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_ltx_read_last_twoport(VOID)
    {
    APK_RET_TYPE  retval        = CONT_AP;
    LWORD         sts           = STS_OK;
    RFMP_VOLTS_DBM units;
    WORD  i, j;
    FLOAT         meas_val[RFMP_MAX_TWOPORT_MEASUREMENTS][NUM_RFMP_COMPLEX_NUM];
    
    DBX_BEGIN("rfmp_ltx_read_last_twoport");

    units = (RFMP_VOLTS_DBM) AP_LWORD();
    sts = rfmp_tm->ltx_only_read_last_twoport ( units, meas_val);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN( (RFMP_MAX_TWOPORT_MEASUREMENTS * NUM_RFMP_COMPLEX_NUM * sizeof(FLOAT)) );
    for ( i = 0; i < RFMP_MAX_TWOPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFMP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT( meas_val[i][j] );
            }
        }
    ++ans_req;
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_ltx_read_last_oneport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_LTX_READ_LAST_ONEPORT ]                                        :
 :  AP_PTR->   [LWORD] -- RFMP_VOLTS_DBM type
 :              
 :  Takes in volts/watts/dbm and returns 8x2 float array of measurements
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_ltx_read_last_oneport(VOID)
    {
    APK_RET_TYPE  retval        = CONT_AP;
    LWORD         sts           = STS_OK;
    RFMP_VOLTS_DBM units;
    WORD  i, j;
    FLOAT         meas_val[RFMP_MAX_ONEPORT_MEASUREMENTS][NUM_RFMP_COMPLEX_NUM];
    
    DBX_BEGIN("rfmp_ltx_read_last_oneport");

    units = (RFMP_VOLTS_DBM) AP_LWORD();
    sts = rfmp_tm->ltx_only_read_last_oneport ( units, meas_val);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN( (RFMP_MAX_ONEPORT_MEASUREMENTS * NUM_RFMP_COMPLEX_NUM * sizeof(FLOAT)) );
    for ( i = 0; i < RFMP_MAX_ONEPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFMP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT( meas_val[i][j] );
            }
        }
    ++ans_req;
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_user_resbw(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_SET_USER_RESBW]                                        :
 :  AP_PTR->   [DOUBLE] -- if freq 
 :             [LWORD ] -- filter
 :             [LWORD ] -- divider
 :             [LWORD ] -- samples
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_set_user_resbw(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    POST_PGA_FILTER filter;
    LWORD  samples;
    LWORD  divider;
    DOUBLE if_freq;
    
    DBX_BEGIN("rfmp_set_user_resbw");

    if_freq = AP_DOUBLE();
    filter  = (POST_PGA_FILTER) AP_LWORD();
    divider = AP_LWORD();
    samples = AP_LWORD();
    
    sts = rfmp_tm->set_user_resbw ( if_freq, filter, divider, samples );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE store_state() (replaces toolbox routine)
 *
 *              [ TM_STORE_STATE ]
 *   AP_PTR ->  [ rfmp state #    ]
 *              [ 0              ] - sys. stored state compatibility
 *   ANS_PTR -> [                ]
 *
 *.............................................................................
 */
EXPORT APK_RET_TYPE store_state(void)
    {
    APK_RET_TYPE ret_val = CONT_AP;
    LWORD sts          = STS_OK;
    FAST WORD state_num, sys_state;
    
    
    DBX_BEGIN("store_state");
    state_num = AP_WORD();
    sys_state = AP_WORD();    /* get by sys stored state field */

    DEBUG_(pr("state number is %04hs", state_num));

    if (pending_p_alarms) sts = RFMP_ALARMED_STATE;
    if (sts == STS_OK) sts = global_resbw_tab.store_state(state_num);
    if (sts == STS_OK) sts = rfmp_tm->store_state(state_num);

    /* RFP compatibility */
    if (sts == STS_OK)
        {
        WORD hd = get_current_head();
        global_lo_src_st[hd-1][state_num-1] = global_lo_src[hd];
        }
        
    if (sts != STS_OK)
        {
        ret_val = (APK_RET_TYPE) rfmp_set_fault(sts);
        }
    DBX_END();
    return(ret_val);
    }

/*-h- EXPORT APK_RET_TYPE rfmp_restore_conn_gen_state(void) 
 *
 *              [ RFMP_RESTORE_CONN_GEN_STATE ]
 */
EXPORT APK_RET_TYPE rfmp_restore_conn_gen_state(VOID)
    {
    return rfmp_restore_state (NO);
    }

/*-h-   EXPORT APK_RET_TYPE restore_state() (replaces toolbox routine)
 *
 *              [ TM_RESTORE_STATE ]
 */
EXPORT APK_RET_TYPE restore_state(void)
    {
    return rfmp_restore_state (YES);
    }

/*-h- PRIVATE APK_RET_TYPE rfmp_restore_state ( BOOL restore_all_gens ) 
 * 
 *              [ TM_RESTORE_STATE/RFMP_RESTORE_CONN_GEN_STATE ]
 *   AP_PTR ->  [ rfmpstate #      ]
 *              [ RFMP_LOAD_ON_CHAN ] - or 0, if sys. stored state command
 *   ANS_PTR -> [                  ]
 *
 *       restore_all_gens - True if we want to restore all the gens
 *                          regardless if they are connected
 */
APK_RET_TYPE rfmp_restore_state ( BOOL restore_all_gens )
    {
    FAST WORD state_num, sys_state;
    LWORD sts = STS_OK;
    APK_RET_TYPE ret_val = CONT_AP;
    
    DBX_BEGIN("restore_state");

    state_num = AP_WORD();
    sys_state = AP_WORD();    /* get by sys stored state field */

    DEBUG_(pr("state number is %04hs\n", state_num));

    if (sts == STS_OK) sts = global_resbw_tab.restore_state(state_num);
    if (sts == STS_OK) sts = rfmp_tm->restore_state(state_num, restore_all_gens);

    /* RFP compatibility */
    if (sts == STS_OK)
        {
        WORD hd = get_current_head();
        global_lo_src[hd] = global_lo_src_st[hd-1][state_num-1];
        }
        
    if (sts != 0)
        {
        ret_val = (APK_RET_TYPE)rfmp_set_fault(sts);
        }
    DBX_END();
    return(ret_val);
    }


/*-h- EXPORT APK_RET_TYPE call_tm_done_hd_baseline ( VOID ) 
 * 
 *  AP_PTR -> [ WORD head   ]
 *
 *  This routine is called from another process and informs the 
 *  driver that tm baselines are done for this head.
 */
EXPORT APK_RET_TYPE call_tm_done_hd_baseline ( VOID )
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    WORD        hd;
    DBX_BEGIN("call_tm_done_hd_baseline");

    /* Inventory is done when baselines are sent */
    global_inventory_run = YES;

    hd  = AP_WORD();
    if ( ! (Is_Legal_Head(hd)) )  sts = STS_BAD_HEAD;
    else                          sts = rfmp_tm->done_head_baselines(hd);
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE activate_head()
 ******************************************************************************
 *
 *      ?????
 *
 *.............................................................................
 */                                                                                       
EXPORT APK_RET_TYPE activate_head(void)
    {
    WORD hd_idx;
    DBX_BEGIN("activate_head");

    set_cur_ptrs();//TM_TBOX function
    
    hd_idx = get_current_head();
    global_resbw_tab.activate (hd_idx);

    if(Is_Head_A(cur_active_head))
        rfmp_tm->activate(RFMP_HEAD_A);
    else if (Is_Head_B(cur_active_head))
        rfmp_tm->activate(RFMP_HEAD_B);
    else
       rfmp_tm->activate(RFMP_NO_HEAD);

    
    //Should set up for new head and init hdware
                      //RJN In th_manager, need to write to Mission Ctl
                      //To select head. See rf3g/rf3g_mux.c (rf3g_set_ptrs)
    DBX_END();
    return(EXIT_NORMAL);
    }


/*-h-   EXPORT APK_RET_TYPE deactivate_head()
 ******************************************************************************
 *
 *    Replaces deactivate_head in TM_TBOX
 *    Called by set_active_head when TM_SET_ACTIVE_HEAD ap received
 *      and cur_active_head 
 *
 *.............................................................................
 */                                                                                       
EXPORT APK_RET_TYPE deactivate_head(void)
    {
    WORD hd_idx;
    DBX_BEGIN("deactivate_head");

    hd_idx = get_current_head();
    global_resbw_tab.deactivate (hd_idx);
    
    //Should put head in "safe state" and reset hd ptrs
    if(Is_Head_A(cur_active_head))        rfmp_tm->deactivate(RFMP_HEAD_A);
    else if (Is_Head_B(cur_active_head))  rfmp_tm->deactivate(RFMP_HEAD_B);
    else                                  rfmp_tm->deactivate(RFMP_NO_HEAD);

    // reset the quad port cache
    LWORD sts = STS_OK;
    quad_port_mod_is_present ( &sts, TRUE );

    clr_cur_ptrs();//TM_TBOX function

    DBX_END();
    return(EXIT_NORMAL);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_modulaton_mode(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_SET_MODULATON_MODE ]                                        :
 :  AP_PTR->   [WORD] -- Modulation mode to set.
 :             [WORD] -- Whether it is 'all_chans' or specific ones
 :             [WORD] -- tone type
 :             [WORD] -- gen type
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_set_modulaton_mode(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    RFMP_MODULATION_TYPES mod_typ;
    RFMP_CHAN_FLAG        chan_sts;
    RFMP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
    
    DBX_BEGIN("rfmp_set_modulaton_mode");

    // Get args
    mod_typ  = (RFMP_MODULATION_TYPES)AP_WORD();
    chan_sts = (RFMP_CHAN_FLAG)AP_WORD();
    tone_type = (RFMP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );
    if ( STS_OK == sts ) sts = rfmp_tm->set_modulation_mode(mod_typ, tone_type,
                                                           gen_type, chan_sts);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_add_modulaton_mode(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_ADD_MODULATON_MODE ]                                        :
 :  AP_PTR->   [WORD] -- modulation mode
 :             [WORD] -- tone type
 :             [WORD] -- gen type
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_add_modulaton_mode(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    RFMP_MODULATION_TYPES mod_typ;
    RFMP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
     
    DBX_BEGIN("rfmp_add_modulaton_mode");

    // Get args
    mod_typ   = (RFMP_MODULATION_TYPES)AP_WORD();
    tone_type = (RFMP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfmp_tm->add_modulation_mode ( mod_typ,
                                                tone_type, gen_type, RFMP_CHANS_SENT );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_set_am_modulation(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_SET_AM_MODULATION ]                                        :
 :  AP_PTR->   [WORD ] -- AM modulation type
 :              /  \
 :      Internal   External
 :           /        \
 :    [DOUBLE]--freq   [WORD] --ac or dc
 :           \        /          
 :             [WORD ] -- ratio units
 :             [FLOAT] -- depth ratio
 :             [WORD ] -- tone type
 :             [WORD ] -- gen type
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_set_am_modulation(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    RFMP_MODULATION_TYPES   mod_typ;
    RFMP_AM_EXT_MODULATION_TYPE am_ext_typ  = (RFMP_AM_EXT_MODULATION_TYPE)NO_ENTRY;
    DOUBLE                 am_int_freq = 0.0;
    RFMP_RATIO_UNITS        rat_unit;
    FLOAT                  ratio;
    RFMP_TONE_TYPE          tone_type;
    SHORT_GEN_TYPE         gen_type;
    
    DBX_BEGIN("rfmp_set_am_modulation");

    // Get args
    mod_typ = (RFMP_MODULATION_TYPES)AP_WORD();

    // Internal freq, or external ac/dc
    if ( AM_INTERNAL == mod_typ ) am_int_freq = AP_DOUBLE();
    else am_ext_typ = (RFMP_AM_EXT_MODULATION_TYPE)AP_WORD(); 

    // Set the units on the ratio and the ratio itself
    rat_unit  = (RFMP_RATIO_UNITS)AP_WORD();
    ratio     = AP_FLOAT();
    tone_type = (RFMP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts )
        {
        if ( AM_INTERNAL == mod_typ )
            {
            sts = rfmp_tm->set_am_internal_params ( tone_type, gen_type, am_int_freq, rat_unit, ratio );
            }
        else
            {
            sts = rfmp_tm->set_am_external_params ( tone_type, gen_type, am_ext_typ, rat_unit, ratio );
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_meas_overflow(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_MEAS_OVERFLOW ]                                        :
 :  AP_PTR->   [   ] -- 
 :
 :  This routine returns the measure overflow flag
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_meas_overflow(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    BOOL         meas_overflow = FALSE;
    
    DBX_BEGIN("rfmp_meas_overflow");

    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );

     WORD    port;
    for ( WORD i = 0; i < global_ch_info1.port_list.length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = global_ch_info1.port_list.ports[i];
        sts = rfmp_tm->measure_overflow ( port, &meas_overflow );
        if (TRUE == meas_overflow) break;
        }
    
    /* Return the measure_overflow status */
    ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
    ANS_WORD ( (WORD)meas_overflow );
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_load_user_win(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_LOAD_USER_WIN ]                                        :
 :  AP_PTR->   [ LWORD       ] -- NULL      
 :             [ LWORD       ] -- Which user window to load
 *     VD_PTR->[ FLOAT[4096] ] -- User window data 
 :
 :  This routine gets a user window and loads it.
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_load_user_win(VOID)
    {
    APK_RET_TYPE      retval        = CONT_AP;
    LWORD             sts           = STS_OK;        
    RFMP_FILTER_WINDOW user_win;
    LWORD             i;
    LWORD             junk;       /* VD placeholder */
    
    DBX_BEGIN("rfmp_load_user_win");

    junk = AP_LWORD();
    user_win = (RFMP_FILTER_WINDOW) AP_LWORD();
    for ( i = 0; i < RFMP_MAX_SAMPLES; i++ )  glbl_bigass_buf[i] = VD_FLOAT();
        
    if ( STS_OK == sts ) sts = rfmp_tm->load_data_win ( glbl_bigass_buf, user_win);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfmp_embedded_twoport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_EMBEDDED_TWOPORT ]                                        :
 :
 : This function returns the last twoport
 : composite calfactors used in a measurement.
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfmp_embedded_twoport(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;
    FLOAT        twoport_cal[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];
    LWORD        i,j;
    WORD              srcport;    /* 2-Port Vector Only */
    WORD              measport;   /* 2-Port Vector Only */
    
    DBX_BEGIN("rfmp_embedded_twoport");

    measport  = global_ch_info1.port_list.ports[0];
    srcport = global_ch_info2.port_list.ports[0];
    sts = rfmp_tm->ltx_get_last_twoport_cals(measport, srcport, twoport_cal);

    /* Return the calfactor array.  Assume 12-term correction for simplicity */
    ANS_LEN(NUM_RFMP_E_TERMS_12 * NUM_RFMP_COMPLEX_NUM * sizeof(FLOAT)); 
    for (i = 0; i < NUM_RFMP_E_TERMS_12; i++)
        {
        for (j=0; j < NUM_RFMP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT ( twoport_cal[i][j] );
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfmp_embedded_oneport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_EMBEDDED_ONEPORT ]                                        :
 :
 : This function returns the last oneport
 : composite calfactors used in a measurement.
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfmp_embedded_oneport(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;
    FLOAT        oneport_cal[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];
    LWORD        i,j;
    
    DBX_BEGIN("rfmp_embedded_oneport");

    sts = rfmp_tm->ltx_get_last_oneport_cals(global_ch_info1.port_list.ports[0], oneport_cal);
    
    /* Return the calfactor array */
    ANS_LEN(NUM_RFMP_E_TERMS_03 * NUM_RFMP_COMPLEX_NUM * sizeof(FLOAT)); 
    for (i = 0; i < NUM_RFMP_E_TERMS_03; i++)
        {
        for (j=0; j < NUM_RFMP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT ( oneport_cal[i][j] );
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE (VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_GET_OFFSET_FROM_DBGAIN ]     
 :  AP_PTR->   [FLOAT  ] --  dbgain
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfmp_get_offset_from_dbgain(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         port;
    WORD         quad_port;
    FLOAT        dbgain;
    FLOAT        volt_offset = 0;
    FLOAT        db_gain_path[NUM_RFMP_QUAD_DAC_VOLTS];
    DOUBLE       freq;
    WORD         i;
    WORD         lo_db_path = 0;
    WORD         hi_db_path  = 0;
    FLOAT        lo_volts;
    FLOAT        hi_volts;
    FLOAT        db_frac;
    FLOAT        volt_tab[NUM_RFMP_QUAD_DAC_VOLTS] = RFMP_QUAD_PATH_TO_VOLT_TAB;
    RFMP_CALFACTOR_TAB caltab = RFMP_QUAD_PORT_SRC_CAL;
    BOOL         got_low_path  = FALSE;
    BOOL         got_high_path = FALSE;
    BOOL         is_null_cf = TRUE;
    
    DBX_BEGIN("rfmp_get_offset_from_dbgain");
    dbgain = AP_FLOAT();
    quad_port = global_ch_info1.quad_ports.ports[0];
    port      = global_ch_info1.port_list.ports[0];
    
    /* Get the array of db gains at this frequency, and
     * find the two dbgains that bracket the dbgain passed in
     */
    sts = rfmp_tm->get_src_port_freq(port,&freq);
    if (STS_OK == sts)
        {
        for (i = 0; i < NUM_RFMP_QUAD_DAC_VOLTS; i++)
            {
            sts = rfmp_tm->get_calfactor ( caltab, quad_port, i, freq,
                                           (RFMP_CALFACTOR_SOURCE)NO_ENTRY,
                                           &db_gain_path[i] );

            if (0 != db_gain_path[i]) is_null_cf = FALSE;
            
            if (STS_OK != sts) break;

            /* Get the highest low path and the lowest high path to bracket
             * the range.  Do not break here, as it might be null calfactors
             * and we have to get all the db_gain_paths.
             */
            if (db_gain_path[i] == dbgain)
                {
                got_low_path = TRUE;
                lo_db_path = i;
                got_high_path = TRUE;
                hi_db_path = i;
                }
            else if (db_gain_path[i] < dbgain)
                {
                if (got_low_path == TRUE)
                    {
                    if (db_gain_path[i] > db_gain_path[lo_db_path]) lo_db_path = i;
                    }
                else
                    {
                    got_low_path = TRUE;
                    lo_db_path = i;
                    }
                }
            else             
                {
                if (got_high_path == TRUE)
                    {
                    if (db_gain_path[i] < db_gain_path[hi_db_path]) hi_db_path = i;
                    }
                else
                    {
                    got_high_path = TRUE;
                    hi_db_path = i;
                    }
                }
            }  // end_for

        // Check for null calfactors.  
        if ( TRUE == is_null_cf )
            {
            i = RFMP_QUAD_DAC_0_40_VOLT;   // default path
            got_low_path = TRUE;
            lo_db_path = i;
            got_high_path = TRUE;
            hi_db_path = i;
            }
        
        /* Make sure we got a high and a low */
        if ( (FALSE == got_high_path) || (FALSE == got_low_path) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_CAL_FACTOR_OFFSET);
            }
        } // end if sts_ok ...

    /* Interpolate if necessary to find the proper voltage for the quad port dac */
    if (STS_OK == sts)
        {
        if (lo_db_path == hi_db_path)  volt_offset = volt_tab[lo_db_path];
        else
            {
            lo_volts = volt_tab[lo_db_path];
            hi_volts = volt_tab[hi_db_path];
            
            db_frac = (dbgain - db_gain_path[lo_db_path])/
                (db_gain_path[hi_db_path] - db_gain_path[lo_db_path]);
            
            volt_offset = lo_volts + (db_frac * (hi_volts - lo_volts));
            }
        }
    
    // return an answer regardless of status
    ANS_LEN(0);                 // reset ans_loc
    ANS_FLOAT(volt_offset);     // return the level
    *ans_loc += sizeof(FLOAT);  // return the number of bytes
    ++ans_req;                  // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT rfmp_init_driver(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFMP_INIT_DRIVER]                                             :
 :                                                                            :
 : This function receives the list of generators to be inventoried            :
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfmp_init_driver(VOID)
{
  generators_to_inventory = AP_WORD();
  if (need_init_driver)
  {
    rfmp_tm->init("rfmp_tm" ,RFMP_MAX_STATES_PER_HD);
    need_init_driver = false;
    printf ( "RFMP done powering up\n" );
  }
  return CONT_AP;
}

#ifdef TEMPLATE_FOR_WRAPPER_FUNCTIONS
/*-h-   EXPORT APK_RET_TYPE (VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [ ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE (VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    
    DBX_BEGIN("");

    // Check baselines
    if ( STS_OK == sts ) sts = rfmp_fct_baseline_sts ( reqd_baseline );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }
#endif /* TEMPLATE... */

