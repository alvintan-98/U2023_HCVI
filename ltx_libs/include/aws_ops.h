/*
**  This source file is the property of LTX Corporation.
**    Copyright 1995, LTX Corporation, Westwood, MA.
**
** aws_ops.h
**
**     needs include/global_opcodes.h
**
** Revision History:
**
**  02-04-22    phud        Removed ALIGN_WORD from STORED_WAVE struct
**  02-04-04    phud        Removed ALIGN_WORD macros from AWS_STATE struct def.
**  00-10-06    jjl         Added ext/int ref defines
**  00-05-22    jlogan      Added connection,trigger_level,and req_freq_invalid
**                          fields to the AWS_STATE data structure. LTXun08609
**  00-01-18    dlr         Added differential,single and trigger for aws2000.
**  99-09-22    dlr         Added support for AWS2000.
**  95-08-14    ctucker     Created file.
**
*/

#ifndef AWS_OPS_H
#define AWS_OPS_H

#include "ltx_std.h"

#define TIMEOUT 2.0 /*5.0*/
#define EXTD_TIMEOUT  10.0

#define STS_OK 0
#define AWS_OK 0

#define EBUFLEN 100

#define AWS_DATA_FORMAT 1
#define MAX_CMD_LEN 20

#define AWS800_MAX_WAVEFORMS  15
#define AWS1000_MAX_WAVEFORMS 63

#define AWS2000_MAX_SEGMENTS  0xfff /* (4096 - 1) let's not use the last one */

/*ss*/
#define AWS_MAX_STATES 1000

/* default gpib addresses */
#define AWS_DFLT_GPIB_A  12
#define AWS_DFLT_GPIB_B  13
#define AWS_2K_DFLT_GPIB  AWS_DFLT_GPIB_A
/*tc mm can not allocate odd sizes*/	
#define MALLOC(x)  (tcalloc((((x)&1)?((x)+1):(x)),1))
#define FREE(x)    (tcfree(x))

/* aws opcodes*/
#define AWS_SET_OFFSET                1 + TM_MAX_GLOBAL_OP
#define AWS_SET_STD_WAVEFORM          2 + TM_MAX_GLOBAL_OP
#define AWS_LOAD_WAVEFORM             3 + TM_MAX_GLOBAL_OP
#define AWS_SET_TRIGGER               4 + TM_MAX_GLOBAL_OP
#define AWS_SET_AMPLITUDE             5 + TM_MAX_GLOBAL_OP
#define AWS_SET_FILTER                6 + TM_MAX_GLOBAL_OP
#define AWS_SET_CLOCK_SOURCE          7 + TM_MAX_GLOBAL_OP
#define AWS_SET_OUTPUT                8 + TM_MAX_GLOBAL_OP
#define AWS_SET_INT_CLK_PER           9 + TM_MAX_GLOBAL_OP
#define AWS_GET_SD                   10 + TM_MAX_GLOBAL_OP
#define AWS_SET_USER_WAVEFORM        11 + TM_MAX_GLOBAL_OP
#define AWS_UNLOAD_WAVEFORM          12 + TM_MAX_GLOBAL_OP
#define AWS_START_AWS                13 + TM_MAX_GLOBAL_OP
#define AWS_STOP_AWS                 14 + TM_MAX_GLOBAL_OP
#define AWS_SET_FREQUENCY            15 + TM_MAX_GLOBAL_OP
#define AWS_UNLOAD_ALL_WAVEFORMS     16 + TM_MAX_GLOBAL_OP
#define AWS_STORE_SS                 17 + TM_MAX_GLOBAL_OP
#define AWS_LOAD_SS                  18 + TM_MAX_GLOBAL_OP
#define AWS_SET_DISPLAY              19 + TM_MAX_GLOBAL_OP
#define AWS_PRESCALE_WAVEFORM        20 + TM_MAX_GLOBAL_OP
#define AWS_INIT_AWS                 21 + TM_MAX_GLOBAL_OP
/* 22 + TM_MAX_GLOBAL_OP defined as aws_spoll in the aws_funcs array
 * don't know why its not defined here */
#define AWS_LOAD_NO_SCALE            23 + TM_MAX_GLOBAL_OP
#define AWS_LOAD_PRESCALED           24 + TM_MAX_GLOBAL_OP
#define AWS_LOAD_SCALE               25 + TM_MAX_GLOBAL_OP
#define AWS_LOAD_WITH_AMP_OFF        26 + TM_MAX_GLOBAL_OP
#define AWS_PRESCALE_WAVE_USER_SCALE 27 + TM_MAX_GLOBAL_OP
#define AWS_PRESCALE_WAVE_SCALE      28 + TM_MAX_GLOBAL_OP
#define AWS_PRESCALE_WAVE_NO_SCALE   29 + TM_MAX_GLOBAL_OP
#define AWS_TYPE                     30 + TM_MAX_GLOBAL_OP
#define AWS_ALLOT_SS                 31 + TM_MAX_GLOBAL_OP
#define AWS_SET_TRIG_LVL             32 + TM_MAX_GLOBAL_OP
#define AWS_SET_CLOCK_REF            33 + TM_MAX_GLOBAL_OP
#define AWS_MAX_OPCODE               33 + TM_MAX_GLOBAL_OP


/*aws hw type*/
#define NO_AWS       0x0 /*unknow aws type*/
#define AWS800       0x1
#define AWS1000      0x2
#define AWS2000      0x4 

/* aws2000 reset modes */
#define AWS2K_RST 3 /* reset to pwrup */
#define AWS2K_CLR 2 /* retain clk,atten,offset,... */

/* aws2000 mode bit */
#define AWS2K_MODE_IGNORE       0
#define AWS2K_MODE_STOP_N_LOAD  1

/* aws trigger modes */
#define TRIG_FREE_RUN      0
#define TRIG_START_HIGH    1
#define TRIG_START_LOW     2
#define TRIG_GATED_HIGH    3
#define TRIG_GATED_LOW     4
#define TRIG_STOP_HIGH     5
#define TRIG_STOP_LOW      6
#define TRIG_HIGH_TO_HIGH  7
#define TRIG_LOW_TO_LOW    8

/* aws2000 trigger modes */
#define AWS2K_TRIG_FREE_RUN   0
#define AWS2K_TRIG_START      1
#define AWS2K_TRIG_STOP       2
#define AWS2K_TRIG_GATED      3
#define AWS2K_TRIG_SS         4
/* aws2000 trigger mode polarity */
#define AWS2K_TRIG_FALLING    0 /* corresponds to LOW */
#define AWS2K_TRIG_RISING     1 /* corresponds to HIGH */
/* aws2000 trigger mode sources */
#define AWS2K_TRIG_SRC_A      0
#define AWS2K_TRIG_SRC_B      1
#define AWS2K_TRIG_SRC_ECL_LO 2
#define AWS2K_TRIG_SRC_ECL_HI 3

#define AWS2K_DFLT_TRIG_SRC   AWS2K_TRIG_SRC_A

/* aws clock source */
#define CLOCK_SOURCE_INTERNAL 0
#define CLOCK_SOURCE_EXT_HIGH 1
#define CLOCK_SOURCE_EXT_LOW 2
#define CLOCK_SOURCE_DP_SOURCE2 3 /*ECL clock inpur AWS 1000*/

/* aws2000 clock source */
#define AWS2K_CLK_SRC_INT    0
#define AWS2K_CLK_SRC_EXT    1

/* aws2000 clock ref */
#define CLOCK_REF_INTERNAL   0
#define CLOCK_REF_EXTERNAL   1
#define AWS2K_CLK_REF_INT    0
#define AWS2K_CLK_REF_EXT    1

/* aws output modes */
#define OUT_A 0 /* high level output A */
#define OUT_B 1 /* low level output B  */

/* aws channels defines */
#define AWS_CHAN_1     1
#define AWS_CHAN_2     2
#define AWS_CHAN_BOTH  3

/* aws2000 single output channel configs */
#define AWS2K_SNGL_NO_LOAD      0
#define AWS2K_SNGL_50_OHM_LOAD  1

#define AWS2K_SNGL_DIF_A  0 /* differential output w/ compliment to chan 2,hd A */
#define AWS2K_SNGL_DIF_B  1 /* differential output w/ compliment to chan 2,hd B */
#define AWS2K_SNGL_SE_X1  2 /* single-ended x1 output */
#define AWS2K_SNGL_SE_X4  3 /* single-ended x4 output */

/* aws standard waveforms */
#define AWS_SSIN        0
#define AWS_STRI        1
#define AWS_SSQR        2
#define AWS_MODIFY_MODE 3 
#define AWS_POLY_MODE   4

/* aws2000 standard waveforms */
#define AWS2K_SINE       1
#define AWS2K_SQR        2
#define AWS2K_TRI        3
#define AWS2K_NOIZ       4
#define AWS2K_USR_DEF    5
/* aws2000 sequnce loop modes */
#define AWS2K_ONCE_LP    0
#define AWS2K_CONT_LP    1
/* and some defaults */
#define AWS2K_DFLT_STD_WAV_AMP    1.0
#define AWS2K_DFLT_MIN_WAV_PTS    512  /*256*/
#define AWS2K_DFLT_STD_WAV_PTS    512   
#define AWS2K_DFLT_STD_WAV_PHZ    0.0
#define AWS2K_DFLT_STD_WAV_ATN    -3.0  /* -3dB */
/*#define AWS2K_DFLT_SEGM_LOOPS      49152 / * 0xC000 - sets bits 14 & 15 */     
#define AWS2K_DFLT_SEGM_LOOPS      1
#define AWS2K_DFLT_SEQC_LP_MODE    AWS2K_CONT_LP
#define AWS2K_ERROR_STR "Error: "
#define AWS2K_WARN_STR  "Warning: "
#define AWS2K_OK_STR    "OK: "
#define AWS2K_PROMPT_STR ">"


/* aws filter modes */
#define AWS_2K_FILTER_200MHZ 200.0e6
#define AWS_FILTER_NONE  50.0e6
#define AWS_FILTER_20MHZ 20.0e6
#define AWS_FILTER_2MHZ   2.0e6

/* aws2000 filter modes */
#define AWS2K_FILTER_NONE   0
#define AWS2K_FILTER_2MHZ   1
#define AWS2K_FILTER_20MHZ  2
#define AWS2K_FILTER_200MHZ 3

#define STD_WAVE_DEFAULT_TRIG  TRIG_FREE_RUN
#define STD_WAVE_DEFAULT_FREQ  100.0e3
#define STD_WAVE_DEFAULT_CLOCK  CLOCK_SOURCE_INTERNAL 
#define STD_WAVE_DEFAULT_FILTER AWS_FILTER_NONE
#define STD_WAVE_DEFAULT_AMP 1.0
#define STD_WAVE_DEFAULT_OFFSET 0.0
#define STD_WAVE_INT_CLK_PER 10.0e-9
#define STD_EXT_REF_PERIOD	0.1 /*in usec*/
#define STD_TRIGGER_LEVEL 1.0

#define USR_WAVE_DEFAULT_TRIG  TRIG_FREE_RUN
#define USR_WAVE_DEFAULT_FREQ  STD_WAVE_DEFAULT_FREQ
#define USR_WAVE_DEFAULT_CLOCK CLOCK_SOURCE_INTERNAL 
#define USR_WAVE_DEFAULT_FILTER  AWS_FILTER_NONE
#define USR_WAVE_DEFAULT_AMP STD_WAVE_DEFAULT_AMP
#define USR_WAVE_DEFAULT_OFFSET STD_WAVE_DEFAULT_OFFSET
#define USR_WAVE_INT_CLK_PER STD_WAVE_INT_CLK_PER


#define EMPTY STS_OK
#define LOADED 1

/*max number of waves that can be display on SD*/
#define MAX_WAVES 63 
#define MAX_UNAME 32
#define MAX_DNAME 6

/*the aws status display buffer*/

typedef struct
	{
        LWORD sid              /*ALIGN_WORD*/;/* aws2000 sequence Id number */
        LWORD wid              /*ALIGN_WORD*/;/* aws2000 waveform Id number */
	LWORD samples          /*ALIGN_WORD*/;
	FLOAT clock_period     /*ALIGN_WORD*/;
	FLOAT offset           /*ALIGN_WORD*/;
	FLOAT amp              /*ALIGN_WORD*/;
        /*FLOAT noise_amp        ALIGN_WORD; unused */
        /*FLOAT noise_bandwidth  ALIGN_WORD; unused */
	FLOAT filter           /*ALIGN_WORD*/;
	WORD  trigger          /*ALIGN_WORD*/;
	WORD  clock_source     /*ALIGN_WORD*/;
        WORD  sts              /*ALIGN_WORD*/;/* record status - empty/full */
	TEXT  uname[MAX_UNAME] /*ALIGN_WORD*/;/* user-def'd wave name */
	TEXT  dname[MAX_DNAME] /*ALIGN_WORD*/;/* aws800/1000 display name */
	} STORED_WAVE;

/* state of the aws */
typedef struct
	{
	WORD init                 ; /* output A or B */
	WORD hw                   ; /* type of hardware AWS800, AWS1000, ... */
	WORD addr                 ; /* gpib adress of the aws */
	LWORD sts                 ;    
        LWORD sid                 ; /* current aws2000 sequence Id number */
	WORD output               ; /* output A or B */
        WORD differential         ; /* aws2000 differential A or B */
        WORD single               ; /* aws2000 single ended X1 or X4 */
	WORD load_50_ohm          ; /* output load */
	WORD connection           ; /* single ended X1/X4 */  
	WORD w_mode               ; /* waveform mode MOD, POLY, STD*/
	WORD w_number             ; /* currently loaded waveform */
	TEXT w_name[32]           ; /* name of waveform as defined by user*/
	WORD trigger_mode         ;
        WORD clock_source         ;
	WORD clock_ref            ;
        FLOAT filter              ;
	WORD run                  ;
	WORD direct               ;
	FLOAT amplitude           ;
	FLOAT frequency           ;
	FLOAT offset              ;
	FLOAT int_clock_period    ;
        FLOAT trigger_level       ; /* aws2000 trigger level*/
	WORD max_waves            ;
	WORD  req_freq_invalid    ; /* un08609. was the requested freq allowed on box? */
	                            /* this flag is set if the aws chose the freq as the
				       closest available. i.e. 512 Mhz is set to 512.5 Mhz
                                       by the box. */
        STORED_WAVE sw[MAX_WAVES] ;
	}AWS_STATE;



#endif /* AWS_OPS_H */








		


