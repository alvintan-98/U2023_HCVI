/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  tl.h
 *
 *  Revision History:
 *
 *  96-11-07  ctucker Created
 */


/*test list types*/
#define PULSE 1
#define STROBE 2
#define TIME 3

/*start stop % valuse*/
#define START_STOP_USER 1
#define START_STOP_10_90 2
#define START_STOP_90_10 3
#define START_STOP_50_50 4
#define START_STOP_20_80 5
#define START_STOP_80_20 6

/*test list structures*/
typedef struct
{
 BYTE function; /*<TPD++,TPD--,...>*/
 BYTE channel;  /*<1,2> */
 BYTE arming_mode; /*<EXT|AUTO>*/
 BYTE arming_seq; /*<START,STOP,STARTFIRST,STOPFIRST>*/
 LWORD sample_size; /*<1,...,1000000>*/
 BYTE start_stop; /*<USER,10 90,90 10,50 50,20 80,80 20>*/
 FLOAT start_v; /*start voltage*/
 FLOAT stop_v; /*stop voltage*/
 WORD  start_count; /*<1,...,256>*/
 WORD  stop_count; /*<1,...,256>*/
 BYTE gating; /*<ON,OFF>*/
 BYTE start_ext_arm; /*<1,2>*/
 BYTE stop_ext_arm; /*<1,2>*/
 BYTE arm1_edge; /*<RIS,POS>*/
 FLOAT arm1_v;
 BYTE arm2_edge; /*<RIS,POS>*/
 FLOAT arm2_v;
 BYTE filtering; /*<ON,OFF>*/
 FLOAT filter_max;
 FLOAT filter_min;
 FLOAT avg_upper;
 FLOAT avg_lower;
 FLOAT jitter_upper;
 FLOAT jitter_lower;
 FLOAT max_upper;
 FLOAT max_lower;
 FLOAT min_upper;
 FLOAT min_lower;
 WORD samples_upper;
 WORD samples_lower;
}TL_TIME;

typedef struct
{
 BYTE channel;  /*<1,2> */
 BYTE arm;  /*<1,2> */
 BYTE arm_edge; /*<RIS,POS>*/
 FLOAT arm_v;
 LWORD min_delay;/*<8000,...,140000>*/
 LWORD max_delay; 
 LWORD delay_incr; /*<5,...,1000>*/
}TL_STROBE;

typedef struct
{
  BYTE channels; /*<1,2,BOTH>*/
  BYTE waveform; /*<PEAK,FLAT>*/
  FLOAT ch1_max_peak_upper_limit;
  FLOAT ch1_max_peak_lower_limit;
  FLOAT ch1_min_peak_upper_limit;
  FLOAT ch1_min_peak_lower_limit;
  FLOAT ch2_max_peak_upper_limit;
  FLOAT ch2_max_peak_lower_limit;
  FLOAT ch2_min_peak_upper_limit;
  FLOAT ch2_min_peak_lower_limit;
  FLOAT ch1_voh_upper_limit;
  FLOAT ch1_voh_lower_limit;
  FLOAT ch1_vol_upper_limit;
  FLOAT ch1_vol_lower_limit;
  FLOAT ch2_voh_upper_limit;
  FLOAT ch2_voh_lower_limit;
  FLOAT ch2_vol_upper_limit;
  FLOAT ch2_vol_lower_limit;
  FLOAT ch1_voh_overshoot_upper_limit;
  FLOAT ch1_voh_overshoot_lower_limit;
  FLOAT ch1_vol_overshoot_upper_limit;
  FLOAT ch1_vol_overshoot_lower_limit;
  FLOAT ch2_voh_overshoot_upper_limit;
  FLOAT ch2_voh_overshoot_lower_limit;
  FLOAT ch2_vol_overshoot_upper_limit;
  FLOAT ch2_vol_overshoot_lower_limit;
}TL_PULSE;

/*result structures*/

typedef struct
	{
		INT pass;
		FLOAT ch1_upper_peak;
		FLOAT ch1_lower_peak;
		FLOAT ch2_upper_peak;
		FLOAT ch2_lower_peak;
		FLOAT ch1_upper_flat;
		FLOAT ch1_lower_flat;
		FLOAT ch2_upper_flat;
		FLOAT ch2_lower_flat;
	}TL_PULSE_STATS;

typedef struct
	{
		INT  pass;
		FLOAT average;
		FLOAT jitter;
		FLOAT maximum;
		FLOAT minimum;
		LWORD samples;
	}TL_TIME_STATS;

typedef struct
	{
		WORD pass;
		FLOAT average_v;
		FLOAT std_deviation;
		FLOAT maximum;
		FLOAT minimum;
	}TL_STROBE_STATS;

typedef struct {
	WORD type;
	WORD data_fresh;
	WORD modified;
	WORD number;
	}TL_STS;


typedef struct
	{
		TL_STS tl;
		TL_TIME time;
		TL_STROBE strobe;
		TL_PULSE pulse;
	}TL_STATE;


VOID tl_switch_head(WORD h); /*switch to head h*/
VOID tl_set_type(INT type);
VOID tl_modified(VOID);
INT  tl_data_fresh(VOID);
VOID tl_set_channel(WORD channel);
VOID tl_exec(VOID);/*execute the active TL down loading it to the DTS if nessesary */
VOID tl_get_stats(VOID);/*get the results of a test and store them in the results struct*/
VOID tl_init(VOID);
VOID tl_store_test_list(WORD n);
VOID tl_load(TL_STATE *ss);
VOID tl_store(TL_STATE *ss);
VOID tl_set_timeout(FLOAT t);

