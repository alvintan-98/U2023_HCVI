//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// levels_freq_object.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
/*
 *
 *    2003-02-28    jvf    SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *    2000-01-05    dlr    Added modulation ltx_only support.
 *
 */

#ifdef CLASS_DOC
NAME
    LEVELS_FREQ_OBJECT

BASE CLASS
    RFP_BASE_OBJECT

DESCRIPTION
    This class will serve as the interface one uses when setting rf-port
    output frequencies/levels.  It will control 4 or less rf generators,
    and 8 attenuator objects ( 1 per gen * 4 gen * 2 heads ).

METHODS


REVISION HISTORY

    98-10-17   gjr     Created


#endif // CLASS_DOC

#ifndef LEVELS_FREQ_OBJECT_HXX
#define LEVELS_FREQ_OBJECT_HXX

#include "include/ltx_std.h"
#include "include/rfp.h"
#include "rfp_local.hxx"
#include "rfp_base_object.hxx"
#include "rf_generator.hxx"
#include "external_attenuator.hxx"
#include "rfp_util.hxx"

// Generic function
FLOAT get_lo_sourcing_cal_delta ( DOUBLE freq );

class LEVELS_FREQ_OBJECT : public RFP_BASE_OBJECT
    {
private:
    RF_GENERATOR        m_clk_gen[NUM_CLK_GEN];  // The clock gen 'Boxes'.        
    RF_GENERATOR        m_rf_gen [NUM_RF_GEN];   // The gen 'Boxes'.        
    EXTERNAL_ATTENUATOR m_ext_att[NUM_RF_GEN];   // The head attenuator component 
    RFP_TIME_TYPE       m_settle_time_start;     // Timestamp for settle time calculations
    FLOAT               m_settle_time_duration;  // How long to settle
public:
    CONSTRUCTOR LEVELS_FREQ_OBJECT ( VOID ) : RFP_BASE_OBJECT ()  { }

    ~LEVELS_FREQ_OBJECT ( VOID )
        {
        wipe_all();
        }  

    LWORD get_status ( CONNECT_OBJECT *conn_obj, RFP_MEASURE_OBJECT *meas_obj, GPIB_BUS *bus_map[2],
                       RFP_STATUS * s);
    LWORD ltx_only_set_src_path ( CONNECT_OBJECT *conn_obj,  WORD port, WORD gen_type, WORD path );
    LWORD ltx_only_set_measure_path ( RFP_MEASURE_OBJECT *meas_obj,
                                      CONNECT_OBJECT *conn_obj, WORD port, WORD path );
    LWORD  set_wbif_meas ( RFP_CALFACTORS *cal_obj, RFP_MEASURE_OBJECT *meas_obj, 
                           WORD port, WBIF_IF_SPEC spec, DOUBLE mix_freq, 
                           RFP_VOLTS_DBM units, FLOAT level, DOUBLE freq, 
                           RFP_ATTEN_PATH_MODE mode);
    LWORD  standard_mode(CONNECT_OBJECT *conn_obj,
                         WORD port, RFP_VOLTS_DBM units,
                         BOOL use_maxl1, BOOL use_maxl2, FLOAT maxl1, FLOAT maxl2,
                         BOOL use_freq1, BOOL use_freq2, DOUBLE freqf1, DOUBLE freqf2 );
        
    LWORD src_lev_freq(RFP_CALFACTORS *cal_obj, CONNECT_OBJECT *conn_obj,
                       WORD port, RFP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
                       FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2);

    LWORD set_level_and_freq(RFP_CALFACTORS *cal_obj, CONNECT_OBJECT *conn_obj,
                             WORD port, RFP_RANGE_MODE mode, BOOL use_fl1, BOOL use_fl2, RFP_VOLTS_DBM units,
                             FLOAT level1, FLOAT level2, DOUBLE freq1, DOUBLE freq2,
                             BOOL lock_path1, BOOL lock_path2 );

    LWORD set_src_phase(CONNECT_OBJECT *conn_obj, WORD port,
                        SHORT_GEN_TYPE gen_type, FLOAT phase_rad);

    LWORD init ( TEXT *name, LWORD ss, TH_MANAGER *th, GPIB_BUS *gpib_bus[2] );

    BOOL is_gen_avail(WORD gen);
    VOID wipe_all ( VOID );
    LWORD wipe ( WORD gen );
    BOOL busy_bit_settled ( VOID );
    BOOL poll_on_busy_bit ( FLOAT timeout );
    LWORD get_generator_port_and_mode ( RF_GEN_TYPE gen, WORD *port,
                                        WORD *src_meas_mode );
    LWORD get_gen_freq  ( RF_GEN_TYPE gen, DOUBLE *freq );
    LWORD get_gen_level ( RF_GEN_TYPE gen, FLOAT *level );
    LWORD get_gen_port_level ( RF_GEN_TYPE gen, FLOAT *level );
    LWORD get_gen_atten_path ( RF_GEN_TYPE gen, WORD *path );
    LWORD get_gen_conn_sts   ( RF_GEN_TYPE gen, RF_GEN_SHORT_STS *conn_sts );
    LWORD set_measure_hdw ( WORD resbw, FLOAT maxdbmlevel, DOUBLE freq, WORD mode );
    LWORD update_gen_port ( WORD port, RF_GEN_TYPE gen, WORD src_meas_mode );
    LWORD set_port_gate_off ( WORD port, RFP_CONNECT_TYPE type, CONNECT_OBJECT *conn_obj );
    LWORD disconnect_mod ( WORD port, RFP_CONNECT_TYPE type,
                           CONNECT_OBJECT *conn_obj, TH_MANAGER *th );
    LWORD store_state   ( LWORD ss );
    LWORD restore_state ( LWORD ss, WORD gen_set );
    LWORD activate      ( WORD hd );
    LWORD deactivate    ( WORD hd );
    LWORD init_hw       ( BOOL init_gen = TRUE );
    LWORD reinit(WORD hd);

    // Syntax Support
    LWORD  reset_rfp( VOID );
    LWORD  get_settle_status( BOOL *settled );

    LWORD  fast_mode(CONNECT_OBJECT *conn_obj,
                     BOOL l1_spec, BOOL l2_spec, WORD port  , RFP_RANGE_MODE mode, 
                     FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 );
        
    LWORD  shift_phase ( WORD port, RFP_ANGLE_UNITS units, BOOL use_f2, 
                         FLOAT f1_shift, FLOAT f2_shift );
    LWORD get_lo_offset_freq ( DOUBLE port_freq, DOUBLE if_freq, DOUBLE *lo_freq );
    LWORD get_port_offset_freq ( WORD port, DOUBLE *port_freq );

    LWORD  set_clk_modulation( CLK_GEN_TYPE clk_gen, RFP_MODULATION_TYPES mod_typ );
    LWORD  set_clk_lvl_freq( CLK_GEN_TYPE clk_gen, FLOAT level,
                             DOUBLE freq, RFP_VOLTS_DBM level_flag );
    LWORD  set_clk_pa( CLK_GEN_TYPE clk_gen, RFP_PA_MODES pa_mode );

    LWORD  set_measure ( WORD port, FLOAT port_dbmlevel,
                         DOUBLE if_freq, DOUBLE freq, RFP_MEASURE_PATHS meas_path );
    LWORD  set_freq_meas ( WORD port, RESBW_MODE resbw, RFP_VOLTS_DBM units, 
                           FLOAT level, DOUBLE freq, RFP_ATTEN_PATH_MODE mode );
    LWORD  set_noise_meas ( WORD port, RFP_NOISE_CALCS fig_fact, 
                            RFP_VOLTS_DBM units, FLOAT level, DOUBLE freq );

    LWORD  set_am_internal_params ( WORD gen, DOUBLE am_int_freq, 
                                    RFP_RATIO_UNITS rat_unit, FLOAT ratio );
    LWORD  set_am_external_params ( WORD gen, AM_EXT_MODULATION_TYPE am_ext_typ,
                                    RFP_RATIO_UNITS rat_unit, FLOAT ratio );
    LWORD  set_user_mod_mode ( RF_GEN_TYPE gen_type,
                               RFP_MODULATION_TYPES mod_type);

    
    // Every object
    LWORD  ltx_only_contains_reg ( LWORD id, BOOL *has_reg );
    LWORD  ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask );
    LWORD  ltx_only_reg_read ( LWORD id, LWORD *val );
    LWORD  ltx_only_gen_set ( RF_GEN_TYPE gen, RFP_VOLTS_DBM units, 
                              FLOAT level, DOUBLE freq );
    LWORD  ltx_only_gen_sts ( RF_GEN_TYPE gen, WORD *status );
    LWORD  ltx_only_gate_port ( WORD port, CONNECT_OBJECT *conn_obj,
                                RFP_GATE_MODES on_off );
    VOID   reset_time_to_settle ( FLOAT settle_time );
    LWORD  get_calpath ( WORD port, RFP_CONNECT_TYPE  conn_type,
             SHORT_GEN_TYPE gen_type, CONNECT_OBJECT *conn_obj, WORD *calpath );
    LWORD  ltx_only_set_modulation_mode ( RF_GEN_TYPE gen_type,  RFP_MODULATION_TYPES mod_type, FLOAT depth, DOUBLE af_freq );
    LWORD  ltx_only_set_modulation_power (  RFP_MODULATION_POWER_INPUTS power_input,RF_GEN_TYPE gen_type, RFP_MOD_STATE state );
    LWORD  ltx_only_set_modulation_input ( RF_GEN_TYPE gen_type,
                             RFP_MODULATION_INPUTS mod_input, TH_MANAGER *th );
    RFP_MODULATION_TYPES ltx_only_get_gen_modulation ( WORD gen )
        {
        return m_rf_gen[gen].get_mod_type();
        }
    RFP_MODULATION_INPUTS ltx_only_get_gen_mod_inputs ( WORD gen )
        {
        return m_rf_gen[gen].get_mod_input();
        }
        
};
#endif

