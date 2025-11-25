//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// measure_object.hxx  --  
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC
NAME
    RFP_MEASURE_OBJECT

BASE CLASS
    NONE

DESCRIPTION
    This class manages rfp calibrated measurements.  

DESIGN IMPLICATIONS
    * Needs a separate mechanism for performing syntax parsing and local
      array manipulations.

METHODS


REVISION HISTORY

    98-11-06   gjr     Created


#endif // CLASS_DOC


#ifndef RFP_MEASURE_OBJECT_HXX
#define RFP_MEASURE_OBJECT_HXX
#include "include/ltx_std.h"
#include "include/tm_reg_classes.hxx"
#include "include/tm_switch_classes.hxx"
#include "include/rfp.h"
#include "include/tm_tbox_lib.ph"
#include "include/tm_util.h"
#include "include/tm_data_xfer.h"
#include "rfp_base_object.hxx"
    
// Each data point must be paired with the calfactor to ensure 
// if the calfactor changes during the measure, the new calfactor
// is applied to the data correctly.
struct RFP_RAW_DATA
    {
    LWORD      data ;           // Raw from ADC
    FLOAT      volt_loss;       // Linear calfactor
    };

class RFP_MEASURE_STATE
    {
public:
    RESBW_MODE         m_meas_resbw      ;    // resbw mode 
    RFP_MEASURE_MODE   m_meas_mode       ;    // The measure mode 
    WORD               m_port            ;    // The port for error checking
    WORD               m_meas_path       ;    // The measure path
    FLOAT              m_cur_calfactor   ;    // The calfactor for this setup
    FLOAT              m_noise_fig_cal   ;    // The noise figure calfactor
    FLOAT              m_gain_bw_cal     ;    // The gain bandwidth calfactor
    FLOAT              m_dut_gain        ;    // The dut available gain      
    WORD               m_pga_amp         ;    // The pga amplifier setting

    RFP_MEASURE_STATE ( VOID ) { init (); }

    VOID init ( VOID )
        {
        m_meas_resbw      =  RFP_RESBW_28     ;  
        m_meas_mode       =  MM_SCALAR  ;
        m_port            =  1  ;
        m_meas_path       =  0  ;
        m_cur_calfactor   =  0  ;
        m_noise_fig_cal   =  0  ;
        m_gain_bw_cal     =  0  ;
        m_dut_gain        =  0  ;
        m_pga_amp         =  IF_PGA_MULTIPLY_1 ;
        }
        
    VOID copy ( RFP_MEASURE_STATE &st )
        {
        m_meas_resbw      = st.m_meas_resbw      ;  
        m_meas_mode       = st.m_meas_mode       ;
        m_port            = st.m_port            ;
        m_meas_path       = st.m_meas_path       ;
        m_cur_calfactor   = st.m_cur_calfactor   ;
        m_noise_fig_cal   = st.m_noise_fig_cal   ;
        m_gain_bw_cal     = st.m_gain_bw_cal     ;
        m_dut_gain        = st.m_dut_gain        ;
        m_pga_amp         = st.m_pga_amp         ;
        }
        
    } ;

//////////////////////////////////////////////////////////
//  Bit maps for the m_meas_ctrl register
//
#define START_MEAS            0x0001
#define START_MEAS_PM_TRIGGER 0x0010


class RFP_MEASURE_OBJECT : public RFP_BASE_OBJECT
    {
private:
    LWORD              m_sample_num      ;    // The number of samples

    ////////////////////////////////////////////////////////////////////////
    // Fifo controller registers occupy lower 16 bits of a 32 bit lword. 
    ///////////////////////////////////////////////////////////////////////
    LTX_LWORD_REGISTER m_meas_fifo       ;    // RFP_MEAS_BASE + 0x0000 (Read-only)
    LTX_LWORD_REGISTER m_fifo_flags      ;    // RFP_MEAS_BASE + 0x0004 (Read/Write)
    LTX_LWORD_REGISTER m_meas_status     ;    // RFP_MEAS_BASE + 0x0008 (Read-only  
    LTX_LWORD_REGISTER m_fifo_prog_reg   ;    // RFP_MEAS_BASE + 0x0008 (Write-only)

        
    LTX_LWORD_REGISTER m_clk_dvdr        ;    // RFP_MEAS_BASE + 0x0040 (Read/Write)	
    LTX_LWORD_REGISTER m_samples         ;    // RFP_MEAS_BASE + 0x0044 (Read/Write)	
    LTX_LWORD_REGISTER m_meas_ctrl       ;    // RFP_MEAS_BASE + 0x0048 (Write-only)	
    LTX_LWORD_REGISTER m_stop_meas       ;    // RFP_MEAS_BASE + 0x004C (Write-only)	
    LTX_LWORD_REGISTER m_clear_err_status;    // RFP_MEAS_BASE + 0x0050 (Write-only)

    LTX_LWORD_REGISTER m_meas_input      ;    // RFP_INP_BASE  + 0x0000 (R/W)
    LTX_LWORD_REGISTER m_fltr_adc_in_mux ;    // RFP_INP_BASE  + 0x0004 (R/W)
    LTX_LWORD_REGISTER m_pm_flag_clk     ;    // RFP_INP_BASE  + 0x0008 (R/W)
    LTX_LWORD_REGISTER m_conn_dvm        ;    // RFP_INP_BASE  + 0x000c (R/W)
    LTX_LWORD_REGISTER m_cal_dac         ;    // RFP_INP_BASE  + 0x0010 (R/W)

// Following register does not appear to be used and is for diagnostic purposes
// Also, dds registers not implemented since they are not used.
    LTX_LWORD_REGISTER m_phase_freq      ;    // RFP_INP_BASE  + 0x0014 (R/W)

    RFP_MEASURE_STATE  m_cur_state;
    RFP_MEASURE_STATE  *m_st_state[MAX_HEAD_NUM];
    RFP_MEASURE_STATE  m_save_state[MAX_HEAD_NUM];
        
    RFP_RAW_DATA       m_raw_data[RFP_MAX_SAMPLES];

    BOOL               m_overflow_flag[MAX_HEAD_NUM];
public:
    // Inlines
    CONSTRUCTOR RFP_MEASURE_OBJECT ( VOID ) :  RFP_BASE_OBJECT ()  { }
    ~RFP_MEASURE_OBJECT ( VOID ) { }

    VOID set_next_clk_dvdr       ( LWORD dvdr ) ;
    VOID set_next_samples        ( LWORD samp ) ;
    VOID set_next_meas_ctrl      ( LWORD ctl  ) ;
    VOID set_next_stop_meas      ( LWORD stop ) ;
    VOID set_next_clr_err        ( LWORD err  ) ;
    VOID set_next_fifo_prog_sts  ( LWORD sts  ) ;
    VOID set_next_fifo_flags ( LWORD flags, LWORD mask )        ;
    VOID set_samples(LWORD samp)        ;
    VOID set_divider(LWORD ratio)  ;
    

    BOOL  get_overflow_flag ( WORD hd ) ;

    // The samples register is decremented to zero when we start the fifo
    // Attempting to read the hardware register to determine how many samples were taken
    // will always result in 0. Therefore, we read the shadow register
    LWORD get_samples             ( VOID ) ;
    LWORD get_next_clk_dvdr       ( VOID ) ;
    LWORD get_next_samples        ( VOID ) ;
    LWORD get_next_meas_ctrl_shdw ( VOID ) ;
    LWORD get_next_stop_meas_shdw ( VOID ) ;
    LWORD get_next_clr_err_shdw   ( VOID ) ;
    LWORD get_next_fifo_prog_sts  ( VOID ) ;
    LWORD get_next_fifo_flags     ( VOID ) ;
    LWORD get_clk_dvdr       ( VOID ) ;
    LWORD get_meas_ctrl_shdw ( VOID ) ;
    LWORD get_stop_meas_shdw ( VOID ) ;
    LWORD get_clr_err_shdw   ( VOID ) ;
    LWORD get_fifo_flags     ( VOID ) ;
    LWORD get_fifo_prog_sts  ( VOID ) ;
    LWORD get_fifo           ( VOID ) ;
    RFP_MEASURE_MODE get_meas_mode      ( VOID ) ;
    RESBW_MODE get_resbw ( VOID )        ;

    LWORD read_fifo_data(VOID)  ;
    MEAS_FIFO_STATUS read_fifo_status(VOID)        ;

    VOID start_fifo(VOID)  ;
    VOID enable_pm_measure(VOID)  ;
    VOID stop_fifo(VOID)   ;
    VOID clear_meas_err(VOID)    ;
    VOID conn_dvm(VOID)        ;
    VOID disconn_dvm(VOID)        ;
    VOID set_cal_dac_value(WORD value)  ;
    FLOAT get_current_calfactor ( VOID ) ;
    FLOAT get_current_noise_fig ( VOID ) ;
    FLOAT get_current_gain_bw   ( VOID ) ;
    FLOAT get_current_dut_gain  ( VOID ) ;
    WORD get_current_meas_path  ( VOID ) ;
        
    // Prototypes:
    VOID get_status ( RFP_MEAS_STATUS *meas_sts );
    VOID get_reg_status(RFP_STATUS *s);
    LWORD init( TEXT *name, LWORD ss = 0 );
    VOID set_meas_input(MEASURE_INPUT in);
    VOID set_meas_input_head(VOID);
    VOID set_meas_input_diag(MEASURE_DIAG_INPUT in);
    VOID set_meas_input_gain(PGA_INPUT_GAIN gain);
    VOID set_post_pga_filter(POST_PGA_FILTER filter);
    VOID set_adc_input(ADC_INP input);
    VOID set_ref_clk(PM_FLAG_CLK clk);
    VOID set_flags(PM_FLAG_CLK flg);
    VOID empty_fifo ( VOID );
    LWORD init_hw ( VOID );
        
    LWORD check_measure_mode  ( RFP_MEASURE_MODE mode );
    VOID  set_pld_amp ( WORD pga_amp_setting );
    LWORD activate ( WORD hd );
    // Triggers off a measurement.  An optional local var can be specified
    // to load the data into later
    LWORD start_measurement ( VOID );
    LWORD retrieve_data_from_fifo ( RFP_LOCAL_VAR *var );
    // Combines in a single step the triggering off of the measurement and
    // the collection of data
    LWORD make_measurement ( RFP_LOCAL_VAR *var );
    VOID update_measure_path ( WORD meas_path );
    VOID update_measure_calfactor ( FLOAT calfactor );
    VOID update_gain_bw_cal   ( FLOAT gain_bw_cal );
    VOID update_noise_fig_cal ( FLOAT noise_fig_cal );
    VOID update_dut_gain      ( FLOAT dut_gain );

    // Pass it down to the member objects
    LWORD store_state   ( LWORD ss );
    LWORD restore_state ( LWORD ss );
    LWORD internal_restore_state ( RFP_MEASURE_STATE *st );   
    LWORD deactivate    ( WORD hd );
    LWORD reinit        ( WORD hd );
    // Syntax Support
    LWORD  reset_rfp( VOID );
    LWORD  set_meas_type ( WORD port, RESBW_MODE resbw, RFP_MEASURE_MODE meas_mode );
    LWORD  set_freq_meas ( WORD port, RESBW_MODE resbw, RFP_VOLTS_DBM units, 
                      FLOAT level, DOUBLE freq, RFP_ATTEN_PATH_MODE mode );
    LWORD  meas_mode ( WORD port, RFP_MEASURE_MODE mode, RFP_LOCAL_VAR *var );
    LWORD  meas_freq ( WORD port, RFP_LOCAL_VAR *var );
    LWORD  get_mode_number_samples ( RFP_MEASURE_MODE mode,  RESBW_MODE resbw );
    LWORD  ltx_only_set_resbw ( RESBW_MODE resbw );
    LWORD  ltx_only_connect_meas_to_test_port ( VOID );
    LWORD  ltx_only_connect_wbif ( WBIF_OUTPUT_OPTS opt );
    LWORD  ltx_only_connect_if ( IF_OUTPUT_OPTS opt );
    // Every object
    LWORD  ltx_only_contains_reg ( LWORD id, BOOL *has_reg );
    
    LWORD  ltx_only_reg_write_fifo ( LWORD id, LWORD data, LWORD mask );
    LWORD  ltx_only_reg_write_meas_in ( LWORD id, LWORD data, LWORD mask );
    LWORD  ltx_only_reg_read ( LWORD id, LWORD *val );
    LWORD  ltx_only_reg_read_fifo ( LWORD id, LWORD *val );
    LWORD  ltx_only_reg_read_meas_in ( LWORD id, LWORD *val );
    LWORD ltx_only_measure_raw( LWORD *samp, LWORD *data );
    };
#endif  // RFP_MEASURE_OBJECT_HXX

