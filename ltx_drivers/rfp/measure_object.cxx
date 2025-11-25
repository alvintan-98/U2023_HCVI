//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// measure_object.cxx  --  
//  
//  REVISION HISTORY
//      98-11-06   gjr     Created
//////////////////////////////////////////////////////////////////////

#ifdef VXWORKS
#include <intLib.h>
#endif
#include "rfp_std_lib_includes.h"
#include "measure_object.hxx"
#include "rfp_local.hxx"
#include "debug_calls.hxx"
#include "simulator_calls.hxx"
#include "rfp_util.hxx"
    
//////////////////////////////////////////////////////////
//  Bit maps for the m_meas_ctrl register
//
#define START_MEAS            0x0001
#define START_MEAS_PM_TRIGGER 0x0010

////////////////////////////////////////////////////////////////////////////////
//        SECTION: RFP_MEASURE_OBJECT
////////////////////////////////////////////////////////////////////////////////
VOID  RFP_MEASURE_OBJECT::set_next_clk_dvdr       ( LWORD dvdr ) { m_clk_dvdr.prepare(dvdr); }
VOID  RFP_MEASURE_OBJECT::set_next_samples        ( LWORD samp ) { m_samples.prepare(samp); }
VOID  RFP_MEASURE_OBJECT::set_next_meas_ctrl      ( LWORD ctl  ) { m_meas_ctrl.prepare(ctl); }
VOID  RFP_MEASURE_OBJECT::set_next_stop_meas      ( LWORD stop ) { m_stop_meas.prepare(stop); }
VOID  RFP_MEASURE_OBJECT::set_next_clr_err        ( LWORD err  ) { m_clear_err_status.prepare(err); }
VOID  RFP_MEASURE_OBJECT::set_next_fifo_prog_sts  ( LWORD sts  ) { m_fifo_prog_reg.prepare(sts); }
VOID  RFP_MEASURE_OBJECT::set_next_fifo_flags ( LWORD flags, LWORD mask )
    {
    LWORD tmp;
    tmp = get_next_fifo_flags();
    tmp &= (LWORD) (~mask & LSW_MASK);  // Zero out the bits we control
    tmp |= (LWORD) (flags & mask);      // Or in the bits we want to write
    m_fifo_flags.prepare ( tmp );
    }    
VOID  RFP_MEASURE_OBJECT::set_samples(LWORD samp)
    {
    //////Need to do it twice due to bug in hardware/////
    m_samples.write(samp & LSW_MASK);
    m_samples.write(samp & LSW_MASK);
    m_sample_num = samp;
    }
VOID  RFP_MEASURE_OBJECT::set_divider(LWORD ratio)  {m_clk_dvdr.write(ratio & LSW_MASK);}

BOOL RFP_MEASURE_OBJECT::get_overflow_flag  ( WORD hd )
    {
    return m_overflow_flag[hd-1];
    }

// The samples register is decremented to zero when we start the fifo
// Attempting to read the hardware register to determine how many samples were taken
// will always result in 0. Therefore, we read the shadow register
LWORD RFP_MEASURE_OBJECT::get_samples        ( VOID ) { return m_samples.get_shadow(); }
LWORD RFP_MEASURE_OBJECT::get_next_clk_dvdr       ( VOID ) { return m_clk_dvdr.get_next_val(); }
LWORD RFP_MEASURE_OBJECT::get_next_samples        ( VOID ) { return m_samples.get_next_val(); }
LWORD RFP_MEASURE_OBJECT::get_next_meas_ctrl_shdw ( VOID ) { return m_meas_ctrl.get_next_val(); }
LWORD RFP_MEASURE_OBJECT::get_next_stop_meas_shdw ( VOID ) { return m_stop_meas.get_next_val(); }
LWORD RFP_MEASURE_OBJECT::get_next_clr_err_shdw   ( VOID ) { return m_clear_err_status.get_next_val(); }
LWORD RFP_MEASURE_OBJECT::get_next_fifo_prog_sts  ( VOID ) { return ( (LWORD) (m_fifo_prog_reg.get_next_val() & LSW_MASK ) ); }
LWORD RFP_MEASURE_OBJECT::get_next_fifo_flags     ( VOID ) { return ( (LWORD) (m_fifo_flags.get_next_val() & LSW_MASK ) ); }
LWORD RFP_MEASURE_OBJECT::get_clk_dvdr       ( VOID ) { return m_clk_dvdr.read(); }
LWORD RFP_MEASURE_OBJECT::get_meas_ctrl_shdw ( VOID ) { return m_meas_ctrl.get_shadow(); }
LWORD RFP_MEASURE_OBJECT::get_stop_meas_shdw ( VOID ) { return m_stop_meas.get_shadow(); }
LWORD RFP_MEASURE_OBJECT::get_clr_err_shdw   ( VOID ) { return m_clear_err_status.get_shadow(); }
LWORD RFP_MEASURE_OBJECT::get_fifo_flags     ( VOID ) { return ( (LWORD) (m_fifo_flags.get_shadow() & LSW_MASK ) ); }
LWORD RFP_MEASURE_OBJECT::get_fifo_prog_sts  ( VOID ) { return ( (LWORD) (m_fifo_prog_reg.read() & LSW_MASK ) ); }
LWORD RFP_MEASURE_OBJECT::get_fifo           ( VOID ) { return ( (LWORD) (m_meas_fifo.read() & LSW_MASK ) ); }
RFP_MEASURE_MODE RFP_MEASURE_OBJECT::get_meas_mode ( VOID )
    {
    return m_cur_state.m_meas_mode;
    }
RESBW_MODE RFP_MEASURE_OBJECT::get_resbw ( VOID )
    {
    return m_cur_state.m_meas_resbw;
    }

/*-h- LWORD RFP_MEASURE_OBJECT::read_fifo_data(VOID) 
 * 
 *  Returns the result of a read of the fifo.
 *  Since the fifo is auto incrementing, interrupts which could cause a reread
 *  of the fifo are locked out.  This actually happens, so it is not just theory!!!
 */
LWORD RFP_MEASURE_OBJECT::read_fifo_data(VOID)
    {
    LWORD fifoval;
    
#ifdef VXWORKS
    int lockkey;
    lockkey = intLock();
#endif
    
    fifoval = (m_meas_fifo.read() & LSW_MASK);
    
#ifdef VXWORKS
    intUnlock(lockkey);
#endif
    return fifoval;
    }

MEAS_FIFO_STATUS RFP_MEASURE_OBJECT::read_fifo_status(VOID)
    {return((MEAS_FIFO_STATUS)(m_meas_status.read() & LSW_MASK));}

VOID  RFP_MEASURE_OBJECT::start_fifo(VOID)  {m_meas_ctrl.write(START_MEAS);}
VOID  RFP_MEASURE_OBJECT::enable_pm_measure(VOID)  {m_meas_ctrl.write(START_MEAS_PM_TRIGGER);}
VOID  RFP_MEASURE_OBJECT::stop_fifo(VOID)   {m_stop_meas.write(1);}
VOID  RFP_MEASURE_OBJECT::clear_meas_err(VOID)    {m_clear_err_status.write(1);}
VOID  RFP_MEASURE_OBJECT::conn_dvm(VOID)        {m_conn_dvm.write(1);}
VOID  RFP_MEASURE_OBJECT::disconn_dvm(VOID)        {m_conn_dvm.write(0);}
VOID  RFP_MEASURE_OBJECT::set_cal_dac_value(WORD value)  {m_cal_dac.write(value & LSW_MASK);}
FLOAT RFP_MEASURE_OBJECT::get_current_calfactor ( VOID ) { return m_cur_state.m_cur_calfactor; }
FLOAT RFP_MEASURE_OBJECT::get_current_noise_fig ( VOID ) { return m_cur_state.m_noise_fig_cal; }
FLOAT RFP_MEASURE_OBJECT::get_current_gain_bw   ( VOID ) { return m_cur_state.m_gain_bw_cal  ; }
FLOAT RFP_MEASURE_OBJECT::get_current_dut_gain  ( VOID ) { return m_cur_state.m_dut_gain     ; }
WORD  RFP_MEASURE_OBJECT::get_current_meas_path  ( VOID ) { return m_cur_state.m_meas_path; }
    
LWORD RFP_MEASURE_OBJECT:: ltx_only_set_resbw ( RESBW_MODE resbw )
    {
    m_cur_state.m_meas_resbw = resbw;
    return STS_OK;
    }


VOID RFP_MEASURE_OBJECT::get_status ( RFP_MEAS_STATUS *meas_sts )
    {
    WORD hd = get_current_head();
    meas_sts->meas_mode = m_cur_state.m_meas_mode       ;
    meas_sts->resbw     = m_cur_state.m_meas_resbw      ;
    meas_sts->samples   = m_sample_num                  ;
    meas_sts->meas_path = m_cur_state.m_meas_path       ;
    meas_sts->calfactor = m_cur_state.m_cur_calfactor   ;
    meas_sts->noise_fig = m_cur_state.m_noise_fig_cal   ;
    meas_sts->gain_bw   = m_cur_state.m_gain_bw_cal     ;
    meas_sts->dut_gain  = m_cur_state.m_dut_gain        ;
    meas_sts->overflow  = m_overflow_flag[hd-1]         ;
    }

VOID RFP_MEASURE_OBJECT::get_reg_status(RFP_STATUS *s)
    {

    strncpy(s->registers.meas_in[0].name, m_meas_input.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.meas_in[0].val = m_meas_input.read() & 0x0000ffff;

    strncpy(s->registers.meas_in[1].name, m_fltr_adc_in_mux.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.meas_in[1].val = m_fltr_adc_in_mux.read() & 0x0000ffff;
      
    strncpy(s->registers.meas_in[2].name, m_pm_flag_clk.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.meas_in[2].val = m_pm_flag_clk.read() & 0x0000ffff;
      
    strncpy(s->registers.meas_in[3].name, m_conn_dvm.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.meas_in[3].val = 0;
      
    strncpy(s->registers.meas_in[4].name, m_cal_dac.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.meas_in[4].val = 0;

    
    strncpy(s->registers.fifo[0].name, m_meas_fifo.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[0].val = m_meas_fifo.read() & 0x0000ffff;
      
    strncpy(s->registers.fifo[1].name, m_fifo_flags.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[1].val = m_fifo_flags.read() & 0x0000ffff;
      
    strncpy(s->registers.fifo[2].name, m_meas_status.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[2].val = m_meas_status.read() & 0x0000ffff;
      
    strncpy(s->registers.fifo[3].name, m_clk_dvdr.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[3].val = m_clk_dvdr.read() & 0x0000ffff;
      
    strncpy(s->registers.fifo[4].name, m_samples.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[4].val = m_samples.read() & 0x0000ffff;
      
    strncpy(s->registers.fifo[5].name, m_meas_ctrl.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[5].val = 0;
      
    strncpy(s->registers.fifo[6].name, m_stop_meas.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[6].val = 0;
      
    strncpy(s->registers.fifo[7].name, m_clear_err_status.get_reg_name(),RFP_MAX_REG_NAME_SIZE -1);
    s->registers.fifo[7].val = 0;
    }
  
LWORD RFP_MEASURE_OBJECT::init( TEXT *name, LWORD ss )
    {
    LWORD sts = STS_OK;
    LWORD hd_idx;
    RFP_BASE_OBJECT::init ( name, ss );

    // Allocate the stored states tables and Init the overflow flags
    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx ++)
        {
        m_overflow_flag[hd_idx] = FALSE;
        m_st_state[hd_idx] = new RFP_MEASURE_STATE [ss];
        if (NULL == m_st_state[hd_idx]) sts_fail ( &sts, __FILE__, __LINE__, RFP_MEMORY_ERROR);
        }
    
    
    // Too much output on these two to do debug output
    //Make all register names the same size so the status display looks good
    m_meas_fifo.init_class(RD_ACTIVE_VOL,
                           "measure_fifo   00", 0,(LWORD *)RFP_MEAS_BASE,0,NULL,NULL,rd_meas_fifo); 
    m_meas_status.init_class(RD_ACTIVE_VOL,
                           "measure_status 08", 0,(LWORD *)(RFP_MEAS_BASE+0x08),0,NULL,NULL,rd_meas_status);

    m_fifo_flags.init_class(WR_ACTIVE_VOL,
                           "fifo_flags     04", 0,(LWORD *)(RFP_MEAS_BASE+0x04),0,dbg_rd_reg,dbg_wr_reg,rd_fifo_flags,wr_fifo_flags); 
    m_fifo_prog_reg.init_class(WR_ACTIVE_VOL,
                           "fifo_prog_reg  08", 0,(LWORD *)(RFP_MEAS_BASE+0x08),0,dbg_rd_reg,dbg_wr_reg,NULL,wr_fifo_prog_reg);
    m_clk_dvdr.init_class(WR_ACTIVE_VOL,
                           "clk_divider    40", 0,(LWORD *)(RFP_MEAS_BASE+0x40),0,dbg_rd_reg,dbg_wr_reg,rd_clk_dvdr,wr_clk_dvdr); 
    m_samples.init_class(WR_ACTIVE_VOL,
                           "samples        44", 0,(LWORD *)(RFP_MEAS_BASE+0x44),0,dbg_rd_reg,dbg_wr_reg,rd_samples,wr_samples); 
    m_meas_ctrl.init_class(WR_ACTIVE_VOL,
                           "meas_ctrl      48", 0,(LWORD *)(RFP_MEAS_BASE+0x48),0,dbg_rd_reg,dbg_wr_reg,NULL,wr_meas_ctrl); 
    m_stop_meas.init_class(WR_ACTIVE_VOL,
                           "stop_meas      4c", 0,(LWORD *)(RFP_MEAS_BASE+0x4c),0,dbg_rd_reg,dbg_wr_reg,NULL,wr_stop_meas); 
    m_clear_err_status.init_class(WR_ACTIVE_VOL,
                           "clr_err_status 50", 0,(LWORD *)(RFP_MEAS_BASE+0x50),0,dbg_rd_reg,dbg_wr_reg,NULL,wr_clear_err_status); 

    m_meas_input.init_class(WR_ACTIVE_VOL,
                           "meas_input    200", 0,(LWORD *)(RFP_INP_BASE+0x00),0,dbg_rd_reg,dbg_wr_reg,rd_meas_input,wr_meas_input); 
    m_fltr_adc_in_mux.init_class(WR_ACTIVE_VOL,
                           "fltr_in_mux   204", 0,(LWORD *)(RFP_INP_BASE+0x04),0,dbg_rd_reg,dbg_wr_reg,rd_fltr_adc_in_mux,wr_fltr_adc_in_mux); 
    m_pm_flag_clk.init_class(WR_ACTIVE_VOL,
                           "ref_clk_flg   208", 0,(LWORD *)(RFP_INP_BASE+0x08),0,dbg_rd_reg,dbg_wr_reg,rd_pm_flag_clk,wr_pm_flag_clk); 
    m_conn_dvm.init_class(WR_ACTIVE_VOL,
                           "conn_dvm      20c", 0,(LWORD *)(RFP_INP_BASE+0x0c),0,dbg_rd_reg,dbg_wr_reg,rd_conn_dvm,wr_conn_dvm); 
    m_cal_dac.init_class(WR_ACTIVE_VOL,
                           "cal_dac       210", 0,(LWORD *)(RFP_INP_BASE+0x10),0,dbg_rd_reg,dbg_wr_reg,rd_cal_dac,wr_cal_dac); 
    m_phase_freq.init_class(WR_ACTIVE_VOL,
                           "phase_freq    214", 0,(LWORD *)(RFP_INP_BASE+0x014),0,dbg_rd_reg,dbg_wr_reg,rd_phase_freq,wr_phase_freq); 
    return sts;
    }

    
VOID RFP_MEASURE_OBJECT::set_meas_input(MEASURE_INPUT in)
    {
    LWORD  temp;

    temp = m_meas_input.get_shadow() & (~MI_MUX_MASK);
    m_meas_input.write(temp | (in & MI_MUX_MASK));
    }
    
VOID RFP_MEASURE_OBJECT::set_meas_input_head(VOID)
     {
     LWORD temp;
     WORD  hd_idx = get_current_head() - 1;
     
     temp = m_meas_input.get_shadow() & (~MI_HEAD_MASK);
     m_meas_input.write(temp | (hd_idx & MI_HEAD_MASK));
     }
     
VOID RFP_MEASURE_OBJECT::set_meas_input_diag(MEASURE_DIAG_INPUT in)
    {
    LWORD  temp;

    temp = m_meas_input.get_shadow() & (~DIAG_MUX_MASK);
    m_meas_input.write(temp | in);
    }
    
VOID RFP_MEASURE_OBJECT::set_meas_input_gain(PGA_INPUT_GAIN gain)
    {
    LWORD temp;

    temp =m_meas_input.get_shadow() & (~PGA_INP_GAIN_MASK);
    m_meas_input.write(temp | gain);
    }

VOID RFP_MEASURE_OBJECT::set_post_pga_filter(POST_PGA_FILTER filter)
    {
    LWORD temp;
    
    temp = m_fltr_adc_in_mux.get_shadow() & (~FILTER_MASK);
    m_fltr_adc_in_mux.write(temp | filter);
    }
    
VOID RFP_MEASURE_OBJECT::set_adc_input(ADC_INP input)
    {
    LWORD temp;
    
    temp = m_fltr_adc_in_mux.get_shadow() & (~INP_MASK);
    m_fltr_adc_in_mux.write(temp | input);
    }
            
    
VOID RFP_MEASURE_OBJECT::set_ref_clk(PM_FLAG_CLK clk)
    {
    LWORD temp;
    
    temp = m_pm_flag_clk.get_shadow() & (~CLK_MASK);
    m_pm_flag_clk.write(temp | clk);
    }

VOID RFP_MEASURE_OBJECT::set_flags(PM_FLAG_CLK flg)
    {
    LWORD temp;
    
    temp = m_pm_flag_clk.get_shadow() & (~FLAG_MASK);
    m_pm_flag_clk.write(temp | flg);
    }


VOID RFP_MEASURE_OBJECT::empty_fifo ( VOID )
    {

    while (!(read_fifo_status() & FIFO_EMPTY))
        read_fifo_data();
    }
    
LWORD RFP_MEASURE_OBJECT::init_hw ( VOID )
    {
    LWORD sts = STS_OK;
    WORD  hd;
    LWORD input_hd_mask;
    
    // We need the head for the meas_input register head mask
    hd = get_current_head();
    if ( RFP_HEAD_A == hd ) input_hd_mask = MI_HEAD_A;
    else                    input_hd_mask = MI_HEAD_B;

    m_overflow_flag[hd-1] = FALSE;
    set_meas_input_head();//To current head: Needed for reset_rfp syntax
    stop_fifo();//In case it was left running
    set_samples(1);//Any value will reset the Measure done bit in Measure status reg
    clear_meas_err();
    m_meas_input.write(MI_PC1_AUDIO | PGA_INP_GAIN_X1 | input_hd_mask);
    m_fltr_adc_in_mux.write(FILTER_32KHZ | LOWP_OUTPUT);
    set_ref_clk(SEL_RF_CLK2);
    set_divider(1);
    
    ///If Measure fifo had something left in it, then
    /// it does not get cleared. Only way to clear it is power
    /// on reset, or read it.  Since
    /// start_measurement checks for FIFO_EMPTY, will get
    ///  RFP_MEAS_FIFO_NOT_EMPTY fault when trying to make measurement
    empty_fifo();

    // Set the current state to the following defaults
    RFP_MEASURE_STATE *cur_ptr = &m_cur_state;
    assert ( NULL != cur_ptr );
    cur_ptr->init();

    sts = internal_restore_state ( cur_ptr );
        
    return sts;        
    }


LWORD RFP_MEASURE_OBJECT::check_measure_mode  ( RFP_MEASURE_MODE mode )
    {
    LWORD sts = STS_OK;
    if ( mode != m_cur_state.m_meas_mode )  sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
    return sts;
    }
    
VOID  RFP_MEASURE_OBJECT::set_pld_amp ( WORD pga_amp_setting )
    {
    PGA_INPUT_GAIN inp_gain = (PGA_INPUT_GAIN)0;
    
    m_cur_state.m_pga_amp = pga_amp_setting;

    switch ( pga_amp_setting )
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
            break;
        }
    set_meas_input_gain( inp_gain );
    }
    

LWORD RFP_MEASURE_OBJECT::activate ( WORD hd )
    {
    LWORD sts = STS_OK;
    RFP_MEASURE_STATE st;
    st.copy ( m_save_state[hd-1] );
    set_meas_input_head();
    sts = internal_restore_state ( &st );
    return sts;
    }

LWORD RFP_MEASURE_OBJECT::deactivate    ( WORD hd )
    {
    m_save_state[hd-1].copy ( m_cur_state );
    return STS_OK;
    }


// Triggers off a measurement.  An optional local var can be specified
// to load the data into later
LWORD RFP_MEASURE_OBJECT::start_measurement ( VOID )
    {
    LWORD sts =STS_OK; 
    MEAS_FIFO_STATUS m_sts;

    // This routine kicks off the sample clock and sets the
    // measure start time and the initial calfactor.
    clear_meas_err();
    m_sts = read_fifo_status();

    if(!(m_sts & FIFO_EMPTY))  	            sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_FIFO_NOT_EMPTY);
    else if (m_sts & MEAS_TIMING_ERROR)     sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_TIMING_ERROR);
    else                                    start_fifo();

    return sts;
    }

LWORD RFP_MEASURE_OBJECT::retrieve_data_from_fifo ( RFP_LOCAL_VAR *var )
    {
    FLOAT conv_raw;
    FLOAT scale_factor = 10.0/32768.0; // Scales the result to +-10.0V max
    WORD i;
    LWORD sts =STS_OK; 
    FLOAT cal_dbgain   = 0.0;
    FLOAT volt_loss    = dbToVoltageGain ( -(cal_dbgain) );
    MEAS_FIFO_STATUS fifo_sts;
    WORD hd = get_current_head();
    
    // Reads the fifo into the raw data array, and 
    // converts it into the calibrated measure data float array,
    // which is stored in the local var passed in.

    // We will not wait for the measurement to complete, but will start
    // reading the FIFO as soon as it has something in it. The overhead
    // of reading 4096 points is about 7ms (because of a 1.6us access time
    // over the PCI Bridge) which we will overlap with the data acqusition.
    for (i = 0; i < var->meas_samp ; i++)
        {
        // Make sure that there are still samples to take.
        if ( 0 == m_sample_num )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            break;
            }
        m_sample_num--;
    
        // Poll if the fifo is empty and the measurement is not complete.
        // Note that if the measurement is complete, the fifo would not get any
        // new points and would hang here.
        for ( fifo_sts = read_fifo_status(); fifo_sts & FIFO_EMPTY; fifo_sts = read_fifo_status() )
            {
            if ( fifo_sts & MEAS_COMPLETE )
                {
                printf ( "FAULT: Fifo empty at sample %d of %ld samples\n", i+1, var->meas_samp);
                sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_DATA_LOST );
                return sts;
                }
            }
    
        // Okay we are ready to read a data point.  First we have to
        // get the calfactor.  If it hasn't changed since the last read point,
        // or if we are at the start of the loop, figure the volt_loss.  We
        // do not want to do the dB to linear calculation every time, so if the
        // calfactor has not changed, then we assume 'volt_loss' is still valid.
        if ( m_cur_state.m_cur_calfactor != cal_dbgain )
            {
            // Since we want to multiply by the volt_loss (to compensate) and the
            // calfactor is the gain, we multiply by -1 before the dB to volt conversion
            cal_dbgain   = m_cur_state.m_cur_calfactor;
            volt_loss    = dbToVoltageGain( -(cal_dbgain) );
            }
        m_raw_data[i].volt_loss = volt_loss;
        m_raw_data[i].data      = read_fifo_data();   // get data point
        conv_raw = ((FLOAT)( (COUNT)(m_raw_data[i].data) ) * scale_factor );
        var->meas_data[i] = conv_raw * volt_loss;
        
        // Check for overflow -- if it is 95% of full scale
        if ( (9.5 < conv_raw) || (-9.5 > conv_raw) )  m_overflow_flag[hd-1] = TRUE;
        }

    return(sts);
    }

// Combines in a single step the triggering off of the measurement and
// the collection of data
LWORD RFP_MEASURE_OBJECT::make_measurement ( RFP_LOCAL_VAR *var )   
    {
    LWORD sts =STS_OK;
    if ( STS_OK == sts ) sts = start_measurement ();
    if ( STS_OK == sts ) sts = retrieve_data_from_fifo( var );
    return(sts);
    }
    

VOID RFP_MEASURE_OBJECT::update_measure_calfactor ( FLOAT calfactor )
    {
    m_cur_state.m_cur_calfactor = calfactor;
    }

VOID RFP_MEASURE_OBJECT::update_noise_fig_cal ( FLOAT noise_fig_cal )
    {
    m_cur_state.m_noise_fig_cal = noise_fig_cal;
    }

VOID RFP_MEASURE_OBJECT::update_gain_bw_cal ( FLOAT gain_bw_cal )
    {
    m_cur_state.m_gain_bw_cal = gain_bw_cal;
    }

VOID RFP_MEASURE_OBJECT::update_dut_gain ( FLOAT dut_gain )
    {
    m_cur_state.m_dut_gain = dut_gain;
    }

VOID RFP_MEASURE_OBJECT::update_measure_path ( WORD meas_path )
    {
    m_cur_state.m_meas_path = meas_path;
    }


// Pass it down to the member objects
LWORD RFP_MEASURE_OBJECT::store_state   ( LWORD ss )
    {
    LWORD sts = STS_OK;
    WORD  hd_idx = get_current_head() - 1;
    m_st_state[hd_idx][ss] = m_cur_state;
    return sts;
    }
    
LWORD RFP_MEASURE_OBJECT::restore_state ( LWORD ss )
    {
    LWORD sts = STS_OK;
    RFP_MEASURE_STATE *st;
    WORD  hd_idx = get_current_head() - 1;

    st = &m_st_state[hd_idx][ss];
    sts = internal_restore_state ( st );
    return sts;
    }

/*-h- LWORD RFP_MEASURE_OBJECT::internal_restore_state ( RFP_MEASURE_STATE *st ) 
 * 
 *       *st - The state to restore
 *   Restores the state pointed to.  This is called by init_hw and restore state
 *   routines
 */
LWORD RFP_MEASURE_OBJECT::internal_restore_state ( RFP_MEASURE_STATE *st )
    {
    LWORD sts = STS_OK;
    
    update_measure_calfactor ( st->m_cur_calfactor );
    update_gain_bw_cal       ( st->m_gain_bw_cal );
    update_noise_fig_cal     ( st->m_noise_fig_cal );
    update_dut_gain          ( st->m_dut_gain );
    update_measure_path      ( st->m_meas_path );
    set_pld_amp              ( st->m_pga_amp );
    sts = set_meas_type      ( st->m_port, st->m_meas_resbw, st->m_meas_mode);
    return sts;
    }
    
LWORD RFP_MEASURE_OBJECT::reinit        ( WORD hd ) {WORD h; h=hd; return STS_OK; }        

// Syntax Support
LWORD  RFP_MEASURE_OBJECT::reset_rfp( VOID ) { return STS_OK; }
LWORD  RFP_MEASURE_OBJECT::set_meas_type ( WORD port, RESBW_MODE resbw,
                                           RFP_MEASURE_MODE meas_mode   ) 
    {
    POST_PGA_FILTER filter;
    m_cur_state.m_port            = port;
    m_cur_state.m_meas_resbw      = resbw;
    m_cur_state.m_meas_mode       = meas_mode;

    // Set the lowpass filter output.  This should always be set.
    set_adc_input(LOWP_OUTPUT);

    // Set the appropriate lowpass filter.  We messed up by pooling the
    // filter with the resbw.
    if ( ((MM_FREQUENCY == meas_mode) || (MM_PHASE_NOISE == meas_mode  )) &&
         ((RFP_RESBW_USER != resbw)   && (RFP_RESBW_INTERNAL_1 != resbw)) ) // Honor these resbws
        {
        filter = FILTER_64KHZ;
        }
    else  filter = (POST_PGA_FILTER) global_resbw_tab.get_filter(resbw);
    set_post_pga_filter( filter );
    
    // Set the clock divider
    set_divider ( global_resbw_tab.get_divider (resbw) );
    set_samples ( get_mode_number_samples( meas_mode, resbw ) );

    // Clear the measure overflow flag
    WORD hd = get_current_head();
    m_overflow_flag[hd-1] = FALSE;
    
    return STS_OK;
    }

    
LWORD  RFP_MEASURE_OBJECT::meas_mode ( WORD port, RFP_MEASURE_MODE mode, RFP_LOCAL_VAR *var )
    {
    LWORD sts = STS_OK;
    RESBW_MODE resbw;
    
    if ( mode != m_cur_state.m_meas_mode )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
        }

    if ( ( STS_OK == sts ) && ( m_cur_state.m_port != port ) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_PORT_DISAGREE);
        }

    // We have to reset this here so we can do successive measures without
    // requiring a new set statement.
    resbw = m_cur_state.m_meas_resbw;

    set_samples ( get_mode_number_samples( mode, resbw ) );

    // Okay, go ahead and measure.
    if ( STS_OK == sts ) sts = make_measurement (var);
    return sts;
    }

LWORD RFP_MEASURE_OBJECT::get_mode_number_samples ( RFP_MEASURE_MODE mode,
                                                    RESBW_MODE resbw )
    {
    LWORD samp = 0;
    
    if ( MM_VECTOR_ONEPORT == mode )
        {
        // For this mode, we do 3 times as many points.  Use the resbw450
        // settling periods for resbw 112 and 28
        if ( (RFP_RESBW_28 == resbw) || (RFP_RESBW_112 == resbw) )
            {
            samp =  ( (2 * global_resbw_tab.get_meas_samples(resbw        )) +
                       (1 * global_resbw_tab.get_meas_samples(RFP_RESBW_450)) );
            }
        else samp = ( 3 * global_resbw_tab.get_meas_samples(resbw) );
        }
    else if ( MM_VECTOR_TWOPORT == mode )
        {
        // For this mode, we do 16 times as many points.  Use the resbw450
        // settling periods for resbw 112 and 28
        if ( (RFP_RESBW_28 == resbw) || (RFP_RESBW_112 == resbw) )
            {
            samp = ( (8 * global_resbw_tab.get_meas_samples(resbw        )) +
                      (8 * global_resbw_tab.get_meas_samples(RFP_RESBW_450)) );
            }
        else  samp = ( 16 * global_resbw_tab.get_meas_samples(resbw) );
        }
    else samp = ( global_resbw_tab.get_meas_samples(resbw) );

    return samp;
    }

LWORD  RFP_MEASURE_OBJECT::meas_freq ( WORD port, RFP_LOCAL_VAR *var ) 
    {
    WORD p;
    RFP_LOCAL_VAR *v;
    p = port;
    v = var;        
    return STS_OK;
    }

LWORD  RFP_MEASURE_OBJECT::ltx_only_connect_meas_to_test_port ( VOID ){return STS_OK;}
LWORD  RFP_MEASURE_OBJECT::ltx_only_connect_wbif ( WBIF_OUTPUT_OPTS opt ){WBIF_OUTPUT_OPTS o; o=opt;return STS_OK;}
LWORD  RFP_MEASURE_OBJECT::ltx_only_connect_if ( IF_OUTPUT_OPTS opt ) { IF_OUTPUT_OPTS o; o=opt;return STS_OK; }

// Every object
LWORD  RFP_MEASURE_OBJECT::ltx_only_contains_reg ( LWORD id, BOOL *has_reg )
    {
    LWORD i;
    BOOL *h;
    i = id;
    h = has_reg ;
    return STS_OK;
    }

LWORD  RFP_MEASURE_OBJECT::ltx_only_reg_write_fifo ( LWORD id, LWORD data, LWORD mask )
    {
    LWORD temp, sts=STS_OK;

    //Registers that are only write-able, ignore mask
    switch(id)
        {
        case 0x04:
          temp = m_fifo_flags.read() & ~mask;
           m_fifo_flags.write(temp | (data & mask));
          break;
        case 0x08:
          m_fifo_prog_reg.write(data);
          break;
        case 0x40:
          temp = m_clk_dvdr.read() & ~mask;
          m_clk_dvdr.write(temp | (data & mask));
          break;
        case 0x44://Needs to be written twice due to HW bug
          temp = m_samples.read() & ~mask;
          m_samples.write(temp | (data & mask));
          m_samples.write(temp | (data & mask));
          break;
        case 0x48:
          m_meas_ctrl.write(data);
          break;
        case 0x4c:
          m_stop_meas.write(data);
          break;
        case 0x50:
          m_clear_err_status.write(data);
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_REGISTER_NUMBER );
          break;
        }  
    return STS_OK;
    }
LWORD  RFP_MEASURE_OBJECT::ltx_only_reg_write_meas_in ( LWORD id, LWORD data, LWORD mask )
    {
    LWORD temp, sts=STS_OK;

    //Registers that are only write-able, ignore mask
    switch(id)
        {
        case 0x200:
          temp = m_meas_input.read() & ~mask;
          m_meas_input.write(temp | (data & mask));
          break;
        case 0x204:
          temp = m_fltr_adc_in_mux.read() & ~mask;
          m_fltr_adc_in_mux.write(temp | (data & mask));
          break;
        case 0x208:
          temp = m_pm_flag_clk.read() & ~mask;
          m_pm_flag_clk.write(temp | (data & mask));
          break;
        case 0x20c:
          m_conn_dvm.write(data);
          break;
        case 0x210:
          m_cal_dac.write(data);
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_REGISTER_NUMBER );
          break;
        }  
    return STS_OK;
    }
        
LWORD  RFP_MEASURE_OBJECT::ltx_only_reg_read ( LWORD id, LWORD *val )
    {
    LWORD sts=STS_OK;
    LWORD foo;
    foo = id; foo = *val;
    return sts;
    }
    
LWORD  RFP_MEASURE_OBJECT::ltx_only_reg_read_fifo ( LWORD id, LWORD *val )
    {
    LWORD sts=STS_OK;
    
    switch(id)
        {
        case 0x00:
          *val = m_meas_fifo.read() & 0x0000ffff;
        case 0x04:
          *val = m_fifo_flags.read() & 0x0000ffff;
          break;
        case 0x08:
          *val = m_meas_status.read() & 0x0000ffff;
          break;
        case 0x40:
          *val = m_clk_dvdr.read() & 0x0000ffff;
          break;
        case 0x44:
          *val = m_samples.read() & 0x0000ffff;
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_REGISTER_NUMBER );
          break;
        }  
        return STS_OK;
    }

LWORD  RFP_MEASURE_OBJECT::ltx_only_reg_read_meas_in ( LWORD id, LWORD *val )
    {
    LWORD sts=STS_OK;
    
    switch(id)
        {
        case 0x200:
          *val = m_meas_input.read() & 0x0000ffff;
          break;
        case 0x204:
          *val = m_fltr_adc_in_mux.read() & 0x0000ffff;
          break;
        case 0x208:
          *val = m_pm_flag_clk.read() & 0x0000ffff;
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFP_BAD_REGISTER_NUMBER );
          break;
        }  
        return STS_OK;
    }

LWORD  RFP_MEASURE_OBJECT::ltx_only_measure_raw( LWORD *samp, LWORD *data )
    {
    LWORD sts = STS_OK;
    WORD  i;
    RFP_LOCAL_VAR junk;

    LOCAL_VAR_CLEAR(&junk);
    junk.meas_samp = m_sample_num;
    
    sts = make_measurement ( &junk );
    if ( STS_OK == sts )
        {
        for(i=0; i < m_sample_num; i++)
            {
            data[i] = m_raw_data[i].data & LSW_MASK;
            }
        }
    *samp = m_sample_num;
    return(sts);
    }

 
