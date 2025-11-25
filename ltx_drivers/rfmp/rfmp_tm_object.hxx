/*
//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfmp_tm_object.hxx  --  
// 
//  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
//  00-08-15    dlr     Added 5'th RF gen
//
//////////////////////////////////////////////////////////////////////
*
*    00-08-07   dlr     Created from rfp_tm_object.hxx
*
*/

#ifdef CLASS_DOC

NAME
    RFMP_TM_OBJECT - top-level class for controlling the rfmp tm
    
BASE CLASS
    RFMP_BASE_OBJECT

DESCRIPTION
    This class initializes the various rfmp objects and dispatches to /
    coordinates among them as needed.
    
DATA TYPES

METHODS


REVISION HISTORY

    98-10-17   gjr     Created

#endif /* CLASS_DOC */

#ifndef RFMP_TM_OBJECT_HXX
#define RFMP_TM_OBJECT_HXX

#include "include/ltx_std.h"
#include "include/tm_macros.h"
#include "include/rfmp.h"
#include "rfmp_base_object.hxx"
#include "rfmp_connect_object.hxx"
#include "rfmp_th_manager.hxx"
#include "rfmp_levels_freq_object.hxx"
#include "rfmp_calfactors.hxx"
#include "rfmp_measure_object.hxx"
#include "rfmp_calculation_object.hxx"
#include "rfmp_gpib_class.hxx"
#include "rfmp_pm_object.hxx"
#include "rfmp_local.hxx"
#include "cosmlib/numeric/Random.h"
   

class RFMP_TM_OBJECT : public RFMP_BASE_OBJECT
    {
private:
    // The 'time_domain' local var is used for getting data out of the measure object.
    // It is used to return the last measurement time-domain data if requested.
    // In order for it to be used in this capacity, THE time_domain VARIABLE
    // MUST BE USED IN ALL MEASUREMENTS!!
    RFMP_LOCAL_VAR          m_time_domain[MAX_HEAD_NUM][RFMP_LTX_LOCAL_VARS_PER_HD];
    CONNECT_OBJECT         m_conn_object;
    TH_MANAGER             m_th_manager;
    LEVELS_FREQ_OBJECT     m_levels_freq_object;
    RFMP_CALFACTORS         m_calfactors;
    RFMP_MEASURE_OBJECT     m_measure_object;
    RFMP_CALCULATION_OBJECT m_calc_object;
    GPIB_BUS               m_gpib_ch0;
    GPIB_BUS               m_gpib_ch1;
    PM_OBJECT              m_pm_object;
    BOOL                   m_cal_mode[MAX_HEAD_NUM];
    BOOL                  *m_a_ss_valid;
    BOOL                  *m_b_ss_valid;
    BOOL                  *m_cur_ss_valid;
    WORD                   m_num_ss;
    WORD                 *m_2port_src[MAX_HEAD_NUM][RFMP_MAX_DIGITIZER];
    WORD                  m_2port_cur_src[MAX_HEAD_NUM][RFMP_MAX_DIGITIZER];

    LWORD sqa_enable_calfactors ( RFMP_CALFACTOR_SOURCE src,
                                  RFMP_CALFACTOR_TAB caltab, RFMP_STATUS *s );
    VOID  set_port_to_measure( WORD port );
public:
    CONSTRUCTOR RFMP_TM_OBJECT ( VOID) : RFMP_BASE_OBJECT () {}
    ~RFMP_TM_OBJECT ( VOID ) {}
    VOID init(TEXT * name, LWORD ss);

        /* Virtuals support*/
    LWORD store_state   ( LWORD ss )      ;
    LWORD restore_state ( LWORD ss, BOOL restore_all_gens )  ;
    LWORD done_head_baselines ( WORD head )          ;
    LWORD activate      ( WORD head )          ;
    LWORD deactivate    ( WORD head )          ;
    LWORD init_hw       ( VOID )          ;
    LWORD reinit    ( WORD head )          ;
    VOID  init_hw_for_inventory( VOID );

    LWORD init_board(BOOL full_reset);

    LWORD get_status(RFMP_STATUS *s);
        
        /* Direct syntax support*/
    LWORD  reset_rfmp ( RFMP_RESET_TYPE type );
    LWORD  wait_to_settle ( FLOAT timeout, BOOL *is_settled );
    LWORD  get_settle_status ( BOOL *settled ) ;
    LWORD  set_settle_time ( FLOAT settle_time );

    LWORD  enable_lo(RFMP_LO_USE type) ;
    LWORD  conn_source(RFMP_CONN_SRC_OPTIONS opt, WORD port) ;
    LWORD  conn_meas(RFMP_CONN_MEAS_OPTIONS opt, WORD port) ;
    LWORD  disconnect(RFMP_CONNECT_TYPE type, WORD port) ;
    LWORD  get_src_port_freq ( WORD port, DOUBLE *freq );
    LWORD  get_gen_freq ( RFMP_GEN_TYPE gen, DOUBLE *freq );
    LWORD  get_gen_level ( RFMP_GEN_TYPE gen, FLOAT *level );
    LWORD  fast_mode(WORD port, BOOL l1_spec, BOOL l2_spec, RFMP_RANGE_MODE mode, 
                     FLOAT maxl1, FLOAT maxl2, FLOAT minl1, FLOAT minl2 );

    LWORD  standard_mode(WORD port, BOOL use_maxl1, BOOL use_maxl2, 
                        RFMP_VOLTS_DBM max_units, FLOAT maxl1, FLOAT maxl2 ) ;
        
    LWORD  src_lev_freq(WORD port, WORD cal_port, RFMP_VOLTS_DBM units,
                        BOOL use_fl2, BOOL use_f2_offset, 
                        FLOAT level_l1, FLOAT level_l2,
                        DOUBLE freqf1, DOUBLE freqf2) ;


    LWORD  set_src_phase(WORD port, SHORT_GEN_TYPE gen_type,
                         RFMP_ANGLE_UNITS units, FLOAT phase);

    LWORD  set_digitizer_meas ( WORD port, WORD cal_port, RFMP_RESBW_MODE resbw,
                                RFMP_VOLTS_DBM units, FLOAT level,
                                DOUBLE freq, RFMP_ATTEN_PATH_MODE mode,
                                RFMP_CONN_MEAS_OPTIONS meas_type,
                                RFMP_MEASURE_MODE meas_mode) ;

    LWORD  set_freq_meas ( WORD port, RFMP_RESBW_MODE resbw, RFMP_VOLTS_DBM units, FLOAT level, 
                          DOUBLE freq, RFMP_ATTEN_PATH_MODE mode ) ;

    LWORD  set_noise_meas ( WORD port, WORD cal_port,
                            RFMP_NOISE_CALCS fig_fact, RFMP_VOLTS_DBM units, 
                            FLOAT level, DOUBLE freq ) ;

    LWORD  set_wbif_meas ( WORD port, WORD cal_port,
                           WBIF_IF_SPEC spec, DOUBLE mix_freq,
                           RFMP_VOLTS_DBM units, FLOAT level, DOUBLE freq,
                           RFMP_ATTEN_PATH_MODE mode, RFMP_MEASURE_MODE wbif_mode ) ;

    LWORD  set_clk_modulation( RFMP_CLK_GEN_TYPE clk_gen, RFMP_MODULATION_TYPES mod_typ );
    LWORD  set_clk_lvl_freq( RFMP_CLK_GEN_TYPE clk_gen, FLOAT level,
                             DOUBLE freq, RFMP_VOLTS_DBM level_flag );
    LWORD  set_clk_pa( RFMP_CLK_GEN_TYPE clk_gen, RFMP_PA_MODES pa_mode );

    LWORD  get_wbif_path_gain ( WORD port, FLOAT *gain ) ;
    LWORD  get_wbif_output_level (WORD port, RFMP_VOLTS_DBM units,FLOAT *max_output_level ); 
        
    LWORD  set_oneport_vector( WORD port, WORD cal_port, RFMP_RESBW_MODE resbw, FLOAT level,
                               DOUBLE freq, RFMP_VOLTS_DBM level_flag );

    LWORD  set_twoport_vector( WORD portA, WORD portB,
                               WORD cal_portA, WORD cal_portB,
                               RFMP_RESBW_MODE resbw, FLOAT level,
                               RFMP_VOLTS_DBM dut_gain_units, FLOAT dut_gain,
                               DOUBLE freq, RFMP_VOLTS_DBM level_flag );
        
    LWORD get_scalar_level ( WORD port, FLOAT *level, RFMP_VOLTS_DBM units );
    LWORD get_scalar_phase ( WORD port, FLOAT *phase, BOOL in_degrees );
    
    LWORD get_last_time_domain_data ( RFMP_VOLTS_DBM units, FLOAT *level, 
                                      LWORD data_pts, WORD dig )  ;
    LWORD get_last_time_domain_num_pts (LWORD *data_pts);

    LWORD  meas_scalar ( RFMP_PORT_LIST *ports, RFMP_MEASURE_MODE mode,
                         RFMP_LEVEL_CALCS calc, FLOAT level[RFMP_MAX_PORTS],
                         LWORD num_meas, WORD event = 0 ) ;

    LWORD  meas_spectrum ( RFMP_PORT_LIST *ports, RFMP_MEASURE_MODE mode, RFMP_LEVEL_CALCS calc,
             FLOAT *data_array[RFMP_MAX_PORTS], LWORD *data_pts, LWORD num_meas, WORD event = 0 );

    LWORD  meas_noise ( RFMP_PORT_LIST *ports, RFMP_NOISE_CALCS calc,
                       FLOAT level[RFMP_MAX_PORTS], LWORD num_meas, WORD event = 0 ) ;

    LWORD  meas_freq ( RFMP_PORT_LIST *ports, DOUBLE freq[RFMP_MAX_PORTS], LWORD num_meas, WORD event );

    LWORD  meas_twoport_vector ( RFMP_PORT_LIST *ports, RFMP_PORT_LIST *ports2, WORD flags,
                                 RFMP_LEVEL_CALCS calc_type, 
                                 LWORD num_meas, FLOAT result[RFMP_MAX_PORTS][2][2][2] );
        
    LWORD  meas_oneport_vector ( RFMP_PORT_LIST *ports, WORD flags,
                                 RFMP_ONEPORT_VECT_MEAS meas_type,
                                 LWORD num_meas, FLOAT result[RFMP_MAX_PORTS][2] );

    LWORD  meas_phase_noise ( RFMP_PORT_LIST *ports, DOUBLE offset_freq, 
                              RFMP_FILTER_WINDOW window, LWORD num_meas,
                              FLOAT ph_noise[RFMP_MAX_PORTS],
                              FLOAT carrier_dbm[RFMP_MAX_PORTS] );
        
        /* LTX-ONLY syntax*/
    LWORD get_cal_comment ( LWORD *comment );
    LWORD put_cal_comment ( LWORD *comment );
    LWORD prepare_calfactors ( VOID );
    LWORD write_calfactors( RFMP_CALFACTOR_TAB caltab );
    LWORD load_calfactors( RFMP_CALFACTOR_TAB caltab );
    LWORD clear_calfactors( RFMP_CALFACTOR_TAB caltab );
    LWORD enable_calfactors ( RFMP_CALFACTOR_SOURCE src, RFMP_CALFACTOR_TAB caltab );

    LWORD add_calfactor ( RFMP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                          FLOAT calfactor );
    LWORD get_calfactor ( RFMP_CALFACTOR_TAB tab, WORD port, WORD path, DOUBLE freq, 
                          RFMP_CALFACTOR_SOURCE calsrc, FLOAT *calfactor );
        
    LWORD add_oneport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                                  RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] );

    LWORD add_twoport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath,
                                  RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] );

    LWORD get_oneport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                                  RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, RFMP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] );

    LWORD get_all_oneport_cals ( WORD hd, RFMP_CALFACTOR_TAB caltab,
                                 WORD port, WORD cals_to_get, WORD rfpath,
                                 RFMP_TONE_TYPE tone_type, WORD srcpath, 
                                 DOUBLE freq, RFMP_CALFACTOR_SOURCE calsrc,
                                 FLOAT cals[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] );

    LWORD get_twoport_calfactor ( RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath,
                                  RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, RFMP_CALFACTOR_SOURCE calsrc, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] );


    LWORD set_glbl_twoport_cals ( WORD hd, WORD portA, WORD portB );
        
    LWORD get_calpath ( WORD port, RFMP_CAL_PATH_TYPE calpath_type, WORD *calpath );
        
    LWORD  disable_cal_mode (WORD head);
    LWORD  enable_cal_mode (WORD head);
    LWORD  gate_src_port ( WORD port, RFMP_GATE_MODES on_off );
    LWORD  gate_ltx_only_src_port ( WORD port, RFMP_GATE_MODES on_off );

    LWORD  set_user_resbw ( DOUBLE if_freq, POST_PGA_FILTER filter, 
                            LWORD divider, LWORD samples );

    LWORD measure_overflow ( WORD port, BOOL *overflow );

    LWORD load_data_win ( FLOAT *buf, RFMP_FILTER_WINDOW win);

        
    LWORD  add_modulation_mode ( RFMP_MODULATION_TYPES mod_typ,
                                 RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                 RFMP_CHAN_FLAG        chan_sts );

    LWORD  set_modulation_mode ( RFMP_MODULATION_TYPES mod_typ,
                                 RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                 RFMP_CHAN_FLAG        chan_sts );

    LWORD  set_am_internal_params ( RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                    DOUBLE am_int_freq, RFMP_RATIO_UNITS rat_unit, FLOAT ratio );
    LWORD  set_am_external_params ( RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                                    RFMP_AM_EXT_MODULATION_TYPE am_ext_typ, RFMP_RATIO_UNITS rat_unit, FLOAT ratio );
        
    LWORD  get_src_gen_set ( RFMP_TONE_TYPE tone_type, SHORT_GEN_TYPE gen_type,
                             RFMP_CHAN_FLAG  chan_sts, WORD *gen_set_out );
        
    LWORD  ltx_only_reg_write ( RFMP_SET_REGISTER_TYPE type,
                                LWORD id, LWORD data, LWORD mask ) ;
    LWORD  ltx_only_reg_read (RFMP_SET_REGISTER_TYPE type,
                              LWORD id, LWORD *val ) ;
    LWORD  ltx_only_gpib_init ( RFMP_GPIB_CHAN chan ) ;
    LWORD  ltx_only_gpib_listen ( RFMP_GPIB_CHAN chan, WORD addr, WORD max_bytes,
                                 TEXT *out_string ) ;
    LWORD  ltx_only_gpib_dev_clr ( RFMP_GPIB_CHAN chan, WORD adr ) ;
    LWORD  ltx_only_gpib_glbl_dev_clr ( RFMP_GPIB_CHAN chan ) ;
    LWORD  ltx_only_gpib_trigger ( RFMP_GPIB_CHAN chan, WORD adr ) ;
    LWORD  ltx_only_gpib_untalk_unlisten ( RFMP_GPIB_CHAN chan )  ;
    LWORD  ltx_only_gpib_remote_enable ( RFMP_GPIB_CHAN chan, BOOL enable ) ;
    LWORD  ltx_only_gpib_timeout ( RFMP_GPIB_CHAN chan, FLOAT timeout )  ;
    LWORD  ltx_only_gpib_talk ( RFMP_GPIB_CHAN chan, WORD addr, TEXT *str,
                                 BOOL end )  ;
    LWORD  ltx_only_gen_set ( RFMP_GEN_TYPE gen, RFMP_VOLTS_DBM units, 
                             FLOAT level, DOUBLE freq )  ;
    LWORD  ltx_only_path_set (WORD port, RFMP_GEN_TYPE gen,
                                              WORD in_path,WORD gain_path);
    
    LWORD  ltx_only_set_src_path ( WORD port, WORD gen_type, WORD path );
    LWORD  ltx_only_set_measure_path ( WORD port, WORD path );
    LWORD  ltx_only_set_component_src_path ( WORD port, RFMP_SRC_GAIN_COMPONENT pre,
                                             RFMP_SRC_GAIN_COMPONENT post);
    LWORD  ltx_only_set_component_measure_path_if ( WORD port,
                                         RFMP_MEAS_GAIN_COMPONENT port_path,
                                         RFMP_MEAS_GAIN_COMPONENT meas_path,
                                         RFMP_MEAS_GAIN_COMPONENT A2_gain,
                                         RFMP_MEAS_GAIN_COMPONENT A3_gain,
                                         RFMP_MEAS_GAIN_COMPONENT pga_gain);

    LWORD  ltx_only_set_component_measure_path_wbif ( WORD port,
                                         RFMP_MEAS_GAIN_COMPONENT port_path,
                                         RFMP_MEAS_GAIN_COMPONENT meas_path,
                                         RFMP_MEAS_GAIN_COMPONENT A9_gain);

    LWORD  ltx_only_set_wbif_path( WORD port, WORD type );

    LWORD  ltx_only_set_resbw ( RFMP_RESBW_MODE resbw ) ;

    LWORD  ltx_only_get_measure_raw_data ( WORD port, LWORD *samp, LWORD *data ) ;

    LWORD  ltx_only_set_fifo(WORD port, RFMP_LTX_FIFO flag,
                             LWORD samples, LWORD divider);
    LWORD  ltx_only_last_measure_num_pts ( LWORD *num_pts ) ;
    LWORD  ltx_only_get_measure_conv_data ( RFMP_LOCAL_VAR *var, RFMP_VOLTS_DBM units ) ;
    LWORD  ltx_only_connect_meas_to_test_port ( WORD port )  ;
    LWORD  ltx_only_connect_if ( WORD port, RFMP_IF_OUTPUT_OPTS opt )  ;

    LWORD  ltx_only_set_mod_type(RFMP_GEN_TYPE gen_type,RFMP_MODULATION_TYPES type,FLOAT depth ,DOUBLE af_freq);
    LWORD  ltx_only_set_mod_power_input(RFMP_GEN_TYPE gen_type, RFMP_MODULATION_POWER_INPUTS power_input);
    LWORD  ltx_only_set_mod_input(RFMP_GEN_TYPE gen_type, RFMP_MODULATION_INPUTS mod_input); 

    LWORD  ltx_only_twoport_cal_type_set (RFMP_CALFACTOR_TAB caltab );
    LWORD  ltx_only_twoport_cal_type_match ( RFMP_CALFACTOR_TAB caltab, BOOL *is_match );

    LWORD  ltx_only_read_last_twoport ( RFMP_VOLTS_DBM units,
                                        FLOAT meas_val[RFMP_MAX_TWOPORT_MEASUREMENTS][NUM_RFMP_COMPLEX_NUM] );
    LWORD  ltx_only_read_last_oneport ( RFMP_VOLTS_DBM units,
                                        FLOAT meas_val[RFMP_MAX_ONEPORT_MEASUREMENTS][NUM_RFMP_COMPLEX_NUM] );
    
    LWORD  ltx_only_read_quad_measure ( RFMP_SITE_NUMBER site, LWORD points, 
                                        FLOAT read_val[RFMP_RESULT_BUFFER_SIZE][RFMP_MAX_DIGITIZER] );

    LWORD  ltx_get_last_twoport_cals ( WORD port, WORD port2,
                FLOAT twoport_cal[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] );
    LWORD  ltx_get_last_oneport_cals ( WORD port,
                FLOAT oneport_cal[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] );
      };

extern  RFMP_TM_OBJECT *rfmp_tm;
extern  GPIB_BUS      *gpib0;
extern  GPIB_BUS      *gpib1;

#endif  /* RFMP_TM_OBJECT_HXX*/






 
