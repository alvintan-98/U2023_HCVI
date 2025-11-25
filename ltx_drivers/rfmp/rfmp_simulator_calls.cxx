//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// simulator_calls.cxx  --  Function calls for 
// 
//////////////////////////////////////////////////////////////////////

#include "rfmp_std_lib_includes.h"
#include "include/tm_reg_classes.hxx"
#include "include/tm_macros.h"
#include "include/rfmp.h"
#include "rfmp_local.hxx"
#include "rfmp_measure_object.hxx"
#include "rfmp_simulator_calls.hxx"

#ifdef SIM
// We need these globals for the interrelationships between them
LWORD meas_fifo[RFMP_MAX_DIGITIZER]       = {0,0,0,0};
LWORD fifo_flags[RFMP_MAX_DIGITIZER]      = {0,0,0,0};
LWORD meas_status[RFMP_MAX_DIGITIZER]     = {FIFO_EMPTY,FIFO_EMPTY,FIFO_EMPTY,FIFO_EMPTY};
LWORD fifo_prog_reg[RFMP_MAX_DIGITIZER]   = {0,0,0,0};
LWORD samples         = 0;    	
LWORD clk_dvdr        = 0;    	
LWORD meas_ctrl       = 0;    	
LWORD stop_meas       = 0;    	
LWORD clear_err_status= 0;    
LWORD meas_input      = 0;    
LWORD fltr_adc_in_mux = 0;    
LWORD pm_flag_clk     = 0;    
LWORD conn_dvm        = 0;    
LWORD cal_dac         = 0;    
LWORD phase_freq      = 0;    

enum LAST_ACCESS_STS
    {
    MEASURE_FIFO_LAST_WRITTEN,
    MEASURE_FIFO_LAST_READ
    };

// The measure fifo will consist of a buffer and two indices which race each
// other around the fifo buffer.  When the fifo is filled up, it will increment itself
// until it reaches the cur_idx (FIFO FULL).  When the fifo is read, cur_idx
// will be incremented until it reaches last idx (FIFO EMPTY).
class MEASURE_FIFO
    {
private:
    // Fifo sim stuff
    LWORD m_fifo_buf[RFMP_MAX_SAMPLES];
    LWORD m_fifo_read_idx;
    LWORD m_fifo_write_idx;
    LWORD m_fifo_almost_empty_offset;
    LAST_ACCESS_STS m_fifo_sts;
public:
    MEASURE_FIFO ( VOID )  { reset_fifo(); }
        
    VOID reset_fifo ( VOID )
        {
        m_fifo_read_idx = 0;
        m_fifo_write_idx = 0;
        m_fifo_almost_empty_offset = 127;    // default setting from fifo
        m_fifo_sts = MEASURE_FIFO_LAST_READ; // Start fifo from empty
        }

    BOOL set_almost_empty_offset_ok ( LWORD offset )
        {
        BOOL good_input;
        if (RFMP_MAX_SAMPLES < offset) good_input = NO;
        else
            {
            good_input = YES;
            m_fifo_almost_empty_offset = offset;
            }
        return good_input;
        }
       
    BOOL fifo_empty ( VOID )
        {
        BOOL fifo_is_empty = FALSE;
        if ( ( m_fifo_read_idx        == m_fifo_write_idx ) &&
             ( MEASURE_FIFO_LAST_READ == m_fifo_sts ) )
            {
            fifo_is_empty = TRUE;
            }
        return fifo_is_empty;
        }

    BOOL fifo_full  ( VOID )
        {
        BOOL fifo_is_full = FALSE;
        if ( ( m_fifo_write_idx          == m_fifo_read_idx ) &&
             ( MEASURE_FIFO_LAST_WRITTEN == m_fifo_sts ) )
            {
            fifo_is_full = TRUE;                                   
            }
        return fifo_is_full;
        }
        
    BOOL fifo_almost_empty ( VOID )
        {
        LWORD converted_write_idx;
        LWORD pts_in_fifo;
        BOOL  fifo_almost_empty;
        
        if      ( fifo_empty() ) pts_in_fifo = 0;
        else if ( fifo_full()  ) pts_in_fifo = RFMP_MAX_SAMPLES;
        else
            {
            // if the write_idx has wrapped around, unwrap it to get the difference
            converted_write_idx = m_fifo_write_idx;
            if ( m_fifo_read_idx > m_fifo_write_idx ) converted_write_idx += RFMP_MAX_SAMPLES;
            pts_in_fifo = converted_write_idx - m_fifo_read_idx;
            }

        if (pts_in_fifo <= m_fifo_almost_empty_offset) fifo_almost_empty = TRUE ;
        else                                           fifo_almost_empty = FALSE;

        return fifo_almost_empty;
        }

   // read from the fifo.  If the fifo is empty, do not advance the read ptr
   // so we keep on reading the same value
   LWORD read_fifo ( VOID )
        {
        LWORD out_data;

        RFMP_DEBUG_REGISTER_( if (fifo_empty()) printf ( "WARNING: Fifo is empty\n"); )
        out_data = m_fifo_buf[m_fifo_read_idx];
        if ( ! fifo_empty() )
            {
            m_fifo_read_idx++;
            if ( m_fifo_read_idx == RFMP_MAX_SAMPLES ) m_fifo_read_idx = 0;
            }
           
        m_fifo_sts = MEASURE_FIFO_LAST_READ;
        return out_data;
        }

    // Write a data point to the fifo.  If it is full, do not add any more pts
    VOID add_point_to_fifo ( LWORD data_pt )
        {
        RFMP_DEBUG_REGISTER_( if ( fifo_full()) printf ( "WARNING: Fifo is full\n"); )
        if ( ! fifo_full() )
            {
            m_fifo_buf[m_fifo_write_idx] = data_pt;
            m_fifo_write_idx++;
            if ( m_fifo_write_idx == RFMP_MAX_SAMPLES )  m_fifo_write_idx = 0;
            }
            
        m_fifo_sts = MEASURE_FIFO_LAST_WRITTEN;
        }
    };

// Data is stored here before going into the fifo
LWORD adc_data_buf[RFMP_MAX_DIGITIZER][16 * RFMP_MAX_SAMPLES];
MEASURE_FIFO *sim_meas_fifo[RFMP_MAX_DIGITIZER] = {NULL,NULL,NULL,NULL};

VOID init_sim ( VOID )
    {
    for (WORD j = 0; j < RFMP_MAX_DIGITIZER; j++) sim_meas_fifo[j] = new MEASURE_FIFO ;
    }

// All non-private functions should be of the form:
// VOID foo(VOID *, LTX_REGISTER *, REG_DATA_TYPE)

// Template comment block
/*-h- VOID foo (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
 * 
 *       *data    - The pointer to fill in with data.  We do nothing.
 *       *reg_ptr - The pointer to the register
 *       type     - The type of register
 *
 *  This function does stuff
 */

PRIVATE VOID keep_compiler_happy (VOID *data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type)
    {
    WORD *a;    LTX_REGISTER *b;    REG_DATA_TYPE typ;
    a = (WORD *)data; b = reg_ptr; typ = type;
    static WORD even_odd[RFMP_MAX_DIGITIZER] = {1,1,1,1};
    
    // Initialize the simulator if necessary
    if ( NULL == sim_meas_fifo[0] ) init_sim();

    // Use every other call as a clock tick.  If there is a measurement and
    // the measure status is not complete, add another data point to
    // the fifo.
    if ( meas_ctrl & START_MEAS )
        {
        for (WORD j = 0; j < RFMP_MAX_DIGITIZER; j++)
            {
            if ( !(meas_status[j] & MEAS_COMPLETE) )
                {
                if ( 0 == samples ) printf ( "Warning, sample counter is at 0\n" );
                else if ( 1 & even_odd[j]++ ) 
                    {
                    sim_meas_fifo[j]->add_point_to_fifo ( adc_data_buf[j][samples-1] );

                    // Unset the empty flags if necessary in the measure status reg
                    meas_status[j] &= (~FIFO_EMPTY);
                    if ( !(sim_meas_fifo[j]->fifo_almost_empty()) )
                        {
                        meas_status[j] &= (~FIFO_ALMOST_EMPTY);
                        }

                    // If there are no more samples, complete the measure
                    if ( 0 == (samples-1) )
                        {
                        meas_status[j] |= MEAS_COMPLETE;
                        meas_ctrl &= ~START_MEAS;
                        }

                    // After all the register statuses are set, decrement samples
                    if (j == (RFMP_MAX_DIGITIZER-1)) samples--;
                    }
                }
            }
        }
    }

VOID wr_fifo_flags       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );

    LWORD reg_addr;
    reg_addr = (LWORD) reg_ptr->get_reg_addr();

    if      (reg_addr == (RFMP_MEAS_BASE + 0x04) ) fifo_flags[0] = *( (LWORD *)wr_data );
    else if (reg_addr == (RFMP_MEAS_BASE + 0x84) ) fifo_flags[1] = *( (LWORD *)wr_data );
    else if (reg_addr == (RFMP_MEAS_BASE + 0xa4) ) fifo_flags[2] = *( (LWORD *)wr_data );
    else if (reg_addr == (RFMP_MEAS_BASE + 0xc4) ) fifo_flags[3] = *( (LWORD *)wr_data );
    }

VOID wr_fifo_prog_reg    (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );

    LWORD reg_addr;
    reg_addr = (LWORD) reg_ptr->get_reg_addr();

    if      (reg_addr == (RFMP_MEAS_BASE + 0x08) ) fifo_prog_reg[0] = *( (LWORD *)wr_data );
    else if (reg_addr == (RFMP_MEAS_BASE + 0x88) ) fifo_prog_reg[1] = *( (LWORD *)wr_data );
    else if (reg_addr == (RFMP_MEAS_BASE + 0xa8) ) fifo_prog_reg[2] = *( (LWORD *)wr_data );
    else if (reg_addr == (RFMP_MEAS_BASE + 0xc8) ) fifo_prog_reg[3] = *( (LWORD *)wr_data );
    }

VOID wr_clk_dvdr         (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    clk_dvdr        = *( (LWORD *)wr_data );
    }

VOID wr_samples          (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    // The sample register has to be written to twice to succeed
    static LWORD previous_samples;
    if ( previous_samples == *( (LWORD *)wr_data ) )
        {
        samples = *( (LWORD *)wr_data );
        }
    else     previous_samples = *( (LWORD *)wr_data );
    }

// Create a wave with the measure params
PRIVATE VOID get_sim_meas_data ( LWORD *adc_data_buf, unsigned int& s )
    {
    FLOAT data;
    FLOAT scale_factor = 32767.0 * 0.7; // 70% full scale
    FLOAT converted_data;
    RFMP_MEAS_STATUS meas_sts = global_status_buf.meas_status;
    DOUBLE if_freq = global_resbw_tab.get_if_freq ( meas_sts.resbw );
    DOUBLE samp_freq = global_resbw_tab.get_samp_freq ( meas_sts.resbw );
    WORD   offset    = (WORD)rand_r(&s)/1000;  // Change the wave on each call
    FLOAT angle;
    FLOAT rand_max = 32767.0;
    FLOAT rand_0_to_1;
    FLOAT angle_noise;
    FLOAT angle_noise_deg = 10.0;  // 10 degrees of noise max
    
    // Figure the wave with phase noise in the waveform.
    for ( WORD i = 0; i < samples; i++ )
        {
        rand_0_to_1 = ((FLOAT)rand_r(&s)) / rand_max;
        angle_noise = (angle_noise_deg * rand_0_to_1 * 2.0 * 3.1415927) / 360;
        angle = if_freq * ( FLOAT(i + offset) * 2.0 * 3.1415927) / samp_freq;
        data = sin ( angle + angle_noise );
        converted_data = scale_factor * data;
        adc_data_buf[i] = (COUNT)converted_data ;
        }
    }

VOID wr_meas_ctrl        (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
	unsigned int s = 1;
    keep_compiler_happy ( wr_data, reg_ptr, type );
    meas_ctrl       = *( (LWORD *)wr_data );
    
    if ( meas_ctrl & START_MEAS )
        {
        for (WORD j = 0; j < RFMP_MAX_DIGITIZER; j++)
            {
            meas_status[j] &= ~MEAS_COMPLETE;
            get_sim_meas_data ( adc_data_buf[j], s );
            }
        }
    }

VOID wr_stop_meas        (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    stop_meas       = *( (LWORD *)wr_data );
    }

VOID wr_clear_err_status (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    clear_err_status= *( (LWORD *)wr_data );
    }

VOID wr_meas_input       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    meas_input      = *( (LWORD *)wr_data );
    }

VOID wr_fltr_adc_in_mux  (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    fltr_adc_in_mux = *( (LWORD *)wr_data );
    }

VOID wr_pm_flag_clk      (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    pm_flag_clk     = *( (LWORD *)wr_data );
    }

VOID wr_conn_dvm         (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    conn_dvm        = *( (LWORD *)wr_data );
    }

VOID wr_cal_dac          (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    cal_dac         = *( (LWORD *)wr_data );
    }

VOID wr_phase_freq       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( wr_data, reg_ptr, type );
    phase_freq      = *( (LWORD *)wr_data );
    }


VOID rd_meas_fifo       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    LWORD fifo_val;
    keep_compiler_happy ( rd_data, reg_ptr, type );

    LWORD reg_addr;
    WORD  idx = 0;
    reg_addr = (LWORD) reg_ptr->get_reg_addr();

    if      (reg_addr == (RFMP_MEAS_BASE + 0x00) ) idx = 0;
    else if (reg_addr == (RFMP_MEAS_BASE + 0x80) ) idx = 1;
    else if (reg_addr == (RFMP_MEAS_BASE + 0xa0) ) idx = 2;
    else if (reg_addr == (RFMP_MEAS_BASE + 0xc0) ) idx = 3;
    fifo_val = sim_meas_fifo[idx]->read_fifo();
    *( (LWORD *)rd_data ) = fifo_val;
    if ( sim_meas_fifo[idx]->fifo_empty() )        meas_status[idx] |= FIFO_EMPTY;
    }

VOID rd_meas_status     (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    LWORD reg_addr;
    WORD  idx = 0;
    reg_addr = (LWORD) reg_ptr->get_reg_addr();

    if      (reg_addr == (RFMP_MEAS_BASE + 0x08) ) idx = 0;
    else if (reg_addr == (RFMP_MEAS_BASE + 0x88) ) idx = 1;
    else if (reg_addr == (RFMP_MEAS_BASE + 0xa8) ) idx = 2;
    else if (reg_addr == (RFMP_MEAS_BASE + 0xc8) ) idx = 3;
    *( (LWORD *)rd_data ) = meas_status[idx];
    }

VOID rd_fifo_flags       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    LWORD reg_addr;
    WORD  idx = 0;
    reg_addr = (LWORD) reg_ptr->get_reg_addr();

    if      (reg_addr == (RFMP_MEAS_BASE + 0x04) ) idx = 0;
    else if (reg_addr == (RFMP_MEAS_BASE + 0x84) ) idx = 1;
    else if (reg_addr == (RFMP_MEAS_BASE + 0xa4) ) idx = 2;
    else if (reg_addr == (RFMP_MEAS_BASE + 0xc4) ) idx = 3;
    *( (LWORD *)rd_data ) = fifo_flags[idx]     ;
    }

VOID rd_clk_dvdr         (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = clk_dvdr       ;
    }

VOID rd_samples          (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = samples        ;
    }

VOID rd_meas_input       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = meas_input     ;
    }

VOID rd_fltr_adc_in_mux  (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = fltr_adc_in_mux;
    }

VOID rd_pm_flag_clk      (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = pm_flag_clk    ;
    }

VOID rd_conn_dvm         (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = conn_dvm       ;
    }

VOID rd_cal_dac          (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = cal_dac        ;
    }

VOID rd_phase_freq       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
    {
    keep_compiler_happy ( rd_data, reg_ptr, type );
    *( (LWORD *)rd_data ) = phase_freq     ;
    }
#else  // Actual Tester.  This keeps the memory small.  MINIMAL RD/WR gets us around compiler warnings.
#define MINIMAL_WR   WORD *a; LTX_REGISTER *b; REG_DATA_TYPE c; a=(WORD*)wr_data; b=reg_ptr; c=type;
#define MINIMAL_RD   WORD *a; LTX_REGISTER *b; REG_DATA_TYPE c; a=(WORD*)rd_data; b=reg_ptr; c=type;
    VOID init_sim ( VOID ){}
    VOID wr_fifo_flags       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_fifo_prog_reg    (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_clk_dvdr         (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_samples          (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_meas_ctrl        (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_stop_meas        (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_clear_err_status (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_meas_input       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_fltr_adc_in_mux  (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_pm_flag_clk      (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_conn_dvm         (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_cal_dac          (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID wr_phase_freq       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_WR }
    VOID rd_meas_fifo        (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_meas_status      (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_fifo_flags       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_clk_dvdr         (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_samples          (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_meas_input       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_fltr_adc_in_mux  (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_pm_flag_clk      (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_conn_dvm         (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_cal_dac          (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }
    VOID rd_phase_freq       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) { MINIMAL_RD }

#endif // SIM

