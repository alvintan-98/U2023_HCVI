#ifndef RF3G_H
#define RF3G_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  rf3g.h -- header file for rf3g driver
 *
 * Revision History:
 *
 *  99-12-08    dlr added globals for tracking rf3g gens
 *  99-11-18    dlr added RF3G_GEN_MODEL,RF3G_GEN_STATUS,RF3G_STATUS_GEN_ALL
 *	98-04-17	pk	add RESBW_112
 *	98-02-26	pk	support different limits (freq, level) depending on port #,
 *					and connection type
 *	98-02-11	pk	redefine RF3G_GPIB_PARAMS, define RF3G_PORT_PARAMS
 *	98-01-28	pk	add YAUF to rf3g_hdr
 *	98-01-26	pk	add more fields to RF3G_STATE
 *	98-01-11	pk	include tm_gpib.h
 *  	97-08-01   	pk   	cloned from pvi.h for new rfg3 driver
 */  

/* place globally required definitions here */
#ifndef TM_GPIB_H
#include "include/tm_gpib_structs.h"
#endif
    
/* now, on to all the driver internal stuff */    
#define RF3G_MAX_STATES     1000 
#define RF3G_MAX_LCL_VARS    255

#define RF3G_PROC_MEM_16MEG    0x01000000

#define RF3G_BYTES_PER_KBYTE     1024

#define SME03_MAX_FREQUENCY	3000000000.0		/* 3Ghz */
#define SME03_MIN_FREQUENCY	      5000.0		/* 5Khz */
#define SMIQ_MAX_FREQUENCY	3300000000.0		/* 3.3Ghz */
#define SMIQ_MIN_FREQUENCY	    300000.0		/* 300Khz */

#define SME03_MAX_V_LVL		 0.998815	/* 998.815mV / 	+13.0 dBm	*/
#define SME03_MAX_DBM           13.0            /* maximum dBm level val */

#define SME03_MIN_V_LVL		 0.000000014272	/* 14.272nV  / -143.9 dBm	*/

/* Measure mode structures / defines */
#define LO_DEFAULT_LEVEL	0.500

#define RF3G_20_DBM		  20.0
#define RF3G_10_DBM		  10.0
#define RF3G_5_DBM		   5.0

#define RF3G_NEG_5_DBM		  -5.0
#define RF3G_NEG_10_DBM		 -10.0
#define RF3G_NEG_11_DBM		 -11.0
#define RF3G_NEG_13_DBM		 -13.0

#define RF3G_NEG_70_DBM		 -70.0
#define RF3G_NEG_100_DBM	-100.0
#define RF3G_NEG_110_DBM	-110.0

/* NOTE: pk, 98-03-04:	per conversation with Tom Nagler and Tim Daughters (RF gods that they are!!!), allowing
 *				somewhere between 10e-3 and 10e-6 dBm's accuracy should be sufficient to support
 *				the customer's needs. This slack is used to compare user levels against hardware
 *				limits for the source/measure ports only. The generator limit checks are exact...
 *		SOOO, using my power of editorial license, I pick 10e-4
 */
#define RF3G_MAX_DBM_SLACK	 10e-4	/* added to MAX range value, subtracted from min range value */

#define RF3G_SRC_P1_MIN_FREQ		  30000000.0	/* 30.0Mhz */
#define RF3G_SRC_P1_MAX_FREQ		3000000000.0	/*  3.0Ghz */

#define RF3G_SRC_P234_MIN_FREQ		   1000000.0	/*  1.0Mhz */
#define RF3G_SRC_P234_MAX_FREQ		3000000000.0	/*  3.0Ghz */

#define RF3G_AUX_SRC_MIN_FREQ_LOW	   1000000.0	/*  1.0Mhz */
#define RF3G_AUX_SRC_MAX_FREQ_LOW	2000000000.0	/*  2.0Ghz */
#define RF3G_AUX_SRC_MIN_FREQ_HIGH	2000000000.0	/*  2.0Ghz */
#define RF3G_AUX_SRC_MAX_FREQ_HIGH	3000000000.0	/*  3.0Ghz */

#define RF3G_MEAS_MIN_FREQ_LOW		   1000000.0	/*  1.0Mhz */
#define RF3G_MEAS_MAX_FREQ_LOW		 500000000.0	/*  0.5Ghz */
#define RF3G_MEAS_MIN_FREQ_HIGH		 500000000.0	/*  0.5Ghz */
#define RF3G_MEAS_MAX_FREQ_HIGH		3000000000.0	/*  3.0Ghz */

#define RF3G_OFF	0
#define RF3G_ON		1

/* do some RF specific typedefs */
typedef FLOAT	VOLTS;
typedef FLOAT	DBM;

typedef DOUBLE	DFREQ;
typedef FLOAT	FFREQ;



typedef struct
    {
    VOLTS volts		ALIGN_WORD;
    DBM dbm		ALIGN_WORD;
    } RF3G_LVL_VALS;





typedef struct
    {
    DFREQ minFreq		ALIGN_WORD;
    DFREQ maxFreq		ALIGN_WORD;
    VOLTS maxLevel		ALIGN_WORD;
    VOLTS minLevel		ALIGN_WORD;
    LWORD freqFaultCode		ALIGN_WORD;
    LWORD levelFaultCode	ALIGN_WORD;
    LWORD maxLevelFaultCode	ALIGN_WORD;
    } RF3G_PORT_LIMITS;



#ifdef USE_VOLTS
#define MEAS_LVL_RANGE_5_MAX		0.707107000000
#define MEAS_LVL_RANGE_5_MIN		0.177617000000

#define MEAS_LVL_RANGE_4_MAX		MEAS_LVL_RANGE_5_MIN
#define MEAS_LVL_RANGE_4_MIN		0.032734100000

#define MEAS_LVL_RANGE_3_MAX		MEAS_LVL_RANGE_4_MIN
#define MEAS_LVL_RANGE_3_MIN		0.007071070000

#define MEAS_LVL_RANGE_2_MAX		MEAS_LVL_RANGE_3_MIN
#define MEAS_LVL_RANGE_2_MIN		0.000884932000

#define MEAS_LVL_RANGE_1_MAX		MEAS_LVL_RANGE_2_MIN
#define MEAS_LVL_RANGE_1_MIN		0.000000707107

#else	/* USE_VOLTS */

#define MEAS_LVL_RANGE_5_MAX		 10.0	/* dBm */
#define MEAS_LVL_RANGE_5_MIN		 -2.0	/* dBm */

#define MEAS_LVL_RANGE_4_MAX		MEAS_LVL_RANGE_5_MIN
#define MEAS_LVL_RANGE_4_MIN		-16.7

#define MEAS_LVL_RANGE_3_MAX		MEAS_LVL_RANGE_4_MIN
#define MEAS_LVL_RANGE_3_MIN		 -30.0

#define MEAS_LVL_RANGE_2_MAX		MEAS_LVL_RANGE_3_MIN
#define MEAS_LVL_RANGE_2_MIN		 -48.0

#define MEAS_LVL_RANGE_1_MAX		MEAS_LVL_RANGE_2_MIN
#define MEAS_LVL_RANGE_1_MIN		-110.0

#endif	/* USE_VOLTS */

/* RF3G SPECIFIC DEBUG FLAGS */
#define RF3G_DBG_CALS        RES_DBG_BIT1    /* 0x0080, from tm_macros.h */
#define RF3G_DBG_SEQ         RES_DBG_BIT2    /* 0x0100, from tm_macros.h */
#define RF3G_DBG_STATUS      RES_DBG_BIT3    /* 0x0200, from tm_macros.h */
#define RF3G_DBG_SHDW_MACROS RES_DBG_BIT4    /* 0x0400, from tm_macros.h */
#define RF3G_DBG_MALLOC      RES_DBG_BIT5    /* 0x0800, from tm_macros.h */

#ifdef OLD_DEBUG
#define DEBUG_CALS_(a)   if (debug_flag & RF3G_DBG_CALS) \
                            a
#define DEBUG_SEQ_(a)   if (debug_flag & RF3G_DBG_SEQ) \
                a
#define DEBUG_STATUS_(a)   if (debug_flag & RF3G_DBG_STATUS) \
                a
#define DEBUG_SHDW_(a)      if (debug_flag & RF3G_DBG_SHDW_MACROS) \
                a
#define DEBUG_MALLOC_(a)      if (debug_flag & RF3G_DBG_MALLOC) \
                a
#else
#define DEBUG_CALS_(a)   /* a */
#define DEBUG_SEQ_(a)    /* a */
#define DEBUG_STATUS_(a)    /* a */
#define DEBUG_SHDW_(a)      /* a */
#define DEBUG_MALLOC_(a)    /* a */
#endif

/* Command Line Args Interface Structure (used in SIMulator only) */


typedef struct
    {                      
    TEXT *program_name 		ALIGN_WORD;
    WORD dbg_flag 		ALIGN_WORD;
    LWORD code_size 		ALIGN_WORD;        /* &free_mem in pvi.blf, some day */
    LWORD cpu_mem_size 		ALIGN_WORD;
    OLD_BOOL create_cadence_file 	ALIGN_WORD;
    TEXT *cadence_file_name 	ALIGN_WORD;
    }RF3G_CMD_ARGS;



/* define the 16 bit, and 32 bit port base addresses */

#define PPC_603_16_BIT_BASE_ADDR
#define PPC_603_32_BIT_BASE_ADDR

#define CBUS_32BIT_BASE		0xc2000000

#define RF3G_GPIB_CHAN0_BASE  	(CBUS_BASE | 0x00800000)
#define RF3G_GPIB_CHAN1_BASE	(CBUS_BASE | 0x00800010)

#define RF3G_PM_BASE		(CBUS_BASE | 0x00800040)

#define RF3G_MEAS_BASE		(CBUS_32BIT_BASE | 0x00000000)
#define RF3G_SER_BASE		(CBUS_32BIT_BASE | 0x00000100)
#define RF3G_INP_BASE		(CBUS_32BIT_BASE | 0x00000200)
#define RF3G_TH_BASE		(CBUS_32BIT_BASE | 0x00000300)

#define RF3G_NUM_SRC_PORTS	4
#define RF3G_NUM_MEAS_PORTS	4
#define RF3G_MAX_SRC_GENS	2
#define RF3G_MAX_LO_GENS       	1
#define RF3G_MAX_GPIB_GENS	(RF3G_MAX_SRC_GENS + RF3G_MAX_LO_GENS)

#define BD_STS_INST     0x01           /* board detected and in config file */

typedef enum
    {
    RF3G_STANDARD_RANGE = 0,
    RF3G_FAST_RANGE,
    RF3G_NO_RANGE_SPEC
    } RF3G_RANGE_TYPE;

typedef enum
    {
    RF3G_SRC_GEN_1 = 0,
    RF3G_SRC_GEN_2,
    RF3G_LO_GEN_1 ,
    NUM_RF3G_GEN_VALS
    } RF3G_GEN_VALS;

     
/* define the valid list of registers for rf3g_set_register(), rf3g_rd_register() */
typedef enum
    {
	MEASM_INPUT = 1,		/* 0x200 */
	FILADC_IN      ,	/* 0x204 */
	PM_CLK_FLAG    ,	/* 0x208 */
	SRC1CLK        ,	/* 0x300 */
	SRC2CLK        ,	/* 0x304 */
	MEASMCLK       ,	/* 0x308 */
	IFCLK          ,	/* 0x30C */
	DIAGCLK	                /* 0x31C */
    } RF3G_REGISTER_VALS;

#define RF3G_MAX_TWOTONE_PORTS	1
#define RF3G_MAX_SET_SRC_PORTS	2
#define RF3G_MAX_SET_AUX_PORTS	1
#define RF3G_MAX_SET_MEAS_PORTS	1

#define RF3G_MAX_PORT_LIST	4

#define RF3G_GPIB_CHANS			2
#define RF3G_PM_LINES			4

/* Distinguishes the channels of the gpib */

 typedef enum 
    { 
    RF3G_GPIB_CHAN_0 = 0, 
    RF3G_GPIB_CHAN_1,
    RF3G_MAX_GPIB_CHANS   
    }RF3G_GPIB_CHAN; 

typedef enum
    {
    RESBW_INVALID = 0,
    RESBW_28         ,
    RESBW_200        ,
    RESBW_450        ,
    RESBW_1K         ,
    RESBW_3125       ,
    RESBW_112        ,
    TOTAL_RMS
    } RF3G_RESBW_VALS;

typedef enum
    {
    MEAS_CAL_RANGE_0 = 0,	/* was WM_0_5V in rfcs_support.mod */
    MEAS_CAL_RANGE_1,		/* was WM_1_0V in rfcs_support.mod */
    MEAS_CAL_RANGE_2		/* was WM_2_0V in rfcs_support.mod */
    } RF3G_MEAS_CAL_RANGE;

typedef enum
    {
    RF3G_NO_SOURCE   = 0,
    RF3G_SINGLE_PORT,		/* 1 source port specified in set source port... statement */
    RF3G_MULTI_PORT ,		/* 2 source ports specified in set source port... statement */
    RF3G_TWOTONE    ,
    RF3G_AUX_SOURCE ,
    RF3G_MEASURE
    } RF3G_PORT_CONN_TYPE;

/* The fields in this structure are used to calculate measure cal factors in rf3g_mode.c */



typedef struct
    {
    WORD		atten1		ALIGN_WORD;
    WORD		atten2		ALIGN_WORD;
    WORD		ifGain		ALIGN_WORD;
    } RF3G_MEAS_CAL_FLAGS;



typedef enum
    {
    RF3G_MODE_INVALID,
    RF3G_MODE_WBIF   ,	/* same as rf02 LONG mode, uses WM to make measurement */
    RF3G_MODE_CW     ,	/* use resbw <> to get equiv. rf02 mode	*/
    RF3G_MODE_RMS    ,	/* ?? */
    RF3G_MODE_FREQ   ,	/* use resbw <> to get equiv. rf02 mode	*/
    RF3G_MODE_RATIO  ,	/* use resbw <> to get equiv. rf02 mode	*/
    RF3G_MODE_NOISE  ,	/* distinct mode: samples = 4096, dvdr = 160, uses WM to make measurement */
    RF3G_MODE_RAW    ,	/* LTX internal use only...store, or return raw adc values */
    RF3G_MODE_COMPLEX,
    RF3G_MODE_MAG    ,
    RF3G_MODE_DOMAIN
    } RF3G_MODE_VALS;

#define RF3G_NOISE_MODE_SAMPLES		4096
#define RF3G_NOISE_MODE_RATIO		 160

#define RF3G_MAX_SAMPLES		4096

#define RF3G_RESULT_BUFFER_SIZE		RF3G_MAX_SAMPLES + 2	/* some DSP routines ad up to 2 floats to answers */

typedef enum
    {
    RF3G_RES_INVALID,
    RF3G_RES_CW     ,
    RF3G_RES_RMS    ,
    RF3G_RES_FREQ   ,
    RF3G_RES_MAG    ,
    RF3G_RES_COMPLEX,
    RF3G_RES_DOMAIN ,
    RF3G_RES_RATIO  ,
    RF3G_RES_NOISE  ,
    RF3G_RES_RAW    ,
    RF3G_RES_MAX
    } RF3G_RESULT_VALS;

/* RF3G_GPIB_PARAMS holds parameters required to set a generator, and to track this setting */


typedef struct
    {
    DOUBLE 		freq		ALIGN_WORD;	/* programmed generator frequency */
    RF3G_LVL_VALS	gLevel		ALIGN_WORD;	/* programmed generator power level (calibrated) */
    RF3G_LVL_VALS	gMaxLevel	ALIGN_WORD;	/* programmed generator max power level (calibrated) */
    DBM			attenRangeMin	ALIGN_WORD;	/* set in setAttenRange() to support fixed attenuator mode */
    DBM			attenRangeStep	ALIGN_WORD;	/* set in setAttenRange() to support fixed attenuator mode */
    DBM			attenRangeMax	ALIGN_WORD;	/* set in setAttenRange() to support fixed attenuator mode */
    TM_GPIB_DEVICE 	*pDev		ALIGN_WORD;	/* GPIB channel ID */
    INT 		gpibAddr	ALIGN_WORD;	/* GPIB device ID on this channel */
    OLD_BOOL		attenRangeSet	ALIGN_WORD;	/* TRUE, if setAttenRange() has been called for this struct */
    RF3G_RANGE_TYPE     attenMode	ALIGN_WORD;	/* Fast or Standard mode */
    } RF3G_GPIB_PARAMS;





typedef struct
    {
    DOUBLE		ifFreq		ALIGN_WORD;
    LWORD       	measRatio	ALIGN_WORD;
    LWORD		measSamples	ALIGN_WORD;
    INT			cosineIndex	ALIGN_WORD;
    INT			sineIndex	ALIGN_WORD;
    INT			harmonic	ALIGN_WORD;
    WORD		calMeasMode	ALIGN_WORD;	/* used to track old cadence measure mode for cal factor lookup */
    RF3G_RESBW_VALS	resBwVal	ALIGN_WORD;
    } RF3G_MEAS_PARAMS;



/* RF3G_PORT_PARAMS contains parameters necessary to set and track a (source, or measure) port's state */


typedef struct
    {
    DOUBLE 		freq		ALIGN_WORD;	/* programmed port frequency (same as generator frequency) */
    RF3G_LVL_VALS	pLevel		ALIGN_WORD;	/* syntax specified port power level (as measured at head) */
    RF3G_LVL_VALS	pMaxLevel	ALIGN_WORD;	/* syntax specified port max power level (controls ranging) */
    FLOAT		wbifGain	ALIGN_WORD;	/* WBIF mode, wide band path gain */
    FLOAT		measCalFactor	ALIGN_WORD;	/* measure range cal factor */
    RF3G_PORT_CONN_TYPE	cType		ALIGN_WORD;
    WORD 		port		ALIGN_WORD;
    WORD 		muxBits		ALIGN_WORD;
    WORD		ifBits		ALIGN_WORD;
    WORD		measInpBits	ALIGN_WORD;
    LWORD 		flags		ALIGN_WORD;
    RF3G_MEAS_CAL_FLAGS	calFlags	ALIGN_WORD;
    RF3G_GEN_VALS	gen		ALIGN_WORD;
    RF3G_MEAS_CAL_RANGE	calRange	ALIGN_WORD;
    RF3G_MEAS_PARAMS	*pResbw		ALIGN_WORD;
    INT			utpDelay	ALIGN_WORD;
    } RF3G_PORT_PARAMS;





typedef union
    {
    FLOAT	fltVal		ALIGN_WORD;
    LWORD	rawVal		ALIGN_WORD;
    } RF3G_RESULT_BUFFER;



/*  RF3G PM-GPIB interface registers 32 bits wide, bits 15 -> 0 implemented */


typedef struct
    {
    WORD pm_clk[RF3G_PM_LINES] 		       	ALIGN_WORD;	/* RF3G_PM_BASE + 0x40 -> 0x46 */
    WORD pm_aux 			       	ALIGN_WORD;	/* RF3G_PM_BASE + 0x48 */
    WORD pm_ref 				ALIGN_WORD;	/* RF3G_PM_BASE + 0x4a */
    WORD gen_busy				ALIGN_WORD;	/* RF3G_PM_BASE + 0x4c */
    WORD intr_sts				ALIGN_WORD;	/* RF3G_PM_BASE + 0x4e */
    } RF3G_PM_RD_REGS;





typedef struct
    {
    WORD pm_clk[RF3G_PM_LINES] 		       	ALIGN_WORD;	/* RF3G_PM_BASE + 0x40 -> 0x46 */
    WORD pm_aux 			       	ALIGN_WORD;	/* RF3G_PM_BASE + 0x48 */
    WORD pm_ref 				ALIGN_WORD;	/* RF3G_PM_BASE + 0x4a */
    WORD gen_cross				ALIGN_WORD;	/* RF3G_PM_BASE + 0x4c */
    WORD chk_reg				ALIGN_WORD;	/* RF3G_PM_BASE + 0x4e */
    } RF3G_PM_WR_REGS;





typedef struct
    {
    LWORD ser_fifo 		ALIGN_WORD;	/* 0x100 */
    LWORD ser_enable 		ALIGN_WORD;     /* 0x104 */
    } RF3G_WR_SER_REGS;





typedef struct
    {
    LWORD ser_fifo 		ALIGN_WORD;	/* 0x100 */
    LWORD ser_enable 		ALIGN_WORD;	/* 0x104 */
    } RF3G_RD_SER_REGS;





typedef struct
    {
    LWORD spares[1]		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0000 (Read-only) 	*/
    LWORD meas_fifo_flags 	ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0004 (Read/Write)	*/
    LWORD fifo_prog_reg 	ALIGN_WORD;     /* RF3G_MEAS_BASE + 0x0008 (Write) 	*/
    LWORD spare1[13] 		ALIGN_WORD;
    LWORD clk_dvdr 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0040 (Read/Write)	*/
    LWORD samples 		ALIGN_WORD;     /* RF3G_MEAS_BASE + 0x0044 (Read/Write)	*/
    LWORD meas_ctrl 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0048 (Write-only)	*/
    LWORD stop_meas 		ALIGN_WORD;     /* RF3G_MEAS_BASE + 0x004C (Write-only)	*/
    LWORD clear_err_status 	ALIGN_WORD;     /* RF3G_MEAS_BASE + 0x0050 (Write-only)	*/	
    } RF3G_WR_MEAS_REGS;





typedef struct
    {
    LWORD meas_fifo 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0000 (Read-only)	*/
    LWORD meas_fifo_flags	ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0004 (Read/Write)	*/
    LWORD meas_status 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0008 (Read)	*/
    LWORD spare1[13] 		ALIGN_WORD;
    LWORD clk_dvdr 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0040 (Read/Write)	*/
    LWORD samples 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0044 (Read/Write)	*/
    LWORD meas_ctrl 		ALIGN_WORD;	/* RF3G_MEAS_BASE + 0x0048 (Write-only)	*/
    LWORD stop_meas 		ALIGN_WORD;     /* RF3G_MEAS_BASE + 0x004C (Write-only)	*/
    LWORD clear_err_status 	ALIGN_WORD;     /* RF3G_MEAS_BASE + 0x0050 (Write-only)	*/	
    } RF3G_RD_MEAS_REGS;





typedef struct
    {
    LWORD meas_input 		ALIGN_WORD;	/* RF3G_INP_BASE + 0x200 */
    LWORD fltr_adc_in_mux	ALIGN_WORD;     /* RF3G_INP_BASE + 0x204 */
    LWORD ref_clk_flag 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x208 */
    LWORD conn_dvm 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x20C */
    LWORD cal_dac 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x210 */
    LWORD phase_freq 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x214 */
    LWORD spares4[2] 		ALIGN_WORD;
    LWORD dds_regs[8] 		ALIGN_WORD;	/* RF3G_INP_BASE + 0x220 */
    } RF3G_WR_INP_REGS;





typedef struct
    {
    LWORD meas_input 		ALIGN_WORD;	/* RF3G_INP_BASE + 0x200 */
    LWORD fltr_adc_in_mux	ALIGN_WORD;	/* RF3G_INP_BASE + 0x204 */
    LWORD ref_clk_flag 		ALIGN_WORD;	/* RF3G_INP_BASE + 0x208 */
    LWORD conn_dvm 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x20C */
    LWORD cal_dac 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x210 */
    LWORD phase_freq 		ALIGN_WORD;     /* RF3G_INP_BASE + 0x214 */
    LWORD spares4[2] 		ALIGN_WORD;
    LWORD dds_regs[8] 		ALIGN_WORD;	/* RF3G_INP_BASE + 0x220 */
    } RF3G_RD_INP_REGS;





typedef struct
    {
    LWORD src1_mux_ctrl 	ALIGN_WORD;	/* 0x300 */
    LWORD src2_mux_ctrl 	ALIGN_WORD;	/* 0x304 */
    LWORD meas_mux_ctrl 	ALIGN_WORD;	/* 0x308 */
    LWORD if_mux_ctrl 		ALIGN_WORD;	/* 0x30C */
    LWORD spares6[2] 		ALIGN_WORD;
    LWORD soft_reset 		ALIGN_WORD;     /* 0x318 */
    LWORD diag_reg 		ALIGN_WORD;	/* 0x31C */
    LWORD rf02_th1 		ALIGN_WORD;	/* 0x320 */
    LWORD rf02_th2 		ALIGN_WORD;	/* 0x324 */
    LWORD head_type 		ALIGN_WORD;	/* 0x328 */
    LWORD th_mux_reg 		ALIGN_WORD;	/* 0x32C */
    } RF3G_WR_TH_REGS;





typedef struct
    {
    LWORD src1_mux_ctrl 	ALIGN_WORD;	/* 0x300 */
    LWORD src2_mux_ctrl 	ALIGN_WORD;
    LWORD meas_mux_ctrl 	ALIGN_WORD;
    LWORD if_mux_ctrl 		ALIGN_WORD;
    LWORD spares6[3] 		ALIGN_WORD;
    LWORD diag_reg 		ALIGN_WORD;	/* 0x31C */
    LWORD rf02_th1 		ALIGN_WORD;
    LWORD rf02_th2 		ALIGN_WORD;
    LWORD head_type 		ALIGN_WORD;	/* 0x328 */
    LWORD th_mux_reg 		ALIGN_WORD;	/* 0x32C */
    } RF3G_RD_TH_REGS;




    
    
	
/* RF3G_STATE : size = ?? bytes */
/*
The RF3G_STATE structure will contain all the information necessary to save and re-
store a defined hardware setup. This includes shadow registers for the hardware regis-
ters, buffers used to drive the status page display, any test head context, range cal
factors used in measurements, and a boolean stating whether the state is valid.
This is the structure which is stored and loaded in store/load stored state <wexpr>.
*/


typedef struct
	{
	/* has this RF3G_STATE been initialized in a store state command */
	OLD_BOOL  			valid 					ALIGN_WORD;    
	OLD_BOOL  			left_head 				ALIGN_WORD;
	RF3G_PM_WR_REGS 	pm_shdw					ALIGN_WORD;
	RF3G_WR_MEAS_REGS 	meas_shdw				ALIGN_WORD;
	RF3G_WR_SER_REGS	ser_shdw				ALIGN_WORD;
	RF3G_WR_INP_REGS	inp_shdw				ALIGN_WORD;
	RF3G_WR_TH_REGS		th_shdw					ALIGN_WORD;
	RF3G_GPIB_PARAMS	genSettings[RF3G_MAX_GPIB_GENS]		ALIGN_WORD;
	RF3G_PORT_PARAMS	portSettings[RF3G_MAX_GPIB_GENS]	ALIGN_WORD;
	RF3G_MODE_VALS		measMode				ALIGN_WORD;
	RF3G_MODE_VALS		lastMeasure				ALIGN_WORD;    
	RF3G_RESULT_VALS	measResType				ALIGN_WORD;
	LWORD			measSamples				ALIGN_WORD;
	LWORD			measRatio				ALIGN_WORD;
	RF3G_LVL_VALS		measResult				ALIGN_WORD;
	FLOAT			measCalFactor				ALIGN_WORD;
	LWORD			measFlags				ALIGN_WORD;
	FLOAT			wbifGain				ALIGN_WORD;
	INT			lastStateLoaded				ALIGN_WORD;
	RF3G_MEAS_PARAMS	resbw					ALIGN_WORD;
	INT			utpDelay				ALIGN_WORD;
	} RF3G_STATE;



/* RF3G_LCL_VAR : */

typedef struct
	{
	} RF3G_LCL_VAR;



typedef struct
    {
    WORD num_lvars 		ALIGN_WORD;     /* current maximum lvar allocated */
    WORD cur_lvars 		ALIGN_WORD;     /* tracks last lvar max requested */
    WORD indexed_lvar 		ALIGN_WORD;     /* lvar # that supports indexed measurements */
    RF3G_LCL_VAR *lvar_base 	ALIGN_WORD;	/* pointer to local variable storage */
    } RF3G_LVAR_HDR;



typedef enum
    {
    RF3G_NO_CALS        = 0,
    RF3G_NOMINALS_LOADED,
    RF3G_ACTUALS_LOADED
    } RF3G_CAL_VALS;

/* RF3G_HDR : */


typedef struct
	{
        RF3G_LVAR_HDR 		*cur_lvar 				ALIGN_WORD;
	RF3G_STATE 		*cur_state 				ALIGN_WORD;
	RF3G_STATE 		*cur_a_state 				ALIGN_WORD;
	RF3G_STATE 		*cur_b_state 				ALIGN_WORD;
	TM_GPIB_DEVICE		*gpibDevs[RF3G_GPIB_CHANS]		ALIGN_WORD;
	RF3G_PM_RD_REGS 	*rd_pm 					ALIGN_WORD;
	RF3G_PM_WR_REGS 	*wr_pm					ALIGN_WORD;
	RF3G_WR_MEAS_REGS 	*wr_meas				ALIGN_WORD;
	RF3G_RD_MEAS_REGS 	*rd_meas				ALIGN_WORD;
	RF3G_WR_SER_REGS	*wr_ser					ALIGN_WORD;
	RF3G_RD_SER_REGS	*rd_ser					ALIGN_WORD;
	RF3G_WR_INP_REGS	*wr_inp					ALIGN_WORD;
	RF3G_RD_INP_REGS	*rd_inp					ALIGN_WORD;
	RF3G_WR_TH_REGS		*wr_th					ALIGN_WORD;
	RF3G_RD_TH_REGS		*rd_th					ALIGN_WORD;
	INT			numResults				ALIGN_WORD;
	FLOAT			fltResults[RF3G_RESULT_BUFFER_SIZE]	ALIGN_WORD;
	LWORD			rawResults[RF3G_RESULT_BUFFER_SIZE]	ALIGN_WORD;
	RF3G_CAL_VALS		whichCalsLoaded				ALIGN_WORD;			
	    
	    /* the following field is set to 0 if cur_active_head == A,
	     * or 1 if cur_active_head == B, so that writes to the meas_input
	     * register don't need to worry about the head...this field is then
	     * or'ed in to any write to the meas_input register
	     */
	LWORD			measInpHdMask				ALIGN_WORD;
	} RF3G_HDR;





typedef struct
    {
    WORD length				ALIGN_WORD;
    WORD ports[RF3G_MAX_PORT_LIST]	ALIGN_WORD;
    } RF3G_PORT_DATA;



#define RF3G_GPIB_CHAN0		(rf3g_hdr.gpibDevs[0])	/* handle for calling tmGpib*() routines */
#define RF3G_GPIB_CHAN1		(rf3g_hdr.gpibDevs[1])	/* handle for calling tmGpib*() routines */
#define RF3G_SRC1_ADDR		 6			/* GPIB Dev address: 1st RF oscillator */
#define RF3G_SRC2_ADDR		 7			/* GPIB Dev address: Optional 2nd RF oscillator */
#define RF3G_LO1_ADDR		10			/* GPIB Dev address: 1st LO oscillator */


/* This routine governs the behavior of rf3gPorts.c:progGen(), which
 * is ultimately called by several higher level routines which set
 * the RF generators.
 */
typedef enum
    {
    RF3G_NO_MATCH = 0,
    RF3G_FREQ_MATCH,
    RF3G_LVL_MATCH,
    RF3G_BOTH_MATCH,
    RF3G_CHECK_MATCH
    } RF3G_GEN_MATCH_VALS;

    
typedef enum 
    {
    RF3G_GEN_SMHU   = 0,
    RF3G_GEN_SME03     ,
    RF3G_GEN_SMIQ      ,
    RF3G_GEN_ABSENT    ,
    NUM_RF3G_GEN_MODELS 
    }RF3G_GEN_MODEL;
    
typedef struct
    {
    RF3G_GEN_VALS    gen_type;  /*generator type ( aux, lo ... )  */
    RF3G_GEN_MODEL gen_model ;  /* What model?  ( smhu, sme, ... ) */
    INT    gpib_addr        ;  /* GPIB device ID on this channel */
    LWORD  serial_no        ;  /* What serial number */
    } RF3G_GEN_STATUS;

typedef struct
    {
    RF3G_GEN_STATUS      gen_status[RF3G_MAX_GPIB_GENS];
    } RF3G_STATUS_GEN_ALL;  

extern OLD_BOOL rf_lo_gen_external;
extern RF3G_GEN_MODEL rf3g_gen_1_type;
extern RF3G_GEN_MODEL rf3g_gen_2_type;
extern RF3G_GEN_MODEL rf3g_gen_lo_type;

#endif /* ifdef RF3G_H */
