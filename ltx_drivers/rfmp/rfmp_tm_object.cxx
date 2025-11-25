//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfmp_tm_object.cxx  --  
//
//  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
//  00-08-07    dlr     Created from rfp_tm_object.cxx
//  00-08-15    dlr     Added 5'th RF gen
//  00-08-16    dlr     Changed RFMP_GEN_4 to gpib_bus_1
//
//////////////////////////////////////////////////////////////////////


#ifdef VXWORKS
#include "taskLib.h"
#include "sysLib.h"
#include "wdLib.h"
#include "memLib.h"
#endif   /* VXWORKS */

#include "rfmp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "rfmp_tm_object.hxx"
#include "rfmp_util.hxx"
#include "rfmp_local.hxx"
#include "include/rfmp_init.ph"
#include "include/rfmp_sts.blt.h"
#include "include/tm_head_util.h"
#include "include/tm_tbox_lib.ph"
#include "include/tm_macros.h"
#include "include/tm_inventory_iudb.h"
#include "include/rfmp_main.ph"
#include "rfmp_resbw_mode_tab.hxx"
#include "include/rfmp_enum_strings.h"

const FLOAT DEVICE_CLR_SECONDS = 0.015;  // 15 ms delay
const FLOAT ACCEPTABLE_DB_ERROR = 0.001;

// Global vars store the result of the previous measurement 
FLOAT global_phase[RFMP_MAX_PORTS];
FLOAT global_voltlevel[RFMP_MAX_PORTS];
FLOAT glbl_1p_cals[RFMP_MAX_PORTS][RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];
FLOAT glbl_2p_cals[RFMP_MAX_PORTS][RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];

RFMP_TM_OBJ_STATUS glbl_st[RFMP_MAX_PORTS];


struct RFMP_MOD_INPUT_RULE
    {
    RFMP_MODULATION_TYPES  mod_typ;
    RFMP_MODULATION_INPUTS mod_input[NUM_RFMP_GEN];
    };
#define RFMP_MOD_RULES_ENTRY(typ,gen1,gen2,gen3,gen4) { (RFMP_MODULATION_TYPES)typ, \
                                                       { (RFMP_MODULATION_INPUTS)gen1, \
                                                         (RFMP_MODULATION_INPUTS)gen2, \
                                                         (RFMP_MODULATION_INPUTS)gen3, \
                                                         (RFMP_MODULATION_INPUTS)gen4 } }
       
/*-h- PRIVATE mod_inputs_from_mod_types ( RFMP_MODULATION_INPUTS *mod_inputs, WORD gen_set, RFMP_MODULATION_TYPES mod_typ ) 
 * 
 *       *mod_inputs - The outgoing modulation inputs for the gens passed in
 *       gen_set     - The set of generators do determine modulation rules for
 *       mod_typ     - The type of modulation to apply rules to
 *
 *  This routine determines the set of modulation inputs for a set of generators
 *  given the type of modulation and the set of gens that is passed in.
 */
PRIVATE LWORD mod_inputs_from_mod_types ( RFMP_MODULATION_INPUTS *mod_inputs,
                                          WORD gen_set, RFMP_MODULATION_TYPES mod_typ )
    {
    LWORD sts = RFMP_CANT_FIND_VALID_MOD_RULE;
    LWORD i;
    WORD  gen;
    BOOL  next_tab_entry;
    RFMP_MOD_INPUT_RULE *rule;
    
    // make these static & local since the ppc does not initialize globals correctly
    static RFMP_MOD_INPUT_RULE mod_rules_tab[] =
        {
        //                     connection           rf1             rf2            aux         lo
        RFMP_MOD_RULES_ENTRY ( AM_INTERNAL,  NO_MOD_INPUT,   NO_MOD_INPUT, NO_MOD_INPUT, NO_MOD_INPUT ),

        RFMP_MOD_RULES_ENTRY ( AM_EXTERNAL,     AM_CHAN_1,      AM_CHAN_2,     NO_ENTRY,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY ( AM_EXTERNAL,     AM_CHAN_1,       NO_ENTRY,     NO_ENTRY,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY ( AM_EXTERNAL,      NO_ENTRY,      AM_CHAN_1,     NO_ENTRY,  NO_ENTRY ),
                                      
        RFMP_MOD_RULES_ENTRY (   PULSE_MOD,  PULSE_CHAN_1,   PULSE_CHAN_2,     NO_ENTRY,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (   PULSE_MOD,  PULSE_CHAN_1,       NO_ENTRY,     NO_ENTRY,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (   PULSE_MOD,      NO_ENTRY,   PULSE_CHAN_1,     NO_ENTRY,  NO_ENTRY ),
                                      
        RFMP_MOD_RULES_ENTRY (      IQ_MOD,      NO_ENTRY,       NO_ENTRY,    IQ_CHAN_1,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (      IQ_MOD,      NO_ENTRY,      IQ_CHAN_1,     NO_ENTRY,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (      IQ_MOD,      NO_ENTRY,      IQ_CHAN_2,    IQ_CHAN_1,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (      IQ_MOD,     IQ_CHAN_1,       NO_ENTRY,     NO_ENTRY,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (      IQ_MOD,     IQ_CHAN_1,       NO_ENTRY,    IQ_CHAN_2,  NO_ENTRY ),
        RFMP_MOD_RULES_ENTRY (      IQ_MOD,     IQ_CHAN_1,      IQ_CHAN_2,     NO_ENTRY,  NO_ENTRY )
        };
    static LWORD glbl_num_rules_in_tab = sizeof(mod_rules_tab)/sizeof(RFMP_MOD_INPUT_RULE);
                                     

#ifdef DEBUG
    printf ( "Mod types = %s, Gen set = %d, rules in tab %ld\n" ,
             get_RFMP_MOD_TYPE_str ( mod_typ ),
             gen_set, glbl_num_rules_in_tab );
#endif
    
    for ( i = 0; i < glbl_num_rules_in_tab; i++ )
        {
        rule = &(mod_rules_tab[i]);
        
        if ( mod_typ != rule->mod_typ ) continue;

        next_tab_entry = NO;
        for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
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

/*-h- PRIVATE LWORD mod_types_from_mod_inputs ( RFMP_MODULATION_INPUTS mod_inputs, RFMP_MODULATION_TYPES *mod_typ ) 
 * 
 *       mod_inputs - The modulation inputs
 *       *mod_typ   - The mod type that results from it
 *
 *  This function abstracts the mod type from the mod inputs
 */
PRIVATE LWORD mod_types_from_mod_inputs ( RFMP_MODULATION_INPUTS mod_inputs,
                                          RFMP_MODULATION_TYPES *mod_typ )
    {
    LWORD sts = STS_OK;
    *mod_typ = MOD_OFF;
    
    if ( (mod_inputs & IQ_CHAN_1)    || (mod_inputs & IQ_CHAN_2)    )
        {
        *mod_typ = (RFMP_MODULATION_TYPES)((LWORD)*mod_typ | (LWORD)IQ_MOD);
        }
    if ( (mod_inputs & PULSE_CHAN_1) || (mod_inputs & PULSE_CHAN_2) )
        {
        *mod_typ = (RFMP_MODULATION_TYPES)((LWORD)*mod_typ | (LWORD)PULSE_MOD);
        }
    if ( (mod_inputs & AM_CHAN_1)    || (mod_inputs & AM_CHAN_2)    )
        {
        *mod_typ = (RFMP_MODULATION_TYPES)((LWORD)*mod_typ | (LWORD)AM_EXTERNAL);
        }
        
    return sts;
    }

LWORD RFMP_TM_OBJECT::get_status(RFMP_STATUS *s)
    {
    LWORD sts = STS_OK;
    GPIB_BUS *bus_map[2] = { &m_gpib_ch0, &m_gpib_ch1 };

    // First clear the status struct
    if ( s == NULL ) {sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    memset ( s, 0, sizeof ( RFMP_STATUS ) );

    //RJN Need to check for head active
    m_conn_object.get_status(s);
    m_calfactors.get_status( &(s->cal_status) );
    m_measure_object.get_status ( &(s->meas_status) );
    m_measure_object.get_reg_status (s);
    sts = m_levels_freq_object.get_status(&m_conn_object, &m_measure_object,
                                          bus_map, s);
    m_pm_object.get_status(s);

    // Get the status of the current twoport calfactors
    WORD j;
    for (j = 0; j < RFMP_MAX_DIGITIZER; j++)
        {
        if ( NO_ENTRY != s->meas_status.port[j] )
            {
            s->tm_obj_status[j] = glbl_st[s->meas_status.port[j] - 1];
            }
        }

    // Get the global error buffer
    strncpy ( s->var_status.ltx_only_err_buf, global_err_buf, RFMP_ERR_BUF_SZ-1 );

    // Get the free memory on the TM
#ifdef VXWORKS
#define NUM_FREE_BLKS 5
    LWORD buflen[NUM_FREE_BLKS];
    BYTE  *buf[NUM_FREE_BLKS];
    LWORD i;
    s->var_status.tm_free_mem = 0;
    for ( i = 0; i < NUM_FREE_BLKS; i++ )
        {
        buflen[i] = (LWORD)memFindMax();
        buf[i]    = new BYTE[buflen[i]];
        s->var_status.tm_free_mem += buflen[i];
        }
    for ( i = 0; i < NUM_FREE_BLKS; i++ )  delete[] buf[i];
#else
    // Get a per-head approximation in sim
    LWORD st_state_mem   = 2000 * sizeof(RFMP_STATUS);
    LWORD calfactor_mem  = s->cal_status.ram_bytes_used;
    LWORD this_mem       = sizeof(RFMP_TM_OBJECT);
    s->var_status.tm_free_mem = (RFMP_PROC_MEM_16MEG/MAX_HEAD_NUM) -
                                (calfactor_mem + st_state_mem + this_mem);
#endif
    

    return sts;
    }

VOID RFMP_TM_OBJECT::init(TEXT * name, LWORD ss)
    {
    TEXT obj_name[RFMP_MAX_OBJ_NAME];
    GPIB_BUS *gpib_bus[2] = { &m_gpib_ch0, &m_gpib_ch1 };
    LWORD i,j;
    WORD  hd_idx;

    DBX_BEGIN("TM_OBJECT.init");
    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)     m_cal_mode[hd_idx] = FALSE; 

    //Clear global error buffer
    global_err_buf[0] = '\0';

    // Reset the digitizer to measure module mapping
    rfmp_meas_mod_to_digitizer_reset(1);
    rfmp_meas_mod_to_digitizer_reset(2);

    WORD tm_name_len = (WORD)strlen (name) + 1;
    sts_clear_err_buf(); 
    
    RFMP_BASE_OBJECT::init ( name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".pm_object", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_pm_object.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".gpib_ch0", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_gpib_ch0.init ( obj_name, ss, 0 );
    gpib0 = &m_gpib_ch0;
    
    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".gpib_ch1", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_gpib_ch1.init ( obj_name, ss, 1 );
    gpib1 = &m_gpib_ch1;

    // We need these low level objects initialized to obtain info for
    // the higher level objects.  It seems we need a delay before we try
    // to use the gpib after initialization.
    m_pm_object.init_hw(); //PM_object needs to be first because it resets  
    m_gpib_ch0.init_hw();  // the board. This will undo, the gpib chip setup
    m_gpib_ch1.init_hw();  // which is done by the gpib object              
    rfmp_internal_wait ( DEVICE_CLR_SECONDS );

    m_gpib_ch0.ltx_only_glbl_dev_clr();
    m_gpib_ch1.ltx_only_glbl_dev_clr();
    m_gpib_ch0.ltx_only_remote_enable(YES);
    m_gpib_ch1.ltx_only_remote_enable(YES);
    rfmp_internal_wait ( DEVICE_CLR_SECONDS );
    
    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".th_manager", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_th_manager.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".calfactors", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_calfactors.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".levels_freq_object", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_levels_freq_object.init ( obj_name, ss, &m_th_manager, gpib_bus );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".conn_object", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_conn_object.init ( obj_name, ss, &m_th_manager, &m_levels_freq_object );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".measure_object", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_measure_object.init ( obj_name, ss );

    obj_name[0] = '\0';
    strncat( obj_name, name, RFMP_MAX_OBJ_NAME );
    strncat( obj_name, ".calc_object", RFMP_MAX_OBJ_NAME - tm_name_len );
    m_calc_object.init ( obj_name, ss );

    m_cur_ss_valid = (BOOL *) NULL;
    m_num_ss       =ss; 

    // Create localized TM stored states storage for 2port vector src port
    for(i = 0; i < MAX_HEAD_NUM; i++)
        {
        for (j=0; j < RFMP_MAX_DIGITIZER; j++)
            {
            m_2port_src[i][j] = (WORD *) new WORD[ss];
            if (NULL == m_2port_src[i][j])
                {
                DBX_END();
                return;
                }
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


LWORD RFMP_TM_OBJECT::store_state   ( LWORD ss )
    {
    LWORD sts = STS_OK;
    
    ss--;  // decrement so it ranges from 0 for array indices
    if (ss >= m_num_ss)         
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_STORED_STATE);
        return sts;
        } 
    if(m_cur_ss_valid == NULL)  
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        } 
    
    // Save the twoport source port even if we aren't in vector mode
    WORD  hd  = get_current_head();
    WORD  j;
    RFMP_MEAS_STATUS msr_sts;
    m_measure_object.get_status ( &msr_sts );
    for (j=0; j < RFMP_MAX_DIGITIZER; j++)
        {
        if ( NO_ENTRY != msr_sts.port[j] )
            {
            m_2port_src[hd-1][j][ss] = glbl_st[msr_sts.port[j] - 1].tm_2p_src_port;
            }
        }

    // Now save the hardware state
    if((sts=m_conn_object.store_state(ss)) != STS_OK)    return (sts);
    if((sts=m_levels_freq_object.store_state(ss)) != STS_OK)    return (sts);
    if((sts=m_calfactors.store_state(ss)) != STS_OK)    return (sts);
    if((sts=m_measure_object.store_state(ss)) != STS_OK)    return (sts);
    if((sts=m_calc_object.store_state(ss)) != STS_OK)    return (sts);
    if((sts=m_th_manager.store_state(ss)) != STS_OK)    return (sts);
    
    
    m_cur_ss_valid[ss] =YES;

    return sts;
    }

LWORD RFMP_TM_OBJECT::restore_state ( LWORD ss, BOOL restore_all_gens )
    {
    LWORD sts = STS_OK;
    WORD  i;
    WORD  gen_path_set, gen_set;
    
    ss--;  // decrement so it ranges from 0 for array indices
    if (ss >= m_num_ss)               
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_STORED_STATE);
        return sts;
        } 
    else if(m_cur_ss_valid[ss]==NO)   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_STORED_STATE); 
        return sts;
        } 
    else if(m_cur_ss_valid == NULL)   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        } 


    // Gate all the ports off
    for ( i = 1; i <= RFMP_MAX_PORTS; i++ )  m_th_manager.gate_port_off ( i );
     
    // First restore the connect state to find the gens required to restore
    if((sts=m_conn_object.restore_state(ss)) != STS_OK)    return (sts);

    // Now get the set of gens to restore
    gen_set = 0;
    if (TRUE == restore_all_gens)
        {
        for (i = 0; i < NUM_RFMP_GEN; i++) gen_set |= GEN_BIT(i);
        }
    else // only connected gens
        {
        gen_path_set = 0;
        for (i = 1; i <= RFMP_MAX_PORTS; i++)
            {
            gen_path_set |= m_conn_object.get_port_gen_assignment ( i );
            }
        
        // Convert gen paths to gens
        for (i = 0; i < NUM_RFMP_GEN_PATHS; i++)
            {
            if ( GEN_BIT(i) & gen_path_set )
                {
                gen_set |= GEN_BIT( RFMP_GEN_PATH_TO_GEN_TYPE(i) );
                }
            }
        }

    // Restore all the higher-level states.  We do not care if
    // uninvolved lower-level registers float. 
    if((sts=m_levels_freq_object.restore_state(ss, gen_set)) != STS_OK)    return (sts);
    if((sts=m_calfactors.restore_state(ss)) != STS_OK)    return (sts);
    if((sts=m_calc_object.restore_state(ss)) != STS_OK)    return (sts);

    // Now restore the lower-level states.  This should sync up
    // all the registers with the above states and gate the necessary ones on
    if((sts=m_measure_object.restore_state(ss)) != STS_OK)  return (sts);
    if((sts=m_th_manager.restore_state(ss)) != STS_OK)    return (sts);

    // Now finish up with stuff that is calculated, rather than stored
    if ( MM_VECTOR_TWOPORT == m_measure_object.get_meas_mode() )
        {
        WORD hd = get_current_head();
        WORD j;
        RFMP_MEAS_STATUS msr_sts;
        m_measure_object.get_status ( &msr_sts );
        for (j = 0; j < RFMP_MAX_DIGITIZER; j++)
            {
            if ( NO_ENTRY != msr_sts.port[j] )
                {
                sts = set_glbl_twoport_cals( hd, msr_sts.port[j], m_2port_src[hd-1][j][ss] );
                if (STS_OK != sts) return (sts);
                }
            }
        }
    
    return STS_OK;
    }

/*-h- LWORD RFMP_TM_OBJECT::done_head_baselines ( WORD head ) 
 * 
 *       head -
 * 
 *  This routine takes actions that are necessary after we
 *  know that inventory/baselines are done.
 */
LWORD RFMP_TM_OBJECT::done_head_baselines ( WORD head )
    {
    LWORD sts =STS_OK;

    DBX_BEGIN("TM_OBJECT.done_head_baselines");

    sts=m_calfactors.renew_nominals(head);
    
    DBX_END();
    return sts;
    }


LWORD RFMP_TM_OBJECT::activate      ( WORD head )
    {
    LWORD sts =STS_OK;
    WORD  i;

    DBX_BEGIN("TM_OBJECT.activate");

    if      (head == RFMP_HEAD_A)  m_cur_ss_valid = m_a_ss_valid;
    else if (head == RFMP_HEAD_B)  m_cur_ss_valid = m_b_ss_valid;
    else
        {
        m_cur_ss_valid = NULL;
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_HEAD_NUMBER );
        return sts;
        }

    // First, gate all the ports off
    for ( i = 1; i <= RFMP_MAX_PORTS; i++ )  m_th_manager.gate_port_off ( i );

    // Restore all the higher-level states.  We do not care if
    // uninvolved lower-level registers float. 
    if((sts=m_calfactors.activate(head)) != STS_OK)    return (sts);
    if((sts=m_conn_object.activate(head)) != STS_OK)    return (sts);
    if((sts=m_levels_freq_object.activate(head)) != STS_OK)    return (sts);
    if((sts=m_calc_object.activate(head)) != STS_OK)    return (sts);

    // Now restore the lower-level states.  This should sync up
    // all the registers with the above states and gate the necessary ones on
    if((sts=m_measure_object.activate(head)) != STS_OK)    return (sts);
    if((sts=m_th_manager.activate(head)) != STS_OK)    return (sts);

    // Now finish up with stuff that is calculated, rather than stored
    if ( MM_VECTOR_TWOPORT == m_measure_object.get_meas_mode() )
        {
        WORD j;
        RFMP_MEAS_STATUS msr_sts;
        m_measure_object.get_status ( &msr_sts );
        for (j = 0; j < RFMP_MAX_DIGITIZER; j++)
            {
            if ( NO_ENTRY != msr_sts.port[j] )
                {
                sts = set_glbl_twoport_cals( head, msr_sts.port[j], m_2port_cur_src[head-1][j] );
                if (STS_OK != sts) return (sts);
                }
            }
        }

    DBX_END();
    return STS_OK;
    }

LWORD RFMP_TM_OBJECT::deactivate    ( WORD head )
    {
    LWORD sts =STS_OK;
    WORD  i;
    
    DBX_BEGIN("TM_OBJECT.deactivate");

    // First store the local stuff
    if ( MM_VECTOR_TWOPORT == m_measure_object.get_meas_mode() )
        {
        WORD j;
        RFMP_MEAS_STATUS msr_sts;
        m_measure_object.get_status ( &msr_sts );
        for (j = 0; j < RFMP_MAX_DIGITIZER; j++)
            {
            if ( NO_ENTRY != msr_sts.port[j] )
                {
                m_2port_cur_src[head-1][j] = glbl_st[ msr_sts.port[j]-1 ].tm_2p_src_port;
                }
            }
        }


    if((sts=m_conn_object.deactivate(head)) !=STS_OK)           { DBX_END(); return sts;}
    if((sts=m_th_manager.deactivate(head)) !=STS_OK)            { DBX_END(); return sts;}
    if((sts=m_levels_freq_object.deactivate(head)) !=STS_OK)    { DBX_END(); return sts;}
    if((sts=m_calc_object.deactivate(head)) !=STS_OK)           { DBX_END(); return sts;}
    if((sts=m_measure_object.deactivate(head)) !=STS_OK)        { DBX_END(); return sts;}
    if((sts=m_calfactors.deactivate(head)) !=STS_OK)            { DBX_END(); return sts;}
    
    // Lastly, gate all the ports off
    for ( i = 1; i <= RFMP_MAX_PORTS; i++ )  m_th_manager.gate_port_off ( i );

    m_cur_ss_valid = (BOOL *) NULL; 

    DBX_END()
    return sts;
    }

LWORD RFMP_TM_OBJECT::init_board(BOOL full_reset)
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

LWORD RFMP_TM_OBJECT::init_hw       ( VOID )
    {
    LWORD sts = STS_OK;
    
    DBX_BEGIN("TM_OBJECT.init_hw");
    // We do these inits here, even though we did them in the 'init' routine
    m_pm_object.init_hw();      
    sts = m_gpib_ch0.init_hw(); 
    sts = m_gpib_ch1.init_hw();
    rfmp_internal_wait ( DEVICE_CLR_SECONDS );

    m_gpib_ch0.ltx_only_glbl_dev_clr();
    m_gpib_ch1.ltx_only_glbl_dev_clr();
    m_gpib_ch0.ltx_only_remote_enable(YES);
    m_gpib_ch1.ltx_only_remote_enable(YES);
    rfmp_internal_wait ( DEVICE_CLR_SECONDS );
   
    m_th_manager.init_hw();
    sts = m_levels_freq_object.init_hw();
    sts = m_measure_object.init_hw();
    sts = m_conn_object.init_hw();
    sts = m_calfactors.init_hw();
    
    DBX_END();
    return(sts);
    }
LWORD RFMP_TM_OBJECT::reinit(WORD head)
    {
    WORD i;
    LWORD sts =STS_OK; 
    
    DBX_BEGIN("TM_OBJECT.reinit");
    if(head ==RFMP_HEAD_A)
        {
        for(i=0; i<m_num_ss; i++)    m_a_ss_valid[i] = NO; 
        }
    else if(head ==RFMP_HEAD_B)
        {
        for(i=0; i<m_num_ss; i++)    m_b_ss_valid[i] = NO;
        }
    
    if((sts=m_conn_object.reinit(head)) !=STS_OK)        { DBX_END(); return sts;}
    if((sts=m_th_manager.reinit(head)) !=STS_OK)         { DBX_END(); return sts;}
    //    if((sts=m_levels_freq_object.reinit(head)) !=STS_OK)
    //    { DBX_END(); return sts;}
    if((sts=m_calfactors.reinit(head)) !=STS_OK)         { DBX_END(); return sts;}
    if((sts=m_measure_object.reinit(head)) !=STS_OK)     { DBX_END(); return sts;}
    if((sts=m_calc_object.reinit(head)) !=STS_OK)        { DBX_END(); return sts;}
    DBX_END();
    return STS_OK;
    }
    
VOID RFMP_TM_OBJECT::init_hw_for_inventory( VOID )
    {
    m_th_manager.init_hw_for_inventory();
    }

LWORD RFMP_TM_OBJECT::disable_cal_mode (WORD head)
    {
    // The head can be either 1 or 2
    LWORD sts = STS_OK;
    
    DBX_BEGIN("TM_OBJECT.enable_cal_mode");
    if ( head != 0 ) m_cal_mode[head-1] = FALSE;
    DBX_END();
    return sts;    
    }

LWORD RFMP_TM_OBJECT::enable_cal_mode (WORD head)
    {
    // The head can be either 1 or 2
    LWORD sts = STS_OK;
    
    DBX_BEGIN("TM_OBJECT.enable_cal_mode");
    if ( head != 0 ) m_cal_mode[head-1] = TRUE;
    DBX_END();
    return sts;    
    }

////////////////////////////RESET_RFMP/////////////////////
//
//  If reset_all, then need to call pm_object.init_hw first, since it resets
//     the board requiring the GPIB chips to be set up again. Otherwise call
//     pm_object.reset_rfmp which resets the PM interface and REF clock.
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
//    levels_freq_obj.reset_rfmp is called to notify that rfmp reset has occurred.
//
//
LWORD  RFMP_TM_OBJECT::reset_rfmp ( RFMP_RESET_TYPE type )
    {
    LWORD sts = STS_OK;
    LWORD x;
    INT gpib_sts;//We throw it away, but it's here because RF3G uses it
    WORD hd;
    
    DBX_BEGIN("TM_OBJECT.reset_rfmp");

    hd =  get_current_head();

    // Turn off the calibration mode to turn on software licensing    
    disable_cal_mode ( hd );

    // Reset the digitizer to measure module mapping
    rfmp_meas_mod_to_digitizer_reset(hd);

    // Disconnect all the ports before reinitializing them
    for(x=0; x < RFMP_MAX_PORTS; x++)
        {
        disconnect(RFMP_SRC_AND_MEAS, x+1);
        }

    if(type == RFMP_ALL)
        {
        m_pm_object.init_hw();
        gpib_sts=m_gpib_ch0.init_hw();
        gpib_sts=m_gpib_ch1.init_hw();
        }
    else     m_pm_object.reset_rfmp();
     
    m_th_manager.init_hw();
    m_conn_object.init_hw();
    rfmp_init_alarms_faults();
    m_conn_object.init_hw();
    m_measure_object.init_hw();
    m_calfactors.init_hw();

    if((type == RFMP_ALL) || (type == RFMP_GEN))
        {
        #ifdef VXWORKS    
        taskDelay((INT) (0.020 * sysClkRateGet()));
        #endif	/* VXWORKS */
        
        sts = m_levels_freq_object.init_hw (); 
        }
    else  sts = m_levels_freq_object.reset_rfmp (); 
    
    //  If the rfmp is not reset or if "reset rfmp" is excuted before
    //  connecting source and measure ports, then the rfmp is settled within the
    //  18ms wait time.
    //  
    //  If "reset rfmp -all" is executed before connecting source and
    //  measure ports, then the rfmp usually is not settled after 18ms and may
    //  require up to 100ms to settle.  The first 50ms or more it looks as if
    //  there is no signal at all.
    //  
    //  If "reset rfmp and generators" is executed before connecting source
    //  and measure ports, then the rfmp usually is settled after 18ms, but
    //  occasionally (1/3 times) may require up to 50ms to settle.
    if      (type == RFMP_ALL)  rfmp_internal_wait ( 0.1  );
    else if (type == RFMP_GEN)  rfmp_internal_wait ( 0.05 );
    else ;  // Do nothing and rely on wait for rfmp to settle

    DBX_END();
    return sts;
    }

        

/*-h- LWORD RFMP_TM_OBJECT::gate_src_port ( WORD port, RFMP_GATE_MODES on_off ) 
 * 
 *       port   - The port to gate
 *       on_off - Whether to gate it on or off
 *
 *  Gates a source port on or off.
 */
LWORD RFMP_TM_OBJECT::gate_src_port ( WORD port, RFMP_GATE_MODES on_off )
    {
    LWORD sts = STS_OK;
    sts = m_conn_object.enable_src( port ,on_off);
#ifdef DEBUG
    // SQA self-test
    RFMP_STATUS s;
    get_status ( &s );
    RFMP_PORT_STATE port_state = s.port_status[port-1].state;
    if ( (STS_OK == sts) && (PORT_IS_SRC(port_state)) )
        {
        // We can not ensure the gate is on or off until both the user and
        // ltx-only gate on or off are set.
        if(on_off == RFMP_GATE_ON)
            {
            if ( ! PORT_SRC_ENABLED(port_state) )
                {
                // Try gating the ltx only on and try again
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFMP_GATE_ON);
                get_status ( &s );
                port_state = s.port_status[port].state;
                if ( ! PORT_SRC_ENABLED(port_state) )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                    }
                // set it back to what it was
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFMP_GATE_OFF);
                }
            }
        else // Port not enabled
            {
            if ( PORT_SRC_ENABLED(port_state) )
                {
                // Try gating the ltx only off and try again
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFMP_GATE_OFF);
                get_status ( &s );
                port_state = s.port_status[port].state;
                if ( PORT_SRC_ENABLED(port_state) )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                    }
                // set it back to what it was
                m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, RFMP_GATE_ON);
                }
            }
        }
#endif // DEBUG
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::gate_ltx_only_src_port ( WORD port, RFMP_GATE_MODES on_off ) 
 * 
 *       port   - The port to gate
 *       on_off - Whether to gate it on or off
 *
 *  Gates a source port on or off.  This refers to the gating
 *  which controls the levels-freq object controlled gating.
 */
LWORD RFMP_TM_OBJECT::gate_ltx_only_src_port ( WORD port, RFMP_GATE_MODES on_off )
    {
    LWORD sts = STS_OK;
    sts = m_levels_freq_object.ltx_only_gate_port( port, &m_conn_object, on_off);
    return sts;
    }



/*-h- LWORD RFMP_TM_OBJECT::wait_to_settle ( FLOAT timeout, BOOL *is_settled ) 
 * 
 *  Waits until either the timeout or until the generators are settled.
 */
LWORD RFMP_TM_OBJECT::wait_to_settle ( FLOAT timeout, BOOL *is_settled )
    {
    LWORD sts = STS_OK;
    FLOAT seconds_per_poll = .001;  // 1 mSec wait
    
    RFMP_TIME_TYPE start_time;
    
    *is_settled = FALSE;
    start_time = rfmp_get_current_time();
    while ( ( STS_OK == sts ) &&
            ( FALSE == *is_settled ) &&
            ( (DOUBLE)timeout > rfmp_get_time_elapsed (start_time) ) )
        {
        DEBUG_( printf ( "Time elapsed (ms) = %f\n", rfmp_get_time_elapsed (start_time)/1000.0) );
        sts = m_levels_freq_object.get_settle_status(is_settled);
        
        if ( FALSE == *is_settled ) rfmp_internal_wait ( seconds_per_poll );
        }
    
    return sts; 
    }

LWORD RFMP_TM_OBJECT::get_settle_status ( BOOL *settled )
    {
    LWORD sts = STS_OK;
    sts = m_levels_freq_object.get_settle_status(settled);
    return sts; 
    }

LWORD RFMP_TM_OBJECT::set_settle_time ( FLOAT settle_time )
    {
    LWORD sts = STS_OK;
    m_levels_freq_object.reset_time_to_settle ( settle_time );
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::enable_lo(RFMP_LO_USE type) 
     { 
     LWORD sts = STS_OK;
     sts = m_conn_object.enable_lo(type);
     return sts; 
     }

LWORD  RFMP_TM_OBJECT::conn_source(RFMP_CONN_SRC_OPTIONS opt, WORD port)
    {
    LWORD sts = STS_OK; 
    if ( STS_OK == sts ) sts = m_conn_object.conn_source(opt, port);
    if ( STS_OK == sts ) sts = m_levels_freq_object.set_port_gate_off(
                               port, RFMP_SOURCE, &m_conn_object);
#ifdef DEBUG
     if ( STS_OK == sts )
         {
         // SQA self-test
         RFMP_PORT_STATE port_state = m_conn_object.get_port_state ( port );
         switch (opt)
             {
             case RFMP_SRC_RF:
                 if ( ! PORT_IS_RF(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             case RFMP_SRC_AUX:
                 if ( ! PORT_IS_AUX(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             case RFMP_CONN_SRC_TWOTONE:
                 if ( ! PORT_IS_TT(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             default:
                 sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             }
         }
#endif //DEBUG
    return sts;
    }

LWORD  RFMP_TM_OBJECT::conn_meas(RFMP_CONN_MEAS_OPTIONS opt, WORD port)
    {
    LWORD sts = STS_OK; 
    if ( STS_OK == sts ) sts = m_conn_object.conn_meas(opt, port);
#ifdef DEBUG
     if ( STS_OK == sts )
         {
         // SQA self-test
         RFMP_PORT_STATE port_state = m_conn_object.get_port_state ( port );
         switch (opt)
             {
             case MEAS_SCALAR:
                 if ( ! PORT_IS_SCALAR(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             case MEAS_INCIDENT:
                 if ( ! PORT_IS_INCIDENT(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             case MEAS_REFLECTED:
                 if ( ! PORT_IS_REFLECTED(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             default:
                 sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             }
         }
#endif //DEBUG
    return sts;
    }

LWORD  RFMP_TM_OBJECT::disconnect( RFMP_CONNECT_TYPE type, WORD port)
    {
    LWORD sts = STS_OK; 
    // First we gate off the port, then disconnect it.
    if ( STS_OK == sts ) sts = m_levels_freq_object.disconnect_mod(
                               port, type, &m_conn_object, &m_th_manager);
    if ( STS_OK == sts ) sts = m_levels_freq_object.set_port_gate_off(
                               port, type, &m_conn_object );
    if ( STS_OK == sts ) sts = m_conn_object.disconnect(port, type);

    if ( (RFMP_MEASURE==type) || (RFMP_SRC_AND_MEAS==type) ) m_measure_object.update_port(NO_ENTRY);
         
#ifdef DEBUG
     if ( STS_OK == sts )
         {
         // SQA self-test
         RFMP_PORT_STATE port_state = m_conn_object.get_port_state ( port );
         switch (type)
             {
             case RFMP_SOURCE:
                 if ( PORT_IS_SRC(port_state) ) sts_fail
                                                    ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             case RFMP_MEASURE:
                 if ( PORT_IS_MEAS(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             case RFMP_SRC_AND_MEAS:
                 if ( PORT_IS_CONNECTED(port_state) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             default:
                 sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                 break;
             }
         }
#endif //DEBUG
    return sts;
    }

LWORD  RFMP_TM_OBJECT::get_src_port_freq ( WORD port, DOUBLE *freq )
    {
    LWORD sts = STS_OK; 
    WORD  gen_set;
    RFMP_PORT_STATE port_state;
    WORD  gen;
    DOUBLE loc_freq = 0;
    
    *freq = 0;
    port_state = m_conn_object.get_port_state ( port );
    if ( (! PORT_IS_CONNECTED(port_state)) ||
         (  PORT_IS_NOT_SRC  (port_state)) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
        return sts;
        }

    /* Loop through all the gens in the gen set.  If there is more than one,
     * as in twotone, then choose the highest frequency
     */
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        if ( gen == RFMP_LOCAL_OSC ) continue;
        if ( GEN_BIT(gen) & gen_set )
            {
            sts = get_gen_freq ( (RFMP_GEN_TYPE)gen, &loc_freq );
            if (STS_OK != sts) break;
            if (loc_freq > *freq) *freq = loc_freq;
            }
        }

    if ( (STS_OK == sts) && (0 == *freq) )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        }
    return sts;
    }

LWORD RFMP_TM_OBJECT::get_gen_freq ( RFMP_GEN_TYPE gen, DOUBLE *freq )
    {
    return  ( m_levels_freq_object.get_gen_freq ( gen, freq ) );
    }

LWORD RFMP_TM_OBJECT::get_gen_level ( RFMP_GEN_TYPE gen, FLOAT *level )
    {
    return  ( m_levels_freq_object.get_gen_level ( gen, level ) );
    }

/*-h- LWORD RFMP_TM_OBJECT::fast_mode(RFMP_RANGE_MODE mode, FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 ) 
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
LWORD  RFMP_TM_OBJECT::fast_mode(WORD port, BOOL l1_spec, BOOL l2_spec, RFMP_RANGE_MODE mode, 
                                FLOAT maxl1, FLOAT maxl2, 
                                FLOAT minl1, FLOAT minl2 ) 
    { 
    LWORD sts = STS_OK; 
    
    sts = m_levels_freq_object.fast_mode(&m_conn_object,
                                         l1_spec, l2_spec, port, mode,  
                                         maxl1, maxl2, minl1, minl2 ) ;
    if ( STS_OK != sts ) 
        {
        fprintf ( global_ostream, "Error: Port %d error %s\n", 
                  port,  rfmp_sts_msg(sts) );
        }
    
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::standard_mode(WORD port, BOOL use_maxl1, BOOL use_maxl2, 
    RFMP_VOLTS_DBM max_units, FLOAT maxl1, FLOAT maxl2 ) 
    { 
    LWORD sts = STS_OK; 

    sts = m_levels_freq_object.standard_mode ( &m_conn_object,
                                               port, max_units,
                                               use_maxl1, use_maxl2, maxl1, maxl2,
                                               NO, NO, 0, 0 );

    if ( STS_OK != sts ) 
        {
        printf ( "Error: Port %d error %s\n", port,  rfmp_sts_msg(sts) );
        }

    return sts; 
    }

LWORD  RFMP_TM_OBJECT::src_lev_freq(WORD port, WORD cal_port,
                                    RFMP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
                                    FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2) 
    { 
    LWORD sts = STS_OK; 
    
    sts = m_levels_freq_object.src_lev_freq ( &m_calfactors, &m_conn_object,
                                              port, cal_port, units, use_fl2, use_f2_offset,
                                              level_l1, level_l2, freqf1, freqf2) ;
    if ( STS_OK != sts ) 
        {
        printf ( "Error: Port %d error %s\n", 
                 port,  rfmp_sts_msg(sts) );
        }

    return sts; 
    }

LWORD  RFMP_TM_OBJECT::set_src_phase(WORD port, SHORT_GEN_TYPE gen_type,
                                     RFMP_ANGLE_UNITS units, FLOAT phase)
    { 
    LWORD sts = STS_OK; 
    FLOAT phase_rad;

    if ( RFMP_DEGREE == units ) phase_rad = (RFMP_PI * phase) / 180 ;
    else                       phase_rad = phase;

    sts = m_levels_freq_object.set_src_phase(&m_conn_object,port,gen_type,phase_rad);
    if ( STS_OK != sts ) 
        {
        fprintf ( global_ostream, "Error: Port %d error %s\n", port, rfmp_sts_msg(sts) );
        }
    return sts; 
    }


/*-h- LWORD RFMP_TM_OBJECT::set_oneport_vector( RFMP_RESBW_MODE resbw, FLOAT level, DOUBLE freq, RFMP_VOLTS_DBM level_flag ) 
 * 
 *       resbw      - The resbw mode to set
 *       level      - The max level output of the port
 *       freq       - The freq to do the test at
 *       units      - The volts or dbm input for the max level
 *
 *  This sets up the oneport vector hardware.
 */
LWORD  RFMP_TM_OBJECT::set_oneport_vector( WORD port, WORD cal_port, RFMP_RESBW_MODE resbw, FLOAT level,
                                           DOUBLE freq, RFMP_VOLTS_DBM units )
    {
    LWORD sts = STS_OK;

    // Disconnect, and make sure the module is completely disconnected
    if ( STS_OK == sts ) sts = disconnect( RFMP_SRC_AND_MEAS, port );
    if ( STS_OK == sts ) sts = m_conn_object.make_sure_module_is_available(port);

        // Set the source(s) to standard mode with onetone sourcing
    if ( STS_OK == sts ) sts = m_conn_object.conn_source(RFMP_SRC_RF, port) ; 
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
                                                  port, cal_port, units, NO, NO,
                                                  level, 0.0, freq, 0.0) ;
        }

    // Hook up the measure incident to this port.  
    if ( STS_OK == sts ) sts = m_conn_object.conn_meas ( MEAS_INCIDENT, port );

    // Now set up the measure module
    if ( STS_OK == sts )
        {
        sts = set_digitizer_meas ( port, cal_port, resbw, units, level, freq, 
                                   RFMP_MODE_CW, MEAS_INCIDENT, MM_VECTOR_ONEPORT );
        }

    if ( STS_OK != sts ) printf ( "Error: Port %d error %s\n", port,  rfmp_sts_msg(sts) );
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::set_twoport_vector( RFMP_RESBW_MODE resbw, FLOAT level, RFMP_VOLTS_DBM dut_gain_units, FLOAT dut_gain, DOUBLE freq, RFMP_VOLTS_DBM level_flag ) 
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
LWORD RFMP_TM_OBJECT::set_twoport_vector(WORD portA, WORD portB,
                                         WORD cal_portA, WORD cal_portB,
                                         RFMP_RESBW_MODE resbw, FLOAT level,
                                         RFMP_VOLTS_DBM dut_gain_units, FLOAT dut_gain,
                                         DOUBLE freq, RFMP_VOLTS_DBM level_flag )
    {
    LWORD sts = STS_OK;
    FLOAT meas_level;
    FLOAT src_level;
    WORD  hd = get_current_head();
    RFMP_CONN_MEAS_OPTIONS  meas_conn = MEAS_REFLECTED;

    // Get the ports and check to make sure they are on the same module
    if ( m_th_manager.get_module_from_port( portA ) != m_th_manager.get_module_from_port( portB ) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_TWOPORT_PORTS_ON_DIFF_MODS );
        }

    // Resolve the dut gain and level into dbm to get this out of the way
    if ( STS_OK == sts ) sts = any_level_units_to_dbm ( level_flag, level, &src_level );
    if ( STS_OK == sts ) sts = any_level_units_to_dbm ( dut_gain_units,
                                                        dut_gain, &dut_gain );
    dut_gain_units = RFMP_DBM;
    level_flag     = RFMP_DBM;
    
    // Disconnect, and make sure the module is completely disconnected
    if ( STS_OK == sts ) sts = disconnect( RFMP_SRC_AND_MEAS, portA );
    if ( STS_OK == sts ) sts = disconnect( RFMP_SRC_AND_MEAS, portB );
    if ( STS_OK == sts ) sts = m_conn_object.make_sure_module_is_available(portA);
    if ( STS_OK == sts ) sts = m_conn_object.make_sure_module_is_available(portB);

    // Set the source(s) to standard mode with onetone sourcing on the first port
    if ( STS_OK == sts ) sts = m_conn_object.conn_source(RFMP_SRC_RF, portB) ; 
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
                                                  portB, cal_portB, level_flag, NO, NO,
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
        sts = set_digitizer_meas ( portA, cal_portA, resbw, level_flag, meas_level, freq, 
                                   RFMP_MODE_CW, meas_conn, MM_VECTOR_TWOPORT );
        }

    // Now set the global twoport calfactors
    // Now set up the measure module
    if ( STS_OK == sts )
        {
        sts = set_glbl_twoport_cals( hd, portA, portB) ;
        }
    

    if ( STS_OK != sts ) printf ( "Error: Ports %d and %d error %s\n", portA, portB, rfmp_sts_msg(sts) );
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::set_digitizer_meas ( WORD port, WORD cal_port, RFMP_RESBW_MODE resbw, RFMP_VOLTS_DBM units, FLOAT level, DOUBLE freq, RFMP_ATTEN_PATH_MODE mode, RFMP_CONN_MEAS_OPTIONS meas_type, RFMP_MEASURE_MODE meas_mode) 
 * 
 *       port      - The TM port
 *       cal_port  - The loadboard port
 *       resbw     - The resbw number
 *       units     -
 *       level     -
 *       freq      -
 *       mode      -
 *       meas_type -
 *       meas_mode -
 * 
 */
LWORD  RFMP_TM_OBJECT::set_digitizer_meas ( WORD port, WORD cal_port, RFMP_RESBW_MODE resbw,
                                            RFMP_VOLTS_DBM units, FLOAT level,
                                            DOUBLE freq, RFMP_ATTEN_PATH_MODE mode,
                                            RFMP_CONN_MEAS_OPTIONS meas_type,
                                            RFMP_MEASURE_MODE meas_mode) 
    { 
    LWORD sts = STS_OK; 
    INT   first, last;
    WORD  gen_set;
    RFMP_PORT_STATE port_state;
    DOUBLE if_freq, lo_freq;
    FLOAT port_dbmlevel;
    FLOAT meas_calfactor;
    RFMP_MEASURE_PATHS     meas_path;
    RF_GEN_SHORT_STS      conn_sts = GEN_MEASURING;
    RFMP_WBIF_OUTPUT_OPTS      opt = RFMP_ONBOARD_DIGITIZER;
    WORD                  hd = get_current_head();

    // Fault if the lo gen is not connected as measure
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
        }
    port_state = m_conn_object.get_port_state ( port );
    if ( PORT_IS_NOT_MEAS(port_state) ) 
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LO_IS_SOURCE);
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
        if (MEAS_SCALAR    == meas_type)
            {
            if      (PORT_IS_INCIDENT(port_state)  ) meas_type = MEAS_INCIDENT;
            else if (PORT_IS_REFLECTED(port_state) ) meas_type = MEAS_REFLECTED;
            else ; // Leave meas_type alone
            }
        else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        }

    get_first_and_last_meas_path_index ( conn_sts, &first, &last,
                                         mode, opt, meas_type );

    // If it is a quad port, adjust the level coming into the (buried) TM port.
    FLOAT quad_port_adjusted_lvl;
    quad_port_adjusted_lvl = port_dbmlevel + get_quad_port_msr_gain( hd, port, freq, sts );
    if ( (MEAS_REFLECTED == meas_type) || (MEAS_INCIDENT == meas_type) )
        {
        // If it is a vector measurement, take out the frequency response
        // and range with that level instead.
        get_atten_vector_measure_path ( hd, port, first, last,
                                        quad_port_adjusted_lvl, freq, &meas_path );
        }
    else   // Scalar path
        {
        // Search through the global tables to find the measure path.
        get_atten_measure_path ( hd, port, first, last,
                                 quad_port_adjusted_lvl, freq, &meas_path );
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
            sts = m_calfactors.get_measure_cal ( hd, cal_port, meas_path, freq,
                                                 if_freq, &meas_calfactor );
            }
        }
    m_measure_object.update_measure_path      ( meas_path );
    m_measure_object.update_measure_calfactor ( rfmp_dig_map(hd, port), meas_calfactor );

    // Now set the amplifier on the pld
    m_measure_object.set_pld_amp (
        meas_gain_path[meas_path].get_component(IF_PGA_GAIN_STAGE) );

    // Set up the measure module registers
    if ( STS_OK == sts )
        {
        m_measure_object.update_port ( port );
        sts = m_measure_object.set_meas_type ( resbw, meas_mode );
        }

    if ( STS_OK != sts ) 
        {
        fprintf ( global_ostream, "Error: Port %d error %s\n",
                  port,  rfmp_sts_msg(sts) );
        }
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        // SQA self-test
        RFMP_STATUS s;
        get_status ( &s );
        
        if ( s.meas_status.meas_path  != meas_path      )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.meas_mode  != meas_mode      ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.resbw      != resbw          ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        }
#endif // DEBUG
    return sts; 
    }



LWORD  RFMP_TM_OBJECT::set_noise_meas ( WORD port, WORD cal_port,
                                        RFMP_NOISE_CALCS fig_fact, RFMP_VOLTS_DBM units, 
                                        FLOAT gain, DOUBLE freq ) 
    { 
    LWORD sts = STS_OK; 
    RFMP_NOISE_CALCS f;
    INT   first, last;
    WORD  gen_set;
    RFMP_PORT_STATE port_state;
    DOUBLE if_freq, lo_freq;
    FLOAT port_dbmlevel;
    FLOAT noise_fig_cal;
    FLOAT gain_bw_cal;
    FLOAT dut_available_gain_db = 0.0;
    RFMP_MEASURE_PATHS     meas_path;
    RFMP_RESBW_MODE            resbw     = RFMP_RMS_NOISE;
    RFMP_ATTEN_PATH_MODE   mode      = RFMP_MODE_CW;
    RFMP_MEASURE_MODE      meas_mode = MM_NOISE;
    RFMP_WBIF_OUTPUT_OPTS      opt       = RFMP_ONBOARD_DIGITIZER;
    RF_GEN_SHORT_STS      conn_sts  = GEN_MEASURING;
    RFMP_CONN_MEAS_OPTIONS meas_type = MEAS_SCALAR;
    WORD                  hd = get_current_head();
    FLOAT                 NOISE_PER_HZ = -174.0;  // dBm/Hz
    FLOAT                 NOISE_BW     = 64000;   // Filter bw Hz
    FLOAT                 noise_floor;
    FLOAT                 meas_calfactor;

    f = fig_fact;  // We do not care, just keep the compiler happy

    // Fault if the lo gen is not connected as measure
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
        return sts;
        }
    port_state = m_conn_object.get_port_state ( port );
    if ( PORT_IS_NOT_MEAS(port_state) ) 
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LO_IS_SOURCE);
        return sts;
        } 
        
    // Get dut available gain from the gain and units
    if ( RFMP_DBM == units ) dut_available_gain_db = gain;
    else if ( gain <= 0 )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_LVL_VALUE );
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
    FLOAT quad_port_adjusted_lvl;
    quad_port_adjusted_lvl = port_dbmlevel + get_quad_port_msr_gain( hd, port, freq, sts );
    get_first_and_last_meas_path_index ( conn_sts, &first, &last, mode, opt, meas_type );
    get_atten_measure_path ( hd, port, first, last,
                             quad_port_adjusted_lvl, freq, &meas_path );
    sts = m_calfactors.get_measure_cal (
        hd, cal_port, meas_path, freq, if_freq, &meas_calfactor );
    if ( STS_OK != sts )  return sts;

        // Set the measure params for the LO 
    sts = m_levels_freq_object.set_measure ( 
        port, port_dbmlevel, lo_freq, freq, meas_path );
    if ( STS_OK != sts )  return sts;
        
        // Now set the parameters on the measure object so it can check
        // to make sure the measure agrees with the setup and update the
        // calfactor.
    sts = m_calfactors.get_noise_fig_cal ( hd, cal_port, meas_path, freq, &noise_fig_cal );
    if ( STS_OK != sts )  return sts;

    sts = m_calfactors.get_gain_bw_cal  ( hd, cal_port, meas_path, freq, &gain_bw_cal );
    if ( STS_OK != sts )  return sts;

    m_measure_object.update_measure_path      ( meas_path );
    m_measure_object.update_measure_calfactor ( rfmp_dig_map(hd, port), meas_calfactor );
    m_measure_object.update_noise_fig_cal     ( rfmp_dig_map(hd, port), noise_fig_cal );
    m_measure_object.update_gain_bw_cal       ( rfmp_dig_map(hd, port), gain_bw_cal   );
    m_measure_object.update_dut_gain          ( dut_available_gain_db );

    // Now set the amplifier on the pld
    m_measure_object.set_pld_amp (
        meas_gain_path[meas_path].get_component(IF_PGA_GAIN_STAGE) );

    // Set up the measure module registers
    m_measure_object.update_port ( port );
    sts = m_measure_object.set_meas_type ( resbw, meas_mode );

#ifdef DEBUG
    if ( STS_OK == sts )
        {
        // SQA self-test
        RFMP_STATUS s;
        get_status ( &s );
        
        if ( s.meas_status.meas_path  != meas_path      )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.meas_mode  != meas_mode      ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.resbw      != resbw          ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.dut_gain   != dut_available_gain_db )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        }
#endif // DEBUG
    return sts; 
    }


LWORD  RFMP_TM_OBJECT::set_wbif_meas ( WORD port, WORD cal_port, WBIF_IF_SPEC spec, DOUBLE mix_freq, 
                                       RFMP_VOLTS_DBM units, FLOAT level, DOUBLE freq,
                                       RFMP_ATTEN_PATH_MODE mode, RFMP_MEASURE_MODE wbif_mode ) 
    { 
    LWORD sts = STS_OK; 
    INT   first, last;
    WORD  gen_set;
    RFMP_PORT_STATE port_state;
    DOUBLE lo_freq, if_freq;
    FLOAT port_dbmlevel;
    FLOAT                 meas_calfactor = 0.0;  // Does not matter.
    RFMP_RESBW_MODE            resbw = RFMP_RESBW_28;  // Does not matter.
    RFMP_MEASURE_PATHS     meas_path;
    RFMP_WBIF_OUTPUT_OPTS      opt;
    RF_GEN_SHORT_STS      conn_sts = GEN_MEASURING;
    RFMP_CONN_MEAS_OPTIONS meas_type = MEAS_SCALAR;
    WORD                  hd = get_current_head();

    if ( tm_inv_iu_elem_present ( hd, "rfmp_wbif",port,&sts ) )
        {
        opt = RFMP_WBIF_NEW_HW;
        }
    else  opt  = RFMP_WBIF_OUTPUT;
        
    if ( STS_OK != sts ) return sts;
        
    // Fault if the lo gen is not connected as measure
    gen_set = m_conn_object.get_port_gen_assignment ( port );
    if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
        return sts;
        }
    port_state = m_conn_object.get_port_state ( port );
    if ( PORT_IS_NOT_MEAS(port_state) ) 
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LO_IS_SOURCE);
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
        }

    // Search through the global tables to find the measure path
    get_first_and_last_meas_path_index ( conn_sts, &first, &last,
                                         mode, opt, meas_type );

    // If it is a quad port, adjust the level coming into the (buried) TM port.
    FLOAT quad_port_adjusted_lvl;
    quad_port_adjusted_lvl = port_dbmlevel + get_quad_port_msr_gain( hd, port, freq, sts );
    if ( (MEAS_REFLECTED == meas_type) || (MEAS_INCIDENT == meas_type) )
        {
        // If it is a vector measurement, take out the frequency response
        // and range with that level instead.
        get_atten_vector_measure_path ( hd, port, first, last,
                                        quad_port_adjusted_lvl, freq, &meas_path );
        }
    else   // Scalar path
        {
        // Search through the global tables to find the measure path.
        get_atten_measure_path ( hd, port, first, last,
                                 quad_port_adjusted_lvl, freq, &meas_path );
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
            sts = m_calfactors.get_measure_cal ( hd, cal_port, meas_path, freq,
                                                 if_freq, &meas_calfactor );
            }
        }

    // Now set the parameters on the measure object so it can check
    // to make sure the measure agrees with the setup
    m_measure_object.update_measure_path      ( meas_path );
    m_measure_object.update_measure_calfactor ( rfmp_dig_map(hd, port), meas_calfactor );

    // Set up the measure module registers
    if ( STS_OK == sts )
        {
        m_measure_object.update_port ( port );
        sts = m_measure_object.set_meas_type ( resbw, wbif_mode );
        }
    if ( STS_OK != sts ) 
        {
        fprintf ( global_ostream, "Error: Port %d error %s\n",
                  port,  rfmp_sts_msg(sts) );
        }
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        // SQA self-test
        RFMP_STATUS s;
        get_status ( &s );
        
        if ( s.meas_status.meas_path  != meas_path      )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.meas_mode  != wbif_mode      ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        else if ( s.meas_status.resbw      !=  resbw   ) 
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        }
#endif // DEBUG
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::set_clk_modulation( RFMP_CLK_GEN_TYPE clk_gen,
                                           RFMP_MODULATION_TYPES mod_typ )
    {
    LWORD   sts = STS_OK;
    sts = m_levels_freq_object.set_clk_modulation( clk_gen, mod_typ );
    return sts; 
    }
    
LWORD  RFMP_TM_OBJECT::set_clk_lvl_freq( RFMP_CLK_GEN_TYPE clk_gen, FLOAT level,
                                         DOUBLE freq, RFMP_VOLTS_DBM level_flag )
    {
    LWORD   sts = STS_OK;
    sts = m_levels_freq_object.set_clk_lvl_freq( clk_gen, level, freq, level_flag );
    return sts; 
    }
    
LWORD  RFMP_TM_OBJECT::set_clk_pa( RFMP_CLK_GEN_TYPE clk_gen,
                                   RFMP_PA_MODES pa_mode )
    {
    LWORD   sts = STS_OK;
    sts = m_levels_freq_object.set_clk_pa( clk_gen, pa_mode );
    return sts; 
    }
    
LWORD  RFMP_TM_OBJECT::get_wbif_path_gain ( WORD port, FLOAT *gain ) 
    { 
    LWORD   sts = STS_OK;
    RFMP_MEASURE_MODE mode;
    WORD hd = get_current_head();
    mode = m_measure_object.get_meas_mode();
    if (MM_WBIF != mode)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEAS_AND_MEAS_SETUP_DISAGREE);
        }
    if ( STS_OK == sts ) *gain = m_measure_object.get_current_calfactor( rfmp_dig_map(hd, port) );
    
    return sts; 
    }

/*-h- LWORD RFMP_TM_OBJECT::get_wbif_output_level ( RFMP_VOLTS_DBM units, FLOAT *max_output_level ) 
 * 
 *       units             - The units to return the max level in
 *       *max_output_level - The maximum output level of all wbifs
 *
 *  This returns the maximum output level of all wbif paths.  Since we
 *  want all the SMS's set the same and most conservatively, we return
 *  the maximum of all the output levels.
 */
LWORD  RFMP_TM_OBJECT::get_wbif_output_level ( WORD port, RFMP_VOLTS_DBM units,
                                               FLOAT *max_output_level )
    {
    LWORD   sts = STS_OK;
    FLOAT   gain;
    FLOAT   local_level = 0;

    sts = get_wbif_path_gain ( port, &gain );
    if ( STS_OK == sts )
        {
        sts = m_levels_freq_object.get_gen_port_level (local_osc_path(port),
                                                       &local_level );
        }
    
    if ( STS_OK == sts )
        {
        // all is dBm up to here.
        local_level += gain;
        if      (RFMP_VOLTS == units) local_level = dbmToVolts (local_level);
        else if (RFMP_WATTS == units) local_level = dbmToWatts (local_level);
        else if (RFMP_DBM   == units) ; // do nothing
        else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        }
    // Get the maximum or the first returned value
    *max_output_level = local_level;
    
    return sts;
    }


LWORD  RFMP_TM_OBJECT::meas_scalar ( RFMP_PORT_LIST *ports, RFMP_MEASURE_MODE mode, RFMP_LEVEL_CALCS calc,
                                    FLOAT level[RFMP_MAX_PORTS], LWORD num_meas, WORD event ) 
    { 
    LWORD sts = STS_OK; 
    FLOAT ans[RFMP_MAX_PORTS][2]       ;
    FLOAT local_ans[RFMP_MAX_PORTS][2] ;
    FLOAT loc_level[RFMP_MAX_PORTS];
    FLOAT magpow2[RFMP_MAX_PORTS];
    WORD hd;
    WORD e;
    DBX_BEGIN("RFMP_TM_OBJECT::meas_scalar");
    e = event;
    hd = get_current_head();

    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();
    
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    
    if ( NULL == level ) {sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        DBX_END();
        return sts;
        } 

    // Fault if the lo gen is not connected.
    WORD  gen_set;

    // Clear all variables for each port passed in
    WORD i,j,k,port,dig;
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        k = port-1;
        loc_level[k] = 0.0;
        magpow2  [k] = 0.0;
        level    [k] = 0.0;
        global_phase[k] = 0.0;
        for ( j = 0; j < 2; j++ )
            {
            ans      [k][j] = 0.0;
            local_ans[k][j] = 0.0;
            }
        }

    for ( j = 0; j  < ports->length; j++ )
        {
        port = ports->ports[j];
        set_port_to_measure ( port );
        gen_set = m_conn_object.get_port_gen_assignment ( port );
        
        if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            DBX_END();
            return sts;
            }
        }
        
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        sts = m_measure_object.meas_mode ( ports, mode, &m_time_domain[hd-1][0] );
        if ( STS_OK != sts ) break;

        for ( j = 0; j  < ports->length; j++ )
            {
            port = ports->ports[j];
            dig = rfmp_dig_map(hd,  ports->ports[j] );
            sts = m_calc_object.calc_scalar_level ( &m_time_domain[hd-1][0],
                                                    calc, ans[port-1], dig );
            if ( STS_OK != sts ) break;

            // Sum the vectors for average phase
            local_ans[port-1][0] += ans[port-1][0];
            local_ans[port-1][1] += ans[port-1][1];

            // Get the squared sum for the magnitude calculation
            magpow2[port-1] += (ans[port-1][0] * ans[port-1][0]) +
                               (ans[port-1][1] * ans[port-1][1]);
            }
        if ( STS_OK != sts ) break;
        }  // end for (n -> num_meas...)

    for ( j = 0; j  < ports->length; j++ )
        {
        port = ports->ports[j];
        // Get the vector average for phase and calculate phase in radians
        local_ans[port-1][0] = local_ans[port-1][0] / num_meas;
        local_ans[port-1][1] = local_ans[port-1][1] / num_meas;
        global_phase[port-1] = atan2(local_ans[port-1][1], local_ans[port-1][0]);

        // Convert to magnitude and change the level units to dbm or watts
        loc_level[port-1]    = sqrt( magpow2[port-1] / num_meas );
        m_calc_object.calc_scalar_units ( calc, loc_level[port-1], &level[port-1] );
        }
    DBX_END();
    return sts; 
    }

// Returns the level.  Presumes a frequency measurement was just made, which
// sets this up.  This was done because the action packet code forced a
// separate function packet for returning level.
LWORD RFMP_TM_OBJECT::get_scalar_level ( WORD port, FLOAT *level, RFMP_VOLTS_DBM units )
    {
    LWORD sts = STS_OK;
    if      ( RFMP_VOLTS == units ) *level = global_voltlevel[port-1];
    else if ( RFMP_DBM   == units ) *level = voltsToDbm   (global_voltlevel[port-1]);
    else if ( RFMP_WATTS == units ) *level = voltsToWatts (global_voltlevel[port-1]);
    else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
    return sts;
    }

// Returns the phase.  Presumes a level measurement was just made, which
// sets this up.  This was done because the action packet code forced a
// separate function packet for returning phase.
LWORD RFMP_TM_OBJECT::get_scalar_phase ( WORD port, FLOAT *phase, BOOL in_degrees )
    {
    FLOAT rad_to_deg = 180.0 / RFMP_PI;
    if ( in_degrees == TRUE )  *phase = global_phase[port-1] * rad_to_deg;
    else                       *phase = global_phase[port-1];
    return STS_OK;
    }
    
/*-h- LWORD RFMP_TM_OBJECT::get_last_time_domain_data (RFMP_VOLTS_DBM units, FLOAT *level, LWORD data_pts ) 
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
LWORD  RFMP_TM_OBJECT::get_last_time_domain_data (RFMP_VOLTS_DBM units,
                                                  FLOAT *level, 
                                                  LWORD data_pts, WORD dig )  
    { 
    LWORD sts = STS_OK; 
    LWORD i,j, k;
    FLOAT local_data_pt;

    if ( NULL == level )  {sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};

    WORD hd = get_current_head();
    LWORD cnt = 0;
    // For each local variable that is linked ...
    for ( j = 0; j < RFMP_LTX_LOCAL_VARS_PER_HD; j++ )
        {
        // For each measure sample in the local variable ... 
        for ( i = 0; i < m_time_domain[hd-1][j].meas_samp; i++ )
            {
            local_data_pt = m_time_domain[hd-1][j].meas_data[dig][i];
            // If they want dbm or watts, do the conversion.  Else, just copy the data out.
            if      ( RFMP_DBM   == units ) level[cnt] = voltsToDbm   ( local_data_pt );
            else if ( RFMP_WATTS == units ) level[cnt] = voltsToWatts ( local_data_pt );
            else                            level[cnt] = local_data_pt;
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
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
            }
        }

    // If we have asked for more data points than there are, set the rest to 0.0
    if ( cnt < data_pts )
        {
        for ( k = cnt; k < data_pts; k++ )
            {
            level[k] = 0.0;
            }
        }
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::get_last_time_domain_num_pts (LWORD *data_pts)
    { 
    LWORD sts = STS_OK; 
    LWORD j;
    WORD  hd = get_current_head();
    LWORD cnt = 0;
    // For each local variable that is linked ...
    for ( j = 0; j < RFMP_LTX_LOCAL_VARS_PER_HD; j++ )
        {
        cnt += m_time_domain[hd-1][j].meas_samp;
        if ( NULL                      == m_time_domain[hd-1][j].next ) break;
        if ( &m_time_domain[hd-1][j+1] != m_time_domain[hd-1][j].next )
            {
            printf ( "Time Domain Array is not in the proper order!\n" );
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
            }
        }

    *data_pts = cnt;
    return sts; 
    }

// This method depends upon save_array to be dimensioned to RFMP_RESULT_BUFFER_SIZE
LWORD  RFMP_TM_OBJECT::meas_spectrum ( RFMP_PORT_LIST *ports, RFMP_MEASURE_MODE mode, RFMP_LEVEL_CALCS calc, 
                                       FLOAT *save_array[RFMP_MAX_PORTS], LWORD *data_pts,
                                       LWORD num_meas, WORD event ) 
    { 
    LWORD sts = STS_OK;
    WORD  e;
    static FLOAT scratch_array [RFMP_RESULT_BUFFER_SIZE];
    WORD hd = get_current_head();
    WORD i,j,k,port,dig;

    e=event;
    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    
    if ( NULL == save_array ) {sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    if ( NULL == data_pts ) {sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        return sts;
        } 

    // Fault if the aux gen is not connected.
    WORD  gen_set;
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        gen_set = m_conn_object.get_port_gen_assignment ( port );
        if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
            {
            *data_pts = 0;
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            return sts;
            }
        }

    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
    for ( LWORD n = 0; n < num_meas; n++ ) 
        { 
        sts = m_measure_object.meas_mode ( ports, mode, &m_time_domain[hd-1][0] );
        
        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error: Measure Spectrum Loop %ld error %s\n",
                      n,  rfmp_sts_msg(sts) );
            break;
            }

        
        for ( i = 0; i < ports->length; i++ )
            {
            port = ports->ports[i];
            k = port-1;
            dig  = rfmp_dig_map(hd,  port );
            if ( STS_OK != sts ) break;
            sts = m_calc_object.calc_spectrum (&m_time_domain[hd-1][0], calc,
                                               scratch_array, data_pts, dig );

            if ( STS_OK == sts )
                {
                // Init the save_array buffer with FLOAT 0.0s.  We could not do this
                // earlier, because we didn't know how many data points there were.
                if ( 0 == n )
                    {
                    for ( j = 0; j < *data_pts; j++ ) save_array[k][j] = 0.0;
                    }

                // Save the data from the scratch array
                for ( j = 0; j < *data_pts; j++ ) 
                    {
                    save_array[k][j] += scratch_array[j] / num_meas; 
                    }
                }
            else
                {
                // We are screwed up at this point, do not send back data.
                *data_pts = 0;
                break;
                }
            }
        }         

    return sts; 
    }

/*-h- LWORD RFMP_TM_OBJECT::meas_noise ( RFMP_NOISE_CALCS calc, RFMP_VOLTS_DBM units, FLOAT dut_gain, FLOAT *answer, LWORD num_meas, WORD event ) 
 * 
 *       calc     - Noise figure or factor
 *       *answer  - The returned answer
 *       num_meas - How many times we loop for samples
 *       event    - ??
 * 
 */
LWORD  RFMP_TM_OBJECT::meas_noise ( RFMP_PORT_LIST *ports, RFMP_NOISE_CALCS calc,  
                                   FLOAT answer[RFMP_MAX_PORTS], LWORD num_meas, WORD event ) 
    {
    LWORD  sts = STS_OK; 
    FLOAT  dut_available_gain, dut_available_gain_db ;
    FLOAT  accum_power[RFMP_MAX_PORTS];
    FLOAT  meas_level;
    FLOAT  cal_noise_fig, cal_gain_bw;
    FLOAT  system_noise_factor[RFMP_MAX_PORTS];
    FLOAT  system_gain_bw[RFMP_MAX_PORTS];
    WORD hd = get_current_head();
    WORD i,k,port,dig;

    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);

    if ( NULL == answer ){sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        return sts;
        } 

    dut_available_gain_db    = m_measure_object.get_current_dut_gain();
    dut_available_gain  = dbToPwrGain(dut_available_gain_db);
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        k = port-1;
        dig  = rfmp_dig_map(hd,  port );
        set_port_to_measure ( port );

        // Get the noise parameters from the measure
        cal_noise_fig  = m_measure_object.get_current_noise_fig(dig);
        cal_gain_bw    = m_measure_object.get_current_gain_bw(dig);
    
        system_noise_factor[k] = dbToPwrGain(cal_noise_fig);
        system_gain_bw     [k] = dbToPwrGain(cal_gain_bw);
        }
    
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
    // Get a bunch of RMS values, and perform a vector average
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        sts = m_measure_object.meas_mode ( ports, MM_NOISE, &m_time_domain[hd-1][0] ); 

        if ( STS_OK != sts ) 
            {
            fprintf ( global_ostream, "Error:  %s\n", rfmp_sts_msg(sts) );
            break;
            }

        
        for ( i = 0; i < ports->length; i++ )
            {
            port = ports->ports[i];
            k = port-1;
            dig  = rfmp_dig_map(hd,  port );
            m_calc_object.get_total_rms ( &m_time_domain[hd-1][0], &meas_level, dig );

            // Arithmetic mean since these are scalars
            if (0 == n)     accum_power[k] = 0.0;
            accum_power[k] += voltsToWatts(meas_level);
            }
        }

    // Back out the measure calfactor since this is taken into account in
    // the gain-bandwidth calfactor. 
    FLOAT cal_dbgain, watt_loss;
    
    for ( i = 0; i < ports->length; i++ )
        {
        if ( STS_OK != sts ) break;
        port = ports->ports[i];
        k = port-1;
        dig  = rfmp_dig_map(hd,  port );
        cal_dbgain   = m_measure_object.get_current_calfactor(dig);
        watt_loss    = dbToPwrGain( -(cal_dbgain) );
        if ( 0 != watt_loss ) accum_power[k] /= watt_loss;
        
        // Perform the noise factor calculation
        FLOAT total_noise_power, cascaded_noise_factor, dut_noise_factor;
        FLOAT KT = 1.38e-23 * 290.0;  // K= Boltzman's constant [J/K], T= noise temperature [K]
    
        total_noise_power     =  accum_power[k] / num_meas;
        cascaded_noise_factor =  total_noise_power / (KT * system_gain_bw[k] * dut_available_gain);
        dut_noise_factor      =  cascaded_noise_factor - (system_noise_factor[k] - 1.) / dut_available_gain;

        // Convert to dB if specified noise figure
        if       ( RFMP_NOISE_FIGURE == calc ) answer[k] =  pwrGainToDb(dut_noise_factor);
        else if  ( RFMP_NOISE_FACTOR == calc ) answer[k] = dut_noise_factor;
        else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        }
    
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::meas_freq ( RFMP_PORT_LIST *ports, DOUBLE freq[RFMP_MAX_PORTS],
                                   LWORD num_meas, WORD event ) 
    {
    LWORD sts = STS_OK; 
    WORD hd = get_current_head();
    DOUBLE freq_ans;
    FLOAT  level_ans;
    DOUBLE lo_freq;
    DOUBLE port_freq;
    DOUBLE if_freq;
    BOOL   lo_is_offset_lower[RFMP_MAX_PORTS];
    WORD   i,k,port,dig;

    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    if_freq = global_resbw_tab.get_if_freq(resbw);
    m_levels_freq_object.get_gen_freq ( RFMP_LOCAL_OSC, &lo_freq );

    if ( NULL == freq ){sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        return sts;
        } 

    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        set_port_to_measure ( port );

        // Fault if the lo is not connected
        WORD  gen_set;
        gen_set = m_conn_object.get_port_gen_assignment ( port );
    
        if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            return sts;
            }

        // Check LO offset polarity
        m_levels_freq_object.get_port_offset_freq ( port, &port_freq );
        if ( port_freq > lo_freq ) lo_is_offset_lower[i] = TRUE;
        else                       lo_is_offset_lower[i] = FALSE;
        }

    // Initialize summation vars
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        k = port-1;
        freq[k]            = 0.0;
        global_voltlevel[k] = 0.0;
        }

    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        sts = m_measure_object.meas_mode ( ports, MM_FREQUENCY, &m_time_domain[hd-1][0] );
        if ( STS_OK != sts ) break;

        for ( i = 0; i < ports->length; i++ )
            {
            port = ports->ports[i];
            k = port-1;
            dig  = rfmp_dig_map(hd,  port );
        
            sts = m_calc_object.calc_freq_offset ( &m_time_domain[hd-1][0],
                                                   &freq_ans, &level_ans, dig );
            if ( STS_OK != sts ) break;

            if ( lo_is_offset_lower[i] ) freq_ans = lo_freq + freq_ans;
            else                         freq_ans = lo_freq - freq_ans;

            // Arithmetic mean since these are scalars
            global_voltlevel[k] += level_ans / num_meas;
            freq            [k] += freq_ans  / num_meas;
            }
        if ( STS_OK != sts ) break;
        }
    
    return sts; 
    }

/*-h- LWORD RFMP_TM_OBJECT::meas_oneport_vector ( RFMP_PORT_LIST *ports, WORD flags, RFMP_ONEPORT_VECT_MEAS meas_type, LWORD num_meas, FLOAT *result ) 
 * 
 *       port      - Which port this is for
 *       flags     - Flags for volts/dbm and calculation method
 *       meas_type - What type of vector measurement
 *       num_meas  - How many times do we do it (average)
 *       *result   - The result vector
 * Performs a oneport measurement.  This is more of an App than it is
 * a driver routine, which is why it occurs in the tm object.
 */
LWORD  RFMP_TM_OBJECT::meas_oneport_vector ( RFMP_PORT_LIST *ports, WORD flags,
                                            RFMP_ONEPORT_VECT_MEAS meas_type, 
                                            LWORD num_meas, FLOAT result[RFMP_MAX_PORTS][2] )
    {
    LWORD sts = STS_OK;
    WORD hd = get_current_head();
    RFMP_LEVEL_CALCS calc;
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();
    WORD   meas_path = m_measure_object.get_current_meas_path();
    WORD   cals_to_get = RFMP_MAX_ONEPORT_CORR_TERMS;
    RFMP_TONE_TYPE     tone_type;
    WORD              rfpath ;  
    WORD              srcpath;
    DOUBLE            if_freq, lo_freq;
    DOUBLE            freq;
    WORD              gen_set;
    RFMP_GEN_TYPE       srcgen;
    RF_GEN_SHORT_STS  conn_sts;
    WORD i, j, k, port, dig;

    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        return sts;
        } 

    // First set up the local variables
    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    m_time_domain[hd-1][0].resbw     = resbw;
    m_time_domain[hd-1][0].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    m_time_domain[hd-1][0].next      = &m_time_domain[hd-1][1];
    
    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][1]);  // Settle Period throw away
    if ( (RFMP_RESBW_28 == resbw) || (RFMP_RESBW_112 == resbw) )
        {
        m_time_domain[hd-1][1].resbw     = RFMP_RESBW_450;
        m_time_domain[hd-1][1].meas_samp = global_resbw_tab.get_meas_samples(RFMP_RESBW_450);
        }
    else
        {
        m_time_domain[hd-1][1].resbw     = resbw;
        m_time_domain[hd-1][1].meas_samp = global_resbw_tab.get_meas_samples(resbw);
        }
    m_time_domain[hd-1][1].next      = &m_time_domain[hd-1][2];

    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][2]);  // Init time_domain local var
    m_time_domain[hd-1][2].resbw     = resbw;
    m_time_domain[hd-1][2].meas_samp = global_resbw_tab.get_meas_samples(resbw);
    m_time_domain[hd-1][2].next      = NULL;

    // Get frequency related params
    if_freq   = global_resbw_tab.get_if_freq( resbw );
    sts       = m_levels_freq_object.get_gen_freq  ( RFMP_LOCAL_OSC, &lo_freq );
    if ( STS_OK != sts ) return sts;
    rfpath     = meas_gain_path[meas_path].get_path_id( TYPE_RFPATH ) ;
    
    // Derive which calcs to use
    if      ( RFMP_RETURN_LOSS         == meas_type ) calc = RFMP_RETURN_LOSS_CALC;
    else if ( RFMP_STANDING_WAVE_RATIO == meas_type ) calc = RFMP_VSWR;
    else if ( RFMP_REFL_COEFF          == meas_type )
        {
        if      ( flags & FL_POLAR )      calc = RFMP_REFLECTION_COEFF_POLAR;
        else if ( flags & FL_LOGPOLAR )   calc = RFMP_REFLECTION_COEFF_LOGPOLAR;
        else if ( flags & FL_CARTESIAN )  calc = RFMP_REFLECTION_COEFF;
        else
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
            return sts;
            }
        }
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        return sts;
        }
    
    for ( j = 0; j  < ports->length; j++ )
        {
        port = ports->ports[j];
        sts = m_levels_freq_object.get_port_offset_freq ( port, &freq );
        if ( STS_OK != sts ) return sts;
        
        set_port_to_measure ( port );

        // Fault if the aux gen is not connected.
        gen_set = m_conn_object.get_port_gen_assignment ( port );
        if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            return sts;
            }

        // Get the calfactors ahead of time
        src_short_type_to_gen_type ( gen_set, TYPE_RF_GEN, &srcgen, FALSE );
        if (  RFMP_GEN_TYPE(NO_ENTRY) == srcgen )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            return sts;
            }
    
        sts = m_levels_freq_object.get_gen_atten_path  ( RFMP_SRC_GEN_TYPE_TO_PATH(srcgen), &srcpath ) ;
        if ( STS_OK != sts ) return sts;
        sts = m_levels_freq_object.get_gen_conn_sts ( RFMP_SRC_GEN_TYPE_TO_PATH(srcgen), &conn_sts ) ;
        if ( STS_OK != sts ) return sts;
        gen_short_sts_to_tone_type ( conn_sts, &tone_type );
    
        // Get the array of oneport calfactors
        sts = get_all_oneport_cals ( hd, RFMP_ONEPORT_CAL, port, cals_to_get,
                                     rfpath, tone_type, srcpath, freq,
                                     (RFMP_CALFACTOR_SOURCE)NO_ENTRY, glbl_1p_cals[port-1]);
        }
    
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
    static FLOAT loc_result[RFMP_MAX_PORTS][2];
    static FLOAT ans[RFMP_MAX_PORTS][2]       ;
    static FLOAT ans_raw[RFMP_MAX_PORTS][2]   ;
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        k = port-1;
        for ( j = 0; j < 2; j++ )
            {
            ans       [k][j]    = 0.0;
            ans_raw   [k][j]    = 0.0;
            loc_result[k][j]    = 0.0;
            result    [k][j]    = 0.0;
            }
        }
    
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        // Check the settings and kick off the measurement
        if ( STS_OK == sts )
            {
            sts = m_measure_object.meas_mode ( ports, MM_VECTOR_ONEPORT,
                                               &m_time_domain[hd-1][0] );
            }

        // gotta change the path to reflected and get the rest of the data
        for ( j = 0; j  < ports->length; j++ )
            {
            port = ports->ports[j];
            if ( STS_OK == sts ) sts = m_conn_object.switch_inc_to_ref(port);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][1] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][2] );

        // gotta change the path back to incident to leave it where it started
        for ( j = 0; j  < ports->length; j++ )
            {
            port = ports->ports[j];
            if ( STS_OK == sts ) sts = m_conn_object.switch_ref_to_inc(port);
            }

        if ( STS_OK != sts ) 
            {
            printf ( "Error: %s\n", rfmp_sts_msg(sts) );
            break;
            }

#ifdef SIM
        // For the sim, we have to reduce the magnitude of the reflected
        // data before processing since it will always be much smaller than incident
        INT i;
        FLOAT reflection_ratio = 1/(2 + (FLOAT)rand_r(&m_seed)/1000);
        // Pick a small number of samples before the hardware changes to
        // reflected.  Scale the data for every digitizer.
        for ( j = 0; j < ports->length; j++ )
            {
            dig = rfmp_dig_map(hd,  ports->ports[j] );
            for (i = 4; i < m_time_domain[hd-1][1].meas_samp; i++ )
                {
                m_time_domain[hd-1][1].meas_data[dig][i] *= reflection_ratio;
                }
            for (i = 0; i < m_time_domain[hd-1][2].meas_samp; i++ )
                {
                m_time_domain[hd-1][2].meas_data[dig][i] *= reflection_ratio;
                }
            }
#endif // SIM
        // Now carry out the calculation for each port
        for ( j = 0; j < ports->length; j++ )
            {
            port = ports->ports[j];
            dig = rfmp_dig_map(hd,  port );
            if ( STS_OK == sts ) 
                {
                sts = m_calc_object.oneport_vector ( &m_time_domain[hd-1][0],
                                                     &m_time_domain[hd-1][2],
                                                     ans_raw[port-1], dig );
                }

            // Now apply the oneport calfactors 
            if ( STS_OK == sts )
                {
                sts = m_calc_object.apply_oneport_cals ( ans_raw[port-1],
                                                         glbl_1p_cals[port-1],
                                                         ans[port-1] );
                }

            // Add the answer to the running sum
            loc_result[port-1][0] += ans[port-1][0];
            loc_result[port-1][1] += ans[port-1][1];
            }   // end for j ...

        }  // end for n -> num_meas ...

    // Finish up the vector average calculation and call the calc
    for ( j = 0; j < ports->length; j++ )
        {
        port = ports->ports[j];
        if ( STS_OK == sts ) 
            {
            loc_result[port-1][0] = loc_result[port-1][0] / num_meas;
            loc_result[port-1][1] = loc_result[port-1][1] / num_meas;
            sts = m_calc_object.oneport_vector_calc ( loc_result[port-1],
                                                      calc,
                                                      result[port-1] );
            }
        }

    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::meas_twoport_vector ( RFMP_PORT_LIST *ports, RFMP_PORT_LIST *ports2, WORD flags, RFMP_LEVEL_CALCS calc_type, LWORD num_meas, FLOAT result[2][2][2] ) 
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
LWORD  RFMP_TM_OBJECT::meas_twoport_vector ( RFMP_PORT_LIST *plistA, RFMP_PORT_LIST *plistB, WORD flags,
                                            RFMP_LEVEL_CALCS calc, 
                                            LWORD num_meas, FLOAT result[RFMP_MAX_PORTS][2][2][2] )
    {
    LWORD sts = STS_OK;
    WORD hd = get_current_head();
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();
    RFMP_RESBW_MODE resbw_settle;
    WORD   meas_path = m_measure_object.get_current_meas_path();
    WORD   cals_to_get;
    RFMP_CALFACTOR_TAB twoport_state;
    WORD              gen_setA;
    RFMP_LEVEL_CALCS calc_dummy;
    BOOL   is_thru;
    WORD i,j,k,l,m,port;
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
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        return sts;
        } 
    
    // Set the settle differently if the resbw is 28 or 112
    if ( (RFMP_RESBW_28 == resbw) || (RFMP_RESBW_112 == resbw) )
        {
        resbw_settle = RFMP_RESBW_450;
        }
    else resbw_settle = resbw;

    // Check LO and port list lengths
    if ( plistA->length != plistB->length )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MISMATCHED_NUMBER_OF_PORTS );
        return sts;
        }
    WORD portA, portB, idx, dig;
    for (idx = 0; idx < plistA->length; idx++)
        {
        portA = plistA->ports[idx];
        portB = plistB->ports[idx];
        
        // Fault if the lo is not connected.
        set_port_to_measure ( portA );
        gen_setA = m_conn_object.get_port_gen_assignment ( portA );
        if ( ! (GEN_BIT(local_osc_path(portA)) & gen_setA) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            return sts;
            }
        }

    
    // Set up the local variables
    for ( i = 0; i < 16; i++ )
        {
        RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][i]);  // Init time_domain local var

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
    static FLOAT ans[RFMP_MAX_PORTS][2][2][2];
    static FLOAT ans_raw[RFMP_MAX_PORTS][2][2][2];
    static FLOAT loc_result[RFMP_MAX_PORTS][2][2][2];
    for ( m = 0; m < plistA->length; m++ )
        {
        port = plistA->ports[m];
        l = port-1;
        for ( i = 0; i < 2; i++ )
            {
            for ( j = 0; j < 2; j++ )
                {
                for ( k = 0; k < 2; k++ )
                    {
                    ans       [l][i][j][k] = 0.0;
                    ans_raw   [l][i][j][k] = 0.0;
                    loc_result[l][i][j][k] = 0.0;
                    result    [l][i][j][k] = 0.0;
                    }
                }
            }
        }
    
    // Save Ports A and B module states
    m_th_manager.store_th_hd_state( hd );
    RFMP_DEBUG_REGISTER_(printf("\nREGISTERS IN ORIGINAL STATE:\n") );
    RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());

    WORD meas_comp = meas_gain_path[meas_path].get_component(PORT_MOD_GAIN_STAGE);
    if      ( PORT_REFL_ATT_AMP_POS_8DB   == meas_comp )  is_thru = FALSE;
    else if ( PORT_REFL_ATT_THRU_NEG_10DB == meas_comp )  is_thru = TRUE;
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        return sts;
        }

    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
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
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.set_port_chan_to_src(portA);
            if ( STS_OK == sts ) sts = m_th_manager.set_port_chan_to_src(portB);
            if ( STS_OK == sts ) sts = m_th_manager.set_vector_path(portA,is_thru);
            if ( STS_OK == sts ) sts = m_th_manager.set_vector_path(portB,is_thru);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
            if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port ( portB, portA, FALSE );
            if ( STS_OK == sts ) sts = m_th_manager.switch_rf_src_port ( portA, portB );
            }
        // Check the settings and kick off the measurement
        if ( STS_OK == sts )
            {
            sts = m_measure_object.meas_mode ( plistA, MM_VECTOR_TWOPORT,
                                               &m_time_domain[hd-1][0] );
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][1] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 1:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][0].meas_samp; i++ )
                {
                m_time_domain[hd-1][0].meas_data[dig][i] *= SRC_DUT_REF_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][1].meas_samp; i++ )
                {
                m_time_domain[hd-1][1].meas_data[dig][i] *= SRC_DUT_REF_RATIO;
                }
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 2
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO         incident
        //      B            RF         off
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][2] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][3] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 2:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][2].meas_samp; i++ )
                {
                m_time_domain[hd-1][2].meas_data[dig][i] *= SRC_DUT_INC_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][3].meas_samp; i++ )
                {
                m_time_domain[hd-1][3].meas_data[dig][i] *= SRC_DUT_INC_RATIO;
                }
            }
#endif // SIM
        

        ////////////////////////////////////////////////////////////
        // State: 3
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            -          off
        //      B            LO,RF      reflected
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portB);
            if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portA, portB, FALSE );
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][4] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][5] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 3:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][4].meas_samp; i++ )
                {
                m_time_domain[hd-1][4].meas_data[dig][i] *= SRC_REF_DUT_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][5].meas_samp; i++ )
                {
                m_time_domain[hd-1][5].meas_data[dig][i] *= SRC_REF_DUT_RATIO;
                }
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 4
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            -          off
        //      B            LO,RF      incident
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portB);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][6] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][7] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 4:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][6].meas_samp; i++ )
                {
                m_time_domain[hd-1][6].meas_data[dig][i] *= SRC_INC_DUT_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][7].meas_samp; i++ )
                {
                m_time_domain[hd-1][7].meas_data[dig][i] *= SRC_INC_DUT_RATIO;
                }
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 5
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO,RF      incident
        //      B            -          off
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portB, portA, FALSE );
            if ( STS_OK == sts ) sts = m_th_manager.switch_rf_src_port ( portB, portA );
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][8] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][9] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 5:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][8].meas_samp; i++ )
                {
                m_time_domain[hd-1][8].meas_data[dig][i] *= SRC_INC_DUT_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][9].meas_samp; i++ )
                {
                m_time_domain[hd-1][9].meas_data[dig][i] *= SRC_INC_DUT_RATIO;
                }
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 6
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO,RF      reflected
        //      B            -          off
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portB);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][10] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][11] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 6:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][10].meas_samp; i++ )
                {
                m_time_domain[hd-1][10].meas_data[dig][i] *= SRC_REF_DUT_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][11].meas_samp; i++ )
                {
                m_time_domain[hd-1][11].meas_data[dig][i] *= SRC_REF_DUT_RATIO;
                }
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 7
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            RF         off
        //      B            LO         incident
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portA, portB, FALSE );
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_incident(portB);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][12] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][13] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 7:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][12].meas_samp; i++ )
                {
                m_time_domain[hd-1][12].meas_data[dig][i] *= SRC_DUT_INC_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][13].meas_samp; i++ )
                {
                m_time_domain[hd-1][13].meas_data[dig][i] *= SRC_DUT_INC_RATIO;
                }
            }
#endif // SIM

        ////////////////////////////////////////////////////////////
        // State: 8
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            RF         off
        //      B            LO         reflected
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_off(portA);
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portB);
            }
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][14] );
        if ( STS_OK == sts ) sts = m_measure_object.retrieve_data_from_fifo ( &m_time_domain[hd-1][15] );

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER STATE 8:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());
#ifdef SIM  // Rescale data
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            for (i = 0; i < m_time_domain[hd-1][14].meas_samp; i++ )
                {
                m_time_domain[hd-1][14].meas_data[dig][i] *= SRC_DUT_REF_RATIO;
                }
            for (i = 0; i < m_time_domain[hd-1][15].meas_samp; i++ )
                {
                m_time_domain[hd-1][15].meas_data[dig][i] *= SRC_DUT_REF_RATIO;
                }
            }
#endif // SIM


        ////////////////////////////////////////////////////////////
        // State: (restore) 
        //     Port          Gen        Coupler
        //     ====          ===        =======
        //      A            LO         reflected
        //      B            RF         coupler_is_incident-dependent setting
        ////////////////////////////////////////////////////////////
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            portB = plistB->ports[idx];
            if ( STS_OK == sts ) sts = m_th_manager.switch_meas_port( portA, portB, FALSE );
            if ( STS_OK == sts ) sts = m_th_manager.switch_rf_src_port ( portA, portB );
            if ( STS_OK == sts ) sts = m_th_manager.vector_path_to_reflected(portA);
            }

        // Then blast it back to its original config
        m_th_manager.restore_th_hd_state( hd );
        
        if ( STS_OK != sts ) 
            {
            printf ( "Error: %s\n", rfmp_sts_msg(sts) );
            break;
            }

        // NOTE:  Printf delays screw up the measurement, but the registers will read true!
        RFMP_DEBUG_REGISTER_(printf("\nREGISTERS AFTER RESTORE TO ORIGINAL STATE:\n") );
        RFMP_DEBUG_REGISTER_(m_th_manager.print_th_mod_regs());

        // Calculate the raw s-parameters
        for (idx = 0; idx < plistA->length; idx++)
            {
            portA = plistA->ports[idx];
            dig = rfmp_dig_map(hd,  portA );
            if ( STS_OK == sts ) 
                {
                sts = m_calc_object.twoport_vector (
                        &m_time_domain[hd-1][1] , &m_time_domain[hd-1][3],
                        &m_time_domain[hd-1][5] , &m_time_domain[hd-1][7],
                        &m_time_domain[hd-1][9] , &m_time_domain[hd-1][11],
                        &m_time_domain[hd-1][13], &m_time_domain[hd-1][15],
                        ans_raw[portA-1], dig );
                }

            // Now apply the twoport calfactors
            if ( STS_OK != sts )  return sts;
            twoport_state = m_calfactors.get_twoport_state ( hd );
            if      ( RFMP_TWOPORT_08_CAL == twoport_state )  cals_to_get = 8;
            else if ( RFMP_TWOPORT_12_CAL == twoport_state )  cals_to_get = 12;
            else if ( RFMP_TWOPORT_16_CAL == twoport_state )  cals_to_get = 16;
            else
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
                return sts;
                }            
            sts = m_calc_object.apply_twoport_cals ( ans_raw[portA-1], cals_to_get,
                                                     glbl_st[portA-1].tm_2p_adj_cals,
                                                     ans[portA-1] );
        
            // Sum up each answer
            for ( i = 0; i < 2; i++ )
                {
                for ( j = 0; j < 2; j++ )
                    {
                    for ( k = 0; k < 2; k++ ) loc_result[portA-1][i][j][k] += ans[portA-1][i][j][k];
                    }
                }
            }  // end for idx ...
        }  // end for n -> num meas
    
    // Get the average of each answer
    for (idx = 0; idx < plistA->length; idx++)
        {
        portA = plistA->ports[idx];
        for ( i = 0; i < 2; i++ )
            {
            for ( j = 0; j < 2; j++ )
                {
                for ( k = 0; k < 2; k++ )
                    {
                    result[portA-1][i][j][k] = loc_result[portA-1][i][j][k] / (float)num_meas ;
                    }
                }
            }

        // Convert the answer according to the appropriate calc and format for the result
        if ( STS_OK == sts ) sts = m_calc_object.twoport_vector_calc (calc,flags,result[portA-1]);
        }

    return sts;
    }


/*-h- LWORD RFMP_TM_OBJECT::meas_phase_noise ( DOUBLE offset_freq, RFMP_FILTER_WINDOW window, LWORD num_meas, FLOAT *ph_noise, FLOAT *carrier_dbm ) 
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
LWORD RFMP_TM_OBJECT::meas_phase_noise ( RFMP_PORT_LIST *ports,
                                         DOUBLE offset_freq, RFMP_FILTER_WINDOW window,
                                         LWORD num_meas,
                                         FLOAT ph_noise[RFMP_MAX_PORTS],
                                         FLOAT carrier_dbm[RFMP_MAX_PORTS] )
    {
    LWORD sts = STS_OK;
    FLOAT ans[2];
    FLOAT ans_int1[2];
    FLOAT lvl_carrier;
    FLOAT magpow2_carrier[RFMP_MAX_PORTS];
    FLOAT magpow2_offset[RFMP_MAX_PORTS];
    FLOAT magpow_per_hz = 0;
    WORD  hd;
    FLOAT min_pwr = 1.0e-20;
    
    // These are needed to set the internal resbws
    RFMP_RESBW_MODE resbw;
    DOUBLE bandwidth;
    DOUBLE if_freq = 0, ph_noise_freq;
    POST_PGA_FILTER filter;
    LWORD divider;
    LWORD samples;
    
    DBX_BEGIN("RFMP_TM_OBJECT::meas_phase_noise");
    
    // Clear all variables for each port passed in
    WORD i,k,port,dig;
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        k = port-1;
        ph_noise     [k] = 0.0;
        carrier_dbm  [k] = 0.0;
        magpow2_carrier[k] = 0.0;
        magpow2_offset [k] = 0.0;
        }

    resbw = m_measure_object.get_resbw();
    hd = get_current_head();
    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][0]);  // Init time_domain local var
    RFMP_LOCAL_VAR_CLEAR(&m_time_domain[hd-1][1]);  // Init time_domain local var
    if_freq = global_resbw_tab.get_if_freq (resbw);
    if ( fabs(offset_freq) >= if_freq )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_IF_FREQ );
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
    if ( sts == STS_OK ) sts = global_resbw_tab.set_resbw_mode ( RFMP_RESBW_INTERNAL_1,
                                      ph_noise_freq, filter, divider, samples );
    if ( sts != STS_OK )
        {
        DBX_END();
        return sts;
        }
    
    // Setup and take the measurement
    if ( 0 == num_meas )   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MATH_OVERFLOW);
        DBX_END();
        return sts;
        } 

    // Fault if the lo gen is not connected.
    WORD  gen_set;
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        set_port_to_measure ( port );
        gen_set = m_conn_object.get_port_gen_assignment ( port );
    
        if ( ! (GEN_BIT(local_osc_path(port)) & gen_set) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
            DBX_END();
            return sts;
            }
        }
        
    // Wait to settle if the user has not.
    BOOL junk;  // We do not care if it is settled
    wait_to_settle ( RFMP_GEN_SECONDS_TO_SETTLE, &junk );
    
    for ( LWORD n = 0; n < num_meas; n++ )
        {
        m_time_domain[hd-1][0].resbw     = resbw;

        // Take the measurement into m_time_domain[0].  Apply window to it
        // and save result in m_time_domain[1]
        if ( STS_OK == sts ) sts = m_measure_object.meas_mode (
                                ports, MM_PHASE_NOISE, &m_time_domain[hd-1][0] );

        m_time_domain[hd-1][1] = m_time_domain[hd-1][0];  //Copy
        m_time_domain[hd-1][1].resbw = RFMP_RESBW_INTERNAL_1;
        
        for ( i = 0; i < ports->length; i++ )
            {
            port = ports->ports[i];
            k = port-1;
            dig  = rfmp_dig_map(hd,  port );
            if ( STS_OK != sts ) break;
            sts = m_calc_object.apply_window_to_data (window, &m_time_domain[hd-1][1], dig);

            // Calculate the fvm of each resbw.  Do not use windowed data on the carrier
            if ( STS_OK == sts ) break;
            sts = m_calc_object.calc_scalar_level (&m_time_domain[hd-1][0], RFMP_LEVEL,
                                                   ans, dig );

            if ( STS_OK == sts ) break;
            sts = m_calc_object.calc_scalar_level (&m_time_domain[hd-1][1], RFMP_LEVEL,
                                                   ans_int1, dig);

            if ( STS_OK == sts ) break;
            
            // Get the squared sum for the magnitude calculation
            magpow2_carrier[k] += (ans[0]      * ans[0]     ) + (ans[1]      * ans[1]     );
            magpow2_offset[k]  += (ans_int1[0] * ans_int1[0]) + (ans_int1[1] * ans_int1[1]);
            }
        
        if ( STS_OK != sts )
            {
            DBX_END();
            return sts;
            }
        }  // end num meas
    
    for ( i = 0; i < ports->length; i++ )
        {
        port = ports->ports[i];
        k = port-1;
        DEBUG_(printf ( "V^2 power(port,carrier,offset) = ( %d, %e, %e )\n", port, magpow2_carrier[k], magpow2_offset[k]) ); 

        magpow_per_hz      = magpow2_offset[k] / bandwidth;
        if ( (magpow2_carrier[k] < min_pwr) || (magpow_per_hz < min_pwr) )
            {
            DEBUG_( printf ( "Error, Line %d File %s\n", __LINE__, __FILE__ ) );
            ph_noise[k]   = min_pwr;
            }
        else ph_noise[k] = pwrGainToDb( magpow_per_hz / magpow2_carrier[k] );
        DEBUG_(printf ( "Other(magpow_per_hz,ph_noise) = ( %e, %e )\n",magpow_per_hz,ph_noise[k]) ); 

        // Convert carrier to magnitude and change the level units to dbm
        lvl_carrier = sqrt( magpow2_carrier[k] / num_meas );
        m_calc_object.calc_scalar_units ( RFMP_DBMLEVEL, lvl_carrier, &carrier_dbm[k] );
        }
    
    DBX_END();
    return sts;
    }

/*-h- VOID RFMP_TM_OBJECT::set_port_to_measure( WORD port ) 
 * 
 *       port - The port to measure on
 *
 *  This function sets the TH manager to this port so the measure mux
 *  is properly set.
 */
VOID RFMP_TM_OBJECT::set_port_to_measure( WORD port )
    {
    WORD hd = get_current_head();
    FLOAT settle_time = 0.001; // 1 msec wait to settle
    if ( port != m_measure_object.get_current_meas_port(rfmp_dig_map(hd, port)) )
        {
        m_th_manager.conn_port_meas_mux( port );
        m_levels_freq_object.reset_time_to_settle( settle_time );
        m_measure_object.set_current_meas_port(port);
        }
    }

////////////////////////////////////////////////////////////////////////////////
//                        LTX-ONLY syntax
////////////////////////////////////////////////////////////////////////////////
/*-h- LWORD RFMP_TM_OBJECT::put_cal_comment ( LWORD *comment ) 
 * 
 *       *comment - The comment array to put
 *
 *  Puts a comment array into flash
 */
LWORD RFMP_TM_OBJECT::put_cal_comment ( LWORD *comment )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.put_cal_comment");
    sts = m_calfactors.add_flash_comment (comment);
#ifdef DEBUG
    if ( STS_OK == sts )
        {
        LWORD ck_arr[RFMP_CAL_HDR_COMMENT_BUF_SZ];
        sts = m_calfactors.read_flash_comment (ck_arr);
        for ( LWORD i = 0; i < RFMP_CAL_HDR_COMMENT_BUF_SZ; i++)
            {
            if ( ck_arr[i] != comment[i] )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                break;
                }
            }
        }
#endif //DEBUG
    DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::get_cal_comment ( LWORD *comment ) 
 * 
 *       *comment - The comment array to get
 *
 *  Gets a comment array
 */
LWORD RFMP_TM_OBJECT::get_cal_comment ( LWORD *comment )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.get_cal_comment");
    sts = m_calfactors.read_flash_comment (comment);
    DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::prepare_calfactors( VOID ) 
 *
 *  prepares the caltables for use 
 */
LWORD  RFMP_TM_OBJECT::prepare_calfactors( VOID )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.prepare_calfactors");
    DBX_END();
    return sts;
    }

/*-h-  LWORD RFMP_TM_OBJECT::clear_calfactors( RFMP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The calfactor table to clear
 */
LWORD  RFMP_TM_OBJECT::clear_calfactors( RFMP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TM_OBJECT.clear_calfactors");
    WORD hd;
    hd = get_current_head();
    sts = m_calfactors.clear ( hd, caltab );
    DBX_END();
    return sts;
    }

/*-h-  LWORD RFMP_TM_OBJECT::load_calfactors( RFMP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The calfactor table to load
 */
LWORD  RFMP_TM_OBJECT::load_calfactors( RFMP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.load_calfactors");
    hd = get_current_head();
    sts = m_calfactors.load( hd, caltab );
    DBX_END();
    return sts;
    }

/*-h-  LWORD RFMP_TM_OBJECT::write_calfactors( RFMP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The calfactor table to clear
 */
LWORD  RFMP_TM_OBJECT::write_calfactors( RFMP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.write_calfactors");
    hd = get_current_head();
    sts = m_calfactors.write( hd, caltab );
    DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::enable_calfactors( RFMP_CALFACTOR_SOURCE src, RFMP_CALFACTOR_TAB caltab ) 
 * 
 *       src    - Nominal, Null, or Flash
 *       caltab - The calfactor table to enable
 */
LWORD  RFMP_TM_OBJECT::enable_calfactors( RFMP_CALFACTOR_SOURCE src, RFMP_CALFACTOR_TAB caltab )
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
        RFMP_STATUS s;
        get_status ( &s );
        sts = sqa_enable_calfactors ( src, caltab, &s );
        }
#endif //DEBUG
    DBX_END();
    return sts;
    }

LWORD RFMP_TM_OBJECT::sqa_enable_calfactors ( RFMP_CALFACTOR_SOURCE src,
                                             RFMP_CALFACTOR_TAB caltab, RFMP_STATUS *s )
    {
    LWORD sts = STS_OK;
    if ( RFMP_ALL_CALFACTORS == caltab )
        {
        for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            sts = sqa_enable_calfactors ( src, (RFMP_CALFACTOR_TAB)i, s );
            if ( STS_OK != sts ) break;
            }
        }
    else if ( ! RFMP_IS_REAL_CALTAB(caltab) ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
    else
        {
        // If src == RFMP_NOMINAL, only check caltabs support nominals.
        if ( (RFMP_NOMINAL != src            ) ||
             (global_cal_infotab.get_use_nominals(caltab)) )
            {
            if ( s->cal_status.cal_type[caltab] != src ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            }
        }
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::add_calfactor ( RFMP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, FLOAT calfactor) ; 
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
LWORD RFMP_TM_OBJECT::add_calfactor ( RFMP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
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
        sts = m_calfactors.get_cal ( tab, hd, &lp, freq, &fetch_cal, RFMP_FLASH );
        if ( (STS_OK == sts) && (global_cal_infotab.get_use_flash(tab)) )
            {
            if ( ! RFMP_IS_WITHIN_MARGIN ( fetch_cal, calfactor, ACCEPTABLE_DB_ERROR ) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
                printf ( "Status Page calfactor %f differs from set calfactor %f\n",
                         fetch_cal, calfactor );
                }
            }
        }
#endif //DEBUG
    DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::get_calpath ( WORD port, RFMP_CAL_PATH_TYPE calpath_type, WORD *calpath ) 
 * 
 *       port         - Which port
 *       calpath_type - The type of calpath
 *       *calpath     - The calfactor path to return
 * 
 *   This returns a calfactor path number that is currently set on the hardware.
 */
LWORD RFMP_TM_OBJECT::get_calpath ( WORD port, RFMP_CAL_PATH_TYPE calpath_type, WORD *calpath )
    {
    LWORD sts = STS_OK;
    RFMP_CONNECT_TYPE  conn_type = RFMP_MEASURE;   //default
    SHORT_GEN_TYPE    gen_type  = TYPE_AUX_GEN;  //default
    
    DBX_BEGIN("TM_OBJECT.get_calpath");
    // First, figure out the conn_type and gen_type from the calpath type
    switch ( calpath_type )
        {
        case RFMP_SRC_RF_CALPATH:
            conn_type = RFMP_SOURCE;
            gen_type  = TYPE_RF_GEN;
            break;
        case RFMP_SRC_AUX_CALPATH:
            conn_type = RFMP_SOURCE;
            break;
        case RFMP_MEAS_RF_CALPATH:    // use defaults
        case RFMP_MEAS_IF_CALPATH:
        case RFMP_MEAS_FULL_CALPATH:
            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
            return sts;
        }
    sts = m_levels_freq_object.get_calpath ( port, conn_type, gen_type, &m_conn_object, calpath );
    if ( STS_OK != sts ) return sts;
    
    // If we are asked for the MEAS_RF, or MEAS_IF, get it from the full path
    if ( RFMP_MEAS_RF_CALPATH == calpath_type )
        {
        *calpath = meas_gain_path[*calpath].get_path_id(TYPE_RFPATH);
        }
    else if ( RFMP_MEAS_IF_CALPATH == calpath_type )
        {
        *calpath = meas_gain_path[*calpath].get_path_id(TYPE_IFPATH);
        }
        
    DBX_END();
    return sts;    
    }

/*-h- LWORD RFMP_TM_OBJECT::get_calfactor ( WORD port, WORD path, DOUBLE freq, FLOAT *calfactor ) 
 *
 *       port      - The port this calfactor is on
 *       path      - The path through the testhead modules
 *       freq      - The frequency the calfactor applies to
 *       calfactor - The calfactor to apply in dB
 * 
 *  This gets a calfactor from the cal tables
 */
LWORD RFMP_TM_OBJECT::get_calfactor ( RFMP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                     RFMP_CALFACTOR_SOURCE calsrc, FLOAT *calfactor )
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
    /*if ( RFMP_LOCAL_OSC == m_conn_object.get_aux_gen_type ( port ) )
        {
        if ( (tab==RFMP_SRC_TWOTONE) )
            {
            if ( (path >= FIRST_AUX_COMB_PATH) && (path <= LAST_AUX_COMB_PATH) )
                {
                *calfactor += get_lo_sourcing_cal_delta( freq );
                }
            }
        else if ( (tab==RFMP_SRC_ONETONE) )
            {
            if ( (path >= FIRST_AUX_ONETONE_PATH) && (path <= LAST_AUX_ONETONE_PATH) )
                {
                *calfactor += get_lo_sourcing_cal_delta( freq );
                }
            }
        } LO Can not be source in RFMP (dlr)*/
    
DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::add_oneport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       port                           - The source/measure port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - The calfactor to add
 *
 *  Adds a oneport complex calfactor
 */
LWORD RFMP_TM_OBJECT::add_oneport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                              RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFMP_TM_OBJECT::add_oneport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.add_oneport_calfactor ( hd, caltab, port, measpath,
                                               tone_type, srcpath, err_term,
                                               freq, calfactor );
    DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::add_twoport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       measport                       - The measure port
 *       srcport                        - The source port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - The calfactor to add
 *
 *  Adds a twoport complex calfactor
 */
LWORD RFMP_TM_OBJECT::add_twoport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD measport,
                                             WORD srcport, WORD measpath,
                              RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFMP_TM_OBJECT::add_twoport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.add_twoport_calfactor ( hd, caltab, measport, srcport, measpath,
                                               tone_type, srcpath, err_term,
                                               freq, calfactor );
    DBX_END();
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::get_oneport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       port                           - The source/measure port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - The calfactor to return
 *
 *  Returns a oneport complex calfactor
 */
LWORD RFMP_TM_OBJECT::get_oneport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                              RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, RFMP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFMP_TM_OBJECT::get_oneport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.get_oneport_calfactor ( hd, caltab, port, measpath,
                                               tone_type, srcpath, err_term,
                                               freq, calfactor,calsrc );
    DBX_END();
    return sts;
    }

LWORD RFMP_TM_OBJECT::get_all_oneport_cals ( WORD hd, RFMP_CALFACTOR_TAB caltab,
                                            WORD port, WORD cals_to_get, WORD rfpath,
                                            RFMP_TONE_TYPE tone_type, WORD srcpath, 
                                            DOUBLE freq, RFMP_CALFACTOR_SOURCE calsrc,
                                            FLOAT cals[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD i;
    FLOAT user_cal[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM];
    for ( i = 0; i < cals_to_get; i++ )
        {
        sts = m_calfactors.get_oneport_calfactor ( hd, caltab, port,
                                                   rfpath, tone_type, srcpath, i+1,
                                                   freq, cals[i], calsrc );
        if ( STS_OK != sts )  return sts;
        }
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFMP_USER_ONEPORT,
                                                                   port, port, rfpath, 
                                                                   tone_type, srcpath, freq,
                                                                   user_cal, calsrc );
    if ( STS_OK == sts ) sts = m_calfactors.adjust_oneport_cals ( cals_to_get,
                                                                  user_cal, cals );
    return sts;
    }
    


/*-h- LWORD RFMP_TM_OBJECT::get_twoport_calfactor ( RFMP_CALFACTOR_TAB caltab,
 *             WORD measport, WORD srcport, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] ) 
 * 
 *       caltab                         - The caltable to use
 *       measport                       - The measure port
 *       srcport                        - The source port
 *       measpath                       - The measure path
 *       tone_type                      - The source tone path
 *       srcpath                        - The source path
 *       err_term                       - The error term
 *       freq                           - The frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - The calfactor to return
 *
 *  Returns a twoport complex calfactor
 */
LWORD RFMP_TM_OBJECT::get_twoport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD measport,
                                             WORD srcport, WORD measpath,
                              RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, RFMP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    DBX_BEGIN("RFMP_TM_OBJECT::get_twoport_calfactor");
    hd = get_current_head();
    sts = m_calfactors.get_twoport_calfactor ( hd, caltab, measport, srcport,
                                   measpath, tone_type, srcpath, err_term,
                                   freq, calfactor,calsrc );
    DBX_END();
    return sts;
    }



LWORD RFMP_TM_OBJECT::set_glbl_twoport_cals ( WORD hd, WORD portA, WORD portB )
    {
    LWORD sts = STS_OK;
    WORD i;
    WORD cals_to_get;
    RFMP_CALFACTOR_TAB caltab;
    WORD rfpath;
    RFMP_TONE_TYPE tone_type;
    WORD srcpath;
    DOUBLE if_freq, lo_freq;
    DOUBLE freq;
    WORD              gen_setB;
    RFMP_GEN_TYPE       genB;
    RF_GEN_SHORT_STS  conn_sts;
    RFMP_CALFACTOR_SOURCE calsrc = (RFMP_CALFACTOR_SOURCE)NO_ENTRY;
    WORD   meas_path = m_measure_object.get_current_meas_path();
    RFMP_RESBW_MODE resbw = m_measure_object.get_resbw();

    // Gather crucial info to determine the global calfactors
    gen_setB = m_conn_object.get_port_gen_assignment ( portB );
    src_short_type_to_gen_type ( gen_setB, TYPE_RF_GEN, &genB, NO );
    if (  RFMP_GEN_TYPE(NO_ENTRY) == genB )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED );
        return sts;
        }
    rfpath    = meas_gain_path[meas_path].get_path_id( TYPE_RFPATH ) ;
    sts = m_levels_freq_object.get_gen_atten_path  ( RFMP_SRC_GEN_TYPE_TO_PATH(genB), &srcpath ) ;
    if ( STS_OK != sts ) return sts;

    sts = m_levels_freq_object.get_gen_conn_sts ( RFMP_SRC_GEN_TYPE_TO_PATH(genB), &conn_sts ) ;
    if ( STS_OK != sts ) return sts;

    gen_short_sts_to_tone_type ( conn_sts, &tone_type );
    if_freq   = global_resbw_tab.get_if_freq( resbw );
    sts       = m_levels_freq_object.get_gen_freq  ( RFMP_LOCAL_OSC, &lo_freq );
    if ( STS_OK != sts ) return sts;

    m_levels_freq_object.get_port_offset_freq ( portA, &freq );
    
    caltab = m_calfactors.get_twoport_state ( hd );
    if      ( RFMP_TWOPORT_08_CAL == caltab )  cals_to_get = 8;
    else if ( RFMP_TWOPORT_12_CAL == caltab )  cals_to_get = 12;
    else if ( RFMP_TWOPORT_16_CAL == caltab )  cals_to_get = 16;
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        return sts;
        }
    
    for ( i = 0; i < cals_to_get; i++ )
        {
        sts = m_calfactors.get_twoport_calfactor ( hd, caltab, portA, portB,
                                                   rfpath, tone_type, srcpath, i+1,
                                                   freq,
                                                   glbl_st[portA-1].tm_2p_pre_cals[i],
                                                   calsrc );
        if ( STS_OK != sts )  return sts;
        }
    
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFMP_USER_TWOPORT_TO_DUT,
                                                                    portA, portB,
                                                                    rfpath, tone_type, srcpath, 
                                                                    freq, glbl_st[portA-1].tm_user_to_dut, calsrc );
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFMP_USER_TWOPORT_FR_DUT,
                                                                    portA, portB,
                                                                    rfpath, tone_type, srcpath, 
                                                                    freq, glbl_st[portA-1].tm_user_fr_dut, calsrc );
    if ( STS_OK == sts ) sts = m_calfactors.get_user_vector_cals ( hd, RFMP_USER_TWOPORT_THRU  ,
                                                                    portA, portB,
                                                                    rfpath, tone_type, srcpath, 
                                                                    freq, glbl_st[portA-1].tm_user_thru  , calsrc );
    // Finally, set the source port for later use
    glbl_st[portA-1].tm_2p_src_port = portB;

#ifdef DEBUG
    WORD dbgi;
    if (debug_flag & RFMP_DBG_CALS)
        {
        printf("\n");
        for (dbgi = 0; dbgi < cals_to_get; dbgi++ )
            {
            printf ( "Raw twoport calfactor[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st[portA-1].tm_2p_pre_cals[dbgi][0], glbl_st[portA-1].tm_2p_pre_cals[dbgi][1] );
            }
        printf("\n");
        for (dbgi = 0; dbgi < NUM_RFMP_E_TERMS_04; dbgi++ )
            {
            printf ( "user_to_dut[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st[portA-1].tm_user_to_dut[dbgi][0], glbl_st[portA-1].tm_user_to_dut[dbgi][1] );
            }
        printf("\n");
        for (dbgi = 0; dbgi < NUM_RFMP_E_TERMS_04; dbgi++ )
            {
            printf ( "user_fr_dut[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st[portA-1].tm_user_fr_dut[dbgi][0], glbl_st[portA-1].tm_user_fr_dut[dbgi][1] );
            }
        printf("\n");
        for (dbgi = 0; dbgi < NUM_RFMP_E_TERMS_04; dbgi++ )
            {
            printf ( "user_thru[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st[portA-1].tm_user_thru[dbgi][0], glbl_st[portA-1].tm_user_thru[dbgi][1] );
            }
        }
#endif //DEBUG

    if ( STS_OK == sts ) sts = m_calfactors.adjust_twoport_cals ( cals_to_get,
                                                                  glbl_st[portA-1].tm_2p_pre_cals,
                                                                  glbl_st[portA-1].tm_user_to_dut,
                                                                  glbl_st[portA-1].tm_user_fr_dut,
                                                                  glbl_st[portA-1].tm_user_thru  ,
                                                                  glbl_st[portA-1].tm_2p_adj_cals );
#ifdef DEBUG
    if (debug_flag & RFMP_DBG_CALS)
        {
        printf("\n");
        for (dbgi = 0; dbgi < cals_to_get; dbgi++ )
            {
            printf ( "Converted twoport calfactor[%2d] = [ %10.5f, %10.5f ]\n",
                     dbgi, glbl_st[portA-1].tm_2p_adj_cals[dbgi][0], glbl_st[portA-1].tm_2p_adj_cals[dbgi][1] );
            }
        }
#endif //DEBUG
    
    return sts;
    }



LWORD RFMP_TM_OBJECT::set_user_resbw ( DOUBLE if_freq, POST_PGA_FILTER filter, 
                                      LWORD divider, LWORD samples )
    {
    LWORD sts = STS_OK;
    sts = global_resbw_tab.set_resbw_mode (RFMP_RESBW_USER, if_freq, filter,
                                           divider,samples);
    return sts;    
    }


LWORD RFMP_TM_OBJECT::measure_overflow ( WORD port, BOOL *overflow )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.measure_overflow");
    hd =  get_current_head();
    *overflow = m_measure_object.get_overflow_flag( hd );
    DBX_END();
    return sts;
    }

LWORD RFMP_TM_OBJECT::load_data_win ( FLOAT *buf, RFMP_FILTER_WINDOW win)
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.load_data_win");
    hd =  get_current_head();
    sts = m_calc_object.load_window_data ( hd, buf, win );
    DBX_END();
    return sts;
    }

LWORD RFMP_TM_OBJECT::ltx_only_twoport_cal_type_set (RFMP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    WORD hd;
    DBX_BEGIN("TM_OBJECT.ltx_only_twoport_cal_type_set");
    hd =  get_current_head();
    sts = m_calfactors.set_twoport_state ( hd, caltab );
    DBX_END();
    return sts;
    }

LWORD  RFMP_TM_OBJECT::ltx_only_twoport_cal_type_match ( RFMP_CALFACTOR_TAB caltab,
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

LWORD  RFMP_TM_OBJECT::ltx_only_set_fifo(WORD port, RFMP_LTX_FIFO flag,
                                         LWORD samples, LWORD divider)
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

LWORD  RFMP_TM_OBJECT::ltx_only_reg_write ( RFMP_SET_REGISTER_TYPE type,
                                            LWORD id, LWORD data, LWORD mask ) 
    { 
    LWORD sts            = STS_OK; 

    switch(type)
        {
        case RFMP_RF_MOD0_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(0, id, data,mask);
          break;
        case RFMP_RF_MOD1_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(1, id, data,mask);
          break;
        case RFMP_RF_MOD2_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(2, id, data,mask);
          break;
        case RFMP_RF_MOD3_REGS:
          sts=m_th_manager.ltx_only_reg_write_mod(3, id, data,mask);
          break;
        case RFMP_MUX_REGS:
          sts=m_th_manager.ltx_only_reg_write_mux(id, data, mask);
          break;
        case RFMP_FIFO_REGS:
          sts=m_measure_object.ltx_only_reg_write_fifo(id,data,mask);
          break;
        case RFMP_MEAS_IN_REGS:
          sts=m_measure_object.ltx_only_reg_write_meas_in(id,data,mask);
          break;
        case RFMP_PM_CLK_REGS:
          sts=m_pm_object.ltx_only_reg_write(id, data, mask);
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          printf ( "Bad type of : %d\n", type );
          break;
        }

    return sts; 
    }

LWORD  RFMP_TM_OBJECT::ltx_only_reg_read (RFMP_SET_REGISTER_TYPE type, 
                                          LWORD id, LWORD *val )
    {
    LWORD sts = STS_OK; 

    switch(type)
        {
        case RFMP_RF_MOD0_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(0, id, val);
          break;
        case RFMP_RF_MOD1_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(1, id, val);
          break;
        case RFMP_RF_MOD2_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(2, id, val);
          break;
        case RFMP_RF_MOD3_REGS:
            sts=m_th_manager.ltx_only_reg_read_mod(3, id, val);
          break;
        case RFMP_MUX_REGS:
          sts=m_th_manager.ltx_only_reg_read_mux(id, val);
          break;
        case RFMP_MEAS_IN_REGS:
          sts=m_measure_object.ltx_only_reg_read_meas_in(id,val);
          break;
        case RFMP_FIFO_REGS:
          sts=m_measure_object.ltx_only_reg_read_fifo(id,val);
          break;
        case RFMP_PM_CLK_REGS:
          sts=m_pm_object.ltx_only_reg_read(id, val);
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }

    return sts;
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_init ( RFMP_GPIB_CHAN chan ) 
    { 
    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_init ());
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_init ());
    else
        return (STS_OK); //RJN RFMP_GPIB_ILLEGAL_CHANNEL;
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_listen ( RFMP_GPIB_CHAN chan, WORD addr,
                                              WORD max_bytes, TEXT *out_string )
    {
    LWORD sts;
    WORD eoi = 1;
    
    if ( NULL == out_string ){sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT); return sts;};
    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_listen ( addr, out_string, max_bytes, eoi ));
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_listen ( addr, out_string, max_bytes, eoi ));
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_dev_clr ( RFMP_GPIB_CHAN chan, WORD adr )

    {
    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_dev_clr ( adr ));
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_dev_clr ( adr ));
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_glbl_dev_clr ( RFMP_GPIB_CHAN chan ) 
    { 

    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_glbl_dev_clr ());
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_glbl_dev_clr ());
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_trigger ( RFMP_GPIB_CHAN chan, WORD adr )    
    { 

    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_trigger ( adr ));
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_trigger ( adr ));
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_untalk_unlisten ( RFMP_GPIB_CHAN chan )  
    { 

    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_untalk_unlisten ( ));
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_untalk_unlisten ());
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_remote_enable ( RFMP_GPIB_CHAN chan, 
                                                    BOOL enable ) 
    { 
    
    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_remote_enable ( enable ));
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_remote_enable ( enable ));
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_timeout ( RFMP_GPIB_CHAN chan, FLOAT timeout )  
    { 
    if(chan == RFMP_GPIB_CHAN_0)
        return(m_gpib_ch0.ltx_only_timeout ( timeout ));
    else if(chan == RFMP_GPIB_CHAN_1)
        return(m_gpib_ch1.ltx_only_timeout ( timeout ));
    else
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_gpib_talk ( RFMP_GPIB_CHAN chan, WORD addr,
                                           TEXT *str, BOOL end )  
    { 
    LWORD cc;

    cc =(LWORD)strlen(str); 
    if((chan < RFMP_GPIB_CHAN_0) || (chan > RFMP_GPIB_CHAN_1))
        return (RFMP_GPIB_ILLEGAL_CHANNEL);
    else
        {
        if(chan == RFMP_GPIB_CHAN_0)
            return(m_gpib_ch0.talk(addr, str, end));
        else
            return(m_gpib_ch1.talk(addr, str,  end));
        }
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_src_path ( WORD port, WORD gen_type, WORD path )
    {
    LWORD sts = STS_OK;
    sts = m_levels_freq_object.ltx_only_set_src_path ( &m_conn_object, port,
                                                       gen_type, path );
    return sts;
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_measure_path ( WORD port, WORD path )
    {
    LWORD sts = STS_OK;
    sts =  m_levels_freq_object.ltx_only_set_measure_path (
               &m_measure_object, &m_conn_object, port, path );
    return sts;
    }


LWORD  RFMP_TM_OBJECT::ltx_only_gen_set ( RFMP_GEN_TYPE gen, RFMP_VOLTS_DBM units, 
                         FLOAT level, DOUBLE freq )  
    { 
    LWORD sts = STS_OK; 
    sts = m_levels_freq_object.ltx_only_gen_set ( gen, units, level, freq );
#ifdef DEBUG
    if ( STS_OK == sts ) 
        {
        // SQA self-test
        RFMP_STATUS s;
        FLOAT dbmlevel;
        any_level_units_to_dbm ( units, level, &dbmlevel);
        get_status ( &s );
        if ( s.gen_status[gen].freq != freq )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            printf ( "Status Page freq %f differs from set freq %f\n",
                     s.gen_status[gen].freq , freq );
            }
        else if ( s.gen_status[gen].out_level != dbmlevel )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SQA_SELF_TEST_FAILURE);
            printf ( "Status Page level %f differs from set level %f\n",
                     s.gen_status[gen].out_level , dbmlevel );
            }
        }
#endif //DEBUG
    
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::ltx_only_path_set (WORD port, RFMP_GEN_TYPE gen,
                                          WORD in_path,WORD gain_path)
    { 
    LWORD sts = STS_OK;
    WORD a, b, c;
    RFMP_GEN_TYPE d;
    a = port;
    b = in_path;
    c = gain_path;
    d = gen;
    //        m_th_manager.ltx_only_path_set ( port, gen, in_path, gain_path);
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_component_src_path ( WORD port,
                                         RFMP_SRC_GAIN_COMPONENT pre,
                                         RFMP_SRC_GAIN_COMPONENT post)
    
    {
    LWORD sts = STS_OK;

    if ((sts = m_th_manager.gate_port_off ( port )) != STS_OK)  // gate port off
        return(sts);
    if((sts=m_th_manager.set_src_gain(port,pre,post)) != STS_OK)    return (sts);
    return(m_th_manager.gate_port_on ( port ));  // gate port on
    }
LWORD  RFMP_TM_OBJECT::ltx_only_set_component_measure_path_if ( WORD port,
                                     RFMP_MEAS_GAIN_COMPONENT port_path,
                                     RFMP_MEAS_GAIN_COMPONENT meas_path,
                                     RFMP_MEAS_GAIN_COMPONENT A2_gain,
                                     RFMP_MEAS_GAIN_COMPONENT A3_gain,
                                     RFMP_MEAS_GAIN_COMPONENT pga_gain
                                     )
    {
    LWORD sts=STS_OK;
    PGA_INPUT_GAIN inp_gain=PGA_INP_GAIN_X1;//Shut up compiler
    RFMP_PORT_STATE port_state;
    
    port_state=m_conn_object.get_port_state(port);
    switch(port_path)
        {
        case PORT_DIRECT_ATT_NEG_26DB:
        case PORT_DIRECT_THRU_NEG_6DB:
        case PORT_DIRECT_AMP_POS_26DB:
            if(PORT_IS_NOT_SCALAR(port_state))
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEAS_PATH_MISMATCH);
                return sts;
                } 
            break;
        case PORT_INC_ATT_AMP_POS_8DB:
        case PORT_INC_ATT_THRU_NEG_10DB:
          if(PORT_IS_NOT_INCIDENT(port_state))
              {
              sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEAS_PATH_MISMATCH);
              return sts;
              }
          break;
        case PORT_REFL_ATT_AMP_POS_8DB:
        case PORT_REFL_ATT_THRU_NEG_10DB:
          if(PORT_IS_NOT_REFLECTED(port_state))
              {
              sts_fail ( &sts, __FILE__, __LINE__,RFMP_MEAS_PATH_MISMATCH);
              return  sts;
              }
          break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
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
          sts=RFMP_SW_FAULT;
          break;
        }

    if(sts==STS_OK)
        m_measure_object.set_meas_input_gain(inp_gain);
    return (sts);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_component_measure_path_wbif ( WORD port,
                                     RFMP_MEAS_GAIN_COMPONENT port_path,
                                     RFMP_MEAS_GAIN_COMPONENT meas_path,
                                     RFMP_MEAS_GAIN_COMPONENT A9_gain
                                     )
    {
    return(m_th_manager.set_meas_gain_wbif(port, NO, port_path, meas_path,
                                         A9_gain));
    }
                                      
LWORD  RFMP_TM_OBJECT::ltx_only_set_resbw ( RFMP_RESBW_MODE resbw ) 
    {return ( m_measure_object.ltx_only_set_resbw ( resbw ) );}

LWORD  RFMP_TM_OBJECT::ltx_only_get_measure_raw_data ( WORD port, LWORD *samp, LWORD *data )
    {return(m_measure_object.ltx_only_measure_raw(port, samp, data));}


LWORD  RFMP_TM_OBJECT::ltx_only_connect_meas_to_test_port ( WORD port )  
    { 
    LWORD sts = STS_OK; 
    sts = m_measure_object.ltx_only_connect_meas_to_test_port();
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_wbif_path( WORD port, WORD type )
    { 
    LWORD sts = STS_OK; 
    sts = m_th_manager.ltx_only_set_wbif_path ( port, type );
    return sts; 
    }

LWORD  RFMP_TM_OBJECT::ltx_only_connect_if ( WORD port, RFMP_IF_OUTPUT_OPTS opt )  
    { 
    LWORD sts = STS_OK; 
    sts = m_measure_object.ltx_only_connect_if ( opt );
    return sts; 
    }

LWORD RFMP_TM_OBJECT::ltx_only_read_last_oneport ( RFMP_VOLTS_DBM units,
          FLOAT meas_val[RFMP_MAX_ONEPORT_MEASUREMENTS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK; 
    sts = m_calc_object.read_last_oneport (units, meas_val);
    return sts; 
    }

LWORD RFMP_TM_OBJECT::ltx_only_read_last_twoport ( RFMP_VOLTS_DBM units,
          FLOAT meas_val[RFMP_MAX_TWOPORT_MEASUREMENTS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK; 
    sts = m_calc_object.read_last_twoport (units, meas_val);
    return sts; 
    }


LWORD RFMP_TM_OBJECT::ltx_only_read_quad_measure ( RFMP_SITE_NUMBER site, LWORD points,
          FLOAT read_val[RFMP_RESULT_BUFFER_SIZE][RFMP_MAX_DIGITIZER] )
    {
    LWORD sts = STS_OK; 
    sts = m_measure_object.retrieve_ltx_only_fifo (site,points,read_val);  
    return sts; 
    }

/*-h- LWORD RFMP_TM_OBJECT::add_modulation_mode ( RFMP_MODULATION_TYPES mod_typ, RFMP_CHAN_FLAG chan_sts ) 
 * 
 *       mod_typ  - What type of modulation to set
 *       chan_sts - Whether channels were provided or not
 *
 *  Adds the modulation mode on the ports specified.
 */
LWORD  RFMP_TM_OBJECT::add_modulation_mode ( RFMP_MODULATION_TYPES mod_typ,
                                            RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                            RFMP_CHAN_FLAG        chan_sts)
    {
    LWORD sts = STS_OK;
    WORD gen_set;
    WORD gen;
    RFMP_MODULATION_INPUTS mod_inputs[NUM_RFMP_GEN];
    RFMP_MODULATION_INPUTS gen_mod;
    RFMP_MODULATION_TYPES  mod_typ_gen;
    RFMP_MODULATION_TYPES  mod_typ_gen_1;

    if ( MOD_OFF == mod_typ )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_OFF_MOD_IS_NOT_ADDABLE );
        return sts;
        }
    
    // Get the sourcing generators
    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type, chan_sts, &gen_set );

    // Initialize the mod_inputs
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ ) mod_inputs[gen] = NO_MOD_INPUT;
    
    // Now evaluate the generators and get the modulation inputs for each gen
    if ( STS_OK == sts ) sts = mod_inputs_from_mod_types ( mod_inputs, gen_set,
                                                           mod_typ );
    if ( STS_OK != sts ) return sts;
    
    // Now check to see if any gens are already set there.  If so, fault.
    for (gen = 0; gen < NUM_RFMP_GEN; gen++ )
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
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_MOD_ALREADY_SET_ON_A_GEN );
            return sts;
            }
        else if ( IS_AM_MODULATION(mod_typ) && IS_AM_MODULATION(mod_typ_gen_1) )
            {
            // If an AM modulation mode is already set on this gen
            if ( (GEN_BIT(gen) & gen_set) )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_AM_MOD_ALREADY_SET_ON_A_GEN );
                return sts;
                }
            }
        }
    
    // Clear the modulation for this modulation type
    sts = m_th_manager.reset_modulation_input( mod_typ );
    
    // Now set the modulation for each gen
    for (gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_user_mod_mode((RFMP_GEN_TYPE)gen, mod_typ);
            if ( ( STS_OK == sts ) && ( mod_typ != AM_INTERNAL ) )
                {
                sts = ltx_only_set_mod_input((RFMP_GEN_TYPE)gen, mod_inputs[gen]);
                }
            }
        }

    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::set_modulation_mode ( RFMP_MODULATION_TYPES mod_typ, RFMP_CHAN_FLAG chan_sts) 
 * 
 *       mod_typ  - modulation to set
 *       chan_sts - Whether channels were provided or not
 *
 *  Sets the modulation mode on the ports specified.
 */
LWORD  RFMP_TM_OBJECT::set_modulation_mode ( RFMP_MODULATION_TYPES mod_typ,
                                            RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                            RFMP_CHAN_FLAG        chan_sts)
    {
    LWORD sts = STS_OK;
    WORD gen_set;
    WORD gen;

    // If it is a global clear, clear out all the modulation connections.
    // We need to do this because the per-gen statement will not clear IQ
    if ( (chan_sts == RFMP_ALL_CHANS) && (mod_typ == MOD_OFF) )
        {
        sts=m_th_manager.set_modulation_input ((RFMP_GEN_PATH_TYPE)NO_ENTRY,NO_MOD_INPUT);
        if ( STS_OK != sts ) return sts;
        }
    
    // Get the sourcing generators
    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type,
                                                 chan_sts, &gen_set );

    // Now clear each gen
    for (gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_user_mod_mode((RFMP_GEN_TYPE)gen, MOD_OFF);
            if ( STS_OK == sts ) sts = ltx_only_set_mod_input((RFMP_GEN_TYPE)gen, NO_MOD_INPUT); 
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


LWORD RFMP_TM_OBJECT::set_am_internal_params ( RFMP_TONE_TYPE tone_type,
                                              SHORT_GEN_TYPE gen_type,
                                              DOUBLE am_int_freq,
                                              RFMP_RATIO_UNITS rat_unit, FLOAT ratio )
    {
    LWORD sts = STS_OK;
    WORD  gen_set ;
    WORD  gen;

    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type, RFMP_CHANS_SENT, &gen_set );

    for (gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_am_internal_params (
                                               gen, am_int_freq, rat_unit, ratio );
            }
        }   
    return sts;
    }

LWORD RFMP_TM_OBJECT::set_am_external_params ( RFMP_TONE_TYPE tone_type,
                                              SHORT_GEN_TYPE gen_type,
                                              RFMP_AM_EXT_MODULATION_TYPE am_ext_typ,
                                              RFMP_RATIO_UNITS rat_unit, FLOAT ratio )
    {
    LWORD sts = STS_OK;
    WORD  gen_set ;
    WORD  gen;

    if ( STS_OK == sts ) sts = get_src_gen_set ( tone_type, gen_type, RFMP_CHANS_SENT, &gen_set );

    for (gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        if ( (GEN_BIT(gen) & gen_set) )
            {
            if ( STS_OK == sts ) sts = m_levels_freq_object.set_am_external_params (
                                                        gen, am_ext_typ, rat_unit, ratio );
            }
        }
    return sts;
    }

/*-h- LWORD RFMP_TM_OBJECT::get_src_gen_set ( RFMP_CHAN_FLAG chan_sts, WORD *gen_set_out ); 
 * 
 *       chan_sts     - Whether the ports are specified or not
 *       *gen_set_out - The bit mask of generators 
 *
 *  This function captures the set of generators that are sourcing whether the
 *  ports are provided or not.
 */
LWORD  RFMP_TM_OBJECT::get_src_gen_set ( RFMP_TONE_TYPE tone_type,
                                        SHORT_GEN_TYPE gen_type,
                                        RFMP_CHAN_FLAG  chan_sts,
                                        WORD *gen_set_out )
    {
    LWORD sts = STS_OK;
    WORD gen, port, i;
    RFMP_PORT_STATE port_state;
    WORD gen_set;
    RF_GEN_SHORT_STS conn_sts_local;
    WORD port_list_len;
    WORD port_list_loc [RFMP_MAX_PORTS];
    WORD *port_list_ptr;
    SHORT_GEN_TYPE sh_gen;
    BOOL port_is_src;

    // initialize gen set out
    *gen_set_out = 0;
    
    // Set up either a local port list of all ports, or use the global list
    if ( RFMP_CHANS_SENT == chan_sts )
        {
        port_list_len = global_ch_info1.port_list.length;
        port_list_ptr = &global_ch_info1.port_list.ports[0];
        }
    else // all gens
        {
        port_list_len = RFMP_MAX_PORTS;
        for ( i = 0; i < RFMP_MAX_PORTS; i++ ) port_list_loc[i] = i+1;
        port_list_ptr = &port_list_loc[0];
        }

    // Loop over all connected source ports, and build the set of generators
    for ( i = 0; i < port_list_len; i++ )
        {
        port = port_list_ptr[i];
        port_state = m_conn_object.get_port_state ( port );
        gen_set = m_conn_object.get_port_gen_assignment(port);
        port_is_src = FALSE;
        for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
            {
            conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen, port_state );
            if (GEN_BIT(gen) & gen_set)
                {
                gen_type_to_short_type ( (RFMP_GEN_TYPE)gen, port, &sh_gen ); 
                if (GEN_SOURCING == conn_sts_local) 
                    {
                    port_is_src = TRUE;
                    if ( tone_type == RFMP_TWOTONE )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_IS_NOT_TWOTONE );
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
                    if ( tone_type == RFMP_ONETONE )
                        {
                        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_IS_NOT_ONETONE );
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
        gen = RFMP_LOCAL_OSC;
        if ( (GEN_BIT(gen) & gen_set) && (RFMP_CHANS_SENT == chan_sts ) && (FALSE == port_is_src) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_IS_NOT_SOURCE);
            return sts;
            }
        
        }
    return sts;
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_mod_type(RFMP_GEN_TYPE gen_type,RFMP_MODULATION_TYPES mod_type,FLOAT
                                            depth, DOUBLE af_freq)
    {
    LWORD sts = STS_OK;
 
    sts = m_levels_freq_object.ltx_only_set_modulation_mode(gen_type,mod_type,depth,af_freq);
  
    return (sts);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_mod_input(RFMP_GEN_TYPE gen_type, RFMP_MODULATION_INPUTS mod_input)
    {
    LWORD sts = STS_OK;

    sts = m_levels_freq_object.ltx_only_set_modulation_input(gen_type, mod_input, &m_th_manager);
    if  (sts != STS_OK) return sts;
    
    return (sts);
    }

LWORD  RFMP_TM_OBJECT::ltx_only_set_mod_power_input(RFMP_GEN_TYPE gen_type, RFMP_MODULATION_POWER_INPUTS power_input)
    {
    LWORD sts = STS_OK;
  
    sts=m_th_manager.set_mod_power_input(RFMP_SRC_GEN_TYPE_TO_PATH(gen_type), power_input);
    if (power_input == POWER_OFF)    
        sts = m_levels_freq_object.ltx_only_set_modulation_power (power_input,gen_type, OFF_STATE);
    else
        {
        sts = m_levels_freq_object.ltx_only_set_modulation_power (power_input,gen_type, ON_STATE);
        sts=m_th_manager.set_mod_power_input(RFMP_SRC_GEN_TYPE_TO_PATH(gen_type), power_input);  
        }
  
    return (sts);
    }


LWORD  RFMP_TM_OBJECT::ltx_get_last_twoport_cals ( WORD portA, WORD portB,
                           FLOAT twoport_cal[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    LWORD i,j;
    WORD  portdummy;
    portdummy = portB;

    for (i=0; i<RFMP_MAX_TWOPORT_CORR_TERMS; i++)
        {
        for (j=0; j<NUM_RFMP_COMPLEX_NUM; j++ )
            {
            twoport_cal[i][j] = glbl_st[portA-1].tm_2p_adj_cals[i][j];
            RFMP_DEBUG_CALS_(printf("twoport_cal[%ld][%ld] = %f\n",i,j,twoport_cal[i][j]));
            }
        }
    
    return (sts);
    }

LWORD  RFMP_TM_OBJECT::ltx_get_last_oneport_cals ( WORD port,
                            FLOAT oneport_cal[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;

    LWORD i,j;

    for (i=0; i<RFMP_MAX_ONEPORT_CORR_TERMS; i++)
        {
        for (j=0; j<NUM_RFMP_COMPLEX_NUM; j++ )
            {
            oneport_cal[i][j] = glbl_1p_cals[port-1][i][j];
            }
        }
    
    return (sts);
    }









