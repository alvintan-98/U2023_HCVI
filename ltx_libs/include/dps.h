/*
**                 dps.h
**
**  This header file is the property of LTX Corporation.
**
**          Copyright 1990-1995, LTX Corporation
**
**
** dps_.h -- Header file for device power supply driver.
**
** Revision History:
**
**  98-10-28  cheil     Added changes to allow dps100 to go over the
**                      100V limit. Used "#ifdef DPS_128V"   to create to versions
**                      one for the standard dps100 and another for the
**                      "non-standard" that allows forcing voltage up to 128V.
**                      See SPR11797 for details on why this was requested.
**  98-03-24  fye       SPR #08970. Modified struct DPS_LOCAL_STATE, 
**                      struct DPS_LOCAL_CHAN_STATE and struct HDWR_STATE
**                      for displaying the status of multiple channels of 
**                      ripple gain and ripple mux.
**  96-07-31  bkhung    (izzy)  Changes to support dps100.
**  95-07-10  bkd       Changed ripple_gain and ripple_mux to ripple_gain_shadow and
**                           ripple_mux_shadow, because the hardware already stores thoses
**                           states; we just need to shadow them for the status page
**  95-03-11   pk       SPR #6152 - move DPS_STATE struct to dps_status.h
**  95-04-02  tga       Changed dimension of dpss_arr in DPS_SRC_UN struct to 8K
**                          in order to simulate all DPS source memory (previously it
**                          it only simulated the upper 32 bytes -> sizeof(DPS_SRC_STRUCT).
**  95-03-12  tga       Added "active" field to DPS_LOCAL_STATE.
**  95-03-02  bet       Added hi, lo, sense, and st_m_h_c to HDWR_STATE to store
**                          connect/disconnect_dps stmts for muxed heads.
**  95-11-18  tga       Deleted EVENT_?* definitions - they are in tm_events.h.
**  91-09-25  yur       Added SIM definitions for WRITE_SEQ_CNTR, SET_SEQ_GOTO and
**                          WAIT_FOR_SEQ macros. 
**  91-09-25  yur       Added structs DPS_CTRL_REGS,DPS_SRC_REGS,DPS_SRC_UN for SIM to use
**                          in place of hardware registers. 
**  90-04-25  dre       Added alot of the Hardware State global variables
**                          previously declared in 'dps_main.c' to the
**                          structure HDWR_STATE so each head can have its
**                          own copy of these variables.
**  90-04-17  dre       Added definitions for Muxed Heads on the DPS.
**  90-03-14  dre       Added macros DPS_CHECK_ON_P_ALARM, TM_CHECK_ON_P_ALARM,
**                          DPS_CHECK_ON_T_ALARM
**                          These were copied from 'ap.h' to allow the use
**                          of 'set_alarm' and 'reduce_p_alarm' versus the
**                          use of 'set_perm_alarm', 'clr_perm_alarm', and 
**  90-03-12  dre       Commented out structures MEAS_REC and EVENT_REC
**                          here because they are defined in 'tm_events.h'
**                          which was included into files that needed it.
**                          'set_temp_alarm' which were deleted from DPS.
*/ 


#include <util/ltx_trans_path.h>
#include "include/tm_util.h"

/* hw license */
#define DPS64     0
#define DPS100    1
#define DPS101    2


#define DPS_MAX_LCL_LST  16

/*    STRUCTURES    */

typedef struct
{

    LWORD   set;                /* Set representation of list     */
    WORD    size;               /* # of elements in list          */
    WORD    c_num[8];           /* Reverse order list of chan's   */
    WORD    c_ord[8];           /* Chan's position in list        */

}LCL_LIST;

#ifdef DC100_DRVR
#define DPS_MAX_LCL_VAR  50
#else
#define DPS_MAX_LCL_VAR  100
#endif

#define DPS_RET_SET_DIM   1
typedef struct
    {
    LWORD   val_size;               /* Byte size of vals (for read)   */
    LWORD   vals[8];                /* Values of measurement          */
    LWORD   comp_size;              /* Byte size of comp (for read)   */
    LWORD   comp[DPS_RET_SET_DIM];  /* Results of compare to limits   */
    LWORD   f_size;                 /* Byte size of fail boolean      */
    WORD    f_bool;                 /* Fail boolean                   */
    WORD    size;                   /* # of elements used in list     */
    WORD    ans_no;                 /* Number & type of answers valid */
    WORD    conv;                   /* Values converted flag          */
    LWORD   alarms;                 /* Channels with alarm values     */

    }LCL_VAR;
    
    /*
     *  These hardware structures were added to hold the current state     
     *  condition of the connected relays for Stored States.
     */ 

typedef struct
    {
    WORD    h_m_c;                  /* 1 = HEAD, 2 = MATRIX, 3 = CAL    */
    WORD    lo_ctrl;                /* Low relay control                */
    WORD    hi_ctrl;                /* High relay control               */
    WORD    r_sense;                /* Sense relay control              */
    FLIEEE  ripple_gain_shadow;
    WORD    ripple_mux_shadow;
    FLIEEE  cap_load_shadow;        /* Capacitive load compensation     */
    WORD    loop_config_shadow;     /* Loop response configuration      */
    } DPS_LOCAL_CHAN_STATE;

typedef struct 
    {
    WORD                  active;
    DPS_LOCAL_CHAN_STATE  chan[8];
    LWORD                  l_gate_st; /* Gated on = 0, off = 1(neg logic) */
    } DPS_LOCAL_STATE;

#define MAX_8_CHAN  8
#define DPS_NO_ACTIVE_EVENTS     128

    /*
     *  This hardware structure was added when the DPS was muxed.
     *  Its purpose is to hold the current state of the relays for
     *  each head. Essentially, these are the shadow registers for
     *  for each head's relays. This allows us to restore the relays
     *  to the previously programmed settings when switching back to
     *  this head. Also present are alot of the local variables that
     *  were declared in 'dps_main.c'. They have been moved here so
     *  each head can have its own copy of those variables.
     */ 


typedef struct
    {

     /*------  Hardware State  -----------------------------------*/
    WORD    r_sense;            /* Remote sense relay             */
    WORD    hi_ctrl;            /* High Force relay               */
    WORD    lo_ctrl;            /* Low Force relay                */
    WORD    frc_rng;            /* force range                    */
    WORD    m_rng_ptr;          /* maximum range value            */
    WORD    single;             /* single, multiple channel flag  */
    LWORD   chset;              /* active channel set             */
    WORD    set_iclmps;         /* flag to set current clamps     */
    WORD    meas_on;            /* type of meas (diff, avg, etc.) */
    LWORD   gate_st;            /* Set of channels gated on       */
    LWORD   ill_rng_set;        /* illegal range set              */

     /*-----  Event Info  ----------------------------------------*/
    BYTE    event_data;         /* event info read from sequencer */

     /*-----  Local Lists  ---------------------------------------*/
    LCL_LIST  *lists[DPS_MAX_LCL_LST+1]; /* array of list ptrs    */
    LCL_LIST  *list_ptr;                 /* point to current list */
    WORD       lst_sort;                 /* index to current list */
                                                                    
     /*-----  Local stored data for connect/disconnect stmts -----*/
    DPS_LOCAL_STATE local_state;

                             
    WORD    hd_mat_cal[MAX_8_CHAN];   /* HEAD =1, MATRIX = 2, CAL = 4   */
    WORD    st_lo     [MAX_8_CHAN];   /* lo_ctrl                        */
    WORD    st_hi     [MAX_8_CHAN];   /* hi_ctrl                        */
    WORD    st_sense  [MAX_8_CHAN];   /* r_sense                        */

     /*-----  Local Variables  -----------------------------------*/
    LCL_VAR   *lvars[DPS_MAX_LCL_VAR];   /* local variable area   */
    WORD       lvar_size;                /* size of local vars    */
    WORD    ripple_mux_shadow[MAX_8_CHAN];
    FLIEEE  ripple_gain_shadow[MAX_8_CHAN];

     /*-----  Loop response configuration information  ---------- */
    FLIEEE  cap_load_shadow[MAX_8_CHAN];
    WORD    loop_config_shadow[MAX_8_CHAN];        
    } HDWR_STATE;


/*----- Structures used by SIM in place of hardware registers ----*/
typedef struct
    {
    WORD  hdw_clr;
    WORD  chan_ctr;
    LWORD chan_sel;
    WORD  addr_ctr;
    WORD  eerom_ctrl;
    WORD  rank2_setup;
    WORD  dp_dac;
    WORD  off_dac;
    WORD  dp_ref_dac;
    WORD  dp_off_dac;
    WORD  vern_dac;
    WORD  mux_ctrl;
    WORD  w_sw_ctrl;
    WORD  rly_ctrl;
    WORD  p_rank2_wh;
    WORD  p_rank2_woh;

    WORD  ans_fifo;
    WORD  time_addr;

    WORD  seq_status;
    WORD  seq_data;
    LWORD spd_reg;
    LWORD hi_fails;
    LWORD lo_fails;
    } DPS_CTRL_REGS;

typedef struct
    {
    BYTE  ss_array[8192-32]; /* stored state data stored in loc 0 to 1fdf */
    BYTE  val_dac_hi;
    BYTE  val_dac_lo;
    BYTE  gain_dac;
    BYTE  off_dac;
    BYTE  pos_vclamp_hi;
    BYTE  pos_vclamp_lo;
    BYTE  neg_vclamp_hi;
    BYTE  neg_vclamp_lo;
    BYTE  pos_iclamp;
    BYTE  neg_iclamp;
    BYTE  ripple_ctrl_hi;
    BYTE  ripple_ctrl_lo;
    BYTE  volt_sel;
    BYTE  comp_ctrl;
    BYTE  load_cap_val;
    BYTE  sense_ctrl;
    BYTE  mi_bit;
    BYTE  fi_bit;
    BYTE  last_meas_range;
    BYTE  limit_range;
    BYTE  v_range;
    BYTE  i_range; 
    BYTE  alarm_mask; 
    BYTE  iclamp_hi;
    BYTE  iclamp_mid;
    BYTE  iclamp_lo;
    BYTE  h_limit2;
    BYTE  h_limit1;
    BYTE  h_limit0;
    BYTE  l_limit2;
    BYTE  l_limit1;
    BYTE  l_limit0;
    } DPS_SRC_STRUCT;

typedef union
    {
    BYTE  dpss_arr[8192];
    DPS_SRC_STRUCT dps_src_struct;
    } DPS_SRC_UN;  


/****  Hardware reference defines *****/

#define  EXCEPT

/*
#define  MUX_CTRL           *(WORD *)MUX_CTRL_ADR
#define  DP_DAC             *(WORD *)DP_DAC_ADR
#define  OFF_DAC            *(WORD *)OFF_DAC_ADR
#define  DP_REF_DAC         *(WORD *)DP_REF_DAC_ADR
#define  DP_OFF_DAC         *(WORD *)DP_OFF_DAC_ADR
#define  EEROM_CTRL         *(WORD *)EEROM_CTRL_ADR
#define  W_SW_CTRL          *(WORD *)W_SW_CTRL_ADR
#define  RLY_CTRL           *(WORD *)RLY_CTRL_ADR
#define  RANK2_SETUP        *(WORD *)RANK2_SETUP_ADR
#define  ADDR_CTR           *(WORD *)ADDR_CTR_ADR
*/

/*  WRITE HARDWARE ADDRESSES    */

#ifdef SIM
#define  HDW_CLR        &pdps_ctrl_regs->hdw_clr
#define  CHAN_CTR       &pdps_ctrl_regs->chan_ctr
#define  CHAN_SEL       &pdps_ctrl_regs->chan_sel
#define  ADDR_CTR       &pdps_ctrl_regs->addr_ctr
#define  EEROM_CTRL     &pdps_ctrl_regs->eerom_ctrl
#define  RANK2_SETUP    &pdps_ctrl_regs->rank2_setup
#define  DP_DAC         &pdps_ctrl_regs->dp_dac
#define  OFF_DAC        &pdps_ctrl_regs->off_dac
#define  DP_REF_DAC     &pdps_ctrl_regs->dp_ref_dac
#define  DP_OFF_DAC     &pdps_ctrl_regs->dp_off_dac
#define  VERN_DAC       &pdps_ctrl_regs->vern_dac
#define  MUX_CTRL       &pdps_ctrl_regs->mux_ctrl
#define  W_SW_CTRL      &pdps_ctrl_regs->w_sw_ctrl
#define  RLY_CTRL       &pdps_ctrl_regs->rly_ctrl
#define  P_RANK2_WH     &pdps_ctrl_regs->p_rank2_wh
#define  P_RANK2_WOH    &pdps_ctrl_regs->p_rank2_woh 

#else

#define  HDW_CLR        0x80C000
#define  CHAN_CTR       0x80C002
#define  CHAN_SEL       0x80C004
#define  ADDR_CTR       0x80C008
#define  EEROM_CTRL     0x80C00A
#define  RANK2_SETUP    0x80C00E
#define  DP_DAC         0x80C010
#define  OFF_DAC        0x80C012
#define  DP_REF_DAC     0x88C014                                     
#define  DP_OFF_DAC     0x88C016                                     
#define  VERN_DAC       0x88C018                                     
#define  MUX_CTRL       0x80C01A
#define  W_SW_CTRL      0x80C01C
#define  RLY_CTRL       0x80C01E
#define  P_RANK2_WH     0x80c004
#define  P_RANK2_WOH    0x80c006 

#endif

#define CLAMP_ADR       0xfff7

#define FILTER_OFF          0x08        
#define FILTER_ON           0x0        

/* EEROM - CAL FACTOR CONSTANTS  */

#define  APC_EEBASE         0xAC0000 
#define  EDATA              0x40
#define  ECLK               0x80

#define  FV_EEROM_OFF       0x06
#define  FV_128V_EEROM_OFF  0x84
#define  FV_RAM_OFF         0x00

#define  FI_EEROM_OFF       0x12
#define  FI_RAM_OFF         0x0C

#define  APC_EEROM_M_OFF    0x50

#define  MV_EEROM_OFF       0x30
#define  MV_128V_EEROM_OFF  0x86
#define  MI_EEROM_OFF       0x48

#define  REF_DAC_OFF        0x4C /* 2nd pass dp_dac */
#define  OFF_DAC_OFF        0x4D /*   ref and off   */

#define  DP_DAC_BIT_CORR    0xA0

#define  G256_2P_GAIN_OFF   0x9C

/*  FREE CAL FACTOR RAM
 *
 *  | X X X X | X X X X | X X X X | X X X X | X X X X | X X X X |
 *
 *                           |  BLK  |   Range   |  Channel  |0 |
 
 *   To calculate the starting address of free calfactor ram,
 *
 *   DPS_CF_RAM_BASE  +  FREE_CF_RAM_BLK_#  +  (FREE_CF_RNG_# << DPS_CF_RNG_SHIFT)
 *
 *  ie {BLK 1, RNG 7}
 *
 *      DPS_CF_RAM_BASE + DPS_CF_RAM_BLK_1 + (FREE_CF_RNG_0 << DPS_CF_RNG_SHIFT)
 *        0x848000  +  (1 << 11) + (7 << 6) = 0x8489c0
 *
 *  NOTE: these memory blocks are contiguous.  There is, however, a ton of
 * non-contiguous free memory(in 32 and 16 byte blocks) due to the fact that an apc
 * controller will only control, at most, 8 dps channels.  This leaves the area
 * allocated for channels 9 to 24( ((24-chan)<<1) ), {and non-existent channels
 * 25 to 32( ((n_e_chan-1)<<1) )} available.
 */


#define DPS_CF_RAM_BASE     0x848000
#define DPS_CF_RNG_SHIFT    6
#define DPS_CF_BLK_SHIFT    11

#define DPS_CF_RAM_BLK_0    0                        /* dc100 rng g/o */
#define DPS_CF_RAM_BLK_1   (1 << DPS_CF_BLK_SHIFT)   /* dc100 diff gain */
#define DPS_CF_RAM_BLK_2   (2 << DPS_CF_BLK_SHIFT)   /* dc100 diff offset */
/*#define DPS_CF_RAM_BLK_3   (3 << DPS_CF_BLK_SHIFT)
 *#define DPS_CF_RAM_BLK_4   (4 << DPS_CF_BLK_SHIFT)
 *#define DPS_CF_RAM_BLK_5   (5 << DPS_CF_BLK_SHIFT)
 *#define DPS_CF_RAM_BLK_6   (6 << DPS_CF_BLK_SHIFT)
 *#define DPS_CF_RAM_BLK_7   (7 << DPS_CF_BLK_SHIFT)
 */

#define FREE_CF_RNG_0   7
#define FREE_CF_RNG_1   8
#define FREE_CF_RNG_2   9
#define FREE_CF_RNG_3   10
#define FREE_CF_RNG_4   11
#define FREE_CF_RNG_5   12
#define FREE_CF_RNG_6   13
#define FREE_CF_RNG_7   14
#define FREE_CF_RNG_8   15

/*  NOMINAL HI PREC CAL VALUES  */

#define  NOMINAL_G256        0x800000
#define  NOMINAL_DP_DAC      0x8000

#define  BIT_ERR_ARRAY_DIM   16

/*   DEBUG FLAG VALUES          */

#define  DPS_DBG_MSG_ENG     0x01
#define  DPS_DBG_CAL_LIST    0x02


/*   READ HARDWARE ADDRESSES    */
 
#ifdef SIM
#define  ANS_FIFO    &pdps_ctrl_regs->ans_fifo
#define  TIME_ADDR   &pdps_ctrl_regs->time_addr
#define  SEQ_STATUS  &pdps_ctrl_regs->seq_status
#define  SEQ_DATA    &pdps_ctrl_regs->seq_data
#define  SPD_REG     &pdps_ctrl_regs->spd_reg
#define  HI_FAILS    &pdps_ctrl_regs->hi_fails
#define  LO_FAILS    &pdps_ctrl_regs->lo_fails  

#else

#define  ANS_FIFO    0x80c000
#define  TIME_ADDR   0x80C004    /* used for timing instructions */
                                 /* Probe U204 pin 13 for signal */
#define  SEQ_STATUS  0x80c010
#define  SEQ_DATA    0x80c012
#define  SPD_REG     0x80C014
#define  HI_FAILS    0x80c018
#define  LO_FAILS    0x80c01c

#endif

/* Measure Current Flags */

#define DPS_MEAS_I       0x10

#define TMP_ALARM_MASK       0x380

/*    MASKS         */

#define ALL_CHAN_SET     0x00FFFFFF
#define CROWBAR_MASK     0X8 
#define CBIT_FAULT_MASK  0X4 
#define DPS_BNK0_MASK    0x0000000F       /* 4 channels */
#define DPS_BNK1_MASK    0x000000FF       /* 8 channels */
#define DPS_DC100_MASK   0x00F00000       /* 21-24 */
#define FIFO_READY_MASK  0X40 
/* #define FP_EXP_MASK      0x7F800000   also found in tm_util.h */
/* #define FP_SIGN_BIT      0x80000000   also found in tm_util.h */
#define LOWER_BYTE       0X00FF
#define LOWER_WORD       0XFFFF
#define NULL_DIFF_MASK   0x03
#define OVERFLOW_MASK    0X20 
#define SEQ_BUSY_MASK    0X10 
#define TH_EEP_D_MASK    0X80 
#define WORD_SIGN_BIT    0x8000

/* Voltage Selection Constants and masks
 *
 *   PVS  - Positive Voltage Supply
 *      L - Low
 *      M - Medium
 *      H - High
 *      X - Xtra-High
 *
 *   NVS  - Negetive Voltage Supply
 *      L - Low
 *      M - Medium
 *      H - High
 *      X - Xtra-High
 *
 *   LL   - Low  Limit
 *   HL   - High Limit
 */
/*
#define  PVSL_NVSL_LL    0x0    / * 0000  Reset State          ==  (0100) * /
#define  PVSL_NVSL_LL    0x1    / * 0001  Not used by software ==  (0100) * /
*/
#define  PVSL_NVSM_LL    0x2    /* 0010  250mA, +16V, -32V    */
#define  PVSL_NVSX_LL    0x3    /* 0011  200mA, +16V, -100V   */
#define  PVSL_NVSL_LL    0x4    /* 0100  500mA, +16V, -16V    */
#define  PVSL_NVSL_HL    0x5    /* 0101     1A, +16V, -16V    */
#define  PVSL_NVSM_HL    0x6    /* 0110  500mA, +16V, -32V    */
#define  PVSL_NVSH_LL    0x7    /* 0111  250mA, +16V, +64V    */
#define  PVSM_NVSL_LL    0x8    /* 1000  250mA, +32V, +16V    */
#define  PVSM_NVSL_HL    0x9    /* 1001  500mA, +32V, -16V    */
#define  PVSM_NVSM_LL    0xa    /* 1010  250mA, +32V, +64V    */
#define  PVSM_NVSH_LL    0xb    /* 1011  250mA, +32V, +64V    */
#define  PVSX_NVSL_LL    0xc    /* 1100  200mA,+100V, -16V    */
#define  PVSH_NVSL_LL    0xd    /* 1101  250mA, +64V, -16V    */
#define  PVSH_NVSM_LL    0xe    /* 1110  250mA, +64V, -32V    */
#define  PVSH_NVSH_LL    0xf    /* 1111  100mA, +64V, -64V    */

/*
 *  Current Clamp Constants
 */
#define  ma100     0x1999
#define  ma125     0x1fff
#define  ma200     0x3333
#define  ma250     0x3fff
#define  ma500     0x7fff
#define ma1000     0xffff

/*
 *  Voltage Clamp Constants
 */
#define   v8       0x1000
#define  v16       0x2000
#define  v32       0x4000
#define  v64       0x8000
#define  v100      0xc800

#ifdef DPS_128V
#define  v128      0xffff
#endif

/*    CONSTANTS     */
#define DPS_MAX_CHAN_NO   12
#define DPS_MAX_BANK_NO   1     /* Maximum bank number 0-1 2 controllers */
#define DPS_BANK_WDS      1     /* Number of 16 bit words needed to hold 
                                   DPS_MAX_CHAN_NO bits                  */
#define DPS_DC100_WDS     2     /* Number of 16 bit words needed to hold 
                                   DC100_MAX_CHAN_NO bits                */
#define DC100_MAX_CHAN_NO 24
#define DC100_MIN_CHAN_NO 21

#define HEAD              1  /* These constants are used by DEBUG to indicate    */
#define MATRIX            2  /* which connect statements are being stored/loaded */
#define CAL               4  /* by stored states.                                */

#define DPS_MEM_SIZE     0X20000
#define DPS_CODE_SIZE    0X10000

/*
** The DPS stores state information in sequencer memory (not accessible by the
** MC68000). This means there is no need to keep an array in processor memory.
** The DPS either 'stores' or 'loads' state information by passing the index
** the state array (in sequencer memory) and kicking off a sequencer routine
** to 'store'/'load' the DPS state from/to the current DPS state. The only way
** to change a specific stored state is to change the current DPS state through
** normal DPS commands to force voltage, change a range, etc and then store the
** current state into the stored state. The definitions for DPS_STATE_HEAD_A
** and DPS_STATE_HEAD_B indicate offsets into the sequencer memory state array
** to find current state information when switching heads (The index has been
** adjusted by one because cal factor information is stored in the first array
** index).
*/

#define DPS_STATES_PER_HEAD  100           
#define DPS_MAX_STATES       DPS_STATES_PER_HEAD * 2 
#define DPS_STATE_HEAD_A     DPS_MAX_STATES + 2  /* Index into sequencer memory for */
#define DPS_STATE_HEAD_B     DPS_MAX_STATES + 3  /*  heads A & B current state info.*/
#define DPS_STATE_BYTE_SZ    2

#define DPS_MX_ANS_SZ    (sizeof(DPS_STATE) * 26) + 12  /* BYTES */

#define DPS_NEW_BOARD   0x00AA

#define DPS_NO_V_RNG     7
#define DPS_NO_I_RNG     15

#define V_LO_RNG     0x7F
#define V_NO_RNG     7

#define I_LO_RNG     0x70
#define I_NO_RNG     15

#define DPS_2V_RANGE     0X0000
#define DPS_4V_RANGE     0X0002
#define DPS_8V_RANGE     0X0004
#define DPS_16V_RANGE    0X0006
#define DPS_32V_RANGE    0X0008
#define DPS_64V_RANGE    0X000A

#define PHONEY_2V_CAL    0X8080

/*
** This next definition is the number of loops that must be executed in the
** routine 'wait()' in 'dps_util.c' to produce a 3 millisecond delay. This delay
** is necessary to allow the relays to settle before gating on power to the DPS.
** The actual delay needed by the 'wait' routine is 2.89ms since some of the time
** is taken up by the process of restoring the state of the head (110 microseconds).
** It is used in the routine 'activate_head()' in 'dps_head_mux.c'. This parameter
** was refined using the HP1630 Logic Analyzer around the 'wait' routine.
*/

#define WAIT_3MS        369  /* Delay parameter when compiling under Whitesmith */
#define MCC_WAIT_3MS    1161 /* Delay parameter when compiling under Microtec   */

/*    MODES         */

#define MI_MODE         1
#define MV_MODE         2
#define FI_MODE         1
#define FV_MODE         2
#define NO_MEASURE      0
#define MEAS_REG        1
#define MEAS_HP         2
#define MEAS_LO_I       3
#define RSLT_TC         1
#define RSLT_LCL        2
#define RSLT_LMTS       3

/* MEAS_HP types */
#define NULL_MS        0x1
#define HR_MS          0x2
#define DIFF_MS        0x4

/* RANGES  */

#define  VRNG_2V       0x0
#define  VRNG_4V       0x1
#define  VRNG_8V       0x2
#define  VRNG_16V      0x3
#define  VRNG_32V      0x4
#define  VRNG_64V      0x5
#define  VRNG_128V     0x6

#define  IRNG_64UA     0x0
#define  IRNG_128UA    0x1
#define  IRNG_256UA    0x2
#define  IRNG_512UA    0x3
#define  IRNG_1MA      0x4
#define  IRNG_2MA      0x5
#define  IRNG_4MA      0x6
#define  IRNG_8MA      0x7
#define  IRNG_16MA     0x8
#define  IRNG_32MA     0x9
#define  IRNG_64MA     0xa
#define  IRNG_128MA    0xb
#define  IRNG_256MA    0xc
#define  IRNG_512MA    0xd
#define  IRNG_1A       0xe


/*  measure gain stage settings */
#define       G_AUTO           0x0
#define       G_1              0x1
#define       G_2              0x2
#define       G_4              0x3
#define       G_8              0x4
#define       G_16             0x5
#define       G_32             0x6
#define       G_64             0x7
#define       G_128            0x8
#define       G_256            0x9
#define       G_MAX            G_256

#define       G_8_2            0xf

/*  ieee fp stuff    */
#define FP_BASE_EXP        0x7f


#ifdef DPS_128V

#define  FP_128V  0x42ffffff

#define FP_ABS_GT_128V( val ) ( (~FP_SIGN_BIT & (LWORD) val) > (LWORD) FP_128V )

#define FP_MINMAX_128V( val ) ( val = (FP_SIGN_BIT & val) | (LWORD) FP_128V )

#else

/* DPS100 special macros for quickly testing and clipping at 100V... */

#define  FP_100V  0x42c7ffff

#define FP_ABS_GT_100V( val ) ( (~FP_SIGN_BIT & (LWORD) val) > (LWORD) FP_100V )

#define FP_MINMAX_100V( val ) ( val = (FP_SIGN_BIT & val) | (LWORD) FP_100V )


#endif

/*-p-**********************************************************
 *********************  SEQUENCER MACROS  *********************
 **************************************************************/

#define SEQ_FORC_VOLT             0
#define SEQ_FORC_CURR             1

#define SEQ_MEAS_VOLT             0
#define SEQ_MEAS_CURR             1

#define SEQ_TOP_MEMORY            0x800000     /* Memory & switches */
#define SEQ_READ_MEMORY           0x000000
#define SEQ_WRITE_MEMORY          0x004000
#define SEQ_1_WAIT_STATE          0x040000
#define SEQ_2_WAIT_STATE          0x080000

#define SEQ_GOTO                  0x0000       /* Opcodes */
#define SEQ_LOAD_CTR_L            0x6000
#define SEQ_LOAD_CTR_H            0x7000

#define SEQ_WRITE_1               (SEQ_1_WAIT_STATE + SEQ_WRITE_MEMORY)
#define SEQ_WRITE_2               (SEQ_2_WAIT_STATE + SEQ_WRITE_MEMORY)

#define SEQ_LOAD_ADDRESS          (WORD *)(SEQ_TOP_MEMORY + SEQ_WRITE_2)

#define ADDRESS_OF_LABEL( label ) ((label - SEQ_TOP_MEMORY) >> 1)

#define WRITE_TO_SEQ_LABEL( label, value ) \
    *(WORD *)(label + SEQ_WRITE_1) = value

/*#define SET_SEQ_GOTO( seq_label, jump_to_label ) \
    WRITE_TO_SEQ_LABEL(seq_label, SEQ_GOTO + ADDRESS_OF_LABEL(jump_to_label))

#define WRITE_SEQ_CNTR( label, val ) \
    { \
    WRITE_TO_SEQ_LABEL(label,   SEQ_LOAD_CTR_L + (~(val) & 0xFF)); \
    WRITE_TO_SEQ_LABEL(label+2, SEQ_LOAD_CTR_H + ((~(val) & 0xFF00) >> 8)); \
    }

#define WAIT_FOR_SEQ() \
    while( *(WORD *)SEQ_STATUS & SEQ_BUSY_MASK )

*/
#ifdef SIM
#define SET_SEQ_GOTO( seq_label, jump_to_label ) \
    DEBUG_(pr(" *** STUB *** SET_SEQ_GOTO macro for SIM\n"));
#else
#define SET_SEQ_GOTO( seq_label, jump_to_label ) \
    WRITE_TO_SEQ_LABEL(seq_label, SEQ_GOTO + ADDRESS_OF_LABEL(jump_to_label))
#endif

#ifdef SIM
#define WRITE_SEQ_CNTR( label, val ) \
    DEBUG_(pr(" *** STUB *** WRITE_SEQ_CNTR macro for SIM\n"));
#else
#define WRITE_SEQ_CNTR( label, val ) \
    { \
    WRITE_TO_SEQ_LABEL(label,   SEQ_LOAD_CTR_L + (~(val) & 0xFF)); \
    WRITE_TO_SEQ_LABEL(label+2, SEQ_LOAD_CTR_H + ((~(val) & 0xFF00) >> 8)); \
    }
#endif

#ifdef SIM
#define WAIT_FOR_SEQ() \
    DEBUG_(pr(" *** STUB *** WAIT_FOR_SEQ macro for SIM\n"));
#else
#define WAIT_FOR_SEQ() \
    while( *(WORD *)SEQ_STATUS & SEQ_BUSY_MASK )
#endif


#define INVOKE_RLY_SEQ( sequencer_address, data ) \
            { \
            INVOKE_SEQ( sequencer_address, data); \
            WAIT_FOR_SEQ(); \
            }

#define SET_RELAYS( ctrl_switch ,channel_set ) \
            { \
            SET_WORD_REG( EEROM_CTRL, ctrl_switch ); \
            SET_LWORD_REG( CHAN_SEL, channel_set ); \
            INVOKE_SEQ( W_RELAY_DATA, zero ); \
            }

/*-p-**********************************************************/
/*******************   DPS ALARM DEFINES      *****************/
/**************************************************************/

#define DPS_CHECK_ON_P_ALARM( condition, status_code, channel_list ) \
    { \
    if ( condition ) \
        { \
        if( set_alarm( status_code, channel_list ) ) \
            { \
            DEBUG_AL( pr( "Got an Upgraded Alarm #%+08hl\n", status_code ); ) \
            DEBUG_AL( pr( ">>> ABORTING ACTION PACKET! <<<\n" ); ) \
            DBX_EXIT( dbx_routine_name ) \
            return( ABORT_AP ); \
            } \
        } \
    else \
        reduce_p_alarm( status_code, channel_list ); \
    }

#define TM_CHECK_ON_P_ALARM( status_code, channel_list ) \
    { \
        if( tm_check_on_p_alarm( status_code, channel_list ) ) \
            { \
            DBX_EXIT( dbx_routine_name ) \
            return( ABORT_AP ); \
            } \
    }

#define DPS_CHECK_ON_T_ALARM( condition, status_code, channel_list ) \
    { \
    if ( condition ) \
        if( set_alarm( status_code, channel_list ) ) \
            { \
            DEBUG_AL( pr( "Got an Upgraded Alarm #%+08hl\n", status_code ); ) \
            DEBUG_AL( pr( ">>> ABORTING ACTION PACKET! <<<\n" ); ) \
            DBX_EXIT( dbx_routine_name ) \
            return( ABORT_AP ); \
            } \
    }


