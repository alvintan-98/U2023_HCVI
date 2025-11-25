//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfp_tm_object.cxx  --  
//
// 2003-02-28    jvf    SPR LTXun25509 - Added Low Jitter Clock PA syntax
// 2000-01-05    dlr    Added modulation ltx_only support.
//
//////////////////////////////////////////////////////////////////////

#ifdef VXWORKS
#include "taskLib.h"
#include "sysLib.h"
#include "wdLib.h"
#include "memLib.h"
#endif   /* VXWORKS */


#include "rfp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "rfp_tm_object.hxx"
#include "rfp_util.hxx"
#include "rfp_local.hxx"
#include "include/rfp_init.ph"
#include "include/rfp_sts.blt.h"
#include "include/tm_head_util.h"
#include "include/tm_tbox_lib.ph"
#include "include/tm_macros.h"
#include "include/tm_inventory_iudb.h"
#include "include/rfp_main.ph"
#include "resbw_mode_tab.hxx"
#include "include/rfp_enum_strings.h"

const FLOAT DEVICE_CLR_SECONDS = 0.015;  // 15 ms delay
const FLOAT ACCEPTABLE_DB_ERROR = 0.001;

// Global vars store the result of the previous measurement 
FLOAT global_phase;
FLOAT global_voltlevel;
FLOAT glbl_1p_cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];

RFP_TM_OBJ_STATUS glbl_st;

struct RFP_MOD_INPUT_RULE
    {
    RFP_MODULATION_TYPES  mod_typ;
    RFP_MODULATION_INPUTS mod_input[NUM_RF_GEN];
    };
#define RFP_MOD_RULES_ENTRY(typ,gen1,gen2,gen3,gen4) { (RFP_MODULATION_TYPES)typ, \
                                                       { (RFP_MODULATION_INPUTS)gen1, \
                                                         (RFP_MODULATION_INPUTS)gen2, \
                                                         (RFP_MODULATION_INPUTS)gen3, \
                                                         (RFP_MODULATION_INPUTS)gen4 } }
       
/*-h- PRIVATE mod_inputs_from_mod_types ( RFP_MODULATION_INPUTS *mod_inputs, WORD gen_set, RFP_MODULATION_TYPES mod_typ ) 
 * 
 *       *mod_inputs - The outgoing modulation inputs for the gens passed in
 *       gen_set     - The set of generators do determine modulation rules for
 *       mod_typ     - The type of modulation to apply rules to
 *
 *  This routine determines the set of modulation inputs for a set of generators
 *  given the type of modulation and the set of gens that is passed in.
 */
PRIVATE LWORD mod_inputs_from_mod_types ( RFP_MODULATION_INPUTS *mod_inputs,
                                          WORD gen_set, RFP_MODULATION_TYPES mod_typ )
    {
    LWORD sts = RFP_CANT_FIND_VALID_MOD_RULE;
    LWORD i;
    WORD  gen;
    BOOL  next_tab_entry;
    RFP_MOD_INPUT_RULE *rule;
    
    // make these static & local since the ppc does not initialize globals correctly
    static RFP_MOD_INPUT_RULE mod_rules_tab[] =
        {
        //                     connection           rf1             rf2            aux         lo
        RFP_MOD_RULES_ENTRY ( AM_INTERNAL,  NO_MOD_INPUT,   NO_MOD_INPUT, NO_MOD_INPUT, NO_MOD_INPUT ),

        RFP_MOD_RULES_ENTRY ( AM_EXTERNAL,     AM_CHAN_1,      AM_CHAN_2,     NO_ENTRY,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY ( AM_EXTERNAL,     AM_CHAN_1,       NO_ENTRY,     NO_ENTRY,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY ( AM_EXTERNAL,      NO_ENTRY,      AM_CHAN_1,     NO_ENTRY,  NO_ENTRY ),
                                      
        RFP_MOD_RULES_ENTRY (   PULSE_MOD,  PULSE_CHAN_1,   PULSE_CHAN_2,     NO_ENTRY,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (   PULSE_MOD,  PULSE_CHAN_1,       NO_ENTRY,     NO_ENTRY,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (   PULSE_MOD,      NO_ENTRY,   PULSE_CHAN_1,     NO_ENTRY,  NO_ENTRY ),
                                      
        RFP_MOD_RULES_ENTRY (      IQ_MOD,      NO_ENTRY,       NO_ENTRY,    IQ_CHAN_1,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (      IQ_MOD,      NO_ENTRY,      IQ_CHAN_1,     NO_ENTRY,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (      IQ_MOD,      NO_ENTRY,      IQ_CHAN_2,    IQ_CHAN_1,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (      IQ_MOD,     IQ_CHAN_1,       NO_ENTRY,     NO_ENTRY,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (      IQ_MOD,     IQ_CHAN_1,       NO_ENTRY,    IQ_CHAN_2,  NO_ENTRY ),
        RFP_MOD_RULES_ENTRY (      IQ_MOD,     IQ_CHAN_1,      IQ_CHAN_2,     NO_ENTRY,  NO_ENTRY )
        };
    static LWORD glbl_num_rules_in_tab = sizeof(mod_rules_tab)/sizeof(RFP_MOD_INPUT_RULE);
                                     

#ifdef DEBUG
    printf ( "Mod types = %s, Gen set = %d, rules in tab %ld\n" ,
             get_MOD_TYPE_str ( mod_typ ),
             gen_set, glbl_num_rules_in_tab );
#endif
    
    for ( i = 0; i < glbl_num_rules_in_tab; i++ )
        {
        rule = &(mod_rules_tab[i]);
        
        if ( mod_typ != rule->mod_typ ) continue;

        next_tab_entry = NO;
        for ( gen = 0; gen < NUM_RF_GEN; gen++ )
            {
            if ( GEN_BIT(gen) & gen_set)
                {
                // If this is not a valid entry, break.  Else, save the value of the input
                if ( NO_ENTRY == rule->mod_input[gen] )
                    {
                    next_tab_entry = YES;
                    break;
                    }
                else   mod_inputs[gen] = rule->mod_input[gen];
                }
            }
        // If we find a match for all gens, break out
        if ( NO == next_tab_entry )
            {
            sts = STS_OK;
            break;
            }
        }
    
    return sts;
    }

/*-h- PRIVATE LWORD mod_types_from_mod_inputs ( RFP_MODULATION_INPUTS mod_inputs, RFP_MODULATION_TYPES *mod_typ ) 
 * 
 *       mod_inputs - The modulation inputs
 *       *mod_typ   - The mod type that results from it
 *
 *  This function abstracts the mod type from the mod inputs
 */
PRIVATE LWORD mod_types_from_mod_inputs ( RFP_MODULATION_INPUTS mod_inputs,
                                          RFP_MODULATION_TYPES *mod_typ )
    {
    LWORD sts = STS_OK;
    *mod_typ = MOD_OFF;
    
    if ( (mod_inputs & IQ_CHAN_1)    || (mod_inputs & IQ_CHAN_2)    )
        {
        *mod_typ = (RFP_MODULATION_TYPES)((LWORD)*mod_typ | (LWORD)IQ_MOD);
        }
    if ( (mod_inputs & PULSE_CHAN_1) || (mod_inputs & PULSE_CHAN_2) )
        {
        *mod_typ = (RFP_MODULATION_TYPES)((LWORD)*mod_typ | (LWORD)PULSE_MOD);
        }
    if ( (mod_inputs & AM_CHAN_1)    || (mod_inputs & AM_CHAN_2)    )
        {
        *mod_typ = (RFP_MODULATION_TYPES)((LWORD)*mod_typ | (LWORD)AM_EXTERNAL);
        }
        
    return sts;
    }

LWORD RFP_TM_OBJECT::get_status(RFP_STATUS *s)
    {
    LWORD sts = STS_OK;
    GPIB_BUS *bus_map[2] = { &m_gpib_ch0, &m_gpib_ch1 };
    LWORD i;

    // First clear the status struct
    if( s == NULL )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
        return sts;
        } 
    memset ( s, 0, sizeof ( RFP_STATUS ) );

    //RJN Need to check for head active
    m_conn_object.get_status(s);
    m_calfactors.get_status( &(s->cal_status) );
    m_measure_object.get_status ( &(s->meas_status) );
    m_measure_object.get_reg_status (s);
    sts = m_levels_freq_object.get_status(&m_conn_object, &m_measure_object,
                                          bus_map, s);
    m_pm_object.get_status(s);

    // Get the status of the current twoport calfactors
    if (MM_VECTOR_TWOPORT == m_measure_object.get_meas_mode() )
        {
        s->tm_obj_status = glbl_st;
        }
    else memset ( &(s->tm_obj_status), 0, sizeof ( RFP_TM_OBJ_STATUS ) );
    
    // Get the free memory on the TM
#ifdef VXWORKS
#define NUM_FREE_BLKS 5
    LWORD buflen[NUM_FREE_BLKS];
    BYTE  *buf[NUM_FREE_BLKS];
    s->tm_free_mem = 0;
    for ( i = 0; i < NUM_FREE_BLKS; i++ )
        {
        buflen[i] = (LWORD)memFindMax();
        buf[i]    = new BYTE[buflen[i]];
        s->tm_free_mem += buflen[i];
        }
    for ( i = 0; i < NUM_FREE_BLKS; i++ )  delete[] buf[i];
#else
    // Get a per-head approximation in sim
    LWORD st_state_mem   = 2000 * sizeof(RFP_STATUS);
    LWORD calfactor_mem  = s->cal_status.ram_bytes_used;
    LWORD this_mem       = sizeof(RFP_TM_OBJECT);
    s->tm_free_mem = (RFP_PROC_MEM_16MEG/MAX_HEAD_NUM) -
                          (calfactor_mem + st_state_mem + this_mem);
#endif
    

    return sts;
    }

VOID RFP_TM_OBJECT::init(TEXT * name, LWORD ss)
    {
    TEXT obj_name[MAX_OBJ_NAME];
    LWORD hd_idx;
    GPIB_BUS *gpib_bus[2] = { &m_gpib_ch0, &m_gpib_ch1 };
    LWORD i;
    
    DBX_BEGIN("TM_OBJECT.init");
    WORD tm_name_len = (WORD)strlen (name) + 1;
    
    RFP_BASE_OBJECT::init ( name, ss );

    memset ( &glbl_st, 0, sizeof ( RFP_TM_OBJ_STATUS ) );
    
    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx ++)
        {
        m_cal_mode[hd_idx] = FALSE; 
        }

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".pm_object", MAX_OBJ_NAME - tm_name_len );
    m_pm_object.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".gpib_ch0", MAX_OBJ_NAME - tm_name_len );
    m_gpib_ch0.init ( obj_name, ss, 0 );
    gpib0 = &m_gpib_ch0;
    
    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".gpib_ch1", MAX_OBJ_NAME - tm_name_len );
    m_gpib_ch1.init ( obj_name, ss, 1 );
    gpib1 = &m_gpib_ch1;

    // We need these low level objects initialized to obtain info for
    // the higher level objects.  It seems we need a delay before we try
    // to use the gpib after initialization.
    m_pm_object.init_hw(); //PM_object needs to be first because it resets  
    m_gpib_ch0.init_hw();  // the board. This will undo, the gpib chip setup
    m_gpib_ch1.init_hw();  // which is done by the gpib object              
    rfp_internal_wait ( DEVICE_CLR_SECONDS );

    m_gpib_ch0.ltx_only_glbl_dev_clr();
    m_gpib_ch1.ltx_only_glbl_dev_clr();
    m_gpib_ch0.ltx_only_remote_enable(YES);
    m_gpib_ch1.ltx_only_remote_enable(YES);
    rfp_internal_wait ( DEVICE_CLR_SECONDS );
    
    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".th_manager", MAX_OBJ_NAME - tm_name_len );
    m_th_manager.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".calfactors", MAX_OBJ_NAME - tm_name_len );
    m_calfactors.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".levels_freq_object", MAX_OBJ_NAME - tm_name_len );
    m_levels_freq_object.init ( obj_name, ss, &m_th_manager, gpib_bus );

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".conn_object", MAX_OBJ_NAME - tm_name_len );
    m_conn_object.init ( obj_name, ss, &m_th_manager, &m_levels_freq_object );

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".measure_object", MAX_OBJ_NAME - tm_name_len );
    m_measure_object.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, MAX_OBJ_NAME );
    strncat( obj_name, ".calc_object", MAX_OBJ_NAME - tm_name_len );
    m_calc_object.init ( obj_name, ss );

    m_cur_ss_valid = (BOOL *) NULL;
    m_num_ss       =ss; 

    // Create localized TM stored states storage for 2port vector src port
    for(i = 0; i < MAX_HEAD_NUM; i++)
        {
        m_2port_src[i] = (WORD *) new WORD[ss];
        if (NULL == m_2port_src[i])
            {
            DBX_END();
            return;
            }
        }
    
    // Create m_a and m_b ... and initialize
    m_a_ss_valid   = (BOOL *) new BOOL[ss];
    m_b_ss_valid   = (BOOL *) new BOOL[ss];
    if( (NULL == m_a_ss_valid) || (NULL == m_b_ss_valid) )
        {
        DBX_END();
        return;
        }
    
    for(i=0; i<ss; i++)
        {
        m_a_ss_valid[i] =NO; 
        m_b_ss_valid[i] =NO; 
        }

    DBX_END();
    }


LWORD RFP_TM_OBJECT::store_state   ( LWORD ss )
    {
    LWORD sts = STS_OK;
    WORD  hd  = get_current_head();
        
    ss--;  // decrement so it ranges from 0 for array indices
    if (ss >= m_num_ss)         
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_STORED_STATE);
        return sts;
        } 
    if(m_cur_ss_valid == NULL)  
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
        return sts;
        } 
    
    // Save the twoport source port even if we aren't in vector mode
    m_2port_src[hd-1][ss] = glbl_st.tm_2p_src_port;

    // Now save the hardware state
    if((sts=m_conn_object.store_state(ss)) != STS_OK)
        return (sts);
    if((sts=m_levels_freq_object.store_state(ss)) != STS_OK)
        return (sts);
    if((sts=m_calfactors.store_state(ss)) != STS_OK)
        return (sts);
    if((sts=m_measure_object.store_state(ss)) != STS_OK)
        return (sts);
    if((sts=m_calc_object.store_state(ss)) != STS_OK)
        return (sts);
    if((sts=m_th_manager.store_state(ss)) != STS_OK)
        return (sts);
    
    m_cur_ss_valid[ss] =YES;

    return sts;
    }

LWORD RFP_TM_OBJECT::restore_state ( LWORD ss, BOOL restore_all_gens )
    {
    LWORD sts = STS_OK;
    WORD  gen_set;
    WORD  i;
    
    ss--;  // decrement so it ranges from 0 for array indices
    if (ss >= m_num_ss)               
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_STORED_STATE);
        return sts;
        } 
    else if(m_cur_ss_valid[ss]==NO)   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_STORED_STATE); 
        return sts;
        } 
    else if(m_cur_ss_valid == NULL)   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
        return sts;
        } 

    // Gate all the ports off
    for ( i = 1; i <= RFP_MAX_PORTS; i++ )  m_th_manager.gate_port_off ( i );
     
    // First restore the connect state to find the gens required to restore
    if((sts=m_conn_object.restore_state(ss)) != STS_OK)
        return (sts);

    // Now get the set of gens to restore
    gen_set = 0;
    if (TRUE == restore_all_gens)
        {
        for (i = 0; i < NUM_RF_GEN; i++) gen_set |= GEN_BIT(i);
        }
    else // only connected gens
        {
        for (i = 1; i <= RFP_MAX_PORTS; i++)
            {
            gen_set |= m_conn_object.get_port_gen_assignment ( i );
            }
        }
    
    // Restore all the higher-level states.  We do not care if
    // uninvolved lower-level registers float.
    if((sts=m_levels_freq_object.restore_state(ss, gen_set)) != STS_OK)
        return (sts);
    if((sts=m_calfactors.restore_state(ss)) != STS_OK)
        return (sts);
    if((sts=m_calc_object.restore_state(ss)) != STS_OK)
        return (sts);

    // Now restore the lower-level states.  This should sync up
    // all the registers with the above states and gate the necessary ones on
     if((sts=m_measure_object.restore_state(ss)) != STS_OK)
         return (sts);
    if((sts=m_th_manager.restore_state(ss)) != STS_OK)
        return (sts);

    // Now finish up with stuff that is calculated, rather than stored
    if ( MM_VECTOR_TWOPORT == m_measure_object.get_meas_mode() )
        {
        WORD hd = get_current_head();
        WORD meas_port = m_conn_object.get_gen_port_assignment(LOCAL_OSC);
        sts = set_glbl_twoport_cals( hd, meas_port, m_2port_src[hd-1][ss] );
        if (STS_OK != sts) return (sts);
        }
    else     memset ( &glbl_st, 0, sizeof ( RFP_TM_OBJ_STATUS ) );

    return STS_OK;
    }

/*-h- LWORD RFP_TM_OBJECT::done_head_baselines ( WORD head ) 
 * 
 *       head -
 * 
 *  This routine takes actions that are necessary after we
 *  know that inventory/baselines are done.
 */
LWORD RFP_TM_OBJECT::done_head_baselines ( WORD head )
    {
    LWORD sts =STS_OK;

    DBX_BEGIN("TM_OBJECT.done_head_baselines");

    sts=m_calfactors.renew_nominals(head);
    
    DBX_END();
    return sts;
    }

LWORD RFP_TM_OBJECT::activate      ( WORD head )
    {
    LWORD sts =STS_OK;
    WORD  i;

    DBX_BEGIN("TM_OBJECT.activate");

    DEBUG_NF( printf ("RFP Activating Head %d\n", head ); )
    if      (head == RFP_HEAD_A)  m_cur_ss_valid = m_a_ss_valid;
    else if (head == RFP_HEAD_B)  m_cur_ss_valid = m_b_ss_valid;
    else
        {
        m_cur_ss_valid = NULL;
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_HEAD_NUMBER );
        return sts;
        }

    // First, gate all the ports off
    for ( i = 1; i <= RFP_MAX_PORTS; i++ )  m_th_manager.gate_port_off ( i );

    // Restore all the higher-level states.  We do not care if
    // uninvolved lower-level registers float. 
    if((sts=m_calfactors.activate(head)) != STS_OK)
        return (sts);
    if((sts=m_conn_object.activate(head)) != STS_OK)
        return (sts);
    if((sts=m_levels_freq_object.activate(head)) != STS_OK)
        return (sts);
    if((sts=m_calc_object.activate(head)) != STS_OK)
        return (sts);

    // Now restore the lower-level states.  This should sync up
    // all the registers with the above states and gate the necessary ones on
    if((sts=m_measure_object.activate(head)) != STS_OK)
        return (sts);
    if((sts=m_th_manager.activate(head)) != STS_OK)
        return (sts);

    // Now finish up with stuff that is calculated, rather than stored
    if ( MM_VECTOR_TWOPORT == m_measure_object.get_meas_mode() )
        {
        WORD meas_port = m_conn_object.get_gen_port_assignment(LOCAL_OSC);
        sts = set_glbl_twoport_cals( head, meas_port, m_2port_cur_src[head-1] );
        if (STS_OK != sts) return (sts);
        }
    else     memset ( &glbl_st, 0, sizeof ( RFP_TM_OBJ_STATUS ) );

    DBX_END();
    return STS_OK;
    }

LWORD RFP_TM_OBJECT::deactivate    ( WORD head )
    {
    LWORD sts =STS_OK;
    WORD  i;
    
    DBX_BEGIN("TM_OBJECT.deactivate");

    // First store the local stuff
    m_2port_cur_src[head-1] = glbl_st.tm_2p_src_port;

    // Now store the hardware settings
    if((sts=m_conn_object.deactivate(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_th_manager.deactivate(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_levels_freq_object.deactivate(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_measure_object.deactivate(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_calc_object.deactivate(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_calfactors.deactivate(head)) !=STS_OK)
        { DBX_END(); return sts;}

    // Lastly, gate all the ports off
    for ( i = 1; i <= RFP_MAX_PORTS; i++ )  m_th_manager.gate_port_off ( i );

    m_cur_ss_valid = (BOOL *) NULL; 

    DBX_END()
    return sts;
    }

LWORD RFP_TM_OBJECT::init_board(BOOL full_reset)
    {
    LWORD sts =NO_HEAD;

    DBX_BEGIN("TH_OBJECT.init_board");
    DEBUG_(printf("Full_reset=%d\n",full_reset));
    if((sts = m_th_manager.set_head_mux_reg()) == NO_HEAD)
        {DBX_END(); return(sts);}
    else if(full_reset)
        {
            m_pm_object.reset_board();//Reset board hardware
        }
    m_pm_object.init_ref_clk();//set up ref clock to RF2, 20Mhz
    DBX_END();
    return(sts);            
    }

// This is done per head.  There is always an active head
LWORD RFP_TM_OBJECT::init_hw       ( VOID )
    {
    LWORD sts = STS_OK;
    
    DBX_BEGIN("TM_OBJECT.init_hw");
    // We do these inits here, even though we did them in the 'init' routine
    m_pm_object.init_hw();      
    sts = m_gpib_ch0.init_hw(); 
    sts = m_gpib_ch1.init_hw();
    rfp_internal_wait ( DEVICE_CLR_SECONDS );

    m_gpib_ch0.ltx_only_glbl_dev_clr();
    m_gpib_ch1.ltx_only_glbl_dev_clr();
    m_gpib_ch0.ltx_only_remote_enable(YES);
    m_gpib_ch1.ltx_only_remote_enable(YES);
    rfp_internal_wait ( DEVICE_CLR_SECONDS );
   
    m_th_manager.init_hw();
    sts = m_levels_freq_object.init_hw();
    sts = m_measure_object.init_hw();
    sts = m_conn_object.init_hw();
    sts = m_calfactors.init_hw();
    
    DBX_END();
    return(sts);
    }
LWORD RFP_TM_OBJECT::reinit(WORD head)
    {
    WORD i;
    LWORD sts =STS_OK; 
    
    DBX_BEGIN("TM_OBJECT.reinit");
    if(head ==RFP_HEAD_A)
        {
        for(i=0; i<m_num_ss; i++)    m_a_ss_valid[i] = NO; 
        }
    else if(head ==RFP_HEAD_B)
        {
        for(i=0; i<m_num_ss; i++)    m_b_ss_valid[i] = NO;
        }
    
    if((sts=m_conn_object.reinit(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_th_manager.reinit(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_levels_freq_object.reinit(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_calfactors.reinit(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_measure_object.reinit(head)) !=STS_OK)
        { DBX_END(); return sts;}
    if((sts=m_calc_object.reinit(head)) !=STS_OK)
        { DBX_END(); return sts;}
    DBX_END();
    return STS_OK;
    }

VOID RFP_TM_OBJECT::init_hw_for_inventory( VOID )
    {
    m_th_manager.init_hw_for_inventory();
    }

LWORD RFP_TM_OBJECT::disable_cal_mode (WORD head)
    {
    // The head can be either 1 or 2
    LWORD sts = STS_OK;
    
    DBX_BEGIN("TM_OBJECT.enable_cal_mode");
    if ( head != 0 ) m_cal_mode[head-1] = FALSE;
    DBX_END();
    return sts;    
    }

LWORD RFP_TM_OBJECT::enable_cal_mode (WORD head)
    {
    // The head can be either 1 or 2
    LWORD sts = STS_OK;
    
    DBX_BEGIN("TM_OBJECT.enable_cal_mode");
    if ( head != 0 ) m_cal_mode[head-1] = TRUE;
    DBX_END();
    return sts;    
    }

////////////////////////////RESET_RFP/////////////////////
//
//  If reset_all, then need to call pm_object.init_hw first, since it resets
//     the board requiring the GPIB chips to be set up again. Otherwise call
//     pm_object.reset_rfp which resets the PM interface and REF clock.
//
//  gpib_chx.init_hw takes about 110ms to run and is only done on reset_all
//    It must be done before we can talk to the generators.
//
//  th_manager.init_hw is called next to reset all ports.
//
//  conn_object.init_hw is called which attempts to disconnect
//  everything again which
//    doesn't hurt anything, but is called to update it's port state for
//    all ports to disconnected and for all generators to unassigned.
//
//  measure_object.init_hw is called to stop FIFO (if it is running), clear
//    any meas errors, init the samples and divider, and empty the FIFO if
//    anything is left in it.
//
//  levels_freq_obj.init_hw is called to initialize generators. Otherwise 
//    levels_freq_obj.reset_rfp is called to notify that rfp reset has occurred.
//
//
LWORD  RFP_TM_OBJECT::reset_rfp ( RFP_RESET_TYPE type )
    {
    LWORD sts = STS_OK;
    LWORD x;
    INT gpib_sts;//We throw it away, but it's here because RF3G uses it
    
    DBX_BEGIN("TM_OBJECT.reset_rfp");

    // Turn off the calibration mode to turn on software licensing    
    disable_cal_mode ( get_current_head() );

    // Disconnect all the ports before reinitializing them
    for(x=0; x < RFP_MAX_PORTS; x++)
        {
        disconnect(RFP_SRC_AND_MEAS, x+1);
        }
    

    if(type == RFP_ALL)
        {
        m_pm_object.init_hw();
        gpib_sts=m_gpib_ch0.init_hw();
        gpib_sts=m_gpib_ch1.init_hw();
        }
    else     m_pm_object.reset_rfp();
     
    m_th_manager.init_hw();
    m_conn_object.init_hw();
    rfp_init_alarms_faults();
    m_conn_object.init_hw();
    m_measure_object.init_hw();
    m_calfactors.init_hw();

    if((type == RFP_ALL) || (type == RFP_GEN))
        {
        #ifdef VXWORKS    
        taskDelay((INT) (0.020 * sysClkRateGet()));
        #endif	/* VXWORKS */
        
        sts = m_levels_freq_object.init_hw (); 
        }
    else sts = m_levels_freq_object.reset_rfp (); 

    //  If the rfp is not reset or if "reset rfp" is excuted before
    //  connecting source and measure ports, then the rfp is settled within the
    //  18ms wait time.
    //  
    //  If "reset rfp -all" is executed before connecting source and
    //  measure ports, then the rfp usually is not settled after 18ms and may
    //  require up to 100ms to settle.  The first 50ms or more it looks as if
    //  there is no signal at all.
    //  
    //  If "reset rfp and generators" is executed before connecting source
    //  and measure ports, then the rfp usually is settled after 18ms, but
    //  occasionally (1/3 times) may require up to 50ms to settle.
    if      (type == RFP_ALL)  rfp_internal_wait ( 0.1  );
    else if (type == RFP_GEN)  rfp_internal_wait ( 0.05 );
    else ;  // Do nothing and rely on wait for rfp to settle

    DBX_END();
    return sts;
    }

        

/*-h- LWORD RFP_TM_OBJECT::gate_src_port ( WORD port, RFP_GATE_MODES on_off ) 
 * 
 *       port   - The port to gate
 *       on_off - Whether to gate it on or off
 *
 *  Gates a source port on or off.
 */
LWORD RFP_TM_OBJECT::gate_src_port ( WORD port, RFP_GATE_MODES on_off )
    {
    LWORD sts = STS_OK;
    sts = m_conn_object.enable_src( port ,on_off);
#ifdef DEBUG
    // SQA self-test
    RFP_STATUS s;
    get_status ( &s );
    RFP_PORT_STATE port_state = s.port_status[port-1].state;
    if ( (STS_OK == sts) && (PORT_IS_SRC(port_state)) )
        {
        // We can not ensure the gate is on or off until both the user and
        // ltx-only gate on or off are set.
        if(on_off == RFP_GATE_ON)
            {
            if ( ! PORT_SRC_ENABLED(port_state) )
                {
                // Try gating the ltx only on and try again
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFP_GATE_ON);
                get_status ( &s );
                port_state = s.port_status[port].state;
                if ( ! PORT_SRC_ENABLED(port_state) )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    }
                // set it back to what it was
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFP_GATE_OFF);
                }
            }
        else // Port not enabled
            {
            if ( PORT_SRC_ENABLED(port_state) )
                {
                // Try gating the ltx only off and try again
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFP_GATE_OFF);
                get_status ( &s );
                port_state = s.port_status[port].state;
                if ( PORT_SRC_ENABLED(port_state) )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    }
                // set it back to what it was
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFP_GATE_ON);
                }
            }
        }
#endif // DEBUG
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::gate_ltx_only_src_port ( WORD port, RFP_GATE_MODES on_off ) 
 * 
 *       port   - The port to gate
 *       on_off - Whether to gate it on or off
 *
 *  Gates a source port on or off.  This refers to the gating
 *  which controls the levels-freq object controlled gating.
 */
LWORD RFP_TM_OBJECT::gate_ltx_only_src_port ( WORD port, RFP_GATE_MODES on_off )
    {
    LWORD sts = STS_OK;
    sts = m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, on_off);
    return sts;
    }



/*-h- LWORD RFP_TM_OBJECT::wait_to_settle ( FLOAT timeout, BOOL *is_settled ) 
 * 
 *  Waits until either the timeout or until the generators are settled.
 */
LWORD RFP_TM_OBJECT::wait_to_settle ( FLOAT timeout, BOOL *is_settled )
    {
    LWORD sts = STS_OK;
    FLOAT seconds_per_poll = .001;  // 1 mSec wait
    
    RFP_TIME_TYPE start_time;
    
    *is_settled = FALSE;
    start_time = rfp_get_current_time();
    while ( ( STS_OK == sts ) &&
            ( FALSE == *is_settled ) &&
            ( (DOUBLE)timeout > rfp_get_time_elapsed (start_time) ) )
        {
        DEBUG_( printf ( "Time elapsed (ms) = %f\n", rfp_get_time_elapsed (start_time)/1000.0) );
        sts = m_levels_freq_object.get_settle_status(is_settled);
        
        if ( FALSE == *is_settled ) rfp_internal_wait ( seconds_per_poll );
        }
    
    return sts; 
    }

LWORD RFP_TM_OBJECT::get_settle_status ( BOOL *settled )
    {
    LWORD sts = STS_OK;
    sts = m_levels_freq_object.get_settle_status(settled);
    return sts; 
    }

LWORD  RFP_TM_OBJECT::enable_lo(RFP_LO_USE type) 
     { 
     LWORD sts = STS_OK;
     sts = m_conn_object.enable_lo(type);
     return sts; 
     }

LWORD  RFP_TM_OBJECT::conn_source(RFP_CONN_SRC_OPTIONS opt, WORD port)
    {
    LWORD sts = STS_OK; 
    if ( STS_OK == sts ) sts = m_conn_object.conn_source(opt, port);
    if ( STS_OK == sts ) sts = m_levels_freq_object.set_port_gate_off(
                               port, RFP_SOURCE, &m_conn_object);
#ifdef DEBUG
     if ( STS_OK == sts )
         {
         // SQA self-test
         RFP_PORT_STATE port_state = m_conn_object.get_port_state ( port );
         switch (opt)
             {
             case SRC_RF:
                 if ( ! PORT_IS_RF(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             case SRC_AUX:
                 if ( ! PORT_IS_AUX(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             case SRC_TWOTONE:
                 if ( ! PORT_IS_TT(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             default:
                 sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             }
         }
#endif //DEBUG
    return sts;
    }

LWORD  RFP_TM_OBJECT::conn_meas(RFP_CONN_MEAS_OPTIONS opt, WORD port)
    {
    LWORD sts = STS_OK; 
    if ( STS_OK == sts ) sts = m_conn_object.conn_meas(opt, port);
    //    if ( STS_OK == sts ) sts = m_levels_freq_object.set_port_gate_off(
    //                         port, RFP_MEASURE, &m_conn_object);
#ifdef DEBUG
     if ( STS_OK == sts )
         {
         // SQA self-test
         RFP_PORT_STATE port_state = m_conn_object.get_port_state ( port );
         switch (opt)
             {
             case MEAS_SCALAR:
                 if ( ! PORT_IS_SCALAR(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             case MEAS_INCIDENT:
                 if ( ! PORT_IS_INCIDENT(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             case MEAS_REFLECTED:
                 if ( ! PORT_IS_REFLECTED(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             default:
                 sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             }
         }
#endif //DEBUG
    return sts;
    }

LWORD  RFP_TM_OBJECT::disconnect( RFP_CONNECT_TYPE type, WORD port)
    {
    LWORD sts = STS_OK; 
    // First we gate off the port, then disconnect it.
    if ( STS_OK == sts ) sts = m_levels_freq_object.disconnect_mod(
                               port, type, &m_conn_object, &m_th_manager);
    if ( STS_OK == sts ) sts = m_levels_freq_object.set_port_gate_off(
                               port, type, &m_conn_object);
    if ( STS_OK == sts ) sts = m_conn_object.disconnect(port, type);
#ifdef DEBUG
     if ( STS_OK == sts )
         {
         // SQA self-test
         RFP_PORT_STATE port_state = m_conn_object.get_port_state ( port );
         switch (type)
             {
             case RFP_SOURCE:
                 if ( PORT_IS_SRC(port_state) ) sts_fail
                                                    ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             case RFP_MEASURE:
                 if ( PORT_IS_MEAS(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             case RFP_SRC_AND_MEAS:
                 if ( PORT_IS_CONNECTED(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             default:
                 sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                 break;
             }
         }
#endif //DEBUG
    return sts;
    }


LWORD RFP_TM_OBJECT::get_gen_freq ( RF_GEN_TYPE gen, DOUBLE *freq )
    {
    return  ( m_levels_freq_object.get_gen_freq ( gen, freq ) );
    }

LWORD RFP_TM_OBJECT::get_gen_level ( RF_GEN_TYPE gen, FLOAT *level )
    {
    return  ( m_levels_freq_object.get_gen_level ( gen, level ) );
    }

/*-h- LWORD RFP_TM_OBJECT::fast_mode(RFP_RANGE_MODE mode, FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 ) 
 * 
 *       mode      - Which fast range mode?
 *       maxl1     - Max level at port output (dBm)
 *       maxl2     - Max level (twotone aux) at port output (dBm)
 *       minl1     - Min level at port output (dBm)
 *       minl2     - Min level (twotone aux) at port output (dBm)
 *
 *  This function implements fast mode for both onetone and twotone.
 *
 *  At this point, we do not know if we are sourcing onetone or twotone.  
 *  We pass the connect object to the levels_freq_object, and it decides.
 */
LWORD  RFP_TM_OBJECT::fast_mode(BOOL l1_spec, BOOL l2_spec, RFP_RANGE_MODE mode, 
                                FLOAT maxl1, FLOAT maxl2, 
                                FLOAT minl1, FLOAT minl2 ) 
    { 
    LWORD sts = STS_OK; 
    WORD  port;
    
    for ( WORD i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];
        sts = m_levels_freq_object.fast_mode(&m_conn_object,
                                             l1_spec, l2_spec, port, mode,  
                                             maxl1, maxl2, minl1, minl2 ) ;
        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Port %d error %s\n", 
                      port,  rfp_sts_msg(sts) );
            break;
            }
        }
    return sts; 
    }

LWORD  RFP_TM_OBJECT::standard_mode(BOOL use_maxl1, BOOL use_maxl2, 
    RFP_VOLTS_DBM max_units, FLOAT maxl1, FLOAT maxl2 ) 
    { 
    LWORD sts = STS_OK; 
    WORD  port, i;
    
    for ( i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];

        sts = m_levels_freq_object.standard_mode ( &m_conn_object,
                                                   port, max_units,
                                                   use_maxl1, use_maxl2, maxl1, maxl2,
                                                   NO, NO, 0, 0 );

        if ( STS_OK != sts ) 
            {
            printf ( "Error: Port %d error %s\n", port,  rfp_sts_msg(sts) );
            break;
            }
        }
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        sts = sqa_standard_mode( use_maxl1 );
        }
#endif //DEBUG
    return sts; 
    }

LWORD  RFP_TM_OBJECT::src_lev_freq(RFP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
          FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2) 
    { 
    LWORD sts = STS_OK; 
    WORD  port;
    
    for ( WORD i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];

        sts = m_levels_freq_object.src_lev_freq ( &m_calfactors, &m_conn_object,
                   port, units, use_fl2, use_f2_offset,
                   level_l1, level_l2, freqf1, freqf2) ;
        if ( STS_OK != sts ) 
            {
            printf ( "Error: Port %d error %s\n", 
                      port,  rfp_sts_msg(sts) );
            break;
            }
        }
#ifdef DEBUG
    if ( STS_OK == sts ) 
        {
        sts = sqa_src_lev_freq ( units, use_fl2, use_f2_offset,
                                 level_l1, level_l2, freqf1, freqf2);
        }
#endif //DEBUG
    return sts; 
    }

LWORD  RFP_TM_OBJECT::set_src_phase(SHORT_GEN_TYPE gen_type, RFP_ANGLE_UNITS units, FLOAT phase)
    { 
    LWORD sts = STS_OK; 
    WORD  port;
    FLOAT phase_rad;

    if ( RFP_DEGREE == units ) phase_rad = (RFP_PI * phase) / 180 ;
    else                       phase_rad = phase;

    for ( WORD i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];
        sts = m_levels_freq_object.set_src_phase(&m_conn_object,port,gen_type,phase_rad);
        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Port %d error %s\n", port, rfp_sts_msg(sts) );
            break;
            }
        }
    return sts; 
    }

/*-h- LWORD RFP_TM_OBJECT::set_oneport_vector( RESBW_MODE resbw, FLOAT level, DOUBLE freq, RFP_VOLTS_DBM level_flag ) 
 * 
 *       resbw      - The resbw mode to set
 *       level      - The max level output of the port
 *       freq       - The freq to do the test at
 *       units      - The volts or dbm input for the max level
 *
 *  This sets up the oneport vector hardware.
 */
LWORD  RFP_TM_OBJECT::set_oneport_vector( RESBW_MODE resbw, FLOAT level,
                                          DOUBLE freq, RFP_VOLTS_DBM units )
    {
    LWORD sts = STS_OK;
    WORD  port = 0;
    WORD  i;

    for ( i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];

        // Disconnect, and make sure the module is completely disconnected
        if ( STS_OK == sts ) sts = disconnect( RFP_SRC_AND_MEAS, port );
        if ( STS_OK == sts ) sts = m_conn_object.make_sure_module_is_available(port);

        // Set the source(s) to standard mode with onetone sourcing
        if ( STS_OK == sts ) sts = m_conn_object.conn_source(SRC_RF, port) ; 
        if ( STS_OK == sts )
            {
            sts = m_levels_freq_object.standard_mode ( &m_conn_object,
                                                       port, units,
                                                       NO, NO, level, 0,
                                                       NO, NO, freq,  0 );
            }

        if ( STS_OK == sts ) 
            {
            sts = m_levels_freq_object.src_lev_freq ( &m_calfactors, &m_conn_object,
                                                      port, units, NO, NO,
                                                      level, 0.0, freq, 0.0) ;
            }

        // Hook up the measure incident to this port.  
        if ( STS_OK == sts ) sts = m_conn_object.conn_meas ( MEAS_INCIDENT, port );

        if ( STS_OK != sts )  break;
        }

    // Now set up the measure module
    if ( STS_OK == sts )
        {
        sts = set_digitizer_meas ( resbw, units, level, freq, 
                                   MODE_CW, MEAS_INCIDENT, MM_VECTOR_ONEPORT );
        }

    if ( STS_OK != sts ) printf ( "Error: Port %d error %s\n", port,  rfp_sts_msg(sts) );
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::set_twoport_vector( RESBW_MODE resbw, FLOAT level, RFP_VOLTS_DBM dut_gain_units, FLOAT dut_gain, DOUBLE freq, RFP_VOLTS_DBM level_flag ) 
 * 
 *       resbw          -
 *       level          -
 *       dut_gain_units -
 *       dut_gain       -
 *       freq           -
 *       level_flag     -
 *
 *  We are setting the TM into a position where the following table holds:
 *
 *    Port          Gen        Coupler
 *    ====          ===        =======
 *     A            LO         reflected
 *     B            RF         does not matter
 */
LWORD RFP_TM_OBJECT::set_twoport_vector( RESBW_MODE resbw, FLOAT level,
                                         RFP_VOLTS_DBM dut_gain_units, FLOAT dut_gain,
                                         DOUBLE freq, RFP_VOLTS_DBM level_flag )
    {
    LWORD sts = STS_OK;
    WORD  portA  = 0;
    WORD  portB = 0;
    FLOAT meas_level;
    FLOAT src_level;
    WORD  hd = get_current_head();
    RFP_CONN_MEAS_OPTIONS  meas_conn = MEAS_REFLECTED;

    // Get the ports and check to make sure they are on the same module
    portA  = port_list.ports[0];
    portB  = port_list2.ports[0];
    if ( m_th_manager.get_module_from_port( portA ) != m_th_manager.get_module_from_port( portB ) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_TWOPORT_PORTS_ON_DIFF_MODS );
        }
   
    // Resolve the dut gain and level into dbm to get this out of the way
    if ( STS_OK == sts ) sts = any_level_units_to_dbm ( level_flag, level, &src_level );
    if ( STS_OK == sts ) sts = any_level_units_to_dbm ( dut_gain_units,
                                                        dut_gain, &dut_gain );
    dut_gain_units = RFP_DBM;
    level_flag     = RFP_DBM;
    
    // Disconnect, and make sure the module is completely disconnected
    if ( STS_OK == sts ) sts = disconnect( RFP_SRC_AND_MEAS, portA );
    if ( STS_OK == sts ) sts = disconnect( RFP_SRC_AND_MEAS, portB );
    if ( STS_OK == sts ) sts = m_conn_object.make_sure_module_is_available(portA);
    if ( STS_OK == sts ) sts = m_conn_object.make_sure_module_is_available(portB);

    // Set the source(s) to standard mode with onetone sourcing on the first port
    if ( STS_OK == sts ) sts = m_conn_object.conn_source(SRC_RF, portB) ; 
    if ( STS_OK == sts )
        {
        sts = m_levels_freq_object.standard_mode ( &m_conn_object,
                                                   portB, level_flag,
                                                   NO, NO, src_level, 0,
                                                   NO, NO, freq,  0 );
        }
    if ( STS_OK == sts ) 
        {
        sts = m_levels_freq_object.src_lev_freq ( &m_calfactors, &m_conn_object,
                                                  portB, level_flag, NO, NO,
                                                  src_level, 0.0, freq, 0.0) ;
        }

    // Hook up the measure reflected to the first port.  
    if ( STS_OK == sts ) sts = m_conn_object.conn_meas ( meas_conn, portA );

    // Figure the measure level using the src_level and the dut_gain.
    // If the dut gain is negative(loss), then do not reduce the meas level so
    // the incident (pre-dut) measurement is not clipped.
    if ( 0 > dut_gain )  meas_level = src_level;
    else                 meas_level = src_level + dut_gain;
    
    // Now set up the measure module
    if ( STS_OK == sts )
        {
        sts = set_digitizer_meas ( resbw, level_flag, meas_level, freq, 
                                   MODE_CW, meas_conn, MM_VECTOR_TWOPORT );
        }

    // Now set the global twoport calfactors
    // Now set up the measure module
    if ( STS_OK == sts )
        {
        sts = set_glbl_twoport_cals( hd, portA, portB) ;
        }
    
    if ( STS_OK != sts ) printf ( "Error: Ports %d and %d error %s\n", portA, portB, rfp_sts_msg(sts) );
    return sts;
    }

LWORD  RFP_TM_OBJECT::set_digitizer_meas ( RESBW_MODE resbw, RFP_VOLTS_DBM units, FLOAT level,
                        DOUBLE freq, RFP_ATTEN_PATH_MODE mode,
                        RFP_CONN_MEAS_OPTIONS meas_type, RFP_MEASURE_MODE meas_mode) 
    { 
    LWORD sts = STS_OK; 
    WORD  port;
    INT   first, last;
    WORD  gen_set;
    RFP_PORT_STATE port_state;
    DOUBLE if_freq, lo_freq;
    FLOAT port_dbmlevel;
    FLOAT meas_calfactor;
    RFP_MEASURE_PATHS     meas_path;
    RF_GEN_SHORT_STS      conn_sts = GEN_MEASURING;
    WBIF_OUTPUT_OPTS      opt = RFP_ONBOARD_DIGITIZER;
    WORD                  hd = get_current_head();

    for ( WORD i = 0; i < port_list.length; i++ )
        {
        // Get port 
        port = port_list.ports[i];

        // Fault if the lo gen is not connected as measure
        gen_set = m_conn_object.get_port_gen_assignment ( port );
        if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
            }
        port_state = m_conn_object.get_port_state ( port );
        if ( PORT_IS_NOT_MEAS(port_state) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_LO_IS_SOURCE);
            return sts;
            } 
        
        // Set the measure params for the LO 
        if ( STS_OK == sts )
            {
            sts = any_level_units_to_dbm ( units, level, &port_dbmlevel );
            }

        // Scalar measure modes can be a scalar measure on either scalar, incident, or
        // reflected paths
        if ( (MM_SCALAR      == meas_mode) ||
             (MM_FREQUENCY   == meas_mode) ||
             (MM_PHASE_NOISE == meas_mode) )
            {
            if (MEAS_SCALAR == meas_type) 
                {
                if      (PORT_IS_INCIDENT(port_state)  ) meas_type = MEAS_INCIDENT;
                else if (PORT_IS_REFLECTED(port_state) ) meas_type = MEAS_REFLECTED;
                else ; // Leave meas_type alone
                }
            else sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            }

        get_first_and_last_meas_path_index ( conn_sts, &first, &last,
                                             mode, opt, meas_type );

        // This condition can be true for either vector or incident/reflected
        if ( (MEAS_REFLECTED == meas_type) || (MEAS_INCIDENT == meas_type) )
            {
            // If it is a vector measurement, take out the frequency response
            // and range with that level instead.
            get_atten_vector_measure_path ( hd, port, first, last,
                                            port_dbmlevel, freq, &meas_path );
            }
        else   // Scalar path
            {
            // Search through the global tables to find the measure path.
            get_atten_measure_path ( hd, port, first, last,
                                     port_dbmlevel, freq, &meas_path );
            }

        // Get the LO frequency
        if_freq =  global_resbw_tab.get_if_freq( resbw );
        m_levels_freq_object.get_lo_offset_freq ( freq, if_freq, &lo_freq );

        if ( STS_OK == sts )
            {
            sts = m_levels_freq_object.set_measure ( 
                      port, port_dbmlevel, lo_freq, freq, meas_path );
            }
        
        // Now set the parameters on the measure object so it can check
        // to make sure the measure agrees with the setup and update the
        // calfactor.
        if ( STS_OK == sts )
            {
            // Temporary kludge to avoid a calfactor problem.  Note that this
            // will throw off the time-domain data.
            if      ( MM_VECTOR_ONEPORT == meas_mode ) meas_calfactor = 0.0;
            else if ( MM_VECTOR_TWOPORT == meas_mode ) meas_calfactor = 0.0;
            else
                {
                sts = m_calfactors.get_measure_cal ( hd, port, meas_path, freq,
                                                     if_freq, &meas_calfactor );
                }
            }
        m_measure_object.update_measure_path      ( meas_path );
        m_measure_object.update_measure_calfactor ( meas_calfactor );

        // Now set the amplifier on the pld
        m_measure_object.set_pld_amp (
            meas_gain_path[meas_path].get_component(IF_PGA_GAIN_STAGE) );

        // Set up the measure module registers
        if ( STS_OK == sts )
            {
            sts = m_measure_object.set_meas_type ( port, resbw, meas_mode );
            }

        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Port %d error %s\n",
                      port,  rfp_sts_msg(sts) );
            break;
            }
        }
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        // SQA self-test
        RFP_STATUS s;
        get_status ( &s );
        
        if ( s.meas_status.meas_path  != meas_path      )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.meas_mode  != meas_mode      ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.resbw      != resbw          ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.calfactor  != meas_calfactor ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        }
#endif // DEBUG
    return sts; 
    }



LWORD  RFP_TM_OBJECT::set_noise_meas ( RFP_NOISE_CALCS fig_fact, RFP_VOLTS_DBM units, 
                                       FLOAT gain, DOUBLE freq ) 
    { 
    LWORD sts = STS_OK; 
    RFP_NOISE_CALCS f;
    WORD  port;
    INT   first, last;
    WORD  gen_set;
    RFP_PORT_STATE port_state;
    DOUBLE if_freq, lo_freq;
    FLOAT port_dbmlevel;
    FLOAT noise_fig_cal;
    FLOAT gain_bw_cal;
    FLOAT dut_available_gain_db = 0.0;
    RFP_MEASURE_PATHS     meas_path;
    RESBW_MODE            resbw     = RFP_RMS_NOISE;
    RFP_ATTEN_PATH_MODE   mode      = MODE_CW;
    RFP_MEASURE_MODE      meas_mode = MM_NOISE;
    WBIF_OUTPUT_OPTS      opt       = RFP_ONBOARD_DIGITIZER;
    RF_GEN_SHORT_STS      conn_sts  = GEN_MEASURING;
    RFP_CONN_MEAS_OPTIONS meas_type = MEAS_SCALAR;
    WORD                  hd = get_current_head();
    FLOAT                 NOISE_PER_HZ = -174.0;  // dBm/Hz
    FLOAT                 NOISE_BW     = 64000;   // Filter bw Hz
    FLOAT                 noise_floor;
    FLOAT                 meas_calfactor;

    f = fig_fact;  // We do not care, just keep the compiler happy

    for ( WORD i = 0; i < port_list.length; i++ )
        {
        // Get port 
        port = port_list.ports[i];

        // Fault if the lo gen is not connected as measure
        gen_set = m_conn_object.get_port_gen_assignment ( port );
        if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
            return sts;
            }
        port_state = m_conn_object.get_port_state ( port );
        if ( PORT_IS_NOT_MEAS(port_state) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_LO_IS_SOURCE);
            return sts;
            } 
        
        // Get dut available gain from the gain and units
        if ( RFP_DBM == units ) dut_available_gain_db = gain;
        else if ( gain <= 0 )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_LVL_VALUE );
            return sts;
            }
        else   dut_available_gain_db = pwrGainToDb(gain);

        // Get the LO frequency
        if_freq =  global_resbw_tab.get_if_freq( resbw );
        m_levels_freq_object.get_lo_offset_freq ( freq, if_freq, &lo_freq );

        // Figure out the port dbmlevel from the dut gain and noise floor
        noise_floor = NOISE_PER_HZ + (10.0 * log10(NOISE_BW));
        port_dbmlevel = noise_floor + dut_available_gain_db;
        
        // Search through the global tables to find the measure path and calfactor
        get_first_and_last_meas_path_index ( conn_sts, &first, &last,
                                             mode, opt, meas_type );
        get_atten_measure_path ( hd, port, first, last,
                                 port_dbmlevel, freq, &meas_path );
        sts = m_calfactors.get_measure_cal (
            hd, port, meas_path, freq, if_freq, &meas_calfactor );
        if ( STS_OK != sts )  return sts;

        // Set the measure params for the LO 
        sts = m_levels_freq_object.set_measure ( 
                      port, port_dbmlevel, lo_freq, freq, meas_path );
        if ( STS_OK != sts )  return sts;
        
        // Now set the parameters on the measure object so it can check
        // to make sure the measure agrees with the setup and update the
        // calfactor.
        sts = m_calfactors.get_noise_fig_cal ( hd, port, meas_path, freq, &noise_fig_cal );
        if ( STS_OK != sts )  return sts;

        sts = m_calfactors.get_gain_bw_cal  ( hd, port, meas_path, freq, &gain_bw_cal );
        if ( STS_OK != sts )  return sts;

        m_measure_object.update_measure_path      ( meas_path );
        m_measure_object.update_measure_calfactor ( meas_calfactor );
        m_measure_object.update_noise_fig_cal     ( noise_fig_cal );
        m_measure_object.update_gain_bw_cal       ( gain_bw_cal   );
        m_measure_object.update_dut_gain          ( dut_available_gain_db );

        // Now set the amplifier on the pld
        m_measure_object.set_pld_amp (
            meas_gain_path[meas_path].get_component(IF_PGA_GAIN_STAGE) );

        // Set up the measure module registers
        sts = m_measure_object.set_meas_type ( port, resbw, meas_mode );
        if ( STS_OK != sts )  return sts;
        }
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        // SQA self-test
        RFP_STATUS s;
        get_status ( &s );
        
        if ( s.meas_status.meas_path  != meas_path      )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.meas_mode  != meas_mode      ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.resbw      != resbw          ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.calfactor  != meas_calfactor ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.noise_fig  != noise_fig_cal  ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.gain_bw    != gain_bw_cal    ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.dut_gain   != dut_available_gain_db )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        }
#endif // DEBUG
    return sts; 
    }


LWORD  RFP_TM_OBJECT::set_wbif_meas ( WBIF_IF_SPEC spec, DOUBLE mix_freq, RFP_VOLTS_DBM units, 
                      FLOAT level, DOUBLE freq, RFP_ATTEN_PATH_MODE mode, RFP_MEASURE_MODE wbif_mode ) 
    { 
    LWORD sts = STS_OK; 
    WORD  port;
    INT   first, last;
    WORD  gen_set;
    RFP_PORT_STATE port_state;
    DOUBLE lo_freq, if_freq;
    FLOAT port_dbmlevel;
    FLOAT                 meas_calfactor = 0.0;  // Does not matter.
    RESBW_MODE            resbw = RFP_RESBW_28;  // Does not matter.
    RFP_MEASURE_PATHS     meas_path;
    WBIF_OUTPUT_OPTS      opt;
    RF_GEN_SHORT_STS      conn_sts = GEN_MEASURING;
    RFP_CONN_MEAS_OPTIONS meas_type = MEAS_SCALAR;
    WORD                  hd = get_current_head();

    for ( WORD i = 0; i < port_list.length; i++ )
        {
        // Get port and see which hardware is present for wbif ranging
        port = port_list.ports[i];
        if ( tm_inv_iu_elem_present ( hd, "rfp_wbif",port,&sts ) )
            {
            opt = RFP_WBIF_NEW_HW;
            }
        else  opt  = RFP_WBIF_OUTPUT;
        
        if ( STS_OK != sts ) return sts;
        
        // Fault if the lo gen is not connected as measure
        gen_set = m_conn_object.get_port_gen_assignment ( port );
        if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
            return sts;
            }
        port_state = m_conn_object.get_port_state ( port );
        if ( PORT_IS_NOT_MEAS(port_state) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_LO_IS_SOURCE);
            return sts;
            } 
        
        if ( STS_OK == sts )
            {
            sts = any_level_units_to_dbm ( units, level, &port_dbmlevel );
            }

        // MM_WBIF can be a scalar measure on either scalar, incident, or
        // reflected paths
         if (MM_WBIF == wbif_mode)
            {
            if (MEAS_SCALAR == meas_type)
                {
                if      (PORT_IS_INCIDENT(port_state)  ) meas_type = MEAS_INCIDENT;
                else if (PORT_IS_REFLECTED(port_state) ) meas_type = MEAS_REFLECTED;
                else ; // Leave defaults alone
                }
            else sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            }

        // Search through the global tables to find the measure path
        get_first_and_last_meas_path_index ( conn_sts, &first, &last,
                                             mode, opt, meas_type );

        // This condition can be true for either vector or incident/reflected
        if ( (MEAS_REFLECTED == meas_type) || (MEAS_INCIDENT == meas_type) )
            {
            // If it is a vector measurement, take out the frequency response
            // and range with that level instead.
            get_atten_vector_measure_path ( hd, port, first, last,
                                            port_dbmlevel, freq, &meas_path );
            }
        else   // Scalar path
            {
            // Search through the global tables to find the measure path.
            get_atten_measure_path ( hd, port, first, last,
                                     port_dbmlevel, freq, &meas_path );
            }

        // Get the LO frequency
        if ( LO_SPEC == spec )
            {
            lo_freq = mix_freq;
            if ( lo_freq > freq ) if_freq = lo_freq - freq;
            else                  if_freq = freq    - lo_freq;
            }
        else
            {
            m_levels_freq_object.get_lo_offset_freq ( freq, mix_freq, &lo_freq );
            if_freq = mix_freq;
            }

        // Set the measure params for the LO 
        if ( STS_OK == sts )
            {
            sts = m_levels_freq_object.set_measure ( 
                      port, port_dbmlevel, lo_freq, freq, meas_path );
            }
        
        // Now set the parameters on the measure object so it can check
        // to make sure the measure agrees with the setup and update the
        // calfactor.
        if ( STS_OK == sts )
            {
            // Temporary kludge to avoid a calfactor problem.  Note that this
            // will throw off the time-domain data.
            if      ( MM_VECTOR_ONEPORT == wbif_mode ) meas_calfactor = 0.0;
            else if ( MM_VECTOR_TWOPORT == wbif_mode ) meas_calfactor = 0.0;
            else
                {
                sts = m_calfactors.get_measure_cal ( hd, port, meas_path, freq,
                                                     if_freq, &meas_calfactor );
                }
            }

        // Now set the parameters on the measure object so it can check
        // to make sure the measure agrees with the setup
        m_measure_object.update_measure_path      ( meas_path );
        m_measure_object.update_measure_calfactor ( meas_calfactor );

        // Set up the measure module registers
        if ( STS_OK == sts )
            {
            sts = m_measure_object.set_meas_type ( port, resbw, wbif_mode );
            }

        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Port %d error %s\n",
                      port,  rfp_sts_msg(sts) );
            break;
            }
        }
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        // SQA self-test
        RFP_STATUS s;
        get_status ( &s );
        
        if ( s.meas_status.meas_path  != meas_path      )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.meas_mode  != wbif_mode      ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.resbw      !=  resbw   ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.calfactor  != meas_calfactor ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        }
#endif // DEBUG
    return sts; 
    }


LWORD  RFP_TM_OBJECT::set_clk_modulation( CLK_GEN_TYPE clk_gen,
                                          RFP_MODULATION_TYPES mod_typ )
    {
    LWORD   sts = STS_OK;
    sts = m_levels_freq_object.set_clk_modulation( clk_gen, mod_typ );
    return sts; 
    }
    
LWORD  RFP_TM_OBJECT::set_clk_lvl_freq( CLK_GEN_TYPE clk_gen, FLOAT level,
                                        DOUBLE freq, RFP_VOLTS_DBM level_flag )
    {
    LWORD   sts = STS_OK;
    sts = m_levels_freq_object.set_clk_lvl_freq( clk_gen, level, freq, level_flag );
    return sts; 
    }


LWORD  RFP_TM_OBJECT::set_clk_pa( CLK_GEN_TYPE clk_gen,
                                  RFP_PA_MODES pa_mode )
    {
    LWORD   sts = STS_OK;
    sts = m_levels_freq_object.set_clk_pa( clk_gen, pa_mode );
    return sts; 
    }
    
LWORD  RFP_TM_OBJECT::get_wbif_path_gain ( FLOAT *gain ) 
    { 
    LWORD   sts = STS_OK;
    RFP_MEASURE_MODE mode;

    mode = m_measure_object.get_meas_mode();
    if (MM_WBIF != mode)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
        }
    if ( STS_OK == sts ) *gain = m_measure_object.get_current_calfactor();
    
    return sts; 
    }

LWORD  RFP_TM_OBJECT::get_wbif_output_level (RFP_VOLTS_DBM units,
                                             FLOAT *max_output_level )
    {
    LWORD   sts = STS_OK;
    FLOAT   gain;
    sts = get_wbif_path_gain ( &gain );
    if ( STS_OK == sts ) sts = m_levels_freq_object.get_gen_port_level ( LOCAL_OSC, 
                                                                         max_output_level );
    if ( STS_OK == sts )
        {
        // all is dBm up to here.
        *max_output_level += gain;
        if      (RFP_VOLTS == units) *max_output_level = dbmToVolts (*max_output_level);
        else if (RFP_WATTS == units) *max_output_level = dbmToWatts (*max_output_level);
        else if (RFP_DBM   == units) ; // do nothing
        else sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        }
    return sts;
    }


LWORD  RFP_TM_OBJECT::meas_scalar ( RFP_MEASURE_MODE mode, RFP_LEVEL_CALCS calc,
                                    FLOAT *level, LWORD num_meas, WORD event ) 
    { 
    LWORD sts = STS_OK; 
    WORD  port = port_list.ports[0];
    FLOAT ans[2]       = {0.0,0.0};
    FLOAT local_ans[2] = {0.0,0.0};
    FLOAT loc_level;
    FLOAT magpow2;
    WORD hd;
    WORD e;
    DBX_BEGIN("RFP_TM_OBJECT::meas_scalar");
    e = event;
    hd = get_current_head();

    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RESBW_MODE resbw = m_measure_object.get_resbw();

    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    
    if ( NULL == level )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
        return sts;
        } 
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        DBX_END();
        return sts;
        } 

    // Fault if the lo gen is not connected.
    WORD  gen_set;
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    
    if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        DBX_END();
        return sts;
        }
        
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    *level = 0.0;
    global_phase = 0.0;
    magpow2      = 0.0;
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        sts = m_measure_object.meas_mode ( port, mode, &m_time_domain[hd-1][0] );
        if ( STS_OK != sts ) break;

        sts = m_calc_object.calc_scalar_level ( &m_time_domain[hd-1][0],
                                                calc, ans );
        if ( STS_OK != sts ) break;

        // Sum the vectors for average phase
        local_ans[0] += ans[0];
        local_ans[1] += ans[1];

        // Get the squared sum for the magnitude calculation
        magpow2 += (ans[0] * ans[0]) + (ans[1] * ans[1]);
        }

    // Get the vector average for phase and calculate phase in radians
    local_ans[0] = local_ans[0] / num_meas;
    local_ans[1] = local_ans[1] / num_meas;
    global_phase = atan2(local_ans[1], local_ans[0]);

    // Convert to magnitude and change the level units to dbm or watts
    loc_level    = sqrt( magpow2 / num_meas );
    m_calc_object.calc_scalar_units ( calc, loc_level, level );
    
    DBX_END();
    return sts; 
    }

// Returns the level.  Presumes a frequency measurement was just made, which
// sets this up.  This was done because the action packet code forced a
// separate function packet for returning level.
LWORD RFP_TM_OBJECT::get_scalar_level ( FLOAT *level, RFP_VOLTS_DBM units )
    {
    LWORD sts = STS_OK;
    if      ( RFP_VOLTS == units ) *level = global_voltlevel;
    else if ( RFP_DBM   == units ) *level = voltsToDbm   (global_voltlevel);
    else if ( RFP_WATTS == units ) *level = voltsToWatts (global_voltlevel);
    else sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
    return sts;
    }

// Returns the phase.  Presumes a level measurement was just made, which
// sets this up.  This was done because the action packet code forced a
// separate function packet for returning phase.
LWORD RFP_TM_OBJECT::get_scalar_phase ( FLOAT *phase, BOOL in_degrees )
    {
    FLOAT rad_to_deg = 180.0 / RFP_PI;
    if ( in_degrees == TRUE )  *phase = global_phase * rad_to_deg;
    else                       *phase = global_phase;
    return STS_OK;
    }
    
/*-h- LWORD RFP_TM_OBJECT::get_last_time_domain_data (RFP_VOLTS_DBM units, FLOAT *level, LWORD data_pts ) 
 * 
 *       units     - What are the units we want the data returned in?
 *       *level    - The array of levels to return
 *       data_pts - The number of data points to fill.
 *
 *  This routine takes advantage of the linked array of local variables to
 *  return the time domain data from the last measurement.  It walks along the
 *  time_domain array and copies the data into the output level array.
 *
 *  THE important assumption here is that the last measurement captured the time
 *  domain data in the time_domain array variable.  If this is not true, all
 *  bets are off.  THE OTHER important assumption is that the time_domain array
 *  variable has not been modified since the measurement.
 */
LWORD  RFP_TM_OBJECT::get_last_time_domain_data (RFP_VOLTS_DBM units, FLOAT *level, 
                                                 LWORD data_pts )  
    { 
    LWORD sts = STS_OK; 
    LWORD i,j, k;
    FLOAT local_data_pt;
    
    if ( NULL == level )  {sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT); return sts;} ;

    WORD hd = get_current_head();
    LWORD cnt = 0;
    // For each local variable that is linked ...
    for ( j = 0; j < LTX_LOCAL_VARS_PER_HD; j++ )
        {
        // For each measure sample in the local variable ... 
        for ( i = 0; i < m_time_domain[hd-1][j].meas_samp; i++ )
            {
            local_data_pt = m_time_domain[hd-1][j].meas_data[i];
            // If they want dbm or watts, do the conversion.  Else, just copy the data out.
            if      ( RFP_DBM   == units ) level[cnt] = voltsToDbm   ( local_data_pt );
            else if ( RFP_WATTS == units ) level[cnt] = voltsToWatts ( local_data_pt );
            else                           level[cnt] = local_data_pt;
            cnt++;
            // If we have captured all the data points we want, then break
            if ( data_pts <= cnt ) break;
            }
        // If we have captured all the data points we want, then break
        // If there is no continuation variable, then break out of the loop.
        // Else, as a check, make sure the next index is equal to the next address.
        if ( data_pts <= cnt ) break;
        if ( NULL                      == m_time_domain[hd-1][j].next ) break;
        if ( &m_time_domain[hd-1][j+1] != m_time_domain[hd-1][j].next )
            {
            printf ( "Time Domain Array is not in the proper order!\n" );
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            }
        }

    // If we have asked for more data points than there are, set the rest to 0.0
    if ( cnt < data_pts ) for ( k = cnt; k < data_pts; k++ ) level[k] = 0.0;
    return sts; 
    }

// This method depends upon save_array to be dimensioned to RFP_RESULT_BUFFER_SIZE
LWORD  RFP_TM_OBJECT::meas_spectrum ( RFP_MEASURE_MODE mode, RFP_LEVEL_CALCS calc, 
                     FLOAT *save_array, LWORD *data_pts, LWORD num_meas, WORD event ) 
    { 
    LWORD sts = STS_OK;
    WORD  e;
    static FLOAT scratch_array [RFP_RESULT_BUFFER_SIZE] = {0};
    WORD  port = port_list.ports[0];
    WORD hd = get_current_head();

    e=event;
    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RESBW_MODE resbw = m_measure_object.get_resbw();
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    
    if ( NULL == save_array ) {sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT); return sts;};
    if ( NULL == data_pts ){sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        return sts;
        } 

    // Fault if the aux gen is not connected.
    WORD  gen_set;
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
        {
        *data_pts = 0;
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }

    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    for ( LWORD n = 0; n < num_meas; n++ ) 
        { 
        sts = m_measure_object.meas_mode ( port, mode, &m_time_domain[hd-1][0] );
        
        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Measure Spectrum Loop %ld error %s\n",
                      n,  rfp_sts_msg(sts) );
            break;
            }

        if ( STS_OK == sts ) sts = m_calc_object.calc_spectrum (
                                   &m_time_domain[hd-1][0], calc, scratch_array, data_pts );

        if ( STS_OK == sts )
            {
            // Init the save_array buffer with FLOAT 0.0s.  We could not do this
            // earlier, because we didn't know how many data points there were.
            if ( 0 == n )
                {
                for ( WORD j = 0; j < *data_pts; j++ ) save_array[j] = 0.0;
                }

            // Save the data from the scratch array
            for ( WORD i = 0; i < *data_pts; i++ ) 
                {
                save_array[i] += scratch_array[i] / num_meas; 
                }
            }
        else
            {
            // We are screwed up at this point, do not send back data.
            *data_pts = 0;
            break;
            }
        }         

    return sts; 
    }

/*-h- LWORD RFP_TM_OBJECT::meas_noise ( RFP_NOISE_CALCS calc, RFP_VOLTS_DBM units, FLOAT dut_gain, FLOAT *answer, LWORD num_meas, WORD event ) 
 * 
 *       calc     - Noise figure or factor
 *       *answer  - The returned answer
 *       num_meas - How many times we loop for samples
 *       event    - ??
 * 
 */
LWORD  RFP_TM_OBJECT::meas_noise ( RFP_NOISE_CALCS calc,  
                                   FLOAT *answer, LWORD num_meas, WORD event ) 
    {
    LWORD  sts = STS_OK; 
    WORD   port = port_list.ports[0];
    FLOAT  dut_available_gain, dut_available_gain_db ;
    FLOAT  accum_power;
    FLOAT  meas_level;
    FLOAT  cal_noise_fig, cal_gain_bw;
    FLOAT  system_noise_factor, system_gain_bw;
    WORD hd = get_current_head();

    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RESBW_MODE resbw = m_measure_object.get_resbw();
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);

    if ( NULL == answer ) {sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        return sts;
        } 

    // Get the noise parameters from the measure
    cal_noise_fig         = m_measure_object.get_current_noise_fig();
    cal_gain_bw           = m_measure_object.get_current_gain_bw();
    dut_available_gain_db = m_measure_object.get_current_dut_gain();
    
    system_noise_factor = dbToPwrGain(cal_noise_fig);
    system_gain_bw      = dbToPwrGain(cal_gain_bw);
    dut_available_gain  = dbToPwrGain(dut_available_gain_db);
    
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    // Get a bunch of RMS values, and perform a vector average
    *answer = 0.0;
    accum_power = 0.0;
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        sts = m_measure_object.meas_mode ( port, MM_NOISE, &m_time_domain[hd-1][0] ); 

        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Port %d error %s\n",
                      port,  rfp_sts_msg(sts) );
            break;
            }
        m_calc_object.get_total_rms ( &m_time_domain[hd-1][0], &meas_level );

        // Arithmetic mean since these are scalars
        accum_power += voltsToWatts(meas_level);
        }

    // Back out the measure calfactor since this is taken into account in
    // the gain-bandwidth calfactor. 
    FLOAT cal_dbgain, watt_loss;
    cal_dbgain   = m_measure_object.get_current_calfactor();
    watt_loss    = dbToPwrGain( -(cal_dbgain) );
    if ( 0 != watt_loss ) accum_power /= watt_loss;
    
    // Perform the noise factor calculation
    FLOAT total_noise_power, cascaded_noise_factor, dut_noise_factor;
    FLOAT KT = 1.38e-23 * 290.0;  // K= Boltzman's constant [J/K], T= noise temperature [K]
    
    total_noise_power     =  accum_power / num_meas;
    cascaded_noise_factor =  total_noise_power / (KT * system_gain_bw * dut_available_gain);
    dut_noise_factor      =  cascaded_noise_factor - (system_noise_factor - 1.) / dut_available_gain;

    // Convert to dB if specified noise figure
    if       ( RFP_NOISE_FIGURE == calc ) *answer =  pwrGainToDb(dut_noise_factor);
    else if  ( RFP_NOISE_FACTOR == calc ) *answer = dut_noise_factor;
    else sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
    
    return sts; 
    }

LWORD  RFP_TM_OBJECT::meas_freq ( DOUBLE *freq, LWORD num_meas, WORD event ) 
    { 
    LWORD sts = STS_OK; 
    WORD  port = port_list.ports[0];
    WORD hd = get_current_head();
    DOUBLE freq_ans;
    FLOAT  level_ans;
    DOUBLE lo_freq;
    DOUBLE port_freq;
    DOUBLE if_freq;
    BOOL   lo_is_offset_lower;

    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RESBW_MODE resbw = m_measure_object.get_resbw();
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    if_freq = global_resbw_tab.get_if_freq(resbw);
    m_levels_freq_object.get_gen_freq ( LOCAL_OSC, &lo_freq );

    if ( NULL == freq ) {sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        return sts;
        } 

    // Fault if the lo is not connected
    WORD  gen_set;
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    
    if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }

    // Check LO offset polarity
    m_levels_freq_object.get_port_offset_freq ( port, &port_freq );
    if ( port_freq > lo_freq ) lo_is_offset_lower = TRUE;
    else                       lo_is_offset_lower = FALSE;

    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    *freq            = 0.0;
    global_voltlevel = 0.0;
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        sts = m_measure_object.meas_mode ( port, MM_FREQUENCY, &m_time_domain[hd-1][0] );
        if ( STS_OK != sts ) break;

        sts = m_calc_object.calc_freq_offset ( &m_time_domain[hd-1][0],
                                               &freq_ans, &level_ans );
        if ( STS_OK != sts ) break;

        if ( lo_is_offset_lower ) freq_ans = lo_freq + freq_ans;
        else                      freq_ans = lo_freq - freq_ans;

        // Arithmetic mean since these are scalars
        global_voltlevel += level_ans / num_meas;
        *freq            += freq_ans  / num_meas;
        }
    
    return sts; 
    }

/*-h- LWORD RFP_TM_OBJECT::meas_oneport_vector ( WORD port, WORD flags, RFP_ONEPORT_VECT_MEAS meas_type, LWORD num_meas, FLOAT *result ) 
 * 
 *       port      - Which port this is for
 *       flags     - Flags for volts/dbm and calculation method
 *       meas_type - What type of vector measurement
 *       num_meas  - How many times do we do it (average)
 *       *result   - The result vector
 * Performs a oneport measurement.  This is more of an App than it is
 * a driver routine, which is why it occurs in the tm object.
 */
LWORD  RFP_TM_OBJECT::meas_oneport_vector ( WORD port, WORD flags,
                                            RFP_ONEPORT_VECT_MEAS meas_type, 
                                            LWORD num_meas, FLOAT *result )
    {
    LWORD sts = STS_OK;
    WORD hd = get_current_head();
    RFP_LEVEL_CALCS calc;
    RESBW_MODE resbw = m_measure_object.get_resbw();
    WORD   meas_path = m_measure_object.get_current_meas_path();
    WORD   cals_to_get = RFP_MAX_ONEPORT_CORR_TERMS;
    RFP_TONE_TYPE     tone_type;
    WORD              rfpath;  
    WORD              srcpath;
    DOUBLE            if_freq, lo_freq;
    DOUBLE            freq;
    WORD              gen_set;
    RF_GEN_TYPE       srcgen;
    RF_GEN_SHORT_STS  conn_sts;
    
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        return sts;
        } 

    // Fault if the aux gen is not connected.
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }

    // Get the calfactors ahead of time
    src_short_type_to_gen_type ( gen_set, TYPE_RF_GEN, &srcgen );
    if (  RF_GEN_TYPE(NO_ENTRY) == srcgen )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }
    rfpath    = meas_gain_path[meas_path].get_path_id( TYPE_RFPATH ) ;
    sts = m_levels_freq_object.get_gen_atten_path  ( srcgen, &srcpath ) ;
    if ( STS_OK != sts ) return sts;
    sts = m_levels_freq_object.get_gen_conn_sts ( srcgen, &conn_sts ) ;
    if ( STS_OK != sts ) return sts;
    gen_short_sts_to_tone_type ( conn_sts, &tone_type );
    if_freq   = global_resbw_tab.get_if_freq( resbw );
    sts       = m_levels_freq_object.get_gen_freq  ( LOCAL_OSC, &lo_freq );
    if ( STS_OK != sts ) return sts;
    m_levels_freq_object.get_port_offset_freq ( port, &freq );

    // Get the array of oneport calfactors
    sts = get_all_oneport_cals ( hd, RFP_ONEPORT_CAL, port, cals_to_get,
                                 rfpath, tone_type, srcpath, freq,
                                 (RFP_CALFACTOR_SOURCE)NO_ENTRY, glbl_1p_cals);
    
    
    // Derive which calcs to use
    if      ( RFP_RETURN_LOSS         == meas_type ) calc = RFP_RETURN_LOSS_CALC;
    else if ( RFP_STANDING_WAVE_RATIO == meas_type ) calc = RFP_VSWR;
    else if ( RFP_REFL_COEFF          == meas_type )
        {
        if      ( flags & FL_POLAR )      calc = RFP_REFLECTION_COEFF_POLAR;
        else if ( flags & FL_LOGPOLAR )   calc = RFP_REFLECTION_COEFF_LOGPOLAR;
        else if ( flags & FL_CARTESIAN )  calc = RFP_REFLECTION_COEFF;
        else
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            return sts;
            }
        }
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }
    
    // First set up the local variables
    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    m_time_domain[hd-1][0].next      = &m_time_domain[hd-1][1];
    
    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][1]);  // Settle Period throw away
    if ( (RFP_RESBW_28 == resbw) || (RFP_RESBW_112 == resbw) )
        {
        m_time_domain[hd-1][1].resbw     = RFP_RESBW_450;
        m_time_domain[hd-1][1].meas_samp = global_resbw_tab.get_meas_samples(RFP_RESBW_450);
        }
    else
        {
        m_time_domain[hd-1][1].resbw     = resbw;
        m_time_domain[hd-1][1].meas_samp = global_resbw_tab.get_meas_samples(resbw);
        }
    m_time_domain[hd-1][1].next      = &m_time_domain[hd-1][2];

    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][2]);  // Init time_domain local var
    m_time_domain[hd-1][2].resbw     = resbw;
    m_time_domain[hd-1][2].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    m_time_domain[hd-1][2].next      = NULL;

    
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    result[0] = 0.0;
    result[1] = 0.0;
    FLOAT loc_result [2] = { 0.0, 0.0 };
    FLOAT ans[2]         = { 0.0, 0.0 };
    FLOAT ans_raw[2]     = { 0.0, 0.0 };
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        // Check the settings and kick off the measurement
        if ( STS_OK == sts )
            {
            sts = m_measure_object.meas_mode ( port, MM_VECTOR_ONEPORT,
                                               &m_time_domain[hd-1][0] );
            }

        // gotta change the path to reflected and get the rest of the data
        if ( STS_OK == sts ) sts = m_conn_object.switch_inc_to_ref(port);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][1] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][2] );

        // gotta change the path back to incident to leave it where it started
        if ( STS_OK == sts ) sts = m_conn_object.switch_ref_to_inc(port);

        if ( STS_OK != sts ) 
            {
            printf ( "Error: Port %d error %s\n", port,  rfp_sts_msg(sts) );
            break;
            }

#ifdef SIM
        // For the sim, we have to reduce the magnitude of the reflected
        // data before processing since it will always be much smaller than incident
        INT i;
        unsigned int s;
        FLOAT reflection_ratio = 1/(2 + (FLOAT)rand_r(&s)/1000);
        // Pick a small number of samples before the hardware changes to reflected
        for (i = 4; i < m_time_domain[hd-1][1].meas_samp; i++ )
            {
            m_time_domain[hd-1][1].meas_data[i] *= reflection_ratio;
            }
        for (i = 0; i < m_time_domain[hd-1][2].meas_samp; i++ )
            {
            m_time_domain[hd-1][2].meas_data[i] *= reflection_ratio;
            }
#endif // SIM
        
        
        if ( STS_OK == sts ) 
            {
            sts = m_calc_object.oneport_vector ( &m_time_domain[hd-1][0],
                                                 &m_time_domain[hd-1][2],
                                                 ans_raw );
            }

        // Now apply the oneport calfactors 
        if ( STS_OK == sts )
            {
            sts = m_calc_object.apply_oneport_cals ( ans_raw, glbl_1p_cals, ans );
            }

        // Add the answer to the running sum
        loc_result[0] += ans[0];
        loc_result[1] += ans[1];
        }

    // Finish up the vector average calculation and call the calc
    if ( STS_OK == sts ) 
        {
        loc_result[0] = loc_result[0] / num_meas;
        loc_result[1] = loc_result[1] / num_meas;
        sts = m_calc_object.oneport_vector_calc ( loc_result, calc, result );
        }

    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::meas_twoport_vector ( WORD port, WORD port2, WORD flags, RFP_LEVEL_CALCS calc_type, LWORD num_meas, FLOAT result[2][2][2] ) 
 * 
 *       port            -
 *       port2           -
 *       flags           -
 *       calc_type       -
 *       num_meas        -
 *       result[2][2][2] -
 * 
 *  The TM comes in in this state.
 *
 *    Port          Gen        Coupler
 *    ====          ===        =======
 *     A            LO         reflected
 *     B            RF         does not matter
 */
LWORD  RFP_TM_OBJECT::meas_twoport_vector ( WORD portA, WORD portB, WORD flags,
                                            RFP_LEVEL_CALCS calc, 
                                            LWORD num_meas, FLOAT result[2][2][2] )
    {
    LWORD sts = STS_OK;
    WORD hd = get_current_head();
    RESBW_MODE resbw = m_measure_object.get_resbw();
    RESBW_MODE resbw_settle;
    WORD   meas_path = m_measure_object.get_current_meas_path();
    WORD   cals_to_get;
    RFP_CALFACTOR_TAB twoport_state;
    WORD              gen_setA;
    WORD              gen_setB;
    RF_GEN_TYPE       genB;
    RFP_LEVEL_CALCS calc_dummy;
    BOOL   is_thru;
    WORD i,j,k;
#ifdef SIM
    // Simulated coupler measurements assume 100% is incident, and 20% reflected
    FLOAT SRC_INC_DUT_RATIO = 1.0/1.2;
    FLOAT SRC_REF_DUT_RATIO = 0.2/1.2;

    // 80% of initial gets through, of which 10% of orig is reflected
    FLOAT SRC_DUT_INC_RATIO = 0.10/1.2;
    FLOAT SRC_DUT_REF_RATIO = 0.80/1.2;
#endif // SIM
    calc_dummy = calc;
    
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        return sts;
        } 
    
    // Set the settle differently if the resbw is 28 or 112
    if ( (RFP_RESBW_28 == resbw) || (RFP_RESBW_112 == resbw) )
        {
        resbw_settle = RFP_RESBW_450;
        }
    else resbw_settle = resbw;
    
    // Fault if the lo is not connected.
    gen_setA = m_conn_object.get_port_gen_assignment ( portA );
    if ( ! (GEN_BIT(LOCAL_OSC) & gen_setA) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }

    // Fault if the source gen is not connected
    gen_setB = m_conn_object.get_port_gen_assignment ( portB );
    src_short_type_to_gen_type ( gen_setB, TYPE_RF_GEN, &genB );
    if (  RF_GEN_TYPE(NO_ENTRY) == genB )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }

    // Set up the local variables
    for ( i = 0; i < 16; i++ )
        {
        LOCAL_VAR_CLEAR(&m_time_domain[hd-1][i]);  // Init time_domain local var

        // Odd variables are data, even are hardware settle times
        if ( i & 0x1 )
            {
            m_time_domain[hd-1][i].resbw     = resbw;
            m_time_domain[hd-1][i].meas_samp = global_resbw_tab.get_meas_samples(resbw);
            }
        else  // even ...
            {
            m_time_domain[hd-1][i].resbw     = resbw_settle;
            m_time_domain[hd-1][i].meas_samp = global_resbw_tab.get_meas_samples(resbw_settle);
            }
        if ( 15 == i ) m_time_domain[hd-1][i].next  = NULL;
        else           m_time_domain[hd-1][i].next  = &m_time_domain[hd-1][i+1];
        }

    // Clear the answer variables
    FLOAT ans[2][2][2];
    FLOAT ans_raw[2][2][2];
    FLOAT loc_result[2][2][2];
    for ( i = 0; i < 2; i++ )
        {
        for ( j = 0; j < 2; j++ )
            {
            for ( k = 0; k < 2; k++ )
                {
                ans    [i][j][k]    = 0.0;
                ans_raw[i][j][k]    = 0.0;
                loc_result[i][j][k] = 0.0;
                result [i][j][k]    = 0.0;
                }
            }
        }
    
    // Save Ports A and B module states
    m_th_manager.store_th_hd_state( hd );
    RFP_DEBUG_REGISTER_(printf("\nREGISTERS IN ORIGINAL STATE:\n") );
    RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());

    WORD meas_comp = meas_gain_path[meas_path].get_component(PORT_MOD_GAIN_STAGE);
    if      ( PORT_REFL_ATT_AMP_POS_8DB   == meas_comp )  is_thru = FALSE;
    else if ( PORT_REFL_ATT_THRU_NEG_10DB == meas_comp )  is_thru = TRUE;
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }

    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    // In each pair of measurements, the first is for settling the
    // hardware, and the second is used for the data
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        ////////////////////////////////////////////////////////////
        // State: 1
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO         reflected
        //      B            RF         off
        ////////////////////////////////////////////////////////////

        // Ensure that the above setup is enforced and the port modules are in a
        // good state.
        if ( STS_OK == sts ) sts = m_th_manager.set_port_chan_to_src(portA);
        if ( STS_OK == sts ) sts = m_th_manager.set_port_chan_to_src(portB);
        if ( STS_OK == sts ) sts = m_th_manager.set_vector_path(portA,is_thru);
        if ( STS_OK == sts ) sts = m_th_manager.set_vector_path(portB,is_thru);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
        if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port ( portB, portA, FALSE );
        if ( STS_OK == sts ) sts = m_th_manager.switch_rf_src_port ( portA, portB );
        
        // Check the settings and kick off the measurement
        if ( STS_OK == sts )
            {
            sts = m_measure_object.meas_mode ( portA, MM_VECTOR_TWOPORT,
                                               &m_time_domain[hd-1][0] );
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][1] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 1:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][0].meas_samp; i++ )
            {
            m_time_domain[hd-1][0].meas_data[i] *= SRC_DUT_REF_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][1].meas_samp; i++ )
            {
            m_time_domain[hd-1][1].meas_data[i] *= SRC_DUT_REF_RATIO;
            }
        
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 2
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO         incident
        //      B            RF         off
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][2] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][3] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 2:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][2].meas_samp; i++ )
            {
            m_time_domain[hd-1][2].meas_data[i] *= SRC_DUT_INC_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][3].meas_samp; i++ )
            {
            m_time_domain[hd-1][3].meas_data[i] *= SRC_DUT_INC_RATIO;
            }
#endif // SIM
        

        ////////////////////////////////////////////////////////////
        // State: 3
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            -          off
        //      B            LO,RF      reflected
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portB);
        if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portA, portB, FALSE );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][4] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][5] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 3:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][4].meas_samp; i++ )
            {
            m_time_domain[hd-1][4].meas_data[i] *= SRC_REF_DUT_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][5].meas_samp; i++ )
            {
            m_time_domain[hd-1][5].meas_data[i] *= SRC_REF_DUT_RATIO;
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 4
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            -          off
        //      B            LO,RF      incident
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portB);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][6] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][7] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 4:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][6].meas_samp; i++ )
            {
            m_time_domain[hd-1][6].meas_data[i] *= SRC_INC_DUT_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][7].meas_samp; i++ )
            {
            m_time_domain[hd-1][7].meas_data[i] *= SRC_INC_DUT_RATIO;
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 5
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO,RF      incident
        //      B            -          off
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portB, portA, FALSE );
        if ( STS_OK == sts ) sts = m_th_manager.switch_rf_src_port ( portB, portA );
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][8] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][9] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 5:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][8].meas_samp; i++ )
            {
            m_time_domain[hd-1][8].meas_data[i] *= SRC_INC_DUT_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][9].meas_samp; i++ )
            {
            m_time_domain[hd-1][9].meas_data[i] *= SRC_INC_DUT_RATIO;
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 6
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO,RF      reflected
        //      B            -          off
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][10] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][11] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 6:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][10].meas_samp; i++ )
            {
            m_time_domain[hd-1][10].meas_data[i] *= SRC_REF_DUT_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][11].meas_samp; i++ )
            {
            m_time_domain[hd-1][11].meas_data[i] *= SRC_REF_DUT_RATIO;
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 7
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            RF         off
        //      B            LO         incident
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portA, portB, FALSE );
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portB);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][12] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][13] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 7:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][12].meas_samp; i++ )
            {
            m_time_domain[hd-1][12].meas_data[i] *= SRC_DUT_INC_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][13].meas_samp; i++ )
            {
            m_time_domain[hd-1][13].meas_data[i] *= SRC_DUT_INC_RATIO;
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 8
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            RF         off
        //      B            LO         reflected
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portB);
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][14] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][15] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 8:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (i = 0; i < m_time_domain[hd-1][14].meas_samp; i++ )
            {
            m_time_domain[hd-1][14].meas_data[i] *= SRC_DUT_REF_RATIO;
            }
        for (i = 0; i < m_time_domain[hd-1][15].meas_samp; i++ )
            {
            m_time_domain[hd-1][15].meas_data[i] *= SRC_DUT_REF_RATIO;
            }
#endif // SIM


        ////////////////////////////////////////////////////////////
        // State: (restore) 
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO         reflected
        //      B            RF         coupler_is_incident-dependent setting
        ////////////////////////////////////////////////////////////
        if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portA, portB, FALSE );
        if ( STS_OK == sts ) sts = m_th_manager.switch_rf_src_port ( portA, portB );
        if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portA);

        // Then blast it back to its original config
        m_th_manager.restore_th_hd_state( hd );
        
        if ( STS_OK != sts ) 
            {
            printf ( "Error: Port %d error %s\n", portA,  rfp_sts_msg(sts) );
            break;
            }

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER RESTORE TO ORIGINAL STATE:\n") );
        RFP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());

        // Calculate the raw s-parameters
        if ( STS_OK == sts ) 
            {
            sts = m_calc_object.twoport_vector (
                        &m_time_domain[hd-1][1] , &m_time_domain[hd-1][3],
                        &m_time_domain[hd-1][5] , &m_time_domain[hd-1][7],
                        &m_time_domain[hd-1][9] , &m_time_domain[hd-1][11],
                        &m_time_domain[hd-1][13], &m_time_domain[hd-1][15],
                        ans_raw );
            }

        // Now apply the twoport calfactors
        if ( STS_OK != sts )  return sts;
        twoport_state = m_calfactors.get_twoport_state ( hd );
        if      ( RFP_TWOPORT_08_CAL == twoport_state )  cals_to_get = 8;
        else if ( RFP_TWOPORT_12_CAL == twoport_state )  cals_to_get = 12;
        else if ( RFP_TWOPORT_16_CAL == twoport_state )  cals_to_get = 16;
        else
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            return sts;
            }
        sts = m_calc_object.apply_twoport_cals ( ans_raw, cals_to_get, glbl_st.tm_2p_adj_cals, ans );
        
        // Sum up each answer
        for ( i = 0; i < 2; i++ )
            {
            for ( j = 0; j < 2; j++ )
                {
                for ( k = 0; k < 2; k++ ) loc_result[i][j][k] += ans[i][j][k];
                }
            }
        }
    
    // Get the average of each answer
    for ( i = 0; i < 2; i++ )
        {
        for ( j = 0; j < 2; j++ )
            {
            for ( k = 0; k < 2; k++ )
                {
                result[i][j][k] = loc_result[i][j][k] / (float)num_meas ;
                }
            }
        }

    // Convert the answer according to the appropriate calc and format for the result
    if ( STS_OK == sts ) sts = m_calc_object.twoport_vector_calc (calc,flags,result);

    return sts;
    }


/*-h- LWORD RFP_TM_OBJECT::meas_phase_noise ( DOUBLE offset_freq, RFP_FILTER_WINDOW window, LWORD num_meas, FLOAT *ph_noise, FLOAT *carrier_dbm ) 
 * 
 *       offset_freq  - The offset freq from the carrier
 *       window       - The window to process the data with
 *       num_meas     - The number of measurements
 *       *ph_noise    - The phase noise in dBc/Hz
 *       *carrier_dbm - The dBm level of the carrier
 * 
 : The National Bureau of Standards defines Single Side Band Phase Noise
 : as the ratio of power in one phase modulation sideband per Hertz
 : bandwidth, at an offset f Hertz away from the carrier, to the total
 : signal power.
 : 
 : Also:
 : 
 : The single-sideband (SSB) phase noise describes the noise power in a
 : 1-Hz bandwidth at some offset frequency from the carrier, divided by
 : the total signal power. This parameter is expressed in units of
 : dBc/Hz.
 *
 *   The strategy here will be:
 *       Set the internal resbw modes to the bin which contains the offset
 *       For each measurement
 *           Get the carrier level in volts^2
 *           Get the offset bin level in volts^2
 *       End For
 *       Get the power at the offset freq.
 *       Divide power by the bandwidth to get the power/Hz
 *       Divide this by the carrier power level to get the ratio/Hz
 *       Convert this ratio into dB
 *       Divide carrier power by the number of measurements for avg power & convert to dBm.
 */
LWORD RFP_TM_OBJECT::meas_phase_noise (
                              DOUBLE offset_freq, RFP_FILTER_WINDOW window,
                              LWORD num_meas,
                              FLOAT *ph_noise, FLOAT *carrier_dbm )
    {
    LWORD sts = STS_OK;
    WORD  port = port_list.ports[0];
    FLOAT ans[2]   = {0.0,0.0};
    FLOAT ans_int1[2]  = {0.0,0.0};
    FLOAT lvl_carrier;
    FLOAT magpow2_carrier, magpow2_offset;
    FLOAT magpow_per_hz = 0;
    WORD  hd;
    FLOAT min_pwr = 1.0e-20;
    
    // These are needed to set the internal resbws
    RESBW_MODE resbw;
    DOUBLE bandwidth;
    DOUBLE if_freq = 0, ph_noise_freq;
    POST_PGA_FILTER filter;
    LWORD divider;
    LWORD samples;

    
    DBX_BEGIN("RFP_TM_OBJECT::meas_phase_noise");
    *ph_noise    = 0;
    *carrier_dbm = 0;
    
    resbw = m_measure_object.get_resbw();
    hd = get_current_head();
    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    LOCAL_VAR_CLEAR(&m_time_domain[hd-1][1]);  // Init time_domain local var

    if_freq = global_resbw_tab.get_if_freq (resbw);
    if ( fabs(offset_freq) >= if_freq )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_IF_FREQ );
        DBX_END();
        return sts;
        }
    
    // Set the internal resbw modes to the bins which span the offset
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    bandwidth       = global_resbw_tab.get_fund_freq (resbw);
    divider         = global_resbw_tab.get_divider (resbw);
    filter          = global_resbw_tab.get_filter (resbw);
    samples         = global_resbw_tab.get_meas_samples(resbw);
    ph_noise_freq   = if_freq + offset_freq;
    if ( sts == STS_OK ) sts = global_resbw_tab.set_resbw_mode ( RFP_RESBW_INTERNAL_1,
                                      ph_noise_freq, filter, divider, samples );
    if ( sts != STS_OK )
        {
        DBX_END();
        return sts;
        }
    
    // Setup and take the measurement
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MATH_OVERFLOW);
        DBX_END();
        return sts;
        } 

    // Fault if the lo gen is not connected.
    WORD  gen_set;
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    
    if ( ! (GEN_BIT(LOCAL_OSC) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        DBX_END();
        return sts;
        }
        
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFP_GEN_SECONDS_TO_SETTLE, &junk );
    
    magpow2_carrier  = 0.0;
    magpow2_offset  = 0.0;
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        m_time_domain[hd-1][0].resbw     = resbw;

        // Take the measurement into m_time_domain[0].  Apply window to it
        // and save result in m_time_domain[1]
        if ( STS_OK == sts ) sts = m_measure_object.meas_mode (
                                port, MM_PHASE_NOISE, &m_time_domain[hd-1][0] );

        m_time_domain[hd-1][1] = m_time_domain[hd-1][0];  //Copy

        if ( STS_OK == sts ) sts = m_calc_object.apply_window_to_data (
                                        window, &m_time_domain[hd-1][1] );

        // Calculate the fvm of each resbw.  Do not use windowed data on the carrier
        if ( STS_OK == sts ) sts = m_calc_object.calc_scalar_level (
                                &m_time_domain[hd-1][0], RFP_LEVEL, ans );

        m_time_domain[hd-1][1].resbw = RFP_RESBW_INTERNAL_1;
        if ( STS_OK == sts ) sts = m_calc_object.calc_scalar_level (
                                &m_time_domain[hd-1][1], RFP_LEVEL, ans_int1 );

        if ( STS_OK != sts )
            {
            DBX_END();
            return sts;
            }

        // Get the squared sum for the magnitude calculation
        magpow2_carrier += (ans[0]      * ans[0]     ) + (ans[1]      * ans[1]     );
        magpow2_offset += (ans_int1[0] * ans_int1[0]) + (ans_int1[1] * ans_int1[1]);
        }
    DEBUG_(printf ( "V^2 power(carrier,offset) = ( %e, %e )\n", magpow2_carrier, magpow2_offset) ); 

    magpow_per_hz      = magpow2_offset / bandwidth;
    if ( (magpow2_carrier < min_pwr) || (magpow_per_hz < min_pwr) )
         {
         DEBUG_( printf ( "Error, Line %d File %s\n", __LINE__, __FILE__ ) );
         *ph_noise   = min_pwr;
         }
    else *ph_noise   = pwrGainToDb( magpow_per_hz / magpow2_carrier );
    DEBUG_(printf ( "Other(magpow_per_hz,ph_noise) = ( %e, %e )\n",magpow_per_hz,*ph_noise) ); 

    // Convert carrier to magnitude and change the level units to dbm
    lvl_carrier = sqrt( magpow2_carrier / num_meas );
    m_calc_object.calc_scalar_units ( RFP_DBMLEVEL, lvl_carrier, carrier_dbm );
    
    DBX_END();
    return sts;
    }

////////////////////////////////////////////////////////////////////////////////
//                        LTX-ONLY syntax
////////////////////////////////////////////////////////////////////////////////
/*-h- LWORD RFP_TM_OBJECT::put_cal_comment ( LWORD *comment ) 
 * 
 *       *comment - The comment array to put
 *
 *  Puts a comment array into flash
 */
LWORD RFP_TM_OBJECT::put_cal_comment ( LWORD *comment )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.put_cal_comment");
    sts = m_calfactors.add_flash_comment (comment);
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        LWORD ck_arr[RFP_CAL_HDR_COMMENT_BUF_SZ];
        sts = m_calfactors.read_flash_comment (ck_arr);
        for ( LWORD i = 0; i < RFP_CAL_HDR_COMMENT_BUF_SZ; i++)
            {
            if ( ck_arr[i] != comment[i] )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                break;
                }
            }
        }
#endif //DEBUG
    DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::get_cal_comment ( LWORD *comment ) 
 * 
 *       *comment - The comment array to get
 *
 *  Gets a comment array
 */
LWORD RFP_TM_OBJECT::get_cal_comment ( LWORD *comment )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.get_cal_comment");
    sts = m_calfactors.read_flash_comment (comment);
    DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::prepare_calfactors( VOID ) 
 *
 *  prepares the caltables for use 
 */
LWORD  RFP_TM_OBJECT::prepare_calfactors( VOID )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.prepare_calfactors");
    DBX_END();
    return sts;
    }

/*-h-  LWORD RFP_TM_OBJECT::clear_calfactors( RFP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The calfactor table to clear
 */
LWORD  RFP_TM_OBJECT::clear_calfactors( RFP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.clear_calfactors");
    WORD hd;
    hd = get_current_head();
    sts = m_calfactors.clear ( hd, caltab );
    DBX_END();
    return sts;
    }

/*-h-  LWORD RFP_TM_OBJECT::load_calfactors( RFP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The calfactor table to load
 */
LWORD  RFP_TM_OBJECT::load_calfactors( RFP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.load_calfactors");
    hd = get_current_head();
    sts = m_calfactors.load( hd, caltab );
    DBX_END();
    return sts;
    }

/*-h-  LWORD RFP_TM_OBJECT::write_calfactors( RFP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The calfactor table to clear
 */
LWORD  RFP_TM_OBJECT::write_calfactors( RFP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.write_calfactors");
    hd = get_current_head();
    sts = m_calfactors.write( hd, caltab );
    DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::enable_calfactors( RFP_CALFACTOR_SOURCE src, RFP_CALFACTOR_TAB caltab ) 
 * 
 *       src    - Nominal, Null, or Flash
 *       caltab - The calfactor table to enable
 */
LWORD  RFP_TM_OBJECT::enable_calfactors( RFP_CALFACTOR_SOURCE src, RFP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.enable_calfactors");
    hd = get_current_head ();
    sts = m_calfactors.enable ( hd, src, caltab );
#ifdef DEBUG
    if ( STS_OK == sts ) 
        {
        // SQA self-test
        RFP_STATUS s;
        get_status ( &s );
        sts = sqa_enable_calfactors ( src, caltab, &s );
        }
#endif //DEBUG
    DBX_END();
    return sts;
    }

LWORD RFP_TM_OBJECT::sqa_enable_calfactors ( RFP_CALFACTOR_SOURCE src,
                                             RFP_CALFACTOR_TAB caltab, RFP_STATUS *s )
    {
    LWORD sts = STS_OK;
    if ( RFP_ALL_CALFACTORS == caltab )
        {
        for ( LWORD i = 0; i < NUM_RFP_CALFACTOR_TABS; i++ )
            {
            sts = sqa_enable_calfactors ( src, (RFP_CALFACTOR_TAB)i, s );
            if ( STS_OK != sts ) break;
            }
        }
    else if ( ! IS_REAL_CALTAB(caltab) ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
    else
        {
        // If src == RFP_NOMINAL, only check caltabs support nominals.
        if ( (RFP_NOMINAL != src            ) ||
             (global_cal_infotab.get_use_nominals(caltab)) )
            {
            if ( s->cal_status.cal_type[caltab] != src ) sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            }
        }
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::add_calfactor ( RFP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, FLOAT calfactor) ; 
 * 
 *       tab       - Which table ( wbif, src onetone, ... )
 *       port      - The port this calfactor is on
 *       path      - The path through the testhead modules
 *       freq      - The frequency the calfactor applies to
 *       calfactor - The calfactor to apply in dB
 * 
 *   This adds a calfactor.  If wbif is specified, the other params refer
 *   to the associated measure params.
 */
LWORD RFP_TM_OBJECT::add_calfactor ( RFP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                                     FLOAT calfactor )
    {
    LWORD sts = STS_OK;
    WORD hd;
    CAL_LOOKUP_PARAMS lp;
    
    DBX_BEGIN("TM_OBJECT.add_calfactor");
    hd = get_current_head();
    lp.set ( port, path );
    sts = m_calfactors.add_cal ( tab, hd, &lp, freq, calfactor ) ;
#ifdef DEBUG
    if ( STS_OK == sts ) 
        {
        // SQA self-test
        FLOAT fetch_cal;
        sts = m_calfactors.get_cal ( tab, hd, &lp, freq, &fetch_cal, RFP_FLASH );
        if ( (STS_OK == sts) && (global_cal_infotab.get_use_flash(tab)) )
            {
            if ( ! RFP_IS_WITHIN_MARGIN ( fetch_cal, calfactor, ACCEPTABLE_DB_ERROR ) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                printf ( "Status Page calfactor %f differs from set calfactor %f\n",
                         fetch_cal, calfactor );
                }
            }
        }
#endif //DEBUG
    DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::get_calpath ( WORD port, RFP_CAL_PATH_TYPE calpath_type, WORD *calpath ) 
 * 
 *       port         - Which port
 *       calpath_type - The type of calpath
 *       *calpath     - The calfactor path to return
 * 
 *   This returns a calfactor path number that is currently set on the hardware.
 */
LWORD RFP_TM_OBJECT::get_calpath ( WORD port, RFP_CAL_PATH_TYPE calpath_type, WORD *calpath )
    {
    LWORD sts = STS_OK;
    RFP_CONNECT_TYPE  conn_type = RFP_MEASURE;   //default
    SHORT_GEN_TYPE    gen_type  = TYPE_AUX_GEN;  //default
    
    DBX_BEGIN("TM_OBJECT.get_calpath");
    // First, figure out the conn_type and gen_type from the calpath type
    switch ( calpath_type )
        {
        case RFP_SRC_RF_CALPATH:
            conn_type = RFP_SOURCE;
            gen_type  = TYPE_RF_GEN;
            break;
        case RFP_SRC_AUX_CALPATH:
            conn_type = RFP_SOURCE;
            break;
        case RFP_MEAS_RF_CALPATH:    // use defaults
        case RFP_MEAS_IF_CALPATH:
        case RFP_MEAS_FULL_CALPATH:
            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
            return sts;
        }
    sts = m_levels_freq_object.get_calpath ( port, conn_type, gen_type, &m_conn_object, calpath );
    if ( STS_OK != sts ) return sts;
    
    // If we are asked for the MEAS_RF, or MEAS_IF, get it from the full path
    if ( RFP_MEAS_RF_CALPATH == calpath_type )
        {
        *calpath = meas_gain_path[*calpath].get_path_id(TYPE_RFPATH);
        }
    else if ( RFP_MEAS_IF_CALPATH == calpath_type )
        {
        *calpath = meas_gain_path[*calpath].get_path_id(TYPE_IFPATH);
        }
        
    DBX_END();
    return sts;    
    }

/*-h- LWORD RFP_TM_OBJECT::get_calfactor ( WORD port, WORD path, DOUBLE freq, FLOAT *calfactor ) 
 *
 *       port      - The port this calfactor is on
 *       path      - The path through the testhead modules
 *       freq      - The frequency the calfactor applies to
 *       calfactor - The calfactor to apply in dB
 * 
 *  This gets a calfactor from the cal tables
 */
LWORD RFP_TM_OBJECT::get_calfactor ( RFP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                     RFP_CALFACTOR_SOURCE calsrc, FLOAT *calfactor )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.get_calfactor");
    lp.set ( port, path );
    hd = get_current_head();
    sts = m_calfactors.get_cal ( tab, hd, &lp, freq, calfactor,calsrc );

    // If this is the Local Oscillator sourcing, we need to take an
    // additional factor
    if ( LOCAL_OSC == m_conn_object.get_aux_gen_type ( port ) )
        {
        if ( (tab==RFP_SRC_TWOTONE) )
            {
            if ( (path >= FIRST_AUX_COMB_PATH) && (path <= LAST_AUX_COMB_PATH) )
                {
                *calfactor += get_lo_sourcing_cal_delta( freq );
                }
            }
        else if ( (tab==RFP_SRC_ONETONE) )
            {
            if ( (path >= FIRST_AUX_ONETONE_PATH) && (path <= LAST_AUX_ONETONE_PATH) )
                {
                *calfactor += get_lo_sourcing_cal_delta( freq );
                }
            }
        }


    // If this is the Local Oscillator sourcing, we need to take an
    // additional factor
    if ( LOCAL_OSC == m_conn_object.get_aux_gen_type ( port ) )
        {
        if ( (tab==RFP_SRC_TWOTONE) )
            {
            if ( (path >= FIRST_AUX_COMB_PATH) && (path <= LAST_AUX_COMB_PATH) )
                {
                *calfactor += get_lo_sourcing_cal_delta( freq );
                }
            }
        else if ( (tab==RFP_SRC_ONETONE) )
            {
            if ( (path >= FIRST_AUX_ONETONE_PATH) && (path <= LAST_AUX_ONETONE_PATH) )
                {
                *calfactor += get_lo_sourcing_cal_delta( freq );
                }
            }
        }
    
DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::add_oneport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath, RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       port                           - The source/measure port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFP_COMPLEX_NUM] - The calfactor to add
 *
 *  Adds a oneport complex calfactor
 */
LWORD RFP_TM_OBJECT::add_oneport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                              RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFP_TM_OBJECT::add_oneport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.add_oneport_calfactor ( hd, caltab, port, measpath,
                                               tone_type, srcpath, err_term,
                                               freq, calfactor );
    DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::add_twoport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath, RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       measport                       - The measure port
 *       srcport                        - The source port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFP_COMPLEX_NUM] - The calfactor to add
 *
 *  Adds a twoport complex calfactor
 */
LWORD RFP_TM_OBJECT::add_twoport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD measport,
                                             WORD srcport, WORD measpath,
                              RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFP_TM_OBJECT::add_twoport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.add_twoport_calfactor ( hd, caltab, measport, srcport, measpath,
                                               tone_type, srcpath, err_term,
                                               freq, calfactor );
    DBX_END();
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::get_oneport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath, RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       port                           - The source/measure port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFP_COMPLEX_NUM] - The calfactor to return
 *
 *  Returns a oneport complex calfactor
 */
LWORD RFP_TM_OBJECT::get_oneport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                              RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, RFP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFP_TM_OBJECT::get_oneport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.get_oneport_calfactor ( hd, caltab, port, measpath,
                                               tone_type, srcpath, err_term,
                                               freq, calfactor,calsrc );
    DBX_END();
    return sts;
    }

LWORD RFP_TM_OBJECT::get_all_oneport_cals ( WORD hd, RFP_CALFACTOR_TAB caltab,
                                            WORD port, WORD cals_to_get, WORD rfpath,
                                            RFP_TONE_TYPE tone_type, WORD srcpath, 
                                            DOUBLE freq, RFP_CALFACTOR_SOURCE calsrc,
                                            FLOAT cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD i;
    FLOAT user_cal[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM];
    for ( i = 0; i < cals_to_get; i++ )
        {
        sts = m_calfactors.get_oneport_calfactor ( hd, caltab, port,
                                                   rfpath, tone_type, srcpath, i+1,
                                                   freq, cals[i], calsrc );
        if ( STS_OK != sts )  return sts;
        }
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFP_USER_ONEPORT,
                                                                   port, port, rfpath, 
                                                                   tone_type, srcpath, freq,
                                                                   user_cal, calsrc );
    if ( STS_OK == sts ) sts = m_calfactors.adjust_oneport_cals ( cals_to_get,
                                                                  user_cal, cals );
    return sts;
    }
    


/*-h- LWORD RFP_TM_OBJECT::get_twoport_calfactor ( RFP_CALFACTOR_TAB caltab,
 *             WORD measport, WORD srcport, WORD measpath, RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       measport                       - The measure port
 *       srcport                        - The source port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFP_COMPLEX_NUM] - The calfactor to return
 *
 *  Returns a twoport complex calfactor
 */
LWORD RFP_TM_OBJECT::get_twoport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD measport,
                                             WORD srcport, WORD measpath,
                              RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, RFP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFP_TM_OBJECT::get_twoport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.get_twoport_calfactor ( hd, caltab, measport, srcport,
                                   measpath, tone_type, srcpath, err_term,
                                   freq, calfactor,calsrc );
    DBX_END();
    return sts;
    }


LWORD RFP_TM_OBJECT::set_glbl_twoport_cals ( WORD hd, WORD portA, WORD portB )
    {
    LWORD sts = STS_OK;
    WORD i;
    WORD cals_to_get;
    RFP_CALFACTOR_TAB caltab;
    WORD rfpath;
    RFP_TONE_TYPE tone_type;
    WORD srcpath;
    DOUBLE if_freq, lo_freq;
    DOUBLE freq;
    WORD              gen_setB;
    RF_GEN_TYPE       genB;
    RF_GEN_SHORT_STS  conn_sts;
    RFP_CALFACTOR_SOURCE calsrc = (RFP_CALFACTOR_SOURCE)NO_ENTRY;
    WORD   meas_path = m_measure_object.get_current_meas_path();
    RESBW_MODE resbw = m_measure_object.get_resbw();

    // Gather crucial info to determine the global calfactors
    gen_setB = m_conn_object.get_port_gen_assignment ( portB );
    src_short_type_to_gen_type ( gen_setB, TYPE_RF_GEN, &genB );
    if (  RF_GEN_TYPE(NO_ENTRY) == genB )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_NOT_CONNECTED );
        return sts;
        }
    rfpath    = meas_gain_path[meas_path].get_path_id( TYPE_RFPATH ) ;
    sts = m_levels_freq_object.get_gen_atten_path  ( genB, &srcpath ) ;
    if ( STS_OK != sts ) return sts;

    sts = m_levels_freq_object.get_gen_conn_sts ( genB, &conn_sts ) ;
    if ( STS_OK != sts ) return sts;

    gen_short_sts_to_tone_type ( conn_sts, &tone_type );
    if_freq   = global_resbw_tab.get_if_freq( resbw );
    sts       = m_levels_freq_object.get_gen_freq  ( LOCAL_OSC, &lo_freq );
    if ( STS_OK != sts ) return sts;

    m_levels_freq_object.get_port_offset_freq ( portA, &freq );
    
    caltab = m_calfactors.get_twoport_state ( hd );
    if      ( RFP_TWOPORT_08_CAL == caltab )  cals_to_get = 8;
    else if ( RFP_TWOPORT_12_CAL == caltab )  cals_to_get = 12;
    else if ( RFP_TWOPORT_16_CAL == caltab )  cals_to_get = 16;
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }
    
    for ( i = 0; i < cals_to_get; i++ )
        {
        sts = m_calfactors.get_twoport_calfactor ( hd, caltab, portA, portB,
                                                   rfpath, tone_type, srcpath, i+1,
                                                   freq, glbl_st.tm_2p_pre_cals[i], calsrc );
        if ( STS_OK != sts )  return sts;
        }
    
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFP_USER_TWOPORT_TO_DUT,
                                                                    portA, portB,
                                                                    rfpath, tone_type, srcpath, 
                                                                    freq, glbl_st.tm_user_to_dut, calsrc );
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFP_USER_TWOPORT_FR_DUT,
                                                                    portA, portB,
                                                                    rfpath, tone_type, srcpath, 
                                                                    freq, glbl_st.tm_user_fr_dut, calsrc );
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFP_USER_TWOPORT_THRU  ,
                                                                    portA, portB,
                                                                    rfpath, tone_type, srcpath, 
                                                                    freq, glbl_st.tm_user_thru  , calsrc );
    // Finally, set the source port for later use
    glbl_st.tm_2p_src_port = portB;

#ifdef DEBUG
    WORD dbgi;
    if (debug_flag & RFP_DBG_CALS)
        {
        printf("\n");
        for (dbgi = 0; dbgi < cals_to_get; dbgi++ )
            {
            printf ( "Raw twoport calfactor[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st.tm_2p_pre_cals[dbgi][0], glbl_st.tm_2p_pre_cals[dbgi][1] );
            }
        printf("\n");
        for (dbgi = 0; dbgi < NUM_RFP_E_TERMS_04; dbgi++ )
            {
            printf ( "user_to_dut[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st.tm_user_to_dut[dbgi][0], glbl_st.tm_user_to_dut[dbgi][1] );
            }
        printf("\n");
        for (dbgi = 0; dbgi < NUM_RFP_E_TERMS_04; dbgi++ )
            {
            printf ( "user_fr_dut[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st.tm_user_fr_dut[dbgi][0], glbl_st.tm_user_fr_dut[dbgi][1] );
            }
        printf("\n");
        for (dbgi = 0; dbgi < NUM_RFP_E_TERMS_04; dbgi++ )
            {
            printf ( "user_thru[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st.tm_user_thru[dbgi][0], glbl_st.tm_user_thru[dbgi][1] );
            }
        }
#endif //DEBUG

    if ( STS_OK == sts ) sts = m_calfactors.adjust_twoport_cals ( cals_to_get,
                                                                  glbl_st.tm_2p_pre_cals,
                                                                  glbl_st.tm_user_to_dut,
                                                                  glbl_st.tm_user_fr_dut,
                                                                  glbl_st.tm_user_thru  ,
                                                                  glbl_st.tm_2p_adj_cals );
#ifdef DEBUG
    if (debug_flag & RFP_DBG_CALS)
        {
        printf("\n");
        for (dbgi = 0; dbgi < cals_to_get; dbgi++ )
            {
            printf ( "Converted twoport calfactor[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st.tm_2p_adj_cals[dbgi][0], glbl_st.tm_2p_adj_cals[dbgi][1] );
            }
        }
#endif //DEBUG
    
    return sts;
    }


LWORD RFP_TM_OBJECT::set_user_resbw ( DOUBLE if_freq, POST_PGA_FILTER filter, 
                                      LWORD divider, LWORD samples )
    {
    LWORD sts = STS_OK;
    sts = global_resbw_tab.set_resbw_mode (RFP_RESBW_USER, if_freq, filter,
                                           divider,samples);
    return sts;    
    }


LWORD RFP_TM_OBJECT::measure_overflow ( BOOL *overflow )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.measure_overflow");
    hd =  get_current_head();
    *overflow = m_measure_object.get_overflow_flag( hd );
    DBX_END();
    return sts;
    }

LWORD RFP_TM_OBJECT::load_data_win ( FLOAT *buf, RFP_FILTER_WINDOW win)
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.load_data_win");
    hd =  get_current_head();
    sts = m_calc_object.load_window_data ( hd, buf, win );
    DBX_END();
    return sts;
    }

LWORD RFP_TM_OBJECT::ltx_only_twoport_cal_type_set (RFP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.ltx_only_twoport_cal_type_set");
    hd =  get_current_head();
    sts = m_calfactors.set_twoport_state ( hd, caltab );
    DBX_END();
    return sts;
    }

LWORD  RFP_TM_OBJECT::ltx_only_twoport_cal_type_match ( RFP_CALFACTOR_TAB caltab,
                                                        BOOL *is_match )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.ltx_only_twoport_cal_type_match");
    hd = get_current_head();
    sts = m_calfactors.get_twoport_state_is_match ( hd, caltab, is_match );
    DBX_END();
    return sts;
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_fifo(RFP_LTX_FIFO flag, LWORD samples, LWORD divider)
    {
    LWORD sts=STS_OK;
    
    if(flag & SAMPLES_FLAG)
        m_measure_object.set_samples(samples);
    if(flag & DIVIDER_FLAG)
        m_measure_object.set_divider(divider);
    if(flag & START_MEAS_FLAG)
        sts = m_measure_object.start_measurement();
    return(sts);
    }

LWORD  RFP_TM_OBJECT::ltx_only_reg_write ( RFP_SET_REGISTER_TYPE type, LWORD id, LWORD data, LWORD mask ) 
    { 
    LWORD sts            = STS_OK; 

    switch(type)
        {
        case RFP_RF_MOD0_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(0, id, data,mask);
          break;
        case RFP_RF_MOD1_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(1, id, data,mask);
          break;
        case RFP_RF_MOD2_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(2, id, data,mask);
          break;
        case RFP_RF_MOD3_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(3, id, data,mask);
          break;
        case RFP_MUX_REGS:
          sts=m_th_manager.ltx_only_reg_write_mux(id, data, mask);
          break;
        case RFP_FIFO_REGS:
          sts=m_measure_object.ltx_only_reg_write_fifo(id,data,mask);
          break;
        case RFP_MEAS_IN_REGS:
          sts=m_measure_object.ltx_only_reg_write_meas_in(id,data,mask);
          break;
        case RFP_PM_CLK_REGS:
          sts=m_pm_object.ltx_only_reg_write(id, data, mask);
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_REGISTER_NUMBER );
          printf ( "Bad type of : %d\n", type );
          break;
        }

    return sts; 
    }

LWORD  RFP_TM_OBJECT::ltx_only_reg_read (RFP_SET_REGISTER_TYPE type, LWORD id, LWORD *val )
    {
    LWORD sts = STS_OK; 

    switch(type)
        {
        case RFP_RF_MOD0_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(0, id, val);
          break;
        case RFP_RF_MOD1_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(1, id, val);
          break;
        case RFP_RF_MOD2_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(2, id, val);
          break;
        case RFP_RF_MOD3_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(3, id, val);
          break;
        case RFP_MUX_REGS:
          sts=m_th_manager.ltx_only_reg_read_mux(id, val);
          break;
        case RFP_FIFO_REGS:
          sts=m_measure_object.ltx_only_reg_read_fifo(id,val);
          break;
        case RFP_MEAS_IN_REGS:
          sts=m_measure_object.ltx_only_reg_read_meas_in(id,val);
          break;
        case RFP_PM_CLK_REGS:
          sts=m_pm_object.ltx_only_reg_read(id, val);
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_REGISTER_NUMBER );
          break;
        }

    return sts;
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_init ( RFP_GPIB_CHAN chan ) 
    { 
    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_init ());
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_init ());
    else
        return (STS_OK); //RJN RFP_GPIB_ILLEGAL_CHANNEL;
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_listen ( RFP_GPIB_CHAN chan, WORD addr, WORD max_bytes,
                                             TEXT *out_string ) 
    {
    LWORD sts;
    WORD eoi = 1;
    
    if ( NULL == out_string ) {sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT); return sts;};
    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_listen ( addr, out_string, max_bytes, eoi ));
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_listen ( addr, out_string, max_bytes, eoi ));
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_dev_clr ( RFP_GPIB_CHAN chan, WORD adr )

    {
    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_dev_clr ( adr ));
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_dev_clr ( adr ));
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_glbl_dev_clr ( RFP_GPIB_CHAN chan ) 
    { 

    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_glbl_dev_clr ());
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_glbl_dev_clr ());
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_trigger ( RFP_GPIB_CHAN chan, WORD adr )    
    { 

    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_trigger ( adr ));
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_trigger ( adr ));
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_untalk_unlisten ( RFP_GPIB_CHAN chan )  
    { 

    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_untalk_unlisten ( ));
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_untalk_unlisten ());
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_remote_enable ( RFP_GPIB_CHAN chan, 
                                                    BOOL enable ) 
    { 
    
    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_remote_enable ( enable ));
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_remote_enable ( enable ));
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_timeout ( RFP_GPIB_CHAN chan, FLOAT timeout )  
    { 
    if(chan == RFP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_timeout ( timeout ));
    else if(chan == RFP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_timeout ( timeout ));
    else
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFP_TM_OBJECT::ltx_only_gpib_talk ( RFP_GPIB_CHAN chan, WORD addr,
                                           TEXT *str, BOOL end )  
    { 
    LWORD cc;

    cc =(LWORD)strlen(str); 
    if((chan < RFP_GPIB_CHAN_0) || (chan > RFP_GPIB_CHAN_1))
        return (RFP_GPIB_ILLEGAL_CHANNEL);
    else
        {
        if(chan == RFP_GPIB_CHAN_0)
            return(m_gpib_ch0.talk(addr, str, end));
        else
            return(m_gpib_ch1.talk(addr, str,  end));
        }
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_src_path ( WORD port, WORD gen_type, WORD path )
    {
    LWORD sts = STS_OK;
    sts = m_levels_freq_object.ltx_only_set_src_path ( &m_conn_object, port,
                                                       gen_type, path );
    return sts;
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_measure_path ( WORD port, WORD path )
    {
    LWORD sts = STS_OK;
    sts =  m_levels_freq_object.ltx_only_set_measure_path (
               &m_measure_object, &m_conn_object, port, path );
    return sts;
    }


LWORD  RFP_TM_OBJECT::ltx_only_gen_set ( RF_GEN_TYPE gen, RFP_VOLTS_DBM units, 
                         FLOAT level, DOUBLE freq )  
    { 
    LWORD sts = STS_OK; 
    sts = m_levels_freq_object.ltx_only_gen_set ( gen, units, level, freq );
#ifdef DEBUG
    if ( STS_OK == sts ) 
        {
        // SQA self-test
        RFP_STATUS s;
        FLOAT dbmlevel;
        any_level_units_to_dbm ( units, level, &dbmlevel);
        get_status ( &s );
        if ( s.gen_status[gen].freq != freq )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            printf ( "Status Page freq %f differs from set freq %f\n",
                     s.gen_status[gen].freq , freq );
            }
        else if ( s.gen_status[gen].out_level != dbmlevel )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            printf ( "Status Page level %f differs from set level %f\n",
                     s.gen_status[gen].out_level , dbmlevel );
            }
        }
#endif //DEBUG
    
    return sts; 
    }

LWORD  RFP_TM_OBJECT::ltx_only_path_set (WORD port, RF_GEN_TYPE gen,
                                          WORD in_path,WORD gain_path)
    { 
    LWORD sts = STS_OK;
    WORD a, b, c;
    RF_GEN_TYPE d;
    a = port;
    b = in_path;
    c = gain_path;
    d = gen;
    //        m_th_manager.ltx_only_path_set ( port, gen, in_path, gain_path);
    return sts; 
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_component_src_path ( WORD port,
                                         RFP_SRC_GAIN_COMPONENT pre,
                                         RFP_SRC_GAIN_COMPONENT post)
    
    {
    LWORD sts = STS_OK;

    if ((sts = m_th_manager.gate_port_off ( port )) != STS_OK)  // gate port off
        return(sts);
    if((sts=m_th_manager.set_src_gain(port,pre,post)) != STS_OK)
        return (sts);
    return(m_th_manager.gate_port_on ( port ));  // gate port on
    }
LWORD  RFP_TM_OBJECT::ltx_only_set_component_measure_path_if ( WORD port,
                                     RFP_MEAS_GAIN_COMPONENT port_path,
                                     RFP_MEAS_GAIN_COMPONENT meas_path,
                                     RFP_MEAS_GAIN_COMPONENT A2_gain,
                                     RFP_MEAS_GAIN_COMPONENT A3_gain,
                                     RFP_MEAS_GAIN_COMPONENT pga_gain
                                     )
    {
    LWORD sts=STS_OK;
    PGA_INPUT_GAIN inp_gain=PGA_INP_GAIN_X1;//Shut up compiler
    RFP_PORT_STATE port_state;
    
    port_state=m_conn_object.get_port_state(port);
    switch(port_path)
        {
        case PORT_DIRECT_ATT_NEG_26DB:
        case PORT_DIRECT_THRU_NEG_6DB:
        case PORT_DIRECT_AMP_POS_26DB:
            if(PORT_IS_NOT_SCALAR(port_state))
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_PATH_MISMATCH);
                return sts;
                } 
            break;
        case PORT_INC_ATT_AMP_POS_8DB:
        case PORT_INC_ATT_THRU_NEG_10DB:
          if(PORT_IS_NOT_INCIDENT(port_state))
              {
              sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_PATH_MISMATCH);
              return sts;
              }
          break;
        case PORT_REFL_ATT_AMP_POS_8DB:
        case PORT_REFL_ATT_THRU_NEG_10DB:
          if(PORT_IS_NOT_REFLECTED(port_state))
              {
              sts_fail ( &sts, __FILE__, __LINE__,RFP_MEAS_PATH_MISMATCH);
              return  sts;
              }
          break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
            return sts;
        }
        
    if((sts=m_th_manager.set_meas_gain(port, NO, port_path, meas_path, A2_gain,
                                              A3_gain)) !=STS_OK)
          return (sts);

    switch ( pga_gain )
        {
        case IF_PGA_MULTIPLY_1 :
          inp_gain = PGA_INP_GAIN_X1 ;
          break;
        case IF_PGA_MULTIPLY_2 :
          inp_gain = PGA_INP_GAIN_X2 ;
          break;
        case IF_PGA_MULTIPLY_4 :
          inp_gain = PGA_INP_GAIN_X4 ;
          break;
        case IF_PGA_MULTIPLY_8 :
          inp_gain = PGA_INP_GAIN_X8 ;
          break;
        default:
          sts=RFP_SW_FAULT;
          break;
        }

    if(sts==STS_OK)
        m_measure_object.set_meas_input_gain(inp_gain);
    return (sts);
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_component_measure_path_wbif ( WORD port,
                                     RFP_MEAS_GAIN_COMPONENT port_path,
                                     RFP_MEAS_GAIN_COMPONENT meas_path,
                                     RFP_MEAS_GAIN_COMPONENT A9_gain
                                     )
    {
    return(m_th_manager.set_meas_gain_wbif(port, NO, port_path, meas_path,
                                         A9_gain));
    }
                                      
LWORD  RFP_TM_OBJECT::ltx_only_set_resbw ( RESBW_MODE resbw ) 
    {return ( m_measure_object.ltx_only_set_resbw ( resbw ) );}

LWORD  RFP_TM_OBJECT::ltx_only_get_measure_raw_data ( LWORD *samp, LWORD *data )
    {return(m_measure_object.ltx_only_measure_raw(samp, data));}


LWORD  RFP_TM_OBJECT::ltx_only_connect_meas_to_test_port ( VOID )  
    { 
    LWORD sts = STS_OK; 
    sts = m_measure_object.ltx_only_connect_meas_to_test_port();
    return sts; 
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_wbif_path( WORD port, WORD type )
    { 
    LWORD sts = STS_OK; 
    sts = m_th_manager.ltx_only_set_wbif_path ( port, type );
    return sts; 
    }

LWORD  RFP_TM_OBJECT::ltx_only_connect_if ( IF_OUTPUT_OPTS opt )  
    { 
    LWORD sts = STS_OK; 
    sts = m_measure_object.ltx_only_connect_if ( opt );
    return sts; 
    }

LWORD RFP_TM_OBJECT::ltx_only_read_last_oneport ( RFP_VOLTS_DBM units,
          FLOAT meas_val[RFP_MAX_ONEPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK; 
    sts = m_calc_object.read_last_oneport (units, meas_val);
    return sts; 
    }

LWORD RFP_TM_OBJECT::ltx_only_read_last_twoport ( RFP_VOLTS_DBM units,
          FLOAT meas_val[RFP_MAX_TWOPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK; 
    sts = m_calc_object.read_last_twoport (units, meas_val);
    return sts; 
    }

LWORD RFP_TM_OBJECT::sqa_standard_mode( BOOL use_maxl1 )
    {
    LWORD sts = STS_OK;
    // SQA self-test
    RFP_PORT_STATE port_state;
    WORD gen_set;
    RFP_STATUS s1;
    WORD gen_type;
    BOOL att_path_locked;
    WORD range_mode;
    WORD gen;
    WORD port;
    WORD i;
    
    RF_GEN_SHORT_STS conn_sts_local;
    get_status ( &s1 );
    for ( i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];
        port_state = m_conn_object.get_port_state ( port );
        if ( PORT_IS_NOT_SRC(port_state) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            return sts;
            } 
        gen_set = m_conn_object.get_port_gen_assignment(port);
        for ( gen = 0; gen < NUM_RF_GEN; gen++ )
            {
            conn_sts_local = rfp_port_state_to_short_sts ( (RF_GEN_TYPE)gen, port_state );
            if ( (GEN_BIT(gen) & gen_set) &&
                 ( (GEN_SOURCING    == conn_sts_local) ||
                   (GEN_SOURCING_TT == conn_sts_local) ) )
                {
                gen_type = (WORD)s1.gen_status[gen].gen_type;
                if ( gen_type != gen ) 
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    return sts;
                    } 

                att_path_locked = s1.gen_status[gen].att_path_locked;
                if ( use_maxl1 != att_path_locked ) 
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    return sts;
                    } 

                range_mode = s1.gen_status[gen].range_mode;
                if ( RFP_STANDARD_MODE != range_mode ) 
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    return sts;
                    } 
                }
            }
        }
    return sts;
    }

LWORD RFP_TM_OBJECT::sqa_src_lev_freq (RFP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
          FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2)
    {
    // SQA self-test
    LWORD sts = STS_OK;
    RFP_PORT_STATE port_state;
    WORD gen_set;
    RFP_STATUS s1;
    WORD gen_type;
    RF_GEN_SHORT_STS conn_sts_local;
    DOUBLE freq;
    WORD count;
    FLOAT port_io_level;
    WORD  i;
    WORD port;
    WORD gen;
    FLOAT level_margin = ACCEPTABLE_DB_ERROR;
        
    get_status ( &s1 );
    for ( i = 0; i < port_list.length; i++ )
        {
        port = port_list.ports[i];
        port_state = m_conn_object.get_port_state ( port );
        if ( PORT_IS_NOT_SRC(port_state) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            return sts;
            } 
        if ( use_fl2 && ( ! PORT_IS_TT(port_state) ) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            return sts;
            } 
        if ( use_f2_offset && ( ! PORT_IS_TT(port_state) ) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            return sts;
            } 
        if ( (! use_fl2) &&
	     (! use_f2_offset) &&
	     (PORT_IS_TT(port_state)) ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
            return sts;
            } 
                 
        gen_set = m_conn_object.get_port_gen_assignment(port);
        count = 0;
        for ( gen = 0; gen < NUM_RF_GEN; gen++ )
            {
            conn_sts_local = rfp_port_state_to_short_sts ( (RF_GEN_TYPE)gen, port_state );
            if ( (GEN_BIT(gen) & gen_set) &&
                 ( (GEN_SOURCING    == conn_sts_local) ||
                   (GEN_SOURCING_TT == conn_sts_local) ) )
                {
                gen_type = (WORD)s1.gen_status[gen].gen_type;
                if ( gen_type != gen ) 
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    return sts;
                    } 

                freq = s1.gen_status[gen].freq;
                if ( (count == 0) && (freq != freqf1) ) 
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    return sts;
                    } 
                else if ( (count == 1) && (use_f2_offset) )
                    {
                    if ( freq != (freqf1+freqf2) )  
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                        return sts;
                        } 
                    }
                else if ( (count == 1) && (freq != freqf2) ) 
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                    return sts;
                    } 

                port_io_level = s1.gen_status[gen].port_io_level;
                    
                if (count == 0)
                    {
                    any_level_units_to_dbm ( units, level_l1, &level_l1);
                    if ( (! RFP_IS_WITHIN_MARGIN (port_io_level, level_l1, level_margin)) )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                        return sts;
                        } 
                    }
                if (count == 1)
                    {
                    any_level_units_to_dbm ( units, level_l2, &level_l2);
                    if ( (! RFP_IS_WITHIN_MARGIN (port_io_level, level_l2, level_margin)) )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFP_SQA_SELF_TEST_FAILURE);
                        return sts;
                        } 
                    }
                count++;
                }
            }
        }
    return sts;
    }


/*-h- LWORD RFP_TM_OBJECT::add_modulation_mode ( RFP_MODULATION_TYPES mod_typ, RFP_CHAN_FLAG chan_sts ) 
 * 
 *       mod_typ  - What type of modulation to set
 *       chan_sts - Whether channels were provided or not
 *
 *  Adds the modulation mode on the ports specified.
 */
LWORD  RFP_TM_OBJECT::add_modulation_mode ( RFP_MODULATION_TYPES mod_typ,
                                            RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                            RFP_CHAN_FLAG        chan_sts)
    {
    LWORD sts = STS_OK;
    WORD gen_set;
    WORD gen;
    RFP_MODULATION_INPUTS mod_inputs[NUM_RF_GEN];
    RFP_MODULATION_INPUTS gen_mod;
    RFP_MODULATION_TYPES  mod_typ_gen;
    RFP_MODULATION_TYPES  mod_typ_gen_1;

    if ( MOD_OFF == mod_typ )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_OFF_MOD_IS_NOT_ADDABLE );
        return sts;
        }
    
    // Get the sourcing generators
    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type, chan_sts, &gen_set );

    // Initialize the mod_inputs
    for ( gen = 0; gen < NUM_RF_GEN; gen++ ) mod_inputs[gen] = NO_MOD_INPUT;
    
    // Now evaluate the generators and get the modulation inputs for each gen
    if ( STS_OK == sts ) sts = mod_inputs_from_mod_types ( mod_inputs, gen_set,
                                                           mod_typ );
    if ( STS_OK != sts ) return sts;
    
    // Now check to see if any gens are already set there.  If so, fault.
    for (gen = 0; gen < NUM_RF_GEN; gen++ )
        {
        // This is tricky.  We have to see if the modulation connection for
        // the gen is already taken.  We use mod_typ_gen for this.  We also
        // have to see if an AM modulation is already set.  We use mod_typ_gen_1 for
        // this.  We do this because the gens can stay on the modulation mode,
        // but the connection can not be already set.  Also, we have to test for
        // AM, and mod_typ_gen can not provide this info, hence mod_typ_gen_1.
        gen_mod       = m_levels_freq_object.ltx_only_get_gen_mod_inputs ( gen );
        mod_typ_gen_1 = m_levels_freq_object.ltx_only_get_gen_modulation ( gen );
        if ( STS_OK == sts ) sts = mod_types_from_mod_inputs ( gen_mod, &mod_typ_gen);
        
        if ( mod_typ & mod_typ_gen )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_MOD_ALREADY_SET_ON_A_GEN );
            return sts;
            }
        else if ( IS_AM_MODULATION(mod_typ) && IS_AM_MODULATION(mod_typ_gen_1) )
            {
            // If an AM modulation mode is already set on this gen
            if ( (GEN_BIT(gen) & gen_set) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFP_AM_MOD_ALREADY_SET_ON_A_GEN );
                return sts;
                }
            }
        }

    // Clear the modulation for this modulation type
    sts = m_th_manager.reset_modulation_input( mod_typ );
    
    // Now set the modulation for each gen
    for (gen = 0; gen < NUM_RF_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_user_mod_mode((RF_GEN_TYPE)gen, mod_typ);
            if ( ( STS_OK == sts ) && ( mod_typ != AM_INTERNAL ) )
                {
                sts = ltx_only_set_mod_input((RF_GEN_TYPE)gen, mod_inputs[gen]);
                }
            }
        }

    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::set_modulation_mode ( RFP_MODULATION_TYPES mod_typ, RFP_CHAN_FLAG chan_sts) 
 * 
 *       mod_typ  - modulation to set
 *       chan_sts - Whether channels were provided or not
 *
 *  Sets the modulation mode on the ports specified.
 */
LWORD  RFP_TM_OBJECT::set_modulation_mode ( RFP_MODULATION_TYPES mod_typ,
                                            RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                            RFP_CHAN_FLAG        chan_sts)
    {
    LWORD sts = STS_OK;
    WORD gen_set;
    WORD gen;

    // If it is a global clear, clear out all the modulation connections.
    // We need to do this because the per-gen statement will not clear IQ
    if ( (chan_sts == RFP_ALL_CHANS) && (mod_typ == MOD_OFF) )
        {
        sts=m_th_manager.set_modulation_input ((RF_GEN_TYPE)NO_ENTRY,NO_MOD_INPUT);
        if ( STS_OK != sts ) return sts;
        }
    
    // Get the sourcing generators
    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type,
                                                 chan_sts, &gen_set );

    // Now clear each gen
    for (gen = 0; gen < NUM_RF_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_user_mod_mode((RF_GEN_TYPE)gen, MOD_OFF);
            if ( STS_OK == sts ) sts = ltx_only_set_mod_input((RF_GEN_TYPE)gen, NO_MOD_INPUT); 
            }
        }

    if ( mod_typ != MOD_OFF)
        {
        // Now add the specified modulation mode
        if ( STS_OK == sts ) sts = add_modulation_mode (mod_typ, tone_type,
                                                        gen_type, chan_sts);
        }
    
    return sts;
    }


LWORD RFP_TM_OBJECT::set_am_internal_params ( RFP_TONE_TYPE tone_type,
                                              SHORT_GEN_TYPE gen_type,
                                              DOUBLE am_int_freq,
                                              RFP_RATIO_UNITS rat_unit, FLOAT ratio )
    {
    LWORD sts = STS_OK;
    WORD  gen_set ;
    WORD  gen;

    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type, RFP_CHANS_SENT, &gen_set );

    for (gen = 0; gen < NUM_RF_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_am_internal_params (
                                               gen, am_int_freq, rat_unit, ratio );
            }
        }   
    return sts;
    }

LWORD RFP_TM_OBJECT::set_am_external_params ( RFP_TONE_TYPE tone_type,
                                              SHORT_GEN_TYPE gen_type,
                                              AM_EXT_MODULATION_TYPE am_ext_typ,
                                              RFP_RATIO_UNITS rat_unit, FLOAT ratio )
    {
    LWORD sts = STS_OK;
    WORD  gen_set ;
    WORD  gen;

    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type, RFP_CHANS_SENT, &gen_set );

    for (gen = 0; gen < NUM_RF_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_am_external_params (
                                                        gen, am_ext_typ, rat_unit, ratio );
            }
        }
    return sts;
    }

/*-h- LWORD RFP_TM_OBJECT::get_src_gen_set ( RFP_CHAN_FLAG chan_sts, WORD *gen_set_out ); 
 * 
 *       chan_sts     - Whether the ports are specified or not
 *       *gen_set_out - The bit mask of generators 
 *
 *  This function captures the set of generators that are sourcing whether the
 *  ports are provided or not.
 */
LWORD  RFP_TM_OBJECT::get_src_gen_set ( RFP_TONE_TYPE tone_type,
                                        SHORT_GEN_TYPE gen_type,
                                        RFP_CHAN_FLAG  chan_sts,
                                        WORD *gen_set_out )
    {
    LWORD sts = STS_OK;
    WORD gen, port, i;
    RFP_PORT_STATE port_state;
    WORD gen_set;
    RF_GEN_SHORT_STS conn_sts_local;
    WORD port_list_len;
    WORD port_list_loc [RFP_MAX_PORTS];
    WORD *port_list_ptr;
    SHORT_GEN_TYPE sh_gen;
    BOOL port_is_src;

    // initialize gen set out
    *gen_set_out = 0;
    
    // Set up either a local port list of all ports, or use the global list
    if ( RFP_CHANS_SENT == chan_sts )
        {
        port_list_len = port_list.length;
        port_list_ptr = &port_list.ports[0];
        }
    else // all gens
        {
        port_list_len = RFP_MAX_PORTS;
        for ( i = 0; i < RFP_MAX_PORTS; i++ ) port_list_loc[i] = i+1;
        port_list_ptr = &port_list_loc[0];
        }

    // Loop over all connected source ports, and build the set of generators
    for ( i = 0; i < port_list_len; i++ )
        {
        port = port_list_ptr[i];
        port_state = m_conn_object.get_port_state ( port );
        gen_set = m_conn_object.get_port_gen_assignment(port);
        port_is_src = FALSE;
        for ( gen = 0; gen < NUM_RF_GEN; gen++ )
            {
            conn_sts_local = rfp_port_state_to_short_sts ( (RF_GEN_TYPE)gen, port_state );
            if (GEN_BIT(gen) & gen_set)
                {
                gen_type_to_short_type ( (RF_GEN_TYPE)gen, &sh_gen ); 
                if (GEN_SOURCING == conn_sts_local) 
                    {
                    port_is_src = TRUE;
                    if ( tone_type == RFP_TWOTONE )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_IS_NOT_TWOTONE );
                        }
                    else if ( (gen_type == sh_gen) ||
                              (gen_type == (SHORT_GEN_TYPE)NO_ENTRY) )
                        {
                        *gen_set_out |= GEN_BIT(gen);
                        }
                    }
                else if (GEN_SOURCING_TT == conn_sts_local)
                    {
                    port_is_src = TRUE;
                    if ( tone_type == RFP_ONETONE )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_IS_NOT_ONETONE );
                        }
                    else if ( (gen_type == sh_gen) ||
                              (gen_type == (SHORT_GEN_TYPE)NO_ENTRY) )
                        {
                        *gen_set_out |= GEN_BIT(gen);
                        }
                    }
                }
            }

        // Make sure that the port passed in is not served only by the local osc
        gen = LOCAL_OSC;
        if ( (GEN_BIT(gen) & gen_set) && (RFP_CHANS_SENT == chan_sts ) && (FALSE == port_is_src) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_PORT_IS_NOT_SOURCE);
            return sts;
            }
        }
    return sts;
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_mod_type(RF_GEN_TYPE gen_type,RFP_MODULATION_TYPES mod_type,FLOAT
                                            depth, DOUBLE af_freq)
    {
    LWORD sts = STS_OK;
 
    sts = m_levels_freq_object.ltx_only_set_modulation_mode(gen_type,mod_type,depth,af_freq);
  
    return (sts);
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_mod_input(RF_GEN_TYPE gen_type, RFP_MODULATION_INPUTS mod_input)
    {
    LWORD sts = STS_OK;

    sts = m_levels_freq_object.ltx_only_set_modulation_input(gen_type, mod_input, &m_th_manager);
    if  (sts != STS_OK) return sts;
    
    return (sts);
    }

LWORD  RFP_TM_OBJECT::ltx_only_set_mod_power_input(RF_GEN_TYPE gen_type, RFP_MODULATION_POWER_INPUTS power_input)
    {
    LWORD sts = STS_OK;
  
    sts=m_th_manager.set_mod_power_input(gen_type, power_input);
    if (power_input == POWER_OFF)    
        sts = m_levels_freq_object.ltx_only_set_modulation_power (power_input,gen_type, OFF_STATE);
    else
        {
        sts = m_levels_freq_object.ltx_only_set_modulation_power (power_input,gen_type, ON_STATE);
        sts=m_th_manager.set_mod_power_input(gen_type, power_input);  
        }
  
    return (sts);
    }

LWORD  RFP_TM_OBJECT::ltx_get_last_twoport_cals ( WORD port, WORD port2,
                           FLOAT twoport_cal[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    LWORD i,j;
    WORD  portdummy;
    portdummy = port;
    portdummy = port2;

    for (i=0; i<RFP_MAX_TWOPORT_CORR_TERMS; i++)
        {
        for (j=0; j<NUM_RFP_COMPLEX_NUM; j++ )
            {
            twoport_cal[i][j] = glbl_st.tm_2p_adj_cals[i][j];
            RFP_DEBUG_CALS_(printf("twoport_cal[%ld][%ld] = %f\n",i,j,twoport_cal[i][j]));
            }
        }
    
    return (sts);
    }

LWORD  RFP_TM_OBJECT::ltx_get_last_oneport_cals ( WORD port,
                            FLOAT oneport_cal[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;

    LWORD i,j;
    WORD  portdummy;
    portdummy = port;

    for (i=0; i<RFP_MAX_ONEPORT_CORR_TERMS; i++)
        {
        for (j=0; j<NUM_RFP_COMPLEX_NUM; j++ )
            {
            oneport_cal[i][j] = glbl_1p_cals[i][j];
            }
        }
    
    return (sts);
    }

// This code runs in init_hw in the sim.  It checks to see what the limits across
// frequencies are of the attenuator switching points.  This is triggered
// by a command line switch.
VOID RFP_TM_OBJECT::switch_point_program ( RFP_SWITCH_PTS pts )
    {
    RFP_SWITCH_PTS foo; foo = pts;  // Keep compiler happy
#ifdef IT_IS_DOUBTFUL_THIS_STILL_WORKS
#endif // ...DOUBTFUL...
    }







