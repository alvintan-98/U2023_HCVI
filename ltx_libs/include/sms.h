#ifndef SMS_H
#define SMS_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  sms.h -- header file for sms driver
 *
 * Revision History:
 *
 * 03-05-14 jvf   SPR LTXun25942 - added SMS_MODE_HS2 for new SMS HS2
 * 03-02-10 yux   New process model - change "RESET_ALL" to "SMS_RESET_ALL" to avoid conflict with other
 *                definition (see mtplib/system_reset_flag.h)
 * 01-07-16 pssm  SPR LTXun16424 - added 'MSR_BUS_CLOCK' in the register index enum
 * 01-06-06 jvf   SPR LTXun17025 - added SMS_MODE_IF for new IF analog board
 */  

#include "include/ltx_std.h"

/** place globally required definitions here **/
/*#include "include/tm_gpib.h"*/


#define SMS_MAX_STATES               (2000)

#define SMS_PROC_MEM_32MEG           (0x02000000)  /* CPU memory size           */
#define SMS_PROC_MEM_4MEG            (0x00400000)  /* Simulator memory size     */
#define SMS_BYTES_PER_KBYTE          (1024)

#define MAX_SMS_COUNT                (16)          /* max SMS in a tester       */
#define MAX_TONE_COUNT               (32)          /* max tones in a pattern    */

#ifndef TAG_SIZE
#define TAG_SIZE               (33)				/** length of src/msr names  */
#endif


/*-------------------------------------------------------------*/
/*----------    Defines for parsing of start syntax -----------*/
/*-------------------------------------------------------------*/
#define SMS_CHANS_OMITTED           FALSE
#define SMS_CHANS_PROVIDED          TRUE
#define PM_LINE_OMITTED             FALSE
#define PM_LINE_PROVIDED            TRUE
#define ACTION_OMITTED              FALSE
#define ACTION_PROVIDED             TRUE

/*-------------------------------------------------------------*/
/*----------    Defines for parsing of tc-based syntax  -------*/
/*-------------------------------------------------------------*/
#define TYPE_WAIT_STMT              (0)
#define TYPE_READ_STMT              (1)

/*-------------------------------------------------------------*/
/*----------    Defines for SMS calc or function mode   -------*/
/*-------------------------------------------------------------*/
#define LTX_FUNCTION_ONLY            (0)
/*
** moved CALC_ONLY down to be with SOURCE_SIDE and MEASURE_SIDE
** because it was previously overlapping values with SOURCE_SIDE,
** and both MEASURE_SIDE and CALC_ONLY are used in the read
** running flag syntax which could cause problems it the future
** if we wanted to read a source running flag...
*/

/*-------------------------------------------------------------*/
/*----------    Defines for SMS units mode  -------------------*/
/*-------------------------------------------------------------*/
#define UNITS_PERCENT                (0)
#define UNITS_DECIBELS               (1)
#define UNITS_RATIO                  (2)

/*-------------------------------------------------------------*/
/*----------    Defines for VD_DATA ---------------------------*/
/*-------------------------------------------------------------*/
#define IS_VD_DATA                   (0)
#define NOT_VD_DATA                  (1)

/*-------------------------------------------------------------*/
/*----------    Defines for various SMS modes -----------------*/
/*-------------------------------------------------------------*/
#define NO_SIDE                      (0x00)
#define SOURCE_SIDE                  (0x01)
#define MEASURE_SIDE                 (0x02)
#define SOURCE_AND_MEASURE           (SOURCE_SIDE | MEASURE_SIDE)
#define	SEQUENCE_OPER		     (0x04)
#define	SMS_RESET_ALL    	     (SOURCE_AND_MEASURE | SEQUENCE_OPER)
#define CALC_ONLY                    (0x08)

#define SRC_FLAG_ONLY                (0x10)
#define MSR_FLAG_ONLY                (0x20)
#define SRC_MSR_FLAGS                (SRC_FLAG_ONLY | MSR_FLAG_ONLY)

/*-------------------------------------------------------------*/
/*----------    Defines for SMS - ap/bypass connection --------*/
/*-------------------------------------------------------------*/
#define SMS_AP_CONN_OPEN             (0x0)
#define SMS_AP_CONN_CLOSE            (0x1)
#define SMS_BYPASS_CONN              (0x2)
#define SMS_LTX_BYPASS_CONN          (0x3)

/*-------------------------------------------------------------*/
/*----------    Defines for SMS initialization   --------------*/
/*-------------------------------------------------------------*/
#define HARDWARE_ONLY                (0)
#define HARDWARE_AND_MEMORY          (1)

/*-------------------------------------------------------------*/
/*----------    Defines for SMS clock sources    --------------*/
/*-------------------------------------------------------------*/
#define MASTER_CLOCK_1               (0)
#define MASTER_CLOCK_2               (1)
#define SMS_LOCAL_CLOCK              (2)
#define LOCAL_CLOCK                  (SMS_LOCAL_CLOCK)
#define PACEMAKER_CLOCK              (3)
#define PACE_MAKER_CLOCK             (PACEMAKER_CLOCK)


/*-------------------------------------------------------------*/
/*----------    Defines for SMS clock lines      --------------*/
/*-------------------------------------------------------------*/

#define SMS_CLK_LINE_1               (0)
#define SMS_CLK_LINE_2               (1)
#define SMS_MAX_INPUT_FREQ           250.0E6 

/*-------------------------------------------------------------*/
/*----------    Defines for pattern types        --------------*/
/*-------------------------------------------------------------*/

#define SMS_SRC_SIN                  (0)           /* source sine wave   */
#define SMS_SRC_MULTI                (1)           /* source multitone   */
#define SMS_SRC_RAMP                 (2)           /* source ramp        */
#define SMS_SRC_ARB                  (3)           /* source arb         */

#define SMS_MEA_SIN                  (4)           /* measure sine       */
#define SMS_MEA_MULTI                (5)           /* measure multi      */
#define SMS_MEA_A_D                  (6)           /* measure amp & dist */
#define SMS_MEA_ARB                  (7)           /* measure arb        */


/*-------------------------------------------------------------*/
/*----------    Defines for SMS Operation mode   --------------*/
/*-------------------------------------------------------------*/

#define SMS_MODE_HS                  (0)           /* high speed mode */
#define SMS_MODE_HR                  (1)           /* high resolution */
#define SMS_MODE_IF                  (2)           /* intermediate frequency */
#define SMS_MODE_HS2                 (3)           /* bypass mode */

#define SMS_TC_START_ACTION    0xFFFF




/*-------------------------------------------------------------*/
/*----------    SMS CALIBRATION FACTORS               ---------*/
/*-------------------------------------------------------------*/
#define NOMINAL_FACTORS                (0)
#define CAL_FACTORS                    (1)



/*
** SMS convenience macros
*/
#define USE_SOURCE(which_side) ((which_side) & SOURCE_SIDE)
#define USE_MEASURE(which_side) ((which_side) & MEASURE_SIDE)
#define USE_SEQUENCE(which_side) ((which_side) & SEQUENCE_OPER)
#define USE_SRC_AND_MSR(which_side) ((which_side) & (SOURCE_AND_MEASURE))

/*
 * following are definintions for temperature funcions ( spr # 04225 )
 */
#define READ_TEMPERATURE   0x4000
#define HEAD_CARD_T        0x0001
#define ANALOG_CARD_T      0x0002


/** command line args interface structure (used in SIMulator only) **/


typedef struct
    {                      
    TEXT  *program_name ALIGN_WORD;
    LWORD code_size ALIGN_WORD;        /* &free_mem in pvi.blf, some day */
    LWORD cpu_mem_size ALIGN_WORD;
    TEXT  *cadence_file_name ALIGN_WORD;
    OLD_BOOL  create_cadence_file ALIGN_WORD;
    WORD  dbg_flag ALIGN_WORD;
    } SMS_CMD_ARGS;




typedef struct
    {
    DOUBLE clock_rate;  /* actual clock rate value */
    WORD line_num;      /* SMS clock line info is for */
    WORD clock_type;    /* uses SMS clock source #defines above */
    } SMS_CLKINFO;


typedef struct
    {
    DOUBLE samp_rate;      /* sample rate requested */
    FLOAT samp_tolerance;  /* sample rate tolerance */
    LWORD pmline;          /* PM line requested (0 if not used) */
    } SMS_CLKREQ;


typedef struct
{
  SMS_CLKINFO    clkLine[2];
  VOID           *storedSeqPtr;
  VOID           *storedSrcPtr;
  VOID           *storedMsrPtr;
  LWORD          srcSeqDataInit;        /* store the force voltage value */
  WORD           srcCommonModeDAC;      /* src common mode */
  WORD           srcCommonModeDAC2;     /* src common mode */
  WORD           msrCommonModeDAC;      /* msr common mode */
  WORD           msrCommonModeDAC2;     /* msr common mode */
  WORD           cModeSigns;            /* sign for cmodes (HR) */
  WORD           srcTrimDAC_DACMode;    /* src Trim DAC value(HS) or src DAC mode(HR) */
  OLD_BOOL           msr_connection_to_dut;
  OLD_BOOL           src_connection_to_dut;
  OLD_BOOL           msr_connection_to_ap;
  OLD_BOOL           src_connection_to_ap;
  WORD           connectToAction;       /* 0=no connection, 1 thru 8 = action number */
  OLD_BOOL           msr_bypass_mode;
} SMS_STATE;


/* SMS_HDR */


typedef struct
	{
        /*    SMS_LVAR_HDR   *cur_lvar                   ALIGN_WORD; */
        SMS_STATE      *cur_state 	           ALIGN_WORD;
	SMS_STATE      *cur_a_state                ALIGN_WORD;
	SMS_STATE      *cur_b_state                ALIGN_WORD;
	} SMS_HDR;




 
typedef enum
{
    SYNC_MODE = 0x00,
    MSR_ASYNC_MODE = 0x10,
    SRC_ASYNC_MODE = 0x11
} START_MODE;

typedef enum
{
    BANK_A = 0,
    BANK_B
} MEMORY_BANK;



 
/********************************************************/
/** Register Indexes (named from doc dated Feb 13, 98) **/
/********************************************************/

typedef enum
    {

    /** SOURCE **/  

    SRC_CLK_CNTL          = 0,  /** Source Clock Contrl                  (w)   **/
    SRC_DIVIDER,                /** Source Divider                       (w)   **/
    SRC_DAC_CLK_CNTL,           /** Source DAC Clock Control             (w)   **/
    SRC_SEQ_CLK_CNTL,           /** Source Sequencer Clock Control       (w)   **/
    SRC_SEQ_DATA_CNTL,          /** Source Sequencer Data Control        (w)   **/

    SRC_SEQ_DATA_INIT,          /** Source Sequencer Data Initialization (w/r) **/
    SRC_LOG_CNTL,               /** Source Log Control                   (w/r) **/
    SRC_LOG_CNTR,               /** Source Log Counter                   (w/r) **/
    SRC_LOG_INC,                /** Source Log Increment                 (w/r) **/
    SRC_LOG_DELAY,              /** Source Log Delay                     (w/r) **/

    SRC_CYCLE_CNTR_LO,          /** Source Cycle Counter LO              (r)   **/
    SRC_CYCLE_CNTR_HI,          /** Source Cycle Counter HI              (r)   **/
    SRC_WFM_ADDR_LO,            /** Source Waveform Address LO           (r)   **/
    SRC_WFM_ADDR_HI,            /** Source Waveform Address HI           (r)   **/
    SRC_SEQ_CNTL,               /** Source Sequencer Control             (w)   **/

    SRC_SEQ_STAT,               /** Source Sequencer Status              (r)   **/
    SRC_SEQ_ACT_CNTL,           /** Source Sequencer Action Control      (w/r) **/
    SRC_SEQ_INTR_CNTL,          /** Source Sequencer Interrupt Control   (w/r) **/
    SRC_SEQ_WFM_INTR,           /** Source Sequencer Waveform Interrupt  (r)   **/
    SRC_SEQ_PAT_INTR,           /** Source Sequencer Pattern Interrupt   (r)   **/

    SRC_SEQ_TM_ACT_DATA,        /** source Sequencer TM Action Data      (w/r) **/
    MSR_CLK_CNTL,               /** Measure Clock Contrl                 (w)   **/
    MSR_DIVIDER,                /** Measure Divider                      (w)   **/
    MSR_ADC_CLK_CNTL,           /** Measure ADC Clock Control            (w)   **/
    MSR_SEQ_CLK_CNTL,           /** Measure Sequencer Clock Control      (w)   **/

    MSR_SEQ_DATA_CNTL,          /** Measure Sequencer Data Control       (w)   **/
    MSR_LOG_CNTL,               /** Measure Log Control                  (w/r) **/
    MSR_LOG_CNTR,               /** Measure Log Counter                  (w/r) **/
    MSR_LOG_INC,                /** Measure Log Increment                (w/r) **/
    MSR_LOG_DELAY,              /** Measure Log Delay                    (w/r) **/

    MSR_CYCLE_CNTR_LO,          /** Measure Cycle Counter LO             (r)   **/
    MSR_CYCLE_CNTR_HI,          /** Measure Cycle Counter HI             (r)   **/
    MSR_WFM_ADDR_LO,            /** Measure Waveform Address LO          (r)   **/
    MSR_WFM_ADDR_HI,            /** Measure Waveform Address HI          (r)   **/
    MSR_SEQ_CNTL,               /** Measure Sequencer Control            (w)   **/

    MSR_SEQ_STAT,               /** Measure Sequencer Status             (r)   **/
    MSR_SEQ_ACT_CNTL,           /** Measure Sequencer Action Control     (w/r) **/
    MSR_SEQ_INTR_CNTL,          /** Measure Sequencer Interrupt Control  (w/r) **/
    MSR_SEQ_WFM_INTR,           /** Measure Sequencer Waveform Interrupt (r)   **/
    MSR_SEQ_PAT_INTR,           /** Measure Sequencer Pattern Interrupt  (r)   **/

    MSR_SEQ_TM_ACT_DATA,        /** Measure Sequencer TM Action Data     (w/r) **/
    SAMPLE_CLK_CNTL,            /** Sample Clock Control                 (w/r) **/
    SAMPLE_DIVIDER,             /** Sample Divider                       (w/r) **/
    SAMPLE_MODE,                /** Sample Mode                          (w)   **/

    MSR_BUS_CLOCK,              /** Measure Bus CLock (0=20MHz, 1=33MHz) (w)   **/

    MAX_REGISTER_COUNT      /***** This MUST be last entry in this list *****/

    } REGISTER_INDEX;


/********************************************************************/
/** Register Indexes for HS Analog and Head Cardswdc - 98/04/20    **/
/********************************************************************/

typedef enum
{
    /*  HS ANALOG CARD REGISTERS */

    HS_SRC_DOFF_DAC = 0,                /** Source Differential Offset DAC  **/
    HS_MSR_DOFF_DAC,                    /** Measure Differential Offset DAC **/
    HS_SRC_TRIM_DAC,                    /** Source Fine Gain Adjustment DAC **/
    HS_UNUSED_DAC,                      /** Unused adjustment DAC           **/
    HS_SRC_COFF_DAC,                    /** Source Common Mode Offset DAC   **/
    HS_SRC_DAC_SEL,                     /** Source DAC Select               **/
    HS_SRC_FILT_SEL,                    /** Source Filter Select            **/
    HS_SRC_MSR_RNG_CTL,                 /** Source / Measure Range Control  **/
    HS_MSR_COFF_DAC,                    /** Measure Common Mode Offset DAC  **/
    HS_MSR_ADC_SEL,                     /** Measure ADC Select              **/
    HS_MSR_ADC_CTL,                     /** Measure ADC Control             **/
    HS_MSR_FILT_SEL,                    /** Measure Filter Select           **/
    HS_HEAD_SEL,                        /** Head Select                     **/
    HS_HEAD_CTL,                        /** Head Control                    **/
    HS_MAIN_CONN,                       /** Main Connections                **/
    HS_UNUSED_CONN,                     /** Unused Connections              **/
    HS_AUX_CONN1,                       /** Auxiliary 1 Connections         **/
    HS_AUX_CONN2,                       /** Auxiliary 2 Connections         **/
    HS_TH_CLK_SEL,                      /** Track & Hold Clock Select       **/
    HS_TH_CLK_CTL,                      /** Track & Hold Clock Control      **/
    HS_MSR_PATH_CTL,                    /** Measure Path Control            **/
    HS_CAL_PATH_CTL,                    /** Calibration Path Control        **/
    HS_DC_MUX_CTL,                      /** DC Mux Control                  **/
    HS_ADC_DAC_DMUX,                    /** ADC / DAC Data Mux              **/
    HS_ADC_DAC_DREG,                    /** ADC / DAC Data Register         **/
    HS_GATE_5MHZ_CLK,                   /** Gated 5 MHz Clock               **/
    HS_AB_HEAD_DC_TEST,                 /** HEAD A/B DC Test Select         **/
    HS_TEST_HD_WR_REG,                  /** Test Head Write Register        **/
    HS_TEST_HD_RD_REG,                  /** Test Head Read Register         **/

    /*  HS HEAD CARD REGISTERS */

    HS_SRC_CONN_REG,                    /** Source Connect Register         **/
    HS_SRC_GAIN_REG,                    /** Source Gain Register            **/
    HS_MSR_CONN_REG,                    /** Measure Connect Register        **/
    HS_MSR_GAIN_REG,                    /** Measure Gain Register           **/
    HS_DC_MBUS_CREG,                    /** DC and Mix Bus Connect Register **/
    HS_CAL_TH_CREG,                     /** Cal Connect / T&H Register      **/

    HS_TEST_PCARD_WR,                   /** Pin Card Serial Write Test Register **/
    HS_TEST_PCARD_RD,                   /** Pin Card Serial Read Test Register  **/

    MAX_HS_ANALOG_REG       /***** This MUST be last entry in this list *****/

} HS_REG_INDEX;


/********************************************************************/
/** Register Indexes for HR Analog and Head Cardswdc - 98/04/20    **/
/********************************************************************/

typedef enum
{
  /*  HR ANALOG CARD REGISTERS */
  HR_SRC_DAC_CLK_SEL_REG = 0,
  HR_MSR_ADC_CLK_SEL_REG,
  HR_HEAD_SEL_REG,
  HR_ADC_DAC_DATA_MUX_REG,
  HR_ADC_DAC_MSW_DATA_REG,
  HR_ADC_DAC_LSW_DATA_REG,
  HR_GATED_5MHZ_CLK_REG,

  HR_SRC_DAC_MODE,
  HR_SRC_FILTER_REG,
  HR_SRC_FILTER_GAIN_REG,
  HR_HEAD_A_REG,
  HR_HEAD_B_REG,
  HR_CAL_DVM_REG,
  HR_MSR_FILTER_REG,
  HR_MSR_FILTER_GAIN_REG,
  HR_NULL_LOOP_REG,
  HR_DIG_FILTER_REG,
  HR_TEST_BUS_REG,
  HR_HEAD_SH_MODE_REG,
  HR_SRC_DAC_TRIM_REG,
  HR_TRIM_DAC_DATA_REG,

  HR_SRC_COFF_REG_2,
  HR_SRC_COFF_REG_1,
  HR_SRC_COFF_SIGN,

  HR_MSR_COFF_REG_2,
  HR_MSR_COFF_REG_1,
  HR_MSR_COFF_SIGN,

  HR_SRC_ATTEN_CONN_REG,
  HR_SRC_CAL_CONN_REG,
  HR_MSR_GAIN_CONN_REG,
  HR_MSR_CAL_CONN_REG,
  HR_CAL_CONN_REG,
  HR_AP_FLTR_CONN_REG,

  HR_SRC_DAC_DGAIN_REG,
  HR_SRC_DAC_DOFF_REG,
                      
  HR_SRC_ADJ_GAIN_REG,
  HR_SRC_ADJ_OFF_REG,
                      
  HR_SERIAL_DAC_REF_CNTL,
  /*  HR HEAD CARD REGISTERS */
  MAX_HR_ANALOG_REG       /***** This MUST be last entry in this list *****/

} HR_REG_INDEX;



/********************************************************/
/** Memory Indexes (named from doc dated Mar 9, 98)    **/
/********************************************************/
typedef enum
    {
      
    MEM_SRC_ACTION      = 0,  /** Source Action         **/
    MEM_SRC_LOG,              /** Source Log            **/
    MEM_SRC_UNUSED,           /** Source Unused         **/
    MEM_SRC_UNUSED_BANK_A,    /** Source Unused Bank A  **/
    MEM_SRC_UNUSED_BANK_B,    /** Source Unused Bank A  **/
    
    MEM_SRC_IGEN_A,           /** Source IGEN_A         **/
    MEM_SRC_IGEN_B,           /** Source IGEN_B         **/
    MEM_SRC_AGEN_A,           /** Source AGEN_A         **/
    MEM_SRC_AGEN_B,           /** Source AGEN_B         **/
    MEM_SRC_DATA_A,           /** Source DATA_A         **/

    MEM_SRC_DATA_B,           /** Source DATA_B         **/
    MEM_MSR_ACTION,           /** Measure Action        **/
    MEM_MSR_LOG,              /** Measure Log           **/
    MEM_MSR_UNUSED,           /** Measure Unused        **/
    MEM_MSR_UNUSED_BANK_A,    /** Measure Unused Bank A **/

    MEM_MSR_UNUSED_BANK_B,    /** Measure Unused Bank A **/
    MEM_MSR_IGEN_A,           /** Measure IGEN_A        **/
    MEM_MSR_IGEN_B,           /** Measure IGEN_B        **/
    MEM_MSR_AGEN_A,           /** Measure AGEN_A        **/
    MEM_MSR_AGEN_B,           /** Measure AGEN_B        **/

    MEM_MSR_DATA_A,           /** Measure DATA_A        **/
    MEM_MSR_DATA_B,           /** Measure DATA_B        **/    
    MAX_MEMORY_COUNT    /***** This MUST be last entry in this list *****/

    } MEMORY_INDEX;

#endif /** SMS_H **/










