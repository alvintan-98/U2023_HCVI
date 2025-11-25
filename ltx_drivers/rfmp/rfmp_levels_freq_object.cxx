/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * levels_freq_object.cxx - Routines for setting the levels and frequencies
 *                          by manipulating the rf generators and the
 *                          attenuation path.
  *******************************************************************************
 *
 *  Revision:
 *
 *  03-03-14    jvf     SPR LTXun26124 - changed two tone to not use atten path
 *  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  01-03-11    pssm    SPR LTXun14139 - included VxWorks files 'vxWorks.h' and 'sysLib.h'
 *  00-08-07    dlr     Created from rfp_levels_freq_object.cxx
 *  00-08-15    dlr     Added 5'th RF gen 
 */
#ifdef VXWORKS
#include "vxWorks.h"
#include "sysLib.h"
#endif /* VXWORKS */

#include "rfmp_std_lib_includes.h"
#include "include/rfmp.h"
#include "rfmp_levels_freq_object.hxx"
#include "rfmp_connect_object.hxx"
#include "rfmp_measure_object.hxx"
#include "rfmp_calfactors.hxx"
#include "rfmp_local.hxx"

////////////////////////////////////////////////////////////////////////////
//          SECTION: GENERIC FUNCTIONS
////////////////////////////////////////////////////////////////////////////
FLOAT get_lo_level ( WORD port, DOUBLE port_freq, DOUBLE max_freq )
    {
    // Note that we use the port_freq here so it doesn't change if
    // the resbw changes, and so it lines up with the switching
    // of the 6GHz card mixers.
    //
    // This function prevents the LO from over or underranging
    // the mixer.  The equation for the sweet spot is:
    //
    // If the head card is a 3.3GHz card max:
    //    {
    //    The equation for the sweet spot is:
    //
    //    Level > 1MHz
    //    LoLevel = 0dBm + 7dB * RfFrequency / 3.3GHz  [dBm]
    //
    //    Level < 1MHz
    //    LoLevel = -7.0dBm + 7dB * RfFrequency/1MHz
    //
    //    We do not follow this strictly because we do not want
    //    the LO switching all the time.
    //
    //    Instead, we hold the level at 0 for most of the range, and
    //    ramp it up at either end in 1dB steps.  It is not a smooth ramp
    //    to avoid the LO ranging too much
    //    }
    // else if it is a 6.4GHz card
    //    {
    //    if the freq is between   1.0MHz and 3.0GHz, set it to range from -4.0 to 2.0 dBm
    //    if the freq is between   3.0GHz and 6.0GHz, set it to +13 dBm
    //    }
    DOUBLE hi_switch_freq     =  2.6e+9;
    FLOAT  hi_delta_level_db  = +4.0;
    DOUBLE low_switch_freq    =  1.0e+6;
    FLOAT  low_delta_level_db = +4.0;
    FLOAT  normal_level_dbm   = +8.0;
    FLOAT  lo_dbmlevel;
    INT    round;
    
    DOUBLE lo_freq_6ghz_freq        = 1.0e+6;
    FLOAT  lo_freq_6ghz_start_level = -4.0;
    FLOAT  lo_freq_6ghz_end_level   = +2.0;
    
    FLOAT  hi_freq_6ghz_level       = +13.0;
    
    WORD   hd = get_current_head();

    if (YES == is_6ghz_head_card ( hd, port ) )
        {
        if (port_freq > RFMP_MIXER_CUTOVER_FREQ)
            lo_dbmlevel = hi_freq_6ghz_level;
        else
            lo_dbmlevel = d_f_interpolate(lo_freq_6ghz_freq,       lo_freq_6ghz_start_level,
                                          RFMP_MIXER_CUTOVER_FREQ, lo_freq_6ghz_end_level,   port_freq);
        }
    else
        {
        lo_dbmlevel = normal_level_dbm;
        if  ( port_freq > hi_switch_freq )
            {
            lo_dbmlevel += ((port_freq - hi_switch_freq)/(max_freq - hi_switch_freq)) * hi_delta_level_db;
            }
        else if ( port_freq < low_switch_freq )
            {
            lo_dbmlevel += ((low_switch_freq - port_freq)/low_switch_freq) * low_delta_level_db;
            }
        }
    // Round it to the nearest integer step
    if ( 0 <= lo_dbmlevel ) round = (INT)(lo_dbmlevel + .5);
    else                    round = (INT)(lo_dbmlevel - .5);
    lo_dbmlevel = (FLOAT)round;
        
    return lo_dbmlevel;
    }

////////////////////////////////////////////////////////////////////////////
//          SECTION: LEVELS_FREQ_OBJECT
////////////////////////////////////////////////////////////////////////////



// Gets the status page info.
LWORD LEVELS_FREQ_OBJECT::get_status ( CONNECT_OBJECT *conn_obj, RFMP_MEASURE_OBJECT *meas_obj, 
                                       GPIB_BUS *bus_map[2], RFMP_STATUS * s)
    {
    WORD i;
    LWORD sts = STS_OK;
    RFMP_GEN_TYPE  gen_type;
    
    for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
        {
        if (RF_GEN_ABSENT == m_clk_gen[i].get_gen_model())  s->clk_status[i].is_valid = FALSE;
        else                                                s->clk_status[i].is_valid = TRUE;

        s->clk_status[i].max_level       = 0.0;
        s->clk_status[i].min_level       = 0.0;
        s->clk_status[i].freq            = m_clk_gen[i].sts_pg_get_frequency(&(s->clk_status[i].is_valid));
        s->clk_status[i].range_mode      = m_clk_gen[i].get_range_mode();
        s->clk_status[i].out_level       = m_clk_gen[i].sts_pg_get_level(&(s->clk_status[i].is_valid));
        s->clk_status[i].phase_rad       = m_clk_gen[i].get_phase_rad();
        s->clk_status[i].gen_model       = m_clk_gen[i].get_gen_model(); 
        s->clk_status[i].serial_no       = m_clk_gen[i].get_serial_no(); 
        s->clk_status[i].gen_type        = m_clk_gen[i].get_gen_type(); 
        s->clk_status[i].gpib_addr       = m_clk_gen[i].get_gpib_addr(); 
        s->clk_status[i].af_freq         = m_clk_gen[i].get_af_freq();
        s->clk_status[i].depth           = m_clk_gen[i].get_depth();
        s->clk_status[i].mod_type        = m_clk_gen[i].get_mod_type();
        s->clk_status[i].mod_power       = m_clk_gen[i].get_mod_power();
        s->clk_status[i].mod_input       = m_clk_gen[i].get_mod_input();
        s->clk_status[i].am_coup         = m_clk_gen[i].get_am_coup();
        s->clk_status[i].pa_mode         = m_clk_gen[i].get_pa_mode();

        // Figure out the gpib number
        if      ( bus_map[RFMP_GPIB_CHAN_0] ==  m_clk_gen[i].get_gpib() ) s->clk_status[i].gpib = RFMP_GPIB_CHAN_0;
        else if ( bus_map[RFMP_GPIB_CHAN_1] ==  m_clk_gen[i].get_gpib() ) s->clk_status[i].gpib = RFMP_GPIB_CHAN_1;
        else    return RFMP_SW_FAULT;
        }

    for ( i = 0; i < NUM_RFMP_GEN; i++ )
        {
        if (RF_GEN_ABSENT == m_rf_gen[i].get_gen_model())  s->gen_status[i].is_valid = FALSE;
        else                                               s->gen_status[i].is_valid = TRUE;

        s->gen_status[i].max_level       = 0.0;
        s->gen_status[i].min_level       = 0.0;
        s->gen_status[i].freq            = m_rf_gen[i].sts_pg_get_frequency(&(s->gen_status[i].is_valid));
        s->gen_status[i].range_mode      = m_rf_gen[i].get_range_mode();
        s->gen_status[i].out_level       = m_rf_gen[i].sts_pg_get_level(&(s->gen_status[i].is_valid));
        s->gen_status[i].phase_rad       = m_rf_gen[i].get_phase_rad();
        s->gen_status[i].gen_model       = m_rf_gen[i].get_gen_model(); 
        s->gen_status[i].serial_no       = m_rf_gen[i].get_serial_no(); 
        s->gen_status[i].gen_type        = m_rf_gen[i].get_gen_type(); 
        s->gen_status[i].gpib_addr       = m_rf_gen[i].get_gpib_addr(); 
        s->gen_status[i].af_freq         = m_rf_gen[i].get_af_freq();
        s->gen_status[i].depth           = m_rf_gen[i].get_depth();
        s->gen_status[i].mod_type        = m_rf_gen[i].get_mod_type();
        s->gen_status[i].mod_power       = m_rf_gen[i].get_mod_power();
        s->gen_status[i].mod_input       = m_rf_gen[i].get_mod_input();
        s->gen_status[i].am_coup         = m_rf_gen[i].get_am_coup();
        s->gen_status[i].pa_mode         = m_rf_gen[i].get_pa_mode();

        // Figure out the gpib number
        if      ( bus_map[RFMP_GPIB_CHAN_0] ==  m_rf_gen[i].get_gpib() ) s->gen_status[i].gpib = RFMP_GPIB_CHAN_0;
        else if ( bus_map[RFMP_GPIB_CHAN_1] ==  m_rf_gen[i].get_gpib() ) s->gen_status[i].gpib = RFMP_GPIB_CHAN_1;
        else    return RFMP_SW_FAULT;
        }  // end for

    for ( i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        gen_type = RFMP_GEN_PATH_TO_GEN_TYPE(i);
        
        s->ext_att_status[i].path_type       = (RFMP_GEN_PATH_TYPE) i;
        s->ext_att_status[i].port_freq       = m_ext_att[i].get_current_port_freq();
        s->ext_att_status[i].port_io_level   = m_ext_att[i].get_current_port_dbm();
        s->ext_att_status[i].atten_path      = m_ext_att[i].get_current_atten_path();
        s->ext_att_status[i].att_path_locked = m_ext_att[i].get_current_atten_path_locked();
        s->ext_att_status[i].is_gated_on     = m_ext_att[i].get_current_is_gated_on();

        // Pickup the calfactor from either the measure object, or the output diffs
        if ( IS_RFMP_SRC_GEN(gen_type) )
            {
            s->ext_att_status[i].calgain = m_ext_att[i].get_current_port_dbm() -
                                           m_rf_gen[gen_type].get_level();
            }
        else if ( IS_RFMP_MEAS_GEN(gen_type) )
            {
            // The variable i is per measure module
            s->ext_att_status[i].calgain = 0;
            //    meas_obj->get_current_calfactor(rfmp_mod_to_dig_map(hd,i));
            }
        else  sts_fail (  &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        }  // end for
    return sts;
    }

/*-h- LWORD check_gen_output_level ( FLOAT *output_level, FLOAT max_level, FLOAT min_level ) 
 * 
 *       *output_level -input and output gen output level
 *       max_level     -max level
 *       min_level     -min level
 * 
 *  This function checks the gen output level and adjusts it/faults as necessary
 */
LWORD check_gen_output_level ( FLOAT *output_level, FLOAT max_level, FLOAT min_level )
    {
    LWORD sts = STS_OK;
    if      ( *output_level < min_level )    *output_level = min_level;
    else if ( *output_level > max_level )
        {
        sts_fail (  &sts, __FILE__, __LINE__, RFMP_LEVEL_TOO_HIGH_FOR_GEN);
        }
    return sts;
    }

/*-h- FLOAT get_lo_sourcing_cal_delta ( DOUBLE freq ) 
 * 
 *       freq - The frequency to get the level delta in dB
 * This function returns the delta to the calfactor if the
 * LO is sourcing.  This is due to a difference in path through
 * the mux board from the AUX GEN.
 */
FLOAT get_lo_sourcing_cal_delta ( DOUBLE freq )
    {
    DOUBLE freqsMHz[] = {    .3,   1.0,  10.0, 100.0, 600.0, 1100.0, 1600.0, 2100.0, 2600.0, 3100.0, 3300.01 };
    FLOAT  deltalvl[] = { -2.60, -1.65, -0.60, -0.80, -1.05,  -1.20,  -1.35,  -1.40,  -1.70,  -2.45,  -2.75  };
    WORD   num_entries = sizeof(freqsMHz)/sizeof(freqsMHz[0]);
    WORD   i;
    DOUBLE frequencyMHz = freq / 1.0e+6;
    DOUBLE slope;
    FLOAT  interp_level;
    
    // Find the frequency index which is above the input freq
    for ( i = 0; i < num_entries; i++ )
        {
        if ( frequencyMHz < freqsMHz[i] ) break;
        }

    // interpolate the level delta
    slope = ((DOUBLE) (deltalvl[i] - deltalvl[i-1]) )/(freqsMHz[i] - freqsMHz[i-1]);
    interp_level = deltalvl[i-1] + ( slope * (frequencyMHz - freqsMHz[i-1]) );
    return interp_level;
    }

/*-h- LWORD get_gen_output_levels ( WORD port, RFMP_CALFACTORS *cal_obj, RF_GEN_SHORT_STS *conn_sts, WORD *path, WORD *gen, FLOAT *port_dbmlevel, DOUBLE *freq, FLOAT *gen_dbmlevel ) 
 * 
 *       *cal_obj       - The calfactors object
 *       *conn_sts      - The connect status from the connect object
 *       *path          - The path array 
 *       *gen           - The array of generators
 *       *port_dbmlevel - The port output level
 *       *freq          - The port output frequency
 *       *gen_dbmlevel  - The calculated generator dbmlevel
 *
 *    Figures out the generator output levels required given all the other stuff
 *    passed in.
 */
LWORD get_gen_output_levels ( WORD port, WORD cal_port,
                              RFMP_CALFACTORS *cal_obj, RF_GENERATOR **gen, 
                              RF_GEN_SHORT_STS *conn_sts,
                              WORD *path, RFMP_RANGE_MODE mode,
                              FLOAT *port_dbmlevel, DOUBLE *freq,
                              FLOAT *gen_dbmlevel )
    {
    LWORD          sts = STS_OK;
    FLOAT          gen_max_dbmlevel;
    FLOAT          gen_min_dbmlevel;
    FLOAT          calgain = 0.0;
    FLOAT          calgengain = 0.0;
    FLOAT          gen_output_raw_level = 0.0;
    FLOAT          gen_output_level = 0.0;
    WORD           hd;
    RFMP_PATH_TYPES path_type;
    RFMP_CALFACTOR_TAB caltab;
    WORD           idx, arr_dim;
    INT            gen_type;
    
    hd = get_current_head();

    get_path_type              ( conn_sts[0], &path_type );
    get_caltab_from_path_type  ( path_type  , &caltab );

    // Figure out if we have one or two gen levels to return
    if      ( GEN_SOURCING == conn_sts[0] )    arr_dim = 1;
    else if ( GEN_SOURCING_TT == conn_sts[0] ) arr_dim = 2;
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        return sts;
        }
    
    // Get the raw generator level from the attenuator calfactor.
    // Then get the refined gen level from the mode-dependent generator adjustment
    for ( idx = 0; idx < arr_dim; idx++ )
        {
        gen_type = gen[idx]->get_gen_type();
        gen_max_dbmlevel = gen[idx]->get_max_dbmlevel();
        gen_min_dbmlevel = gen[idx]->get_min_dbmlevel();
        
        if ( RFMP_SRC_ONETONE == caltab )
            {
            sts = cal_obj->get_onetone_cal ( hd, cal_port, path[idx], freq[idx], &calgain );
            }
        else  // twotone
            {
            sts = cal_obj->get_twotone_cal ( hd, cal_port, path[idx], freq[idx], &calgain );
            }
        if ( STS_OK != sts ) return sts;

        // Account for the LO difference in output if it is sourcing.
        if ( RFMP_LOCAL_OSC == gen_type )
            {
            calgain += get_lo_sourcing_cal_delta( freq[idx] );
            }
        
        // Figure the output raw level.  If it is too high, fault.
        // If it is too low, set it to the gen minimum.
        gen_output_raw_level = port_dbmlevel[idx] - calgain;
        sts = check_gen_output_level ( &gen_output_raw_level,
                                       gen_max_dbmlevel, gen_min_dbmlevel );
        if ( STS_OK != sts )   return sts;
    
        // We do this twice as a little iteration.  The gen calfactors
        // are based upon generator offset from their fast-mode
        // max ranging level.  Unfortunately, gen level is
        // what we are figuring out, so we do not know it.  Instead, we
        // get the raw gen level by taking out the path calfactor.  We
        // use the raw level to get an approximate calgengain, which
        // then gets us an approximate gen output level.  This gen level
        // is then used to get a refined calgengain, which gets us close enough
        // to the gen level we want.
        sts = cal_obj->get_gen_mode_cal ( hd, gen_type, mode,
                                          gen_output_raw_level - gen_max_dbmlevel,
                                          &calgengain );
        if ( STS_OK != sts )   return sts;
    
        gen_output_level = gen_output_raw_level - calgengain;
        sts = check_gen_output_level ( &gen_output_level,
                                       gen_max_dbmlevel, gen_min_dbmlevel );
        if ( STS_OK != sts )   return sts;
    
        sts = cal_obj->get_gen_mode_cal ( hd, gen_type, mode,
                                          gen_output_level - gen_max_dbmlevel,
                                          &calgengain );
        if ( STS_OK != sts )   return sts;
    
        // if the output level is within what the gen can output, save.
        gen_output_level = gen_output_raw_level - calgengain;
        sts = check_gen_output_level ( &gen_output_level,
                                       gen_max_dbmlevel, gen_min_dbmlevel );
        if ( STS_OK != sts )   return sts;

        gen_dbmlevel[idx] = gen_output_level;
        }
    return sts;
    }

/*-h- LWORD pick_mode_levels_paths ( RF_GEN_SHORT_STS *conn_sts, LEVEL_PATH_PAIR (*atten_pair)[RFP_MAX_NUMBER_OF_PATHS+1], WORD *path, FLOAT *gen_dbmlevel, RFMP_SRC_GAIN_COMPONENT triple_fork, RFMP_SRC_GAIN_COMPONENT *pre_comb) 
 * 
 *       *conn_sts     - The connect status from the connect object
 *       (*atten_pair  - The set of attenuator path and gen dbmlevel pairs
 *       *path         - The path array to return
 *       triple_fork   - The triple fork component we are looking for.  This
 *                       is always just 1 component since after the combiner, the
 *                       same component is used for twotone.  If NO_ENTRY is
 *                       specified, then all components will be allowed.
 *       *pre_comb     - The array of pre-combiner components for rf and aux. If NO_ENTRY is
 *                       specified for both array elements, then all components will be allowed.
 *
 *   This routine sifts through a list of rf and aux paths to select a final
 *   path or path array and gen frequency or frequency array.  It handles both
 *   onetone and twotone cases.  It can tell between onetone and twotone from the
 *   connect status.  In general, if it is onetone, only the [0] subscript is used
 *   in arrays.  In onetone, this can represent either an rf or aux gen.  In twotone,
 *   both the [0] and [1] subscripts are used, where 0 is the rf gen, and 1 is the aux.
 */
LWORD pick_mode_levels_paths ( RF_GEN_SHORT_STS *conn_sts,
                               LEVEL_PATH_PAIR (*atten_pair)[RFP_MAX_NUMBER_OF_PATHS+1],
                               WORD *path, 
                               RFMP_SRC_GAIN_COMPONENT triple_fork,
                               RFMP_SRC_GAIN_COMPONENT *pre_comb)
    {
    LWORD sts = RFMP_CANT_FIND_VALID_ATTEN_PATH;
    LWORD warn_sts = STS_OK;
    WORD  i,j;
    WORD  comb_item[2], post_comb_item[2], pre_comb_item[2];  // Combiner and post combiner component
    RFMP_GAIN_PATH  *gain_path_tab  = NULL;
    RFMP_GAIN_PATH  *gain_path      = NULL;

    ////////////////////////////////////////////////////////////// 
    // Now test the paths to see if we can find a match.
    ////////////////////////////////////////////////////////////// 
    if ( ( conn_sts[0] == GEN_SOURCING ) || ( conn_sts[0] == GEN_MEASURING ) )
        {
        gain_path_tab = src_gain_path;
        
        // Easy, just take the first valid one or not too low one
        path[0] = NO_ENTRY;
        for ( i = 0; i < RFP_MAX_NUMBER_OF_PATHS; i++ )
            {
            if ( ! atten_pair[0][i].is_valid ) break;  // Test end-of-list flag

            // If the path is locked, do as the user says.
            if ( ! atten_pair[0][i].path_is_locked )
                {
                // If the triple fork component or pre-combiner component of the path does not
                // match the previously specified components, skip the path.  If
                // NO_ENTRY is specified, never skip the path
                gain_path = &(gain_path_tab[atten_pair[0][i].path]);
                if ( (triple_fork != NO_ENTRY) &&
                     (gain_path->get_component(SRC_POST_COMB_STAGE) != triple_fork) )
                    { continue; }
                if ( (pre_comb[0] != NO_ENTRY) &&
                     (gain_path->get_component(SRC_PRE_COMB_STAGE) != pre_comb[0]) )
                    { continue; }
                }
            if ( atten_pair[0][i].gen_is_too_low )
                {
                // If we are below the gen minimum output, but there is no entry yet,
                // store it.
                if ( path[0] == NO_ENTRY )
                    {
                    path[0] = atten_pair[0][i].path;
                    sts = STS_OK;
                    warn_sts = RFMP_GEN_LEVEL_TOO_LOW;
                    }
                }
            else  // Break out on the first good one.  Overwrite any previous paths
                {
                path[0] = atten_pair[0][i].path;
                sts = STS_OK;
                warn_sts = STS_OK;  // Zero out any previous warnings
                break;
                }
            }
        }
    else // Damn!, it's twotone
        {
        BOOL break_out_altogether = FALSE;
        gain_path_tab = src_gain_twotone_path;
        path[0] = NO_ENTRY;
        path[1] = NO_ENTRY;
        for ( i = 0; i < RFP_MAX_NUMBER_OF_PATHS; i++ )
            {
            if ( ! atten_pair[0][i].is_valid ) break;  // Test end-of-list flag

            // If the path is locked, do as the user says.
            if ( (! atten_pair[0][i].path_is_locked) && (! atten_pair[1][i].path_is_locked) )
                {
                // If the triple fork component of the path does not
                // match the 'triple_fork', skip the path.  If
                // NO_ENTRY is specified, never skip the path
                // We only need this test here because the inner loop checks to
                // make sure that the triple fork components match.
                gain_path = &(gain_path_tab[atten_pair[0][i].path]);
                if ( (triple_fork != NO_ENTRY) &&
                     (gain_path->get_component(SRC_POST_COMB_STAGE) != triple_fork) )
                    { continue; }
                }
            pre_comb_item[0]  = src_gain_twotone_path[atten_pair[0][i].path].get_component (SRC_PRE_COMB_STAGE); 
            comb_item[0]      = src_gain_twotone_path[atten_pair[0][i].path].get_component (SRC_COMB_STAGE); 
            post_comb_item[0] = src_gain_twotone_path[atten_pair[0][i].path].get_component (SRC_POST_COMB_STAGE); 
            if ( (NO_ENTRY != pre_comb[0]) && (pre_comb_item[0] != pre_comb[0]) ) continue;
            for ( j = 0; j < RFP_MAX_NUMBER_OF_PATHS; j++ )
                {
                if ( ! atten_pair[1][j].is_valid ) break;
                pre_comb_item[1]  = src_gain_twotone_path[atten_pair[1][j].path].get_component (SRC_PRE_COMB_STAGE); 
                comb_item[1]      = src_gain_twotone_path[atten_pair[1][j].path].get_component (SRC_COMB_STAGE); 
                post_comb_item[1] = src_gain_twotone_path[atten_pair[1][j].path].get_component (SRC_POST_COMB_STAGE); 
                if ( (NO_ENTRY != pre_comb[1]) && (pre_comb_item[1] != pre_comb[1]) ) continue;
                
                if ( ( post_comb_item[1] == post_comb_item[0] ) &&
                     ( comb_item[1]      == comb_item[0] ) )
                    {
                    if ( atten_pair[0][i].gen_is_too_low ||
                         atten_pair[1][j].gen_is_too_low )
                        {
                        // If one of the gens is too low, but no path is chosen
                        // yet, save this path.
                        if ( ( path[0] == NO_ENTRY ) && ( path[1] == NO_ENTRY ) )
                            {
                            path[0] = atten_pair[0][i].path;
                            path[1] = atten_pair[1][j].path;
                            sts = STS_OK;
                            warn_sts = RFMP_GEN_LEVEL_TOO_LOW;

                            // break out of inner loop if the outer one is too low
                            if ( atten_pair[0][i].gen_is_too_low ) break; 
                            }
                        }
                    else  //  Break out on the first good one.  Overwrite any previous
                        {
                        path[0] = atten_pair[0][i].path;
                        path[1] = atten_pair[1][j].path;
                        sts = STS_OK;
                        warn_sts = STS_OK;  // Clear any previous alarms

                        break_out_altogether = TRUE;
                        break;
                        }
                    }
                }
            if ( break_out_altogether ) break;
            }
        }

    // If there is a warning, print it out
    if ( STS_OK != warn_sts )
        {
        rfmp_set_fault ( warn_sts );
        warn_sts = STS_OK;
        }

    // This lets us know that a problem occurred
    if ( STS_OK != sts ) sts_fail ( &sts, __FILE__, __LINE__, sts );
    
    return sts;
    }

//-h- LWORD pick_std_mode_levels_paths ( RF_GEN_SHORT_STS *conn_sts, LEVEL_PATH_PAIR (*atten_pair)[RFP_MAX_NUMBER_OF_PATHS+1], WORD *path, WORD *gen, FLOAT *port_dbmlevel, DOUBLE *freq ) 
// Ok, we have 2 lists of paths, and have to select
// the lowest elements on the list if they are ok.
// This is complicated by the fact that if there is a quad port
// module out in front, the ranging must be adjusted.
// This is further complicated by the fact that if this is
// a twotone source, the combiner and triple fork items
// need to agree.  This is also complicated by the spec rules, which state:
//     The switching is to be done at:
//       For 3GHz card
//         -50 dbm port output or below - use triple fork atten
//         above -50 dbm port output below 50 MHz - use AMP
//         above -50 dbm below -15 dbm port output - use AMP
//         above -15 dbm above 50 MHz              - use PA
//         if twotone, use above rules unless the frequency straddles 50 MHz.
//         if the attenuator path is locked, do not use the above rules.
//       For 6GHz card
//         -50 dbm port output or below - use triple fork atten
//         above -50 dbm port output below 500 MHz - use AMP
//         above -50 dbm below -20 dbm port output - use AMP
//         above -20 dbm above 500 MHz              - use PA
//         if twotone, use above rules unless the frequency straddles 50/500 MHz.
//         if the attenuator path is locked, do not use the above rules.
//
// Since the rules above are so arbitrary, the code will not be too pretty.
LWORD pick_std_mode_levels_paths ( RF_GEN_SHORT_STS *conn_sts,
                                   LEVEL_PATH_PAIR (*atten_pair)[RFP_MAX_NUMBER_OF_PATHS+1],
                                   WORD *path, WORD port,
                                   WORD *gen,  FLOAT *port_dbmlevel, DOUBLE *freq )
    {
    LWORD sts = STS_OK;
    RFMP_SRC_GAIN_COMPONENT triple_fork_component = (RFMP_SRC_GAIN_COMPONENT)NO_ENTRY;
    RFMP_SRC_GAIN_COMPONENT pre_comb_component[2];
    SHORT_GEN_TYPE gen_type;
    SHORT_GEN_TYPE rf_type;
    SHORT_GEN_TYPE aux_type;
    FLOAT output_dbmlevel[2];
    WORD hd = get_current_head();
    FLOAT lowlevlim ;
    FLOAT highlevlim;
    DOUBLE pa_switch_freq;

    if ( TRUE == is_6ghz_head_card(hd, port) )
        {
        highlevlim = -20.0;
        lowlevlim  = -50.0;
        pa_switch_freq = 500.0e+6;
        }
    else
        {
        highlevlim = -15.0;
        lowlevlim  = -50.0;
        pa_switch_freq = RFMP_PA_FREQ_LIM;
        }
    
    ////////////////////////////////////////////////////////////// 
    // This 'if' block determines which fork of the triple fork to go through.
    ////////////////////////////////////////////////////////////// 
    if ( ( conn_sts[0] == GEN_SOURCING ) || ( conn_sts[0] == GEN_MEASURING ) )
        {
        // It is onetone
        output_dbmlevel[0] = port_dbmlevel[0] -
                             get_quad_port_src_gain(hd, port, freq[0], sts);
        if ( STS_OK != sts ) return sts;

        gen_type_to_short_type((RFMP_GEN_TYPE)gen[0], port, &gen_type);
        
        // These are true for all standard mode onetone cases
        if ( TYPE_AUX_GEN == gen_type ) pre_comb_component[0]  = PRE_AUX_0_DB;
        else  /* is an rf gen */        pre_comb_component[0]  = PRE_RF_0_DB;

        if ( output_dbmlevel[0] < lowlevlim )
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component  = POST_AUX_NEG_20_DB;
            else  /* is an rf gen */        triple_fork_component  = POST_RF_NEG_20_DB;
            }
        else if ( output_dbmlevel[0] < highlevlim )
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component = POST_AUX_POS_17_DB;
            else  /* is an rf gen */        triple_fork_component = POST_RF_POS_17_DB ;
            }
        else if ( freq[0] < pa_switch_freq )
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component = POST_AUX_POS_17_DB;
            else  /* is an rf gen */        triple_fork_component = POST_RF_POS_17_DB ;
            }
        else // freq is greater than PA min and level > -50 dbm
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component = POST_AUX_POS_17_DB;
            else  /* is an rf gen */        triple_fork_component = POST_RF_POS_30_DB ;
            }
        }
    else  // It is twotone
        {
        output_dbmlevel[0] = port_dbmlevel[0] -
                             get_quad_port_src_gain(hd, port, freq[0], sts);
        if ( STS_OK != sts ) return sts;
        output_dbmlevel[1] = port_dbmlevel[1] -
                             get_quad_port_src_gain(hd, port, freq[1], sts);
        if ( STS_OK != sts ) return sts;

        // Since all the arrays are in order of gens (rf, then aux),
        // we set the first component depending upon the port
        gen_type_to_short_type ( (RFMP_GEN_TYPE)gen[0], port, &rf_type   );
        gen_type_to_short_type ( (RFMP_GEN_TYPE)gen[1], port, &aux_type  );
        pre_comb_component[rf_type ]  = PRE_RF_0_DB;
        pre_comb_component[aux_type]  = PRE_AUX_0_DB;

        if (  ( output_dbmlevel[0] < lowlevlim ) && ( output_dbmlevel[1] < lowlevlim ) )
            {
            // do not use atten path for two tone anymore (not calibrated)
            // always use gain path
            triple_fork_component = POST_RF_POS_17_DB;
            }
        else if (  ( output_dbmlevel[0] < highlevlim ) && ( output_dbmlevel[1] < highlevlim ) )
            {
            triple_fork_component = POST_RF_POS_17_DB ;
            }
        else if ( (freq[0] < pa_switch_freq) || (freq[1] < pa_switch_freq) )
            {
            triple_fork_component = POST_RF_POS_17_DB ;
            }
        // freqs are both greater than PA max
        else  triple_fork_component = POST_RF_POS_30_DB ; 
        }

    ////////////////////////////////////////////////////////////// 
    // Now test the paths to see if we can find a match.
    //////////////////////////////////////////////////////////////
    sts = pick_mode_levels_paths ( conn_sts, atten_pair, path,
                                   triple_fork_component, pre_comb_component );
    return sts;
    }

//-h-LWORD pick_fast_mode_levels_paths ( RF_GEN_SHORT_STS *conn_sts,
// Ok, we have 2 lists of paths, and have to select
// the lowest elements on the list if they are ok.
// This is complicated by the fact that if this is
// a twotone source, the combiner and triple fork items
// need to agree.  This is also complicated by the spec rules, which state:
//     The switching is to be done at:
//       If 3GHz card:
//         S_low = -55 - 8.0*freq(GHz) dbm
//         S_hi  = -20 - 8.0*freq(GHz) dbm
//         PA switch freq = 50MHz
//       Else, if 6GHz card
//         S_low = -50 - 2.0*freq(GHz) dbm
//         S_hi  = -15 - 2.0*freq(GHz) dbm
//         PA switch freq = 500MHz
//       Endif
//         S_low > port output                          - use atten-atten
//         S_low <= port output < S_hi                  - use atten-amp
//         S_hi  <= rf port output (freq >= PA_sw_freq) - use thru-pa
//         S_hi  <= rf port output (freq <  PA_sw_freq) - use thru-amp
//         S_hi  <= aux port output                     - use thru-amp
//         For twotone, subtract combiner 6dB from S_low and S_hi 
//         if twotone, use above rules unless the frequency straddles 50 MHz.
//         Note that in twotone, the triple-fork component must be the same.
//
// Since the rules above are so arbitrary, the code will not be too pretty.
LWORD pick_fast_mode_levels_paths ( RF_GEN_SHORT_STS *conn_sts,
                                    LEVEL_PATH_PAIR (*atten_pair)[RFP_MAX_NUMBER_OF_PATHS+1],
                                    WORD *path, WORD port,
                                    WORD *gen,  FLOAT *port_dbmlevel, DOUBLE *freq )
    {
    LWORD                  sts = STS_OK;
    RFMP_SRC_GAIN_COMPONENT triple_fork_component  = (RFMP_SRC_GAIN_COMPONENT)NO_ENTRY;
    RFMP_SRC_GAIN_COMPONENT pre_comb_component[NUM_RFMP_TONES];
    FLOAT                  S_low[NUM_RFMP_TONES];  // Low  switching point
    FLOAT                  S_hi [NUM_RFMP_TONES];  // High switching point
    FLOAT                  s_low_freq0_level;
    FLOAT                  s_low_slope_ghz  ;
    FLOAT                  s_hi_freq0_level ;
    FLOAT                  s_hi_slope_ghz   ;
    FLOAT                  combiner_gain     = -6.0; // dB
    SHORT_GEN_TYPE         gen_type;
    FLOAT                  output_dbmlevel[2];
    WORD                   hd = get_current_head();
    DOUBLE pa_switch_freq;
    
    if ( TRUE == is_6ghz_head_card(hd, port) )
        {
        s_low_freq0_level = -50.0;
        s_low_slope_ghz   = -2.0/1.0e+9;
        s_hi_freq0_level  = -15.0;
        s_hi_slope_ghz    = -2.0/1.0e+9;
        pa_switch_freq    = 500e+6;
        }
    else
        {
        s_low_freq0_level = -55.0;
        s_low_slope_ghz   = -8.0/1.0e+9;
        s_hi_freq0_level  = -20.0;
        s_hi_slope_ghz    = -8.0/1.0e+9;
        pa_switch_freq    = RFMP_PA_FREQ_LIM;
        }

    ////////////////////////////////////////////////////////////// 
    // This 'if' block determines which path to go through.
    //////////////////////////////////////////////////////////////
    if ( conn_sts[RFMP_TONE_1] == GEN_MEASURING )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_LO_IS_MEASURE );
        return sts;
        }
    else if ( conn_sts[RFMP_TONE_1] == GEN_SOURCING )
        {
        // It is onetone
        output_dbmlevel[0] = port_dbmlevel[0] -
                             get_quad_port_src_gain(hd, port, freq[0], sts);
        if ( STS_OK != sts ) return sts;

        gen_type_to_short_type((RFMP_GEN_TYPE)gen[RFMP_TONE_1] , port, &gen_type);

        // Determine switching levels
        S_low[RFMP_TONE_1] =  s_low_freq0_level + (s_low_slope_ghz * freq[RFMP_TONE_1]);
        S_hi [RFMP_TONE_1] =  s_hi_freq0_level  + (s_hi_slope_ghz  * freq[RFMP_TONE_1]);
            
        if ( output_dbmlevel[RFMP_TONE_1] < S_low[RFMP_TONE_1] )
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component  = POST_AUX_NEG_20_DB;
            else  /* is an rf gen */        triple_fork_component  = POST_RF_NEG_20_DB;
            if ( TYPE_AUX_GEN == gen_type ) pre_comb_component[RFMP_TONE_1]  = PRE_AUX_NEG_20_DB;
            else  /* is an rf gen */        pre_comb_component[RFMP_TONE_1]  = PRE_RF_NEG_20_DB;
            }
        else if ( output_dbmlevel[RFMP_TONE_1] < S_hi[RFMP_TONE_1] )
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component  = POST_AUX_POS_17_DB;
            else  /* is an rf gen */        triple_fork_component  = POST_RF_POS_17_DB ;
            if ( TYPE_AUX_GEN == gen_type ) pre_comb_component[RFMP_TONE_1]  = PRE_AUX_NEG_20_DB;
            else  /* is an rf gen */        pre_comb_component[RFMP_TONE_1]  = PRE_RF_NEG_20_DB;
            }
        else if ( freq[RFMP_TONE_1] < pa_switch_freq )
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component  = POST_AUX_POS_17_DB;
            else  /* is an rf gen */        triple_fork_component  = POST_RF_POS_17_DB ;
            if ( TYPE_AUX_GEN == gen_type ) pre_comb_component[RFMP_TONE_1]  = PRE_AUX_0_DB;
            else  /* is an rf gen */        pre_comb_component[RFMP_TONE_1]  = PRE_RF_0_DB;
            }
        else // freq is greater than PA min and level >= S_hi[RFMP_TONE_1]
            {
            if ( TYPE_AUX_GEN == gen_type ) triple_fork_component  = POST_AUX_POS_17_DB;
            else  /* is an rf gen */        triple_fork_component  = POST_RF_POS_30_DB ;
            if ( TYPE_AUX_GEN == gen_type ) pre_comb_component[RFMP_TONE_1]  = PRE_AUX_0_DB;
            else  /* is an rf gen */        pre_comb_component[RFMP_TONE_1]  = PRE_RF_0_DB;
            }
        }
    else  // It is twotone
        {
        output_dbmlevel[0] = port_dbmlevel[0] -
                             get_quad_port_src_gain(hd, port, freq[0], sts);
        if ( STS_OK != sts ) return sts;
        output_dbmlevel[1] = port_dbmlevel[1] -
                             get_quad_port_src_gain(hd, port, freq[1], sts);
        if ( STS_OK != sts ) return sts;

        // Determine switching levels
        S_low[RFMP_TONE_1] =  s_low_freq0_level + (s_low_slope_ghz * freq[RFMP_TONE_1]) + combiner_gain;
        S_hi [RFMP_TONE_1] =  s_hi_freq0_level  + (s_hi_slope_ghz  * freq[RFMP_TONE_1]) + combiner_gain;
        S_low[RFMP_TONE_2] =  s_low_freq0_level + (s_low_slope_ghz * freq[RFMP_TONE_2]) + combiner_gain;
        S_hi [RFMP_TONE_2] =  s_hi_freq0_level  + (s_hi_slope_ghz  * freq[RFMP_TONE_2]) + combiner_gain;

        if (  ( output_dbmlevel[RFMP_TONE_1] < S_low[RFMP_TONE_1] ) &&
              ( output_dbmlevel[RFMP_TONE_2] < S_low[RFMP_TONE_2] ) )
            {
            triple_fork_component             = POST_RF_NEG_20_DB;
            pre_comb_component[TYPE_RF_GEN ]  = PRE_RF_NEG_20_DB;
            pre_comb_component[TYPE_AUX_GEN]  = PRE_AUX_NEG_20_DB;
            }
        else if (  ( output_dbmlevel[RFMP_TONE_1] < S_hi[RFMP_TONE_1] ) &&
                   ( output_dbmlevel[RFMP_TONE_2] < S_hi[RFMP_TONE_2] ) )
            {
            triple_fork_component             = POST_RF_POS_17_DB ;
            pre_comb_component[TYPE_RF_GEN ]  = PRE_RF_NEG_20_DB;
            pre_comb_component[TYPE_AUX_GEN]  = PRE_AUX_NEG_20_DB;
            }
        else if ( (freq[RFMP_TONE_1] < pa_switch_freq) ||
                  (freq[RFMP_TONE_2] < pa_switch_freq) )
            {
            triple_fork_component             = POST_RF_POS_17_DB ;
            pre_comb_component[TYPE_RF_GEN ]  = PRE_RF_0_DB;
            pre_comb_component[TYPE_AUX_GEN]  = PRE_AUX_0_DB;
            }
        // freqs are both greater than PA max
        else
            {
            triple_fork_component             = POST_RF_POS_30_DB ; 
            pre_comb_component[TYPE_RF_GEN ]  = PRE_RF_0_DB;
            pre_comb_component[TYPE_AUX_GEN]  = PRE_AUX_0_DB;
            }
        }

    ////////////////////////////////////////////////////////////// 
    // Now test the paths to see if we can find a match.
    ////////////////////////////////////////////////////////////// 
    sts = pick_mode_levels_paths ( conn_sts, atten_pair, path,
                                   triple_fork_component, pre_comb_component );
    return sts;
    }


/*-h- LWORD LEVELS_FREQ_OBJECT::disconnect_mod ( WORD port, RFMP_CONNECT_TYPE type, CONNECT_OBJECT *conn_obj, TH_MANAGER *th ) 
 * 
 *       port      - port to disconnect
 *       type      - type of connection to disconnect
 *       *conn_obj - The connection state object
 *       *th       - The testhead manager.
 *
 *  This routine disconnects the modulation connections on the port specified
 */
LWORD LEVELS_FREQ_OBJECT::disconnect_mod ( WORD port, RFMP_CONNECT_TYPE type,
                                  CONNECT_OBJECT *conn_obj, TH_MANAGER *th )
    {
    LWORD sts = STS_OK;
    WORD  gen_set;
    RF_GEN_SHORT_STS conn_sts;
    WORD gen;
    RFP_MODULATION_TYPES mod_typ;
        
    gen_set = conn_obj->get_port_gen_assignment ( port );
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        // If the generator is in the generator set
        if ( (GEN_BIT(gen) & gen_set) )
            {
            conn_sts = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                     conn_obj->get_port_state(port) );
            if ( ((type == RFMP_SRC_AND_MEAS) || (type == RFMP_SOURCE)) &&
                 ((conn_sts == GEN_SOURCING) || (conn_sts == GEN_SOURCING_TT)) )
                {
                if ( STS_OK == sts )
                    {
                    mod_typ = m_rf_gen[gen].get_mod_type();
                    sts = ltx_only_set_modulation_input ( (RFMP_GEN_TYPE)gen,
                                                          NO_MOD_INPUT, th );
                    if (STS_OK == sts) sts = th->reset_modulation_input( mod_typ );
                    }
                }
            }
        }
    return sts;
    }

/*-h- LWORD LEVELS_FREQ_OBJECT::set_src_phase(CONNECT_OBJECT *conn_obj, WORD port, SHORT_GEN_TYPE gen_type, FLOAT phase_rad
) 
 * 
 *       *conn_obj - The connect object
 *       port      - The port number
 *       gen_type  - The type of generator
 *       phase_rad - The phase in radians to set
 *
 *  This sets the generator phase in relation to the reference frequency
 */
LWORD LEVELS_FREQ_OBJECT::set_src_phase(CONNECT_OBJECT *conn_obj, WORD port,
                                        SHORT_GEN_TYPE gen_type, FLOAT phase_rad)
    {
    LWORD            sts = STS_OK;
    WORD             gen_set;
    WORD             gen;
    RF_GEN_SHORT_STS conn_sts_local;
    SHORT_GEN_TYPE   lcl_gen_type;
    FLOAT settle_time = 0.0;
    BOOL  found_a_gen = FALSE;
    LWORD err_num;

    gen_set = conn_obj->get_port_gen_assignment ( port );
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) )
             {
             gen_type_to_short_type((RFMP_GEN_TYPE)gen, port, &lcl_gen_type);

             if ( ( (TYPE_ANY_RF_GEN == gen_type)       || (gen_type == lcl_gen_type) ) &&
                  ( (GEN_SOURCING    == conn_sts_local) || (GEN_SOURCING_TT == conn_sts_local) ) )
                 {
                 found_a_gen = TRUE;
                 m_rf_gen[gen].set_next_phase_rad(port,phase_rad);
                 
                 if ( STS_OK == sts ) sts = m_rf_gen[gen].set_gen_to_next(&settle_time, FALSE);
                 reset_time_to_settle( settle_time );
                 }
            }
        }

    if (FALSE == found_a_gen)
        {
        if      (TYPE_RF_GEN  == gen_type)   err_num = RFMP_RF_GEN_IS_NOT_CONNECTED ;
        else if (TYPE_AUX_GEN == gen_type)   err_num = RFMP_AUX_GEN_IS_NOT_CONNECTED ;
        else                                 err_num = RFMP_GEN_IS_NOT_CONNECTED;
        sts_fail ( &sts, __FILE__, __LINE__, err_num );
        }
    return sts;
    }


LWORD LEVELS_FREQ_OBJECT::set_port_gate_off ( WORD port, RFMP_CONNECT_TYPE type,
                                              CONNECT_OBJECT *conn_obj )
    {
    LWORD sts = STS_OK;
    WORD  gen_set;
    RF_GEN_SHORT_STS conn_sts;
    BOOL             gate_off_this_gen;
    
    gen_set = conn_obj->get_port_gen_assignment ( port );
    for ( WORD gen = 0; gen < NUM_RFMP_GEN_PATHS; gen++ )
        {
        // If the generator is in the generator set
        if ( (GEN_BIT(gen) & gen_set) )
            {
            conn_sts = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                     conn_obj->get_port_state(port) );

            // If the generator type agrees with the passed in connect type,
            // carry out the gating command.
            if ( ((type == RFMP_SRC_AND_MEAS) || (type == RFMP_MEASURE)) &&
                 (conn_sts == GEN_MEASURING) )
                {
                gate_off_this_gen = TRUE;
                }
            else if ( ((type == RFMP_SRC_AND_MEAS) || (type == RFMP_SOURCE)) &&
                      ((conn_sts == GEN_SOURCING) || (conn_sts == GEN_SOURCING_TT)) )
                {
                gate_off_this_gen = TRUE;
                }
            else gate_off_this_gen = FALSE;

            if ( gate_off_this_gen )
                {
                m_ext_att[gen].set_next_gate_off(port);
                m_ext_att[gen].set_ext_atten_to_next_gate();
                }
            }
        }
    return sts;
    }

/*-h- LWORD LEVELS_FREQ_OBJECT::standard_mode(CONNECT_OBJECT *conn_obj, WORD port, RFMP_VOLTS_DBM units, BOOL use_maxl1, BOOL use_maxl2, FLOAT maxl1, FLOAT maxl2, BOOL use_freq1, BOOL use_freq2, DOUBLE freqf1, DOUBLE freqf2) 
 * 
 *       *conn_obj - The connect object
 *       port      - The port number
 *       units     - The units (dbm/volts) on input levels
 *       use_maxl1 - Should we pay attention to maxl1
 *       use_maxl2 -  "                      "  maxl2
 *       maxl1     - The max first  tone level (if specified)
 *       maxl2     - The max second tone level (if specified)
 *       use_freq1 - Should we pay attention to freq1
 *       use_freq2 -  "                      "  freq2
 *       freqf1    - The first tone frequency
 *       freqf2    - The second tone frequency
 *
 *   This function essentially has two purposes.
 *       1) It sets the generator(s) to standard mode
 *       2) If the max/min levels are specified, it determines which
 *          attenuator paths to set and locks them down.
 */
LWORD  LEVELS_FREQ_OBJECT::standard_mode(CONNECT_OBJECT *conn_obj, 
                                 WORD port, RFMP_VOLTS_DBM units,
                                 BOOL use_maxl1, BOOL use_maxl2, FLOAT maxl1, FLOAT maxl2,
                                 BOOL use_freq1, BOOL use_freq2, DOUBLE freqf1, DOUBLE freqf2)
    {
    LWORD            sts = STS_OK;
    WORD             gen_set;

    // local stuff per gen loop
    WORD             gen;
    DOUBLE           freq_loc;
    FLOAT            port_dbmlevel = 0.0;
    RF_GEN_SHORT_STS conn_sts_local;
    BOOL             lock_path_loc = FALSE;

    // Count-indexed vars
    WORD             count = 0;
    WORD             gensave     [2];
    DOUBLE           freq        [2];
    BOOL             lock_path   [2];
    FLOAT            port_level  [2];
    WORD             path        [2] = { NO_ENTRY, NO_ENTRY };
    RF_GEN_SHORT_STS conn_sts    [2];
    LEVEL_PATH_PAIR  atten_pairs [2][RFP_MAX_NUMBER_OF_PATHS+1] = {};
    FLOAT settle_time = 0.0;
    
    gen_set = conn_obj->get_port_gen_assignment ( port );
    
    // Get the frequency, port_level, and generator arrays
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) &&
             ( (GEN_SOURCING    == conn_sts_local) ||
               (GEN_SOURCING_TT == conn_sts_local) ) )
            {
            // Unlock the attenuator path unconditionally.  After the levels are
            // adjusted, we have the option of relocking it.  Also, gate the
            // atten path off.
            m_ext_att[gen].set_next_gate_off(port);
            m_ext_att[gen].set_next_atten_path_locked( port, FALSE );
            m_ext_att[gen].set_ext_atten_to_next();
            
            // Set the next state to standard mode and set it after the port is gated off
            m_rf_gen[gen].set_next_to_mode(RFMP_STANDARD_MODE);
            if ( STS_OK == sts ) sts = m_rf_gen[gen].set_gen_to_next(&settle_time, FALSE );
            reset_time_to_settle(settle_time);
            
            // The following line will set the frequency at the standard mode limit
            // to the maximum frequency of the instrument if none is specified
            if ( (0 == count) && (use_freq1) )  freq_loc = freqf1;
            else                                freq_loc = m_rf_gen[gen].get_frequency();

            if ( (1 == count) && (use_freq2) )  freq_loc = freqf2;
            else                                freq_loc = m_rf_gen[gen].get_frequency();

            // get the port dbmlevel for ranging and the lock status
            if ( use_maxl2 && (! use_maxl1) )  { sts = RFMP_BAD_COMMAND; }
            else if ( use_maxl1 && ( 0 == count ) && ( STS_OK == sts ) )
                {
                any_level_units_to_dbm ( units, maxl1, &port_dbmlevel );
                lock_path_loc = TRUE;
                }
            else if ( use_maxl2 && ( 1 == count ) && ( STS_OK == sts ) )
                {  
                any_level_units_to_dbm ( units, maxl2, &port_dbmlevel );
                lock_path_loc = TRUE;
                }
            else if ( (! use_maxl1) && ( 0 == count ) && ( STS_OK == sts ) )
                {  // If optional maxl1 arg not provided
                port_dbmlevel = m_ext_att[gen].get_current_port_dbm();  // does not matter
                lock_path_loc = FALSE;
                }
            else if ( (! use_maxl2) && ( 1 == count ) && ( STS_OK == sts ) )
                {  // If optional maxl2 arg not provided
                port_dbmlevel = m_ext_att[gen].get_current_port_dbm();  // does not matter
                lock_path_loc = FALSE;
                }
            else  { sts = RFMP_BAD_COMMAND; }

            // Unlock the attenuator path unconditionally.  After the levels are
            // adjusted, we have the option of relocking it.
            m_ext_att[gen].set_next_atten_path_locked( port, FALSE );

            // Find the list of level path combinations
            if ( STS_OK == sts )
                {
                sts = m_ext_att[gen].get_level_path_combos ( port, freq_loc, 
                            port_dbmlevel, conn_sts_local, 
                            RFMP_STANDARD_MODE, atten_pairs[count] );
                }

            // Save things we want to save
            gensave     [count] = gen;
            conn_sts    [count] = conn_sts_local; 
            port_level  [count] = port_dbmlevel;
            freq        [count] = freq_loc;
            lock_path   [count] = lock_path_loc;

            // Increment the master counter
            count++;
            }
        }

    // Pick the paths that will work for this mode, level, tones.
    if ( STS_OK == sts )
        {
        sts = pick_std_mode_levels_paths ( conn_sts, &atten_pairs[0], path, port,
                                           gensave, port_level, freq );
        }
    
    if ( STS_OK == sts )
        {        
        // Set the attenuators.  The gen is set above.
        for ( WORD i = 0; i < count; i++ )
            {
            m_ext_att[gensave[i]].set_next_atten ( port, path[i], conn_sts[i],
                                                   lock_path[i], port_level[i], freq[i] );
            if ( STS_OK == sts ) sts = m_ext_att[gensave[i]].set_ext_atten_to_next();

            DEBUG_( printf ( "Gen %d set to STANDARD RANGE on port %d, path %d for portlevel %f\n", gensave[i], port, path[i], port_level[i] ) );
            }
        }

    return sts;
    }


/*-h- LWORD LEVELS_FREQ_OBJECT::src_lev_freq(RFMP_CALFACTORS *cal_obj, CONNECT_OBJECT *conn_obj, WORD port, RFMP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2) 
 * 
 *       *cal_obj      - The calfactor object
 *       *conn_obj     - The connect object
 *       port          - The port number
 *       units         - The units (dbm/volts) on input levels
 *       use_fl2       - Unnecessary arg
 *       use_f2_offset - If there is a second tone, is the second frequency
 *                       (freqf2) a frequency offset from freqf1, or a specified
 *                       frequency.
 *       level_l1      - The level of the first  tone
 *       level_l2      - The level of the second tone
 *       freqf1        - The frequency of the first  tone
 *       freqf2        - The frequency of the second tone if there is one.
 *
 *  This function sets the level and frequency of the rf generators regardless
 *  of the current generator mode.
 */
LWORD  LEVELS_FREQ_OBJECT::src_lev_freq(RFMP_CALFACTORS *cal_obj, CONNECT_OBJECT *conn_obj,
                                        WORD port, WORD cal_port,
                                        RFMP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
                                        FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2)

    {
    LWORD sts = STS_OK;
    WORD count = 0;
    WORD  gen_set;
    WORD  gen;
    WORD  gen_arr[2];
    DOUBLE freq[2];
    RF_GEN_SHORT_STS conn_sts_local;
    BOOL             lock_path[2];
    BOOL  is_twotone = FALSE;
    RFMP_RANGE_MODE range_mode[2];
    WORD  i;
    
    use_fl2 = TRUE;  // Keep compiler happy
    gen_set = conn_obj->get_port_gen_assignment ( port );

    // Get the frequency arrays
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) &&
             ( (GEN_SOURCING    == conn_sts_local) ||
               (GEN_SOURCING_TT == conn_sts_local) ) )
            {
            // Determine if this is a twotone
            if ( GEN_SOURCING_TT == conn_sts_local ) is_twotone = TRUE;

            // Gate off the atten path
            m_ext_att[gen].set_next_gate_off(port);
            m_ext_att[gen].set_ext_atten_to_next_gate();

            lock_path[count] = m_ext_att[gen].get_current_atten_path_locked();
            // If the frequency input is an offset, 
            if ( 0 == count )  freq[count] = freqf1;
            else  // this is the second tone
                {
                if ( use_f2_offset )  freq[count] = freqf1 + freqf2;
                else  freq[count] = freqf2;
                }

            // Save the gen number and range mode 
            gen_arr[count]    = gen;  
            range_mode[count] = m_rf_gen[gen].get_range_mode();
            count++;
            }
        }

    // If it is twotone, check that the range modes match
    if ( (is_twotone) && ( range_mode[0] != range_mode[1] ) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_GENS_HAVE_DIFFERENT_MODES );
        return sts;
        }

    // Now that we have the gen_levels and frequencies, set everything
    if ( STS_OK == sts )
        {
        sts = set_level_and_freq( cal_obj, conn_obj, port, cal_port, range_mode[0],
                                  TRUE, is_twotone, units, level_l1, level_l2,
                                  freq[0], freq[1], lock_path[0], lock_path[1] );
        }

    // Now that the gen is at a safe level, gate stuff on
    if ( STS_OK == sts )
        {
        for ( i = 0; i < count; i++ )
            {
            m_ext_att[ gen_arr[i] ].set_next_gate_on(port);
            m_ext_att[ gen_arr[i] ].set_ext_atten_to_next_gate();
            }
        }

    return sts;
    }

/*-h- LWORD LEVELS_FREQ_OBJECT::fast_mode(CONNECT_OBJECT *conn_obj, BOOL l1_spec, BOOL l2_spec, WORD port, RFMP_RANGE_MODE mode, FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 ) 
 * 
 *       *cal_obj  - The calfactors object
 *       *conn_obj - The connect object
 *       l1_spec   - Is the first  tone level specified?
 *       l2_spec   - Is the second tone level specified?
 *       port      - The port
 *       mode      - The mode of fast mode
 *       maxl1     - The max fast mode level of the first  tone
 *       maxl2     - The max fast mode level of the second tone
 *       minl1     - The min fast mode level of the first  tone
 *       minl2     - The min fast mode level of the second tone
 *
 *  This function basically :
 *      1) Sets the generator(s) to fast mode.
 *      2) Someday...
 */
LWORD  LEVELS_FREQ_OBJECT::fast_mode(CONNECT_OBJECT *conn_obj,
                   BOOL l1_spec, BOOL l2_spec, WORD port, RFMP_RANGE_MODE mode, 
                   FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 )
    {
    LWORD            sts = STS_OK;
    WORD             gen_set;
    WORD             gen;
    RF_GEN_SHORT_STS conn_sts_local;
    WORD             count = 0;
    FLOAT            max_level;
    FLOAT            allowable_level_diff = 100.0; // dB
    FLOAT            settle_time = 0;
    
    // Test to see if the levels specified are within the 100dB range
    if ( l2_spec && (! l1_spec) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_COMMAND );
        }
    if ( (STS_OK == sts) && l1_spec )
        {
        if ( minl1 >= maxl1 )
            { sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_FAST_MODE_LEVEL_VALUE );}
        else if ( (maxl1 - minl1) > allowable_level_diff )
            { sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_FAST_MODE_LEVEL_RANGE );}
        }
    if ( (STS_OK == sts) && l2_spec )
        {
        if ( minl2 >= maxl2 )
            { sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_FAST_MODE_LEVEL_VALUE );}
        else if ( (maxl2 - minl2) > allowable_level_diff )
            { sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_FAST_MODE_LEVEL_RANGE );}
        }
    if ( STS_OK != sts ) return sts;

    // Get on with it already!!!
    gen_set = conn_obj->get_port_gen_assignment ( port );
    
    // Get the frequency, port_level, and generator arrays
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) &&
             ( (GEN_SOURCING    == conn_sts_local) ||
               (GEN_SOURCING_TT == conn_sts_local) ) )
            {
            // Unlock the attenuator path unconditionally.  After the levels are
            // adjusted, we have the option of relocking it.  Also, gate the
            // atten path off.
            m_ext_att[gen].set_next_gate_off(port);
            m_ext_att[gen].set_next_atten_path_locked( port, FALSE );
            m_ext_att[gen].set_ext_atten_to_next();

            // Set the next state to the fast range max level.
            max_level = m_rf_gen[gen].get_max_dbmlevel();
            m_rf_gen[gen].set_next_level(max_level);
            m_rf_gen[gen].set_next_to_mode(mode);  // Which fast mode?
            m_rf_gen[gen].set_gen_to_next(&settle_time, FALSE);
            reset_time_to_settle(settle_time);

            count++;
            }
        }
           
    return sts;
    }


// This function sets the level and frequency.  It does not
// gate the connection on or off, nor does it delay.
LWORD  LEVELS_FREQ_OBJECT::set_level_and_freq(RFMP_CALFACTORS *cal_obj, CONNECT_OBJECT *conn_obj,
                                              WORD port, WORD cal_port, RFMP_RANGE_MODE mode,
                                              BOOL use_fl1, BOOL use_fl2, RFMP_VOLTS_DBM units,
                                              FLOAT level1, FLOAT level2, DOUBLE freq1, DOUBLE freq2,
                                              BOOL lock_path1, BOOL lock_path2 )
    {
    LWORD sts = STS_OK;
    FLOAT port_dbmlevel;
    FLOAT port_level[2];
    FLOAT gen_dbmlevel[2];
    FLOAT gen_max_dbmlevel[2];
    FLOAT gen_min_dbmlevel[2];
    WORD  gen_set;
    WORD  gen;
    WORD  gensave[2];
    RF_GENERATOR *genptr[2];
    DOUBLE freq[2];
    BOOL   lock_path[2];
    WORD   path[2] = { NO_ENTRY, NO_ENTRY };
    RF_GEN_SHORT_STS conn_sts[2];
    RF_GEN_SHORT_STS conn_sts_local;
    LEVEL_PATH_PAIR  atten_pairs[2][RFP_MAX_NUMBER_OF_PATHS+1] = {};
    FLOAT settle_time = 0.0           ;

    freq[0] = freq1;
    freq[1] = freq2;
    lock_path[0] = lock_path1;
    lock_path[1] = lock_path2;
    
    
    gen_set = conn_obj->get_port_gen_assignment ( port );
    if ( gen_set == 0 )    return ( RFMP_PORT_NOT_CONNECTED );

    WORD count = 0;

    // Get the frequency, port_level, and generator arrays
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) &&
             ( (GEN_SOURCING    == conn_sts_local) ||
               (GEN_SOURCING_TT == conn_sts_local) ) )
            {
            gen_max_dbmlevel[count] = m_rf_gen[gen].get_max_dbmlevel();
            gen_min_dbmlevel[count] = m_rf_gen[gen].get_min_dbmlevel();
            gensave[count] = gen;
            genptr[count]  = &(m_rf_gen[gen]);
            conn_sts[count] = conn_sts_local;

            if ( (use_fl1) && ( 0 == count ) && ( STS_OK == sts ) )
                {
                sts = any_level_units_to_dbm ( units, level1, &port_dbmlevel );
                }
            else if ( use_fl2 && ( 1 == count ) && ( STS_OK == sts ) )
                {
                sts = any_level_units_to_dbm ( units, level2, &port_dbmlevel );
                }
            else if ( (! use_fl1) && ( 0 == count ) && ( STS_OK == sts ) )
                {
                // If optional maxl1 arg not provided
                port_dbmlevel = m_ext_att[gen].get_max_portlevel(
                    cal_obj, port, cal_port, freq[count], conn_sts_local,
                    mode, gen_max_dbmlevel[count] );
                }
            else if ( (! use_fl2) && ( 1 == count ) && ( STS_OK == sts ) )
                {
                // If optional maxl2 arg not provided
                port_dbmlevel = m_ext_att[gen].get_max_portlevel(
                    cal_obj, port, cal_port, freq[count], conn_sts_local,
                    mode, gen_max_dbmlevel[count] );
                }
            else  { port_dbmlevel = -99.0; sts = RFMP_BAD_COMMAND; }

            port_level[count] = port_dbmlevel;
            if ( STS_OK == sts )
                {
                sts = m_ext_att[gen].get_level_path_combos ( port, freq[count], 
                                                             port_dbmlevel, conn_sts[count], 
                                                             mode, atten_pairs[count] );
                }
            count++;
            }
        }

    // Get the gen_dbmlevel and atten/amp path from the atten_pairs
    if ( STS_OK == sts )
        {
        if ( RFMP_STANDARD_MODE == mode )
            {
            sts = pick_std_mode_levels_paths ( conn_sts, &atten_pairs[0], path, port,
                                               gensave, port_level, freq );
            }
        else if ( (RFMP_FAST_CW_IQ_ATT == mode) ||
                  (RFMP_FAST_IQ_MOD    == mode) ||
                  (RFMP_FAST_WB_AM     == mode) )
            {
            sts = pick_fast_mode_levels_paths ( conn_sts, &atten_pairs[0], path,
                                                port, 
                                                gensave,  port_level, freq );
            }
        }
    if ( STS_OK != sts ) return sts;

    // Now get the generator levels from the selected paths
    sts = get_gen_output_levels (  port, cal_port, cal_obj, genptr,
                                   conn_sts, path, mode,
                                   port_level, freq, gen_dbmlevel );
    if ( STS_OK != sts ) return sts;
    
    // Set the rf gens and attenuators
    for ( WORD i = 0; i < count; i++ )
        {
        m_rf_gen[gensave[i]].set_next_level_freq( gen_dbmlevel[i], freq[i] );
        if ( STS_OK == sts ) sts =
                                 m_rf_gen[gensave[i]].set_gen_to_next(&settle_time, FALSE);
        reset_time_to_settle( settle_time );  


        m_ext_att[gensave[i]].set_next_atten ( port, path[i], conn_sts[i],
                                               lock_path[i], port_level[i], freq[i] );
        if ( STS_OK == sts ) sts = m_ext_att[gensave[i]].set_ext_atten_to_next();

        DEBUG_( printf ( "Gen %d on port %d on path %d to dbmlevel %f, freq %f, for port dbmlevel %f\n", gensave[i], port, path[i],gen_dbmlevel[i], freq[i], port_level[i] ); )
        }

    return sts;
    }


LWORD LEVELS_FREQ_OBJECT::ltx_only_set_src_path ( 
    CONNECT_OBJECT *conn_obj, WORD port, WORD gen_type, WORD path )
    {
    LWORD sts = STS_OK;
    WORD  gen_set;
    WORD  gen;
    RF_GEN_SHORT_STS conn_sts_local;
    INT first, last;
    FLOAT  port_dbm;
    DOUBLE port_freq;
    SHORT_GEN_TYPE gen_type_out;

    gen_set = conn_obj->get_port_gen_assignment ( port );
    
    // Get the generator number
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        // If it is not the correct gen type, skip it
        gen_type_to_short_type((RFMP_GEN_TYPE)gen, port, &gen_type_out);
        if ( (SHORT_GEN_TYPE)gen_type != gen_type_out ) continue;
             
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) &&
             ( (GEN_SOURCING    == conn_sts_local) ||
               (GEN_SOURCING_TT == conn_sts_local) ) )
            {
            // Check the path.  This specifies rf or aux
            get_first_and_last_path_index (
                conn_sts_local, (RFMP_GEN_TYPE)gen, port, &first, &last );
            if ( ( path >= first ) && ( path <= last ) )
                {
                port_dbm  = m_ext_att[gen].get_current_port_dbm();
                port_freq = m_ext_att[gen].get_current_port_freq();
                
                // Get these into the external attenuator and lock them in
                m_ext_att[gen].set_next_atten ( port, path, conn_sts_local,
                                                FALSE, port_dbm, port_freq );
                m_ext_att[gen].set_ext_atten_to_next();
                }
            else  sts = RFMP_INVALID_ATTEN_PATH_SPECIFIED;
            }
        }

    return sts;
    }


/*-h- LWORD LEVELS_FREQ_OBJECT::set_measure ( WORD port, FLOAT port_dbmlevel, DOUBLE if_freq, DOUBLE freq, RFMP_MEASURE_PATHS meas_path ) 
 * 
 *       port          - The port the measure is connected on
 *       port_dbmlevel - The max level coming out of the dut
 *       lo_freq       - The frequency of the local oscillator
 *       freq          - The frequency expected port input
 *       meas_path     - The measure path to set
 *
 *  This function sets up a measurement attenuator path and local oscillator.
 */
LWORD LEVELS_FREQ_OBJECT::set_measure ( WORD port, FLOAT port_dbmlevel,
                                        DOUBLE lo_freq, DOUBLE freq, RFMP_MEASURE_PATHS meas_path )
    {
    LWORD                 sts = STS_OK;
    RFMP_GEN_TYPE         gen_type = RFMP_LOCAL_OSC;
    RF_GEN_SHORT_STS      conn_sts = GEN_MEASURING;
    FLOAT                 settle_time = 0;
    RFMP_GEN_PATH_TYPE    gen_path = local_osc_path(port);
    FLOAT                 new_lo_lvl, lo_lvl;
    
    // First check the dbmlevel
    if ( RFMP_MAX_MEASURE_INPUT_DB < port_dbmlevel )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEASURE_HI_ULTIMATE_LVL);
        }
       
    // Now set the next LO freq, level, and hardware setting
    lo_lvl     = m_rf_gen[gen_type].get_level();
    new_lo_lvl = get_lo_level(port, freq, m_rf_gen[gen_type].get_max_freq());
    
    m_rf_gen[gen_type].set_next_frequency ( lo_freq );
    m_rf_gen[gen_type].set_next_level ( new_lo_lvl );
    m_ext_att[gen_path].set_next_atten ( port, meas_path, conn_sts,
                                         TRUE, port_dbmlevel, freq );

    // Try not to damage the mixer.
    // If the LO level increases, make sure the hardware is set first to handle it.
    if (new_lo_lvl > lo_lvl)
        {
        if ( STS_OK == sts ) sts = m_ext_att[gen_path].set_ext_atten_to_next();
        if ( STS_OK == sts ) sts = m_rf_gen[gen_type].set_gen_to_next( &settle_time, FALSE );
        rfmp_internal_wait (settle_time); 
        }
    else
        // Else, set the LO level down and settle it before the hardware is set
        {
        if ( STS_OK == sts ) sts = m_rf_gen[gen_type].set_gen_to_next( &settle_time, FALSE );
        rfmp_internal_wait (settle_time); 
        if ( STS_OK == sts ) sts = m_ext_att[gen_path].set_ext_atten_to_next();
        }

    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::set_wbif_meas ( RFMP_CALFACTORS *cal_obj, RFMP_MEASURE_OBJECT *meas_obj,
                                          WORD port, WORD cal_port, WBIF_IF_SPEC spec, DOUBLE mix_freq, 
                                          RFMP_VOLTS_DBM units, FLOAT level, DOUBLE freq, 
                                          RFMP_ATTEN_PATH_MODE mode )
    {
    LWORD                 sts = STS_OK;
    FLOAT                 port_dbmlevel;
    RFMP_GEN_TYPE           gen_type  = RFMP_LOCAL_OSC;
    RFMP_CONN_MEAS_OPTIONS meas_type = MEAS_SCALAR;
    DOUBLE                lo_freq;
    RFMP_MEASURE_PATHS     meas_path;
    RF_GEN_SHORT_STS      conn_sts = GEN_MEASURING;
    INT                   first, last;
    RFMP_WBIF_OUTPUT_OPTS      opt = RFMP_WBIF_OUTPUT;
    WORD                  hd = get_current_head();
    FLOAT                 meas_calfactor;
    FLOAT                 settle_time = 0;
    RFMP_GEN_PATH_TYPE    gen_path = local_osc_path(port);
    FLOAT                 new_lo_lvl, lo_lvl;
        
    // Need to set up the local oscillator to the appropriate frequency and the
    // attenuators to the right path
        
    // First convert level to dbm
    if ( STS_OK == sts ) sts = any_level_units_to_dbm ( units, level, &port_dbmlevel );
    if ( RFMP_MAX_MEASURE_INPUT_DB < port_dbmlevel ) sts = RFMP_MEASURE_HI_ULTIMATE_LVL;
       
    // Get the frequency to set the LO to.
    if ( LO_SPEC == spec ) lo_freq = mix_freq;             // mix_freq is the LO freq
    else  get_lo_offset_freq ( freq, mix_freq, &lo_freq ); // mix_freq is the IF freq

    // Search through the global tables to find the measure path
    get_first_and_last_meas_path_index ( conn_sts, &first, &last, mode, opt, meas_type );
    get_atten_measure_path ( hd, port, first, last,
                             port_dbmlevel, freq, &meas_path );

    // Now set the next LO freq, level, and hardware setting
    lo_lvl     = m_rf_gen[gen_type].get_level();
    new_lo_lvl = get_lo_level(port, freq, m_rf_gen[gen_type].get_max_freq());
    
    m_rf_gen[gen_type].set_next_frequency ( lo_freq );
    m_rf_gen[gen_type].set_next_level ( new_lo_lvl );
    m_ext_att[gen_path].set_next_atten ( port, meas_path, conn_sts,
                                         FALSE, port_dbmlevel, freq );
    // Try not to damage the mixer.
    // If the LO level increases, make sure the hardware is set first to handle it.
    if (new_lo_lvl > lo_lvl)
        {
        if ( STS_OK == sts ) sts = m_ext_att[gen_path].set_ext_atten_to_next();
        if ( STS_OK == sts ) sts = m_rf_gen[gen_type].set_gen_to_next( &settle_time, FALSE );
        rfmp_internal_wait (settle_time); 
        }
    else
        // Else, set the LO level down and settle it before the hardware is set
        {
        if ( STS_OK == sts ) sts = m_rf_gen[gen_type].set_gen_to_next( &settle_time, FALSE );
        rfmp_internal_wait (settle_time); 
        if ( STS_OK == sts ) sts = m_ext_att[gen_path].set_ext_atten_to_next();
        }

    // Now set the parameters on the measure object so it can check
    // to make sure the measure agrees with the setup and update the
    // calfactor.  This calfactor is not applied to the measurement,
    // since it is an offboard measurement, but the calfactor is stored
    // in the measure object.
    if ( STS_OK == sts ) sts = cal_obj->get_measure_cal ( hd,
                              cal_port, meas_path, freq, mix_freq, &meas_calfactor );
    meas_obj->update_measure_calfactor ( rfmp_dig_map(hd,port), meas_calfactor );
    meas_obj->update_measure_path      ( meas_path );
    
    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::ltx_only_set_measure_path ( RFMP_MEASURE_OBJECT *meas_obj,
                                                      CONNECT_OBJECT *conn_obj, WORD port, WORD path )
    {
    LWORD sts = STS_OK;
    WORD  gen_set;
    WORD  gen = RFMP_LOCAL_OSC;
    RF_GEN_SHORT_STS conn_sts_local;
    INT first, last;
    FLOAT  port_dbm;
    DOUBLE port_freq;
    RFMP_GEN_PATH_TYPE    gen_path = local_osc_path(port);

    gen_set = conn_obj->get_port_gen_assignment ( port );
    
    conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                   conn_obj->get_port_state(port) );
    // If the generator is in the generator set and is not measuring or disconnected
    if ( (GEN_BIT(gen_path) & gen_set) &&
         (GEN_MEASURING   == conn_sts_local) )
        {
        // Check the path.
        get_first_and_last_path_index (
            conn_sts_local, (RFMP_GEN_TYPE)gen, port, &first, &last );
        if ( ( path >= first ) && ( path <= last ) )
            {
            port_dbm  = m_ext_att[gen_path].get_current_port_dbm();
            port_freq = m_ext_att[gen_path].get_current_port_freq();
            m_ext_att[gen_path].set_next_atten ( port, path, conn_sts_local, FALSE,
                                                 port_dbm, port_freq );
            m_ext_att[gen_path].set_ext_atten_to_next();
            // Now set the amplifier on the pld
            meas_obj->update_measure_path ( path );
            meas_obj->set_pld_amp (
                meas_gain_path[path].get_component(IF_PGA_GAIN_STAGE) );
            }
        else  sts = RFMP_INVALID_ATTEN_PATH_SPECIFIED;
        }

    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::store_state   ( LWORD ss )
    {
    WORD i;
    LWORD sts = STS_OK;
    DBX_BEGIN("LEVELS_FREQ_OBJECT::store_state");    
    for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
        {
        if ( STS_OK == sts ) sts = m_clk_gen [i].store_state(ss);
        }
    for ( i = 0; i < NUM_RFMP_GEN; i++ )
        {
        if ( STS_OK == sts ) sts = m_rf_gen [i].store_state(ss); 
        }
    for ( i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        if ( STS_OK == sts ) sts = m_ext_att[i].store_state(ss); 
        }
    DBX_END();
    return sts;
    }
    
LWORD LEVELS_FREQ_OBJECT::restore_state ( LWORD ss, WORD gen_set )
    {
    LWORD sts = STS_OK;
    WORD i;
    FLOAT settle_time = 0;
    DBX_BEGIN("LEVELS_FREQ_OBJECT::restore_state");    

    // Set the generators, and then wait for them to blank.  
    for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
        {
        if (STS_OK == sts)
            {
            sts = m_clk_gen [i].restore_state(&settle_time, ss);
            reset_time_to_settle(settle_time);
            }
        }
    for ( i = 0; i < NUM_RFMP_GEN; i++ )
        {
        if ( (STS_OK == sts) && (GEN_BIT(i) & gen_set) )
            {
            sts = m_rf_gen [i].restore_state(&settle_time, ss);
            reset_time_to_settle(settle_time);
            }
        }

    // Set the attenuator paths unconditionally.
    for ( i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        if ( STS_OK == sts )
            {
            sts = m_ext_att[i].restore_state(ss);
            }
        }
    
    DBX_END();
    return sts;
    }

/*-h- LWORD LEVELS_FREQ_OBJECT::init ( TEXT *name, LWORD ss, TH_MANAGER *th, INT *gpib_addr, GPIB_BUS *gpib_bus[] ) 
 * 
 *       *name       -
 *       ss          -
 *       *th         -
 *       *gpib_addr  -
 *       *gpib_bus[] -
 *  This function inits the software but not the hardware. 
 */
LWORD LEVELS_FREQ_OBJECT::init ( TEXT *name, LWORD ss, TH_MANAGER *th, GPIB_BUS *bus_adr[2] )
    {
    LWORD sts              = STS_OK;
    TEXT rf_obj_name[RFMP_MAX_OBJ_NAME];
    TEXT ext_att_name[RFMP_MAX_OBJ_NAME];
    WORD name_len = (WORD)strlen (name) + 1;
    TEXT buf[RFMP_MAX_OBJ_NAME];

    // CLK gen params:                   CLK_GEN_1  CLK_GEN_2
    INT  clk_addr[NUM_RFMP_CLK_GEN] = {         8,         9 };
    INT  clk_bus [NUM_RFMP_CLK_GEN] = {         0,         0 };
    
    // RF gen params:                 GEN_1,  GEN_2,  GEN_3, GEN_4,  LOCAL_OSC, 
    INT  gpib_addr[NUM_RFMP_GEN] = {      6,      7,     11,     1,         10};
    INT  gpib_bus[NUM_RFMP_GEN]  = {      0,      0,      1,     1,          1};
    LWORD i;
    
    RFMP_BASE_OBJECT::init ( name, ss );

    // Since we will be setting the gens, init this so a settled query will work
    m_settle_time_start = rfmp_get_current_time();
    m_settle_time_duration = RFMP_GEN_SECONDS_TO_SETTLE;
    
    // Initialize the clk generators
    for (i = 0; i < NUM_RFMP_CLK_GEN; i++)
        {
        rf_obj_name[0] = '\0';
        strncat( rf_obj_name, name, RFMP_MAX_OBJ_NAME );
        sprintf( buf, ".%s", get_RFMP_CLK_TYPE_str((WORD)i) );
        strncat( rf_obj_name, buf, RFMP_MAX_OBJ_NAME - name_len );
        m_clk_gen[i].init(rf_obj_name, ss, CLASS_CLK_GEN, i, clk_addr[i], bus_adr[clk_bus[i]] );
        }

    // Initialize the rf generators
    for (i = 0; i < NUM_RFMP_GEN; i++)
        {
        rf_obj_name[0] = '\0';
        strncat( rf_obj_name, name, RFMP_MAX_OBJ_NAME );
        sprintf( buf, ".%s", get_RFMP_GEN_TYPE_str((WORD)i) );
        strncat( rf_obj_name, buf, RFMP_MAX_OBJ_NAME - name_len );
        m_rf_gen[i].init(rf_obj_name, ss, CLASS_SRC_MSR_GEN, i, gpib_addr[i], bus_adr[gpib_bus[i]] );
        }

    // Now initialize the external attenuators
    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_rf1", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_GEN_PATH_1 ].init(ext_att_name, ss, RFMP_GEN_PATH_1, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_rf2", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_GEN_PATH_2 ].init(ext_att_name, ss, RFMP_GEN_PATH_2, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_rf3", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_GEN_PATH_3 ].init(ext_att_name, ss, RFMP_GEN_PATH_3, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_rf4", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_GEN_PATH_4 ].init(ext_att_name, ss, RFMP_GEN_PATH_4, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_lo_1", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_LOCAL_OSC_PATH_1 ].init(ext_att_name, ss, RFMP_LOCAL_OSC_PATH_1, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_lo_2", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_LOCAL_OSC_PATH_2 ].init(ext_att_name, ss, RFMP_LOCAL_OSC_PATH_2, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_lo_3", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_LOCAL_OSC_PATH_3 ].init(ext_att_name, ss, RFMP_LOCAL_OSC_PATH_3, th );

    ext_att_name[0] = '\0';
    strncat( ext_att_name, name, RFMP_MAX_OBJ_NAME );
    strncat( ext_att_name, ".ext_att_lo_4", RFMP_MAX_OBJ_NAME - name_len );
    m_ext_att[RFMP_LOCAL_OSC_PATH_4 ].init(ext_att_name, ss, RFMP_LOCAL_OSC_PATH_4, th );
    return sts;
    }

BOOL LEVELS_FREQ_OBJECT::is_gen_avail(WORD gen)
    {
    BOOL avail = NO;

    // Gotta make this a little more sophisticated in the future
    if(gen < NUM_RFMP_GEN)        avail = YES;

    return avail;
    }
    
VOID LEVELS_FREQ_OBJECT::wipe_all ( VOID )
    {
    for ( WORD i = 0; i < NUM_RFMP_GEN; i++ )
        {
        wipe ( i );    
        }
    }

LWORD LEVELS_FREQ_OBJECT::wipe ( WORD gen )
    {
    LWORD sts = STS_OK;
    if ( gen >= NUM_RFMP_GEN )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    m_rf_gen[gen].wipe_all();
    return sts;
    }

////////////////////////////////////////////////////////////
// Syntax support : Handled by level-freq object alone
// ---------------------------------------------------
////////////////////////////////////////////////////////////


//-h- BOOL busy_bit_settled ( VOID )
//
// Supports Syntax:
//     read rfmp settled flag into <boolean>
// 
// This function returns the state of the busy bit.  This bit represents a
// logical AND on the settle lines of each generator.
//
BOOL LEVELS_FREQ_OBJECT::busy_bit_settled ( VOID )
    {
    return FALSE;
    }

//-h- BOOL poll_on_busy_bit ( FLOAT timeout )
//
// timeout - The timeout time in ???????
//
// Supports Syntax:
//     wait for rfmp to settle [ timeout of <fexpr> [status into <boolean>] ]
// 
// This function polls on the busy bit until all generators have settled, or
// until the timeout is hit.  This bit represents a logical AND on the
// settle lines of each generator.  The function returns TRUE if the bit 
// represents the settled state, and FALSE if the timeout comes first.
//
BOOL LEVELS_FREQ_OBJECT::poll_on_busy_bit ( FLOAT timeout )
    {
    BOOL status = TRUE;
    FLOAT t;

    t =timeout; 
#ifdef INCOMPLETE_FUNCTION
    // Start Timer
    // Loop until busy bit == FALSE
    {
    if ( time_elapsed > timeout ) 
        {
        status = FALSE;
        break;
        }
    }
    // Stop Timer
#endif
    return status;            
    }


LWORD  LEVELS_FREQ_OBJECT::get_gen_freq ( RFMP_GEN_TYPE gen, DOUBLE *freq )
    {
    LWORD sts = STS_OK;
    if ( gen < NUM_RFMP_GEN ) *freq = m_rf_gen[gen].get_frequency();
    else sts_fail (  &sts, __FILE__, __LINE__, RFMP_BAD_GENERATOR_NUMBER );
    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::get_gen_level ( RFMP_GEN_TYPE gen, FLOAT *level )
    {
    LWORD sts = STS_OK;
    if ( gen < NUM_RFMP_GEN )    *level = m_rf_gen[gen].get_level();
    else sts_fail (  &sts, __FILE__, __LINE__, RFMP_BAD_GENERATOR_NUMBER );
    return STS_OK;
    }

LWORD LEVELS_FREQ_OBJECT::get_gen_port_level ( RFMP_GEN_PATH_TYPE gen, FLOAT *level )
    {
    LWORD sts = STS_OK;
    if ( gen < NUM_RFMP_GEN_PATHS ) *level = m_ext_att[gen].get_current_port_dbm();
    else sts_fail (  &sts, __FILE__, __LINE__, RFMP_BAD_GENERATOR_NUMBER );
    return STS_OK;
    }

LWORD LEVELS_FREQ_OBJECT::get_gen_atten_path ( RFMP_GEN_PATH_TYPE gen,  WORD *path )
    {
    *path = m_ext_att[gen].get_current_atten_path();
    return STS_OK;
    }

LWORD LEVELS_FREQ_OBJECT::get_gen_conn_sts   ( RFMP_GEN_PATH_TYPE gen,
                                               RF_GEN_SHORT_STS *conn_sts )
    {
    *conn_sts = (RF_GEN_SHORT_STS)m_ext_att[gen].get_current_conn_sts();
    return STS_OK;
    }



////////////////////////////////////////////////////////////
// Syntax support : Handled by level-freq object and other objects
// ---------------------------------------------------
////////////////////////////////////////////////////////////


/*-h- LWORD LEVELS_FREQ_OBJECT::activate ( WORD hd ) 
 * 
 *       hd        - The head to activate
 * This function is almost exactly the same as the restore state function.
 */
LWORD LEVELS_FREQ_OBJECT::activate      ( WORD hd )
    {
    LWORD sts = STS_OK;
    WORD i;
    FLOAT settle_time = 0;
    DBX_BEGIN("LEVELS_FREQ_OBJECT::activate");    


    // Set the generators, and then wait for them to blank.  
    for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
        {
        if ( STS_OK == sts )
            {
            sts = m_clk_gen[i].activate(&settle_time, hd) ;
            reset_time_to_settle(settle_time);
            }
        }
    for ( i = 0; i < NUM_RFMP_GEN; i++ )
        {
        if ( STS_OK == sts )
            {
            sts = m_rf_gen [i].activate(&settle_time, hd) ;
            reset_time_to_settle(settle_time);
            }
        }

    // Set the attenuator paths unconditionally.
    for ( i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        if ( STS_OK == sts )
            {
            sts = m_ext_att[i].activate(hd) ;
            }
        }
    
    DBX_END();
    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::deactivate    ( WORD hd ) 
    {
    LWORD sts = STS_OK;
    WORD  i;
    for ( i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        if ( STS_OK != sts )  break;
        sts = m_ext_att[i].deactivate(hd);
        }
    for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
        {
        sts = m_clk_gen [i].deactivate(hd);
        if ( STS_OK != sts )  return sts;
        }
    for ( i = 0; i < NUM_RFMP_GEN; i++ )
        {
        if ( STS_OK != sts )  break;
        sts = m_rf_gen [i].deactivate(hd);
        }
    return sts;
    }        

LWORD LEVELS_FREQ_OBJECT::init_hw ( BOOL init_gen )
    {
    // The status here is done so that a status failure does not cause the
    // immediate cessation of the init.
    LWORD sts      = STS_OK;
    LWORD save_sts = STS_OK;
    WORD i;
    
    // First initialize the generators and attenuators
    for ( i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        sts = m_ext_att[i].init_hw();
        if ( (STS_OK != sts) && (STS_OK == save_sts) ) save_sts = sts;
        }
    for ( i = 0; i < NUM_RFMP_CLK_GEN; i++ )
        {
        if ( init_gen )
            {
            sts = m_clk_gen[i].init_hw();
            if ( (STS_OK != sts) && (STS_OK == save_sts) ) save_sts = sts;

            m_clk_gen[i].set_to_external_10mhz_ref();
            if ( (STS_OK != sts) && (STS_OK == save_sts) ) save_sts = sts;
            }
        }
    for ( i = 0; i < NUM_RFMP_GEN; i++ )
        {
        if ( init_gen )
            {
            sts = m_rf_gen[i].init_hw();
            if ( (STS_OK != sts) && (STS_OK == save_sts) ) save_sts = sts;

            m_rf_gen[i].set_to_external_10mhz_ref();
            if ( (STS_OK != sts) && (STS_OK == save_sts) ) save_sts = sts;
            }
        }

    return save_sts;
    }

// Syntax Support
LWORD  LEVELS_FREQ_OBJECT::reset_rfmp( VOID )
    {
    LWORD sts      = STS_OK;

    for ( WORD i = 0; i < NUM_RFMP_GEN_PATHS; i++ )
        {
        sts = m_ext_att[i].init_hw();
        if (STS_OK != sts) break;
        }

    return sts;
    }
    
LWORD  LEVELS_FREQ_OBJECT::get_settle_status( BOOL *settled )
    {
    LWORD  sts = STS_OK;
    DOUBLE diff_time;

    diff_time =  rfmp_get_time_elapsed ( m_settle_time_start );
    if ( diff_time < 0 ) diff_time = m_settle_time_duration + 1;
    DEBUG_TI( printf ("LEVELS_FREQ_OBJECT::get_settle_status time elapsed %8.4f ms\n", diff_time ) );

    if ( diff_time > m_settle_time_duration )  *settled = TRUE;
    else                                       *settled = FALSE;
    
    return sts;
    }



const DOUBLE LO_OFFSET_FREQ_SWITCHOVER = 0.5e+6;
/*-h-  VOID get_lo_offset_freq ( DOUBLE input_freq, DOUBLE if_freq, DOUBLE *output_freq ) 
 * 
 *   input_freq   - The frequency of the input signal
 *   if_freq      - The difference between the LO and input signal
 *   *output_freq - The frequency to output
 *
 *  This routine chooses the LO output frequency corresponding to the input
 *  frequency and the IF frequency.  At low frequencies, it makes the LO
 *  frequency higher than the input, and vice versa.  This keeps the LO
 *  frequency within the operating band of the instrument.
 */
LWORD LEVELS_FREQ_OBJECT::get_lo_offset_freq ( DOUBLE port_freq, DOUBLE if_freq, DOUBLE *lo_freq )
    {
    LWORD sts = STS_OK;
    if ( NULL == lo_freq )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
        
    if ( port_freq > LO_OFFSET_FREQ_SWITCHOVER )
        {
        *lo_freq = port_freq - if_freq;
        }
    else *lo_freq = port_freq + if_freq;
    return sts;
    }

/*-h-  VOID get_port_offset_freq ( WORD port, DOUBLE *port_freq ) 
 *  
 *  Does the opposite of get_lo_offset_freq. 
 */
LWORD LEVELS_FREQ_OBJECT::get_port_offset_freq ( WORD port, DOUBLE *port_freq )
    {
    LWORD sts = STS_OK;
    if ( NULL == port_freq )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    
    *port_freq = m_ext_att[local_osc_path(port)].get_current_port_freq();

    return sts;
    }
    
LWORD  LEVELS_FREQ_OBJECT::set_clk_modulation( RFMP_CLK_GEN_TYPE clk_gen,
                                               RFMP_MODULATION_TYPES mod_typ )
    {
    LWORD   sts = STS_OK;
    FLOAT   settle_time;
    
    if (STS_OK == sts) sts = m_clk_gen[clk_gen].set_next_modulation_mode( mod_typ );
    if (STS_OK == sts) sts = m_clk_gen[clk_gen].set_gen_to_next( &settle_time );
    if (STS_OK == sts) reset_time_to_settle( settle_time );

    return sts; 
    }
    
LWORD  LEVELS_FREQ_OBJECT::set_clk_lvl_freq( RFMP_CLK_GEN_TYPE clk_gen, FLOAT level,
                                             DOUBLE freq, RFMP_VOLTS_DBM units )
    {
    LWORD   sts = STS_OK;
    FLOAT   dbmlevel;
    FLOAT   settle_time;
    FLOAT   calgain;

    calgain = rfmp_get_clk_gen_calfactor(freq);
    if (STS_OK == sts) sts = any_level_units_to_dbm( units, level, &dbmlevel );

    if (STS_OK == sts) m_clk_gen[clk_gen].set_next_level( dbmlevel - calgain );
    if (STS_OK == sts) m_clk_gen[clk_gen].set_next_frequency( freq );
    if (STS_OK == sts) sts = m_clk_gen[clk_gen].set_gen_to_next( &settle_time );
    if (STS_OK == sts) reset_time_to_settle( settle_time );
    
    return sts; 
    }

LWORD  LEVELS_FREQ_OBJECT::set_clk_pa( RFMP_CLK_GEN_TYPE clk_gen,
                                       RFMP_PA_MODES pa_mode )
    {
    LWORD   sts = STS_OK;
    FLOAT   settle_time;
    
    if (STS_OK == sts) m_clk_gen[clk_gen].set_next_pa_mode( pa_mode, clk_gen );
    if (STS_OK == sts) sts = m_clk_gen[clk_gen].set_gen_to_next( &settle_time );
    if (STS_OK == sts) reset_time_to_settle( settle_time );

    return sts; 
    }
    
LWORD  LEVELS_FREQ_OBJECT::set_am_internal_params ( WORD gen, DOUBLE af_freq, 
                                RFMP_RATIO_UNITS rat_unit, FLOAT ratio )
    {
    LWORD sts = STS_OK;
    FLOAT ratio_pct;
    RFMP_MODULATION_TYPES mod_typ;
    FLOAT            settle_time = 0;
    
    // Make sure it is in the correct modulation mode
    mod_typ = m_rf_gen[gen].get_mod_type();
    if ( ! (mod_typ & AM_INTERNAL) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_IS_NOT_AM_INTERNAL );
        return sts;
        }
    
    if ( STS_OK == sts ) sts = any_ratio_to_pct ( ratio, rat_unit, &ratio_pct );

    if ( STS_OK == sts ) sts = m_rf_gen[gen].set_next_modulation_mode ( AM_INTERNAL, ratio_pct,
                                     af_freq, m_rf_gen[gen].get_am_coup() );
    if ( STS_OK == sts )
        {
        sts = m_rf_gen[gen].set_gen_to_next(&settle_time, FALSE);
        reset_time_to_settle(settle_time);
        }
    return sts;
    }

LWORD  LEVELS_FREQ_OBJECT::set_am_external_params ( WORD gen, RFMP_AM_EXT_MODULATION_TYPE am_ext_typ,
                                RFMP_RATIO_UNITS rat_unit, FLOAT ratio )
    {
    LWORD sts = STS_OK;
    FLOAT ratio_pct;
    RFMP_MODULATION_TYPES mod_typ;
    FLOAT            settle_time = 0;
   
    // Make sure it is in the correct modulation mode
    mod_typ = m_rf_gen[gen].get_mod_type();
    if ( ! (mod_typ & AM_EXTERNAL) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_IS_NOT_AM_EXTERNAL );
        return sts;
        }
    
    sts = any_ratio_to_pct ( ratio, rat_unit, &ratio_pct );
    
    if ( STS_OK == sts ) sts = m_rf_gen[gen].set_next_modulation_mode ( AM_EXTERNAL, ratio_pct,
                                     m_rf_gen[gen].get_af_freq(), am_ext_typ );
    if ( STS_OK == sts )
        {
        sts = m_rf_gen[gen].set_gen_to_next(&settle_time,FALSE);
        reset_time_to_settle(settle_time);
        }
    
    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::set_user_mod_mode ( RFMP_GEN_TYPE gen_type,
                                              RFMP_MODULATION_TYPES mod_type)
    { 
    LWORD sts = STS_OK; 
    FLOAT settle_time = 0;
    FLOAT  depth;
    DOUBLE af_freq;
    RFMP_AM_EXT_MODULATION_TYPE am_coup;
        
    af_freq = m_rf_gen[gen_type].get_af_freq();
    depth   = m_rf_gen[gen_type].get_depth();
    am_coup = m_rf_gen[gen_type].get_am_coup();
    
    sts = m_rf_gen[gen_type].set_next_modulation_mode (mod_type,depth,
                                                       af_freq,am_coup);
    if ( STS_OK == sts )
        {
        sts = m_rf_gen[gen_type].set_gen_to_next(&settle_time,FALSE);
        reset_time_to_settle(settle_time);
        }
    return sts; 
    }



// Every object
LWORD  LEVELS_FREQ_OBJECT::ltx_only_contains_reg ( LWORD id, BOOL *has_reg )
    {
    LWORD sts = STS_OK;
    LWORD i;
    i = id;

    // This object currently does not control low-level registers
    *has_reg = FALSE;
    
    return sts;
    }
    

LWORD  LEVELS_FREQ_OBJECT::ltx_only_gen_set ( RFMP_GEN_TYPE gen, RFMP_VOLTS_DBM units, 
                                              FLOAT level, DOUBLE freq )
    {
    LWORD sts = STS_OK;
    FLOAT dbmlevel;
    FLOAT settle_time = 0;
    BOOL  force_gen_set = TRUE;
    
    // Make sure the level is in dbm
    sts = any_level_units_to_dbm ( units, level, &dbmlevel );
        
    m_rf_gen[gen].set_next_level ( dbmlevel );
    m_rf_gen[gen].set_next_frequency ( freq );
    if ( STS_OK == sts ) sts = m_rf_gen[gen].set_gen_to_next (&settle_time,force_gen_set);
    reset_time_to_settle(settle_time);

    return sts;
    }
    
LWORD LEVELS_FREQ_OBJECT::ltx_only_gen_sts ( RFMP_GEN_TYPE gen, WORD *status )
    {
    LWORD sts = STS_OK;
    RFMP_GEN_TYPE g;
    g =gen;
    WORD *s;
    s = status;
    return sts;
    }

/*-h- VOID LEVELS_FREQ_OBJECT::reset_time_to_settle ( FLOAT settle_time ) 
 * 
 *       settle_time - The time delay to settle
 *  
 * This routine sets up the delay time based on the flag.
 */
VOID LEVELS_FREQ_OBJECT::reset_time_to_settle ( FLOAT settle_time )
    {
    DOUBLE elapsed;
    DOUBLE time_left;

    // If the time left is less than new settle, reset it.
    elapsed = rfmp_get_time_elapsed( m_settle_time_start );
    if ( elapsed < 0.0 ) time_left = 0.0;
    else                 time_left = m_settle_time_duration - elapsed;
    if ( time_left < (DOUBLE) settle_time )
        {
        m_settle_time_start    = rfmp_get_current_time();
        m_settle_time_duration = settle_time;
        }
    }

LWORD LEVELS_FREQ_OBJECT::ltx_only_gate_port ( WORD port, CONNECT_OBJECT *conn_obj,
                                               RFMP_GATE_MODES on_off )
    {
    LWORD sts = STS_OK;
    WORD  gen_set;
    WORD  gen;
    RF_GEN_SHORT_STS conn_sts_local;

    gen_set = conn_obj->get_port_gen_assignment ( port );
    if ( 0 == gen_set ) return sts;

    // Get the frequency arrays
    for ( gen = 0; gen < NUM_RFMP_GEN; gen++ )
        {
        conn_sts_local = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                       conn_obj->get_port_state(port) );
        // If the generator is in the generator set and is not measuring or disconnected
        if ( (GEN_BIT(gen) & gen_set) &&
             ( (GEN_SOURCING    == conn_sts_local) ||
               (GEN_SOURCING_TT == conn_sts_local) ) )
            {
            if      ( RFMP_GATE_OFF == on_off ) m_ext_att[gen].set_next_gate_off(port);
            else if ( RFMP_GATE_ON  == on_off ) m_ext_att[gen].set_next_gate_on (port);
            else
                {
                sts = RFMP_SW_FAULT;
                break;
                }
            m_ext_att[gen].set_ext_atten_to_next_gate();
            }
        }
    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::get_calpath ( WORD port, RFMP_CONNECT_TYPE  conn_type,
             SHORT_GEN_TYPE gen_type, CONNECT_OBJECT *conn_obj, WORD *calpath )
    {
    LWORD sts = STS_OK;
    WORD  gen = RFMP_LOCAL_OSC;     // Reset if it is a sourcing gen
    WORD              gen_set;
    RF_GEN_SHORT_STS  conn_sts;
    WORD              gen_path = 0;     // Reset if it is a sourcing gen

    if (NULL == conn_obj)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    if (NULL == calpath)
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    
    if ( RFMP_SOURCE == conn_type )
        {
        // Figure out the generator we want to talk to
        sts = RFMP_PORT_NOT_CONNECTED;  // this can be reset in this loop
        
        gen_set = conn_obj->get_port_gen_assignment ( port );
        for ( gen_path = 0; gen_path < NUM_RFMP_GEN_PATHS; gen_path++ )
            {
            gen = RFMP_GEN_PATH_TO_GEN_TYPE(gen_path);
            
            // If the generator is in the generator set
            if ( (GEN_BIT(gen_path) & gen_set) )
                {
                if ( (IS_RFMP_SRC_GEN(gen) ) &&
                     (TYPE_RF_GEN==gen_type) )
                    {
                    sts = STS_OK;
                    break;
                    }
                else if ( ( (RFMP_LOCAL_OSC == gen)) &&
                          (TYPE_AUX_GEN==gen_type) )
                    {
                    // The conn_sts screens out measuring LO
                    conn_sts = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                             conn_obj->get_port_state(port) );
                    if ((conn_sts == GEN_SOURCING) || (conn_sts == GEN_SOURCING_TT))
                        {
                        sts = STS_OK;
                        break;
                        }
                    }
                }
            }
        if ( STS_OK != sts ) sts_fail ( &sts, __FILE__, __LINE__, sts);
        }
    else if ( RFMP_MEASURE == conn_type )
        {
        gen = RFMP_LOCAL_OSC;
        gen_path = local_osc_path(port);
        conn_sts = rfmp_port_state_to_short_sts ( (RFMP_GEN_TYPE)gen,
                                                 conn_obj->get_port_state(port) );
        if ((conn_sts == GEN_SOURCING) || (conn_sts == GEN_SOURCING_TT))
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_PORT_NOT_CONNECTED);
            }
        }
    else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );

    if ( STS_OK == sts ) *calpath = m_ext_att[gen_path].get_current_atten_path();

    return sts;
    }


LWORD LEVELS_FREQ_OBJECT::ltx_only_set_modulation_mode ( RFMP_GEN_TYPE gen_type, RFMP_MODULATION_TYPES mod_type,FLOAT depth, DOUBLE af_freq ) 
    { 
    LWORD sts = STS_OK; 
    FLOAT settle_time = 0;
    
    sts = m_rf_gen[gen_type].set_next_modulation_mode (mod_type,depth,af_freq, RFMP_AM_EXT_AC);
    if ( STS_OK == sts )
        {
        sts = m_rf_gen[gen_type].set_gen_to_next(&settle_time,FALSE);
        reset_time_to_settle(settle_time);
        }
    return sts; 
    }

LWORD LEVELS_FREQ_OBJECT::ltx_only_set_modulation_input ( RFMP_GEN_TYPE gen_type,
                              RFMP_MODULATION_INPUTS mod_input, TH_MANAGER *th )
    {
    LWORD sts = STS_OK; 
    FLOAT settle_time = 0;
    RFMP_MODULATION_INPUTS next_input;

    if ( mod_input != NO_MOD_INPUT )
        {
        next_input =  m_rf_gen[gen_type].get_next_modulation_input();
        mod_input  = (RFMP_MODULATION_INPUTS)((LWORD)mod_input | (LWORD)next_input);
        }
    if ( STS_OK == sts ) sts = m_rf_gen[gen_type].set_next_modulation_input(mod_input);
    if ( STS_OK == sts ) sts = th->set_modulation_input (RFMP_SRC_GEN_TYPE_TO_PATH(gen_type),mod_input);
    if ( STS_OK == sts )
        {
        sts = m_rf_gen[gen_type].set_gen_to_next(&settle_time,FALSE);
        reset_time_to_settle(settle_time);
        }

    return sts;
    }

LWORD LEVELS_FREQ_OBJECT::ltx_only_set_modulation_power (  RFMP_MODULATION_POWER_INPUTS power_input,RFMP_GEN_TYPE gen_type,RFMP_MOD_STATE state )
    {
    LWORD sts = STS_OK; 
    FLOAT settle_time = 0;
    
    m_rf_gen[gen_type].set_next_modulation_power(power_input,state);
    sts = m_rf_gen[gen_type].set_gen_to_next(&settle_time, TRUE);
    reset_time_to_settle(settle_time);
    
    return sts;
    }





