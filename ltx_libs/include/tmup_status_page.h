/* 
 *  
 * Revision History:
 * ctucker 2/1/97 created 
 */

/************************
 *
 * Status Page Structures
 *
 *************************/

#ifndef TMUP_STATUS_PAGE_H
#define TMUP_STATUS_PAGE_H

#include "include/ltx_std.h"

#define MAX_DTS_CHAN 4 

/*test list types*/
#define PULSE_TL 1
#define STROBE_TL 2
#define TIME_TL 3



typedef struct
	{
		WORD channel_id ALIGN_WORD;/*input1, input2, ...*/
		WORD conn_chan ALIGN_WORD; /* WIDEBAND, MUXED1, GND ...*/
	}TMU_CHANNEL_CONN;





typedef struct
	{
		WORD type ALIGN_WORD;
		WORD data_fresh ALIGN_WORD;
		WORD modified ALIGN_WORD;
		WORD number ALIGN_WORD;
	}TL_STS_SD;





typedef struct
	{
		/*TL_TIME*/
		WORD function ALIGN_WORD; /*<TPD++,TPD--,...>*/
		WORD channel ALIGN_WORD;  /*<1,2> */
		WORD arming_mode ALIGN_WORD; /*<EXT|AUTO>*/
		WORD arming_seq ALIGN_WORD; /*<START,STOP,STARTFIRST,STOPFIRST>*/
		LWORD sample_size ALIGN_WORD; /*<1,...,1000000>*/
		WORD start_stop ALIGN_WORD; /*<USER,10 90,90 10,50 50,20 80,80 20>*/
		FLOAT start_v ALIGN_WORD; /*start voltage*/
		FLOAT stop_v ALIGN_WORD; /*stop voltage*/
		WORD  start_count ALIGN_WORD; /*<1,...,256>*/
		WORD  stop_count ALIGN_WORD; /*<1,...,256>*/
		WORD gating ALIGN_WORD; /*<ON,OFF>*/
		WORD start_ext_arm ALIGN_WORD; /*<1,2>*/
		WORD stop_ext_arm ALIGN_WORD; /*<1,2>*/
		WORD arm1_edge ALIGN_WORD; /*<RIS,POS>*/
		FLOAT arm1_v ALIGN_WORD;
		WORD arm2_edge ALIGN_WORD; /*<RIS,POS>*/
		FLOAT arm2_v ALIGN_WORD;
		WORD filtering ALIGN_WORD; /*<ON,OFF>*/
		FLOAT filter_max ALIGN_WORD;
		FLOAT filter_min ALIGN_WORD;
		WORD arm_chan ALIGN_WORD;
		WORD arm_slope ALIGN_WORD;
		/*TL_TIME_STATS*/
		INT  pass ALIGN_WORD;
		FLOAT average ALIGN_WORD;
		FLOAT jitter ALIGN_WORD;
		FLOAT maximum ALIGN_WORD;
		FLOAT minimum ALIGN_WORD;
		LWORD samples ALIGN_WORD;
	}TL_TIME_SD;	






typedef struct
	{
		/*TL_STROBE*/
		WORD channel ALIGN_WORD;  /*<1,2> */
		WORD arm ALIGN_WORD;  /*<1,2> */
		WORD arm_edge ALIGN_WORD; /*<RIS,POS>*/
		FLOAT arm_v ALIGN_WORD;
		FLOAT min_delay ALIGN_WORD;/*<8000,...,140000>*/
		FLOAT max_delay ALIGN_WORD; 
		FLOAT delay_incr ALIGN_WORD; /*<5,...,1000>*/
		/*TL_STROBE_STATS*/
		WORD pass ALIGN_WORD;
		FLOAT average_v ALIGN_WORD;
		FLOAT std_deviation ALIGN_WORD;
		FLOAT maximum ALIGN_WORD;
		FLOAT minimum ALIGN_WORD;
	}TL_STROBE_SD;





typedef struct
	{
		/*TL_PULSE*/
		WORD channels ALIGN_WORD; /*<1,2,BOTH>*/
		WORD waveform ALIGN_WORD; /*<PEAK,FLAT>*/
		/*PULSE_STATS*/
		INT pass ALIGN_WORD;
		FLOAT ch1_upper_peak ALIGN_WORD;
		FLOAT ch1_lower_peak ALIGN_WORD;
		FLOAT ch2_upper_peak ALIGN_WORD;
		FLOAT ch2_lower_peak ALIGN_WORD;
		FLOAT ch1_upper_flat ALIGN_WORD;
		FLOAT ch1_lower_flat ALIGN_WORD;
		FLOAT ch2_upper_flat ALIGN_WORD;
		FLOAT ch2_lower_flat ALIGN_WORD;
	}TL_PULSE_SD;





typedef struct
	{
		/*connection data*/
		TMU_CHANNEL_CONN chan[MAX_DTS_CHAN] ALIGN_WORD;
		TL_STS_SD sts_sd;
		TL_STROBE_SD strobe_sd;
		TL_TIME_SD time_sd;
		TL_PULSE_SD pulse_sd;
	}TMUPLUS_SD;





#endif

