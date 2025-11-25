//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// simulator_calls.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef SIMULATOR_CALLS_HXX
#define SIMULATOR_CALLS_HXX

VOID init_sim ( VOID );
VOID wr_fifo_flags       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_fifo_prog_reg    (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_clk_dvdr         (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_samples          (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_meas_ctrl        (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_stop_meas        (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_clear_err_status (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_meas_input       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_fltr_adc_in_mux  (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_pm_flag_clk      (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_conn_dvm         (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_cal_dac          (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID wr_phase_freq       (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_meas_fifo        (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_meas_status      (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_fifo_flags       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_clk_dvdr         (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_samples          (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_meas_input       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_fltr_adc_in_mux  (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_pm_flag_clk      (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_conn_dvm         (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_cal_dac          (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;
VOID rd_phase_freq       (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) ;

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif  // SIMULATOR_CALLS_HXX

