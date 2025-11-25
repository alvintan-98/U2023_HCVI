//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// trans_dctm.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2009-08-31 jvf   SPR 126546 - created 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef TRANS_DCTM_H
#define TRANS_DCTM_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "include/ltx_std.h"  
#include "include/translator.h"
#include "include/translator_defs.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DECLARATIONS / DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern void trans_dctm (FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp);

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STATEMENTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_connect_dctm_abus_to 0x1
#define flag_connect_dctm_abus_analog 0x2
#define flag_connect_dctm_abus_diff 0x4
#define flag_connect_dctm_abus_se 0x8
#define flag_connect_dctm_abus_kelvin 0x10

#define flag_connect_dctm_dc_to 0x1
#define flag_connect_dctm_dc_dc 0x2
#define flag_connect_dctm_dc_source 0x4
#define flag_connect_dctm_dc_measure 0x8
#define flag_connect_dctm_dc_pseudo 0x10
#define flag_connect_dctm_dc_diff 0x20
#define flag_connect_dctm_dc_se 0x40

#define flag_connect_dctm_dc_abus_dc 0x1
#define flag_connect_dctm_dc_abus_source 0x2
#define flag_connect_dctm_dc_abus_measure 0x4
#define flag_connect_dctm_dc_abus_to 0x8
#define flag_connect_dctm_dc_abus_analog 0x10
#define flag_connect_dctm_dc_abus_pseudo 0x20
#define flag_connect_dctm_dc_abus_diff 0x40
#define flag_connect_dctm_dc_abus_se 0x80
#define flag_connect_dctm_dc_abus_shorted 0x100

#define flag_connect_dctm_dc_loopback_dc 0x1
#define flag_connect_dctm_dc_loopback_source 0x2
#define flag_connect_dctm_dc_loopback_measure 0x4
#define flag_connect_dctm_dc_loopback_to 0x8
#define flag_connect_dctm_dc_loopback_loopback 0x10
#define flag_connect_dctm_dc_loopback_pseudo 0x20
#define flag_connect_dctm_dc_loopback_diff 0x40
#define flag_connect_dctm_dc_loopback_se 0x80

#define flag_connect_dctm_test_point_dc 0x1
#define flag_connect_dctm_test_point_measure 0x2
#define flag_connect_dctm_test_point_delay 0x4
#define flag_connect_dctm_test_point_acquire 0x8
#define flag_connect_dctm_test_point_point 0x10

#define flag_connect_dctm_ac_to 0x1
#define flag_connect_dctm_ac_ac 0x2
#define flag_connect_dctm_ac_source 0x4
#define flag_connect_dctm_ac_measure 0x8
#define flag_connect_dctm_ac_pseudo 0x10
#define flag_connect_dctm_ac_diff 0x20
#define flag_connect_dctm_ac_se 0x40

#define flag_connect_dctm_ac_abus_ac 0x1
#define flag_connect_dctm_ac_abus_source 0x2
#define flag_connect_dctm_ac_abus_measure 0x4
#define flag_connect_dctm_ac_abus_to 0x8
#define flag_connect_dctm_ac_abus_analog 0x10
#define flag_connect_dctm_ac_abus_pseudo 0x20
#define flag_connect_dctm_ac_abus_diff 0x40
#define flag_connect_dctm_ac_abus_se 0x80
#define flag_connect_dctm_ac_abus_shorted 0x100

#define flag_connect_dctm_ac_loopback_ac 0x1
#define flag_connect_dctm_ac_loopback_source 0x2
#define flag_connect_dctm_ac_loopback_measure 0x4
#define flag_connect_dctm_ac_loopback_to 0x8
#define flag_connect_dctm_ac_loopback_loopback 0x10
#define flag_connect_dctm_ac_loopback_pseudo 0x20
#define flag_connect_dctm_ac_loopback_diff 0x40
#define flag_connect_dctm_ac_loopback_se 0x80

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_generate_dctm___dc 0x1
#define flag_generate_dctm___triggers 0x2

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_initialize_dctm___dc 0x1
#define flag_initialize_dctm___ac 0x2

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_measure_dctm___ac 0x1
#define flag_measure_dctm___measure 0x2
#define flag_measure_dctm___amplitude 0x4
#define flag_measure_dctm___phase 0x8
#define flag_measure_dctm___tone 0x10
#define flag_measure_dctm___points 0x20
#define flag_measure_dctm___utp 0x40
#define flag_measure_dctm___max 0x80
#define flag_measure_dctm___delay 0x100
#define flag_measure_dctm___wait 0x200

//typedef struct
//{
//	unsigned long long flags;
//	double tone;
//	lword points;
//	word utp;
//	double max;
//	double delay;
//} FP_measure_dctm__;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_read_dctm_dsrc_setup_dc 0x1
#define flag_read_dctm_dsrc_setup_source 0x2
#define flag_read_dctm_dsrc_setup_range 0x4
#define flag_read_dctm_dsrc_setup_offset 0x8
#define flag_read_dctm_dsrc_setup_output 0x10

#define flag_read_dctm_dsrc_waveform_setup_dc 0x1
#define flag_read_dctm_dsrc_waveform_setup_source 0x2
#define flag_read_dctm_dsrc_waveform_setup_waveform 0x4
#define flag_read_dctm_dsrc_waveform_setup_mode 0x8
#define flag_read_dctm_dsrc_waveform_setup_start 0x10
#define flag_read_dctm_dsrc_waveform_setup_stop 0x20
#define flag_read_dctm_dsrc_waveform_setup_steps 0x40
#define flag_read_dctm_dsrc_waveform_setup_step 0x80
#define flag_read_dctm_dsrc_waveform_setup_trigger 0x100

#define flag_read_dctm_dsrc_constraints_dc 0x1
#define flag_read_dctm_dsrc_constraints_source 0x2
#define flag_read_dctm_dsrc_constraints_range 0x4
#define flag_read_dctm_dsrc_constraints_offset 0x8
#define flag_read_dctm_dsrc_constraints_min_d1 0x10
#define flag_read_dctm_dsrc_constraints_max_d1 0x20
#define flag_read_dctm_dsrc_constraints_min_d2 0x40
#define flag_read_dctm_dsrc_constraints_max_d2 0x80

#define flag_read_dctm_dsrc_waveform_constraints_dc 0x1
#define flag_read_dctm_dsrc_waveform_constraints_source 0x2
#define flag_read_dctm_dsrc_waveform_constraints_waveform 0x4
#define flag_read_dctm_dsrc_waveform_constraints_steps 0x8
#define flag_read_dctm_dsrc_waveform_constraints_min_l 0x10
#define flag_read_dctm_dsrc_waveform_constraints_max_l 0x20
#define flag_read_dctm_dsrc_waveform_constraints_step 0x40
#define flag_read_dctm_dsrc_waveform_constraints_min_d 0x80
#define flag_read_dctm_dsrc_waveform_constraints_max_d 0x100

#define flag_read_dctm_dmsr_capture_dc 0x1
#define flag_read_dctm_dmsr_capture_measure 0x2
#define flag_read_dctm_dmsr_capture_capture 0x4
#define flag_read_dctm_dmsr_capture_dut 0x8
#define flag_read_dctm_dmsr_capture_diff 0x10
#define flag_read_dctm_dmsr_capture_high 0x20
#define flag_read_dctm_dmsr_capture_low 0x40
#define flag_read_dctm_dmsr_capture_source 0x80
#define flag_read_dctm_dmsr_capture_points 0x100
#define flag_read_dctm_dmsr_capture_timeout 0x200
#define flag_read_dctm_dmsr_capture_into 0x400
#define flag_read_dctm_dmsr_capture_clipping 0x800

//typedef struct
//{
//	unsigned long long flags;
//	double timeout;
//} FP_read_dctm_dmsr_capture;

#define flag_read_dctm_dmsr_setup_dc 0x1
#define flag_read_dctm_dmsr_setup_measure 0x2
#define flag_read_dctm_dmsr_setup_range 0x4
#define flag_read_dctm_dmsr_setup_filter 0x8

#define flag_read_dctm_dmsr_capture_setup_dc 0x1
#define flag_read_dctm_dmsr_capture_setup_measure 0x2
#define flag_read_dctm_dmsr_capture_setup_capture 0x4
#define flag_read_dctm_dmsr_capture_setup_points 0x8
#define flag_read_dctm_dmsr_capture_setup_average 0x10
#define flag_read_dctm_dmsr_capture_setup_acquire 0x20
#define flag_read_dctm_dmsr_capture_setup_delay 0x40
#define flag_read_dctm_dmsr_capture_setup_trigger 0x80

#define flag_read_dctm_dmsr_capture_constraints_dc 0x1
#define flag_read_dctm_dmsr_capture_constraints_measure 0x2
#define flag_read_dctm_dmsr_capture_constraints_capture 0x4
#define flag_read_dctm_dmsr_capture_constraints_points 0x8
#define flag_read_dctm_dmsr_capture_constraints_average 0x10
#define flag_read_dctm_dmsr_capture_constraints_acquire 0x20
#define flag_read_dctm_dmsr_capture_constraints_delay 0x40
#define flag_read_dctm_dmsr_capture_constraints_min_l1 0x80
#define flag_read_dctm_dmsr_capture_constraints_max_l1 0x100
#define flag_read_dctm_dmsr_capture_constraints_min_l2 0x200
#define flag_read_dctm_dmsr_capture_constraints_max_l2 0x400
#define flag_read_dctm_dmsr_capture_constraints_min_d 0x800
#define flag_read_dctm_dmsr_capture_constraints_max_d 0x1000

#define flag_read_dctm_dmsr_constraints_dc 0x1
#define flag_read_dctm_dmsr_constraints_measure 0x2
#define flag_read_dctm_dmsr_constraints_range 0x4
#define flag_read_dctm_dmsr_constraints_min 0x8
#define flag_read_dctm_dmsr_constraints_max 0x10

#define flag_read_dctm_asrc_setup_ac 0x1
#define flag_read_dctm_asrc_setup_source 0x2
#define flag_read_dctm_asrc_setup_range 0x4
#define flag_read_dctm_asrc_setup_offset 0x8

#define flag_read_dctm_asrc_waveform_setup_ac 0x1
#define flag_read_dctm_asrc_waveform_setup_source 0x2
#define flag_read_dctm_asrc_waveform_setup_waveform 0x4
#define flag_read_dctm_asrc_waveform_setup_frequency 0x8
#define flag_read_dctm_asrc_waveform_setup_amplitude 0x10
#define flag_read_dctm_asrc_waveform_setup_phase 0x20
#define flag_read_dctm_asrc_waveform_setup_dc 0x40
#define flag_read_dctm_asrc_waveform_setup_trigger 0x80

#define flag_read_dctm_asrc_constraints_ac 0x1
#define flag_read_dctm_asrc_constraints_source 0x2
#define flag_read_dctm_asrc_constraints_range 0x4
#define flag_read_dctm_asrc_constraints_range_max 0x8
#define flag_read_dctm_asrc_constraints_offset 0x10
#define flag_read_dctm_asrc_constraints_offset_max 0x20

#define flag_read_dctm_asrc_waveform_constraints_ac 0x1
#define flag_read_dctm_asrc_waveform_constraints_source 0x2
#define flag_read_dctm_asrc_waveform_constraints_waveform 0x4
#define flag_read_dctm_asrc_waveform_constraints_frequency 0x8
#define flag_read_dctm_asrc_waveform_constraints_frequency_max 0x10
#define flag_read_dctm_asrc_waveform_constraints_amplitude 0x20
#define flag_read_dctm_asrc_waveform_constraints_amplitude_max 0x40
#define flag_read_dctm_asrc_waveform_constraints_dc 0x80
#define flag_read_dctm_asrc_waveform_constraints_dc_max 0x100

#define flag_read_dctm_amsr_capture_ac 0x1
#define flag_read_dctm_amsr_capture_measure 0x2
#define flag_read_dctm_amsr_capture_capture 0x4
#define flag_read_dctm_amsr_capture_timeout 0x8
#define flag_read_dctm_amsr_capture_into 0x10
#define flag_read_dctm_amsr_capture_clipping 0x20

//typedef struct
//{
//	unsigned long long flags;
//	double timeout;
//} FP_read_dctm_amsr_capture;

#define flag_read_dctm_amsr_setup_ac 0x1
#define flag_read_dctm_amsr_setup_measure 0x2
#define flag_read_dctm_amsr_setup_range 0x4
#define flag_read_dctm_amsr_setup_filter 0x8
#define flag_read_dctm_amsr_setup_delay 0x10

#define flag_read_dctm_amsr_capture_setup_ac 0x1
#define flag_read_dctm_amsr_capture_setup_measure 0x2
#define flag_read_dctm_amsr_capture_setup_capture 0x4
#define flag_read_dctm_amsr_capture_setup_rate 0x8
#define flag_read_dctm_amsr_capture_setup_points 0x10

#define flag_read_dctm_amsr_constraints_ac 0x1
#define flag_read_dctm_amsr_constraints_measure 0x2
#define flag_read_dctm_amsr_constraints_range 0x4
#define flag_read_dctm_amsr_constraints_range_max 0x8
#define flag_read_dctm_amsr_constraints_filter 0x10
#define flag_read_dctm_amsr_constraints_filter_max 0x20

#define flag_read_dctm_amsr_capture_constraints_ac 0x1
#define flag_read_dctm_amsr_capture_constraints_measure 0x2
#define flag_read_dctm_amsr_capture_constraints_capture 0x4
#define flag_read_dctm_amsr_capture_constraints_rate 0x8
#define flag_read_dctm_amsr_capture_constraints_rate_max 0x10
#define flag_read_dctm_amsr_capture_constraints_points 0x20
#define flag_read_dctm_amsr_capture_constraints_points_max 0x40
#define flag_read_dctm_amsr_capture_constraints_delay 0x80
#define flag_read_dctm_amsr_capture_constraints_delay_max 0x100

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_set_dctm_dsrc_config_config 0x1
#define flag_set_dctm_dsrc_config_dc 0x2
#define flag_set_dctm_dsrc_config_source 0x4
#define flag_set_dctm_dsrc_config_pseudo 0x8
#define flag_set_dctm_dsrc_config_differential 0x10

#define flag_set_dctm_dsrc_offset_dc 0x1
#define flag_set_dctm_dsrc_offset_source 0x2
#define flag_set_dctm_dsrc_offset_offset 0x4
#define flag_set_dctm_dsrc_offset_to 0x8
#define flag_set_dctm_dsrc_offset_value 0x10
#define flag_set_dctm_dsrc_offset_ground 0x20

//typedef struct
//{
//	unsigned long long flags;
//	double value;
//} FP_set_dctm_dsrc_offset;

#define flag_set_dctm_dsrc_output_dc 0x1
#define flag_set_dctm_dsrc_output_source 0x2
#define flag_set_dctm_dsrc_output_to 0x4
#define flag_set_dctm_dsrc_output_max 0x8

//typedef struct
//{
//	unsigned long long flags;
//	double to;
//	double max;
//} FP_set_dctm_dsrc_output;

#define flag_set_dctm_dsrc_waveform_dc 0x1
#define flag_set_dctm_dsrc_waveform_source 0x2
#define flag_set_dctm_dsrc_waveform_ramp 0x4
#define flag_set_dctm_dsrc_waveform_triangle 0x8
#define flag_set_dctm_dsrc_waveform_start 0x10
#define flag_set_dctm_dsrc_waveform_stop 0x20
#define flag_set_dctm_dsrc_waveform_steps 0x40
#define flag_set_dctm_dsrc_waveform_step 0x80
#define flag_set_dctm_dsrc_waveform_max 0x100

//typedef struct
//{
//	unsigned long long flags;
//	double start;
//	double stop;
//	lword steps;
//	double step;
//	double max;
//} FP_set_dctm_dsrc_waveform;

#define flag_set_dctm_dmsr_config_config 0x1
#define flag_set_dctm_dmsr_config_dc 0x2
#define flag_set_dctm_dmsr_config_measure 0x4
#define flag_set_dctm_dmsr_config_direct 0x8
#define flag_set_dctm_dmsr_config_offset 0x10
#define flag_set_dctm_dmsr_config_dut 0x20
#define flag_set_dctm_dmsr_config_null 0x40
#define flag_set_dctm_dmsr_config_diff 0x80
#define flag_set_dctm_dmsr_config_se 0x100
#define flag_set_dctm_dmsr_config_pos 0x200
#define flag_set_dctm_dmsr_config_neg 0x400

#define flag_set_dctm_dmsr_range_dc 0x1
#define flag_set_dctm_dmsr_range_measure 0x2
#define flag_set_dctm_dmsr_range_range 0x4

/*typedef struct
{
	unsigned long long flags;
	double range;
} FP_set_dctm_dmsr_range;*/

#define flag_set_dctm_dmsr_filter_dc 0x1
#define flag_set_dctm_dmsr_filter_measure 0x2
#define flag_set_dctm_dmsr_filter_lowpass 0x4
#define flag_set_dctm_dmsr_filter_filter 0x8

/*typedef struct
{
	unsigned long long flags;
	double filter;
} FP_set_dctm_dmsr_filter;*/

#define flag_set_dctm_dmsr_capture_dc 0x1
#define flag_set_dctm_dmsr_capture_measure 0x2
#define flag_set_dctm_dmsr_capture_capture 0x4
#define flag_set_dctm_dmsr_capture_points 0x8
#define flag_set_dctm_dmsr_capture_average 0x10
#define flag_set_dctm_dmsr_capture_acquire 0x20
#define flag_set_dctm_dmsr_capture_samples 0x40
#define flag_set_dctm_dmsr_capture_delay 0x80

/*typedef struct
{
	unsigned long long flags;
	lword points;
	lword samples;
	double delay;
} FP_set_dctm_dmsr_capture;*/

#define flag_set_dctm_asrc_offset_ac 0x1
#define flag_set_dctm_asrc_offset_source 0x2
#define flag_set_dctm_asrc_offset_offset 0x4

/*typedef struct
{
	unsigned long long flags;
	double offset;
} FP_set_dctm_asrc_offset;*/

#define flag_set_dctm_asrc_waveform_ac 0x1
#define flag_set_dctm_asrc_waveform_source 0x2
#define flag_set_dctm_asrc_waveform_waveform 0x4
#define flag_set_dctm_asrc_waveform_frequency 0x8
#define flag_set_dctm_asrc_waveform_amplitude 0x10
#define flag_set_dctm_asrc_waveform_phase 0x20
#define flag_set_dctm_asrc_waveform_dc 0x40
#define flag_set_dctm_asrc_waveform_max 0x80

/*typedef struct
{
	unsigned long long flags;
	double frequency;
	double amplitude;
	double phase;
	double dc;
	double max;
} FP_set_dctm_asrc_waveform;*/

#define flag_set_dctm_amsr_config_config 0x1
#define flag_set_dctm_amsr_config_ac 0x2
#define flag_set_dctm_amsr_config_measure 0x4
#define flag_set_dctm_amsr_config_direct 0x8
#define flag_set_dctm_amsr_config_null 0x10

#define flag_set_dctm_amsr_range_ac 0x1
#define flag_set_dctm_amsr_range_measure 0x2
#define flag_set_dctm_amsr_range_range 0x4

/*typedef struct
{
	unsigned long long flags;
	double range;
} FP_set_dctm_amsr_range;*/

#define flag_set_dctm_amsr_filter_ac 0x1
#define flag_set_dctm_amsr_filter_measure 0x2
#define flag_set_dctm_amsr_filter_lowpass 0x4
#define flag_set_dctm_amsr_filter_filter 0x8

/*typedef struct
{
	unsigned long long flags;
	double filter;
} FP_set_dctm_amsr_filter;*/

#define flag_set_dctm_amsr_clock_ac 0x1
#define flag_set_dctm_amsr_clock_measure1 0x2
#define flag_set_dctm_amsr_clock_to 0x4
#define flag_set_dctm_amsr_clock_clock 0x8
#define flag_set_dctm_amsr_clock_measure2 0x10
#define flag_set_dctm_amsr_clock_at 0x20
#define flag_set_dctm_amsr_clock_source 0x40
#define flag_set_dctm_amsr_clock_wait 0x80

/*typedef struct
{
	unsigned long long flags;
	double at;
} FP_set_dctm_amsr_clock;*/

#define flag_set_dctm_amsr_capture_ac 0x1
#define flag_set_dctm_amsr_capture_measure 0x2
#define flag_set_dctm_amsr_capture_capture 0x4
#define flag_set_dctm_amsr_capture_points 0x8
#define flag_set_dctm_amsr_capture_utp 0x10
#define flag_set_dctm_amsr_capture_tone 0x20

/*typedef struct
{
	unsigned long long flags;
	lword points;
	word utp;
	double tone;
} FP_set_dctm_amsr_capture;*/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_start_dctm_dc_dc 0x1
#define flag_start_dctm_dc_source 0x2
#define flag_start_dctm_dc_measure 0x4
#define flag_start_dctm_dc_step 0x8
#define flag_start_dctm_dc_sync 0x10
#define flag_start_dctm_dc_syncref 0x20
#define flag_start_dctm_dc_triggers 0x40
#define flag_start_dctm_dc_times 0x80
#define flag_start_dctm_dc_forever 0x100
#define flag_start_dctm_dc_every 0x200

/*typedef struct
{
	unsigned long long flags;
	word sync;
	char syncref[255];
	lword triggers;
	double every;
} FP_start_dctm_dc;*/

#define flag_start_dctm_ac_src_ac 0x1
#define flag_start_dctm_ac_src_source 0x2
#define flag_start_dctm_ac_src_on 0x4
#define flag_start_dctm_ac_src_sync 0x8
#define flag_start_dctm_ac_src_syncref 0x10

/*typedef struct
{
	unsigned long long flags;
	word sync;
	char syncref[255];
} FP_start_dctm_ac_src;*/

#define flag_start_dctm_ac_msr_ac 0x1
#define flag_start_dctm_ac_msr_measure 0x2
#define flag_start_dctm_ac_msr_on 0x4
#define flag_start_dctm_ac_msr_sync 0x8
#define flag_start_dctm_ac_msr_syncref 0x10
#define flag_start_dctm_ac_msr_delay 0x20

/*typedef struct
{
	unsigned long long flags;
	word sync;
	char syncref[255];
	double delay;
} FP_start_dctm_ac_msr;*/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STOP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define flag_stop_dctm_dc_dc 0x1
#define flag_stop_dctm_dc_source 0x2
#define flag_stop_dctm_dc_measure 0x4

#define flag_stop_dctm_ac_ac 0x1
#define flag_stop_dctm_ac_source 0x2
#define flag_stop_dctm_ac_measure 0x4

#endif

