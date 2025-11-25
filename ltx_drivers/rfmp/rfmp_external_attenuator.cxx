/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * external_attenuator.cxx - 
  *******************************************************************************
 *
 *  Revision:
 *
 *  00-08-04    dlr     Created from rfp_external_attenuator.cxx
 *  00-08-15    dlr     Added 5'th RF gen
 */
#include "rfmp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "rfmp_external_attenuator.hxx"
#include "rfmp_th_manager.hxx"
#include "rfmp_calfactors.hxx"

FLOAT  MAX_GEN_LEVEL_HEADROOM = 1.0; // db for spec variance

////////////////////////////////////////////////////////////////////////////
//          SECTION: GENERIC FUNCTIONS
////////////////////////////////////////////////////////////////////////////
/*-h- PRIVATE BOOL port_1db_comp_ok ( DOUBLE freq, WORD path, FLOAT *port_dbmlevel ) 
 * 
 *  freq               - The frequency to evaluate at
 *  path               - The source path to evaluate
 *  *port_dbmlevel - The input and output port output level
 *
 *  This function evaluates the proposed port output level and modifies
 *  it to a lower level if it is beyond the 1dB compression point of
 *  the last stage of components.  Returns TRUE if the port output level
 *  is unmodified (ok), and FALSE if it is adjusted downward.
 */
PRIVATE BOOL port_1db_comp_ok  ( DOUBLE freq, WORD path,
                                 RFMP_GAIN_PATH  *gain_path,
                                 FLOAT *port_dbmlevel )
    {
    // Quadratic curve fit on the loss from the triple fork to the
    // port output from frequency 0 - 3000MHz
    static FLOAT   coeffx2 = -1.0e-18;
    static FLOAT   coeffx1 = -1.0e-9;
    static FLOAT   coeffx0 = -5.98;
    FLOAT          headroom = 6.0;  // 6 db headroom;
    FLOAT          plossf;
    FLOAT          pre_fork_level;
    WORD           triple_fork;
    BOOL           level_is_ok = TRUE;

    // Get the loss = -1.0 * gain
    plossf = -1.0 * ( (coeffx2 * freq * freq) + (coeffx1 * freq) + coeffx0);
    
    // Make sure we are below the 1 db compression point by the headroom
    // amount at the source triple fork.  
    triple_fork = gain_path[path].get_component(SRC_POST_COMB_STAGE);
    pre_fork_level = *port_dbmlevel + plossf;
    if ( (pre_fork_level + headroom) > src_comp[triple_fork].get_dbm_1db_comp() )
        {
        level_is_ok = FALSE;
        *port_dbmlevel = src_comp[triple_fork].get_dbm_1db_comp() -
            (plossf + headroom);
        }
    return level_is_ok;
    }


////////////////////////////////////////////////////////////////////////////
//          SECTION: ATTEN_PATH_STATE
////////////////////////////////////////////////////////////////////////////
VOID ATTEN_PATH_STATE::clear ( VOID )
    {
    m_atten_path_locked = FALSE;
    m_port_dbm = -99.0;
    m_conn_sts = GEN_NOT_CONN;
    m_port = 1;             
    m_atten_path = 0;       
    m_is_gated_on = FALSE;
    }
    
VOID  ATTEN_PATH_STATE::store ( WORD port, WORD path, WORD conn_sts, FLOAT port_dbm,
              DOUBLE freq, BOOL atten_path_locked )
    {
    m_port_freq = freq;
    m_atten_path_locked = atten_path_locked;
    m_port_dbm = port_dbm;
    m_conn_sts = (RF_GEN_SHORT_STS)conn_sts;
    m_port = port;                     
    m_atten_path = path;
    }

VOID ATTEN_PATH_STATE::state_copy ( ATTEN_PATH_STATE &st )
    {
    m_port_freq         = st.m_port_freq      ;
    m_atten_path_locked = st.m_atten_path_locked     ;
    m_port_dbm           = st.m_port_dbm        ;
    m_port              = st.m_port           ;
    m_atten_path        = st.m_atten_path     ;
    m_conn_sts          = st.m_conn_sts       ;
    m_is_gated_on       = st.m_is_gated_on    ;
    }

BOOL  ATTEN_PATH_STATE::state_match ( ATTEN_PATH_STATE &st )
    {
    BOOL status = FALSE;
     
    if ( 
         ( m_port_freq         == st.m_port_freq     ) &&
         ( m_port_dbm           == st.m_port_dbm     ) &&
         ( m_atten_path_locked == st.m_atten_path_locked  ) &&
         ( m_port              == st.m_port        ) &&
         ( m_atten_path        == st.m_atten_path  ) &&
         ( m_is_gated_on       == st.m_is_gated_on ) &&
         ( m_conn_sts          == st.m_conn_sts    ) )
        {
        status = TRUE;
        }
    return status;
    }

VOID ATTEN_PATH_STATE::dump ( VOID )
    {
    printf ( "Port is : %d\n", m_port );
    printf ( "Attenuator path is %s on path: %x\n",
             (m_atten_path_locked?"locked":"unlocked"),
             m_atten_path );
    printf ( "Generator status is: %d\n", m_conn_sts );
    }


////////////////////////////////////////////////////////////////////////////
//          SECTION: EXTERNAL_ATTENUATOR
////////////////////////////////////////////////////////////////////////////
VOID EXTERNAL_ATTENUATOR::wipe ( WORD hd )
    {
    if ( m_state_data[hd-1]  != NULL ) delete[] m_state_data[hd-1];
    m_state_data[hd-1]    = NULL;
    }

VOID EXTERNAL_ATTENUATOR::init ( TEXT *name, LWORD ss, RFMP_GEN_PATH_TYPE gen_type, TH_MANAGER *th )
    {
    WORD hd_idx;
    RFMP_BASE_OBJECT::init ( name, ss );

    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx ++)
        {
        m_state_data[hd_idx] = new ATTEN_PATH_STATE [ss];
        assert (NULL != m_state_data[hd_idx]);
        }
    
    assert ( NULL != th );
    m_th = th;
    m_gen_type = gen_type;
    }
    
LWORD EXTERNAL_ATTENUATOR::store_state   ( LWORD ss )
    {
    WORD hd;
    hd = get_current_head();
    m_state_data[hd-1][ss].state_copy ( m_cur_state );
    return STS_OK;
    }    

LWORD EXTERNAL_ATTENUATOR::restore_state ( LWORD ss )
    {
    WORD hd;
    LWORD sts = STS_OK;
    hd = get_current_head();

    // If the port is not valid, do not fault, but do not set
    m_next_state.state_copy ( m_state_data[hd-1][ss] );

    // Shadow into the current state
    m_cur_state.state_copy(m_next_state);
    
    return sts;
    }
    
LWORD EXTERNAL_ATTENUATOR::activate   (WORD head)
    {
    LWORD sts = STS_OK ;
    m_next_state.state_copy ( m_save_state[head-1] );
    m_cur_state.state_copy(m_next_state);
    return sts;
    }

LWORD EXTERNAL_ATTENUATOR::deactivate (WORD head)
    {
    LWORD sts = STS_OK ;
    m_save_state[head-1].state_copy ( m_cur_state );
    return sts;
    }

LWORD EXTERNAL_ATTENUATOR::reinit     (WORD hd){WORD h; h=hd; return STS_OK;}
LWORD EXTERNAL_ATTENUATOR::init_hw    ( VOID )
    {
    LWORD sts = STS_OK;
    m_cur_state.clear();
    m_next_state.clear();
    sts = set_ext_atten_to_next();
    return sts;
    }        

// Return whether the state will change if the state ss is restored
BOOL EXTERNAL_ATTENUATOR::state_will_change ( LWORD ss )
    {
    BOOL is_match = FALSE;
    WORD hd = get_current_head();
    is_match = m_cur_state.state_match ( m_state_data[hd][ss] );
    return ( ! is_match );
    }

VOID  EXTERNAL_ATTENUATOR::set_next_port (  WORD port )
    {
    m_next_state.store_port ( port );
    }

// Note that we need the port in every case as this could cause
// a problem if the old port were in here
VOID  EXTERNAL_ATTENUATOR::set_next_gate_off (  WORD port )
    {
    m_next_state.store_port ( port );
    m_next_state.store_is_gated_on ( FALSE );
    }

VOID  EXTERNAL_ATTENUATOR::set_next_gate_on ( WORD port )
    {
    m_next_state.store_port ( port );
    m_next_state.store_is_gated_on ( TRUE );
    }

// It is assumed that the path adj mode will be set before 'set_next_atten'
VOID  EXTERNAL_ATTENUATOR::set_next_atten_path_locked (  WORD port, BOOL atten_path_locked )
    {
    m_next_state.store_port ( port );
    m_next_state.store_atten_path_locked ( atten_path_locked );
    }
    
// It is assumed that the path adj mode will be set before this
VOID  EXTERNAL_ATTENUATOR::set_next_atten ( WORD port, WORD path, RF_GEN_SHORT_STS conn_sts,
               BOOL atten_path_locked, FLOAT port_dbm, DOUBLE port_freq  )
    {
    m_next_state.store ( port, path, conn_sts, port_dbm, port_freq,
                         atten_path_locked );
    }
     
VOID EXTERNAL_ATTENUATOR::dump ( VOID )
    {
    RFMP_BASE_OBJECT::dump();
    printf ( "Current State:\n" );
    m_cur_state.dump();
    printf ( "Next State:\n" );
    m_next_state.dump();
    printf ( "Head %d stored states at : %lx\n" ,
             get_current_head() , (LWORD)(m_state_data) );
    }



// This routine builds a list of LEVEL_PATH_PAIR structs if the 
// path does not go outside any of the limits.
LWORD EXTERNAL_ATTENUATOR::get_level_path_combos ( WORD port, 
                                   DOUBLE freq, FLOAT port_dbmlevel, 
                                   RF_GEN_SHORT_STS conn_sts, RFMP_RANGE_MODE range_mode,
                                   LEVEL_PATH_PAIR *level_path_combo )
    {
    RFMP_GAIN_PATH  *gain_path = NULL;
    LWORD          sts = STS_OK;
    DOUBLE         max_freq = 0.0; // max and min allowable frequencies
    DOUBLE         min_freq = 0.0;
    WORD           count = 0;
    WORD           num_path_entries;
    RFMP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
    WORD           path;
    FLOAT          local_dbmlevel;
    
    // Get the parameters for searching the global path tables
    get_gain_path ( conn_sts, &gain_path );
    gen_short_sts_to_tone_type ( conn_sts  , &tone_type );
    gen_type_to_short_type     ( RFMP_GEN_PATH_TO_GEN_TYPE(m_gen_type), port, &gen_type  );
    
    // Build the path list.  If the level is too high, fault.
    // If the level is too low, include it, but tag it as too low.
    // All other limits, exclude from the list
    if ( ( GEN_SOURCING == conn_sts ) || ( GEN_SOURCING_TT == conn_sts ) )
        {
        level_path_combo[0].is_valid = FALSE;
        count = 0;
        num_path_entries = glbl_src_path_list->get_num_entries(
                               range_mode, tone_type, gen_type );
        for ( INT  i = 0; i < num_path_entries; i++ )
            {
            // Get the path, and initialize the level_path_combo
            path = glbl_src_path_list->get_entry(
                       range_mode, tone_type, gen_type, i );
            level_path_combo[count].path              = path;
            level_path_combo[count].is_valid          = TRUE;
            level_path_combo[count].is_under_1db_comp = TRUE;
            level_path_combo[count].path_is_locked    = FALSE;
            level_path_combo[count].gen_is_too_low    = FALSE;
            
            // If we are not going to change the attenuator path, only
            // consider solutions involving the current path.
            if ( TRUE == m_next_state.get_atten_path_locked() )
                {
                level_path_combo[count].path_is_locked  = TRUE;
                if ( path != m_cur_state.get_atten_path() ) continue;
                }
            
            // if the frequency requested is invalid for this path, skip
            max_freq = gain_path[path].get_low_max_freq();
            min_freq = gain_path[path].get_high_min_freq();
            if ( ( max_freq < freq ) || ( min_freq > freq ) ) continue;

            // Make sure we are below the 1 db compression point of the path.
            local_dbmlevel = port_dbmlevel;
            if ( ! port_1db_comp_ok ( freq, path, gain_path, &local_dbmlevel ) )
                 {
                 level_path_combo[count].is_under_1db_comp = FALSE;
                 }

#ifdef PATH_SPECIFIC_STUFF_ONLY
            // FLOAT gen_max_dbmlevel, FLOAT gen_min_dbmlevel,     
            FLOAT          calgain = 0.0;
            FLOAT          calgengain = 0.0;
            FLOAT          gen_output_raw_level = 0.0;
            FLOAT          gen_output_level = 0.0;
            WORD           hd;
            RFMP_CALFACTOR_TAB caltab;

            get_caltab_from_path_type  ( path_type, &caltab );
            level_path_combo[count].path_type         = path_type;

            // Get the raw generator level from the attenuator calfactor.
            // Then get the refined gen level from the mode-dependent generator adjustment
            hd = get_current_head();
            if ( RFMP_SRC_ONETONE == caltab )
                {
                sts = cal_obj->get_onetone_cal ( hd, port, path, freq, &calgain );
                }
            else  // twotone
                {
                sts = cal_obj->get_twotone_cal ( hd, port, path, freq, &calgain );
                }
            if ( STS_OK != sts ) return sts;

            gen_output_raw_level = port_dbmlevel - calgain;
            if ( gen_output_raw_level > gen_max_dbmlevel ) continue;

            // We do this twice as a little iteration.  The gen calfactors
            // are based upon generator level.  Unfortunately, gen level is
            // what we are figuring out, so we do not know it.  Instead, we
            // get the raw gen level by taking out the path calfactor.  We
            // use the raw level to get an approximate calgengain, which
            // then gets us an approximate gen output level.  This gen level
            // is then used to get a refined calgengain, which gets us close enough
            // to the gen level we want.
            sts = cal_obj->get_gen_mode_cal ( hd, m_gen_type, range_mode,
                                              gen_output_raw_level, &calgengain );
            if ( STS_OK != sts )   return sts;

            gen_output_level = gen_output_raw_level + calgengain;
            if ( gen_output_level > gen_max_dbmlevel ) continue;

            sts = cal_obj->get_gen_mode_cal ( hd, m_gen_type, range_mode,
                                              gen_output_level, &calgengain );
            if ( STS_OK != sts )   return sts;

            // if the output level is within what the gen can output, save.
            gen_output_level = gen_output_raw_level + calgengain;
            if ( gen_output_level > gen_max_dbmlevel ) continue;

            level_path_combo[count].dbmlevel       = gen_output_level;
            level_path_combo[count].gen_is_too_low = ( gen_output_level < gen_min_dbmlevel );
#endif // PATH_SPECIFIC_STUFF_ONLY
            count++;
            }    
        }
    if ( 0 == count )  sts_fail ( &sts, __FILE__, __LINE__, RFMP_CANT_FIND_VALID_ATTEN_PATH );

    // Set the last one false to end the list
    level_path_combo[count+1].is_valid = FALSE;
    
    return sts;
    }

// This function deciphers the information in the external attenuator
// next state and sets the hardware to it.
LWORD EXTERNAL_ATTENUATOR::set_ext_atten_to_next ( VOID )
    {
    LWORD sts = STS_OK;
    WORD port;
    RFMP_SRC_GAIN_COMPONENT pre, post;
    RFMP_MEAS_GAIN_COMPONENT  port_gain, meas_gain, a2_a9_gain, a3_a11_gain;
    WORD path;
    RFMP_GAIN_PATH  *gain_path = NULL;
    BOOL do_gating = TRUE;
    DOUBLE port_freq;
    BOOL hi_mix_path;
    
    port = m_next_state.get_port();

    // If the port is not valid, fault
    if ( RFMP_MAX_PORTS <= (port-1) )
        {
        sts = RFMP_INVALID_PORT_DATA;
        return sts;
        }
    
    path = m_next_state.get_atten_path();
    port_freq =  m_next_state.get_port_freq();
    
    // Get the list of attenuators from the global src atten path table
    switch ( m_next_state.get_conn_sts() )
        {
        case GEN_SOURCING:
        case GEN_SOURCING_TT:
            if ( GEN_SOURCING == m_next_state.get_conn_sts() )
                {
                gain_path = src_gain_path;
                }
            else
                {
                gain_path = src_gain_twotone_path;
                }
            pre  = (RFMP_SRC_GAIN_COMPONENT) gain_path[path].get_component(SRC_PRE_COMB_STAGE );
            post = (RFMP_SRC_GAIN_COMPONENT) gain_path[path].get_component(SRC_POST_COMB_STAGE);
            sts = m_th->set_src_gain( port, pre, post );
            break;

        case GEN_MEASURING:
            do_gating  = FALSE;
            gain_path  = meas_gain_path;
            port_gain  = (RFMP_MEAS_GAIN_COMPONENT) gain_path[path].get_component(PORT_MOD_GAIN_STAGE);
            meas_gain  = (RFMP_MEAS_GAIN_COMPONENT) gain_path[path].get_component(MEAS_MOD_GAIN_STAGE);
            a2_a9_gain = (RFMP_MEAS_GAIN_COMPONENT) gain_path[path].get_component(IF_A2_A9_GAIN_STAGE);

            if (port_freq > RFMP_MIXER_CUTOVER_FREQ)  hi_mix_path = TRUE;
            else                                      hi_mix_path = FALSE;

            // If it is the digitizer path, do one thing, else it is the wbif path
            if ( ( IF_A2_0DB == a2_a9_gain ) || ( IF_A2_POS_18DB == a2_a9_gain ) )
                {
                a3_a11_gain = (RFMP_MEAS_GAIN_COMPONENT) gain_path[path].get_component(IF_A3_A11_GAIN_STAGE);
                sts         = m_th->set_meas_gain ( port, hi_mix_path, port_gain,
                                                    meas_gain, a2_a9_gain, a3_a11_gain );
                }
            else if ( IS_NEW_WBIF_PATH(path) )
                {
                a3_a11_gain = (RFMP_MEAS_GAIN_COMPONENT) gain_path[path].get_component(IF_A3_A11_GAIN_STAGE);
                sts         = m_th->set_meas_gain_wbif_new ( port, hi_mix_path, port_gain,
                                                             meas_gain, a2_a9_gain, a3_a11_gain );
                }
            else
                {
                a3_a11_gain = (RFMP_MEAS_GAIN_COMPONENT)0;  // keep compiler happy
                sts         = m_th->set_meas_gain_wbif ( port, hi_mix_path, port_gain,
                                                         meas_gain, a2_a9_gain );
                }
            break;
        default: // Don't do anything to the hardware, just copy the state to current
            do_gating = FALSE;
            break;
        }
    
    // Set the gating to on or off
    if ( (STS_OK == sts) && (do_gating) )
        {
        if ( m_next_state.get_is_gated_on() )  sts = m_th->gate_port_on ( port );
        else                                   sts = m_th->gate_port_off( port );
        }
    
    // Shadow into the current state
    m_cur_state.state_copy(m_next_state);
    return sts;
    }

/*-h- LWORD EXTERNAL_ATTENUATOR::set_ext_atten_to_next_gate ( VOID ) 
 * 
 *  This statement is here so we can set the gate without
 *  having to know the path to set.
 */
LWORD  EXTERNAL_ATTENUATOR::set_ext_atten_to_next_gate ( VOID )
    {
    LWORD sts = STS_OK;
    WORD port;
    
    port = m_next_state.get_port();

    // If the port is not valid, fault
    if ( RFMP_MAX_PORTS <= (port-1) )
        {
        sts = RFMP_INVALID_PORT_DATA;
        return sts;
        }
    
    if ( m_next_state.get_is_gated_on() )
        {
        sts = m_th->gate_port_on ( port );
        m_cur_state.store_is_gated_on ( TRUE );
        }
    else
        {
        sts = m_th->gate_port_off( port );
        m_cur_state.store_is_gated_on ( FALSE );
        }
    return sts;
    }


// Returns the max portlevel at the given freq.
FLOAT EXTERNAL_ATTENUATOR::get_max_portlevel ( RFMP_CALFACTORS *cal_obj,
                                               WORD port, WORD cal_port, DOUBLE freq,
                                               RF_GEN_SHORT_STS conn_sts,
                                               RFMP_RANGE_MODE range_mode,
                                               FLOAT gen_max_level )
    {
    RFMP_PATH_TYPES path_type;
    FLOAT          calgain;
    FLOAT          port_dbmlevel;
    FLOAT          dbmlevel_save;
    RFMP_GAIN_PATH  *gain_path_tab = NULL;
    WORD           num_path_entries;
    RFMP_TONE_TYPE  tone_type;
    SHORT_GEN_TYPE gen_type;
    WORD           path;
    //    WORD           cur_path;
    RFMP_CALFACTOR_TAB caltab;
    WORD hd;
    RFMP_SRC_GAIN_COMPONENT triple_fork_component; 
    RFMP_SRC_GAIN_COMPONENT pre_comb_component;
    RFMP_SRC_GAIN_COMPONENT path_triple_fork;
    RFMP_SRC_GAIN_COMPONENT path_pre_comb;
    
    // Get the parameters for searching the global path tables
    get_path_type ( conn_sts, &path_type );
    get_gain_path ( conn_sts, &gain_path_tab );
    gen_short_sts_to_tone_type ( conn_sts  , &tone_type );
    gen_type_to_short_type     ( RFMP_GEN_PATH_TO_GEN_TYPE(m_gen_type), port, &gen_type  );
    get_caltab_from_path_type  ( path_type, &caltab );

    // Figure out the triple fork and pre combiner components for max level
    if ( TYPE_RF_GEN == gen_type )
        {
        pre_comb_component    = PRE_RF_0_DB;
        if ( freq < RFMP_PA_FREQ_LIM ) triple_fork_component = POST_RF_POS_17_DB;
        else                          triple_fork_component = POST_RF_POS_30_DB;
        }
    else  // TYPE_AUX_GEN
        {
        pre_comb_component = PRE_AUX_0_DB;
        if ( RFMP_TWOTONE == tone_type )
            {
            if ( freq < RFMP_PA_FREQ_LIM ) triple_fork_component = POST_RF_POS_17_DB;
            else                          triple_fork_component = POST_RF_POS_30_DB;
            }
        else triple_fork_component = POST_AUX_POS_17_DB;
        }
    
    num_path_entries = glbl_src_path_list->get_num_entries(
                           range_mode, tone_type, gen_type );
    dbmlevel_save = -100.0; // init very low so it will be overridden
    hd = get_current_head();
    for ( INT  i = 0; i < num_path_entries; i++ )
        {
        path = glbl_src_path_list->get_entry( range_mode, tone_type, gen_type, i );

        // Screen out any path that is not the highest output or locked path
        if ( TRUE == m_cur_state.get_atten_path_locked() )
            {
            if ( path != m_cur_state.get_atten_path() ) continue;
            }
        else
            {
            path_triple_fork = (RFMP_SRC_GAIN_COMPONENT)gain_path_tab[path].get_component(SRC_POST_COMB_STAGE);
            path_pre_comb    = (RFMP_SRC_GAIN_COMPONENT)gain_path_tab[path].get_component(SRC_PRE_COMB_STAGE);
            if ( triple_fork_component != path_triple_fork ) continue;
            if ( pre_comb_component    != path_pre_comb    ) continue;
            }

        // If we are here, we have found the path we want.
        if ( RFMP_SRC_ONETONE == caltab )
            {
            cal_obj->get_onetone_cal ( hd, cal_port, path, freq, &calgain );
            }
        else  // twotone
            {
            cal_obj->get_twotone_cal ( hd, cal_port, path, freq, &calgain );
            }
        port_dbmlevel = ( gen_max_level + calgain );
        
        port_1db_comp_ok ( freq, path, gain_path_tab, &port_dbmlevel );
        if ( port_dbmlevel > dbmlevel_save ) dbmlevel_save = port_dbmlevel;
        break;
        }
    
    return dbmlevel_save;
    }








