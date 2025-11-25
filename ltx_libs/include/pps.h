#ifndef PPS_H
#define PPS_H
/*
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 *  PPS.H -- header file for pps
 *
 * Revision History:
 *
 *  98-02-18   rtp  Created from pvi.h and 98-01-09 design spec.
 */

#ifndef PPS_OPCODES_H
#include "include/pps_opcodes.h"
#endif

#include "include/tc_pinmap.h"

#define READ_AF_FROM_HEAD       1
#define READ_AF_FROM_PMPC       2

/* PPS_MAX_CHAN required by ltx2/globals.c */
#define PPS_MAX_CHAN               32
#define PPS_CHANS_PER_MODULE        4

#define PPS_NUM_HEADS               2

#define PPS_MAX_PARALLEL_CHANS     32
#define PPS_MAX_SERIES_CHANS        4

#define PPS_NUM_ICLAMP_RNGS         4

#define PPS_ALL_CHAN_SET      0xffffffff
#define PPS_FIRST_CHAN_SET    0x11111111

#define PPS_MAX_SEQUENCES     1000
#define PPS_MAX_AVERAGES     32768

#define PPS_LONG_REG_MASK   0xff0000

/* defines for ECPS */
#define FIRST_ECPS_CHAN     13    /* logically connected to CPS 13 */
#define LAST_ECPS_CHAN      16    /* logically connected to CPS 16 */
#define NUM_ECPS_CHANNELS   4     /* 4 channels of ECPS */
#define LOGICAL_ECPS_CHANSET 0x0000f000 /* logical ECPS channels */

#define FIRST_PHYS_ECPS     17    /* (starting with index 0) */
#define LAST_PHYS_ECPS      29    /* (starting with index 0) */

#define ECPS_PRESENT        1     /* ECPS is present in inventory */
#define ECPS_DEFINED        2     /* ECPS is defined by application */
#define ECPS_MODE           3     /* ECPS booster is enabled */

#define CPS_CHANNELS_ONLY          1 /* only CPS channels */  
#define ECPS_BASE_CHANNELS_ONLY    2 /* only ECPS base channels */
#define ECPS_BOOSTER_CHANNELS_ONLY 3 /* only ECPS BOOSTER channels */
#define ALL_CHANNELS               4 /* CPS channels + booster channels */
#define CPS_PHYSICAL_CHANNELS      5 /* all physical CPS channels */
#define ALL_PHYSICAL_CHANNELS      6 /* all physical channels */

/* now, on to all the driver stuff */

#define PPS_BAD_CHAN        0xff00  /* used to mark removed or invalid channels in PPS_CHAN_DATA */
#define PPS_CHAN_LIST_END   0x0000  /* end of channel list marker */

/* controller status bits */
#define PPS_HEAD_A_ON         0x10
#define PPS_HEAD_B_ON         0x20

#define PPS_HEAD_A_OFF_LATCH 0x100
#define PPS_HEAD_B_OFF_LATCH 0x200

#define FAULT_IF_PPS_SEQ_RUNNING         1
#define FAULT_IF_PPS_SEQ_NOT_RUNNING     2
#define FAULT_IF_PPS_SEQ_DEFINING        4
#define FAULT_IF_PPS_SEQ_NOT_DEFINING    8
#define FAULT_IF_PPS_NOT_CONNECTED    0x10
#define NO_FAULT_IF_HEAD_OFF          0x20
#define NO_FAULT_IF_HW_FAULTS         0x40

#define PPS_MAX_STORED_STATES 800
#define PPS_MAX_LCL_VARS        30 /* programmed range */
#define PPS_LCL_VARS_MEM        32 /* reserved space */
#define PPS_LCL_VAR_DEPTH     1024
#define PPS_LCL_VAR_MASK      0x1f

/* fifo read status */
typedef enum { TRANSFER_DONE          = 0,
               READ_DONE              = 1,
               FLOAT_MEAS_SEQ_RUNNING = 2,
               SHORT_MEAS_SEQ_RUNNING = 3 } eFIFO_RD_STS;

/* fifo read status */
typedef enum { PPS_BOOT           =    1,
               PPS_CONFIG         =    2,
               PPS_REINIT         =    4,
               PPS_SA_SW_ON       =    8,
               PPS_RESET_STMT     = 0x10,
               PPS_PLS_CONT_CHNG  = 0x20,
               PPS_CLR_FAULTS     = 0x40 } eINIT_LEVEL;

/* PPS SPECIFIC DEBUG FLAGS */
#define PPS_DBG_CALS        RES_DBG_BIT1    /* 0x0080, from tm_macros.h */
#define PPS_DBG_SEQ         RES_DBG_BIT2    /* 0x0100, from tm_macros.h */
#define PPS_DBG_STATUS      RES_DBG_BIT3    /* 0x0200, from tm_macros.h */
#define PPS_DBG_SHDW_MACROS RES_DBG_BIT4    /* 0x0400, from tm_macros.h */
#define PPS_DBG_MALLOC      RES_DBG_BIT5    /* 0x0800, from tm_macros.h */
#define PPS_DBG_INT	    RES_DBG_BIT6    /* 0x1000, from tm_macros.h */  

#define PPS_DBG_1000        RES_DBG_BIT6    /* 0x1000, from tm_macros.h */
#define PPS_DBG_2000        RES_DBG_BIT7    /* 0x2000, from tm_macros.h */
#define PPS_DBG_4000        RES_DBG_BIT8    /* 0x4000, from tm_macros.h */

#define USER_ENABLED_LOGMSG_(a)    if (Interrupt_Logmsg != 0) a

#ifdef OLD_DEBUG
#define DEBUG_CALS_(a)   if (debug_flag & PPS_DBG_CALS) \
                            a
#define DEBUG_SEQ_(a)   if (debug_flag & PPS_DBG_SEQ) \
                a
#define DEBUG_STATUS_(a)   if (debug_flag & PPS_DBG_STATUS) \
                a
#define DEBUG_SHDW_(a)      if (debug_flag & PPS_DBG_SHDW_MACROS) \
                a
#define DEBUG_MALLOC_(a)      if (debug_flag & PPS_DBG_MALLOC) \
                a
#define DEBUG_INT_(a)	    if ( debug_flag & PPS_DBG_INT ) \
		a 
#define DEBUG_NOT_1000_(a)      if (!(debug_flag & PPS_DBG_1000)) a
#define DEBUG_1000_(a)      if (debug_flag & PPS_DBG_1000) a
#define DEBUG_2000_(a)      if (debug_flag & PPS_DBG_2000) a
#define DEBUG_4000_(a)      if (debug_flag & PPS_DBG_4000) a
#else
#define DEBUG_CALS_(a)   /* a */
#define DEBUG_SEQ_(a)    /* a */
#define DEBUG_STATUS_(a)    /* a */
#define DEBUG_SHDW_(a)      /* a */
#define DEBUG_MALLOC_(a)    /* a */
#define DEBUG_INT_(a)	    /* a */ 
#define DEBUG_NOT_1000_(a)    /* a */
#define DEBUG_1000_(a)    /* a */
#define DEBUG_2000_(a)    /* a */
#define DEBUG_4000_(a)    /* a */
#endif

/* PPS force/measure function types */
typedef enum { CHAN_FI =    1,
               CHAN_FV =    2,
               CHAN_MI =    4,
               CHAN_MV =    8,
               CHAN_MS = 0x18,
               CHAN_CL = 0x20 } ePPS_FUNCTION_TYPE;

/* MAIN CPU MEMORY SIZE DEFINITIONS */
#define PPS_PROC_MEM_2MEG    0x00200000
#define PPS_PROC_MEM_16MEG   0x01000000

#define PPS_BYTES_PER_KBYTE     1024

/* PPS DRIVER CONTEXT DEFINITIONS */
typedef enum {  PPS_NOT_LOADED        = 0,
                PPS_LOADED            = 1,
                PPS_ALLOC_ERROR       = 2,
                PPS_FPGA_LOADED       = 3,
                PPS_SERIALIZER_LOADED = 4,
                PPS_ACTIVE            = 5,
                PPS_CONNECTED         = 6,
                PPS_SEQ_DEF           = 7,
                PPS_SEQ_RUNNING       = 8
    } eDRIVER_CONTEXT;

/* Command Line Args Interface Structure (used in SIMulator only) */
typedef struct
    {
    TEXT  *program_name;
    LWORD  dbg_flag;
    LWORD  code_size;        /* &free_mem in pps.blf, some day */
    LWORD  cpu_mem_size;
    LWORD  seq_mem_size;
    TEXT  *cadence_file_name;
    BOOL   create_cadence_file;
    } PPS_CMD_ARGS;

/* define sequencer hardware r/w, shadow structures */
typedef struct
    {
                                   /*          write                        read */
    VOLATILE LWORD seq_pc;         /* 00.00.00 SQSADR sequencer start adr   SQPCNT sequencer program counter */
    VOLATILE LWORD null_14;        /* 00.00.04                              SQSTMR sequencer sequence timer */
    VOLATILE LWORD unused_08;      /* 00.00.08  */
    VOLATILE LWORD unused_0c;      /* 00.00.0c  */
    VOLATILE LWORD seq_csr;        /* 00.00.10                              Sequencer CSR R/W  */
    VOLATILE LWORD seq_rpt_ctr;    /* 00.00.14                              SQRCNT sequencer repeat counter */
    VOLATILE LWORD meas_cntr;      /* 00.00.18                              SQMCNT sequencer measure counter */
    VOLATILE LWORD seq_meas_timer; /* 00.00.1c                              SQMTMR sequencer measure timer */
    VOLATILE LWORD fault_reg;      /* 00.00.20 FLTMSK fault mask reg        FLTREG fifo fault reg */
    VOLATILE LWORD alarm_reg;      /* 00.00.24 ALRMSK alarm mask reg        ALMREG fifo alarm reg */
    VOLATILE LWORD fflag_rg;       /* 00.00.28 FIFORST reset receive fifo   FIFOSR fifo status reg */
    VOLATILE LWORD f_a_int_clr;    /* 00.00.2c fault/alarm interrupt reset register*/     
    VOLATILE LWORD fifo_dc;        /* 00.00.30                              FIFORD fifo data read reg */
    VOLATILE LWORD config_pmpc;    /* 00.00.34 HSELRG head select reg       HSELRG head select reg */
    VOLATILE LWORD fpga_c;         /* 00.00.38 FPGA programming Control */
    VOLATILE LWORD fpga_d;         /* 00.00.3C FPGA programming Data and Readback */
    VOLATILE LWORD unused2[15];    /* Empty Space */
    VOLATILE LWORD trbus_rg;       /* 00.00.7C Trigger Bus control Register */   
#ifdef SIM
             BOOL simulated_seq_flag;
#endif
    } PPS_WR_FPGA_REGS;

typedef struct
    {
                                   /*          write                        read */
    VOLATILE LWORD seq_pc;         /* 00.00.00 SQSADR sequencer start adr   SQPCNT sequencer program counter */
    VOLATILE LWORD seq_cell_timer; /* 00.00.04                              SQSTMR sequencer sequence timer */
    VOLATILE LWORD unused_08;      /* 00.00.08  */
    VOLATILE LWORD unused_0c;      /* 00.00.0c  */
    VOLATILE LWORD seq_csr;        /* 00.00.10                              Sequencer CSR R/W  */
    VOLATILE LWORD seq_rpt_ctr;    /* 00.00.14                              SQRCNT sequencer repeat counter */
    VOLATILE LWORD meas_cntr;      /* 00.00.18                              SQMCNT sequencer measure counter */
    VOLATILE LWORD seq_meas_timer; /* 00.00.1c                              SQMTMR sequencer measure timer */
    VOLATILE LWORD fault_reg;      /* 00.00.20 FLTMSK fault mask reg        FLTREG fifo fault reg */
    VOLATILE LWORD alarm_reg;      /* 00.00.24 ALRMSK alarm mask reg        ALMREG fifo alarm reg */
    VOLATILE LWORD fflag_rg;       /* 00.00.28 FIFORST reset receive fifo   FIFOSR fifo status reg */
    VOLATILE LWORD unused_2c;      /* 00.00.2c */
    VOLATILE LWORD fifo_dc;        /* 00.00.30 FIFORST reset receive fifo   FIFORD fifo data read reg */
    VOLATILE LWORD config_pmpc;    /* 00.00.34 HSELRG head select reg       HSELRG head select reg */
    VOLATILE LWORD fpga_c;         /* 00.00.38 FPGA programming Control */
    VOLATILE LWORD fpga_d;         /* 00.00.3C FPGA programming Data and Readback */
    VOLATILE LWORD unused2[15];    /* Empty Space */
    VOLATILE LWORD trbus_rg;       /* 00.00.7C Trigger Bus control Register */   
    } PPS_RD_FPGA_REGS;

typedef struct
    {
                          /*           write                        read */
    VOLATILE LWORD ser_reg_file; /* 80.00.00 SERRGF serializer reg file */
    } PPS_SEQ_LCL_REGS;

typedef enum {

        PMPC_FAULTS         = 0x00, /* read|write */
        PMPC_VFAULTS        = 0x01, /* read|write */
        PMPC_GATE_CTRL_RW   = 0x02, /* read (was 0xb) */
        PMPC_VOUT_CONFIG    = 0x03, /* read|write */
        PMPC_EE_W_ADR       = 0x04, /* read|write */
        PMPC_EE_DATA        = 0x05, /* read|write */
        PMPC_TEMPERATURE    = 0x06, /* read|write */
        PMPC_HD2_CABLE_LOOP = 0x07, /* read|write */
        PMPC_POS_TRIM       = 0x08, /*      write */
        PMPC_NEG_TRIM       = 0x09, /*      write */
        PMPC_LEDS           = 0x0a, /*      write */

        PMPC_EE_R_ADR       = 0x0c, /* read|write */
        SPARE_0x0d          = 0x0d,
        PMPC_ID_EE_ADR      = 0x0e,
        SPARE_0x0f          = 0x0f,

        PMPC_POS_RAIL_MAX_L = 0x10, /*      write */
        PMPC_POS_EMPTY_LIM  = 0x11, /*      write */
        PMPC_POS_V_DROOP    = 0x12, /*      write */
        PMPC_POS_ADC_RECENT = 0x13, /* read       */
        PMPC_POS_ADC_PEAK   = 0x14, /* read|write */
        SPARE_0x15          = 0x15,
        PMPC_POS_GBL_LIM    = 0x16, /*      write */
        PMPC_POS_RAIL       = 0x17, /* read       */

        PMPC_NEG_RAIL_MAX_L = 0x18, /*      write */
        PMPC_NEG_EMPTY_LIM  = 0x19, /*      write */
        PMPC_NEG_V_DROOP    = 0x1A, /*      write */
        PMPC_NEG_ADC_RECENT = 0x1B, /* read       */
        PMPC_NEG_ADC_PEAK   = 0x1C, /* read|write */
        SPARE_0x1d          = 0x1D,
        PMPC_NEG_GBL_LIM    = 0x1E, /*      write */
        PMPC_NEG_RAIL       = 0x1F, /* read       */

        HEAD_AMP_SUSPEND    = 0x20, /*      write channel suspend reg */
        HEAD_FVI_MI_RNG_MODE= 0x21, /* read/write select the fv/i mi range/mode */
        HEAD_MV_RNG_MODE    = 0x22, /* read/write select the mv range/mode */
                                    /* read/write channel sense/gate/conn controls */

        HEAD_PER_MOD_CAL    = 0x23, /* read/write module calibration reg */
        HEAD_PER_CHAN_CAL   = 0x24, /* read/write channel calibration reg */

        HEAD_GATE_CTRL_V    = 0x25, /* read/write channel gate reg hardware does nothing */
        FORCE_DAC           = 0x26, /*      write channel force dac */

        HEAD_MEASURE_CMD    = 0x27, /* initiale voltage or current ADC */

        HEAD_CBIT_DATA      = 0x28, /* read/write channel cbits data reg */

        HEAD_TEMPERATURE    = 0x29, /* read|write */

        HEAD_STATUS_REG     = 0x2a, /* read/write channel status reg */

        HEAD_EE_DATA        = 0x2b, /* read/write cal eeprom data */
        HEAD_EE_W_ADR       = 0x2c, /*      write cal eeprom write address */
        HEAD_EE_R_ADR       = 0x2d, /*      write cal eeprom read address */

        HA_FILTER_CNTRL     = 0x2e, /*      write channel filter_reg */
        HEAD_IDDQ_CNTRL     = 0x2f, /*      write channel iddq control */

        HEAD_IMAX_CLMP_REG  = 0x30, /*      write channel imax clamp dac */
        HEAD_IMIN_CLMP_REG  = 0x31, /*      write channel imin clamp dac */
        HEAD_ECPS_ISINK_REG = 0x31, /*      write channel ecps isink dac */
        HEAD_VMAX_CLMP_REG  = 0x32, /*      write channel vmax clamp dac */
        HEAD_ECPS_RAIL_POWER_REG  = 0x32, /*      write channel ecps rail power dac */
        HEAD_VMIN_CLMP_REG  = 0x33, /*      write channel vmin clamp dac */

        HEAD_LIMIT_NEG      = 0x34, /*      write channel limit neg dac */
        HEAD_LIMIT_POS      = 0x35, /*      write channel limit pos dac */
        HEAD_QUIESCENT_NEG  = 0x36, /*      write channel quiescent neg dac */
        HEAD_QUIESCENT_POS  = 0x37, /*      write channel quiescent pos dac */

        HEAD_IMAX_CLMP_SAFE = 0x38, /*      write channel imax clamp safe value */
        HEAD_IMIN_CLMP_SAFE = 0x39, /*      write channel imin clamp safe value */

        HEAD_RD_CLOCK_DISABLE    = 0x3a,   /*  some register that mysteriously started showing up in memory maps */
        HEAD_LOOP_COMPENSATION   = 0x3b,   /*  ECPS register for loop compensation */
        HEAD_ECPS_IDENTIFICATION = 0x3c,   /*  ECPS identification register */

        HEAD_DUMMY_REG_TO_KEEP_NEXT_PPS_REG_EVEN = 0x3d, /* dummy register I put in because the comment next to
							    NEXT_PPS_REG says keep it even.  I was too afraid
							    to find out what might happen if I didn't.  
							    */

        NEXT_PPS_REG        = 0x3e, /* keep this EVEN */

        LAST_PPS_REG        = 0x3f
    } ePPS_CHAN_REGS;

/* define channel hardware shadow structures */
typedef struct
    {
    WORD   w_reg_wrd[NEXT_PPS_REG];
    } PPS_WR_CHAN_REGS_WRD;

 /*-----  STRUCTURES  -----*/

/* PPS_GAIN_OFF: */

typedef struct
    {
    FLOAT gain;
    FLOAT offset;
    } PPS_GAIN_OFF;

/* PPS_CHAN_DATA */
/* The PPS_CHAN_DATA structure is used to represent the channel data passed to the
 * driver from the test statement compiler syntax routines. THe user can specify
 * channel data as individual words (<wexpr>), or as a constant set (<set_expr>), or
 * as a constant or variable list <list_expr>). The driver will convert all these
 * formats to the PPS_CHAN_DATA format in the routine set_chan() in pps_chan.c.
 * We chose the list format because Cadence list expressions imply an ordering of
 * the channels in the expression which can be important when reading data back
 * from the PPS hardware.
 * In addition, at boot time, the TM_CONFIG action packet sends, among other things,
 * a list of the channels that were found by hardware polling. This list is the master
 * list against which all test statement compiler channel data packets are tested
 * for validiity.
 */
typedef struct
    {
    LWORD  chan_set;                  		/* bit representation of channels in chan[] */
    LWORD  chan_list[PPS_MAX_CHAN+1]; 		/* a regular list */
    LWORD  chan_output_index[PPS_MAX_CHAN+1]; 	/* used only in pin related syntax */
					    	/* to place results in apropriate places*/
						/* in the output array taking into account */
						/* disabled sites */						
    } PPS_CHAN_DATA;

/*
The PPS_GATE_STATE structure will contain the information necessary
to save and restore the gate on/off function
 */
typedef struct
    {
    WORD     head_gate_ctrl;
    WORD     at_def_head_fvi_mi_rng_mode;
    WORD     at_def_head_mv_rng_mode;
    WORD     shdw_force_dac_value;
     } PPS_GATE_STATE_PER_CHAN;

typedef struct
    {
    /* storage for quick access to cal factors during measurements */
    FLOAT          imeas_cal_gain;
    FLOAT          imeas_cal_offset;
    FLOAT          vmeas_cal_gain;
    FLOAT          vmeas_cal_offset;

    LWORD          chan_group_set;
   ePPS_MULTI_CHAN chan_group_type;
    LWORD          booster_chan_set;

   ePPS_VLOOP_COMP cap_comp_fv_mode;

    WORD          last_loop_c_range;/* fv */
    WORD          last_loop_r_range;/* fi */

    FLOAT          last_t1;
    FLOAT          last_t2;
    FLOAT          last_gain;

    WORD           imax_clamp;
    WORD           imin_clamp;

    WORD           head_fvi_mi_rng_mode;
    WORD           head_mv_rng_mode;

    WORD           force_dac_value;
    WORD           rail_dac_value;

    WORD           ecps_isink_dac_value;

    WORD           vmax_clamp_dac;
    WORD           vmin_clamp_dac;

    WORD           last_meas_mode;
    WORD           chan_group_size;

    /* 16 bit head amp control shadow registers */
    WORD   w_reg_wrd[NEXT_PPS_REG];
    } PPS_STATE_PER_CHAN;

/* PPS_STATE : size = ?? bytes */
/*
The PPS_STATE structure will contain all the information necessary to save and re-
store a defined hardware setup. This includes shadow registers for the hardware regis-
ters, buffers used to drive the status page display, any test head context, range cal
factors used in measurements, and a boolean stating whether the state is valid.
This is the structure which is stored and loaded in store/load stored state <wexpr>.
*/
typedef struct pps_state
    {
    LWORD               state_num;
    LWORD               pm_cntrl; /* write PM mux connect reg */

    PPS_CHAN_DATA       chan_data;

    PPS_STATE_PER_CHAN  state_per_chan[PPS_MAX_CHAN+1];
    } PPS_STATE;

/*  one per head */
typedef struct
    {
      /* These are created at define time and used at sequencer done */
      /* Each word has one bit per channel */
    LWORD   used_chan_set;  /* channels used in this sequence, don't mess with the others */

    LWORD   used_lcl_v_set[PPS_LCL_VARS_MEM];     /* scaler lvl's v used */
    LWORD   used_lcl_i_set[PPS_LCL_VARS_MEM];     /* scaler lvl's i used */

    LWORD   averaged_lcl_var_set[PPS_LCL_VARS_MEM]; /* scaler lvl's averaged */

    LWORD   used_indexed_lcl_v_set;               /* indexed lvl's v used */
    LWORD   used_indexed_lcl_i_set;               /* indexed lvl's i used */
      /* each local variable may have a different average value
         but it cannot change in a sequence */
    LCOUNT  average_num_lcl[PPS_LCL_VARS_MEM];
    } PPS_SEQ_LVL_CTRL;

/*
 * This structure is a header for each defined sequence.
 * Its purpose is to allow the driver to access and initiate a defined sequence.
 * These structures are dynamically allocated at runtime
 * N.B.: It is a linked list
 */
typedef struct pps_seq
    {
    struct pps_seq *next;
    LWORD         *start_pos;  /* starting adr in sequencer mem for this sequence */
    LWORD          gate_in_seq_set;
    LWORD          dac_in_seq_set;

    PPS_SEQ_LVL_CTRL seq_lvl_ctrl;

    LCOUNT         seq_num;    /* if specified by number, else -1 */
    LWORD          size;       /* size, in bytes, of this sequence */
    PPS_GATE_STATE_PER_CHAN seq_define_state[PPS_MAX_CHAN+1]; /* minimum state info */
    WORD           force_dac_offset[PPS_MAX_CHAN+2];          /* gate on info */
   eSEQ_VALIDITY   valid;      /* marks this sequence as valid */

    TEXT           seq_name[2];/* KEEP as LAST entry, if specified by name, starts here */
                               /* allocate more if name is longer than 1 character */
    } PPS_SEQ;

/*
This structure contains the information required to manage the PPS sequencer
memory, including allocation, and maintenance of defined sequences. 
There are two of these structures, one for each head.
The seq_ptr is initialized to NULL at boot time.
As each sequence is defined, a new PPS_SEQ is allocated.
*/
typedef struct
    {                                /* where used:
                                        Defining 
                                          Running
                                            Static */
    PPS_SEQ   *next;                 /* D R S */ /* pointer to linked list of sequences */
    PPS_SEQ   *cur_seq;              /* D R   */ /* points to current sequence */

    LWORD     *seq_mem_base;         /*     S */ /* pointer to sequencer memory starting address */
    LWORD     *last_loc;             /*     S */ /* pointer to last sequencer memory location */

    LWORD     *cur_pos;              /* D     */ /* pointer to next sequencer memory write address */
    LWORD     *pre_cell_dly;         /* D     */ /* pointer to previous cell delay cmd */
    LWORD     *loop_back_adr;        /* D     */

    LWORD      total_mem;            /*     S */ /* total # of bytes of sequencer memory for this head */

    LWORD      cell_number;          /* D     */ /* first cell is special */
    LCOUNT     cell_delay_ticks;     /* D     */ /* delay cannot change in a cell */
    LCOUNT     cell_meas_ave;        /* D     */ /* average cannot change in a cell */
    LWORD      seq_state;            /* D R   */ /* set to PPS_SEQ_STOPPED, PPS_SEQ_RUNNING */

    LCOUNT     cell_cmd_ticks;       /* D     */
    LCOUNT     meas_cmd_ticks;       /* D     */
    LWORD      meas_cmd_set;         /* D     */

    LWORD      gate_on_set;          /* D     */
    LWORD      gate_off_hiz_set;     /* D     */
    LWORD      gate_off_loz_set;     /* D     */

    LWORD      previous_ext_wait_cmd;/* D     */
    LWORD      previous_cell_type;   /* D     */
    LWORD      eos_allowed;          /* D     */ /* cell creation status */
    } PPS_SEQ_HDR;

/* PPS_MEAS : size = 8 bytes */
/*
The PPS_MEAS struct contains fields used to store the result of either a voltage, cur-
rent, or simultaneous voltage/current measurement. */

typedef struct
    {
    union { FLOAT  f;
            LCOUNT i; } v_meas;
    union { FLOAT  f;
            LCOUNT i; } i_meas;
    } PPS_MEAS;

typedef struct
    {
    PPS_MEAS    s_lvar [PPS_LCL_VARS_MEM+1];
    } SCALER_LVAR;

typedef struct
    {
    PPS_MEAS    i_lvar [PPS_LCL_VAR_DEPTH];
    } INDEXED_LVAR;

/* PPS_LVAR_HDR shared by both heads */
typedef struct
    {
    SCALER_LVAR    s_data [PPS_MAX_CHAN+1];
    INDEXED_LVAR   i_data [PPS_MAX_CHAN+1];
   eFIFO_RD_STS sequence_rd_status;
    } PPS_LVAR_DATA;

/* PPS_LVAR_DEPTH one per head */
typedef struct
    {
    LWORD      cur_v_index [PPS_MAX_CHAN+1]; /* next index offset */
    LWORD      cur_i_index [PPS_MAX_CHAN+1]; /* next index offset */
    LWORD      meas_depth;
    } PPS_LVAR_INDEX;

typedef struct
    {
    WORD      dac_val[PPS_NUM_ICLAMP_RNGS];
    } ICLAMP_RNG;

typedef struct
    {
    LWORD        head_amp_i_clamp;
    LWORD        head_amp_v_clamp;
    LWORD        head_amp_hs_open_kelvin;
    LWORD        head_amp_ls_open_kelvin;
    LWORD        head_amp_ixt_clamp;
    LWORD        pmpc_low_energy_set;
    } PPS_ALARM_SETS;

typedef struct
{

    LWORD        head_amp_clamp_fault_set;
    LWORD        head_over_temp_set;
    LWORD        head_pwr_down_set;
    LWORD        interlock_not_safe_set;
    LWORD        invalid_scm_key_set;
    LWORD        pmpc_gated_off_set;
    LWORD        pmpc_global_limit_set;
    LWORD        pmpc_over_temp_set;
    LWORD        pmpc_over_v_set;
    LWORD        pmpc_under_v_set;
    LWORD        pmpc_to_head_cable_open_set;
    LWORD        pmpc_to_ctrl_cable_open_set;
} PPS_FAULT_SETS;

/* PMPC_ID_EEPROM - PMPC's id eeprom readable from the fpga ONLY */
typedef struct
    {
    WORD   id;              /* board id               [0] */
    WORD   rev;             /* board rev level        [1] */
    WORD  snum[2];          /* board serial number    [2:3] */
    BYTE   var;             /* board variation number [4] upper byte */
    BYTE   chk1;            /* first checksum         [4] lower byte */
    WORD   store_ct;        /* eeprom store count     [5] */
    WORD  trnum[2];         /* tranmittal number      [6:7] */
    WORD   mf_date;         /* manufacturing date     [8] */
    WORD   user_id;         /* user id                [9] */
    BYTE   user_rev;        /* user rev               [10] upper byte */
    BYTE   user_var;        /* user variation         [10] lower byte */
    WORD  status[2];        /* error status code      [11:12] */
    WORD   err_date;        /* error date             [13] */
    BYTE   soft_vers;       /* software version       [14] upper byte */
    BYTE   soft_rev;        /* software rev           [14] lower byte */
    BYTE   rwk_ctr;         /* rework center          [15] upper byte */
    BYTE   chk2;            /* second checksum        [15] lower byte */
    }PMPC_ID_EEPROM;

/* PMPC_ID_EEPROM_PER_HD */
typedef struct
    {
    PMPC_ID_EEPROM   rail_ps_per_mod[PPS_MAX_CHAN/4];
    } PMPC_ID_EEPROM_PER_HD;

/* PMPC_ID_EEPROM_PER_TESTER */
typedef struct
    {
    PMPC_ID_EEPROM_PER_HD   rail_ps_per_hd[2];
    } PMPC_ID_EEPROM_PER_TESTER;

/*
This structure contains the per head information
*/

typedef struct
    {
    PPS_SEQ_HDR  pps_seq_hdr;

    LWORD	 alarms;
    LWORD	 faults;
    LWORD	 fault_code;
    LWORD  	 alarm_mask;
    LWORD	 head_amp_over_temp_chan_set;

    LWORD        head_status_reg[PPS_MAX_CHAN+1];

    LWORD        suspended_chan_set;

    LWORD        actual_module_set;
    LWORD        actual_chan_set;
    LWORD        actual_pulse_chan_set;
    LWORD        actual_ecps_chan_set;
    LWORD        scm_cps_only_chan_set;
    LWORD        pulse_enabled_chan_set;
    LWORD        ecps_enabled_chan_set;
    LWORD        ecps_mode_chan_set;

    LWORD        alarm_ready_chan_set;
    LWORD        alarm_ready_module_set;
    LWORD        alarm_ready_pmpc_chan_set;
    LWORD        alarm_ready_pmpc_module_set;
    LWORD        cps_var_one_set; /* may have dynamic adc */

    LWORD	 ha_inverse_intlck_module_set;
    LWORD	 ha_inverse_intlck_chan_set;
    LWORD	 ctrl_inverse_intlck_module_set;
    LWORD	 ctrl_inverse_intlck_chan_set;

    LWORD        old_status_reg;

    LWORD        special_function_flags;

    LWORD        statement_group_size;

    LWORD        expanded_group_error;

    LWORD        site_chan_set[MAX_SITES+1];

    ICLAMP_RNG   max_i_clamp[PPS_MAX_CHAN+1];/* the i clamp ranges */
    ICLAMP_RNG   min_i_clamp[PPS_MAX_CHAN+1];
    ICLAMP_RNG   ecps_max_i_clamp[PPS_MAX_CHAN+1];/* the i clamp ranges */

    ICLAMP_RNG   safe_max_i_clamp[PPS_MAX_CHAN+1];
    ICLAMP_RNG   safe_min_i_clamp[PPS_MAX_CHAN+1];
    WORD         i_clamp_gt_500ma[PPS_MAX_CHAN+2];

    WORD         baseline[PPS_MAX_CHAN/4];
    WORD         ecps_baseline[NUM_ECPS_CHANNELS];

    PMPC_ID_EEPROM pmpc_id_eeprom[PPS_MAX_CHAN/4];

    PPS_LVAR_INDEX lvar_index;

   ePPS_PIN_CHAN   doing_pin_or_chan;
    BOOL           force_independent_status;
    BOOL           enable_extended_range;
    BOOL           head_configured;
    BOOL           enable_raw_meas;
    BOOL           disable_ishare;
    BOOL           disable_cap_comp;
    BOOL           disable_i_limit;
    BOOL           disable_quiescent;
    BOOL           head_12v_on;
    BOOL	   interlocks_disabled;
    BOOL	   interlocks_faults_active;
    BOOL	   alarms_disabled; 
    BOOL	   alarm_int_enabled;
    BOOL           fault_int_enabled;
    BOOL	   alarm_fault_hw_enabled;
    BOOL           disable_fvi_mi_rng_reg;

    WORD           pmpc_rail_config[PPS_MAX_CHAN/PPS_CHANS_PER_MODULE];

    WORD           active_site_list[MAX_SITES+2];

    WORD           resource_flags[PPS_MAX_CHAN+1];
    LWORD          chan_site_mask[PPS_MAX_CHAN+1];

    PINMAP_STRUCT  pin_to_chan_map;
    } PPS_PER_HD;

/* PPS_HDR */
typedef struct
    {
    /* 32 bit fpga hw control registers (base addr 0x400000) */
    PPS_WR_FPGA_REGS *wr_fpga_hw;
    PPS_RD_FPGA_REGS *rd_fpga_hw;

    /* 32 Bit sequencer local write registers (bas addr 0x440000) */
    PPS_SEQ_LCL_REGS *wr_seq_lcl_hw;
    PPS_SEQ_LCL_REGS *rd_seq_lcl_hw;

    /* head data */
    PPS_PER_HD   *hd_data;      /* current head data ptr */
    PPS_PER_HD   *hd_a_data;    /* head a data ptr */
    PPS_PER_HD   *hd_b_data;    /* head b data ptr */

    PPS_STATE    *cur_state;    /* current state ptr */
    PPS_STATE    *cur_a_state;  /* head a state ptr */
    PPS_STATE    *cur_b_state;  /* head b state ptr */

    PPS_LVAR_DATA *lvar_data;

    BYTE         *huge_fifo_ptr; /* pointer to answer packet buffer for large answers */

    FLOAT        global_vmax;   /* max rail voltage, based on config */
    FLOAT        global_vmin;   /* max rail current, based on config */

    LWORD        half_fifo_size;/* the measure fifo */
    LWORD        seq_mem_size;  /* sequencer memory size in bytes */

    VOLATILE LWORD drvr_context;  /* state of the driver */

    LWORD        head_select;   /* 1 bit per channel, lsb == chan 1 ... */

    /* 32 bit fpga control shadow registers */
    PPS_WR_FPGA_REGS   fpga_shadow;

    /* 32 Bit sequencer local write registers (base addr 0x440000) */
    PPS_SEQ_LCL_REGS   seq_lcl_shadow;

    LWORD              head_2_config;

    BOOL               type_pps_control;
    BOOL               first_stmt;
    BOOL	       interrupts_initialized; 
    } PPS_HDR;

/* RANGE SUPPORT STRUCTURES */
typedef struct
    {
    FLOAT   rng_min;
    FLOAT   rng_max;
    LWORD   rng_steps;
    LWORD   rng_bits;     /* stores reg bits which set the range */
    LCOUNT  rng_num;
    } PPS_LOOP_RANGE;

/* RANGE SUPPORT STRUCTURES */
typedef struct
    {
    union { FLOAT  f;
            LCOUNT i;
            BYTE   b[sizeof(FLOAT)];
          } abs_max_rng;  /* the highest range */
    LCOUNT  rng_steps;    /* number of ranges */
    BOOL    binary_steps; /* as opposed to x4 */
    LWORD   rng_bits[19]; /* stores reg bits which set the range */
    } PPS_BINARY_RANGE;

typedef struct
    {
    union { FLOAT  f;
            LCOUNT i;
          } rng_max;      /* the range */
    LCOUNT  rng_num;      /* the range number, 0(lowest)..(rng_steps-1) */
    LCOUNT  rng_steps;    /* number of ranges */
    LWORD   rng_bits;     /* stores reg bits which set the range */
    } PPS_RANGE_DATA;

typedef struct
    {
    LWORD  v_rng[PPS_MAX_CHAN+1];
    LWORD  i_rng[PPS_MAX_CHAN+1];
    } PPS_MEAS_RANGE;


/*
*  Structures for supporting software power sequence operation.
*/
typedef struct {
        PPS_CHAN_DATA   chan;      /* the channel expressed in chan_set format */
        LWORD   valid;         /* valid flags for current_v, step_size, and step_delay */
        BOOL    power_up;      /* TRUE if voltage is increasing from current_v to target_v */
        FLOAT   target_v;      /* the target voltage we are stepping to */
        FLOAT   current_v;     /* the current voltage level output */
        FLOAT   step_size;     /* step size (positive number) for each step */
        FLOAT   step_delay;    /* delay in seconds to be applied after every step */
} PPS_SW_SEQ_SET;

typedef struct {
        int     num_sets;    /* number of entries added to the group array */
        int     valid;       /* mask of physical channels which are valid */
        PPS_SW_SEQ_SET  setup[PPS_MAX_CHAN];   /* ordered list of channels to power sequence */
} PPS_SW_SEQ_HDR;

#define SEQ_TARGET_V_VALID      1
#define SEQ_STEP_SIZE_VALID     2
#define SEQ_STEP_DELAY_VALID    4
#define SEQ_SETUP_VALID         3

typedef struct {
  LWORD    temp_status;
  LWORD    temp_faults;
} ECPS_TEMP_STATUS;

#define  SAFE_TEMP              55.0    // < 55c
#define  BURST_READY_TEMP       57.0    // 55c to 57c
#define  PATTERN_XEQ_OK_TEMP    60.0    // 57c to 60c
#define  PAUSE_PATTERN_TEMP     63.0    // 60c to 63c
#define  ABORT_PATTERN_TEMP     65.0    // 63c to 65c
#define  FATAL_TEMP             65.0    // >65c

#define  STATUS_SAFE_TEMP       0
#define  STATUS_BURST_READY     1
#define  STATUS_PATTERN_XEQ_OK  2
#define  STATUS_PAUSE_PATTERN   3
#define  STATUS_ABORT_PATTERN   4
#define  STATUS_FATAL_TEMP      5
#define  STATUS_BUSY	        6

#define  STATUS_TEMP_SIZE       3


/**************************************************************/
/*******************   PPS ALARM DEFINES      *****************/
/**************************************************************/

/* read hw alarm status */
#define   ALARM_UPGRADED_TO_FAULT  -1
#define   NO_ALARMS                -2
#define   NO_NEW_ALARMS            -3
#define   NO_ALARM_ACCESS          -4

#define   READ_ALARMS_INIT          1
#define   READ_RESET_INIT           2
#define   READ_ALARMS_TASK          4
#define   CLEAR_ALARMS_FUNT         8

#ifdef SIM

#define PPS_CHECK_ON_P_ALARM( condition, status_code, channel_set ) ;

#else

#define PPS_CHECK_ON_P_ALARM( condition, status_code, channel_set ) \
    { \
    if ( condition == status_code ) \
        { \
        if ( set_alarm( status_code, channel_set ) ) \
            { \
            DEBUG_AL( pr( "Got an Upgraded Alarm #%+08hl\n", status_code ); ) \
            ret_val |= ABORT_AP; \
            } \
        } \
    else \
        reduce_p_alarm( status_code, channel_set ); \
    }

#endif

#ifdef VXWORKS
#define F_A_MAX_MSGS	(128)
#define F_A_MAX_MSG_LEN (4*sizeof(char))
#endif

/* mask these bits for hardware faults and alarms */
#define HW_FAULT_ALARM_MASK     (pps_hdr.hd_data->alarm_ready_module_set & pps_hdr.hd_data->alarm_ready_pmpc_module_set)

#ifdef VXWORKS
#define ALARM_INT_ON()  if( pps_hdr.hd_data->alarm_int_enabled ) \
			  { \
			      pps_hdr.wr_fpga_hw->alarm_reg = pps_hdr.hd_data->alarm_mask; \
			      DEBUG_INT_(logMsg("Alarm int mask = 0x%x\n", pps_hdr.hd_data->alarm_mask,0,0,0,0,0)); \
			  } \
		        else \
			  { \
			      pps_hdr.wr_fpga_hw->alarm_reg = 0; \
			      DEBUG_INT_(logMsg("Alarm int mask = 0\n", 0,0,0,0,0,0)); \
			  }
#else 
#define ALARM_INT_ON()   if( pps_hdr.hd_data->alarm_int_enabled ) \
			  { \
			      pps_hdr.wr_fpga_hw->alarm_reg = pps_hdr.hd_data->alarm_mask; \
			  } \
		       else \
			  { \
			      pps_hdr.wr_fpga_hw->alarm_reg = 0; \
			  }
#endif

#ifdef VXWORKS
#define ALARM_INT_OFF() pps_hdr.wr_fpga_hw->alarm_reg = 0 ;\
		        DEBUG_INT_(logMsg("Alarm int mask = 0\n", 0,0,0,0,0,0));
#else
#define ALARM_INT_OFF() pps_hdr.wr_fpga_hw->alarm_reg = 0
#endif

#ifdef VXWORKS
#define FAULT_INT_ON() if( pps_hdr.hd_data->fault_int_enabled ) \
		         { \
			     pps_hdr.wr_fpga_hw->fault_reg = HW_FAULT_ALARM_MASK; \
			     DEBUG_INT_(logMsg("Fault int mask = 0x%x\n", HW_FAULT_ALARM_MASK, 0,0,0,0,0) ); \
		         } \
		       else \
		         { \
			     pps_hdr.wr_fpga_hw->fault_reg = 0; \
			     DEBUG_INT_(logMsg("Fault int mask = 0\n", 0,0,0,0,0,0 ) ); \
		         }
#else
#define FAULT_INT_ON() if( pps_hdr.hd_data->fault_int_enabled ) \
		         { \
			     pps_hdr.wr_fpga_hw->fault_reg = HW_FAULT_ALARM_MASK; \
		         } \
		       else \
		         { \
			     pps_hdr.wr_fpga_hw->fault_reg = 0; \
		         }
#endif

#ifdef VXWORKS
#define FAULT_INT_OFF()	pps_hdr.wr_fpga_hw->fault_reg = 0; \
		        DEBUG_INT_(logMsg("Fault int mask = 0\n", 0,0,0,0,0,0) );
#else
#define FAULT_INT_OFF()	pps_hdr.wr_fpga_hw->fault_reg = 0;
#endif

#define ALARM_INT_MASK( MASK )	if( pps_hdr.hd_data->alarm_int_enabled ) \
			            pps_hdr.hd_data->alarm_mask = MASK; \
				else \
				    pps_hdr.hd_data->alarm_mask = 0; \
				ALARM_INT_ON();

#define CLEAR_ALARM_REG()      	pps_hdr.wr_fpga_hw->f_a_int_clr = 0x8f; \
				pps_hdr.wr_fpga_hw->f_a_int_clr = 0x9f; \
				pps_hdr.wr_fpga_hw->f_a_int_clr = 0x80; \
				pps_hdr.wr_fpga_hw->f_a_int_clr = 0x90;

#define CLEAR_FAULT_REG()      	pps_hdr.wr_fpga_hw->f_a_int_clr = 0xaf; \
				pps_hdr.wr_fpga_hw->f_a_int_clr = 0xbf; \
				pps_hdr.wr_fpga_hw->f_a_int_clr = 0xa0; \
				pps_hdr.wr_fpga_hw->f_a_int_clr = 0xb0;

#ifdef VXWORKS
#define UNMASK_HW_FAULTS()  if( pps_hdr.hd_data->alarm_fault_hw_enabled ) \
			        { \
				    PULSE_CHAN_SET(PMPC_HD2_CABLE_LOOP, \
						   pps_hdr.hd_data->alarm_ready_chan_set & \
						   pps_hdr.hd_data->alarm_ready_pmpc_chan_set & \
						   PPS_FIRST_CHAN_SET, PPS_ALL_FAULTS_UNMASK ); \
				    DEBUG_INT_(logMsg("Hardware faults enabled on chan set: 0x%x\n", \
						       pps_hdr.hd_data->alarm_ready_chan_set & pps_hdr.hd_data->alarm_ready_pmpc_chan_set, \
						       0,0,0,0,0)); \
			         } \
			    else   \
			         { \
				     PULSE_CHAN_SET(PMPC_HD2_CABLE_LOOP, PPS_FIRST_CHAN_SET, PPS_ALL_FAULTS_MASK ); \
				     DEBUG_INT_(logMsg("Hardware faults disabled on all channels\n", 0,0,0,0,0,0)); \
			         }
#else
#define UNMASK_HW_FAULTS()
#endif

#ifdef VXWORKS
#define MASK_HW_FAULTS()   PULSE_CHAN_SET(PMPC_HD2_CABLE_LOOP, PPS_FIRST_CHAN_SET, PPS_ALL_FAULTS_MASK ); \
			   DEBUG_INT_(logMsg("Hardware faults disabled on all channels\n", 0,0,0,0,0,0));
#else
#define MASK_HW_FAULTS()
#endif

#endif /* ifdef PPS_H */
