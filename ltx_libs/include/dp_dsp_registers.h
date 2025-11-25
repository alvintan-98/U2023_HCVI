/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 * DP_DSP_REGISTERS.H -- defines for the DSP Formatter registers 
 *
 *  Misc :      Note the MSB of the address define is set to indicate to
 *              thw head that it is an address. 
 *
 *  Revision:
 *              96-08-26    RTP  SPR 9207 leave room for initializing the vms8 measure control pipeline
 *              96-03-20    RTP  SPR 7867 allocate space for convolution in vms20 x
 *              94-Mar-29  alski Added ALIGN_WORD  to structs.
 *              93-Jun-21   RTP  merge 4.4.1 into 4.5
 *              93-May-11   JEC  Made vms8 and vms20 DSP56000 memory defines to be common.
 *                               Added defines for measure blocks.
 *              93-Apr-15   RTP  SPR 4005  Changed number of vmshr source ranges
 *              93-Mar-24   RTP  Added vmshr defines
 *              93-Mar-02   RTP  Added defines for VMS20_PATTERN_RUN_BIT, VMS20_SOURCE_RUN_BIT, and VMS20_MEASURE_RUN_BIT
 *              93-Mar-02   RTP  Added definitions for vmshr, removed unused definitions
 *              92-Nov-03   RTP  Added SET_LONG_DAC_STRCT and SET_SUB_DAC_STRCT for vmshr
 *              92-Oct-26   JEC  Added declares for muxing vms input and output blocks.
 *              92-Oct-21   JEC  Added DSP_56K_WPM_BNK1/2, DSP_56K_LRN_BNK1/2, 
 *                                   DSP_56K_BUSY, and DSP_56K_ERROR.
 *              92-Oct-02   JEC  Removed def of DSP_LRN_FAIL_BITS and DSP_WPM_FAIL_BITS 
 *                               Added DSP_LRN_FAIL_BNK1/2, DSP_WPM_FAIL_BNK1/2
 *              92-Aug-20   RTP  SPR 3052, change start of INPUT_BLOCKS to 0x4000
 *                                                start of OUTPUT_BLOCKS to 0x2000
 *                               to be consistent with vpc8 etc   
 *              92-July-15  RTP  Added SET_LONG_DAC_STRCT and SET_SUB_DAC_STRCT
 *              92-Mar-18   JEC  Added SET_RELAY_EXT_STRCT
 *                               Removed multipliers from measure cal defs.
 *              92-Mar-02  Wendy Added MEA_DISCONN
 *              92-Feb-27  Wendy Added LDM_NIBBLE_STRCT
 *              92-Feb-25  Wendy Added SRC_CONNECT and SRC_DISCONN
 *      SKIP    11/14/91    ANSI TASK FORCE
 *              91-Oct-14   JEC  Added LUMA_CHROMA_STRCT
 *              91-Oct-04   JEC  Put the TH register defs back in.
 *              91-Oct-04   JEC  Added masks for muxing waveform page, changed max page to 7
 *              91-Sep-26   JEC  Moved the TH register defs to f_seq.dir/include/dp_dsp_ldm_offsets.h
 *              91-Jun-18   RTP  Moved the ldm offsets to f_seq.dir/include/dp_dsp_ldm_offsets.h
 *              91-May-08   RTP  Changed the calibration codes for the relay settings
 *              91-May-01   RTP  Moved DSP_RELAY_MAP_SIZE to the end of SMEM
 *                               so that it is all cleared
 *              1991-Apr-29 RTP  Fixed the ranges for the source and measure
 *              1991-Apr-23 lynn Added sync and fail shadow register defines
 *              1991-Apr-22 RTP  Changed start of input blocks to be 0x2000
 *              1991-Apr-08 RTP  Properly defined DSP_SRC_8V_MID etc
 *              1991-Apr-05 lynn Added VMS8/20 Fail lines
 *              1991-Mar-29 lynn Added VMS8/20 Sync masks
 *              1991-Mar-20 RTP  Added SMEM_DAC_INT_STRCT to set and save dacs
 *              1991-Mar-20 RTP  Added SMEM_FLOAT_STRCT to save programmed luma, chroma etc
 *              1991-Feb-27 RTP  Added SRC_GT2_OFFSET for source > 2 volts
 *              1991-Feb-26 RTP  save 4 bits per cal offset
 *              1991-Feb-25 RTP  added DSP_DUMMY_MAP_LOC updated DSP_RELAY_MAP_SIZE
 *              1990-Sep-13 RTP  added defines for source & measure head DAC adrs
 *              1990-Jan-25 RTP  added structure SET_RELAY_STRCT_CAL for setting cal factors
 *                               added defines for VMS20 cal offsets
 *              1990-Feb-09 RTP     fixed connect measure to source single ended bits
 *              19-Jun-89   SMH     Added fail flag defines.
 *              9-MAR-89    SMH     Created
 */

#ifndef DP_DSP_REGISTERS_H 
#define DP_DSP_REGISTERS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*-------------------------------------------------------*/
/*--------------- DSP SCALING DEFINES -------------------*/
/*-------------------------------------------------------*/

#define DSP_WPM_FULL_SCALE_PL  32767.0
#define DSP_WPM_FULL_SCALE_MI  32768.0
#define DSP_OFFSET_FULL_SCALE  32768.0
#define DSP_MAX_OFFSET         10.0
#define DSP_MAX_USER_OFFSET     8.0

#define     MAX_VMSHR_SRC_RANGE     11.74526   /*  12.04 */
#define     MAX_VMSHR_MEA_RANGE     10.0    /* 24.7 */  /*  24.94*0.95028   */

#define     MAX_VMSHS_RANGES_ARE_8_AND_16   YES /* DO NOT DEFINE IF SRC != 8 OR MEA != 16 */
#define     MAX_VMSHS_SRC_RANGE     8.0
#define     MAX_VMSHS_MEA_RANGE     16.0

#define     V_HR_RANGE_M_0_0DB      0x3f800000
#define     V_HR_RANGE_M_1_5DB      0x3f5744FC
#define     V_HR_RANGE_M_3_0DB      0x3f3504F3
#define     V_HR_RANGE_M_4_5DB      0x3f1837F0

#define     NUM_VMSHR_S_RANGES        40
#define     NUM_VMSHR_M_RANGES        36
#define     NUM_VMSHS_RANGES        18

#define     VMS_OVER_RANGE         0x8000

/* -------------------------------------------------------*/
/* ----------- DSP Formatter Head Register Addresses ---- */
/* -------------------------------------------------------*/

#define DSP_SRC_ATTEN_REG       0x0001      /* Source attenuator register  */
#define DSP_SRC_OUT_CONA_REG    0x0002      /* Source output connect register A */ 
#define DSP_SRC_OUT_CONB_REG    0x0003      /* Source output connect register B */
#define DSP_MEA_GAIN_REG        0x0003      /* Measure gain register */
#define DSP_MEA_INPUT_CTRL_REG  0x0004      /* Measure input control register */
#define DSP_MEA_CAL_REG         0x0005      /* Measure calibration register */
#define DSP_MEA_GENERAL_REG     0x0005      /* Measure miscellaneous register */
#define DSP_SRC_COM_MODE_OFF    0x0006      /* Source common mode offset */
#define DSP_MEA_COM_MODE_OFF    0x0007      /* Measure common mode offset  */
            
#define DSP_SRC_CTRL_REG        0x0008      /* Source control register */
#define DSP_SRC_GAIN_ADJ_MSB    0x0010      /* Source gain adjustment high byte */
#define DSP_SRC_GAIN_ADJ_LSB    0x0018      /* Source gain adjustment low byte (and latch) */
#define DSP_SRC_OFFSET_ADJ_MSB  0x0020      /* Source offset adjustment high byte */
#define DSP_SRC_OFFSET_ADJ_LSB  0x0028      /* Source offset adjustment low byte (and latch) */
#define DSP_MEA_CTRL_REG        0x0030      /* Measure control register */
#define DSP_FILTER_OUTPUT_SEL   0x0038      /* Filter output selection register */
#define DSP_HEAD_A_SELECT       0x0048      /* Test head A selection register f*/
#define DSP_HEAD_B_SELECT       0x0050      /* Test head B selection register */
#define DSP_CALIB_CTRL_REG      0x0058      /* Calibrator control register */
#define DSP_CALIB_INPUT_SEL     0x0060      /* Calibrator input selection register */
#define DSP_GENERAL_TH_REG      0x0068      /* Spare */

/*-------------------------------------------------------*/
/*------------ DSP Formatter Relay Defines --------------*/
/*-------------------------------------------------------*/

#define DSP_GATE_OFF_DATA       0x8f00
#define DSP_GATE_ON_DATA        0x6010      /* MSbyte off filter relays, LSbyte on */

#define DSP_CLR_SRC_END_SET_MSK 0xe400
#define DSP_CLR_SRC_CON_MSK     0x9f00

#define DSP_SRC_CON_BALENCED    (BIT5 | BIT6 )
#define DSP_SRC_CON_SE_PLUS     BIT5
#define DSP_SRC_CON_SE_MINUS    BIT6


#define DSP_CLR_MEA3_CON_MSK    0xf900
#define DSP_CLR_MEA5_CON_MSK    0xfc00
#define DSP_CLR_MEA_END_SET_MSK 0xf600

#define DSP_MEA_CON_BALENCED    (BIT0 | BIT1 )
#define DSP_MEA_CON_SE_PLUS     BIT0
#define DSP_MEA_CON_SE_MINUS    BIT1
#define DSP_MEA_SRC_CON_BAL     (BIT1 | BIT2 )
#define DSP_MEA_SRC_CON_SEP     BIT2
#define DSP_MEA_SRC_CON_SEM     BIT1

#define DSP_CLR_GAUSSIAN_MSK    0xf300

#define DSP_CLR_TERMINATION_MSK 0xf900

#define DSP_CLR_SRC_IMP_MSK     0xfb00

#define DSP_CLR_MEA_IMP_MSK     0x1f00
#define DSP_MEA_BAL_IMP         (BIT5 | BIT6 | BIT7)
#define DSP_MEA_SE_PL_IMP_50    (BIT5 | BIT6)
#define DSP_MEA_SE_MI_IMP_50    (BIT5 | BIT7)

#define DSP_CLR_SRC_FILT_MSK1   0x0f00
#define DSP_CLR_SRC_FILT_MSK2   0x8000
#define DSP_SRC_LP1MHZ_ON       (BIT4 | BIT0)
#define DSP_SRC_LP2MHZ_ON       (BIT4 | BIT1)
#define DSP_SRC_LP65MHZ_ON      (BIT4 | BIT2)
#define DSP_SRC_LP8MHZ_ON       (BIT4 | BIT3)

#define DSP_CLR_MEA_FILT_MSK1   0xf000
#define DSP_CLR_MEA_FILT_MSK2   0x8000
#define DSP_MEA_LP1MHZ_ON       (BIT4 | BIT0)
#define DSP_MEA_LP2MHZ_ON       (BIT4 | BIT1)
#define DSP_MEA_LP65MHZ_ON      (BIT4 | BIT2)
#define DSP_MEA_LP8MHZ_ON       (BIT4 | BIT3)

#define DSP_SRC_MAX_CLR_MSK1    0x3000
#define DSP_SRC_MAX_CLR_MSK2    0x7f00


#define DSP_MEA_MAX_CLR_MSK1    0x0700
#define DSP_MEA_MAX_CLR_MSK2    0xef00
#define DSP_MEA_MAX_CLR_MSK3    0xdf00

#define DSP_CLR_MIX_BUS_MSK     0xcf00

#define DSP_HEAD_A_SEL          (BIT0 | BIT1)
#define DSP_HEAD_B_SEL          (BIT0 | BIT1)
    
#define DSP_CLR_RMS_SRC_PL      0x7f00
#define DSP_CLR_RMS_SRC_MI      0xfe00 

#define VMS_FAIL1               0x0001
#define VMS_FAIL2               0x0002
#define VMS_FAIL3               0x0004
#define VMS_FAIL4               0x0008

#define VMS_FAIL1_MSK           0xfe00
#define VMS_FAIL2_MSK           0xfd00
#define VMS_FAIL3_MSK           0xfb00
#define VMS_FAIL4_MSK           0xf700

#define VMS8_SYNC_MSK           0xf000
#define VMS8_SYNC7_MSK          0xfc00
#define VMS8_SYNC8_MSK          0xf700
#define VMS8_SYNC9_MSK          0xfb00

#define VMS20_SYNC_MSK          0xf000
#define VMS20_SYNC7_MSK         0xfc00
#define VMS20_SYNC8_MSK         0xf700
#define VMS20_SYNC9_MSK         0xfb00  

#define VMS_CLR_PAT_FLG         0x92

#define DSP_MEA_OUTPUT_RLY_29   0x0010
#define DSP_MEA_OUTPUT_RLY_38   0x0020

#define DSP_MEA_16V_RELAY       0x0080
#define DSP_MEA_8V_RELAY        0x00a0
#define DSP_MEA_4V_RELAY        0x0090
#define DSP_MEA_2V_RELAY        0x0040
#define DSP_MEA_1V_RELAY        0x0060
#define DSP_MEA_1_2V_RELAY      0x0050
#define DSP_MEA_1_4V_RELAY      0x0048
#define DSP_MEA_1_8V_RELAY      0x0050
#define DSP_MEA_1_16V_RELAY     0x0048

#define DSP_SRC_OUTPUT_RLY_13   0x0080

#define DSP_SRC_8V_RELAY        0x00c3
#define DSP_SRC_4V_RELAY        0x0083
#define DSP_SRC_2V_RELAY        0x0043
#define DSP_SRC_1V_RELAY        0x0003
#define DSP_SRC_1_2V_RELAY      0x0002
#define DSP_SRC_1_4V_RELAY      0x0005
#define DSP_SRC_1_8V_RELAY      0x0004
#define DSP_SRC_1_16V_RELAY     0x0009
#define DSP_SRC_1_32V_RELAY     0x0008


/*-----------------------------------------------------*/
/*------------------- VMSHR DEFINES -------------------*/
/*-----------------------------------------------------*/

#define     VHR_SDACMD_DUAL         0x01623f00
#define     VHR_SDACMD_D2_NDE       0x01843fc0
#define     VHR_SDACMD_D1_WDE       0x01d03f00
#define     VHR_SDACMD_D1_NDE       0x01823f00

#define     V_HR_MIX_BUS_SEND       0x3F80
#define     V_HR_MIX_BUS_RECV       0x3F40
#define     V_HR_S_LPF_R_X1         0x0000
#define     V_HR_S_LPF_R_X8         0x0080
#define     V_HR_S_LPF_R_X64        0x00C0
#define     V_HR_S_LP               0x0F40
#define     V_HR_S_BP_1KHZ          0x0F20
#define     V_HR_S_BP_10KHZ         0x0F30
#define     V_HR_M_LPF_R_X1         0x0000
#define     V_HR_M_LPF_R_X8         0x0080
#define     V_HR_M_LPF_R_X64        0x00C0
#define     V_HR_M_LP               0x0340
#define     V_HR_SAMP_N_HOLD        0xC010
#define     V_HR_M_BR_1KHZ          0x0320
#define     V_HR_M_BR_10KHZ         0x0330
#define     V_HR_M_NOTCH_X64        0x030C
#define     V_HR_M_NOTCH_X8         0x0304

/* ---- V_HR_S_ATN_CON_RG ---- */
#define     V_HR_MIX_BUS_OFF        0x3F00
#define     V_HR_S_ATN3_NP125       0xF008
#define     V_HR_S_ATN2_NP125       0xF004
#define     V_HR_S_ATN1_P125        0xF002
#define     V_HR_S_ATN1_P25         0xF000
#define     V_HR_S_ATN1_P5          0xF003
#define     V_HR_S_ATN1_1P0         0xF001
#define     V_HR_S_ATN00000         0xF000

/* ---- V_HR_M_GAIN_CON_R ---- */
#define     V_HR_M_GAN3_X1P0        0xE004
#define     V_HR_M_GAN3_X2P0        0xE00C
#define     V_HR_M_GAN3_X4P0        0xE010
#define     V_HR_M_GAN3_X8P0        0xE018
#define     V_HR_M_GAN2_N16P0       0xE002
#define     V_HR_M_GAN1_NP25        0xE001
#define     V_HR_M_GAIN00000        0xE000

#define     V_ADC_CLK_DIV_PRE       0xF801
#define     V_ADC_CLK_DIV_LD        0xF804


/* ---- V_HR_S_A_FIL_MOD ---- */
#define     V_HR_S_A_FIL_BYPS       0x0F80

/* ---- V_HR_M_A_FIL_MOD ---- */
#define     V_HR_M_A_FIL_BYPS       0x0380

/* ---- V_HR_S_A_FIL_MOD ---- */
#define     V_HR_S_ATTN_0_DB        0xFC00

/* ---- V_HR_M_A_FIL_MOD ---- */
#define     V_HR_M_GAIN_0_DB        0xFC00

/*-------------------------------------------------------*/
/*-------- INPUT, OUTPUT, MEASURE BLOCK DEFINES----------*/
/*-------------------------------------------------------*/

#define START_VMS_INPUT_BLOCKS      0x4000  /* Program memory */
#define START_VMS20_INPUT_BLOCKS    0x4000
#define START_VMS8_INPUT_BLOCKS     0x4000

#define START_VMS_OUTPUT_BLOCKS     0x2000  /* X memory ( Compare ) */
#define START_VMS20_OUTPUT_BLOCKS   0x3000  /* vms20 uses this extra space for convolves */
#define START_VMS8_OUTPUT_BLOCKS    0x2000

#define VMS20_INPUT_BUF_SIZE        (0x10000-START_VMS20_INPUT_BLOCKS)
#define VMS8_INPUT_BUF_SIZE         (0x10000-START_VMS8_INPUT_BLOCKS)

#define VMS20_OUTPUT_BUF_SIZE       (0x10000-START_VMS20_OUTPUT_BLOCKS)
#define VMS8_OUTPUT_BUF_SIZE        (0x10000-START_VMS8_OUTPUT_BLOCKS )

#define START_VMS_MEASURE_BLKS_HD1  0x0001   /* Measure memory, 1 head */
#define START_VMS_MEASURE_BLKS_HD2  0x4001   /* Measure memory  2 heads */

#define VMS_MEASURE_BUF_SIZE        (0x8000-4)  /* Measure memory */

#define VMS_INPUT_BLK               0x0001
#define VMS_OUTPUT_BLK              0x0002
#define VMS_MEASURE_BLK             0x0004
#define VMS8_BLK                    0x0010
#define VMS20_BLK                   0x0020

#define VMS20_INPUT_BLK             (VMS20_BLK | VMS_INPUT_BLK)
#define VMS20_OUTPUT_BLK            (VMS20_BLK | VMS_OUTPUT_BLK)
#define VMS8_INPUT_BLK              (VMS8_BLK | VMS_INPUT_BLK)
#define VMS8_OUTPUT_BLK             (VMS8_BLK | VMS_OUTPUT_BLK)
#define VMS8_MEASURE_BLK            (VMS8_BLK | VMS_MEASURE_BLK)

/*-------------------------------------------------------*/
/*------------------- GENERAL DEFINES -------------------*/
/*-------------------------------------------------------*/
#define VMS20_CLOCK_ONLY       0x70

#define DSP_WPM_FAIL_BNK1           0x0010
#define DSP_WPM_FAIL_BNK2           0x0008
#define DSP_LRN_FAIL_BNK1           0x0100
#define DSP_LRN_FAIL_BNK2           0x0080

#define DSP_56K_WPM_BNK1            0x0004
#define DSP_56K_WPM_BNK2            0x0002
#define DSP_56K_LRN_BNK1            0x0040
#define DSP_56K_LRN_BNK2            0x0020

#define VMS20_PATTERN_RUN_BIT       0x8000
#define VMS20_SOURCE_RUN_BIT         0x400
#define VMS20_MEASURE_RUN_BIT       0x1000

#define DSP_56K_BUSY                0x0008
#define DSP_56K_ERROR               0x0066

/*-------------------------------------------------------*/
/*------------- VMS8 PATTERN LOAD DEFINES ---------------*/
/*-------------------------------------------------------*/

#define VMS8_CPM_VETOR_SIZE       12
#define VMS8_MEASURE_VETOR_SIZE   10

#define VMS8_LUMA_GAIN_ADR        0xf
#define VMS8_CHROMA_GAIN_ADR      0xc

/*-------------------------------------------------------*/
/*----------- DSP INITIALISATION STRUCTURE --------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head ALIGN_WORD;        /* Head flag 0 for Head A 1 for Head B  */
    WORD    reg_adr ALIGN_WORD;     /* Address of the relay register data   */
    } DSP_INIT_STRCT;



/*-------------------------------------------------------*/
/*--------------- DSP HEAD REG STRUCTURE ----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;    /* Haed register address   */
    WORD    head_data ALIGN_WORD;   /* Haed register data      */
    } DSP_SET_HEAD_STRCT;



/*-------------------------------------------------------*/
/*----------- DSP 56K INPUT BLOCK LOAD STRUCT -----------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    address ALIGN_WORD;        /* Address of the block   */
    WORD    size ALIGN_WORD;           /* Number of 24 bit words */
    WORD    pointer ALIGN_WORD;        /* Dual port ram address  */
    } INP_BLK_LOAD;



/*-------------------------------------------------------*/
/*--------------- DSP HEAD REG STRUCTURE ----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;    /* Head register address   */
    WORD    map_offset ALIGN_WORD;  /* Scratch pad map offset  */
    WORD    data ALIGN_WORD;        /* Mask to clear old and set new relays */
    } SET_RELAY_STRCT;



/*-------------------------------------------------------*/
/*--------------- DSP HEAD REG STRUCTURE ----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    serial_adr ALIGN_WORD;  /* Serial bus register address   */
    WORD    map_offset ALIGN_WORD;  /* Scratch pad map offset  */
    LWORD   mask ALIGN_WORD;        /* 32-bit mask */
    LWORD   data ALIGN_WORD;        /* 32-bit data */
    } SET_LONG_DAC_STRCT;



/*-------------------------------------------------------*/
/*--------------- DSP HEAD REG STRUCTURE ----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    sup_data ALIGN_WORD;       /* mask to clear and sub register address */
    WORD    sub_map_offset ALIGN_WORD; /* Scratch pad map offset  */
    WORD    trim_data ALIGN_WORD;      /* trim data */

    } SET_SUB_DAC_STRCT;



/*-------------------------------------------------------*/
/*------------- DSP HEAD REG EXT STRUCTURE --------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;    /* Head register address   */
    WORD    data_1 ALIGN_WORD;      /* Mask to clear old and set new relays */
    WORD    data_2 ALIGN_WORD;      /* Mask to clear old and set new relays */
    WORD    data_3 ALIGN_WORD;      /* Mask to clear old and set new relays */
    WORD    map_offset ALIGN_WORD;  /* Scratch pad map offset  */
    } SET_RELAY_EXT_STRCT;



/*-------------------------------------------------------*/
/*------------- DSP HEAD REG STRUCTURE EXP with CAL -----*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;    /* Head register address   */
    WORD    data_1 ALIGN_WORD;      /* Mask toclear old and set new relays */
    WORD    data_2 ALIGN_WORD;      /* Mask toclear old and set new relays */
    WORD    data_3 ALIGN_WORD;      /* Mask toclear old and set new relays */
    WORD    map_offset ALIGN_WORD;  /* Scratch pad map offset  */
    WORD    cal_address ALIGN_WORD; /* Calibration address */
    WORD    cal_offset ALIGN_WORD;  /* Calibration offset's offset */
    } SET_RELAY_STRCT_CAL_EXP1;



/*-------------------------------------------------------*/
/*--------------- DSP HEAD REG STRUCTURE with CAL -------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;    /* Head register address   */
    WORD    map_offset ALIGN_WORD;  /* Scratch pad map offset  */
    WORD    data ALIGN_WORD;        /* Mask toclear old and set new relays */
    WORD    cal_address ALIGN_WORD; /* Calibration address */
    WORD    cal_offset ALIGN_WORD;  /* Calibration offset's offset */
    } SET_RELAY_STRCT_CAL;



/*-------------------------------------------------------*/
/*--------------- DSP FLOAT -> SMEM STRUCTURE -----------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    smem_offset ALIGN_WORD;  /* Scratch pad map offset  */
    WORD    data ALIGN_WORD;         /* address of the float data */
    } SMEM_FLOAT_STRCT;



/*-----------------------------------------------------*/
/*------- DSP INTEGER -> DAC -> SMEM STRUCTURE --------*/
/*-----------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;     /* Head register address   */
    WORD    smem_offset ALIGN_WORD;  /* Scratch pad map offset  */
    WORD    data ALIGN_WORD;         /* Data to be saved */
    } SMEM_DAC_INT_STRCT;



/*-------------------------------------------------------*/
/*--------------- DSP SET TERM TO GROUND ----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    head_adr ALIGN_WORD;    /* Head register address   */
    WORD    map_offset ALIGN_WORD;  /* Scratch pad map offset  */
    WORD    data_k26 ALIGN_WORD;    /* Mask used to close K26  */
    WORD    comode_adr ALIGN_WORD;  /* Head register address for the measure offset  */
    WORD    data_k27 ALIGN_WORD;    /* Mask used to close K27  */
    WORD    comode_off ALIGN_WORD;  /* Scratch pad offset for the measure offset  */
    WORD    cal_address ALIGN_WORD; /* Calibration address */
    WORD    cal_offset ALIGN_WORD;  /* Calibration offset's offset */
    } DSP_TERM_TO_GRND;



/*-------------------------------------------------------*/
/*--------------- VMS8 SET STATIC LUMA/CHROMA -----------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    reg_adr ALIGN_WORD;     /* Head register address   */
    WORD    data ALIGN_WORD;        /* Mask to clear old and set new relays */
                                    /* or address of the float data */
    } SET_VIDEO_GAIN;


/* New struct for luma/chroma */


typedef struct
    {
    WORD    shdw_adr ALIGN_WORD;    /* Shadow register address   */
    WORD    reg_adr ALIGN_WORD;     /* Head register address   */
    WORD    data_ptr ALIGN_WORD;    /* Address of the float data */
    } LUMA_CHROMA_STRCT;



/*-------------------------------------------------------*/
/*--------------- VMS8 WAVEFORM PAGE --------------------*/
/*-------------------------------------------------------*/

#define     MAX_PAGE_NUMBER  7      /* Maximum number of waveform pages. */
#define     VMS8_PAGE_SIZE   4096   /* Size of a VMS8 waveform page.     */
#define     TH1_WAVEFORM_MSK 3      /* Mask for muxing waveform, Test head 1 */
#define     TH2_WAVEFORM_MSK 4      /* Mask for muxing waveform, Test head 2 */

/*-------------------------------------------------------*/
/*------------ VMS CAL_EEPROM --> SCRATCH PAD MEM -------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    source_flag ALIGN_WORD;     /* Source/Measure* flag   */
    WORD    scratch_adr ALIGN_WORD;
    WORD    scratch_cnt ALIGN_WORD;
    WORD    data_prt ALIGN_WORD;
    } CAL_EEPROM_TO_SCRATCH;




/*-------------------------------------------------------*/
/*-----------      VMS NIBBLE STRUCTURE    --------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    which_nibble ALIGN_WORD;        /* LDM NIBBLE  */
    WORD    data ALIGN_WORD;          /*  data   */
    } LDM_NIBBLE_STRCT;




/*-------------------------------------------------------*/
/*--------------- VMS SOURCE CAL FACTORS ----------------*/
/*-------------------------------------------------------*/

#define     SRC_LPF_OFF         0
#define     SRC_LPF_8M          1
#define     SRC_LPF_6R5M        2
#define     SRC_LPF_2M          3
#define     SRC_LPF_1M          4

#define     SRC_GAU_OFF         0
#define     SRC_GAU_ON          1

#define     SRC_3_DB_OFF        0
#define     SRC_3_DB_ON         1

#define     SRC_IMP_50          0
#define     SRC_IMP_75          1

#define     SRC_END_SING_P      0
#define     SRC_END_SING_M      1
#define     SRC_END_BAL         2

#define     SRC_RNG_0R031       0
#define     SRC_RNG_0R062       1
#define     SRC_RNG_0R125       2
#define     SRC_RNG_0R25        3
#define     SRC_RNG_0R5         4
#define     SRC_RNG_1R0         5
#define     SRC_RNG_2R0         6
#define     SRC_RNG_4R0         7
#define     SRC_RNG_8R0         8

#define     SRC_GT_2_ON         1
#define     SRC_GT_2_OFF        0

#define     SRC_DISCONN         0
#define     SRC_CONNECT         1

#define     SRC_MIX_BUS_OFF     0
#define     SRC_MIX_BUS_ON      1
#define     SRC_MIX_BUS_SEND    2
#define     SRC_MIX_BUS_RECV    3


/*-------------------------------------------------------*/
/*--------------- VMS MEASURE CAL FACTORS ---------------*/
/*-------------------------------------------------------*/


#define     MEA_LPF_OFF         0
#define     MEA_LPF_8M          1
#define     MEA_LPF_6R5M        2
#define     MEA_LPF_2M          3
#define     MEA_LPF_1M          4

#define     MEA_IMP_50          0
#define     MEA_IMP_75          1
#define     MEA_IMP_HIZ         2

#define     MEA_END_SING_P      0
#define     MEA_END_SING_M      1
#define     MEA_END_BAL         2
#define     MEA_END_SING_P_SH   3

#define     MEA_TERM_GND        0
#define     MEA_TERM_OFST       1
#define     MEA_TERM_BAL        2

#define     MEA_RNG_0R062       0
#define     MEA_RNG_0R125       1
#define     MEA_RNG_0R25        2
#define     MEA_RNG_0R5         3
#define     MEA_RNG_1R0         4
#define     MEA_RNG_2R0         5
#define     MEA_RNG_4R0         6
#define     MEA_RNG_8R0         7
#define     MEA_RNG_16R0        8

#define     MEA_GT_2_ON         1
#define     MEA_GT_2_OFF        0

#define     MEA_GT2_ON          1
#define     MEA_GT2_OFF         0

#define     MEA_CONNECT_DUT     2
#define     MEA_CONNECT_SRC     1
#define     MEA_DISCONN         0

#define     OFFSET_REF_HRET     0
#define     OFFSET_REF_DZ       1
#define     OFFSET_REF_MEA_M    2

#ifdef _LTX_CXX
    }
#endif

#endif /* DP_DSP_REGISTERS_H  */

