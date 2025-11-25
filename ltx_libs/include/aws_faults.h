/*
**  This header file is the property of LTX Corporation.
**          Copyright 1995, LTX Corporation
**
** tmux_faults.h -- Contains fault codes index's to the fault table for the 
**                  TMUX driver
**
**  NOTE: This file is only to be used by the tool that creates the tmux_sts.h file.
**
** Revision History:
**  
**  95-08-12  ctucker   Created file.
*/
AWS_INTERNAL_ERROR
AWS_INTERNAL_ERROR_M "aws internal error (aws)"

AWS_GPIB_WRITE_TO
AWS_GPIB_WRITE_TO_M  "time out writing to gpib bus (aws)"

AWS_GPIB_READ_TO 
AWS_GPIB_READ_TO_M "time out reading from gpib bus (aws)"

AWS_NOT_INITALIZED 
AWS_NOT_INITALIZED_M "aws has not been initialized (aws)"

AWS_UNAME_NOT_FOUND
AWS_UNAME_NOT_FOUND_M "user waveform name not found (aws)"

AWS_NAME_TABLE_FULL
AWS_NAME_TABLE_FULL_M "user waveform name table full (aws)"

AWS_BAD_HW
AWS_BAD_HW_M "aws bad hardware type (aws)"

AWS_BAD_OUTPUT 
AWS_BAD_OUTPUT_M "aws bad output type (aws)"

AWS_BAD_W_MODE
AWS_BAD_W_MODE_M "aws bad waveform mode (aws)"

AWS_800_B_BAD_AMP 
AWS_800_B_BAD_AMP_M "AWS800: output B: amplitude out of range (ltx/aws)"

AWS_800_A_BAD_AMP 
AWS_800_A_BAD_AMP_M "AWS800: output A: amplitude out of range (ltx/aws)"

AWS_1000_B_BAD_AMP 
AWS_1000_B_BAD_AMP_M "AWS1000: output B: amplitude out of range (ltx/aws)"

AWS_1000_A_BAD_AMP 
AWS_1000_A_BAD_AMP_M "AWS1000: output A: amplitude out of range (ltx/aws)"

AWS_800_B_BAD_OFF 
AWS_800_B_BAD_OFF_M "AWS800: output B: offset out of range (ltx/aws)"

AWS_800_A_BAD_OFF 
AWS_800_A_BAD_OFF_M "AWS800: output A: offset out of range (ltx/aws)"

AWS_1000_B_BAD_OFF 
AWS_1000_B_BAD_OFF_M "AWS1000: output B: offset out of range (ltx/aws)"

AWS_1000_A_BAD_OFF 
AWS_1000_A_BAD_OFF_M "AWS1000: output A: offset out of range (ltx/aws)"

AWS_STORE_SS_ERR
AWS_STORE_SS_ERR_M "error storing aws state (aws)"

AWS_LOAD_SS_ERR
AWS_LOAD_SS_ERR_M "error loading state (aws)"

AWS_ALLOT_SS_ERR
AWS_ALLOT_SS_ERR_M "error allocating state (aws)"

AWS_SET_INT_CLK_IN_STD_MODE
AWS_SET_INT_CLK_IN_STD_MODE_M "internal clock can not be used with std waveforms (aws)"

AWS_SET_FREQ_IN_POLY_MODE 
AWS_SET_FREQ_IN_POLY_MODE_M "set frequency can only be used with std waveforms (aws)"

AWS_1000_BAD_TRIG
AWS_1000_BAD_TRIG_M "AWS1000: bad trigger mode (aws)"

AWS_800_BAD_TRIG
AWS_800_BAD_TRIG_M "AWS800: bad trigger mode (aws)"

AWS_1000_BAD_CLOCK
AWS_1000_BAD_CLOCK_M "AWS1000: bad clock source (aws)"

AWS_800_BAD_CLOCK
AWS_800_BAD_CLOCK_M "AWS800:  bad clock source (aws)" 

AWS_BAD_STD_WAVE
AWS_BAD_STD_WAVE_M "bad standard waveform (aws)"

AWS_SDCL_ERROR
AWS_SDCL_ERROR_M "error sending device clear to aws (aws)"

AWS_SPOLL_GPIB_ERROR
AWS_SPOLL_GPIB_ERROR_M "error polling aws (aws)"


AWS_UNKNOWN_GLOBAL_OP
AWS_UNKNOWN_GLOBAL_OP_M "global opcode not implemented (aws)"

AWS_PRESCALE_ARRAY_BAD_DIM
AWS_PRESCALE_ARRAY_BAD_DIM_M "prescale array must be 20 elements larger than float array (aws)"

AWS_BAD_WAVEFORM_NAME
AWS_BAD_WAVEFORM_NAME_M "bad waveform name (aws)"

AWS_DUPLICATE_WAVEFORM_NAME
AWS_DUPLICATE_WAVEFORM_NAME_M "duplicate waveform name (aws)"

AWS_2K_NOT_ENUF_PTS
AWS_2K_NOT_ENUF_PTS_M "AWS2000: not enough waveform data points, the minimum is 512 (aws)"

AWS_2K_MOD32_PTS
AWS_2K_MOD32_PTS_M "AWS2000: bad number of waveform data points, must be a multiple of 32 (aws)"

AWS_STS_2K_WARN
AWS_STS_2K_WARN_M "AWS2000: <Warning:> was received in reply string from aws2000 (ltx/aws)"

AWS_STS_2K_ERR 
AWS_STS_2K_ERR_M "AWS2000: <Error:> was received in reply string from aws2000 (ltx/aws)"

AWS_STS_2K_UNKN 
AWS_STS_2K_UNKN_M "AWS2000: <Unknown:> Error was received in reply string from aws2000 (ltx/aws)"


