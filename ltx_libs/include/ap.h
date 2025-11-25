/*  
**  This header file is the property of LTX Corporation.
**
**          Copyright 1987-1995, LTX Corporation
**
**  AP.H --  contains constants, structures, macros for the analog pin test module
**
** Revision:     
**
**  01-06-95    bkd     Added typedef of MEM_ARRAY for convenience in dealing
**                          with ap_oct_mem array dynamic allocation.
**  07-20-94    bkd     Changed ALIGN_WORD to ALIGN_BYTE for BYTE-sized data fields.
**  03-29-94    alski   Added ALIGN_WORD to structs.
**  03-16-94    bkd     Added page_reg field to AP_CTRL_REGS struct for simulator
**                          to simulate page register in Octal AP.
**  03-09-94    bkd     Moved BITS_PER_LWORD, AP_MAX_BANK_NO, AP_NO_CHANS, 
**                          AP_MAX_CHAN_NO, AP_RET_SET_DIM, and AP_MAX_STATES 
**                          from here to new file called ap_global_defs.h.  
**                          I did this so that those constants can be gotten by 
**                          outside subsystems without needing to include all the 
**                          other AP constants, structures, and macros.  This new
#include <util/ltx_trans_path.h>
**                          file is #included here, so any source code already 
**                          including ap.h will not need to change.
**  03-01-94    bkd     Fixed 16-bit sign-extended addresses in set_limits() to
**                          (properly) be regular 13-bit addresses for:
**                          WR_VHI_RAM, G_HI_DAC_REG_RAM, O_HI_DAC_REG_RAM,
**                          WR_VHI_RNG_RAM, WR_VLO_RAM, G_LO_DAC_REG_RAM,
**                          O_LO_DAC_REG_RAM, WR_VLO_RNG_RAM, WR_HIZ_RAM,
**                          G_HIZ_DAC_REG_RAM, O_HIZ_DAC_REG_RAM, WR_HIZ_RNG_RAM,
**                          WR_HIZ_FI_BIT, VALUE_DAC_LOW, MEAS_TEMP_BIT,
**                          GATE_ON_BIT, POS_VCLAMP, CLAMP_ADR;
**                          i.e.: 0xFFCE -> 1FCE 
**  03-27-92    tga     Changed dimension of aps_arr in AP_SRC_UN struct to 8K
**                      in order to simulate all AP source memory (previously it
**                      it only simulated the upper 50 bytes -> sizeof(AP_SRC_STRUCT).
**  11-15-91    tga     Deleted IMPORT statements for alarm functions (prototyped
**                          in tm_alarm_lib.ph as part of ANSI conversion).
**  09-20-91    tga     Added SIM definitions for WRITE_SEQ_CNTR, SET_SEQ_GOTO and
**                          WAIT_FOR_SEQ macros. 
**  09-18-91    tga     Added #define for AP_PROC_MEM_128K, AP_PROG_MEM_64K.
**                          Added structs AP_CTRL_REGS,AP_SRC_REGS,STORED_STATE for SIM to use
**                          in place of hardware registers. 
**  03-20-91    tga     changed LCL_VAR->comp from an array of lword to lword. Done to save
**                          memory by reducing the ap local comp size from 96 bits to 32.
**                      deleted val_size,comp_size & f_size fields from LCL_VAR ; not needed
**                          as this struct is no longer used to hold the answer packet from 
**                          a local measure. 
**                      AP_MAX_BANK_NO set to 6 for 144 pins (deleted #ifdef AP_HPC).
**  02-28-91    pk      set AP_MAX_BANK_NO conditionally on '#ifdef AP_HPC' to maximize
**                          heap space available for 96 pin standard Synchromaster
**  02-26-91    pk      change AP_MAX_BANK_NO to 6 to support up to 144 analog pins for now;
**                          this will help the Nat'l Semi "out of memory" in 4.1
**  02-23-91    pk      comment out *_buf fields from LCL_VAR struct as
**                          they are not used ; also redefine maximum pin to be 288;
**                          all this is being done to decrease the size of LCL_VAR
**                          since we've tripped over "out-of-heap" in 4.1 !!!!!!
**                                
**  01-14-91    yur     Added HA_... stuff for high accuracy measure.
**  12-20-90    yur     Added APC_EER_HA_GAIN1, APC_EER_HA_GAIN2
**                          and APC_EER_HA_OFFSET for the first pass gain,
**                          second pass gain and double precision offset
**                          cal factor addresses in EEPROM (for high
**                          accuracy mode).
**  12-11-90    pk      Enlarged AP_RET_SET_DIM to work for > 96 pins
**                          and up to 384 pins.
**  12-06-90    bobh    Changed low-I defines for bug fix #421
**  11-14-90    bobh    add AP_MEAS_OK, AP_SATURATION_ERR,
**                          AP_EXCEEDED_MAX_MEAS and
**                          AP_SATURATION_VALUE low-I defines
**  11-02-90    bobh    add AP_C_F_BASE_ADDR
**  08-06-90    yur     Changed AP_BANK_WDS and AP_MAX_BANK_NO
**                          in connection with 16 AP controllers instead
**                          of 4.
**  06-17-87    DAW     deleted CBUS interface definitions; now 
**                          located in tm_addr.h
**  07-24-87    DAW     add FIRST_PT_DELAY, RNG_x_INT_CNT macro defs
**  02-22-88    DAW     added LOW_I_REC typedef, WRITE_SEQ_CNTR 
**                          macro, and EXTended Low I constants.
*/

#ifndef AP_H
#define AP_H

#include "include/ap_global_defs.h"

/**************************************************************/
/*******************  ANALOG PIN SYSTEM CONSTANTS    **********/
/**************************************************************/

#define AP_ALARM_MEAS_VALUE     0x00000000

#define AP_MAX_LCL_LST           16
#define AP_MAX_LCL_VAR          200
#define AP_MAX_DPAT_LEN        4096 /* this is LWORDS, and becomes 16,384 bytes in the driver */
#define AP_MX_ANS_SZ            (sizeof( AP_STAT ) * 26) + 12  /* BYTES */
#define AP_MIN_STATES             1
#define AP_NO_ACTIVE_EVENTS     128

#define AP_PROC_MEM_128K   0x020000
#define AP_PROG_MEM_64K    0x010000

/**************************************************************/
/************************   GLOBAL VARIABLES   ****************/
/**************************************************************/

#define  EX_ADDR_AD         0x400            /* VECTOR_DATA */
#define  EX_PROGCNT_AD      EX_ADDR_AD+4
#define  EX_STATE_AD        EX_PROGCNT_AD+4
#define  EX_INSTR_AD        EX_STATE_AD+2
#define  EX_STATS_AD        EX_INSTR_AD+2
#define  EX_ERR_TYPE_AD     EX_STATS_AD+2
#define  EX_BUSERR_AD       EX_ERR_TYPE_AD+2
#define  MEM_TOP_AD         EX_BUSERR_AD+2
#define  DBX_IN_AD          MEM_TOP_AD+4
#define  STATUS2_AD         DBX_IN_AD+2
#define  CODE_AD            STATUS2_AD+2
#define  START_AD           CODE_AD+2
#define  END_OF_AREA        START_AD+4

#define  CODE               *(BYTE*)(CODE_AD)
#define  DBX_IN             *(WORD*)(DBX_IN_AD)
#define  EX_BUSERR          *(WORD*)(EX_BUSERR_AD)
#define  EX_ERR_TYP         *(WORD*)(EX_ERR_TYPE_AD)
#define  MEM_TOP            *(LWORD*)(MEM_TOP_AD)
#define  STATUS_2           *(WORD*)(STATUS2_AD)

#define  MOVE_2ND_RANK_WH   *(WORD *)(P_RANK2_WH)
#define  MOVE_2ND_RANK_WOH  *(WORD *)(P_RANK2_WOH)

/**************************************************************/
/**********************  Low I Constants  *********************/
/**************************************************************/

#define INT_LO_RNG             0x62    /* Exponent of lowest integration range */
#define INT_NO_RNG             9       /* # of low i integration ranges        */
#define LI_BASE_NO             6       /* Base range # for low i ranges        */

#define  FIRST_PT_DELAY        222     /* Delay for 1st pt in 2 pt low i meas  */

#define  RNG_E_INT_CNT         0x0208
#define  RNG_F_INT_CNT         0x0104 

#define AP_MEAS_OK             0       /* returned by chk_2_point           */
#define AP_NEG_SATURATION_ERR  1       /* returned by chk_2_point           */
#define AP_POS_SATURATION_ERR  2       /* returned by chk_2_point           */
#define AP_EXCEEDED_MAX_MEAS   3       /* returned by chk_2_point           */

#define POS_ONE_THOUSAND       0x447a0000   /* used as returned low-i measurement */
                                            /* when sequencer hits positive       */
                                            /* saturation ( 0x8000 ).             */
#define NEG_ONE_THOUSAND       0xc47a0000   /* used as returned low-i measurement */
                                            /* when sequencer hits negative       */
                                            /* saturation ( 0x7fff ).             */

/* ---------------  Extended Low I  */

#define  LOW_I_FIRST_PT_DELAY  FIRST_PT_DELAY + 32

#define EXT_INT_LO_RNG  0x5F    /* Exponent of extended integration range   */
#define EXT_INT_NO_RNG  4       /* # of extended low i integration ranges   */
#define EXT_LI_RNG_NO   6       /* Range # used by the hardware             */
#define EXT_LI_BASE_NO  3       /* Base range # for extended low i ranges   */

#define RNG3    3               /* Index of range # 3 into the tables       */
#define RNG4    2               /* Index of range # 4 into the tables       */
#define RNG5    1               /* Index of range # 5 into the tables       */
#define RNG6    0               /* Index of range # 6 into the tables       */

#define RNG3_EXP    0x62        /* Index of range # 3 into the tables       */
#define RNG4_EXP    0x63        /* Index of range # 4 into the tables       */
#define RNG5_EXP    0x64        /* Index of range # 5 into the tables       */
#define RNG6_EXP    0x65        /* Index of range # 6 into the tables       */

#define CLK_2_CNT       24

#define RNG3_50HZ_CNT   0x2B67  /* Range # 3 int_cnt for 50Hz table         */
#define RNG4_50HZ_CNT   0x15B4  /* Range # 4 int_cnt for 50Hz table         */
#define RNG5_50HZ_CNT   0x0ADA  /* Range # 5 int_cnt for 50Hz table         */
#define RNG6_50HZ_CNT   0x8235  /* Range # 6 int_cnt for 50Hz table         */

#define RNG3_60HZ_CNT   0x2B67  /* Range # 3 int_cnt for 60Hz table         */
#define RNG4_60HZ_CNT   0x15B4  /* Range # 4 int_cnt for 60Hz table         */
#define RNG5_60HZ_CNT   0x0ADA  /* Range # 5 int_cnt for 60Hz table         */
#define RNG6_60HZ_CNT   0x8235  /* Range # 6 int_cnt for 60Hz table         */

/*-p-**********************************************************/
/************************     STRUCTURES       ****************/
/**************************************************************/

/*----- Structures used by SIM in place of hardware registers ----*/


typedef struct
    {
    WORD  hdw_clr ALIGN_WORD;
    WORD  chan_ctr ALIGN_WORD;
    LWORD chan_sel ALIGN_WORD;
    WORD  addr_ctr ALIGN_WORD;
    WORD  eerom_ctrl ALIGN_WORD;
    WORD  rank2_setup ALIGN_WORD;
    WORD  dp_dac ALIGN_WORD;
    WORD  off_dac ALIGN_WORD;
    WORD  dp_ref_dac ALIGN_WORD;
    WORD  dp_off_dac ALIGN_WORD;
    WORD  vern_dac ALIGN_WORD;
    WORD  mux_ctrl ALIGN_WORD;
    WORD  w_sw_ctrl ALIGN_WORD;
    WORD  rly_ctrl ALIGN_WORD;
    WORD  p_rank2_wh ALIGN_WORD;
    WORD  p_rank2_woh ALIGN_WORD;

    WORD  ans_fifo ALIGN_WORD;
    WORD  time_addr ALIGN_WORD;

    WORD  seq_status ALIGN_WORD;
    WORD  seq_data ALIGN_WORD;
    LWORD spd_reg ALIGN_WORD;
    LWORD hi_fails ALIGN_WORD;
    LWORD lo_fails ALIGN_WORD;
    WORD  page_reg ALIGN_WORD;     /* page register for Octal AP */
    } AP_CTRL_REGS;





typedef struct
    {
    BYTE  val_dac_lo ALIGN_BYTE;
    BYTE  val_dac_hi ALIGN_BYTE;
    BYTE  gain_dac ALIGN_BYTE;
    BYTE  off_dac ALIGN_BYTE;
    BYTE  pos_clamp ALIGN_BYTE;
    BYTE  neg_clamp ALIGN_BYTE;
    BYTE  v_range ALIGN_BYTE;
    BYTE  i_range ALIGN_BYTE;
    BYTE  hi_lim_2 ALIGN_BYTE;
    BYTE  hi_lim_1 ALIGN_BYTE;
    BYTE  hi_lim_0 ALIGN_BYTE;
    BYTE  hi_lim_range ALIGN_BYTE;
    BYTE  lo_lim_2 ALIGN_BYTE;
    BYTE  lo_lim_1 ALIGN_BYTE;
    BYTE  lo_lim_0 ALIGN_BYTE;
    BYTE  lo_lim_range ALIGN_BYTE;
    BYTE  meas_cur_bit ALIGN_BYTE;
    BYTE  force_cur_bit ALIGN_BYTE;
    BYTE  cbit_out ALIGN_BYTE;
    BYTE  meas_temp_bit ALIGN_BYTE;
    BYTE  gate_on_bit ALIGN_BYTE;
    BYTE  trans ALIGN_BYTE;
    BYTE  cal_form_rly_bit ALIGN_BYTE;
    BYTE  cal_con_rly_bit ALIGN_BYTE;
    BYTE  last_meas_range ALIGN_BYTE;
    BYTE  spare_1 ALIGN_BYTE;
    BYTE  spare_2 ALIGN_BYTE;
    BYTE  spare_3 ALIGN_BYTE;
    BYTE  pos_vclamp ALIGN_BYTE;
    BYTE  neg_vclamp ALIGN_BYTE;
    BYTE  iclamp_gt_4ma ALIGN_BYTE;
    BYTE  iclamp_le_4ma ALIGN_BYTE;
    } AP_SRC_STORED_STATE;





typedef struct
    {
    BYTE  ss_array[8192-50] ALIGN_BYTE; /* stored state data stored in loc 0 to 1fce */
    BYTE  vhi_val_dac_hi ALIGN_BYTE;
    BYTE  vhi_val_dac_lo ALIGN_BYTE;
    BYTE  vhi_gain_dac ALIGN_BYTE;
    BYTE  vhi_off_dac ALIGN_BYTE;
    BYTE  vhi_range ALIGN_BYTE;
    BYTE  vhi_fi_bit ALIGN_BYTE;
    BYTE  vlo_val_dac_hi ALIGN_BYTE;
    BYTE  vlo_val_dac_lo ALIGN_BYTE;
    BYTE  vlo_gain_dac ALIGN_BYTE;
    BYTE  vlo_off_dac ALIGN_BYTE;
    BYTE  vlo_range ALIGN_BYTE;
    BYTE  vlo_fi_bit ALIGN_BYTE;
    BYTE  hiz_val_dac_hi ALIGN_BYTE;
    BYTE  hiz_val_dac_lo ALIGN_BYTE;
    BYTE  hiz_gain_dac ALIGN_BYTE;
    BYTE  hiz_off_dac ALIGN_BYTE;
    BYTE  hiz_range ALIGN_BYTE;
    BYTE  hiz_fi_bit ALIGN_BYTE;
    AP_SRC_STORED_STATE image ALIGN_WORD_UNPACKED;
    } AP_SRC_STRUCT;





typedef union /* no endian issue */
    {
    BYTE  aps_arr[8192] ALIGN_BYTE;
    AP_SRC_STRUCT ap_src_struct ALIGN_WORD;
    } AP_SRC_UN;  


                                                                
#ifdef SIM            

/*
** This typedef is necessary to allow us to dynamically allocate the memory for
** the big ap_oct_mem array while not forcing us to change all the 2-dim array 
** references to it as we would have to if we made ap_oct_mem into a simple pointer.
*/
typedef AP_SRC_UN MEM_ARRAY[(AP_OCTAL_MAX_STATES/AP_QUAD_MAX_STATES)-1][AP_NO_CHANS];

#endif

/*-p---  Structure for local lists -----*/



typedef struct
    {
    LWORD   set ALIGN_WORD;                /* Set representation of list     */
    WORD    size ALIGN_WORD;               /* # of elements in list          */
    WORD    c_num[AP_NO_CHANS] ALIGN_WORD; /* Reverse order list of chan's   */
    WORD    c_ord[AP_NO_CHANS] ALIGN_WORD; /* Chan's position in list        */
    } LCL_LIST, *LCL_PTR;




/*-----  Structure for local variables  -----*/



typedef struct
    {
/*    LWORD   val_size;           */        /* Byte size of vals (for read)     */
    LWORD   vals[24] ALIGN_WORD;                   /* Values of measurement            */
/*    LWORD   comp_size_buf;  */            /* Byte size of comp (for read)     */
/*    LWORD   comp_buf[AP_RET_SET_DIM];*/   /* Results of compare to limits     */
/*    LWORD   f_size_buf;         */        /* Fail bool size buffer(for read)  */
/*    WORD    f_bool_buf;         */        /* Fail boolean buffer (for read)   */
/*    LWORD   comp_size;          */        /* Byte size of comp (for read)     */
    LWORD   comp ALIGN_WORD;                       /* Results of compare to limits     */
/*    LWORD   f_size;             */        /* Byte size of fail boolean        */
    WORD    f_bool ALIGN_WORD;                     /* Fail boolean                     */
    WORD    size ALIGN_WORD;                       /* # of elements used in list       */
    WORD    ans_no ALIGN_WORD;                     /* Number & type of answers valid   */
    WORD    conv ALIGN_WORD;                       /* Values converted flag            */
    LWORD   alarms ALIGN_WORD;                     /* Channels with alarm values       */
    } LCL_VAR, *LCL_VAR_PTR;




/*-----  Structures used in Extened Low I processing  -----*/



typedef struct
    {
    WORD    gain ALIGN_WORD;                   /* Gain value                       */
    WORD    offset ALIGN_WORD;                 /* Offset value                     */
    } LOW_I_REC, *LOW_I_PTR;





typedef struct
    {
    WORD         int_cnt ALIGN_WORD;           /* Integration count for 1uSec loop */
    WORD         range_exp ALIGN_WORD;         /* Range Exponent                   */
    LOW_I_REC    low_i_chan[ AP_NO_CHANS ];
    } LOW_I_CHANS, *LOW_I_CHANS_PTR;





typedef struct
    {
    LOW_I_CHANS  range[ EXT_INT_NO_RNG ] ALIGN_WORD;
    } LOW_I_RANGE_REC,  *LOW_I_RANGE_PTR;




/**************************************************************/
/************************  HARDWARE ADDRESSES  ****************/
/**************************************************************/


/*-----   WRITE HARDWARE ADDRESSES   -----*/

#ifdef SIM
#define  HDW_CLR        &pap_ctrl_regs->hdw_clr
#define  CHAN_CTR       &pap_ctrl_regs->chan_ctr
#define  CHAN_SEL       &pap_ctrl_regs->chan_sel
#define  ADDR_CTR       &pap_ctrl_regs->addr_ctr
#define  EEROM_CTRL     &pap_ctrl_regs->eerom_ctrl
#define  RANK2_SETUP    &pap_ctrl_regs->rank2_setup
#define  DP_DAC         &pap_ctrl_regs->dp_dac
#define  OFF_DAC        &pap_ctrl_regs->off_dac
#define  DP_REF_DAC     &pap_ctrl_regs->dp_ref_dac
#define  DP_OFF_DAC     &pap_ctrl_regs->dp_off_dac
#define  VERN_DAC       &pap_ctrl_regs->vern_dac
#define  MUX_CTRL       &pap_ctrl_regs->mux_ctrl
#define  W_SW_CTRL      &pap_ctrl_regs->w_sw_ctrl
#define  RLY_CTRL       &pap_ctrl_regs->rly_ctrl
#define  P_RANK2_WH     &pap_ctrl_regs->p_rank2_wh
#define  P_RANK2_WOH    &pap_ctrl_regs->p_rank2_woh
#else
#define  HDW_CLR        0x80C000
#define  CHAN_CTR       0x80C002
#define  CHAN_SEL       0x80C004
#define  ADDR_CTR       0x80C008
#define  EEROM_CTRL     0x80C00A
#define  RANK2_SETUP    0x80C00E
#define  DP_DAC         0x88C010
#define  OFF_DAC        0x88C012
#define  DP_REF_DAC     0x88C014
#define  DP_OFF_DAC     0x88C016
#define  VERN_DAC       0x88C018
#define  MUX_CTRL       0x80C01A
#define  W_SW_CTRL      0x80C01C
#define  RLY_CTRL       0x80C01E
#define  P_RANK2_WH     0x80c004
#define  P_RANK2_WOH    0x80c006
#endif                           

#define  WR_VHI_RAM         0x1FCE
#define  G_HI_DAC_REG_RAM   0x1FD0
#define  O_HI_DAC_REG_RAM   0x1FD1
#define  WR_VHI_RNG_RAM     0x1FD2
#define  WR_VLO_RAM         0x1FD4
#define  G_LO_DAC_REG_RAM   0x1FD6
#define  O_LO_DAC_REG_RAM   0x1FD7
#define  WR_VLO_RNG_RAM     0x1FD8
#define  WR_HIZ_RAM         0X1FDA
#define  G_HIZ_DAC_REG_RAM  0x1FDC
#define  O_HIZ_DAC_REG_RAM  0x1FDD
#define  WR_HIZ_RNG_RAM     0x1FDE
#define  WR_HIZ_FI_BIT      0x1FDF
#define  VALUE_DAC_LOW      0x1FE0
#define  MEAS_TEMP_BIT      0x1FF3
#define  GATE_ON_BIT        0x1FF4
#define  POS_VCLAMP         0x1FFC
#define  CLAMP_ADR          0X1FFC

/*************************************************************
 *****************   READ HARDWARE ADDRESSES   ***************
 *************************************************************/

#ifdef SIM
#define  ANS_FIFO    &pap_ctrl_regs->ans_fifo
#define  TIME_ADDR   &pap_ctrl_regs->time_addr
#define  SEQ_STATUS  &pap_ctrl_regs->seq_status
#define  SEQ_DATA    &pap_ctrl_regs->seq_data
#define  SPD_REG     &pap_ctrl_regs->spd_reg
#define  HI_FAILS    &pap_ctrl_regs->hi_fails
#define  LO_FAILS    &pap_ctrl_regs->lo_fails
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

#define AP_C_F_BASE_ADDR    0x848000    /* used in chk_2_point() as meas c_f base address */

/*************************************************************                                      
 ****************  RELAY/EEROM_CTRL CONSTANTS ****************         
 *************************************************************/                                     
                                        
#define WRITE_HIGH_RELAYS   0x28        
#define WRITE_LOW_RELAYS    0x08        
#define FILTER_OFF          0x08        

/*
**   in progress  
**
** #define  MUX_CTRL           *(WORD *)MUX_CTRL_ADR
** #define  DP_DAC             *(WORD *)DP_DAC_ADR
** #define  OFF_DAC            *(WORD *)OFF_DAC_ADR
** #define  DP_REF_DAC         *(WORD *)DP_REF_DAC_ADR
** #define  DP_OFF_DAC         *(WORD *)DP_OFF_DAC_ADR
** #define  EEROM_CTRL         *(WORD *)EEROM_CTRL_ADR
** #define  W_SW_CTRL          *(WORD *)W_SW_CTRL_ADR
** #define  RLY_CTRL           *(WORD *)RLY_CTRL_ADR
** #define  RANK2_SETUP        *(WORD *)RANK2_SETUP_ADR
** #define  ADDR_CTR           *(WORD *)ADDR_CTR_ADR
*/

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


/**************************************************************/
/********************* EEROM CAL FACTOR CONSTANTS *************/
/**************************************************************/

#define  APC_EEBASE         0xAC0000 
#define  EDATA              0x40
#define  ECLK               0x80

#define  FV_EEROM_OFF       0x02
#define  FV_RAM_OFF         0x00

#define  FI_EEROM_OFF       0x0E
#define  FI_RAM_OFF         0x0C

#define  APC_EEROM_M_OFF    0x50
#define  APC_EER_HA_GAIN1   0x60
#define  APC_EER_HA_GAIN2   0x64
#define  APC_EER_HA_OFFSET  0x68
#define  AP_MSB_CORR_FACTOR 0x6c

#define  MV_EEROM_OFF       0x26
#define  MI_EEROM_OFF       0x38
#define  LI_EEROM_OFF       0x59

#define  HA_8V_GAIN         0X78
#define  HA_8V_OFF          0X7A
#define  HA_64V_GAIN        0X7C
#define  HA_64V_OFF         0X7E


#define  REF_DAC_OFF        0x4C
#define  OFF_DAC_OFF        0x4D
#define  VERN_DAC_OFF       0x4E


/*-----  DEBUG FLAG VALUES  -----*/

#define  AP_DBG_MSG_ENG     0x01
#define  AP_DBG_CAL_LIST    0x02


/**************************************************************/
/***************************     MASKS    *********************/
/**************************************************************/

#define TH_EEP_D_MASK    0X80 
#define FIFO_READY_MASK  0X40 
#define OVERFLOW_MASK    0X20 
#define SEQ_BUSY_MASK    0X10 
#define CROWBAR_MASK     0X8 
#define CBIT_FAULT_MASK  0X4 
#define ALL_CHAN_SET     0x00FFFFFF
#define NULL_DIFF_MASK   0x03
#define FP_EXP_MASK      0x7F800000
#define FP_SIGN_BIT      0x80000000
#define WORD_SIGN_BIT    0x8000


/*-p-**********************************************************/
/*******************   ANALOG PIN RANGE CONSTANTS    **********/
/**************************************************************/

#define AP_NO_V_RNG            6
#define V_LO_RNG               0x7F
#define V_NO_RNG               6

#define AP_NO_I_RNG            11
#define I_LO_RNG               0x6F
#define I_NO_RNG               11

#define NEW_LOW_MI_RANGE    0X0001
#define LOW_MI_RANGE        0X0003
#define AP_2V_RANGE         0X0000
#define AP_4V_RANGE         0X0002
#define AP_8V_RANGE         0X0004
#define AP_16V_RANGE        0X0006
#define AP_32V_RANGE        0X0008
#define AP_64V_RANGE        0X000A

#define PHONEY_2V_CAL       0X8080


/*----- Measure Current Flags -----*/

#define AP_MEAS_I       0x10
#define AP_MEAS_LI      0x80


/*-p-**********************************************************/
/************************   ANALOG PIN MODES      ** **********/
/**************************************************************/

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


/*-p-**********************************************************/
/*******************   ANALOG PIN RANGE DEFINES      **********/
/**************************************************************/

#define DEF_G_O_CAL     0x8080

#define  VRNG_2V       0x0
#define  VRNG_4V       0x1
#define  VRNG_8V       0x2
#define  VRNG_16V      0x3
#define  VRNG_32V      0x4
#define  VRNG_64V      0x5

#define  IRNG_INT_HG   0x0
#define  IRNG_INT_LG   0x2
#define  IRNG_32UA     0x4
#define  IRNG_64UA     0x5
#define  IRNG_128UA    0x6
#define  IRNG_256UA    0x7
#define  IRNG_512UA    0x8
#define  IRNG_1MA      0x9
#define  IRNG_2MA      0xa
#define  IRNG_4MA      0xb
#define  IRNG_8MA      0xc
#define  IRNG_16MA     0xd
#define  IRNG_32MA     0xe

#define  ADDR_CF_2V    0x0
#define  ADDR_CF_4V    0x2
#define  ADDR_CF_8V    0x4
#define  ADDR_CF_16V   0x6
#define  ADDR_CF_32V   0x8
#define  ADDR_CF_64V   0xa


#define  ADDR_CF_32UA  0xC
#define  ADDR_CF_64UA  0xE
#define  ADDR_CF_128UA 0x10
#define  ADDR_CF_256UA 0x12
#define  ADDR_CF_512UA 0x14
#define  ADDR_CF_1MA   0x16
#define  ADDR_CF_2MA   0x18
#define  ADDR_CF_4MA   0x1a
#define  ADDR_CF_8MA   0x1c
#define  ADDR_CF_16MA  0x1e
#define  ADDR_CF_32MA  0x20

/*-p-**********************************************************/
/*******************   ANALOG PIN ALARM DEFINES      **********/
/**************************************************************/

#define AP_CHECK_ON_P_ALARM( condition, status_code, channel_list ) \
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

#define AP_CHECK_ON_T_ALARM( condition, status_code, channel_list ) \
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


#endif  /* AP_H */

