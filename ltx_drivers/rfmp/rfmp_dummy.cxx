/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * dummy.c  --  
 * 
 *  00-08-04    dlr Created from rfp_dummy.cxx
 *  00-08-15    dlr     Added 5'th RF gen
 *
 *******************************************************************************
 */

#include "rfmp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "include/tm_switch_classes.hxx"
#include "include/rfmp.h"
#include "rfmp_local.hxx"
#include "rfmp_calfactors.hxx"

int main ( int argc, char *argv[] )
    {
    BYTE addr[5000];
    BYTE *ptr;
    RFMP_FREQ_LOOKUP_TAB tab;
    DOUBLE freq;
    FLOAT cal;
    INT i;
    LWORD sts = STS_OK;

    printf ( "Test Storage\n");
    for ( i = 0; i < 11; i++ )
        {
        freq = (DOUBLE) i;
        freq = 1.0e+9 * cos ( freq ) * cos ( freq );
        cal = freq/1.0e+9;
        sts = tab.add_real_calfactor ( freq, cal );
        if ( STS_OK != sts ) 
            {
            printf ( "Fault %lx\n", sts );
            return (1);
            }
        else
            {
            printf ( "Input point %d (freq, cal) = ( %9.5f, %9.5f )\n", i, freq,
                     cal );
            }
        }

    tab.dump();

    printf ( "Test Lookup\n");
    for ( i = 0; i < 10; i++ )
        {
        freq = (DOUBLE) (1+i) * .9e+8;
        sts = tab.get_calfactor ( RFMP_FLASH, freq, &cal );
        if ( STS_OK != sts ) 
            {
            printf ( "Fault %lx\n", sts );
            return (1);
            }
        else
            {
            printf ( "Output point %d (freq, cal) = ( %9.5f, %9.5f )\n", i, freq, cal );
            }
        }

    printf ("Test Save to addr and load back\n");

    printf ( "Write tab to addr %lx\n", addr );
    sts = tab.write_tab_to_adr ( &addr[0], &ptr, (BYTE *)(addr + 5000) );
    if ( STS_OK == sts ) tab.clear_real_tab();
    printf ( "Tab should be saved and emptied\n" );
    if ( STS_OK == sts ) tab.dump();
    if ( STS_OK == sts ) sts = tab.load_tab_from_adr ( &addr[0], &ptr, (BYTE *)(addr + 5000) );
    printf ( "Tab should be reloaded\n" );
    if ( STS_OK == sts ) tab.dump();

    printf ( "Test Storage\n");
    for ( i = 0; i < 10; i++ )
        {
        freq = (DOUBLE) i;
        freq = 0.9e+9 * cos ( freq ) * cos ( freq );
        cal = freq/1.0e+9;
        sts = tab.add_real_calfactor ( freq, cal );
        if ( STS_OK != sts ) 
            {
            printf ( "Fault %lx\n", sts );
            return (1);
            }
        else
            {
            printf ( "Input point %d (freq, cal) = ( %9.5f, %9.5f )\n", i, freq,
                     cal );
            }
        }

    tab.dump();

    printf ( "Test Lookup\n");
    for ( i = 0; i < 10; i++ )
        {
        freq = (DOUBLE) (1+i) * .9e+8;
        sts = tab.get_calfactor ( RFMP_FLASH, freq, &cal );
        if ( STS_OK != sts ) 
            {
            printf ( "Fault %lx\n", sts );
            return (1);
            }
        else
            {
            printf ( "Output point %d (freq, cal) = ( %9.5f, %9.5f )\n", i, freq, cal );
            }
        }
    
    
    return TRUE;
    }



#ifdef POOH
    // This routine may be invoked upon register writes
    VOID wr_rtn(VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type)
        {
        if ( wr_data ) ;
        if ( type );
        reg_ptr->dump();
        }

    // This sample routine does the following
    //     * Initializes the registers in 2 different ways
    //     * prints them
    //     * Initializes them
    //     * stores the initial state 
    //     * prepares the next state twice with progressive masking
    //     * writes the prepared next value
    //     * stores this state
    //     * restores the initial state.
    VOID reg_stuff ( VOID )
        {
        LTX_LWORD_REGISTER reg1;
        LTX_LWORD_REGISTER reg2 ( (RW_TYPE)(WR_ACTIVE_STATIC | RD_ACTIVE_STATIC) , "Relay2",
                                  0xFFEF0000, (LWORD *)0x00FF8000, 1000, NULL, wr_rtn );

        LWORD    num_states = 2000;
        RW_TYPE reg_type    = (RW_TYPE)(WR_ACTIVE_STATIC | RD_PASSIVE_STATIC);
        TEXT    *reg_name   = "RELAY2";
        LWORD   init_val    = 0x85858585;
        LWORD   *addr       = (LWORD *) 0x00FF4000;
          
        reg1.init_class ( reg_type, reg_name, init_val,
                          addr, num_states, NULL, wr_rtn );
        reg1.dump();
        reg2.dump();

        reg1.wr_init_val();
        reg2.wr_init_val();

        reg1.store_state ( 1 );
        reg2.store_state ( 1 );

        reg1.prepare ( reg1.get_shadow() | 0x000000ab );
        reg2.prepare ( reg1.read() | 0x000000cd );

        reg1.prepare ( reg1.get_next_val() | 0x00110000 );
        reg2.prepare ( reg1.get_next_val() | 0x00110000 );

        reg1.wr_next_val();
        reg2.wr_next_val();

        reg1.store_state ( 2 );
        reg2.store_state ( 2 );

        reg1.restore_state ( 1 );
        reg2.restore_state ( 1 );
        }

void new_function ( LTX_BYTE_REGISTER &one )
    {
    one.dump();
    return;
    }

void check_switch (  ON_OFF_SWITCH &jerry )
    {
    printf ( "BOT\n" );
    jerry.on();
    jerry.dump();
    printf ( "BOT\n" );
    }

void hello ( void )
    {
    LWORD map[] = {1,0};
    LTX_LWORD_REGISTER hello ( WR_PASSIVE_STATIC ,
                              "hi", 1, (LWORD *) 0xbeef, 20, NULL, NULL) ;
    LTX_BYTE_REGISTER  qello ( WR_PASSIVE_STATIC ,
                               "qi", 2,(BYTE *) 0xdead, 30, NULL, NULL) ;
    N_POS_SWITCH myswitch ( 5, 1, 2, map, &hello );
    ON_OFF_SWITCH on_off ( 5, 1, &qello );
    ON_OFF_SWITCH jerry ( 5, 1, &qello );

    hello.dump();
    qello.dump();
    
    printf ( "\n\nBefore function call\n\n" );

    new_function ( qello );
    
    printf ( "\n\nAfter function call\n\n" );
    myswitch.dump();
    on_off.off();
    on_off.dump();
    on_off.on();
    on_off.dump();
    on_off.off();
    on_off.dump();

    reg_stuff ();

    jerry.dump();
    check_switch ( jerry );
    jerry.dump();
    }


VOID switch_tests ( VOID )
   { 
   LTX_LWORD_REGISTER reg ( WR_ACTIVE_STATIC, "Several Switches",
                            0x00300000, (LWORD *)0x00FF8000, 1000, NULL, wr_rtn );

   ON_OFF_SWITCH on_off1 ( 4, 1, &reg );
   ON_OFF_SWITCH on_off2;
   TWO_POLE_SWITCH twopole ( 6, 0, &reg );
   TWO_POLE_SWITCH twopole2;
 
   // This takes 4 bits to represent the largest number '9'
   //     switch position   1  2  3  4  5  6  7  8
   LWORD switch_map [] =  { 0, 1, 2, 4, 8, 9, 6, 7 };  
   N_POS_SWITCH n_pos ( 11, 8, 8, switch_map, &reg );
   N_POS_SWITCH n_pos2;

   on_off2.switch_init ( 5, 1, &reg );
   twopole2.switch_init ( 7,  0, &reg );
   n_pos2.switch_init ( 15, 12, 8, switch_map, &reg );
   
   // Print the initial values of the switches
   printf ( "Register and Switch Dump - Before\n" );
   reg.wr_init_val();
   reg.dump();
   on_off1.dump();
   on_off2.dump();
   twopole.dump();
   twopole2.dump();
   n_pos.dump();
   n_pos2.dump();
   printf ( "End Dump\n" );

   // Mess with them
   on_off1.on();
   on_off2.off();
   twopole.set_next_position  ( 1 );
   twopole2.set_next_position ( 2 );
   n_pos.set_position ( 3 );
   n_pos2.set_position ( n_pos.get_current_position() + 2 );

   // Print the final values of the switches
   printf ( "Register and Switch Dump - After\n" );
   reg.dump();
   on_off1.dump();
   on_off2.dump();
   twopole.dump();
   twopole2.dump();
   n_pos.dump();
   n_pos2.dump();
   printf ( "End Dump\n" );
   }

#include "external_attenuator.hxx"
//#include "th_manager.hxx"

//FILE *global_ostream = stdout;
LWORD get_level_path_combos ( WORD port, DOUBLE freq, WORD m_gen_type,
             FLOAT port_dbmlevel, FLOAT gen_max_dbmlevel, FLOAT gen_min_dbmlevel, 
             RF_GEN_SHORT_STS conn_sts, LEVEL_PATH_PAIR *level_path_combo );

FLOAT get_src_calfactor ( RFMP_PATH_TYPES path_type, WORD path, WORD port, DOUBLE freq);
LWORD select_levels_and_paths ( RF_GEN_SHORT_STS *conn_sts,
                                LEVEL_PATH_PAIR (*atten_pair)[12],
                                FLOAT *gen_dbmlevel, WORD *path );


void main ( void )
    {
    WORD port = 1;
    FLOAT port_level[2];
    FLOAT gen_dbmlevel[2];
    FLOAT gen_max_dbmlevel = 13.0;
    FLOAT gen_min_dbmlevel = -120.0;
    DOUBLE freq[2];
    WORD   path[2] = { NO_ENTRY, NO_ENTRY };
    RF_GEN_SHORT_STS conn_sts[2] = {GEN_SOURCING_TT, GEN_SOURCING_TT};
    LEVEL_PATH_PAIR  atten_pairs[2][RFMP_MAX_NUMBER_OF_PATHS+1] = {};
    WORD  m_gen_type[2] = { (WORD)RFMP_GEN_1, (WORD)RFMP_GEN_3 };

    //hello ();
    //switch_tests ();
    init_global_gain_tables ();
    printf ( "Enter the following:\n" );
    printf ( "DOUBLE freq1,  FLOAT port_dbmlevel1, DOUBLE freq2,  FLOAT port_dbmlevel2\n" );
    scanf ( "%lf,%f,%lf,%f", &freq[0], &port_level[0], &freq[1], &port_level[1] );
    printf ( "Inputs: %lf, %f, %lf, %f\n\n", freq[0], port_level[0], freq[1], port_level[1] );
    get_level_path_combos ( port, freq[0], m_gen_type[0], port_level[0], gen_max_dbmlevel, gen_min_dbmlevel, 
       conn_sts[0], atten_pairs[0] );
    get_level_path_combos ( port, freq[1], m_gen_type[1], port_level[1], gen_max_dbmlevel, gen_min_dbmlevel, 
       conn_sts[1], atten_pairs[1] );
    for ( WORD j = 0; j < 2; j++ )
        {
        for ( WORD i = 0; i < (RFMP_MAX_NUMBER_OF_PATHS+1); i++ )
            {
            printf ( "Index [%d][%d]:\n", j, i );
            atten_pairs[j][i].dump();
            }
        }

    select_levels_and_paths ( conn_sts, &atten_pairs[0],
                              gen_dbmlevel, path );
    printf ( "Gen 1 dbmlevel = %f, Path is %d\n", gen_dbmlevel[0], path[0] );
    printf ( "Gen 2 dbmlevel = %f, Path is %d\n", gen_dbmlevel[1], path[1] );

    }

// This routine builds a list of LEVEL_PATH_PAIR structs if the 
// path does not go outside any of the limits.
LWORD get_level_path_combos ( WORD port, DOUBLE freq, WORD m_gen_type,
             FLOAT port_dbmlevel, FLOAT gen_max_dbmlevel, FLOAT gen_min_dbmlevel, 
             RF_GEN_SHORT_STS conn_sts, LEVEL_PATH_PAIR *level_path_combo )
    {
    RFMP_GAIN_PATH  *gain_path = NULL;
    RFMP_PATH_TYPES path_type;
    INT            first = 0;
    INT            last = 1;
    LWORD          sts = STS_OK;
    FLOAT          headroom = 6.0;  // 6 db headroom;
    DOUBLE         low_freq  = LO_GAIN_POINT;
    DOUBLE         high_freq = HI_GAIN_POINT;
    FLOAT          ploss_low_freq  =  6.0; // db loss from triple fork to port at low freq
    FLOAT          ploss_high_freq = 13.0; // db loss from triple fork to port at high freq
    FLOAT          plossf;
    DOUBLE         max_freq, min_freq;   // max and min allowable frequencies
    FLOAT          calgain;
    FLOAT          factor;
    FLOAT          pre_fork_level;
    WORD           triple_fork;
    FLOAT          gen_output_level;
    WORD           count;
    
    switch ( conn_sts )
        {
        case GEN_SOURCING :
            path_type = TYPE_SRC_PATH;
            gain_path = src_gain_path;
            if ( ( RFMP_GEN_1 == m_gen_type ) || ( RFMP_GEN_2 == m_gen_type ) )
                {
                first = (INT )FIRST_RF_ONETONE_PATH;
                last  = (INT )LAST_RF_ONETONE_PATH;
                }
            else
                {
                first = (INT )FIRST_AUX_ONETONE_PATH ;
                last  = (INT )LAST_AUX_ONETONE_PATH ;
                }
            break;

        case GEN_SOURCING_TT :
            path_type = TYPE_SRC_TWOTONE_PATH;
            gain_path = src_gain_twotone_path;
            if ( ( RFMP_GEN_1 == m_gen_type ) || ( RFMP_GEN_2 == m_gen_type ) )
                {
                first = (INT )FIRST_RF_COMB_PATH ;
                last  = (INT )LAST_RF_COMB_PATH ;
                }
            else
                {
                first = (INT )FIRST_AUX_COMB_PATH ;
                last  = (INT )LAST_AUX_COMB_PATH ;
                }
            break;
        case GEN_MEASURING :
            path_type = TYPE_MEASURE_PATH;
            break;
        default:
            path_type = (RFMP_PATH_TYPES)NO_ENTRY;
            break;
        }
    
    // Build the path list.  If the level is too high, fault.
    // If the level is too low, include it, but tag it as too low.
    // All other limits, exclude from the list
    if ( ( GEN_SOURCING == conn_sts ) || ( GEN_SOURCING_TT == conn_sts ) )
        {
        level_path_combo[0].is_valid = FALSE;
        count = 0;    
        for ( INT  path = last; path >= first; path-- )
        // The for loop counts backwards because we prefer the highest atten paths
        // to be recorded first.  This allows the generator to crank at the
        // highest signal-to-noise ratio, and keeps the components passive
            {
            // if the frequency requested is invalid for this path, skip
            max_freq = gain_path[path].get_low_max_freq();
            min_freq = gain_path[path].get_high_min_freq();
            if ( ( max_freq < freq ) || ( min_freq > freq ) ) continue;
            
            // Make sure we are below the 1 db compression point by the headroom
            // amount at the source triple fork.  This treats the dbm as a linear
            // function of frequency, which may be incorrect.
            factor = (freq - low_freq)/(high_freq - low_freq);
            plossf = ploss_low_freq + ( factor * (ploss_high_freq - ploss_low_freq));
            triple_fork = gain_path[path].get_component(SRC_POST_COMB_STAGE);
            pre_fork_level = (port_dbmlevel + plossf + headroom);
            if ( pre_fork_level > src_comp[triple_fork].get_dbm_1db_comp() ) continue;

            // if the output level is higher than the gen can output, skip
            calgain = get_src_calfactor ( path_type, path, port, freq );
            gen_output_level = port_dbmlevel - calgain;
            if ( gen_output_level > gen_max_dbmlevel ) continue;
            
            level_path_combo[count].is_valid = TRUE;
            level_path_combo[count].gen_is_too_low = ( gen_output_level < gen_min_dbmlevel );
            level_path_combo[count].dbmlevel = gen_output_level;
            level_path_combo[count].path = path;
            level_path_combo[count].path_type = path_type;
            count++;
            }    
        }
    else // keep the compiler happy
        {
        max_freq = 0.0;
        min_freq = 0.0;
        factor = (freq - low_freq)/(high_freq - low_freq);
        plossf = ploss_high_freq - ploss_low_freq;
        triple_fork = 0;
        pre_fork_level = 0.0;
        calgain = 0.0;
        gen_output_level = gen_max_dbmlevel;
        gen_output_level = gen_min_dbmlevel;
        }

    if ( 0 == count )  sts = RFMP_CANT_FIND_VALID_ATTEN_PATH;

    // Set the last one false to end the list
    level_path_combo[count+1].is_valid = FALSE;
    
    return sts;
    }

FLOAT get_src_calfactor ( RFMP_PATH_TYPES path_type, WORD path, WORD port, DOUBLE freq)
    {
    RFMP_GAIN_PATH  *gain_path = NULL;
    FLOAT          component_gain;
    FLOAT          comp_gain_1mhz;
    FLOAT          comp_gain_3ghz;
    FLOAT          transmission_gain;
    FLOAT          trans_gain_1mhz = -8.0;
    FLOAT          trans_gain_3ghz = -26.0;
    DOUBLE         low_freq  = 1.0e+6; // 1 mhz
    DOUBLE         high_freq = 3.0e+9; // 3 ghz
    FLOAT          factor;

    factor = (freq - low_freq)/(high_freq - low_freq);
    port = 1;  // keep compiler happy
   
    if ( TYPE_SRC_PATH == path_type )  gain_path = src_gain_path;
    else                               gain_path = src_gain_twotone_path;

    comp_gain_1mhz = gain_path[path].get_path_gain_1mhz();
    comp_gain_3ghz = gain_path[path].get_path_gain_3ghz();

    component_gain = comp_gain_1mhz +
                     ( factor * (comp_gain_3ghz - comp_gain_1mhz ) );
    transmission_gain = trans_gain_1mhz +
                     ( factor * (trans_gain_3ghz - trans_gain_1mhz) );
    return ( component_gain + transmission_gain );
    }

// Ok, we have 2 lists of paths, and have to select
// the lowest elements on the list if they are ok.
// This is complicated by the fact that if this is
// a twotone source, the combiner and triple fork items
// need to agree.
LWORD select_levels_and_paths ( RF_GEN_SHORT_STS *conn_sts,
                                LEVEL_PATH_PAIR (*atten_pair)[12],
                                FLOAT *gen_dbmlevel, WORD *path )
    {
    LWORD sts = STS_BAD_STS;
    WORD i,j;
    WORD comb_item[2], post_comb_item[2];  // Combiner and post combiner component
    
    if ( ( conn_sts[0] == GEN_SOURCING ) || ( conn_sts[0] == GEN_MEASURING ) )
        {
        // Easy, just take the first valid one or not too low one
        path[0] = NO_ENTRY;
        for ( i = 0; i < RFMP_MAX_NUMBER_OF_PATHS; i++ )
            {
            if ( ! atten_pair[0][i].is_valid ) break;
            if ( atten_pair[0][i].gen_is_too_low && ( path[0] == NO_ENTRY ) )
                {
                path[0] = atten_pair[0][i].path;
                gen_dbmlevel[0] = atten_pair[0][i].dbmlevel;
                sts = STS_OK;
                }
            else  // break out on the first good one
                {
                path[0] = atten_pair[0][i].path;
                gen_dbmlevel[0] = atten_pair[0][i].dbmlevel;
                sts = STS_OK;
                break;
                }
            }
        }
    else // Damn!, it's twotone
        {
        BOOL break_out_altogether = FALSE;
        path[0] = NO_ENTRY;
        path[1] = NO_ENTRY;
        for ( i = 0; i < RFMP_MAX_NUMBER_OF_PATHS; i++ )
            {
            if ( ! atten_pair[0][i].is_valid ) break;
            comb_item[0]      = src_gain_twotone_path[atten_pair[0][i].path].get_component (SRC_COMB_STAGE); 
            post_comb_item[0] = src_gain_twotone_path[atten_pair[0][i].path].get_component (SRC_POST_COMB_STAGE); 
            for ( j = 0; j < RFMP_MAX_NUMBER_OF_PATHS; j++ )
                {
                if ( ! atten_pair[1][j].is_valid ) break;
                comb_item[1]      = src_gain_twotone_path[atten_pair[1][j].path].get_component (SRC_COMB_STAGE); 
                post_comb_item[1] = src_gain_twotone_path[atten_pair[1][j].path].get_component (SRC_POST_COMB_STAGE); 
                if ( ( post_comb_item[1] == post_comb_item[0] ) &&
                     ( comb_item[1]      == comb_item[0] ) )
                    {
                    if ( atten_pair[0][i].gen_is_too_low ||
                         atten_pair[1][j].gen_is_too_low )
                        {
                        if ( ( path[0] == NO_ENTRY ) && ( path[1] == NO_ENTRY ) )
                            {
                            path[0] = atten_pair[0][i].path;
                            gen_dbmlevel[0] = atten_pair[0][i].dbmlevel;
                            path[1] = atten_pair[1][j].path;
                            gen_dbmlevel[1] = atten_pair[1][j].dbmlevel;
                            sts = STS_OK;
                            
                            // break out of inner loop if the outer one is too low
                            if ( atten_pair[0][i].gen_is_too_low ) break; 
                            }
                        }
                    else  //  break out on the first good one
                        {
                        path[0] = atten_pair[0][i].path;
                        gen_dbmlevel[0] = atten_pair[0][i].dbmlevel;
                        path[1] = atten_pair[1][j].path;
                        gen_dbmlevel[1] = atten_pair[1][j].dbmlevel;
                        sts = STS_OK;
                        break_out_altogether = TRUE;
                        break;
                        }
                    }
                }
            if ( break_out_altogether ) break;
            }
        }
    return sts;
    }
#endif // POOH

/* EXPORT FLOAT voltsToDbm(FLOAT volts)
 *
 * Done the correct way so we do not lose it on negative voltages.
 */
EXPORT FLOAT voltsToDbm (FLOAT volts)
    {
    FLOAT dbm;
    FLOAT milliwatts;
    FLOAT imped = 50.0;

    milliwatts = 1000.0 * ( (volts * volts)/imped );
    dbm = 10 * log10 (milliwatts);

    return( dbm);
    }



