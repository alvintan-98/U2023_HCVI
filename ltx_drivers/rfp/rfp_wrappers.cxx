/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfp_wrappers.cxx  -- Contains wrappers for unwrapping rfp action packets and
 *                      sending data back to the TC.
 *******************************************************************************
 *
 *  Revision:
 *
 *      03-02-28       jvf       SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *      01-03-11       pssm      SPR LTXun14139 - fixed use of 'RFP_TM_OBJECT::ltx_only_set_mod_type' in routine 'rfp_ltx_mod_type'
 *                                              - included VxWorks files 'vxWorks.h' and 'sysLib.h'
 *      00-11-06       dlr       Added rfp_add_cals_embedded
 *      00-06-15       dlr       Added local_var to rfp measure
 *      00-01-05       dlr       Added modulation ltx_only support 
 *      98-12-01       rjn       Added stubs for all wrappers
 *      00-01-05       dlr       Added modulation ltx_only support
 */
#ifdef VXWORKS
#include "vxWorks.h"
#include "sysLib.h"
#endif /* VXWORKS */

#include "rfp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "include/tm_util.h"
#include "include/rfp.h"
#include "rfp_wrappers.h"
#include "include/tm_macros.h"

#include "include/tm_util.h"
#include "include/status.h" 
#include "include/tm_status_page.h"
#include "include/tm_alarm.h"
#include "include/tm_data_xfer.h"
#include "include/tm_data_types.h"
#include "include/directed_calibration.h"
#include "include/rfp_enum_strings.h"

#include "include/rfp_sts.blt.h"

#include "rfp_util.hxx"
#include "include/rfp_init.ph"
#include "rfp_local.hxx"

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

#include "rfp_tm_object.hxx"
#include "include/rfp_main.ph"
#include "include/rfp_fcttab.h"
#include "include/tm_baselines.h"
#include "resbw_mode_tab.hxx"

PRIVATE LWORD rfp_fct_baseline_chan_sts ( WORD reqd_baseline, WORD chan );
PRIVATE LWORD rfp_fct_baseline_sts ( WORD reqd_baseline );
PRIVATE APK_RET_TYPE rfp_set_meas_wbif_all(RFP_MEASURE_MODE wbif_mode);
PRIVATE APK_RET_TYPE rfp_restore_state ( BOOL restore_all_gens ) ;

FLOAT glbl_carrier_lvl_dbm;
FLOAT glbl_bigass_buf[RFP_MAX_IO_FLOATS];
BOOL gbl_second_measure = FALSE;
WORD generators_to_inventory = 0x0000;
bool need_init_driver = true;


PRIVATE LWORD local_var_num;
PRIVATE LWORD local_var_num_1;

EXPORT  RFP_LOCAL_MEASURE_VAR  m_local_measure[MAX_HEAD_NUM][RFP_MAX_LOCAL_MEASURE_VARS]; 

LWORD rfp_dir_cal_add_calfactor( RFP_CALFACTOR_TAB caltab, WORD num_data_typ,
                                 LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *factor );


PRIVATE LWORD rfp_fct_baseline_sts ( WORD reqd_baseline )
    {
    LWORD sts = STS_OK; 
    WORD  i;
    WORD  port = 0;
    
    for ( i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];
        if ( STS_OK == sts ) sts = rfp_fct_baseline_chan_sts ( reqd_baseline, port );
        }
    return sts;
    }

/*-h- PRIVATE LWORD rfp_fct_baseline_sts ( WORD reqd_baseline, WORD chan ) 
 * 
 *       reqd_baseline - The required baseline
 *       chan          - The channel input
 *   This routine caches the rfp baselines and returns status
 *   depending upon whether the baselines requirements are fulfilled.
 */
PRIVATE LWORD rfp_fct_baseline_chan_sts ( WORD reqd_baseline, WORD chan )
    {
    WORD  hd;
    WORD  chan_baseline;
    LWORD sts = STS_OK;

    // Turn off baseline checking if 0x8000 flag is set.
    DEBUG_LB_( return sts; );
    
    // First get the current baseline on this channel.
    hd = get_current_head();
    chan_baseline = get_current_tm_baseline ( hd, "rfp", chan );

    // Now make sure the reqd baseline is less than or equal to the actual baseline.
    if ( (NO_BASELINE_ENTRY == chan_baseline) ||
         (reqd_baseline > chan_baseline) )
        {
        switch (reqd_baseline)
            {
            case 0: sts = RFP_BASELINE_0_HW_REQD; break;
            case 1: sts = RFP_BASELINE_1_HW_REQD; break;
            case 2: sts = RFP_BASELINE_2_HW_REQD; break;
            case 3: sts = RFP_BASELINE_3_HW_REQD; break;
            case 4: sts = RFP_BASELINE_4_HW_REQD; break;
            case 5: sts = RFP_BASELINE_5_HW_REQD; break;
            default: return RFP_SW_FAULT;
            }
        }
    else sts = STS_OK;

    return sts;
    }

// This is used for status page, and for information for the sim.
RFP_STATUS global_status_buf;
EXPORT RFP_PORT_LIST port_list;
EXPORT RFP_PORT_LIST port_list2;


PRIVATE BOOL local_fault_ck ( LWORD sts, WORD *ap_sts, INT line_no, TEXT *filenm = (TEXT *)__FILE__)
    {
    // Keep compiler happy
    INT junk; TEXT *junk2; junk = line_no; junk2 = filenm;
    BOOL faulted;

    if ( STS_OK != sts )
        {
        *ap_sts  = ABORT_AP;
        rfp_set_fault(sts);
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

PRIVATE WORD pin_to_ipin(WORD pin_num, WORD * ipin)
    {
    PINMAP_STRUCT *pinmap_ptr;
  
    DBX_BEGIN("pin_to_ipin");

    if(cur_active_head == NO_HEAD) 
        {
        rfp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();     
        return ABORT_AP;
        }
    pinmap_ptr = &pinmap[cur_active_head-1];
    
    if ((!pinmap_ptr->data) ||
        (pin_num >= pinmap_ptr->n_pins) ||
        (evRFP >= pinmap_ptr->n_instrs))
        {
        rfp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();     
        return ABORT_AP;
        }

    *ipin=(pinmap_ptr->pin_instr_to_ipin_array + pinmap_ptr->n_instrs * pin_num)[evRFP];
    if(*ipin >=pinmap_ptr->n_pins)
        {
        rfp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();     
        return ABORT_AP;
        }
    DBX_END();
    return CONT_AP;

}
PRIVATE WORD ipin_to_port(WORD ipin, LWORD site, WORD * port)
    {
    PINMAP_STRUCT *pinmap_ptr;
    
    DBX_BEGIN("pin_to_ipin");
    
    pinmap_ptr = &pinmap[cur_active_head-1];
    *port=(pinmap_ptr->ipin_site_to_chan_array + pinmap_ptr->n_sites * ipin)[site];

    DBX_END();
    return CONT_AP;
}
PRIVATE WORD pin_to_port_list(WORD pin_num, WORD index)
    {
    WORD ipin, port, site;
    APK_RET_TYPE retval=CONT_AP;

    DBX_BEGIN("pin_to_port_list");

    retval=pin_to_ipin(pin_num, &ipin);
    if( (ABORT_AP == retval) || (is_pinmap_null_or_err(ipin)) )
        {
        DEBUG_(printf ("Error line %d file %s\n",__LINE__, __FILE__) );
        rfp_set_fault(RFP_INVALID_PIN_DATA);
        DBX_END();
        return ABORT_AP;
        }
    for(site = 0; site <pinmap[cur_active_head-1].n_sites; site++)
        {
        if(active_sites[(cur_active_head - 1)] & (1<<site))//Site active
            {
            retval=ipin_to_port(ipin, site, &port);
            if((retval==ABORT_AP) ||
               is_pinmap_null_or_err(port) ||
               (port == 0)|| (port > RFP_MAX_PORTS))
                {
                DEBUG_(printf ("Error line %d file %s\n",__LINE__, __FILE__) );
                rfp_set_fault(RFP_INVALID_PIN_DATA);
                DBX_END();
                return ABORT_AP;
                }
            else
                port_list.ports[index++]=port;
            }
        }

    port_list.length = index;
    
    DBX_END();
    return CONT_AP;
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


/*-h-   EXPORT APK_RET_TYPE rfp_set_ptrs()
 ******************************************************************************
 *
 *   Replaces ptrs_routine in tm_tbox (see rfp_main)
 *
 *   Called from reinitialize in tm_tbox when REINITIALIZE cookies
 *     sent. This is caused by prog unload.
 *
 *   Called from clear_all_alarm_fault in TM_TBOX
 *
     RJN-Not sure what we should do with it, if anything??
 *.............................................................................
 */                                                                                       
EXPORT VOID rfp_set_ptrs(void)
    {
    DBX_BEGIN("rfp_set_ptrs");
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
        rfp_set_fault(RFP_MEMORY_ERROR);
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

/*-h- EXPORT APK_RET_TYPE rfp_gate(VOID) 
 * 
 *   AP_PTR ->[ WORD ] gate on or off
 */
EXPORT APK_RET_TYPE rfp_gate(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_GATE_MODES  gate_sts;

    DBX_BEGIN("rfp_gate");

    gate_sts = (RFP_GATE_MODES)AP_WORD();
    if(gate_sts & RFP_GATE_LIST)
        {
        gate_sts = (RFP_GATE_MODES)(gate_sts & ~RFP_GATE_LIST); //turn off list bit
        for(WORD x=0; x<port_list.length; x++)
            {
            sts = rfp_tm->gate_src_port ( port_list.ports[x], gate_sts );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
    else //Gate them all off
        {
        for(WORD x=1; x<= RFP_MAX_PORTS; x++)
            {
            sts = rfp_tm->gate_src_port (x, gate_sts );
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

    rfp_tm->init_hw_for_inventory();
    
    DBX_END();
    return CONT_AP;
    }


/*-h- EXPORT APK_RET_TYPE rfp_get_inventory(VOID) 
 * 
 * FUNCTION PKT FORMAT:
 *   OP  [ RFP_GET_INVENTORY ]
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
EXPORT APK_RET_TYPE rfp_get_inventory(VOID)
    {
    LWORD sts              = STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    RFP_STATUS     local_sts;
    RFP_GEN_STATUS *gen_sts = NULL;
    WORD       i;
    DBX_BEGIN("rfp_get_inventory");

    sts = rfp_tm->get_status ( &local_sts );

    if ( STS_OK == sts )
        {
        /* Send back number of gen */
        ANS_LEN(0);                // reset ans_loc
        ANS_WORD((RFP_TOTAL_GEN));    // return the number of gens
        *ans_loc += sizeof(WORD);
        
        /* Now send info for each gen */
        for ( i = 0; i < NUM_RF_GEN; i++ )
            {
            gen_sts = &(local_sts.gen_status[i]);
            ANS_WORD((gen_sts->gen_model));  // return the gen model
            *ans_loc += sizeof(WORD);  
            ANS_LWORD((gen_sts->serial_no)); // return the serial number
            *ans_loc += sizeof(LWORD); 
            }

        /* Now send info for each clock gen */
        for ( i = 0; i < NUM_CLK_GEN; i++ )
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

/*-h- EXPORT APK_RET_TYPE rfp_ltx_only_set_resbw(VOID) 
 * 
 *   AP_PTR ->[ WORD ] resbw val to set
 * 
 */
EXPORT APK_RET_TYPE rfp_ltx_only_set_resbw(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    RESBW_MODE resbw;
    DBX_BEGIN("rfp_ltx_only_set_resbw");

    resbw = (RESBW_MODE)AP_WORD();
    sts = rfp_tm->ltx_only_set_resbw ( resbw );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_save_chan_list(VOID) 
 * 
 *   OPCODE = RFP_SAVE_CHAN_LIST
 *
 *  Saves the current channel list to the backup list.
 */
EXPORT APK_RET_TYPE rfp_save_chan_list(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    DBX_BEGIN("rfp_save_chan_list");

    port_list2 = port_list;
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_set_oneport_vector(VOID) 
 *
 *   OPCODE = RFP_SET_ONEPORT_VECT
 *   AP_PTR ->[ WORD    ]  Resbw value
 *            [ FLOAT   ]  level
 *            [ DOUBLE  ]  frequency
 *            [ WORD    ]  flags
 */
EXPORT APK_RET_TYPE rfp_set_oneport_vector(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    DBX_BEGIN("rfp_set_oneport_vector");
    WORD  reqd_baseline = 3;

    RESBW_MODE    resbw      = (RESBW_MODE) AP_WORD();
    FLOAT         level      = AP_FLOAT();
    DOUBLE        freq       = AP_DOUBLE();
    RFP_VOLTS_DBM level_flag = (RFP_VOLTS_DBM) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    if ( STS_OK == sts ) sts = rfp_tm->set_oneport_vector( resbw, level, freq, level_flag );

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_twoport_vector(VOID) 
 * 
 *   OPCODE = RFP_SET_TWOPORT_VECT
 *   AP_PTR ->[ WORD    ]  Resbw value
 *            [ FLOAT   ]  level    
 *            [ WORD    ]  dut gain units
 *            [ FLOAT   ]  dut gain level
 *            [ DOUBLE  ]  frequency
 *            [ WORD    ]  flags  
 */
EXPORT APK_RET_TYPE rfp_set_twoport_vector(VOID)
    {
    LWORD          sts      =STS_OK; 
    APK_RET_TYPE  retval    = CONT_AP;
    WORD          reqd_baseline = 3;
    DBX_BEGIN("rfp_set_twoport_vector");

    RESBW_MODE    resbw          = (RESBW_MODE) AP_WORD();
    FLOAT         level          = AP_FLOAT();
    RFP_VOLTS_DBM dut_gain_units = (RFP_VOLTS_DBM) AP_WORD();
    FLOAT         dut_gain       = AP_FLOAT();
    DOUBLE        freq           = AP_DOUBLE();
    RFP_VOLTS_DBM level_flag     = (RFP_VOLTS_DBM) AP_WORD();

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    if ( STS_OK == sts ) sts = rfp_tm->set_twoport_vector(
                                   resbw, level, dut_gain_units, dut_gain, freq, level_flag );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfp_meas_oneport_vector(VOID) 
 * 
 *   OPCODE = RFP_MEAS_ONEPORT_VECT
 *   AP_PTR ->[ WORD   ]  RFP_ONEPORT_VECT_MEAS type
 *            [ WORD   ]  flags        
 *            [ LWORD  ]  option ( avg )
 */
EXPORT APK_RET_TYPE rfp_meas_oneport_vector(VOID)
    {
    LWORD sts              = STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    LWORD        num_meas  = 1;
    FLOAT        result[2];
    WORD         data_pts;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_oneport_vector");
#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfp_tm->get_status(&global_status_buf);
#endif

    RFP_ONEPORT_VECT_MEAS meas_type = (RFP_ONEPORT_VECT_MEAS) AP_WORD();
    RFP_MEASURE_FLAGS flags = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
 
    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
         
        if((port_list.length == 0) || (port_list.length >1))
            {
            sts=RFP_INVALID_PORT_DATA;
            }
        else
            {
            sts = rfp_tm->meas_oneport_vector ( port_list.ports[0], flags, meas_type,
                                            num_meas, (FLOAT *)result );
            }

        if ( RFP_STANDING_WAVE_RATIO == meas_type ) data_pts = 1;
        else                                        data_pts = 2;
        
        if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
            { 
            if ( STS_OK == sts ) 
                {
                if (RFP_STANDING_WAVE_RATIO == meas_type)
                    {
                    m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE;
                    m_local_measure[hd][local_var_num].data.float_local = result[0]; 
                    }
                else
                    {
                    m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_ARRAY_2;
                    for ( LWORD i = 0; i < data_pts; i++ )
                        {
                        m_local_measure[hd][local_var_num].data.array_2_local[i] = result[i];
                        }
                    }               
                }
            }

        else /*not local, requires answer */
            {
            if ( STS_OK != sts )   // If we have a bad status, send back nothing
                {
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            else  // send back the data
                {        
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    ANS_FLOAT( result[i] );        // return the data
                    }
                ++ans_req;        // signal the tc we are ready with reply
                }
            }  
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_twoport_vector(VOID) 
 * 
 *   OPCODE = RFP_MEAS_TWOPORT_VECT
 *   AP_PTR ->[ LWORD  ]  calc_type;
 *            [ WORD   ]  flags        
 *            [ LWORD  ]  option ( avg )
 */
EXPORT APK_RET_TYPE rfp_meas_twoport_vector(VOID)
    {
    LWORD             sts      =STS_OK; 
    APK_RET_TYPE      retval    = CONT_AP;
    LWORD             num_meas  = 1;
    RFP_LEVEL_CALCS   calc_type;
    RFP_MEASURE_FLAGS flags;
    FLOAT             result[2][2][2];
    WORD              data_pts = sizeof(result)/sizeof(result[0][0][0]);
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_twoport_vector");

#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfp_tm->get_status(&global_status_buf);
#endif

    // Gotta get the calc, flags and the number of measurements
    calc_type = (RFP_LEVEL_CALCS)AP_LWORD();
    flags = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
 
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();  

    if((port_list.length == 0) || (port_list.length >1))
        {
        sts=RFP_INVALID_PORT_DATA;
        }
    else if ((port_list2.length == 0) || (port_list2.length >1))
        {
        sts=RFP_INVALID_PORT_DATA;
        }
    else 
        {
        sts = rfp_tm->meas_twoport_vector ( port_list.ports[0], port_list2.ports[0],
                                            flags, calc_type,
                                            num_meas, result );
        }

    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_ARRAY_2x2x2;
            for ( LWORD i = 0; i < 2; i++ )
                {   
                for ( LWORD j = 0; j < 2; j++ )
                    {
                    for ( LWORD k = 0; k < 2; k++ )
                        {
                        m_local_measure[hd][local_var_num].data.array_2_2_2_local[i][j][k] = result[i][j][k];
                        }
                    }   
                }   
            }               
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )   // If we have a bad status, send back nothing
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
            for ( LWORD i = 0; i < 2; i++ )
                {   
                for ( LWORD j = 0; j < 2; j++ )
                    {
                    for ( LWORD k = 0; k < 2; k++ )
                        {
                        ANS_FLOAT( result[i][j][k] );        // return the data
                        }
                    }
                }
            ++ans_req;        // signal the tc we are ready with reply
            }
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_ltx_only_gate(VOID) 
 * 
 *   AP_PTR ->[ WORD ] gate on or off
 */
EXPORT APK_RET_TYPE rfp_ltx_only_gate(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_GATE_MODES  gate_sts;

    DBX_BEGIN("rfp_gate");

    gate_sts = (RFP_GATE_MODES)AP_WORD();
    if(gate_sts & RFP_GATE_LIST)
        {
        gate_sts = (RFP_GATE_MODES)(gate_sts & ~RFP_GATE_LIST); //turn off list bit
        for(WORD x=0; x<port_list.length; x++)
            {
            sts = rfp_tm->gate_ltx_only_src_port ( port_list.ports[x], gate_sts );
            if(local_fault_ck ( sts, &retval, __LINE__ ))
                break;
            }
        }
    else //Gate them all off
        {
        for(WORD x=1; x<= RFP_MAX_PORTS; x++)
            {
            sts = rfp_tm->gate_ltx_only_src_port (x, gate_sts );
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
    RFP_CALFACTOR_TAB caltab;
    HEAD_ID_TYPE save_active_head;
    LWORD sts = STS_OK;

    save_active_head = cur_active_head;
    cur_active_head  = hd;

    caltab = (RFP_CALFACTOR_TAB)get_rfp_str_to_CALFACTOR_TAB( cal_name );
    if (NO_ENTRY == caltab)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_CALFACTOR_NAME );
        }
    else
        {
        sts = rfp_tm->clear_calfactors( caltab );
        }
    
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
    RFP_CALFACTOR_TAB caltab;     /* All Calfactors */
    HEAD_ID_TYPE save_active_head;
    LWORD sts = STS_OK;

    save_active_head = cur_active_head;
    cur_active_head  = hd;
    
    caltab = (RFP_CALFACTOR_TAB)get_rfp_str_to_CALFACTOR_TAB( cal_name );
    if (NO_ENTRY == caltab)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_CALFACTOR_NAME );
        }
    else
        {
        sts = rfp_dir_cal_add_calfactor( caltab, num_data_typ, data_type, factor );
        }
        
    cur_active_head = save_active_head;
    return sts;
    }

/*-h- LWORD rfp_dir_cal_add_calfactor( RFP_CALFACTOR_TAB caltab, WORD num_data_typ, LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *factor ) 
 * 
 *       num_data_typ - The number of data types in the cal
 *       *data_type   - The data types that are sent up
 *       *factor      - The calfactors that of the above data type
 *       caltab       - The caltab to add calfactors to
 *
 *  Adds a calfactor to the driver from directed cal
 */
LWORD rfp_dir_cal_add_calfactor( RFP_CALFACTOR_TAB caltab, WORD num_data_typ,
                                 LCOUNT *data_type, DIR_CAL_CALFACTOR_DATA_PT *factor )
    {
    LWORD sts = STS_OK;
    FLOAT             calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    WORD              srcpath;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFP_TONE_TYPE     tone_type;  /* Vector Only */
    WORD              i;
    WORD              num_data_types;
    LCOUNT           *data_typ_ptr;
    /*                              port     path     freq       calfactor */
    LCOUNT  scalar_data_arr[]   = { TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT };

    /*                              port     measpath srcpath  tone     err_term  freq      cf_real   cf_imag */
    LCOUNT  oneport_data_arr[]  = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };

    /*                              portmeas portsrc  measpath srcpath  tone     err_term  freq      cf_real   cf_imag */
    LCOUNT  twoport_data_arr[]  = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };

    if ( IS_SCALAR_PATH(caltab) )
        {
        num_data_types = sizeof(scalar_data_arr)/sizeof(LCOUNT);
        data_typ_ptr   = scalar_data_arr;
        }
    else if ( IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        if ( IS_TWOPORT_PATH(caltab) )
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
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_CALFACTOR_NAME );
        return sts;
        }
            
    /* Check to make sure we have the right number of params */
    if (num_data_types != num_data_typ)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_NUM_CALFACTOR_PARAMS );
        return sts;
        }
    
    /* Check to make sure each param is of the correct data type */
    for (i = 0; i < num_data_typ; i++)
        {
        if (data_typ_ptr[i] != data_type[i])
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_TYPE_CALFACTOR_PARAM );
            return sts;
            }
        }
    
    /* If we are here, then we have good data to add */
    if ( IS_SCALAR_PATH(caltab) )
        {
        sts = rfp_tm->add_calfactor ( caltab,  factor[0].wd, factor[1].wd,
                                      factor[2].dbl, factor[3].flt );
        }
    else if ( IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        if ( IS_TWOPORT_PATH(caltab) )
            {
            calfactor[0] = factor[7].flt;
            calfactor[1] = factor[8].flt;
            measpath     = factor[2].wd ;
            srcpath      = factor[3].wd ;
            tone_type    = (RFP_TONE_TYPE)factor[4].wd ;
            sts = rfp_tm->add_twoport_calfactor( caltab, factor[0].wd, factor[1].wd,
                                                 measpath, tone_type, srcpath,
                                                 factor[5].wd, factor[6].dbl, calfactor );
            }
        else  /* Oneport */
            {
            calfactor[0] = factor[6].flt;
            calfactor[1] = factor[7].flt;
            measpath     = factor[1].wd ;
            srcpath      = factor[2].wd ;
            tone_type    = (RFP_TONE_TYPE)factor[3].wd ;
            sts = rfp_tm->add_oneport_calfactor( caltab, factor[0].wd,
                                                 measpath, tone_type, srcpath,
                                                 factor[4].wd, factor[5].dbl, calfactor );
            }
        }
    
    return sts;
    }

/*-h- EXPORT APK_RET_TYPE rfp_clear_cals(VOID) 
 * 
 *   AP_PTR ->[ WORD ] cal table to clear
 */
EXPORT APK_RET_TYPE rfp_clear_cals(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    DBX_BEGIN("rfp_clear_cals");
    sts = rfp_tm->clear_calfactors( (RFP_CALFACTOR_TAB)AP_WORD() );
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_add_gen_calfactor(VOID) 
 * 
 *    AP_PTR ->[ WORD   ]  Which generator
 *             [ WORD   ]  Which generator mode
 *             [ DOUBLE ]  Which gen output level
 *             [ FLOAT  ]  calfactor
 * 
 */
EXPORT APK_RET_TYPE rfp_add_gen_calfactor(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD gen;
    WORD mode;
    DOUBLE level;
    FLOAT  calfactor;
    
    DBX_BEGIN("rfp_add_gen_calfactor");
    gen       = AP_WORD();
    mode      = AP_WORD();
    level     = AP_DOUBLE();
    calfactor = AP_FLOAT();

    sts = rfp_tm->add_calfactor ( RFP_GEN_LEVEL_CAL, gen, mode, level, calfactor );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return (retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_read_gen_calfactor(VOID) 
 * 
 *    AP_PTR ->[ WORD   ]  Which generator
 *             [ WORD   ]  Which generator mode
 *             [ DOUBLE ]  Which gen output level
 * 
 */
EXPORT APK_RET_TYPE rfp_read_gen_calfactor(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD gen;
    WORD mode;
    DOUBLE level;
    FLOAT  calfactor;
    RFP_CALFACTOR_SOURCE calsrc;
    
    DBX_BEGIN("rfp_read_gen_calfactor");
    gen    = AP_WORD();
    calsrc = (RFP_CALFACTOR_SOURCE)AP_WORD();
    mode   = AP_WORD();
    level  = AP_DOUBLE();

    sts = rfp_tm->get_calfactor ( RFP_GEN_LEVEL_CAL, gen, mode, level,
                                  calsrc, &calfactor );
             
    local_fault_ck ( sts, &retval, __LINE__ );
    ANS_LEN(sizeof(FLOAT));
    ANS_FLOAT(calfactor);
    ++ans_req;
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return (retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_add_cals(VOID) 
 *
 *    OPCODE   [RFP_ADD_CAL] 
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ DOUBLE ]  frequency
 *             if ( IS_SCALAR_PATH(caltab) )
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
EXPORT APK_RET_TYPE rfp_add_cals(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    FLOAT             calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    RFP_CALFACTOR_TAB caltab;     /* All Calfactors */
    DOUBLE            freq;       /* All Calfactors */
    WORD              path;       /* Scalar Only */
    WORD              port;       /* Scalar & 1-port vector */
    WORD              srcpath;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFP_TONE_TYPE     tone_type;  /* Vector Only */
    WORD              err_term;   /* Vector Only */
    LWORD             junk;       /* Vector Only */
    WORD              srcport;    /* 2-Port Vector Only */
    WORD              measport;   /* 2-Port Vector Only */

    DBX_BEGIN("rfp_add_cals");

    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((port_list.length == 0) || (port_list.length >1)) sts = RFP_INVALID_PORT_DATA ;
    else if ( IS_SCALAR_PATH(caltab) )
        {
        port       = port_list.ports[0];
        path       = AP_WORD();
        calfactor[RFP_REAL_NUM] = AP_FLOAT();
        sts = rfp_tm->add_calfactor ( caltab, port, path, freq, calfactor[RFP_REAL_NUM] );
        }
    else if ( IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        measpath   = AP_WORD();
        tone_type  = (RFP_TONE_TYPE)AP_LWORD();
        srcpath    = AP_WORD();
        err_term   = AP_WORD();
        junk       = AP_LWORD();
        calfactor[RFP_REAL_NUM] = VD_FLOAT();
        calfactor[RFP_IMAG_NUM] = VD_FLOAT();

        if ( IS_TWOPORT_PATH(caltab) )
            {
            measport  = port_list.ports[0];
            srcport   = port_list2.ports[0]; 
            sts = rfp_tm->add_twoport_calfactor ( caltab, measport, srcport, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calfactor );
            }
        else /* Oneport */
            {
            port  = port_list.ports[0];
            sts = rfp_tm->add_oneport_calfactor ( caltab, port, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calfactor );
            }
       }
    else  sts = RFP_BAD_CALFACTOR_TYPE;
            
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_add_cals_embedded(VOID) 
 *
 *    OPCODE   [RFP_ADD_CAL_EMBEDDED] 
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
EXPORT APK_RET_TYPE rfp_add_cals_embedded(VOID)
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    FLOAT             calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    FLOAT             calfactor_emb[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM] = {{0.0,0.0},{0.0,0.0},{0.0,0.0},{0.0,0.0}}; /* dB */
    RFP_CALFACTOR_TAB caltab;     /* All Calfactors */
    DOUBLE            freq;       /* All Calfactors */
    WORD              srcpath=RFP_VECTOR_SRCPATH;    /* Vector Only */
    WORD              measpath;   /* Vector Only */
    RFP_TONE_TYPE     tone_type=RFP_ONETONE;  /* Vector Only */
    WORD              err_term;   /* Vector Only */
    LWORD             junk;       /* Vector Only */
    WORD              port = 0;   /* 1-Port Vector Only */
    WORD              srcport =0; /* 2-Port Vector Only */
    WORD              measport=0; /* 2-Port Vector Only */
    WORD              emb_flag;   /* flag measpath */
    WORD              twotone_flag = 0 ;   /* flag 1= twotone */
    WORD              path;
    WORD              start = 0;
    WORD              finish = 0;
    
    DBX_BEGIN("rfp_add_cals_embedded");

    caltab   = (RFP_CALFACTOR_TAB)AP_WORD();
    if (RFP_SRC_TO_DUT  == caltab) twotone_flag = AP_WORD();
    
    emb_flag = AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((port_list.length == 0) || (port_list.length >1)) sts = RFP_INVALID_PORT_DATA ;
    else if ( IS_USER_VECTOR_CALTAB(caltab) ) /* VECTOR CALFACTOR */
        {
        if (IS_USER_TWOPORT_CALTAB(caltab))
            {
            srcport  = port_list2.ports[0];
            measport = port_list.ports[0];
            }
        else  port = port_list.ports[0];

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
        for (err_term = RFP_04_S11; err_term <= RFP_04_S22; err_term++)
            {
            calfactor_emb[err_term][RFP_REAL_NUM] = VD_FLOAT();
            calfactor_emb[err_term][RFP_IMAG_NUM] = VD_FLOAT();
            }  

        /* Do all measure rfpaths */
        for (measpath = start; measpath <= finish; measpath++)
            {                        
            for (err_term = RFP_04_S11; err_term <= RFP_04_S22; err_term++)
                {       
                calfactor[RFP_REAL_NUM]= calfactor_emb[err_term][RFP_REAL_NUM];
                calfactor[RFP_IMAG_NUM]= calfactor_emb[err_term][RFP_IMAG_NUM];
                if (IS_USER_TWOPORT_CALTAB(caltab))
                    {
                    sts = rfp_tm->add_twoport_calfactor ( caltab, measport, srcport, measpath,
                                                          tone_type, srcpath, err_term+1,
                                                          freq, calfactor );
                    }
                else
                    {
                    sts = rfp_tm->add_oneport_calfactor ( caltab, port, measpath,
                                                          tone_type, srcpath, err_term+1,
                                                          freq, calfactor );
                    }
                }      
            }
            
        }                    
    else if (IS_USER_SCALAR_CALTAB(caltab))
        // Source or Measure user caltabs
        {
        port = port_list.ports[0];
        if ( emb_flag ) /* All paths */
            {
            start  = 0;
            if (RFP_SRC_TO_DUT  == caltab)
                {
                if (1 == twotone_flag)
                    {
                    finish  = (NUM_RFP_SRC_TWOTONE_PATHS - 1);
                    finish += RFP_SRC_TO_DUT_TWOTONE_INCR;
                    start   = RFP_SRC_TO_DUT_TWOTONE_INCR;
                    }
                else  finish = (NUM_RFP_SRC_PATHS - 1);
                }
            else if (RFP_DUT_TO_MEAS == caltab)  finish = (NUM_MEAS_GAIN_SUBPATHS - 1);
            }
        else  // If the path is specified, use it for the start and finish
            {
            if ((RFP_SRC_TO_DUT == caltab) && (1 == twotone_flag) )
                {
                start    = AP_WORD() + RFP_SRC_TO_DUT_TWOTONE_INCR;
                finish   = start;
                }
            else
                {
                start    = AP_WORD();
                finish   = start;
                }
            }
        
        calfactor[RFP_REAL_NUM] = AP_FLOAT();
        for (path = start; path <= finish; path++)
            {
            sts = rfp_tm->add_calfactor ( caltab, port, path, freq, calfactor[RFP_REAL_NUM] );
            }
        }
    else  sts = RFP_BAD_CALFACTOR_TYPE;
            
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_prepare_cals(VOID) 
 * 
 *   Nothin' but opcode, baby!
 */
EXPORT APK_RET_TYPE rfp_prepare_cals(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfp_prepare_cals");
    sts = rfp_tm->prepare_calfactors();
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_enable_cal_mode(VOID) 
 * 
 * 
 */
EXPORT APK_RET_TYPE rfp_enable_cal_mode(VOID)
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfp_enable_cal_mode");
    sts = rfp_tm->enable_cal_mode(get_current_head());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_nop(VOID) 
 * 
 *   This routine is used to block on the previous statement from Cadence
 */
EXPORT APK_RET_TYPE rfp_nop(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    DBX_BEGIN("rfp_nop");
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_read_err_buf(VOID) 
 * 
 *       Returns the contents of the global error buffer
 * 
 */
EXPORT APK_RET_TYPE rfp_read_err_buf(VOID)
    {
    DBX_BEGIN("read_err_buf");
    BYTE len;
    TEXT local_err_buf[RFP_ERR_BUF_SZ];

    /* First, copy the error buffer to the local buf */
    strncpy(local_err_buf, global_err_buf, RFP_ERR_BUF_SZ);
    local_err_buf[RFP_ERR_BUF_SZ - 1] = '\0';  /* Ensure null termination for strlen */
    len = (BYTE)strlen(local_err_buf);
    
    /* Push the total data size */
    ANS_LEN( sizeof (BYTE) +  sizeof (BYTE) + len );

    /* Push the len and maxlen */
    ANS_BYTE(RFP_ERR_BUF_SZ - 1);
    ANS_BYTE(len);

    /* Now push the data */
    strcpy((TEXT *)ans_ptr.b, local_err_buf);
    ans_req++;      /* Note that an answer was requested */

    DBX_END();
    return (CONT_AP);
    }

/*-h- EXPORT APK_RET_TYPE rfp_read_status(VOID) 
 * 
 *   read_status fills in and returns the status display info for the RFP.     :
 *   OPCODE = RFP_RD_STATUS  
 * 
 */
EXPORT APK_RET_TYPE rfp_read_status(VOID)
    {
    LWORD sts              =STS_OK; 
    RFP_STATUS	*s = &global_status_buf; 
    WORD i;
    WORD hd;

    DBX_BEGIN("read_status");

    hd = get_current_head();

    for (i = 0; i<NUM_RF_GEN; i++)  global_status_buf.gen_status[i].is_valid  = FALSE;
    
    ANS_LEN(sizeof(RFP_STATUS));
    s = (RFP_STATUS *) ans_ptr.b;

    /* First clear the status struct and get the TM status */
    sts = rfp_tm->get_status(s);
    if (sts != STS_OK )     /* no active head/status to report */
        rfp_memcpy((BYTE *)s, (BYTE *)&global_status_buf, sizeof(RFP_STATUS));
    
    /* Now get the baseline status */
    for ( i = 0; i < RFP_MAX_PORTS; i++ )
        {
        s->rfp_baselines[i] = get_current_tm_baseline ( hd, "rfp", i+1 );
        }
    
    ans_req++;      /* Note that an answer was requested */

    DBX_END();
    return (CONT_AP);
    }
/*-h-   EXPORT APK_RET_TYPE rfp_reset()
 *
 *  Disconnect all the RFP connections.
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_RESET ]                                                 :
 :  AP_PTR  -> [<WORD>] = Type reset; rfp, generator, or all                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_reset()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    RFP_RESET_TYPE type;

    DBX_BEGIN("rfp_reset");

    type = (RFP_RESET_TYPE)AP_WORD();

    sts = rfp_tm->reset_rfp(type);
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_lo_src()
 *
 *  Wrapper for "enable rfp lo to source" statement 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_ENABLE_LO_SRC ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_lo_src()
    {
    LWORD sts           =STS_OK; 
    RFP_STATUS     local_sts;
    APK_RET_TYPE retval = CONT_AP;


    DBX_BEGIN("rfp_lo_src");

    sts = rfp_tm->get_status ( &local_sts );
    if (STS_OK == sts)
        {
        // If there is no auxgen, then we can't use the lo as aux because
        // the cal needs the auxgen to calibrate the aux paths.  If there
        // were no calfactors, setting an aux_lo to a level/freq would fault
        // anyway, but this is a more informative message.
        if (RF_GEN_ABSENT != local_sts.gen_status[AUX_GEN].gen_model)
            {
            sts=rfp_tm->enable_lo(USE_AS_SOURCE);
            }
        else   sts = RFP_CANT_SRC_LO_WITHOUT_AUX;
        }
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_lo_meas()
 *
 *  Wrapper for "enable rfp lo to measure" statement 
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_ENABLE_LO_MEAS ]                                         :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_lo_meas()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;

    DBX_BEGIN("rfp_lo_meas");

    sts=rfp_tm->enable_lo(USE_AS_MEASURE);
    
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_port_wd()
 *
 *  Wrapper to process a port number passed as a word. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_PORT_WD ]                                                 :
 :  AP_PTR->   [ port num   ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_wd ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    DBX_BEGIN("rfp_port_wd");
    
    port_list.length   = 1;
    port_list.ports[0] = AP_WORD();
    if(port_list.ports[0] <=0 || port_list.ports[0] > RFP_MAX_PORTS)
        {
        DEBUG_(printf("### Bad Port Number (%d) specified\n",port_list.ports[0]));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        } 
    DEBUG_(printf("length=%d port=%d retval=%d\n",port_list.length,
                  port_list.ports[0],retval));
    DBX_END();

    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_port_set()
 *
 *  Wrapper to process a set of port numbers. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PORT_SET                                        :
 :  AP_PTR  -> [set length  ]                                                 :
 :  ANS_PTR -> [set word    ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_set ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD set_data, set_length, x, mask, index;

    DBX_BEGIN("rfp_port_set");
    
    set_length = AP_WORD();
    set_data   = AP_WORD();

    if((set_length == 0) || (set_length > RFP_MAX_PORTS) ||
       (set_data == 0))
        {
        DEBUG_(printf("### NULL Port set or Port set to large specified\n"));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        }
    else
        {           
        for(x=0, mask=1, index = 0; x < RFP_MAX_PORTS; x++, mask <<=1)
            {
            if(set_data & mask)
                port_list.ports[index++] = x+1;
            }
        port_list.length =index; 
        }

    DEBUG_(printf("setLength=%d setData=%x port length=%d ports:\n",set_length, set_data, port_list.length));
    for(x=0; x < port_list.length; x++)
        DEBUG_(printf("%d\n",port_list.ports[x]));
        
    DBX_END();
    return(retval);}

/*-h-   EXPORT APK_RET_TYPE rfp_port_list_c()
 *
 *  Wrapper to process a list of port numbers passed as constants. Updates port_list
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PORT_LIST_C]                                    :
 :  AP_PTR  -> [<word>] no_lements                                              
 :             [<word>] elem #1                                             :
 :             [<word>]   .   
 :             [<word>] elem #n     
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_port_list_c ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD list_length, x;

    DBX_BEGIN("rfp_port_list_c");
    
    list_length = AP_WORD();

    if((list_length == 0) || (list_length > RFP_MAX_PORTS))
        {
        DEBUG_(printf("### NULL Port list or Port list to large specified\n"));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        }
    else
        {           
        port_list.length =list_length; 
        for(x=0; x < list_length; x++)
            {        
            port_list.ports[x] = AP_WORD();
            if((port_list.ports[x] <=0) || (port_list.ports[x] >
                                            RFP_MAX_PORTS))
                {
                DEBUG_(printf("### Bad Port Number (%d) specified\n",port_list.ports[x]));
                sts = RFP_INVALID_PORT_DATA;
                local_fault_ck ( sts, &retval, __LINE__ );
                port_list.length   = 0;
                port_list.ports[0] = 0;
                }
            }
        }

    DEBUG_(printf("list_length=%d ports:\n",list_length))
        ;
    for(x=0; x < port_list.length; x++)
        DEBUG_(printf("%d\n",port_list.ports[x]));
        
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_port_list_v()
 *
 *  Wrapper to process a list of port numbers passed as VD data. Updates port_list.
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PORT_LIST_V  ]                                                 :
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
EXPORT APK_RET_TYPE rfp_port_list_v ()
    {
    LWORD sts              =STS_OK; 
    APK_RET_TYPE retval = CONT_AP;
    
    WORD list_length, x;
    
    DBX_BEGIN("rfp_port_list_v");
    x           = AP_WORD();/* pop off dummies */
    x           = AP_WORD();
    list_length = VD_WORD();

    if((list_length == 0) || (list_length > RFP_MAX_PORTS))
        {
        DEBUG_(printf("### NULL Port list or Port list to large specified\n"));
        sts = RFP_INVALID_PORT_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        port_list.length   = 0;
        port_list.ports[0] = 0;
        }
    else
        {           
        port_list.length =list_length; 
        for(x=0; x < list_length; x++)
            {
            port_list.ports[x] = VD_WORD();
            if((port_list.ports[x] <=0) || (port_list.ports[x] >
                                            RFP_MAX_PORTS))
                {
                DEBUG_(printf("### Bad Port Number (%d) specified\n",port_list.ports[x]));
                sts = RFP_INVALID_PORT_DATA;
                local_fault_ck ( sts, &retval, __LINE__ );
                port_list.length   = 0;
                port_list.ports[0] = 0;
                }
            }
            
        }

    DEBUG_(printf("list_length=%d ports:\n",list_length));
    for(x=0; x < port_list.length; x++)
        DEBUG_(printf("%d\n",port_list.ports[x]));
        
    DBX_END();
    return(retval);

    return(0);}

/*-h-   EXPORT APK_RET_TYPE rfp_pin()
 *
 *  Calls pin_to_port to convert pin number into list of RFP ports.
 *  List of ports is stored in port_list.ports[]
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PIN]                                                 :
 :  AP_PTR  -> [<word>]Pin Number                                             :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_pin ()
    {
    WORD retval = CONT_AP;
    WORD pin_num;
    LWORD        sts = STS_OK;

    DBX_BEGIN("rfp_pin");
    
    pin_num = AP_WORD();
    retval = pin_to_port_list(pin_num, 0);
    if(!port_list.length)
        {
        sts = RFP_INVALID_PIN_DATA;
        local_fault_ck ( sts, &retval, __LINE__ );
        }
    
    if(retval==CONT_AP)
        {
        DEBUG_NF(WORD x);
        DEBUG_(printf("Pin is: %d : ",pin_num));
        DEBUG_(printf("Ports are: "));
        DEBUG_(for(x=0; x < port_list.length; x++) printf("%d, ",port_list.ports[x]));
        DEBUG_(printf("\n"));
        }

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_pin_list_c()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_PIN_LIST_C]                                                 :
 :  AP_PTR  -> [<word>] no_elements                                                 :
 :             [<word>] Pin #1
 :             [<word>]   .
 :             [<word>] Pin #n                                                               :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_pin_list_c ()
    {
    LWORD        sts = STS_OK;
    APK_RET_TYPE retval = CONT_AP;
    WORD list_length;
    WORD x;

    DBX_BEGIN("rfp_pin_list_c");

    list_length = AP_WORD();

    if(list_length == 0)
        {
        DEBUG_(printf("### NULL Pin list specified\n"));
        local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
        }
    else
        {
        port_list.length=0;//Used as starting index into port_list.ports[]
                           // in pin_to_port_list()
        while(list_length--)
            {        
            if((retval=pin_to_port_list(AP_WORD(), port_list.length)) == ABORT_AP)
                break;
            }
        }

    if(retval==CONT_AP)//Check for valid RFP ports
        {
         if((port_list.length <=0) || (port_list.length > RFP_MAX_PORTS))
             {
             DEBUG_(printf("### No Ports or too many ports specified\n"));
             sts = RFP_INVALID_PIN_DATA;
             }
         else
             {
             for(x = 0; x<port_list.length; x++)
                 {
                 if((port_list.ports[x] == 0) || port_list.ports[x] > RFP_MAX_PORTS)
                     {
                     DEBUG_(printf("### Illegal port numberspecified %d\n",port_list.ports[x]));
                     sts = RFP_INVALID_PIN_DATA;
                     break;
                     }
                 }
            }
        if ( STS_OK != sts ) local_fault_ck ( sts, &retval, __LINE__ );
        }

    if(retval==CONT_AP)
        {
        DEBUG_(printf("Pin list len: %d : ",list_length));
        DEBUG_(printf("Ports are: "));
        DEBUG_(for(x=0; x < port_list.length; x++) printf("%d, ",port_list.ports[x]));
        DEBUG_(printf("\n"));
        }
        

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_pin_list_v ()
 *
 *  
 :                                                                            :
 :             [RFP_PORT_LIST_V  ]                                                 :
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
EXPORT APK_RET_TYPE rfp_pin_list_v ()
    {
    APK_RET_TYPE retval = CONT_AP;
    WORD list_length;
    WORD x;

    DBX_BEGIN("rfp_pin_list_v");

    x           = AP_WORD();/* pop off dummies */
    x           = AP_WORD();
    list_length = VD_WORD();

    if(list_length == 0)
        {
        DEBUG_(printf("### NULL Pin list specified\n"));
        local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
        }
    else
        {
        port_list.length=0;//Used as starting index into port_list.ports[]
                           // in pin_to_port_list()
        while(list_length--)
            {        
            if((retval=pin_to_port_list(VD_WORD(), port_list.length)) == ABORT_AP)
                break;
            }
        }

    if(retval==CONT_AP)//Check for valid RFP ports
        {
         if((port_list.length <=0) || (port_list.length > RFP_MAX_PORTS))
             {
             DEBUG_(printf("### No Ports or too many ports specified\n"));
             local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
             }
         else
             { 
             for(x = 0; x<port_list.length; x++)
                 {
                 if((port_list.ports[x] == 0) || port_list.ports[x] > RFP_MAX_PORTS)
                     {
                     DEBUG_(printf("### Illegal port numberspecified %d\n",port_list.ports[x]));
                     local_fault_ck (RFP_INVALID_PIN_DATA, &retval, __LINE__ );
                     break;
                     }
                 }
            }
        }

    if(retval==CONT_AP)
        {
        DEBUG_(printf("Pin list len: %d : ",list_length));
        DEBUG_(printf("Ports are: "));
        DEBUG_(for(x=0; x < port_list.length; x++) printf("%d, ",port_list.ports[x]));
        DEBUG_(printf("\n"));
        }
        
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process
 *    'wait for rfp to settle [timeout of <fexpr> [status into <bool>] ]'
 *
 */
EXPORT APK_RET_TYPE rfp_wait ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    BOOL is_settled = FALSE;
    FLOAT timeout = 300.0;  /* limit of 300 sec */
    RFP_MISC_FLAGS flags;

    DBX_BEGIN("rfp_wait");

    flags = (RFP_MISC_FLAGS)AP_WORD();
    if ( flags & FL_TIMEOUT_SPECIFIED ) timeout = AP_FLOAT();
    
    sts = rfp_tm->wait_to_settle ( timeout, &is_settled );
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

EXPORT APK_RET_TYPE rfp_settled ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    BOOL is_settled = FALSE;
    
    DBX_BEGIN("rfp_settled");
    sts = rfp_tm->get_settle_status ( &is_settled );

    /* Return the settle status */
    ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
    ANS_WORD ( (WORD)is_settled );
    ++ans_req;                 // signal the tc we are ready with reply
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_connect_src()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_CONN_SRC ]                                                 :
 :  AP_PTR  -> [ options     ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_connect_src ()
    {
    LWORD sts              =STS_OK; 
    WORD   retval = CONT_AP;
    RFP_CONN_SRC_OPTIONS options;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfp_connect_src");
    options = (RFP_CONN_SRC_OPTIONS)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    for(WORD x=0; x<port_list.length; x++)
        {
        if ( STS_OK == sts ) sts = rfp_tm->conn_source(options, port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }

    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_connect_meas()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_CONN_MEAS ]                                                 :
 :  AP_PTR  -> [ options      ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_connect_meas ()
    {
    LWORD sts              =STS_OK; 
    WORD  retval = CONT_AP;
    RFP_CONN_MEAS_OPTIONS options;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfp_connect_meas");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    options = (RFP_CONN_MEAS_OPTIONS)AP_WORD();
    for(WORD x=0; x<port_list.length; x++)
        {
        if ( STS_OK == sts ) sts = rfp_tm->conn_meas(options, port_list.ports[0]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
    
    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }



/*-h-   EXPORT APK_RET_TYPE rfp_disconnect_all ()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_DISCONNECT_ALL  ]                                                 :
 :  AP_PTR  -> [ options           ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_disconnect_all()
    {
    LWORD sts              =STS_OK; 
    WORD x, retval =CONT_AP; ;
    RFP_CONNECT_TYPE option;
    
    DBX_BEGIN("rfp_disconnect_all");
    option =(RFP_CONNECT_TYPE) AP_WORD();

    for(x=0; x < RFP_MAX_PORTS; x++)
        {
        sts = rfp_tm->disconnect(option, x+1);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
        
    
    DEBUG_(printf("option=%d\n",option));
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE  rfp_disconnect_ports ()
 *
 *  
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_DISCONNECT_PORTS  ]                                                 :
 :  AP_PTR  -> [options            ]                                                 :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_disconnect_ports ()
    {
    LWORD sts              =STS_OK; 
    WORD x,  retval=CONT_AP ;
    RFP_CONNECT_TYPE options;

    DBX_BEGIN("rfp_disconnect_ports");
    options = (RFP_CONNECT_TYPE) AP_WORD();

    for(x=0; x < port_list.length; x++)
        {
        sts = rfp_tm->disconnect(options, port_list.ports[x]);
        if(local_fault_ck ( sts, &retval, __LINE__ ))
            break;
        }
        
    
    DEBUG_(printf("option=%d\n",options));
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_src_phase( VOID ) 
 * 
 *  Wrapper to process set rfp N source output phase <unit> to <fexpr> [on aux gen[erator]]
 *
 :                                                                            :
 :             [RFP_SET_SRC_PHASE ]                                                 :
 :  AP_PTR->   [ <float>  ] -- phase
 :             [ <WORD>   ] -- phase units (deg/rad)
 :             [ <WORD>   ] -- gen (any,rf,aux)
 * 
 */
EXPORT APK_RET_TYPE rfp_set_src_phase( VOID )
    {
    LWORD sts =STS_OK; 
    WORD  retval=CONT_AP ;
    RFP_ANGLE_UNITS units;
    SHORT_GEN_TYPE  gen_type;
    FLOAT           phase;
    
    DBX_BEGIN("rfp_set_src_phase");
    phase    = AP_FLOAT();
    units    = (RFP_ANGLE_UNITS) AP_WORD();
    gen_type = (SHORT_GEN_TYPE)  AP_WORD();

    sts = rfp_tm->set_src_phase(gen_type, units, phase);
    local_fault_ck ( sts, &retval, __LINE__ ) ;

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_fast()
 *
 *  Wrapper to process (set rfp <port> source to fast range) syntax
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_FAST ]                                                 :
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
EXPORT APK_RET_TYPE rfp_set_src_fast ( VOID )
    {
    WORD retval = CONT_AP;
    LWORD sts = STS_OK;
    FLOAT max, min;
    RFP_RANGE_MODE mode;
    RFP_VOLTS_DBM  max_flag, min_flag;
    WORD          reqd_baseline = 2;
    
    DBX_BEGIN("rfp_set_src_fast");

    mode     = (RFP_RANGE_MODE) AP_WORD();
    max      = AP_FLOAT();
    max_flag = (RFP_VOLTS_DBM) AP_WORD();
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    
    if ( NO_ENTRY == max_flag )
        {
        // Tell the tm fast mode to use l1 and l2 defaults
        if ( STS_OK == sts ) sts = rfp_tm->fast_mode(NO, NO, mode,0.0,0.0,0.0,0.0);
        }
    else 
        {
        // Defaults for l2 params 
        min      = AP_FLOAT();
        min_flag = (RFP_VOLTS_DBM) AP_WORD();
        if      ( RFP_DBM   == max_flag ) max = max; // Do nothing
        else if ( RFP_VOLTS == max_flag ) max = voltsToDbm ( max );
        else
            {
            if ( STS_OK == sts ) sts = RFP_SW_FAULT;
            local_fault_ck ( sts, &retval, __LINE__ );
            return retval;
            }
        
        if      ( RFP_DBM   == min_flag ) min = min; // Do nothing
        else if ( RFP_VOLTS == min_flag ) min = voltsToDbm ( min );
        else
            {
            if ( STS_OK == sts ) sts = RFP_SW_FAULT;
            local_fault_ck ( sts, &retval, __LINE__ );
            return retval;
            }
        // Tell the tm fast mode to use specified l1, but use l2 default
        if ( STS_OK == sts ) sts = rfp_tm->fast_mode(YES, NO, mode,max,0.0,min,0.0);
        }
    local_fault_ck ( sts, &retval, __LINE__ );
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_fast_tt()
 *
 *  Wrapper to process (set rfp <port> source to fast range) syntax
 *       with two tone specified.
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_FAST_TT ]                                                 :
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

EXPORT APK_RET_TYPE rfp_set_src_fast_tt ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    RFP_RANGE_MODE gen_flag;
    RFP_VOLTS_DBM max_flag, min_flag;
    FLOAT max, min, max_l2, min_l2;
    WORD  reqd_baseline = 2;
    
    DBX_BEGIN("rfp_set_src_fast_tt");

    gen_flag = (RFP_RANGE_MODE) AP_WORD(); 
    max      = AP_FLOAT();
    max_flag = (RFP_VOLTS_DBM) AP_WORD();
    max_l2   = AP_FLOAT(); 
    min      = AP_FLOAT();
    min_flag = (RFP_VOLTS_DBM) AP_WORD();
    min_l2   = AP_FLOAT();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if      ( RFP_DBM   == max_flag ) max = max; // Do nothing
    else if ( RFP_VOLTS == max_flag )
        {
        max    = voltsToDbm ( max    );
        max_l2 = voltsToDbm ( max_l2 );
        }
    else
        {
        if ( STS_OK == sts ) sts = RFP_SW_FAULT;
        local_fault_ck ( sts, &retval, __LINE__ );
        return retval;
        }
        
    if      ( RFP_DBM   == min_flag ) min = min; // Do nothing
    else if ( RFP_VOLTS == min_flag )
        {
        min    = voltsToDbm ( min    );
        min_l2 = voltsToDbm ( min_l2 );
        }
    else
        {
        if ( STS_OK == sts ) sts = RFP_SW_FAULT;
        local_fault_ck ( sts, &retval, __LINE__ );
        return retval;
        }

    // Tell tm fast mode to use specified l2 and l1
    if ( STS_OK == sts ) sts = rfp_tm->fast_mode(YES,YES,gen_flag,max,max_l2,min,min_l2);
    local_fault_ck ( sts, &retval, __LINE__ );
     
    
    DEBUG_(printf("Gen Flag =%x max_flags=%x Max_level=%.7f Max_l2=%.7f",
                  gen_flag, max_flag, max, max_l2));
    DEBUG_(printf(" Min_flags=%x Min level=%.7f Min l2=%.7f\n",
                  min_flag, min, min_l2));
      
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_std ()
 *
 *  Wrapper to process set rfp <word_set_list> source to standard range
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_STD  ]                                                 :
 :   No arguments                                                                         :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_std ()
    {
    LWORD sts = STS_OK;
    WORD retval     = CONT_AP;
    RFP_VOLTS_DBM x =RFP_VOLTS; /* To keep compiler happy*/ 
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfp_set_src_std");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->standard_mode(NO, NO, x, 0, 0);
    local_fault_ck ( sts, &retval, __LINE__ );
       

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_std_max()
 *
 *  Wrapper to process set rfp <word_set_list> source to standard range
 *       with max parameter
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_STD_MAX ]                                                 :
 :  AP_PTR->   [ <float> ] --Max level                                                              :
 :             [ <word>  ] --Flags(dbm or volts)
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_std_max ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max;
    RFP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
        
    DBX_BEGIN("rfp_set_src_std_max");

    max   = AP_FLOAT();
    flags = (RFP_VOLTS_DBM) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts=rfp_tm->standard_mode(YES, NO, flags, max, 0);
    local_fault_ck ( sts, &retval, __LINE__ );
        

    DEBUG_(printf("Flags=%x Max=%.7f\n",flags,max));
      
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_std_tt()
 *
 *  Wrapper to process set rfp <word_set_list> source to standard range
 *       with max parameter and F2 parameter
 *
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_STD_TT ]                                                 :
 :   AP_PTR->  [ <float> ] --Max level
 :             [ <word>  ] --Flags(dbm or volts)
 :             [ <float> ] --l2 level                                                                  :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_std_tt ()
    {
    LWORD sts = STS_OK; 
    WORD retval = CONT_AP;
    FLOAT max, l2;
    RFP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    
    
    DBX_BEGIN("rfp_set_src_std_tt");
    max   = AP_FLOAT();
    flags = (RFP_VOLTS_DBM) AP_WORD();
    l2    =AP_FLOAT(); 
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->standard_mode(YES, YES, flags, max, l2);
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DEBUG_(printf("Flags=%x Max=%.7f L2=%.7f\n",flags,max,l2));
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_gen()
 *
 *  Wrapper to process "set rfp <port> source to level <fexpr> freq.........
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_GEN]                                                 :
 :  AP_PTR->   [ <float>  ] --max level                                              :
 :             [ <word>   ] --max level flag (dbm or volts)
 :             [ <double> ] --freq
 :           
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_src_gen ()
    {
    WORD retval = CONT_AP;
    LWORD sts = STS_OK;
    FLOAT max;
    DOUBLE freq;
    RFP_VOLTS_DBM flags;
    WORD          reqd_baseline = 0;
    
    DBX_BEGIN("rfp_set_src_gen");

    max   = AP_FLOAT();
    flags = (RFP_VOLTS_DBM) AP_WORD();
    freq  = AP_DOUBLE(); 
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->src_lev_freq(flags, NO,NO, max, 0, freq,0);
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_src_gen_tt()
 *
 *  Wrapper to process "set rfp <port> source to level <fexpr> freq...
 *         if two tone specified (f2)
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_SRC_GEN_TT]                                                 :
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

EXPORT APK_RET_TYPE rfp_set_src_gen_tt ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    WORD f2_flag;
    FLOAT max, max_l2;
    DOUBLE freq, freq_f2;
    RFP_VOLTS_DBM level_flag;
    WORD          reqd_baseline = 0;
     
    DBX_BEGIN("rfp_set_src_gen_tt");
    max        = AP_FLOAT();
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    max_l2     = AP_FLOAT(); 
    freq       = AP_DOUBLE();
    f2_flag    = AP_WORD(); 
    freq_f2    = AP_DOUBLE();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

     if ( STS_OK == sts ) sts = rfp_tm->src_lev_freq(level_flag,(f2_flag == RFP_F2_IS_FREQ),
                                   (f2_flag==RFP_F2_IS_OFFSET), max, max_l2, freq,
                                   freq_f2);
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

EXPORT APK_RET_TYPE rfp_shift_src ()
    {
     
    WORD retval = ABORT_AP;//Not implemented

    DBX_BEGIN("rfp_shift_src");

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

EXPORT APK_RET_TYPE rfp_shift_src_tt ()
    {
    
    WORD retval = ABORT_AP;//Not implemented

    DBX_BEGIN("rfp_shift_src_tt");

    DBX_END();
    return(retval);
    }

    
/*-h-   PRIVATE APK_RET_TYPE generic_meas_mode_set (RFP_MEASURE_MODE  meas_mode)
 *
 *  Wrapper to process "set rfp <port> measure to ......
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
PRIVATE APK_RET_TYPE generic_meas_mode_set (RFP_MEASURE_MODE  meas_mode)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max_level;
    DOUBLE freq;
    RESBW_MODE resbw;
    RFP_VOLTS_DBM level_flag;
    RFP_ATTEN_PATH_MODE mode_flag;
    WORD          reqd_baseline = 0;

    DBX_BEGIN("generic_meas_mode_set");

    resbw      = (RESBW_MODE) AP_WORD();
    max_level  = AP_FLOAT();
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
    mode_flag  = (RFP_ATTEN_PATH_MODE) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->set_digitizer_meas(resbw, level_flag, max_level, freq,
                                                          mode_flag, MEAS_SCALAR, meas_mode );
    local_fault_ck ( sts, &retval, __LINE__ );
        
    DEBUG_(printf("resbw=%x Max=%.7f level_flag=%x freq =%.7f mode_flag=%x\n",
                  resbw, max_level, level_flag, freq, mode_flag));

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_scal()
 *
 *  Wrapper to process "set rfp <port> measure to scalar......
 :    opcode->         [RFP_SET_MEAS_SCAL ]                                                 :
 */
EXPORT APK_RET_TYPE rfp_set_meas_scal ()
    {
    return ( generic_meas_mode_set ( MM_SCALAR  ) );
    }


/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_freq()
 *
 *  Wrapper to process "set rfp <port> measure to frequency......
 *
 ..............................................................................
 :                                                                            :
 :     opcode->             [RFP_SET_MEAS_FREQ ]                                                 :
 *
 */

EXPORT APK_RET_TYPE rfp_set_meas_freq ()
    {
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_meas_freq");

    retval = generic_meas_mode_set ( MM_FREQUENCY );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_phase_noise(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_MEAS_PHASE_NOISE ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_meas_phase_noise(VOID)
    {
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_meas_phase_noise");

    retval = generic_meas_mode_set ( MM_PHASE_NOISE );
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_noise()
 *
 *  Wrapper to process "set rfp <port> measure to noise.....
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_MEAS_NOISE ]                                          :
 :  AP_PTR->   [ <WORD>   ] --option (figure or factor)                       :
 :             [ <FLOAT>  ] --dut level         RFP_VOLTS or  RFP_DBM         :
 :             [ <WORD>   ] --dut level flag (dbm or volts)                   :
 :             [ <DOUBLE> ] --frequency                                       :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_set_meas_noise ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT dut_level;
    DOUBLE freq;
    RFP_NOISE_CALCS option;
    RFP_VOLTS_DBM level_flag;
    WORD  reqd_baseline = 2;
    
    DBX_BEGIN("rfp_set_meas_noise");
    option     = (RFP_NOISE_CALCS) AP_WORD();
    dut_level  = AP_FLOAT(); 
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
     
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    
    if ( STS_OK == sts ) sts = rfp_tm->set_noise_meas(option, level_flag, dut_level, freq);
    local_fault_ck ( sts, &retval, __LINE__ );
     
    DEBUG_(printf("option=%x Max=%.7f level_flag=%x freq =%.7f\n",
                  option, dut_level, level_flag, freq));

    DBX_END();
    return(retval);

    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_meas_wbif()
 *
 *  Wrapper to process  "set rfp <port> measure to wbif.
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_SET_MEAS_SCAL ]                                                 :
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
EXPORT APK_RET_TYPE rfp_set_meas_wbif  ()
    {
    WORD retval = rfp_set_meas_wbif_all ( MM_WBIF );
    return retval;
    }

APK_RET_TYPE rfp_set_meas_wbif_all(RFP_MEASURE_MODE wbif_mode)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    FLOAT max_level;
    DOUBLE freq, lo_freq;
    WBIF_IF_SPEC lo_if_flag;
    RFP_VOLTS_DBM level_flag;
    RFP_ATTEN_PATH_MODE mode_flag;
    WORD          reqd_baseline = 0;
    
    
    DBX_BEGIN("rfp_set_meas_wbif");
    lo_if_flag      = (WBIF_IF_SPEC) AP_WORD();
    lo_freq   = AP_DOUBLE();
    max_level = AP_FLOAT();
    level_flag = (RFP_VOLTS_DBM) AP_WORD();
    freq       = AP_DOUBLE();
    mode_flag  = (RFP_ATTEN_PATH_MODE) AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->set_wbif_meas(lo_if_flag, lo_freq, level_flag, max_level,
                                                     freq, mode_flag, wbif_mode);
    local_fault_ck ( sts, &retval, __LINE__ );
        
    
    DEBUG_(printf("lo/if_flag=%x lo_Freq=%.7f Max=%.7f level_flag=%x freq =%.7f mode_flag=%x\n",
                  lo_if_flag, lo_freq, max_level, level_flag, freq, mode_flag));


    DBX_END();
    return(retval);
    }
 
/*-h-   EXPORT APK_RET_TYPE rfp_read_wbif_gain()
 *
 *  Wrapper to process "read rfp 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_READ_WBIF_GAIN ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_read_wbif_gain ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK;
    FLOAT path_gain = 0.0;
    WORD  reqd_baseline = 3;
    
    DBX_BEGIN("rfp_read_wbif_gain");

    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->get_wbif_path_gain ( &path_gain ); 
    
    // Send back level regardless of the status to not hang.
    ANS_LEN(0);                // reset ans_loc
    ANS_FLOAT((path_gain));    // return the level
    *ans_loc += sizeof(FLOAT); // return the number of bytes
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_read_wbif_gain()
 ..............................................................................
 :                                                                            :
 :             [RFP_GET_WBIF_OUTPUT_LEVEL ]                                                 :
 :  AP_PTR->   [LWORD ]  volts or dbm                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_wbif_output_level (VOID)
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK;
    FLOAT max_output_level = 0.0;
    WORD  reqd_baseline = 3;
    RFP_VOLTS_DBM units;
    
    DBX_BEGIN("rfp_get_wbif_output_level");

    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    units = (RFP_VOLTS_DBM)AP_LWORD();
    if ( STS_OK == sts ) sts = rfp_tm->get_wbif_output_level ( units, &max_output_level ); 
    
    // Send back level regardless of the status to not hang.
    ANS_LEN(0);                      // reset ans_loc
    ANS_FLOAT((max_output_level));   // return the level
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
PRIVATE APK_RET_TYPE rfp_meas_mode ( RFP_MEASURE_MODE mode )
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_MEASURE_FLAGS flags;
    RFP_LEVEL_CALCS   calc = RFP_NUM_LEVEL_CALCS;
    FLOAT  level = 0;
    LWORD  num_meas = 1;
    WORD hd = get_current_head()-1;
    DBX_BEGIN("rfp_meas_mode");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif
  
    flags = (RFP_MEASURE_FLAGS)AP_WORD();
   
    if      (flags & FL_SCALAR_LEVEL    )  calc = RFP_LEVEL;
    else if (flags & FL_SCALAR_DBMLEVEL )  calc = RFP_DBMLEVEL;
    else if (flags & FL_SCALAR_WATTS    )  calc = RFP_WATTLEVEL;
    else if (flags & FL_SCALAR_RMS      )  calc = RFP_TOTAL_RMS;
    else if (flags & FL_SCALAR_RMS_DBM  )  calc = RFP_TOTAL_RMS_DBM;
    else if (flags & FL_SCALAR_RMS_WATTS)  calc = RFP_TOTAL_RMS_WATTS;
    else    sts = RFP_SW_FAULT;
  

    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
  
    // Gotta get the number of measurements or number of points
    if      ( flags & FL_AVERAGE      )   num_meas = AP_LWORD();
   
    if((port_list.length == 0) || (port_list.length >1))
        sts=RFP_INVALID_PORT_DATA;
     
    if ( STS_OK == sts )
        {
        sts = rfp_tm->meas_scalar ( mode, calc, &level, num_meas, 1 );
        }
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE;    
            m_local_measure[hd][local_var_num].data.float_local = level;      
            }
        }
    else /*not local, requires answer */
        {
        // Send back level regardless of the status.
        ANS_LEN(0);                // reset ans_loc
        ANS_FLOAT((level));        // return the level
        *ans_loc += sizeof(FLOAT); // return the number of bytes
        ++ans_req;        // signal the tc we are ready with reply    
        }

    local_fault_ck ( sts, &retval, __LINE__ );      
    DBX_END();
    return(retval);
    }
    

/*-h- EXPORT APK_RET_TYPE rfp_meas_scalar() 
 *
 * opcode -> RFP_MEAS_SCALAR
 *
 */
EXPORT APK_RET_TYPE rfp_meas_scalar()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_mode ( MM_SCALAR );
    return retval;
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_noise_scalar() 
 * 
 * opcode -> RFP_MEAS_NOISE_SCAL
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_noise_scalar()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_mode ( MM_NOISE );
    return retval;
    }

/*-h-   EXPORT APK_RET_TYPE rfp_meas_phase_noise_scalar(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_MEAS_PHASE_NOISE_SCAL ]                                        :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_meas_phase_noise_scalar(VOID)
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_mode ( MM_PHASE_NOISE );
    return retval;
    }


/*
 ..............................................................................
 :                                                                            :
 :             [ RFP_GET_SCALAR_PHASE  ]                                      :
 :  AP_PTR->   [ [WORD]                ] flags                                :
 :             [                  ]                                           :
 :                                                                            :
 :............................................................................:
 */
 EXPORT APK_RET_TYPE rfp_get_scalar_phase()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    BOOL  units_degrees = TRUE;
    FLOAT phase;     
    RFP_MEASURE_FLAGS flags;
    WORD hd = get_current_head()-1;
    
    DBX_BEGIN("rfp_get_scalar_phase");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    flags = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE_1 )  local_var_num_1 = AP_LWORD()-1; /*Pop second var*/
         
    if      (flags & FL_RADIANS  )     units_degrees = FALSE;
    else if (flags & FL_DEGREES  )     units_degrees = TRUE;
    else    sts = RFP_SW_FAULT;
      
    if ( STS_OK == sts )
        {
        sts = rfp_tm->get_scalar_phase ( &phase, units_degrees );
        }
  
    if  (flags & FL_LOCAL_MEASURE_1)/*if local, store results into local variables */ 
        { 
        if ( STS_OK == sts ) 
            {
            m_local_measure[hd][local_var_num_1].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
            m_local_measure[hd][local_var_num_1].data.float_local = phase;
            }
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                // reset ans_loc
            ANS_FLOAT((phase));        // return the phase
            *ans_loc += sizeof(FLOAT); // return the number of bytes
            ++ans_req;        // signal the tc we are ready with reply
            }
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
PRIVATE APK_RET_TYPE rfp_meas_scal_spec_mode (RFP_MEASURE_MODE mode)
    {
    WORD retval = CONT_AP;
    LWORD sts              =STS_OK; 
    RFP_MEASURE_FLAGS flags;
    RFP_LEVEL_CALCS   calc = RFP_NUM_LEVEL_CALCS;
    LWORD  data_pts;
    LWORD  num_meas = 1;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_scal_spec_mode");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    flags = (RFP_MEASURE_FLAGS)AP_WORD();
    if      (flags & FL_SPECTRUM       )  calc = RFP_SPECTRUM;
    else if (flags & FL_MAG_SPEC       )  calc = RFP_MAG_SPECTRUM;
    else if (flags & FL_DBM_MAG_SPEC   )  calc = RFP_DBM_MAG_SPECTRUM;
    else if (flags & FL_WATTS_MAG_SPEC )  calc = RFP_WATTS_MAG_SPECTRUM;
    else   sts = RFP_SW_FAULT;


    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
   
    // Gotta get the number of measurements or number of points
    if   ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
   
    if((port_list.length == 0) || (port_list.length >1))
        sts=RFP_INVALID_PORT_DATA;
    
    if ( STS_OK == sts )
        {
        sts = rfp_tm->meas_spectrum ( mode, calc, glbl_bigass_buf, &data_pts, num_meas, 1 );
        }
    
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts )
            {   
            m_local_measure[hd][local_var_num].data.lword_local = data_pts;
            m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_ARRAY;
            /* las spectrum data is stored in glbl_bigass buf ltx_internal_use_only */
            }                      
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
            for ( LWORD i = 0; i < data_pts; i++ )
                {
                ANS_FLOAT( glbl_bigass_buf[i] );        // return the data
                }
            ++ans_req;        // signal the tc we are ready with reply
            }
        }

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_scal_spec () 
 * 
 :      opcode ->         [ RFP_MEAS_SCALAR_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_scal_spec ()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_scal_spec_mode ( MM_SCALAR );
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_meas_noise_spec () 
 * 
 :       opcode ->      [ RFP_MEAS_NOISE_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_noise_spec ()
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_scal_spec_mode ( MM_NOISE );
    return(retval);
    }

/*  EXPORT APK_RET_TYPE rfp_meas_phase_noise_spec(VOID)
 :       opcode ->      [ RFP_MEAS_NOISE_SPEC  ]     :
 * 
 */
EXPORT APK_RET_TYPE rfp_meas_phase_noise_spec(VOID)
    {
    WORD retval = CONT_AP;
    retval = rfp_meas_scal_spec_mode ( MM_PHASE_NOISE );
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_GET_TIME_DOM ]                                                 :
 :  AP_PTR->   [<WORD> ] flags
 :             [<LWORD>] optional #data points                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_get_time_domain ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_MEASURE_FLAGS flags;
    LWORD  num_pts = 0;
    RFP_VOLTS_DBM units = (RFP_VOLTS_DBM)NO_ENTRY;
    
    DBX_BEGIN("rfp_get_time_domain");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif
    
    num_pts = AP_LWORD();
    if ( RFP_MAX_IO_FLOATS < num_pts ) sts = RFP_TOO_MANY_DATA_PTS_REQUESTED;
    else if((port_list.length == 0) || (port_list.length >1)) sts=RFP_INVALID_PORT_DATA;
    else      //    if ( STS_OK == sts )
        {
        flags = (RFP_MEASURE_FLAGS)AP_WORD();
    
        // if requested, send back the time_domain data as volts or dbm
        if      ( flags & FL_TD_LEVEL    ) units = RFP_VOLTS;
        else if ( flags & FL_TD_DBMLEVEL ) units = RFP_DBM;
        else if ( flags & FL_TD_WATTLEVEL) units = RFP_WATTS;
        else    sts = RFP_SW_FAULT;
        }
    
    if ( STS_OK == sts ) sts = rfp_tm->get_last_time_domain_data (units, glbl_bigass_buf, num_pts );
        
    if ( STS_OK == sts )
        {
        ANS_LEN(0);                // reset ans_loc
        for ( LWORD i = 0; i < num_pts; i++ )
            {
            ANS_FLOAT((glbl_bigass_buf[i]));
            }
        *ans_loc += num_pts * sizeof(FLOAT);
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

/*-h-   EXPORT APK_RET_TYPE ()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_MEAS_RAW ]                                                 :
 :  AP_PTR->   [<WORD> ] flags
 :             [<LWORD>] optional #data points                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_meas_raw ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_MEASURE_FLAGS flags;
    LWORD points=0;
    WORD i;
    LWORD sample_num;
    LWORD *data = NULL;
    
    DBX_BEGIN("rfp_meas_raw");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    flags = (RFP_MEASURE_FLAGS)AP_WORD();
    if(flags & FL_RAW_POINTS)          points = AP_LWORD();

    data = new ( LWORD [RFP_MAX_SAMPLES] );
    if ( NULL == data )
        {
        sts = RFP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }
    sts   = rfp_tm->ltx_only_get_measure_raw_data ( &sample_num, data );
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
    
    if ( NULL != data ) delete[] data;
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
 :             [RFP_READ_LOCAL_VAR]                                                 :
 :  AP_PTR->   [<WORD>] RFP_AP_LOCAL_DATA_TYPES
 :             [<LWORD>] local variable #                                                               :
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_read_local_var ()
    {
    WORD retval = CONT_AP;
    LWORD sts   = STS_OK; 
    RFP_AP_LOCAL_DATA_TYPES local_type;
    WORD data_pts;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_read_local_var");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    local_type = (RFP_AP_LOCAL_DATA_TYPES)AP_WORD();
    local_var_num = AP_LWORD()-1;
    if (local_var_num >= RFP_MAX_LOCAL_MEASURE_VARS)         
        {
        sts = RFP_INVALID_LCL_MEAS_VAR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }  
    
    switch (local_type)
        {
        case RFP_LOCAL_FLOAT_TYPE : 

             
            if (RFP_LOCAL_FLOAT_TYPE == m_local_measure[hd][local_var_num].local_data_type)
                {
                ANS_LEN(0);                // reset ans_loc
                ANS_FLOAT (( m_local_measure[hd][local_var_num].data.float_local));
                *ans_loc += sizeof(FLOAT);
                ++ans_req;                 // signal the tc we are ready with reply
                }
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }

            break;
        case RFP_LOCAL_DOUBLE_TYPE: 

            if (RFP_LOCAL_DOUBLE_TYPE == m_local_measure[hd][local_var_num].local_data_type)
                {
                ANS_LEN(0);                // reset ans_loc
                ANS_DOUBLE (( m_local_measure[hd][local_var_num].data.double_local));
                *ans_loc += sizeof(DOUBLE);
                ++ans_req;                 // signal the tc we are ready with reply
                }
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            break;
  
        case RFP_LOCAL_ARRAY:

            if (RFP_LOCAL_ARRAY == m_local_measure[hd][local_var_num].local_data_type)
                { 
                data_pts =  m_local_measure[hd][local_var_num].data.lword_local; 
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
             
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    ANS_FLOAT(glbl_bigass_buf[i] ); // return the data
                    }

                ++ans_req;        // signal the tc we are ready with reply
                }  
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            break;
        case RFP_LOCAL_ARRAY_2:
             
            if (RFP_LOCAL_ARRAY_2 == m_local_measure[hd][local_var_num].local_data_type)
                {  
                data_pts = 2;                           
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
                for ( LWORD i = 0; i < data_pts; i++ )
                    {
                    ANS_FLOAT(m_local_measure[hd][local_var_num].data.array_2_local[i] ); // return the data
                    }
                ++ans_req;        // signal the tc we are ready with reply
                }  
            else
                { 
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }
            break;
        case RFP_LOCAL_ARRAY_2x2x2:
            if (RFP_LOCAL_ARRAY_2x2x2 == m_local_measure[hd][local_var_num].local_data_type)
                {
                data_pts = sizeof(m_local_measure[hd][local_var_num].data.array_2_2_2_local)/sizeof(m_local_measure[hd][local_var_num].data.array_2_2_2_local[0][0][0]);
                ANS_LEN( (data_pts * sizeof(FLOAT)) ); // set the data length
                for ( LWORD i = 0; i < 2; i++ )
                    {
                    for ( LWORD j = 0; j < 2; j++ )
                        {
                        for ( LWORD k = 0; k < 2; k++ )
                            {
                            ANS_FLOAT( m_local_measure[hd][local_var_num].data.array_2_2_2_local[i][j][k] );  // return the data
                            }
                        }
                    }
                ++ans_req;        // signal the tc we are ready with reply

                }
            else
                {
                sts = RFP_LOCAL_DATA_MISMATCH;
                ANS_LEN(0);                // reset ans_loc
                ++ans_req;                 // signal the tc we are ready with reply
                }

            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            break;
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

EXPORT APK_RET_TYPE rfp_meas_scal_spec_td ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_meas_scal_spec_td");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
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
EXPORT APK_RET_TYPE rfp_meas_scal_noise ()
    {
    LWORD sts    = STS_OK;
    RFP_MEASURE_FLAGS flags;
    RFP_NOISE_CALCS   calc = RFP_NOISE_FIGURE;
    LWORD  num_meas = 1;
    FLOAT  level;
    WORD  retval = CONT_AP;
    WORD hd = get_current_head()-1;

    DBX_BEGIN("rfp_meas_scal_noise");
    
#ifdef SIM
    // If we are in the sim, get a global status for the simulated fifo
    rfp_tm->get_status(&global_status_buf);
#endif
  
    flags    = (RFP_MEASURE_FLAGS)AP_WORD();

    if ( flags & FL_LOCAL_MEASURE) local_var_num = AP_LWORD()-1;
     
    if ( STS_OK == sts )
        {
        if      (flags & FL_NOISE_FIGURE )  calc = RFP_NOISE_FIGURE;
        else if (flags & FL_NOISE_FACTOR )  calc = RFP_NOISE_FACTOR;
        else    sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        }

    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();
  
    if((port_list.length == 0) || (port_list.length >1))
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_INVALID_PORT_DATA );
        }
    
    if ( STS_OK == sts )  
        {
        sts = rfp_tm->meas_noise ( calc, &level, num_meas, 1 );
        }
  
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
            m_local_measure[hd][local_var_num].data.float_local = level;
            }
        }
    else /*not local, requires answer */
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                // reset ans_loc
            ANS_FLOAT((level));        // return the level
            *ans_loc += sizeof(FLOAT); // return the number of bytes
            ++ans_req;        // signal the tc we are ready with reply
            }
       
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

EXPORT APK_RET_TYPE rfp_meas_scal_noise_td ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_meas_scal_noise_td");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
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
EXPORT APK_RET_TYPE rfp_meas_scal_freq ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_MEASURE_FLAGS flags;
    LWORD  num_meas = 1;
    DOUBLE freq;
    WORD hd = get_current_head()-1;
    
    DBX_BEGIN("rfp_meas_scal_freq");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    flags    = (RFP_MEASURE_FLAGS)AP_WORD();
    /* If local measurent,get local variable # to store into */
    if ( flags & FL_LOCAL_MEASURE)  local_var_num = AP_LWORD()-1;
    
    if ( flags & FL_LOCAL_MEASURE_1 ) 
        {         
        local_var_num_1 = AP_LWORD()-1;
        gbl_second_measure =  TRUE;
        }
         
    // Gotta get the number of measurements or number of points
    if ( flags & FL_AVERAGE )   num_meas = AP_LWORD();

    if((port_list.length == 0) || (port_list.length >1))
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_INVALID_PORT_DATA );
        }
   
    if ( STS_OK == sts )  
        {
        sts = rfp_tm->meas_freq ( &freq, num_meas, 1 ); 
        }
 
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_DOUBLE_TYPE ;
            m_local_measure[hd][local_var_num].data.double_local = freq;
            }
        }
    else /*not local, requires answer */
        {
     
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                 // reset ans_loc
            ANS_DOUBLE((freq));         // return the freq
            *ans_loc += sizeof(DOUBLE); // return the number of bytes
            ++ans_req;                  // signal the tc we are ready with reply
            }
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
 :             [ RFP_MEAS_FREQ_LEVEL ]   opcode                                              :
 :  AP_PTR->   [ LWORD               ]   units         
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_meas_scal_freq_level ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_VOLTS_DBM units;
    FLOAT level;
    WORD hd = get_current_head()-1; 

    DBX_BEGIN("rfp_meas_scal_freq_level");
#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    units = (RFP_VOLTS_DBM)AP_LWORD();
    sts = rfp_tm->get_scalar_level(&level, units);
    if (gbl_second_measure == TRUE) /* Store local measure var #1, Don't answer*/
        {
        m_local_measure[hd][local_var_num_1].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
        m_local_measure[hd][local_var_num_1].data.float_local = level;     
        gbl_second_measure = FALSE; /* Reset 2'nd measure flag */
        }
    else 
        {
        if ( STS_OK != sts )
            {
            ANS_LEN(0);                // reset ans_loc
            ++ans_req;                 // signal the tc we are ready with reply
            }
        else  // send back the data
            {        
            ANS_LEN(0);                 // reset ans_loc
            ANS_FLOAT((level));         // return the level
            *ans_loc += sizeof(FLOAT);  // return the number of bytes
         ++ans_req;                  // signal the tc we are ready with reply
         }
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

EXPORT APK_RET_TYPE rfp_disconnect_pm ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_disconnect_pm");
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_add_cal_comment ()
 ..............................................................................
 :                                                                            :
 :             [ ]                                                            :
 :  VD_PTR->   [ LWORD[ RFP_CAL_HDR_COMMENT_BUF_SZ ] ]                        :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_add_cal_comment ()
    {
    LWORD sts    = STS_OK; 
    WORD  retval = CONT_AP;
    LWORD *comment = NULL;

    DBX_BEGIN("rfp_add_cal_comment");

    comment = new ( LWORD[RFP_CAL_HDR_COMMENT_BUF_SZ] );
    if ( NULL == comment )
        {
        sts = RFP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }
    
    AP_LWORD();  /* Pop the null off the NON-VD stack */
    for ( LWORD i = 0; i < RFP_CAL_HDR_COMMENT_BUF_SZ; i++ )
        {
        comment[i] = VD_LWORD();
        }
    sts = rfp_tm->put_cal_comment (comment);

    if ( NULL != comment ) delete[] comment;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);                     
    }

/*-h-   EXPORT APK_RET_TYPE rfp_get_cal_comment ()
 ..............................................................................
 :                                                                            :
 :             [ ]                                                 :
 :  AP_PTR->   [ ]                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_cal_comment ()
    {
    LWORD sts    = STS_OK; 
    WORD  retval = CONT_AP;
    LWORD *comment = NULL;
    
    DBX_BEGIN("rfp_get_cal_comment");

    comment = new ( LWORD[RFP_CAL_HDR_COMMENT_BUF_SZ] );
    if ( NULL == comment )
        {
        sts = RFP_MEMORY_ERROR;
        local_fault_ck ( sts, &retval, __LINE__ );
        DBX_END();
        return(retval);
        }

    sts = rfp_tm->get_cal_comment (comment);

    // You get answers whether you want them or not.
    ANS_LEN( (sizeof(LWORD) * RFP_CAL_HDR_COMMENT_BUF_SZ) );
    for ( LWORD i = 0; i < RFP_CAL_HDR_COMMENT_BUF_SZ; i++ )
        {
        ANS_LWORD(comment[i]);
        }
    ++ans_req;
    
    if ( NULL != comment ) delete[] comment;
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }



/*-h- EXPORT APK_RET_TYPE rfp_read_calpath () 
 * 
 *    AP_PTR ->[ WORD  ]      -- RFP_CAL_PATH_TYPE
 *
 *    Returns calpath
 */
EXPORT APK_RET_TYPE rfp_read_calpath ()
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;
    WORD              calpath = (WORD)NO_ENTRY;
    WORD              port;
    RFP_CAL_PATH_TYPE calpath_type;

    DBX_BEGIN("rfp_read_calpath");
    port         = port_list.ports[0];
    calpath_type = (RFP_CAL_PATH_TYPE)AP_WORD();

    // If the port list is ok, then make the call
    if ( STS_OK == sts )
        {
        if((port_list.length == 0) || (port_list.length >1))
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_INVALID_PORT_DATA);
            }
        else     sts = rfp_tm->get_calpath ( port, calpath_type, &calpath );
        }
             
    local_fault_ck ( sts, &retval, __LINE__ );
    ANS_LEN(sizeof(WORD));
    ANS_WORD( calpath );
    ++ans_req;
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_read_cal_factor()
 *
 *    OPCODE   [ RFP_READ_CAL ]
 *    AP_PTR ->[ WORD  ] what kind of caltable
 *             [ DOUBLE ]  frequency
 *             if ( IS_SCALAR_PATH(caltab) )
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
EXPORT APK_RET_TYPE rfp_read_cal_factor ()
    {
    LWORD sts =STS_OK; 
    APK_RET_TYPE retval    = CONT_AP;

    RFP_CALFACTOR_SOURCE calsrc;
    FLOAT                calfactor[NUM_RFP_COMPLEX_NUM] = {0.0,0.0}; /* dB */
    RFP_CALFACTOR_TAB    caltab;     /* All Calfactors */
    DOUBLE               freq;       /* All Calfactors */
    WORD                 path;       /* Scalar Only */
    WORD                 port;       /* Scalar & 1-port vector */
    WORD                 srcpath;    /* Vector Only */
    WORD                 measpath;   /* Vector Only */
    RFP_TONE_TYPE        tone_type;  /* Vector Only */
    WORD                 err_term;   /* Vector Only */
    WORD                 srcport;    /* 2-Port Vector Only */
    WORD                 measport;   /* 2-Port Vector Only */
    
    DBX_BEGIN("rfp_read_cal_factor");

    calsrc = (RFP_CALFACTOR_SOURCE)AP_WORD();
    caltab = (RFP_CALFACTOR_TAB)AP_WORD();
    freq   = AP_DOUBLE();

    /* Only one port is allowed at a time */
    if((port_list.length == 0) || (port_list.length >1)) sts = RFP_INVALID_PORT_DATA ;
    else if ( IS_SCALAR_PATH(caltab) )
        {
        port      = port_list.ports[0];
        path      = AP_WORD();

        sts = rfp_tm->get_calfactor ( caltab, port, path, 
                                      freq, calsrc, &calfactor[RFP_REAL_NUM] );
        }
    else if ( IS_VECTOR_PATH(caltab) ) /* VECTOR CALFACTOR */
        {
        measpath      = AP_WORD();
        tone_type     = (RFP_TONE_TYPE)AP_LWORD();
        srcpath       = AP_WORD();
        err_term      = AP_WORD();

        if ( IS_TWOPORT_PATH(caltab) )
            {
            srcport  = port_list2.ports[0];
            measport = port_list.ports[0];
            sts = rfp_tm->get_twoport_calfactor ( caltab, measport, srcport, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calsrc, calfactor );
            }
        else /* Oneport */
            {
            port  = port_list.ports[0];
            sts = rfp_tm->get_oneport_calfactor ( caltab, port, measpath,
                                                  tone_type, srcpath, err_term,
                                                  freq, calsrc, calfactor );
            }
       }
    else  sts = RFP_BAD_CALFACTOR_TYPE;

    /* Separated this out so that an answer will be returned even if an error occurs */
    if ( IS_SCALAR_PATH(caltab) )
        {
        ANS_LEN(sizeof(FLOAT));
        ANS_FLOAT(calfactor[RFP_REAL_NUM]);
        }
    else 
        {
        ANS_LEN( (2 * sizeof(FLOAT)) );
        ANS_FLOAT(calfactor[RFP_REAL_NUM]);
        ANS_FLOAT(calfactor[RFP_IMAG_NUM]);
        }
    ++ans_req;
 
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_load_cals()
 *
 *  AP_PTR ->[ WORD ] cal table to load
 */
EXPORT APK_RET_TYPE rfp_load_cals ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_load_cals");
    sts = rfp_tm->load_calfactors((RFP_CALFACTOR_TAB)AP_WORD());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_write_cals()
 *
 *  AP_PTR ->[ WORD ] cal table to write
 */
EXPORT APK_RET_TYPE rfp_write_cals ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;

    DBX_BEGIN("rfp_write_cals");

    sts = rfp_tm->write_calfactors((RFP_CALFACTOR_TAB)AP_WORD());
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_reg()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only register
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_REG]
 :  AP_PTR     [ <WORD> ] --reg_flag: Which registers
 :             [ <WORD> ] --mask_flag (does FP contain mask or not)
 :             [ <LWORD> ] --register number
 :             [ <LWORD> ] --Data
 :  (optional) [ <LWORD> ] --Mask
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_reg ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    WORD  mask_flag;
    LWORD reg, data, mask =0xffffffff ;
    RFP_SET_REGISTER_TYPE reg_flag;
    

    DBX_BEGIN("rfp_ltx_set_reg");
    reg_flag  = (RFP_SET_REGISTER_TYPE)AP_WORD();
    mask_flag = AP_WORD();
    reg       = AP_LWORD();
    data      = AP_LWORD();
    if(mask_flag==RFP_MASK_YES)
        mask = AP_LWORD();
    
    sts=rfp_tm->ltx_only_reg_write(reg_flag, reg, data, mask);
    
    DEBUG_(printf("reg_flag=%x mask_flag=%x reg=%lx data=%lx mask=%lx\n",
                  reg_flag, mask_flag, reg, data,mask));

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_clk_modulation(VOID) 
 * 
 :             [ RFP_SET_CLK_MODULATION ]            
 :  AP_PTR->   [ <WORD>   ] -- clock gen #
 :             [ <WORD>   ] -- modulation type (iq/off)
 */
EXPORT APK_RET_TYPE rfp_set_clk_modulation(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_clk_modulation");

    CLK_GEN_TYPE     clk_gen      = (CLK_GEN_TYPE) AP_WORD();
    RFP_MODULATION_TYPES mod_typ  = (RFP_MODULATION_TYPES) AP_WORD();

    sts = rfp_tm->set_clk_modulation( clk_gen, mod_typ );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h- EXPORT APK_RET_TYPE rfp_set_clk_lvl_freq(VOID); 
 * 
 :             [ RFP_SET_CLK_LVL_FREQ ]            
 :  AP_PTR->   [ WORD    ] -- clock gen #
 *             [ FLOAT   ] -- level
 *             [ DOUBLE  ] -- frequency
 *             [ WORD    ] -- flags
 * 
 */
EXPORT APK_RET_TYPE rfp_set_clk_lvl_freq(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_clk_lvl_freq");

    CLK_GEN_TYPE clk_gen        = (CLK_GEN_TYPE) AP_WORD();
    FLOAT             level     = AP_FLOAT();
    DOUBLE            freq      = AP_DOUBLE();
    RFP_VOLTS_DBM    level_flag = (RFP_VOLTS_DBM) AP_WORD();

    sts = rfp_tm->set_clk_lvl_freq( clk_gen, level, freq, level_flag );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h- EXPORT APK_RET_TYPE rfp_set_clk_pa(VOID) 
 * 
 :             [ RFP_SET_CLK_PA ]            
 :  AP_PTR->   [ <WORD>   ] -- clock gen #
 :             [ <WORD>   ] -- PA mode (on/standby)
 */
EXPORT APK_RET_TYPE rfp_set_clk_pa(VOID)
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    DBX_BEGIN("rfp_set_clk_pa");

    CLK_GEN_TYPE clk_gen = (CLK_GEN_TYPE) AP_WORD();
    RFP_PA_MODES pa_mode = (RFP_PA_MODES) AP_WORD();

    sts = rfp_tm->set_clk_pa( clk_gen, pa_mode );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_gen()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only generator
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_GEN]                                                 :
 :  AP_PTR     [ <WORD>   ] --contains generator number
 :             [ <FLOAT>  ] --level
 :             [ <WORD>   ] --Flag for level (volts or dbm)
 :             [ <DOUBLE> ] --Freq
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_gen ()
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    FLOAT level;
    DOUBLE freq;
    RF_GEN_TYPE gen_no;
    RFP_VOLTS_DBM lev_flg;
    DBX_BEGIN("rfp_ltx_set_gen");

    gen_no  = (RF_GEN_TYPE) AP_WORD();
    level   = AP_FLOAT();
    lev_flg = (RFP_VOLTS_DBM) AP_WORD();
    freq    = AP_DOUBLE();

    sts = rfp_tm->ltx_only_gen_set(gen_no,lev_flg, level, freq); 
    DEBUG_(printf("gen#=%x level=%.7f lev_flg=%x freq=%.7f\n",
                  gen_no, level, lev_flg, freq));

    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_path()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only path
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_PATH]                                                 :
 *  AP_PTR     [<WORD>] Type 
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

EXPORT APK_RET_TYPE rfp_ltx_set_path ()
    {
    APK_RET_TYPE ret = CONT_AP;
    LWORD sts = STS_OK;
    WORD x;
    RFP_SRC_GAIN_COMPONENT pre_path, post_path;
    WORD type, flag;
    WORD full_path_number;
    RFP_MEAS_GAIN_COMPONENT port_path, meas_path, pga_gain, A2_gain, A3_gain;
    RFP_MEAS_GAIN_COMPONENT A9_gain;
    WORD if_path; 

    DBX_BEGIN("rfp_ltx_set_path");

    
    
    type     = AP_WORD(); /*rf, aux, wbif, or measure*/
    if ( (type == RFP_LTX_WBIF_OUTPUT_PORT_PATH) ||
         (type == RFP_LTX_WBIF_DIGITIZER_PATH  ) )
        {
        for(x=0; x<port_list.length; x++)
            {
            sts =rfp_tm->ltx_only_set_wbif_path(port_list.ports[x], type );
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
            if(port_list.length >1)
                sts=RFP_INVALID_PORT_DATA;
            else
                sts = rfp_tm->ltx_only_set_measure_path(port_list.ports[0] , full_path_number);
            }
        else/*src*/
            {
            for(x = 0; x < port_list.length; x++)
                {
                sts = rfp_tm->ltx_only_set_src_path(port_list.ports[x] ,
                                               type, full_path_number);
                }
            }
        }
    else if(type>1)/*Get measure components*/
        {
        port_path = (RFP_MEAS_GAIN_COMPONENT) AP_WORD();
        meas_path =(RFP_MEAS_GAIN_COMPONENT)AP_WORD();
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
                
            pga_gain    = (RFP_MEAS_GAIN_COMPONENT)AP_WORD();
            if(port_list.length >1)
                sts=RFP_INVALID_PORT_DATA;
            else
                sts         = rfp_tm->ltx_only_set_component_measure_path_if(port_list.ports[0], port_path,
                                                                         meas_path,A2_gain,
                                                                         A3_gain, pga_gain);
            }
        else
            {
            if(if_path & 1)
                A9_gain = IF_A9_POS_18DB;
            else
                A9_gain = IF_A9_POS_6DB; 
            if(port_list.length >1)
                sts=RFP_INVALID_PORT_DATA;
            else
                sts = rfp_tm->ltx_only_set_component_measure_path_wbif(port_list.ports[0],
                                                                   port_path,
                                                                   meas_path,
                                                                   A9_gain);
            }
        }
    else/*get src components*/
        {
        pre_path  = (RFP_SRC_GAIN_COMPONENT)AP_WORD();
        post_path = (RFP_SRC_GAIN_COMPONENT)AP_WORD();
        for(x=0; x<port_list.length; x++)
            sts       =rfp_tm->ltx_only_set_component_src_path(port_list.ports[x], pre_path, post_path); 
        }
           
    //        ret =rfp_tm->ltx_only_path_set(port_list.ports[0], gen_no,in_path,gain_path); 
    local_fault_ck ( sts, &ret, __LINE__ );
    
    DBX_END();
    return(ret);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_set_fifo()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only fifo
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_SET_FIFO]                                                 :
 *  AP_PTR     [<WORD>] Flag RFP_LTX_FIFO
 *             [<LWORD>] Samples if specified
 *             [<LWORD>] Divider if specified
 *
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_set_fifo(VOID)
    {
    LWORD sts              =STS_OK; 
    WORD retval = CONT_AP;
    RFP_LTX_FIFO flag;
    LWORD samples=0, divider=0;

    flag=(RFP_LTX_FIFO)AP_WORD();
    if(flag & SAMPLES_FLAG)
        samples=AP_LWORD();
    if(flag & DIVIDER_FLAG)
        divider = AP_LWORD();

    sts=rfp_tm->ltx_only_set_fifo(flag, samples, divider);
    if(sts != STS_OK)
        {
        rfp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }
/*-h-   EXPORT APK_RET_TYPE rfp_store_cal_factor()
 *
 *  Wrapper to process 
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_STORE_CAL ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --Flag (Type: lword, float, double)
 :             [ <?>     ] --Data (Type lword or float or double)
 :             [ <LWORD> ] --Address                                                             :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_store_cal_factor ()
    {
    WORD retval = CONT_AP;
    
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_enable_cals()
 *
 *   AP_PTR -> [ WORD ] source of cals (nominal,null,flash)
 *             [ WORD ] cal table to enable
 */
EXPORT APK_RET_TYPE rfp_enable_cals ()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    
    RFP_CALFACTOR_SOURCE src;
    RFP_CALFACTOR_TAB    caltab;
    
    DBX_BEGIN("rfp_enable_cals");
    src    = (RFP_CALFACTOR_SOURCE) AP_WORD();
    caltab = (RFP_CALFACTOR_TAB)    AP_WORD();
    sts = rfp_tm->enable_calfactors ( src, caltab );
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_rd_reg()
 *
 *  Wrapper to process "read rfp ltx_internal_use_only register...
 *
 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_RD_REG ]
 :  AP_PTR->   [ <WORD> ] flag: register type
 :             [ <LWORD> ] --Register number                                                 :
 :                                                                            :
 :                                                                            :
 :............................................................................:
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_rd_reg()
    {
    LWORD sts = STS_OK;
    WORD retval = CONT_AP;
    LWORD reg, data;
    RFP_SET_REGISTER_TYPE reg_type;

    DBX_BEGIN("rfp_ltx_rd_reg");
    reg_type = (RFP_SET_REGISTER_TYPE)AP_WORD();
    reg =AP_LWORD(); 

    sts=rfp_tm->ltx_only_reg_read(reg_type, reg, &data);
    ANS_LEN(sizeof(LWORD));
    ANS_LWORD(data);
    ++ans_req;


    DEBUG_(printf("reg_type=%x reg=%lx data=%lx\n",reg_type,reg, data));

   
    /* RJN Need to create code  in rfp_util.c */

    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_talk()
 *
 *  Wrapper to process "talk to rfp gpib <chan> adr <adr> with <string> [end]
 *
 ..............................................................................
 :                                                                            :
 :             [ RFP_GP_TALK ]                                            :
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
EXPORT APK_RET_TYPE rfp_gp_talk()
    {        

    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    WORD adr, vd_flag, end_flag, len_fields;
    WORD max_len, len, text_word, temp;
    WORD n;
    RFP_GPIB_CHAN gpib_no;
    BOOL end;
    
    TEXT buffer[TM_MAX_GPIB_CMD_LENGTH];


    DBX_BEGIN("rfp_gp_talk");

    gpib_no = (RFP_GPIB_CHAN) AP_WORD();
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

    rfp_tm->ltx_only_gpib_talk(gpib_no,adr,buffer,  end);

           
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_gp_listen() 
 *
 *  Syntax: "listen to rfp gpib <word> adr <word> into <string> for <word> bytes"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_LISTEN ]                                                 :
 :  AP_PTR->   [ <WORD>  ] --Which gpib
 :             [ <WORD>  ] --Which gpib address
 :             [ <WORD>  ] --How many chars to return.
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_listen()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;
    TEXT  buffer[TM_MAX_GPIB_CMD_LENGTH+1] = "";
    RFP_GPIB_CHAN gpib;
    WORD  bus_adr;
    WORD  max_char;
    WORD  buflen;
    WORD  ret_char;
    BYTE  len;
    
    DBX_BEGIN("rfp_gp_listen");

    /* Pop the arguments */
    gpib     = (RFP_GPIB_CHAN)AP_WORD();
    bus_adr  = AP_WORD();
    max_char = AP_WORD();
    if (max_char > TM_MAX_GPIB_CMD_LENGTH) max_char = TM_MAX_GPIB_CMD_LENGTH;
    DEBUG_(printf ("listen to rfp gpib %d adr %d into <str> for %d bytes\n", gpib, bus_adr, max_char ) );

    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else  sts = rfp_tm->ltx_only_gpib_listen ( gpib, bus_adr, max_char, buffer );
    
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

/*-h-   EXPORT APK_RET_TYPE rfp_gp_dev_clear()
 *
 *  Syntax: "send rfp gpib <wexpr> device clear [to adr <wexpr>]"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_DEV_CLR ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <WORD>  ] -- Is there an address or is this global dev_clr
 :             [ <WORD>  ] -- If so, which address
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_dev_clear()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;
    WORD  adr_on_the_way;
    WORD  bus_adr = 0;

    DBX_BEGIN("rfp_gp_dev_clear");

    /* Pop the arguments */
    gpib           = (RFP_GPIB_CHAN)AP_WORD();
    adr_on_the_way = (BOOL)AP_WORD();
    if ( adr_on_the_way )
        {
        bus_adr = AP_WORD();
        DEBUG_(printf ("send rfp gpib %d device clear to adr %d\n", gpib, bus_adr ) );
        }
    else DEBUG_(printf ("send rfp gpib %d device clear\n", gpib ) );

    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else if ( adr_on_the_way )        sts = rfp_tm->ltx_only_gpib_dev_clr ( gpib, bus_adr );
    else                              sts = rfp_tm->ltx_only_gpib_glbl_dev_clr ( gpib );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_untalk_unl()
 *
 *  Syntax: "send rfp gpib <wexpr> untalk unlisten"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_UNTALK_UNL ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_untalk_unl()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;

    DBX_BEGIN("rfp_gp_untalk_unl");

    /* Pop the arguments */
    gpib           = (RFP_GPIB_CHAN)AP_WORD();
    DEBUG_(printf ("send rfp gpib %d untalk unlisten\n", gpib ) );

    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else                              sts = rfp_tm->ltx_only_gpib_untalk_unlisten( gpib );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_remote_enable()
 *
 *  Syntax: "send rfp gpib <wexpr> remote enable on/off"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_REMOTE_ENABLE ]                                        :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <WORD>  ] -- Is remote enable on?
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_remote_enable()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;
    WORD  rem_enable_on;

    DBX_BEGIN("rfp_gp_remote_enable");
    
    /* Pop the arguments */
    gpib          = (RFP_GPIB_CHAN)AP_WORD();
    rem_enable_on = (BOOL)AP_WORD();
    DEBUG_(printf ("send rfp gpib %d remote enable %s\n", gpib, rem_enable_on?"ON":"OFF") );
    
    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else              sts = rfp_tm->ltx_only_gpib_remote_enable( gpib, rem_enable_on );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_gp_timeout()
 *
 *  Syntax: "send rfp gpib <wexpr> timeout of <fexpr>"
 ..............................................................................
 :                                                                            :
 :             [RFP_GP_TIMEOUT ]                                              :
 :  AP_PTR->   [ <WORD>  ] -- Which gpib
 :             [ <FLOAT> ] -- timeout value
 :                                                                            :
 :............................................................................:
 *
 */
EXPORT APK_RET_TYPE rfp_gp_timeout()
    {        
    APK_RET_TYPE retval = CONT_AP;
    LWORD sts = STS_OK;        
    RFP_GPIB_CHAN gpib;
    FLOAT timeout;
    
    DBX_BEGIN("rfp_gp_timeout");

    /* Pop the arguments */
    gpib           = (RFP_GPIB_CHAN)AP_WORD();
    timeout        = AP_FLOAT();
    DEBUG_(printf ("send rfp gpib %d timeout of %f\n", gpib, timeout ) );
    
    if ( gpib >= RFP_MAX_GPIB_CHANS ) sts = RFP_GPIB_ILLEGAL_CHANNEL;
    else              sts = rfp_tm->ltx_only_gpib_timeout ( gpib, timeout );
    
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_mod_type()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_MOD_TYPE]                                                 :
 *  AP_PTR     [<WORD>] Generator Type
 *             [<WORD>] Modulation Type
 *             [<DOUBLE>] Depth Percentage
 *             [<DOUBLE>] AF Frequency
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_mod_type(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    FLOAT depth;
    DOUBLE af_freq;
    
    
    RFP_MODULATION_TYPES mod_type;
    RF_GEN_TYPE gen_type;
    
    gen_type = (RF_GEN_TYPE)AP_WORD();
    mod_type =(RFP_MODULATION_TYPES)AP_WORD();
 
    if (mod_type == AM_INTERNAL)
        {
        depth = AP_FLOAT();
        af_freq = AP_DOUBLE();    
        sts=rfp_tm->ltx_only_set_mod_type(gen_type,mod_type,depth,af_freq);
        }
    else if (mod_type == AM_EXTERNAL)
        {
        depth = AP_FLOAT();
        sts=rfp_tm->ltx_only_set_mod_type(gen_type,mod_type,depth,0.0);
        }
    
    else
        sts=rfp_tm->ltx_only_set_mod_type(gen_type,mod_type,0.0,0.0);
   
    if(sts != STS_OK)
        {
        rfp_set_fault(sts);
        return(sts);
        }
    
    return(retval);
 
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_mod_input()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_MOD_INPUT]                                                 :
 *  AP_PTR     [<WORD>] Generator type
 *             [<WORD>] Modulation input mode
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_mod_input(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
 
    
    RFP_MODULATION_INPUTS mod_input;
    RF_GEN_TYPE gen_type;
    
    gen_type = (RF_GEN_TYPE)AP_WORD();
    mod_input =(RFP_MODULATION_INPUTS)AP_WORD();

    sts=rfp_tm->ltx_only_set_mod_input(gen_type,mod_input);
 
    if(sts != STS_OK)
        {
        rfp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }


/*-h-   EXPORT APK_RET_TYPE rfp_ltx_mod_power_input()
 *
 *  Wrapper to process "set rfp ltx_internal_use_only modulation type  ...
 *

 ..............................................................................
 :                                                                            :
 :             [RFP_LTX_MOD_POWER_INPUT]                                                 :
 *  AP_PTR     [<WORD>] Generator type
 *             [<WORD>] Modulation power input mode
 *
 */

EXPORT APK_RET_TYPE rfp_ltx_mod_power_input(VOID)
    {
    LWORD sts   = STS_OK; 
    WORD retval = CONT_AP;
    RFP_MODULATION_POWER_INPUTS  power_input;
    RF_GEN_TYPE gen_type;

    gen_type = (RF_GEN_TYPE)AP_WORD();
    power_input =(RFP_MODULATION_POWER_INPUTS)AP_WORD();
     
    sts=rfp_tm->ltx_only_set_mod_power_input(gen_type, power_input);

    if(sts != STS_OK)
        {
        rfp_set_fault(sts);
        return(sts);
        }

    return(retval);
 
    }


/*-h-   EXPORT APK_RET_TYPE rfp_get_carrier_level(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_GET_CARRIER_LEVEL ]                                        :
 :  AP_PTR->   [LWORD] -- units
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_carrier_level(VOID)
    {
    APK_RET_TYPE   retval        = CONT_AP;
    LWORD          sts           = STS_OK;        
    RFP_VOLTS_DBM  units;
    FLOAT          carrier_lvl = 0.0;
    WORD hd=get_current_head()-1;

    DBX_BEGIN("rfp_get_carrier_level");

    units = (RFP_VOLTS_DBM) AP_LWORD();
    
    if      (RFP_VOLTS == units) carrier_lvl = dbmToVolts (glbl_carrier_lvl_dbm);
    else if (RFP_DBM   == units) carrier_lvl = glbl_carrier_lvl_dbm;
    else if (RFP_WATTS == units)
        {
        carrier_lvl = dbmToVolts (glbl_carrier_lvl_dbm);
        carrier_lvl = voltsToWatts (carrier_lvl);
        }
    else  sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
      
 
    if (gbl_second_measure) /*Store second local variable */
        {
        m_local_measure[hd][local_var_num_1].local_data_type = RFP_LOCAL_FLOAT_TYPE;
        m_local_measure[hd][local_var_num_1].data.float_local = carrier_lvl; 
        gbl_second_measure = FALSE; /*reset 2'nd measure flag */
        }
    else /* Not local, send back answer */
        { 
        // Send back level regardless of the status to not hang.
        ANS_LEN(0);                 // reset ans_loc
        ANS_FLOAT(carrier_lvl);     // return the level
        *ans_loc += sizeof(FLOAT);  // return the number of bytes
        ++ans_req;                  // signal the tc we are ready with reply
        }
 
    local_fault_ck ( sts, &retval, __LINE__ );
    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_load_user_window(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LOAD_USER_WINDOW ]                                        :
 :  AP_PTR->   [   ] -- 
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_load_user_window(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    
    DBX_BEGIN("rfp_load_user_window");

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_get_lo_freq(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_GET_LO_FREQ ]                                        :
 :  AP_PTR->   [   ] 
 :
 :  Returns the lo frequency 
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_get_lo_freq(VOID)
    {
    APK_RET_TYPE retval = CONT_AP;
    LWORD        sts    = STS_OK;        
    DOUBLE       freq   = 0;
    
    DBX_BEGIN("rfp_get_lo_freq");

    sts = rfp_tm->get_gen_freq ( LOCAL_OSC, &freq );
    
    // return an answer regardless of status
    ANS_LEN(0);                 // reset ans_loc
    ANS_DOUBLE((freq));         // return the level
    *ans_loc += sizeof(DOUBLE); // return the number of bytes
    ++ans_req;                  // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_meas_phase_noise(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_MEAS_PHASE_NOISE ]                                        :
 :  AP_PTR->   [DOUBLE   ] -- offset freq
 :             [WORD     ] -- window type
 :             [WORD     ] -- flags
 :                if ( flags & FL_AVERAGE )  [LWORD] -- average
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_meas_phase_noise(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    RFP_MEASURE_FLAGS flags;
    FLOAT        ph_noise = 0.0;  //dBc/Hz
    FLOAT        carrier_dbm;
    DOUBLE       offset_freq;
    LWORD        num_meas = 1;
    RFP_FILTER_WINDOW window;
    WORD hd = get_current_head()-1; 

    DBX_BEGIN("rfp_meas_phase_noise");

#ifdef SIM
    // If we are in the sim, get a global status so we can get current settings    
    rfp_tm->get_status(&global_status_buf);
#endif

    // Get arguments
    offset_freq = AP_DOUBLE();
    window      = (RFP_FILTER_WINDOW)AP_WORD();
    flags       = (RFP_MEASURE_FLAGS)AP_WORD();
  

    if ( flags & FL_LOCAL_MEASURE) local_var_num = AP_LWORD()-1;
 
    if ( flags & FL_AVERAGE ) num_meas = AP_LWORD();

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    // Make the call
    if ( STS_OK == sts ) sts = rfp_tm->meas_phase_noise (
                                  offset_freq, window, num_meas,
                                  &ph_noise, &carrier_dbm );

    // Save the carrier in case the user wants it.
    if ( STS_OK == sts ) glbl_carrier_lvl_dbm = carrier_dbm;
 
    if  (flags & FL_LOCAL_MEASURE) /*if local, store results into local variables */
        { 
        if ( STS_OK == sts ) 
            {
            m_local_measure[hd][local_var_num].local_data_type = RFP_LOCAL_FLOAT_TYPE ;
            m_local_measure[hd][local_var_num].data.float_local = ph_noise;
            }
        }
    else /*not local, requires answer */
        {
        // Send back phase noise regardless of the status to not hang.
        ANS_LEN(0);                // reset ans_loc
        ANS_FLOAT(ph_noise);       // return the phase_noise
        *ans_loc += sizeof(FLOAT); // return the number of bytes
        ++ans_req;                 // signal the tc we are ready with reply
        }

    local_fault_ck ( sts, &retval, __LINE__ );    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_enable_twoport_cal_type(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_ENABLE_TWOPORT_CAL_TYPE ]                                        :
 :  AP_PTR->   [LWORD] -- caltab
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_enable_twoport_cal_type(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    RFP_CALFACTOR_TAB caltab;
    
    DBX_BEGIN("rfp_enable_twoport_cal_type");
    
    caltab = (RFP_CALFACTOR_TAB) AP_LWORD();
    sts = rfp_tm->ltx_only_twoport_cal_type_set ( caltab );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_read_twoport_cal_type(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_READ_TWOPORT_CAL_TYPE ]                                        :
 :  AP_PTR->   [LWORD] -- caltab
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_read_twoport_cal_type(VOID)
    {
    APK_RET_TYPE      retval        = CONT_AP;
    LWORD             sts           = STS_OK;        
    RFP_CALFACTOR_TAB caltab;
    BOOL              is_match = NO;
    
    DBX_BEGIN("rfp_read_twoport_cal_type");

    caltab = (RFP_CALFACTOR_TAB) AP_LWORD();
    sts = rfp_tm->ltx_only_twoport_cal_type_match ( caltab, &is_match );
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN(sizeof(LWORD));
    ANS_LWORD( (LWORD)is_match );
    ++ans_req;

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_read_last_twoport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LTX_READ_LAST_TWOPORT ]                                        :
 :  AP_PTR->   [LWORD] -- RFP_VOLTS_DBM type
 :              
 :  Takes in volts/watts/dbm and returns 8x2 float array of measurements
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_ltx_read_last_twoport(VOID)
    {
    APK_RET_TYPE  retval        = CONT_AP;
    LWORD         sts           = STS_OK;
    RFP_VOLTS_DBM units;
    WORD  i, j;
    FLOAT         meas_val[RFP_MAX_TWOPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM];
    
    DBX_BEGIN("rfp_ltx_read_last_twoport");

    units = (RFP_VOLTS_DBM) AP_LWORD();
    sts = rfp_tm->ltx_only_read_last_twoport ( units, meas_val);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN( (RFP_MAX_TWOPORT_MEASUREMENTS * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)) );
    for ( i = 0; i < RFP_MAX_TWOPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT( meas_val[i][j] );
            }
        }
    ++ans_req;
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_ltx_read_last_oneport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LTX_READ_LAST_ONEPORT ]                                        :
 :  AP_PTR->   [LWORD] -- RFP_VOLTS_DBM type
 :              
 :  Takes in volts/watts/dbm and returns 8x2 float array of measurements
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_ltx_read_last_oneport(VOID)
    {
    APK_RET_TYPE  retval        = CONT_AP;
    LWORD         sts           = STS_OK;
    RFP_VOLTS_DBM units;
    WORD  i, j;
    FLOAT         meas_val[RFP_MAX_ONEPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM];
    
    DBX_BEGIN("rfp_ltx_read_last_oneport");

    units = (RFP_VOLTS_DBM) AP_LWORD();
    sts = rfp_tm->ltx_only_read_last_oneport ( units, meas_val);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    ANS_LEN( (RFP_MAX_ONEPORT_MEASUREMENTS * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)) );
    for ( i = 0; i < RFP_MAX_ONEPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT( meas_val[i][j] );
            }
        }
    ++ans_req;
    
    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_user_resbw(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_USER_RESBW]                                        :
 :  AP_PTR->   [DOUBLE] -- if freq 
 :             [LWORD ] -- filter
 :             [LWORD ] -- divider
 :             [LWORD ] -- samples
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_user_resbw(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    POST_PGA_FILTER filter;
    LWORD  samples;
    LWORD  divider;
    DOUBLE if_freq;
    
    DBX_BEGIN("rfp_set_user_resbw");

    if_freq = AP_DOUBLE();
    filter  = (POST_PGA_FILTER) AP_LWORD();
    divider = AP_LWORD();
    samples = AP_LWORD();
    
    sts = rfp_tm->set_user_resbw ( if_freq, filter, divider, samples );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE store_state() (replaces toolbox routine)
 *
 *              [ TM_STORE_STATE ]
 *   AP_PTR ->  [ rfp state #    ]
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

    if (pending_p_alarms) sts = RFP_ALARMED_STATE;
    if (sts == STS_OK) sts = global_resbw_tab.store_state(state_num);
    if (sts == STS_OK) sts = rfp_tm->store_state(state_num);
    
    if (sts != STS_OK)
        {
        ret_val = (APK_RET_TYPE) rfp_set_fault(sts);
        }
    DBX_END();
    return(ret_val);
    }

/*-h- EXPORT APK_RET_TYPE rfp_restore_conn_gen_state(void) 
 *
 *              [ RFP_RESTORE_CONN_GEN_STATE ]
 */
EXPORT APK_RET_TYPE rfp_restore_conn_gen_state(VOID)
    {
    return rfp_restore_state (NO);
    }

/*-h-   EXPORT APK_RET_TYPE restore_state() (replaces toolbox routine)
 *
 *              [ TM_RESTORE_STATE ]
 */
EXPORT APK_RET_TYPE restore_state(void)
    {
    return rfp_restore_state (YES);
    }

/*-h- PRIVATE APK_RET_TYPE rfp_restore_state ( BOOL restore_all_gens ) 
 *
 *              [ TM_RESTORE_STATE/RFP_RESTORE_CONN_GEN_STATE ]
 *   AP_PTR ->  [ rfpstate #      ]
 *              [ RFP_LOAD_ON_CHAN ] - or 0, if sys. stored state command
 *   ANS_PTR -> [                  ]
 *
 *       restore_all_gens - True if we want to restore all the gens
 *                          regardless if they are connected
 *.............................................................................
 */
EXPORT APK_RET_TYPE rfp_restore_state(BOOL restore_all_gens)
    {
    FAST WORD state_num, sys_state;
    LWORD sts = STS_OK;
    APK_RET_TYPE ret_val = CONT_AP;
    
    DBX_BEGIN("restore_state");

    state_num = AP_WORD();
    sys_state = AP_WORD();    /* get by sys stored state field */

    DEBUG_(pr("state number is %04hs\n", state_num));

    if (sts == STS_OK) sts = global_resbw_tab.restore_state(state_num);
    if (sts == STS_OK) sts = rfp_tm->restore_state(state_num, restore_all_gens);

    if (sts != 0)
        {
        ret_val = (APK_RET_TYPE)rfp_set_fault(sts);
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
    else                          sts = rfp_tm->done_head_baselines(hd);
    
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
        rfp_tm->activate(RFP_HEAD_A);
    else if (Is_Head_B(cur_active_head))
        rfp_tm->activate(RFP_HEAD_B);
    else
       rfp_tm->activate(RFP_NO_HEAD);

    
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
    if(Is_Head_A(cur_active_head))
        rfp_tm->deactivate(RFP_HEAD_A);
    else if (Is_Head_B(cur_active_head))
        rfp_tm->deactivate(RFP_HEAD_B);
    else
       rfp_tm->deactivate(RFP_NO_HEAD);


    clr_cur_ptrs();//TM_TBOX function


    DBX_END();
    return(EXIT_NORMAL);
	}

/*-h-   EXPORT APK_RET_TYPE rfp_set_modulaton_mode(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_MODULATON_MODE ]                                        :
 :  AP_PTR->   [WORD] -- Modulation mode to set.
 :             [WORD] -- Whether it is 'all_chans' or specific ones
 :             [WORD] -- tone type
 :             [WORD] -- gen type
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_set_modulaton_mode(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 3;
    RFP_MODULATION_TYPES mod_typ;
    RFP_CHAN_FLAG        chan_sts;
    RFP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
    
    DBX_BEGIN("rfp_set_modulaton_mode");

    // Get args
    mod_typ  = (RFP_MODULATION_TYPES)AP_WORD();
    chan_sts = (RFP_CHAN_FLAG)AP_WORD();
    tone_type = (RFP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    if ( STS_OK == sts ) sts = rfp_tm->set_modulation_mode(mod_typ, tone_type,
                                                           gen_type, chan_sts);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_add_modulaton_mode(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_ADD_MODULATON_MODE ]                                        :
 :  AP_PTR->   [WORD] -- modulation mode
 :             [WORD] -- tone type
 :             [WORD] -- gen type
 :             [   ] -- 
 :                                                                            :
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_add_modulaton_mode(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 3;
    RFP_MODULATION_TYPES mod_typ;
    RFP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
     
    DBX_BEGIN("rfp_add_modulaton_mode");

    // Get args
    mod_typ   = (RFP_MODULATION_TYPES)AP_WORD();
    tone_type = (RFP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->add_modulation_mode ( mod_typ,
                                                tone_type, gen_type, RFP_CHANS_SENT );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_set_am_modulation(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_SET_AM_MODULATION ]                                        :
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
EXPORT APK_RET_TYPE rfp_set_am_modulation(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 3;
    RFP_MODULATION_TYPES   mod_typ;
    AM_EXT_MODULATION_TYPE am_ext_typ  = (AM_EXT_MODULATION_TYPE)NO_ENTRY;
    DOUBLE                 am_int_freq = 0.0;
    RFP_RATIO_UNITS        rat_unit;
    FLOAT                  ratio;
    RFP_TONE_TYPE          tone_type;
    SHORT_GEN_TYPE         gen_type;
    
    DBX_BEGIN("rfp_set_am_modulation");

    // Get args
    mod_typ = (RFP_MODULATION_TYPES)AP_WORD();

    // Internal freq, or external ac/dc
    if ( AM_INTERNAL == mod_typ ) am_int_freq = AP_DOUBLE();
    else am_ext_typ = (AM_EXT_MODULATION_TYPE)AP_WORD(); 

    // Set the units on the ratio and the ratio itself
    rat_unit  = (RFP_RATIO_UNITS)AP_WORD();
    ratio     = AP_FLOAT();
    tone_type = (RFP_TONE_TYPE)AP_WORD();
    gen_type  = (SHORT_GEN_TYPE)AP_WORD();
    
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts )
        {
        if ( AM_INTERNAL == mod_typ )
            {
            sts = rfp_tm->set_am_internal_params ( tone_type, gen_type, am_int_freq, rat_unit, ratio );
            }
        else
            {
            sts = rfp_tm->set_am_external_params ( tone_type, gen_type, am_ext_typ, rat_unit, ratio );
            }
        }
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }


/*-h-   EXPORT APK_RET_TYPE rfp_meas_overflow(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_MEAS_OVERFLOW ]                                        :
 :  AP_PTR->   [   ] -- 
 :
 :  This routine returns the measure overflow flag
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_meas_overflow(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;        
    WORD         reqd_baseline = 0;
    BOOL         meas_overflow = FALSE;
    
    DBX_BEGIN("rfp_meas_overflow");

    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->measure_overflow ( &meas_overflow );
    
    /* Return the measure_overflow status */
    ANS_LEN(sizeof(WORD));     // Cadence Booleans are Words
    ANS_WORD ( (WORD)meas_overflow );
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_load_user_win(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_LOAD_USER_WIN ]                                        :
 :  AP_PTR->   [ LWORD       ] -- NULL      
 :             [ LWORD       ] -- Which user window to load
 *     VD_PTR->[ FLOAT[4096] ] -- User window data 
 :
 :  This routine gets a user window and loads it.
 :............................................................................:
 */
EXPORT APK_RET_TYPE rfp_load_user_win(VOID)
    {
    APK_RET_TYPE      retval        = CONT_AP;
    LWORD             sts           = STS_OK;        
    WORD              reqd_baseline = 0;
    RFP_FILTER_WINDOW user_win;
    LWORD             i;
    LWORD             junk;       /* VD placeholder */
    
    DBX_BEGIN("rfp_load_user_win");

    junk = AP_LWORD();
    user_win = (RFP_FILTER_WINDOW) AP_LWORD();
    for ( i = 0; i < RFP_MAX_SAMPLES; i++ )  glbl_bigass_buf[i] = VD_FLOAT();
        
    // Check baselines
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );

    if ( STS_OK == sts ) sts = rfp_tm->load_data_win ( glbl_bigass_buf, user_win);
    
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_embedded_twoport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_EMBEDDED_TWOPORT ]                                        :
 :
 : This function returns the last twoport
 : composite calfactors used in a measurement.
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfp_embedded_twoport(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;
    FLOAT        twoport_cal[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];
    LWORD        i,j;
    
    DBX_BEGIN("rfp_embedded_twoport");

    sts = rfp_tm->ltx_get_last_twoport_cals(port_list.ports[0],
                                            port_list2.ports[0], twoport_cal);

    /* Return the calfactor array.  Assume 12-term correction for simplicity */
    ANS_LEN(NUM_RFP_E_TERMS_12 * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)); 
    for (i = 0; i < NUM_RFP_E_TERMS_12; i++)
        {
        for (j=0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT ( twoport_cal[i][j] );
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT APK_RET_TYPE rfp_embedded_oneport(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_EMBEDDED_ONEPORT ]                                        :
 :
 : This function returns the last oneport
 : composite calfactors used in a measurement.
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfp_embedded_oneport(VOID)
    {
    APK_RET_TYPE retval        = CONT_AP;
    LWORD        sts           = STS_OK;
    FLOAT        oneport_cal[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];
    LWORD        i,j;
    
    DBX_BEGIN("rfp_embedded_oneport");

    sts = rfp_tm->ltx_get_last_oneport_cals(port_list.ports[0], oneport_cal);
    
    /* Return the calfactor array, assume 3 element array */
    ANS_LEN(NUM_RFP_E_TERMS_03 * NUM_RFP_COMPLEX_NUM * sizeof(FLOAT)); 
    for (i = 0; i < NUM_RFP_E_TERMS_03; i++)
        {
        for (j=0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            ANS_FLOAT ( oneport_cal[i][j] );
            }
        }
    ++ans_req;                 // signal the tc we are ready with reply

    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }

/*-h-   EXPORT rfp_init_driver(VOID)
 ..............................................................................
 :                                                                            :
 :  OPCODE     [RFP_INIT_DRIVER]                                              :
 :                                                                            :
 : This function receives the list of generators to be inventoried            :
 :.............................................................................
 */
EXPORT APK_RET_TYPE rfp_init_driver(VOID)
{
  generators_to_inventory = AP_WORD();
  if (need_init_driver)
  {
    rfp_tm->init("rfp_tm" ,RFP_MAX_STATES_PER_HD);
    need_init_driver = false;
    printf ( "RFP done powering up\n" );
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
    if ( STS_OK == sts ) sts = rfp_fct_baseline_sts ( reqd_baseline );
    local_fault_ck ( sts, &retval, __LINE__ );

    DBX_END();
    return(retval);
    }
#endif /* TEMPLATE... */

