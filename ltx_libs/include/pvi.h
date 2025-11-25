#ifndef PVI_H
#define PVI_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 *  PVI.H -- header file for pvi
 *
 * Revision History:
 *
 *  97-05-16   mjb  Changed PVI_PROC_MEM_1.5MEG to PVI_PROC_MEM_1_5MEG
 *                  to fix sun compiler warning
 *  95-10-16   bnk  Added new field, num_return_amps, to PVI_HDR type.
 *  10/05/94   bkd  Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                      struct alignment on SUNs.
 *  08/23/94    pk  fix definitions in PVI_WR_MS_REGS struct in order to fix a
 *                      bug in which the PVI driver doesn't correctly initialize
 *                      the PVI MS dvm bus connections which are user for
 *                      calibration
 *  02/11/93    pk  add PVI_GAIN_OFF *rps_vref_cals to PVI_STATE
 *  01/07/93    pk  SPR #3683 - rename RD_VREF struct null1 field to latched_status
 *  11/04/92    pk  SPR #3448 - add BOOL rps_min_config and a PVI_GAIN_OFF pointer to PVI_HDR
 *                      to indicate the correct RPS I CLAMP cal factors based on RPS
 *                      configuration determined at boot time, move definition
 *                      of PVI_GAIN_OFF from pvi_cal.h to pvi.h
 *  10/02/92    pk  update PVI_CHAN_DATA struct to support new access routines, define
 *                      PVI_BAD_CHAN
 *  09/24/92    pk  SPR #3227 - add FLOAT last_loop_val[PVI_MAX_CHAN] to PVI_STATE
 *  07/20/92    pk  define PVI_MAX_RLOAD_VAL
 *  03/19/92    pk  simplify PVI_LCL_VAR struct
 *  03/18/92    pk  add WORD last_meas_mode[PVI_MAX_CHAN] to PVI_STATE
 *  03/16/92    pk  add TEXT *huge_ans_ptr, LWORD huge_answer_size, to PVI_HDR
 *  03/15/92    pk  add WORD rps_config, WORD rps_mode to PVI_HDR, WORD cap_comp_mode[PVI_MAX_CHAN] to
 *                      PVI_STATE
 *  03/02/92    pk  fix register order error in MS_REGS
 *  02/22/92    pk  RD_PSC_LTCHD(), _UNLTCHD() masked, move channel/return
 *                      amp macros to pvi_chan_hw.h; move PSC/MS macros
 *                      to pvi_psc_ms_hw.h
 *  02/18/92    pk  define APK_RET_TYPE as WORD until merge with 4.4
 *  02/14/92    pk  add LWORD channel_set to PVI_STATE
 *  02/10/92    pk  add PSC_RESET register, and macro; aLSO add devfault value definition for
 *                      RETURN_AMP gain bandwidth, cap compensation bits (PVI_VREF_DEFAULT_CNTRL_1_VAL)
 *  02/05/92    pk  add PVI_DBG_STATUS_BIT
 *  2/04/92    pk   add channel range cal factors to PVI_STATE,
 *                      redefine PVI_MS structs, and macros, add to PVI_STATE, PVI_HDR
 *  1/13/92   tga   Added PVI_MS_RIDER_REGS & macros.
 *  1/08/92   tga   Added constant IRAIL_MIN_HDROOM. Changed WR_CHAN_CNTRLX_REG
 *                      macros: deleted the change put in on 12/06/91 for debug.
 *  12/26/91   tga  Added constants for tmeperature DAC conversion (PVI_TMEAS_*).
 *  12/11/91   tga  Fixed PVI_CBIT_MODE_MASK = 0x6000 not 0x0600.
 *  12/06/91   tga  Changed WR_CHAN_CNTRLX_REG macros - added shadow = rd register
 *                      before setting the bits. Done because bit-pushing can cause the
 *                      real register to be different than the shadow register. Inverted 
 *                      state of cbit stored in read register - real hardware inverts it.
 *                      Added CLEAR_PSC_LATCHES() macro.
 *  12/04/91   tga  Changed address of PVI_SEQ_LCL_BASE. Changed PVI_SEQ_LCL_REGS struct.
 *                      Added STROBE_MEAS_CKT definition.
 *  12/02/91   tga  Deleted range bit write from WR_VREF_DAC_REG (0 = 100v range).
 *  11/22/91   tga  Changed addr of PVI_VREF_16BIT_BASE. Added VREF_HI/LO_RANGE.
 *  11/21/91   tga  Reversed polarity of PSC_PWR_ON/OFF.
 *  11/11/19    pk  move FLOAT vcomp to PVI_STATE, add FLOAT def_vcomp to PVI_HDR
 *  10/15/91   tga  Changed PVI_MAX_CHAN_TIMEOUT from 4.4 to 4.09.
 *  09/10/91    pk  add th_pwr_clr to PVI_*_CNTRL_REGS
 *  08/30/91    pk  typedef PVI_SEQ_OFFSET
 *  08/29/91    pk  reverse PVI_*_SEQ_REGS meas_fifo, data_fifo fields
 *  08/29/91   tga  Added meas_type field to PVI_LCL_VAR.
 *  08/29/91   tga  Added PVI_MEAS_RANGE struct. Changed PVI_CHAN_MV_RANGE_1 to 10.0V.
 *  08/27/91   tga  Added WR_PHIL_MASK_REG, RD_STATUS_REG macros. Added
 *                      a few #defines for register bits. Added 
 *                      STROBE_MEAS_CKT() stub.
 *  08/25/91   tga  Changed PVI_CHAN_MV_RANGE_1 from 10.0 to 5.0
 *  08/23/91    pk  add seq_clk, flag macros, SEQUENCER local REGS
 *  08/23/91   tga  Added reg_bits field to PVI_RANGE struct. Added macros
 *                      RD_CHAN_AD_I/V_REG. 
 *  08/21/91    pk  change PVI_CHAN_CBIT -> PVI_CHAN_CBIT_REG
 *  08/14/91    pk  define PVI_CHAN_DATA, put 1 in PVI_STATE, PVI_HDR
 *  08/12/91   tga  added Vref base addr #define and structure.
 *  08/01/91   tga  defined PVI range data struct. Added force/measure function
 *                      types.
 *  07/30/91   tga  defined PSC hardware/shadow register structures & macros.
 *  07/29/91   pk   define HW_REG. SHDW_REG structs, macros
 *  07/25/91   pk   combine pvi_sequence.h with pvi.h
 *  07/13/91   pk   rename PVI_CHAN_STATUS definition
 *  07/10/91   tga  Added PVI_MAX_STATES - used in pvi_tbox_init.
 *  05/30/91   pk   Add ifdef PVI_DRVR to simplify build of ltx2/globals.c
 *  05/16/91   tga  Created this file from 5/16/91 design spec.
 */  

/* PVI_MAX_CHAN required by ltx2/globals.c */
#define PVI_MAX_CHAN        8

#define PVI_MAX_RLOAD_VAL   3000.0000   /* ohms */

#define PVI_MEAS_RAW_MAX_FLOAT_VALUES     10000   /* max val for measure pvi raw samples | average */
#define PVI_MEAS_RAW_MAX_WORD_VALUES    (PVI_MEAS_RAW_MAX_FLOAT_VALUES * (sizeof(FLOAT) / sizeof(WORD)))

/* now, on to all the driver stuff */    
#ifdef PVI_DRVR
                                        
#define PVI_BAD_CHAN        0xff00  /* used to mark removed or invalid channels in PVI_CHAN_DATA */
#define PVI_CHAN_LIST_END   0x0000  /* end of channel list marker */

#define PVI_VALID_CHAN_MASK (PVI_MAX_CHAN - 1)  /* any valid channel (1 - PVI_MAX_CHAN) will have
                                                 * some or all of these bits set
                                                 */

/* temporarily define APK_RET_TYPE as WORD unbtil merge with ansified 4.4 */
#define APK_RET_TYPE        WORD

#define PVI_MAX_STATES      200 
#define PVI_MAX_LCL_VARS    255

/* PVI SPECIFIC DEBUG FLAGS */
#define PVI_DBG_CALS        RES_DBG_BIT1    /* 0x0080, from tm_macros.h */
#define PVI_DBG_SEQ         RES_DBG_BIT2    /* 0x0100, from tm_macros.h */
#define PVI_DBG_STATUS      RES_DBG_BIT3    /* 0x0200, from tm_macros.h */
#define PVI_DBG_SHDW_MACROS RES_DBG_BIT4    /* 0x0400, from tm_macros.h */
#define PVI_DBG_MALLOC      RES_DBG_BIT5    /* 0x0800, from tm_macros.h */

#ifdef DEBUG
#define DEBUG_CALS_(a)   if (debug_flag & PVI_DBG_CALS) \
                            a
#define DEBUG_SEQ_(a)   if (debug_flag & PVI_DBG_SEQ) \
                a
#define DEBUG_STATUS_(a)   if (debug_flag & PVI_DBG_STATUS) \
                a
#define DEBUG_SHDW_(a)      if (debug_flag & PVI_DBG_SHDW_MACROS) \
                a
#define DEBUG_MALLOC_(a)      if (debug_flag & PVI_DBG_MALLOC) \
                a
#else
#define DEBUG_CALS_(a)   /* a */
#define DEBUG_SEQ_(a)    /* a */
#define DEBUG_STATUS_(a)    /* a */
#define DEBUG_SHDW_(a)      /* a */
#define DEBUG_MALLOC_(a)    /* a */
#endif

/* PVI force/measure function types */
#define RPS_V      1
#define RPS_I      2
#define RPS_VREF   3
#define CHAN_FI    4
#define CHAN_MI    5
#define CHAN_FV    6
#define CHAN_MV    7
#define CHAN_CAPL  8

/* MAIN CPU MEMORY SIZE DEFINITIONS */
#define PVI_PROC_MEM_512K    0x00080000
#define PVI_PROC_MEM_1MEG    0x00100000
#define PVI_PROC_MEM_1_5MEG  0x00180000
#define PVI_PROC_MEM_2MEG    0x00200000
 
/* PVI SEQUENCER MEMORY SIZE DEFINITIONS */
#define PVI_SEQ_MEM_256K    0x00040000
#define PVI_SEQ_MEM_512K    PVI_PROC_MEM_512K
#define PVI_SEQ_MEM_1MEG    PVI_PROC_MEM_1MEG
#define PVI_SEQ_MEM_2MEG    PVI_PROC_MEM_2MEG
                                   
#define PVI_BYTES_PER_KBYTE     1024

/* Define a special data type called PVI_SEQ_OFFSET to handle access to
 *  locations in sequencer memory. In the SIMulator, we malloc() sequencer
 *  memory, so PVI_SEQ_OFFSET should be of type BYTE * (BYTE pointer); in the
 *  driver, sequencer memory is accessed through a DMA steering register, and
 *  all locations should be of type LWORD.
 */
#ifdef SIM
typedef BYTE *    PVI_SEQ_OFFSET;  
#else
typedef LWORD       PVI_SEQ_OFFSET;
#endif  

/* PVI DRIVER CONTEXT DEFINITIONS */
#define PVI_NOT_LOADED  0
#define PVI_LOADED      1
#define PVI_ACTIVE      2
#define PVI_CONNECTED   3
#define PVI_SEQ_DEF     4
#define PVI_SEQ_RUNNING 5

/* Command Line Args Interface Structure (used in SIMulator only) */


typedef struct
    {                      
    TEXT *program_name ALIGN_WORD;
    WORD dbg_flag ALIGN_WORD;
    LWORD code_size ALIGN_WORD;        /* &free_mem in pvi.blf, some day */
    LWORD cpu_mem_size ALIGN_WORD;
    LWORD seq_mem_size ALIGN_WORD;
    BOOL create_cadence_file ALIGN_WORD;
    TEXT *cadence_file_name ALIGN_WORD;
    }PVI_CMD_ARGS;



/* PVI CONTROLLER REGISTER BIT MASKS */
#define PS_NOTOK_MASK         0x0001

/* ----- Hardware Register Address Definitions ----- */                    
#define PVI_CNTRL_32BIT_BASE	    0x400000
#define PVI_SEQ_LCL_BASE            0x440080  /* changed from 440000 */

/* define sequencer hardware r/w, shadow structures */


typedef struct
    {                 
    PVI_SEQ_OFFSET dma ALIGN_WORD;          /* write seq dma addr reg */
    LWORD meas_fifo ALIGN_WORD;             /* write seq meas_fifo data (for debugging) */
    LWORD data_rexmit ALIGN_WORD;           /* write seq data fifo retransmit bit (any data) */
    LWORD data_reset ALIGN_WORD;            /* write seq data fifo reset bit (any data) */
    LWORD pc_rexmit ALIGN_WORD;             /* write seq PC fifo retransmit bit (any data) */
    LWORD pc_reset ALIGN_WORD;              /* write seq PC fifo reset bit (any data) */
    LWORD null_1 ALIGN_WORD;                /* no write addr at this location */
    LWORD loop_cntr ALIGN_WORD;             /* write seq loop counter */
    LWORD start ALIGN_WORD;                 /* write start sequence bit (any data) */
    LWORD abort ALIGN_WORD;                 /* write abort sequence bit (any data) */
    LWORD data_fifo ALIGN_WORD;             /* write seq data fifo    */
    } PVI_WR_SEQ_REGS;





typedef struct
    {                 
    PVI_SEQ_OFFSET dma ALIGN_WORD;          /* write seq dma addr reg */
    LWORD meas_fifo ALIGN_WORD;             /* read seq meas_fifo data */
    LWORD null_1 ALIGN_WORD;                /* no read addr at this location */
    LWORD mem_config ALIGN_WORD;            /* read seq memory config (size) bits */
    LWORD wait_cntr ALIGN_WORD;             /* read seq wait counter */
    LWORD dly_cntr ALIGN_WORD;              /* read seq delay counter */
    LWORD meas_cntr ALIGN_WORD;             /* read seq measure counter */
    LWORD loop_cntr ALIGN_WORD;             /* read seq loop counter */
    LWORD null_2 ALIGN_WORD;                /* no read addr at this location */
    LWORD null_3 ALIGN_WORD;                /* no read addr at this location */
    LWORD data_fifo ALIGN_WORD;             /* write seq data fifo    */
    } PVI_RD_SEQ_REGS;


     
          


typedef struct
    {                               /* fields changed from WORD to LWORD ... */
    LWORD undef_error ALIGN_WORD;   /* added this field - 440080 */
    LWORD cell_wait ALIGN_WORD;                               
    LWORD eoc ALIGN_WORD;           
    LWORD meas_dly ALIGN_WORD;        
    LWORD meas_lcl_id_mode ALIGN_WORD; 
    LWORD meas_loop_count ALIGN_WORD; 
    LWORD  meas_loop ALIGN_WORD;        /* 440098 = measure strobe */
    LWORD eor ALIGN_WORD;
    LWORD seq_flag ALIGN_WORD;
    LWORD eos ALIGN_WORD;
    } PVI_SEQ_LCL_REGS;




 /* ---------------  PVI Head Amp Channel Control / Data Registers --------------- */
#define PVI_HDWRE_CHAN_BASE		0x800000
#define PVI_HDWRE_CHAN_OFFSET	0x20
#define PVI_CHAN_FV_DAC			(PVI_HDWRE_CHAN_BASE + 0x0)		/* read/write */
#define PVI_CHAN_CONTROL_1		(PVI_HDWRE_CHAN_BASE + 0x2)		/* read/write */
#define PVI_CHAN_CONTROL_2		(PVI_HDWRE_CHAN_BASE + 0x4)		/* read/write */
#define PVI_CHAN_CONTROL_3		(PVI_HDWRE_CHAN_BASE + 0x6)		/* read/write */
#define PVI_CHAN_ADC_I			(PVI_HDWRE_CHAN_BASE + 0x08)	/* read */
#define PVI_CHAN_ADC_V			(PVI_HDWRE_CHAN_BASE + 0x0A)	/* read */
#define PVI_CHAN_RD_STATUS		(PVI_HDWRE_CHAN_BASE + 0x0C)	/* read  */
#define PVI_CHAN_CBIT_REG       (PVI_DWRE_CHAN_BASE + 0x0C)	/* write */
#define PVI_CHAN_GATE_CNTR		(PVI_HDWRE_CHAN_BASE + 0x0E)	/* read/write */

/* define channel hardware r/w, shadow structures */


typedef struct
    {       
    WORD fv_dac ALIGN_WORD;               /* write channel force voltage dac */
    WORD cntrl_1 ALIGN_WORD;              /* write channel control_1 register */
    WORD cntrl_2 ALIGN_WORD;              /* write channel control_2 register */
    WORD cntrl_3 ALIGN_WORD;              /* write channel control_3 register */
    WORD null_1 ALIGN_WORD;               /* no write addr at this location */
    WORD null_2 ALIGN_WORD;               /* no write addr at this location */
    WORD cbits ALIGN_WORD;                /* write channel cbits reg */
    WORD gate_cntr ALIGN_WORD;            /* write channel gate register */
    } PVI_WR_CHAN_REGS;





typedef struct
    {                 
    WORD fv_dac ALIGN_WORD;               /* read channel force voltage dac */
    WORD cntrl_1 ALIGN_WORD;              /* read channel control_1 register */
    WORD cntrl_2 ALIGN_WORD;              /* read channel control_2 register */
    WORD cntrl_3 ALIGN_WORD;              /* read channel control_3 register */
    WORD adc_i ALIGN_WORD;                /* read channel current analog_to_digital converter */
    WORD adc_v ALIGN_WORD;                /* read channel voltage analog_to_digital converter */
    WORD status ALIGN_WORD;               /* read channel status reg */
    WORD gate_cntr ALIGN_WORD;            /* read channel gate register */
    } PVI_RD_CHAN_REGS;



 
 /* --------------- PVI Controller Control  / Data Registers --------------- */
#define PVI_CNTRL_16BIT_BASE	0x840000
#define PVI_READ_STATUS			(PVI_CNTRL_16BIT_BASE + 0x0)	/* read/write */
#define PVI_STATUS_MASK			(PVI_CNTRL_16BIT_BASE + 0x0)	/* write */
#define PVI_SET_HEAD			(PVI_CNTRL_16BIT_BASE + 0x2)	/* write */
#define PVI_TH_PWR				(PVI_CNTRL_16BIT_BASE + 0x4)	/* write */
#define PVI_TH_RESET			(PVI_CNTRL_16BIT_BASE + 0x6)	/* write */

/* define PVI Controller hardware r/w, shadow structures */


typedef struct
    {        
    WORD status_mask ALIGN_WORD;          /* write status mask register */  
    WORD set_head ALIGN_WORD;             /* write head mux register    */
    WORD th_pwr ALIGN_WORD;               /* write test head power register */
    WORD th_reset ALIGN_WORD;             /* write test head reset register */
    WORD th_pwr_clr ALIGN_WORD;           /* write test head clear power off reg */
    } PVI_WR_CNTRL_REGS;





typedef struct
    {
    WORD status ALIGN_WORD;               /* read status register */
    WORD null_1 ALIGN_WORD;               /* no read addr at this location */
    WORD null_2 ALIGN_WORD;               /* no read addr at this location */
    WORD null_3 ALIGN_WORD;               /* no read addr at this location */
    WORD null_4 ALIGN_WORD;               /* no read addr at this location */
    } PVI_RD_CNTRL_REGS;




 /* --------------- PVI Analog Board Control  / Data Registers --------------- */
#define PVI_ANALOG_16BIT_BASE	0x880000
#define PVI_ADC_RD				(PVI_ANALOG_16BIT_BASE + 0x0)  
#define PVI_ADC_CONTROL			(PVI_ANALOG_16BIT_BASE + 0x0)  
#define PVI_SET_ADC_PGA			(PVI_ANALOG_16BIT_BASE + 0x2)  
#define PVI_VERN_DAC			(PVI_ANALOG_16BIT_BASE + 0x4)  
#define PVI_DP_REF_DAC			(PVI_ANALOG_16BIT_BASE + 0x6)  
#define PVI_DP_OFFSET_DAC		(PVI_ANALOG_16BIT_BASE + 0x8)  
#define PVI_SET_DP_DAC			(PVI_ANALOG_16BIT_BASE + 0xA)  
#define PVI_W_CAL_DAC			(PVI_ANALOG_16BIT_BASE + 0xC)  
#define PVI_DIFF_INP_MUX		(PVI_ANALOG_16BIT_BASE + 0xE)  
#define PVI_MS_BUS_RLYS			(PVI_ANALOG_16BIT_BASE + 0x10) 
#define PVI_DVM_RLYS			(PVI_ANALOG_16BIT_BASE + 0x12) 
#define PVI_DIV_RLYS            (PVI_ANALOG_16BIT_BASE + 0x14) 
#define PVI_MS_RESET_REG		(PVI_ANALOG_16BIT_BASE + 0x16) 

/* define PVI MS Rider Board hardware r/w structures */



typedef struct
    {
    WORD adc_cntrl ALIGN_WORD;
    WORD adc_pga ALIGN_WORD;
    WORD vern_dac ALIGN_WORD;
    WORD dp_ref_dac ALIGN_WORD;
    WORD dp_off_dac ALIGN_WORD;
    WORD dp_dac ALIGN_WORD;
    WORD cal_dac ALIGN_WORD;
    WORD diff_in_mux ALIGN_WORD;
    WORD ms_bus_rlys ALIGN_WORD;
    WORD dvm_rlys ALIGN_WORD;
    WORD div_rlys ALIGN_WORD;
    WORD ms_reset ALIGN_WORD;
    } PVI_WR_MS_REGS;





typedef struct
    {
    WORD adc_val ALIGN_WORD;
    } PVI_RD_MS_REGS;



/* --------------- PVI PSC Control  / Data Registers --------------- */
#define PVI_PSC_PM_16BIT_BASE	0x900000
#define PVI_PSC_VDAC_WR			(PVI_PSC_PM_16BIT_BASE + 0x0)	/* write */
#define PVI_PSC_IDAC_WR			(PVI_PSC_PM_16BIT_BASE + 0x2)	/* write */
#define PVI_PSC_MODE_STATUS		(PVI_PSC_PM_16BIT_BASE + 0x4)   /* read/write */
#define PVI_PSC_DC_DISCONN		(PVI_PSC_PM_16BIT_BASE + 0x6)   /* read/write */
#define PVI_PSC_SEQ_CLK_CONN	(PVI_PSC_PM_16BIT_BASE + 0x8)   /* write */
#define PVI_PSC_SEQ_FLG_CONN	(PVI_PSC_PM_16BIT_BASE + 0xA)   /* write */
#define PVI_PSC_AUX_CLK_CONN	(PVI_PSC_PM_16BIT_BASE + 0xC)   /* write */
#define PVI_PSC_INTLK5_BYP		(PVI_PSC_PM_16BIT_BASE + 0xE)   /* write */
#define PVI_PSC_CLR_SR_STS		(PVI_PSC_PM_16BIT_BASE + 0x10)  /* write */
#define PVI_PSC_RD_STS_LATCHED	(PVI_PSC_PM_16BIT_BASE + 0x12)  /* read */
#define PVI_PSC_RD_STS_UNLTCHD	(PVI_PSC_PM_16BIT_BASE + 0x14)  /* read */
#define PVI_PSC_EN_SR_MASK		(PVI_PSC_PM_16BIT_BASE + 0x16)  /* write */
#define PVI_PSC_MEAS_MUX		(PVI_PSC_PM_16BIT_BASE + 0x18)  /* write */

/* define PSC hardware r/w, shadow structures */


typedef struct
    {        
    WORD vdac ALIGN_WORD;                  /* write force voltage dac data */  
    WORD idac ALIGN_WORD;                  /* write current clamp dac data */  
    WORD mode ALIGN_WORD;                  /* write power supply mode register */  
    WORD dc_disconn ALIGN_WORD;            /* write DC disconnect register */
    WORD seq_clk_conn ALIGN_WORD;          /* write seq clk  connect register */
    WORD seq_flg_conn ALIGN_WORD;          /* write seq flag connect register */
    WORD aux_clk_conn ALIGN_WORD;          /* write aux clk  connect register */
    WORD intlk5_byp ALIGN_WORD;            /* write interlock bypass register */
    WORD sr_status_reset ALIGN_WORD;       /* write SR status reset register */
    WORD null_1 ALIGN_WORD;                /* no write addr at this location */ 
    WORD null_2 ALIGN_WORD;                /* no write addr at this location */ 
    WORD status_mask_en ALIGN_WORD;        /* write status register mask enable */
    WORD meas_mux ALIGN_WORD;              /* write measure mux register */
    WORD psc_reset ALIGN_WORD;             /* write PSC reset register */
    } PVI_WR_PSC_REGS;





typedef struct
    {
    WORD null_1 ALIGN_WORD;                /* no read addr at this location */
    WORD null_2 ALIGN_WORD;                /* no read addr at this location */ 
    WORD status ALIGN_WORD;                /* read power supply status register */  
    WORD dc_disconn ALIGN_WORD;            /* read DC disconnect register */
    WORD null_3 ALIGN_WORD;                /* no read addr at this location */ 
    WORD null_4 ALIGN_WORD;                /* no read addr at this location */ 
    WORD null_5 ALIGN_WORD;                /* no read addr at this location */ 
    WORD null_6 ALIGN_WORD;                /* no read addr at this location */ 
    WORD null_7 ALIGN_WORD;                /* no read addr at this location */ 
    WORD ltchd_sts ALIGN_WORD;             /* read latched   hwr/interlock status */
    WORD unltchd_sts ALIGN_WORD;           /* read unlatched hwr/interlock status */
    WORD null_8 ALIGN_WORD;                /* no read addr at this location */ 
    WORD null_9 ALIGN_WORD;                /* no read addr at this location */ 
    WORD null_10 ALIGN_WORD;               /* no read addr at this location */ 
    } PVI_RD_PSC_REGS;



/* --------------- PVI Vref (return amp) Control / Data Registers --------------- */
#define PVI_VREF_16BIT_BASE		0x8001C0



typedef struct
    {       
    WORD fv_dac ALIGN_WORD;               /* write channel force voltage dac */
    WORD cntrl_1 ALIGN_WORD;              /* Vrange */
    WORD cntrl_2 ALIGN_WORD;              /* output conn control register */
    WORD cntrl_3 ALIGN_WORD;              /* not used */
    WORD null_1 ALIGN_WORD;               /* no write addr at this location */
    WORD null_2 ALIGN_WORD;               /* no write addr at this location */
    WORD cbit ALIGN_WORD;                 /* cbit */
    WORD alarm ALIGN_WORD;                /* alarm status latched */
    } PVI_WR_VREF_REGS;





typedef struct
    {       
    WORD fv_dac ALIGN_WORD;               /* read channel force voltage dac */
    WORD cntrl_1 ALIGN_WORD;              /* Vrange */
    WORD cntrl_2 ALIGN_WORD;              /* output conn control register */
    WORD cntrl_3 ALIGN_WORD;              /* read hi/lo connect relay */
    WORD adc_i ALIGN_WORD;                /* read channel current analog_to_digital converter */
    WORD adv_v ALIGN_WORD;                /* read channel voltage analog_to_digital converter */
    WORD status ALIGN_WORD;               /* read status */
    WORD latched_status ALIGN_WORD;        /* latched alarm status register */
    } PVI_RD_VREF_REGS;



 /*-----  STRUCTURES  -----*/

/* PVI_GAIN_OFF: */



typedef struct
    {
    DOUBLE gain ALIGN_WORD;
    DOUBLE offset ALIGN_WORD;
    } PVI_GAIN_OFF;



 
/* PVI_CHAN_DATA */
/* The PVI_CHAN_DATA structure is used to represent the channel data passed to the
 * driver from the test statement compiler syntax routines. THe user can specify
 * channel data as individual words (<wexpr>), or as a constant set (<set_expr>), or
 * as a constant or variable list <list_expr>). The driver will convert all these
 * formats to the PVI_CHAN_DATA format in the routine set_chan() in pvi_chan.c.
 * We chose the list format because Cadence list expressions imply an ordering of
 * the channels in the expression which can be important when reading data back
 * from the PVI hardware.
 * In addition, at boot time, the TM_CONFIG action packet sends, among other things,
 * a list of the channels that were found by hardware polling. This list is the master
 * list against which all test statement compiler channel data packets are tested
 * for validiity.
 */


typedef struct
    {
    LCOUNT length ALIGN_WORD;                /* number of valid channels in chan[] */
    LCOUNT index ALIGN_WORD;                /* offset in chan[] to current channel */
    WORD chan[PVI_MAX_CHAN] ALIGN_WORD;    /* you don't know ?? */
    LWORD chan_set ALIGN_WORD;             /* bit representation of channels in chan[] (alarm support) */
    BOOL adjust ALIGN_WORD;                /* used to tell init_chan_list() that the list needs adjusting */
    } PVI_CHAN_DATA;


       
/* define some macros for high speed access and manipulation of the PVI_CHAN_DATA
 * structure
 */
#define PVI_INIT_CHAN_LIST(_pp)      (_pp->adjust == 0 ? _pp->index = (-1) : pvi_init_chan_list(_pp))

#define PVI_NEXT_CHAN(_pp)           (_pp->index++, (_pp->chan[_pp->index] != PVI_BAD_CHAN) ? _pp->chan[_pp->index]  : \
                                        pvi_next_chan(_pp))

#define PVI_REMOVE_CHAN(_pp, _chan)  (_pp->chan[_pp->index] == _chan ? _pp->adjust = YES, _pp->chan[_pp->index] = PVI_BAD_CHAN : \
                                        pvi_remove_chan(_pp, _chan))
     
/* PVI_STATE : size = ?? bytes */
/*
The PVI_STATE structure will contain all the information necessary to save and re-
store a defined hardware setup. This includes shadow registers for the hardware regis-
ters, buffers used to drive the status page display, any test head context, range cal
factors used in measurements, and a boolean stating whether the state is valid.
This is the structure which is stored and loaded in store/load stored state <wexpr>.
*/


typedef struct
	{
	BOOL  valid ALIGN_WORD;    /* marks this PVI_STATE as having been initialized in a store state command */
	BOOL  left_head ALIGN_WORD;
                   
    PVI_CHAN_DATA actual_channels ALIGN_WORD;
    PVI_CHAN_DATA chan_data ALIGN_WORD;
    /* RPS settings */
    FLOAT vcomp ALIGN_WORD;                    /* compliance voltage value */
    PVI_GAIN_OFF *rps_vref_cals ALIGN_WORD;    /* track VREF cal factors */
    
    /* storage for quick access to cal factors during measurements */
    DOUBLE  vmeas_rng_gain[PVI_MAX_CHAN] ALIGN_WORD;  
    DOUBLE  imeas_rng_gain[PVI_MAX_CHAN] ALIGN_WORD;  
    DOUBLE  vmeas_rng_offset[PVI_MAX_CHAN] ALIGN_WORD;
    DOUBLE  imeas_rng_offset[PVI_MAX_CHAN] ALIGN_WORD;
    WORD    vmeas_rng_steps[PVI_MAX_CHAN] ALIGN_WORD; 
    WORD    imeas_rng_steps[PVI_MAX_CHAN] ALIGN_WORD; 

    WORD cap_comp_mode[PVI_MAX_CHAN] ALIGN_WORD;
    WORD last_meas_mode[PVI_MAX_CHAN] ALIGN_WORD;
    FLOAT last_loop_val[PVI_MAX_CHAN] ALIGN_WORD;

	/* 32 bit sequencer control shadow registers */
    PVI_WR_SEQ_REGS seq_shadow ALIGN_WORD;

    /* 16 Bit sequencer local write registers (base addr 0x440000) */
    PVI_SEQ_LCL_REGS seq_lcl_shadow ALIGN_WORD;

	/* 16 bit head amp control shadow registers */
	PVI_WR_CHAN_REGS chan_shadow[PVI_MAX_CHAN] ALIGN_WORD; /* 1 per channel */

	/* 16 bit VREF Registers (base addr 800100) */  
    PVI_WR_VREF_REGS vref_shadow ALIGN_WORD;

	/* 16 bit PVI controller registers (base addr 840000) */
    PVI_WR_CNTRL_REGS cntrl_shadow ALIGN_WORD;

/*  16 Bit PVI MS Rider Board registers*/
    PVI_WR_MS_REGS ms_shadow ALIGN_WORD;

	/* 16 bit PSC Registers (base addr 900000) */  
    PVI_WR_PSC_REGS psc_shadow ALIGN_WORD;

	} PVI_STATE;



/* PVI_MEAS : size = 8 bytes */
/*
The PVI_MEAS struct contains fields used to store the result of either a voltage, cur-
rent, or simultaneous voltage/current measurement. */



typedef struct
	{
	FLOAT v_meas ALIGN_WORD;
	FLOAT i_meas ALIGN_WORD;
	} PVI_MEAS;



/* PVI_LCL_VAR : size = 76 bytes (non-indexed) + (64 bytes per * index_depth) */
/*
This structure will support the storing of measurement results local to the driver. 
Since 1 local variable may be assigned a depth of up to 2K (for indexed measure-
ments), this structure contains control fields for handling a PVI_MEAS array that 
deep. */



typedef struct
	{
	WORD meas_depth ALIGN_WORD;
	WORD cur_depth ALIGN_WORD;
    WORD meas_mode ALIGN_WORD;
	WORD	 cbits ALIGN_WORD;
	PVI_MEAS *meas_buffer ALIGN_WORD;  /* points to buffer at least (sizeof(PVI_MEAS) * PVI_MAX_CHAN) bytes long */
	} PVI_LCL_VAR;






typedef struct
    {
    WORD num_lvars ALIGN_WORD;             /* current maximum lvar allocated */
    WORD cur_lvars ALIGN_WORD;             /* tracks last lvar max requested */
    WORD indexed_lvar ALIGN_WORD;          /* lvar # that supports indexed measurements */
    PVI_LCL_VAR *lvar_base ALIGN_WORD;     /* pointer to local variable storage */
    } PVI_LVAR_HDR;




/* PVI_HDR : size = 162 bytes */


typedef struct
	{
    WORD  drvr_context ALIGN_WORD;             /* state of the driver */

    TEXT *huge_ans_ptr ALIGN_WORD;             /* pointer to answer packet buffer for large answers */
    LWORD huge_ans_size ALIGN_WORD;            /* size in bytes of buffer pointed to by puge_ans_ptr */

    FLOAT max_vrail ALIGN_WORD;                /* max rail voltage, based on config */
    FLOAT max_irail ALIGN_WORD;                /* max rail current, based on config */
    FLOAT def_vcomp ALIGN_WORD;                /* default compliance voltage value  */

    WORD rps_config ALIGN_WORD;                /* number of Altor's found by tcif at power_up */
    WORD rps_mode ALIGN_WORD;                  /* PVI_UNIPOLAR, pr PVI_BIPOLAR */
    BOOL rps_min_config ALIGN_WORD;            /* TRUE, if configured for 1 PSU (110V, 25A) */
    PVI_GAIN_OFF *rps_iclamp_cals ALIGN_WORD;  /* handles MIN/MAX RPS CONFIG automagically */

	/* 32 bit sequencer hw control registers (base addr 0x400000) */
    PVI_WR_SEQ_REGS *wr_seq_hw ALIGN_WORD;
    PVI_RD_SEQ_REGS *rd_seq_hw ALIGN_WORD;    

    /* 16 Bit sequencer local write registers (bas addr 0x440000) */
    PVI_SEQ_LCL_REGS *wr_seq_lcl_hw ALIGN_WORD;
    PVI_SEQ_LCL_REGS *rd_seq_lcl_hw ALIGN_WORD;

	/* 16 bit head amp hw control registers (base addr 0x800000, offset = 0x20 */
	PVI_WR_CHAN_REGS *wr_chan_hw[PVI_MAX_CHAN] ALIGN_WORD; /* 1 per channel */
	PVI_RD_CHAN_REGS *rd_chan_hw[PVI_MAX_CHAN] ALIGN_WORD; /* 1 per channel */

	/* 16 bit vref hw control registers (base addr 0x800100 */
	PVI_WR_VREF_REGS *wr_vref_hw ALIGN_WORD;
	PVI_RD_VREF_REGS *rd_vref_hw ALIGN_WORD;

    /* 16 bit controller registers */
    PVI_WR_CNTRL_REGS *wr_cntrl_hw ALIGN_WORD;
    PVI_RD_CNTRL_REGS *rd_cntrl_hw ALIGN_WORD;

/*  16 Bit PVI MS Rider Board registers (base addr : 0x880000) */
    PVI_WR_MS_REGS *wr_ms_hw ALIGN_WORD;
    PVI_RD_MS_REGS *rd_ms_hw ALIGN_WORD;

    /* 16 bit psc hw control registers  (base addr 0x900000) */
    PVI_WR_PSC_REGS *wr_psc_hw ALIGN_WORD;
    PVI_RD_PSC_REGS *rd_psc_hw ALIGN_WORD;

    LWORD seq_mem_size;     /* sequencer memory size in bytes */
    PVI_LVAR_HDR *cur_lvar ALIGN_WORD;
	PVI_STATE *cur_state ALIGN_WORD;
	PVI_STATE *cur_a_state ALIGN_WORD;
	PVI_STATE *cur_b_state ALIGN_WORD;
    TEXT *cur_seq_hdr ALIGN_WORD;      /* actually a PVI_SEQ_HDR ptr */
    WORD num_return_amps ALIGN_WORD;   /* number of return amplifiers */
                                       /* found at power up           */

	} PVI_HDR;


                           
/* RANGE SUPPORT STRUCTURES */


typedef struct
    {
    COUNT  rng_num ALIGN_WORD;
    FLOAT  rng_min ALIGN_WORD;
    FLOAT  rng_max ALIGN_WORD;
    WORD   rng_steps ALIGN_WORD;
    WORD   rng_bits ALIGN_WORD;  /* stores reg bits which set the range */
    } PVI_RANGE;





typedef struct
    {
    WORD  v_rng[PVI_MAX_CHAN] ALIGN_WORD;
    WORD  i_rng[PVI_MAX_CHAN] ALIGN_WORD;
    } PVI_MEAS_RANGE;




#endif /* ifdef PVI_DRVR */

#endif /* ifdef PVI_H */
