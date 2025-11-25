/*
//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfp_tm_object.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
*
*    2003-02-28    jvf    SPR LTXun25509 - Added Low Jitter Clock PA syntax
*    2000-01-05    dlr    Added modulation ltx_only support.
*
*/

#ifdef CLASS_DOC

NAME
    RFP_TM_OBJECT - top-level class for controlling the rfp tm
    
BASE CLASS
    RFP_BASE_OBJECT

DESCRIPTION
    This class initializes the various rfp objects and dispatches to /
    coordinates among them as needed.
    
DATA TYPES

METHODS


REVISION HISTORY

    98-10-17   gjr     Created

#endif /* CLASS_DOC */

#ifndef RFP_TM_OBJECT_HXX
#define RFP_TM_OBJECT_HXX

#include "include/ltx_std.h"
#include "include/tm_macros.h"
#include "include/rfp.h"
#include "rfp_base_object.hxx"
#include "connect_object.hxx"
#include "th_manager.hxx"
#include "levels_freq_object.hxx"
#include "calfactors.hxx"
#include "measure_object.hxx"
#include "calculation_object.hxx"
#include "gpib_class.hxx"
#include "pm_object.hxx"
#include "rfp_local.hxx"

   

class RFP_TM_OBJECT : public RFP_BASE_OBJECT
    {
private:
    // The 'time_domain' local var is used for getting data out of the measure object.
    // It is used to return the last measurement time-domain data if requested.
    // In order for it to be used in this capacity, THE time_domain VARIABLE
    // MUST BE USED IN ALL MEASUREMENTS!!
    RFP_LOCAL_VAR          m_time_domain[MAX_HEAD_NUM][LTX_LOCAL_VARS_PER_HD];
    CONNECT_OBJECT         m_conn_object;
    TH_MANAGER             m_th_manager;
    LEVELS_FREQ_OBJECT     m_levels_freq_object;
    RFP_CALFACTORS         m_calfactors;
    RFP_MEASURE_OBJECT     m_measure_object;
    RFP_CALCULATION_OBJECT m_calc_object;
    GPIB_BUS               m_gpib_ch0;
    GPIB_BUS               m_gpib_ch1;
    PM_OBJECT              m_pm_object;
    BOOL                   m_cal_mode[MAX_HEAD_NUM];
    BOOL                  *m_a_ss_valid;
    BOOL                  *m_b_ss_valid;
    BOOL                  *m_cur_ss_valid;
    WORD                   m_num_ss;
    WORD                  *m_2port_src[MAX_HEAD_NUM];
    WORD                   m_2port_cur_src[MAX_HEAD_NUM];
        
    VOID switch_point_program ( RFP_SWITCH_PTS pts );
    LWORD sqa_enable_calfactors ( RFP_CALFACTOR_SOURCE src,
                                  RFP_CALFACTOR_TAB caltab, RFP_STATUS *s );
    LWORD sqa_standard_mode( BOOL use_maxl1 );
    LWORD sqa_src_lev_freq (RFP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
          FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2);
public:
    CONSTRUCTOR RFP_TM_OBJECT ( VOID) : RFP_BASE_OBJECT (){}
    ~RFP_TM_OBJECT ( VOID ) {}
    VOID init(TEXT * name, LWORD ss);

        /* Virtuals support*/
    LWORD store_state   ( LWORD ss )      ;
    LWORD restore_state ( LWORD ss, BOOL restore_all_gens )      ;
    LWORD done_head_baselines ( WORD head )          ;
    LWORD activate      ( WORD head )          ;
    LWORD deactivate    ( WORD head )          ;
    LWORD init_hw       ( VOID )          ;
    LWORD reinit    ( WORD head )          ;
    VOID  init_hw_for_inventory( VOID );


    LWORD init_board(BOOL full_reset);

    LWORD get_status(RFP_STATUS *s);
        
        /* Direct syntax support*/
    LWORD  reset_rfp ( RFP_RESET_TYPE type );
    LWORD  wait_to_settle ( FLOAT timeout, BOOL *is_settled );
    LWORD  get_settle_status ( BOOL *settled ) ;
    LWORD  enable_lo(RFP_LO_USE type) ;
    LWORD  conn_source(RFP_CONN_SRC_OPTIONS opt, WORD port) ;
    LWORD  conn_meas(RFP_CONN_MEAS_OPTIONS opt, WORD port) ;
    LWORD  disconnect(RFP_CONNECT_TYPE type, WORD port) ;
    LWORD  get_gen_freq ( RF_GEN_TYPE gen, DOUBLE *freq );
    LWORD  get_gen_level ( RF_GEN_TYPE gen, FLOAT *level );
    LWORD  fast_mode(BOOL l1_spec, BOOL l2_spec, RFP_RANGE_MODE mode, 
                     FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 );

    LWORD  standard_mode(BOOL use_maxl1, BOOL use_maxl2, 
                        RFP_VOLTS_DBM max_units, FLOAT maxl1, FLOAT maxl2 ) ;
        
    LWORD  src_lev_freq(RFP_VOLTS_DBM units, BOOL use_fl2, BOOL use_f2_offset, 
              FLOAT level_l1, FLOAT level_l2, DOUBLE freqf1, DOUBLE freqf2) ;
        
    LWORD  set_src_phase(SHORT_GEN_TYPE gen_type, RFP_ANGLE_UNITS units, FLOAT phase);

    LWORD  set_digitizer_meas ( RESBW_MODE resbw, RFP_VOLTS_DBM units, FLOAT level,
                                DOUBLE freq, RFP_ATTEN_PATH_MODE mode,
                                RFP_CONN_MEAS_OPTIONS meas_type,
                                RFP_MEASURE_MODE meas_mode) ;

    LWORD  set_freq_meas ( RESBW_MODE resbw, RFP_VOLTS_DBM units, FLOAT level, 
                          DOUBLE freq, RFP_ATTEN_PATH_MODE mode ) ;

    LWORD  set_noise_meas ( RFP_NOISE_CALCS fig_fact, RFP_VOLTS_DBM units, 
                           FLOAT level, DOUBLE freq ) ;

    LWORD  set_wbif_meas ( WBIF_IF_SPEC spec, DOUBLE mix_freq, RFP_VOLTS_DBM units, 
                  FLOAT level, DOUBLE freq, RFP_ATTEN_PATH_MODE mode, RFP_MEASURE_MODE wbif_mode ) ;

    LWORD  set_clk_modulation( CLK_GEN_TYPE clk_gen, RFP_MODULATION_TYPES mod_typ );
    LWORD  set_clk_lvl_freq( CLK_GEN_TYPE clk_gen, FLOAT level,
                             DOUBLE freq, RFP_VOLTS_DBM level_flag );
    LWORD  set_clk_pa( CLK_GEN_TYPE clk_gen, RFP_PA_MODES pa_mode );
    LWORD  get_wbif_path_gain ( FLOAT *gain ) ;
    LWORD  get_wbif_output_level (RFP_VOLTS_DBM units,FLOAT *max_output_level ); 
        
    LWORD  set_oneport_vector( RESBW_MODE resbw, FLOAT level, DOUBLE freq,
                               RFP_VOLTS_DBM level_flag );

    LWORD  set_twoport_vector( RESBW_MODE resbw, FLOAT level,
                               RFP_VOLTS_DBM dut_gain_units, FLOAT dut_gain,
                               DOUBLE freq, RFP_VOLTS_DBM level_flag );
        
    LWORD  meas_scalar ( RFP_MEASURE_MODE mode, RFP_LEVEL_CALCS calc, FLOAT *level,
                         LWORD num_meas, WORD event = 0 ) ;

    LWORD get_scalar_level ( FLOAT *level, RFP_VOLTS_DBM units );
    LWORD get_scalar_phase ( FLOAT *phase, BOOL in_degrees );
    
    LWORD  get_last_time_domain_data ( RFP_VOLTS_DBM units, FLOAT *level, 
                                       LWORD data_pts )  ;

    LWORD  meas_spectrum ( RFP_MEASURE_MODE mode, RFP_LEVEL_CALCS calc,
             FLOAT *data_array, LWORD *data_pts, LWORD num_meas, WORD event = 0 );

    LWORD  meas_noise ( RFP_NOISE_CALCS calc,
                       FLOAT *level, LWORD num_meas, WORD event = 0 ) ;

    LWORD  meas_freq ( DOUBLE *freq, LWORD num_meas, WORD event );

    LWORD  meas_twoport_vector ( WORD port, WORD port2, WORD flags,
                                 RFP_LEVEL_CALCS calc_type, 
                                 LWORD num_meas, FLOAT result[2][2][2] );
        
    LWORD  meas_oneport_vector ( WORD port, WORD flags,
                                 RFP_ONEPORT_VECT_MEAS meas_type,
                                 LWORD num_meas, FLOAT *result );

    LWORD  meas_phase_noise ( DOUBLE offset_freq, RFP_FILTER_WINDOW window,
                              LWORD num_meas,
                              FLOAT *ph_noise, FLOAT *carrier_dbm );
        
    /* LTX-ONLY syntax*/
    LWORD get_cal_comment ( LWORD *comment );
    LWORD put_cal_comment ( LWORD *comment );
    LWORD prepare_calfactors ( VOID );
    LWORD write_calfactors( RFP_CALFACTOR_TAB caltab );
    LWORD load_calfactors( RFP_CALFACTOR_TAB caltab );
    LWORD clear_calfactors( RFP_CALFACTOR_TAB caltab );
    LWORD enable_calfactors ( RFP_CALFACTOR_SOURCE src, RFP_CALFACTOR_TAB caltab );

    LWORD add_calfactor ( RFP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                          FLOAT calfactor );
    LWORD get_calfactor ( RFP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                          RFP_CALFACTOR_SOURCE calsrc, FLOAT *calfactor );
        
    LWORD add_oneport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] );

    LWORD add_twoport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] );

    LWORD get_oneport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, RFP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] );

    LWORD get_all_oneport_cals ( WORD hd, RFP_CALFACTOR_TAB caltab,
                                 WORD port, WORD cals_to_get, WORD rfpath,
                                 RFP_TONE_TYPE tone_type, WORD srcpath, 
                                 DOUBLE freq, RFP_CALFACTOR_SOURCE calsrc,
                                 FLOAT cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] );

    LWORD get_twoport_calfactor ( RFP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, RFP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] );

    LWORD set_glbl_twoport_cals ( WORD hd, 
                                  WORD portA, WORD portB );
        
    LWORD get_calpath ( WORD port, RFP_CAL_PATH_TYPE calpath_type, WORD *calpath );
        
    LWORD  disable_cal_mode (WORD head);
    LWORD  enable_cal_mode (WORD head);
    LWORD  gate_src_port ( WORD port, RFP_GATE_MODES on_off );
    LWORD  gate_ltx_only_src_port ( WORD port, RFP_GATE_MODES on_off );

    LWORD  set_user_resbw ( DOUBLE if_freq, POST_PGA_FILTER filter, 
                            LWORD divider, LWORD samples );

    LWORD measure_overflow ( BOOL *overflow );

    LWORD load_data_win ( FLOAT *buf, RFP_FILTER_WINDOW win);

        
    LWORD  add_modulation_mode ( RFP_MODULATION_TYPES mod_typ,
                                 RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                 RFP_CHAN_FLAG        chan_sts );

    LWORD  set_modulation_mode ( RFP_MODULATION_TYPES mod_typ,
                                 RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                 RFP_CHAN_FLAG        chan_sts );

    LWORD  set_am_internal_params ( RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                    DOUBLE am_int_freq, RFP_RATIO_UNITS rat_unit, FLOAT ratio );
    LWORD  set_am_external_params ( RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                    AM_EXT_MODULATION_TYPE am_ext_typ, RFP_RATIO_UNITS rat_unit, FLOAT ratio );
        
    LWORD  get_src_gen_set ( RFP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                             RFP_CHAN_FLAG  chan_sts, WORD *gen_set_out );
        
    LWORD  ltx_only_reg_write ( RFP_SET_REGISTER_TYPE type, LWORD id, LWORD data, LWORD mask ) ;
    LWORD  ltx_only_reg_read (RFP_SET_REGISTER_TYPE type, LWORD id, LWORD *val ) ;
    LWORD  ltx_only_gpib_init ( RFP_GPIB_CHAN chan ) ;
    LWORD  ltx_only_gpib_listen ( RFP_GPIB_CHAN chan, WORD addr,WORD max_bytes,
                                 TEXT *out_string ) ;
    LWORD  ltx_only_gpib_dev_clr ( RFP_GPIB_CHAN chan, WORD adr ) ;
    LWORD  ltx_only_gpib_glbl_dev_clr ( RFP_GPIB_CHAN chan ) ;
    LWORD  ltx_only_gpib_trigger ( RFP_GPIB_CHAN chan, WORD adr ) ;
    LWORD  ltx_only_gpib_untalk_unlisten ( RFP_GPIB_CHAN chan )  ;
    LWORD  ltx_only_gpib_remote_enable ( RFP_GPIB_CHAN chan, BOOL enable ) ;
    LWORD  ltx_only_gpib_timeout ( RFP_GPIB_CHAN chan, FLOAT timeout )  ;
    LWORD  ltx_only_gpib_talk ( RFP_GPIB_CHAN chan, WORD addr, TEXT *str,
                                 BOOL end )  ;
    LWORD  ltx_only_gen_set ( RF_GEN_TYPE gen, RFP_VOLTS_DBM units, 
                             FLOAT level, DOUBLE freq )  ;
    LWORD  ltx_only_path_set (WORD port, RF_GEN_TYPE gen,
                                              WORD in_path,WORD gain_path);
    
    LWORD  ltx_only_set_src_path ( WORD port, WORD gen_type, WORD path );
    LWORD  ltx_only_set_measure_path ( WORD port, WORD path );
    LWORD  ltx_only_set_component_src_path ( WORD port, RFP_SRC_GAIN_COMPONENT pre,
                                             RFP_SRC_GAIN_COMPONENT post);
    LWORD  ltx_only_set_component_measure_path_if ( WORD port,
                                         RFP_MEAS_GAIN_COMPONENT port_path,
                                         RFP_MEAS_GAIN_COMPONENT meas_path,
                                         RFP_MEAS_GAIN_COMPONENT A2_gain,
                                         RFP_MEAS_GAIN_COMPONENT A3_gain,
                                         RFP_MEAS_GAIN_COMPONENT pga_gain);

    LWORD  ltx_only_set_component_measure_path_wbif ( WORD port,
                                         RFP_MEAS_GAIN_COMPONENT port_path,
                                         RFP_MEAS_GAIN_COMPONENT meas_path,
                                         RFP_MEAS_GAIN_COMPONENT A9_gain);

    LWORD  ltx_only_set_wbif_path( WORD port, WORD type );
        
    LWORD  ltx_only_set_resbw ( RESBW_MODE resbw ) ;

    LWORD  ltx_only_get_measure_raw_data ( LWORD *samp, LWORD *data ) ;

    LWORD  ltx_only_set_fifo(RFP_LTX_FIFO flag, LWORD samples, LWORD divider);
    LWORD  ltx_only_last_measure_num_pts ( LWORD *num_pts ) ;
    LWORD  ltx_only_get_measure_conv_data ( RFP_LOCAL_VAR *var, RFP_VOLTS_DBM units ) ;
    LWORD  ltx_only_connect_meas_to_test_port ( VOID )  ;
    LWORD  ltx_only_connect_if ( IF_OUTPUT_OPTS opt )  ;

    LWORD  ltx_only_set_mod_type(RF_GEN_TYPE gen_type,RFP_MODULATION_TYPES type,FLOAT depth ,DOUBLE af_freq);
    LWORD  ltx_only_set_mod_power_input(RF_GEN_TYPE gen_type, RFP_MODULATION_POWER_INPUTS power_input);
    LWORD  ltx_only_set_mod_input(RF_GEN_TYPE gen_type, RFP_MODULATION_INPUTS mod_input); 

    LWORD  ltx_only_twoport_cal_type_set (RFP_CALFACTOR_TAB caltab );
    LWORD  ltx_only_twoport_cal_type_match ( RFP_CALFACTOR_TAB caltab, BOOL *is_match );

    LWORD  ltx_only_read_last_twoport ( RFP_VOLTS_DBM units,
                                        FLOAT meas_val[RFP_MAX_TWOPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM] );
    LWORD  ltx_only_read_last_oneport ( RFP_VOLTS_DBM units,
                                        FLOAT meas_val[RFP_MAX_ONEPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM] );

    LWORD  ltx_get_last_twoport_cals ( WORD port, WORD port2,
                FLOAT twoport_cal[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] );
    LWORD  ltx_get_last_oneport_cals ( WORD port,
                FLOAT oneport_cal[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] );
    };

extern  RFP_TM_OBJECT *rfp_tm;
extern  GPIB_BUS      *gpib0;
extern  GPIB_BUS      *gpib1;

#endif  /* RFP_TM_OBJECT_HXX*/






 
