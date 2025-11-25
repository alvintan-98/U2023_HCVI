;
;  This header file is the property of LTX Corporation.
;
;          Copyright 1988, LTX Corporation
;
;
;
; DP_DSP_LDM_OFFSETS.H -- defines for the DSP Formatter LDM
;
; N.B.:  This file gets converted to a 'C' include file the semicolon
;        gets converted to slash astrisk contents of the line astrisk slash
;
;  Revision:
;           97-01-22    RTP HSDP added t0 cal factors for 8,7,6,5,4 dividers with vms scaler == 2
;           93-Aug-18   RTP AddedDSP56K_RANGE_INFO and DSP56K_HALF_MAX_FREQ for dsp56000
;           93-Jun-21   RTP merge 4.4.1 into 4.5
;           93-Apr-20   RTP Removed VMS_OFFSET_PGMED
;           93-Mar-26   RTP Moved all masks and bits to dp_dsp_registers.h
;           93-Mar-15   RTP Added VMS_OFFSET_PGMED
;           93-Mar-05   RTP Moved VMS_HEAD_B_FLG out of the stored state area
;           93-Mar-03   RTP SPR#3784 Moved VMS_TWO_HEAD_FLG, VMS_56K_STARTED, and
;                           VMS20_SET_COND_FIFO_FLG out of the stored state memory into permanent memory
;           93-Jan-06   RTP Moved VMS_REVISION_WORD out of the state
;           92-Dec-01   RTP Added DSP56K_CPU_INFOBTS
;           92-Nov-6    RTP COS Added defines for VMS20HR statement:
;                           'set dp vms20 head hr register <word> to <lword>'
;           92-Oct-08   JEC Changed storage for CRC from 16 bits per state to 1 bit per
;           92-Jun-18   JEC Added shadow for new VMS20 register called "HR DIVIDER"
;           92-May-04   RTP Added HD1_NON_HR_TH_BUFFER, HD2_NON_HR_TH_BUFFER, HD1_HR_TH_BUFFER, and HD2_HR_TH_BUFFER
;           92-Apr-29   RTP Added HR_CBX_REV and NON_HR_CBX_REV
;           92-Apr-23   RTP Added VMSHR_SET and VMSHS_SET options
;           92-Apr-09   RTP Combined and moved the t0 cal factors to be after the states
;           92-Mar-13   RTP Defined VMS revision bits
;           92-Mar-04 Wendy Added nibbles for Gated and Connect for status page
;           92-Feb-08   RTP Added place for T0_CALIBRATION  factors
;                           Added defines for src & meas connected
;           91-Nov-12   JEC Added LAST_LOAD_STATE_CRC to be consistant with 4.3
;           91-Nov-12   RTP Added a place for the VMS_REVISION_WORD
;           91-Oct-21   RTP Added a place for the 'for state #'
;           91-Oct-18   RTP Changed names of cal pages in SMEM
;           91-Oct-11   JEC Changed names of TH registers to make unique in 17 chars.
;           91-Sep-27   JEC Added temporary storage for relay shadows.
;           91-Sep-26   JEC Moved DSP Head Registers here from dp/include/dp_dsp_registers.h
;           91-Sep-17   RTP Reserved 512K bits for cal factors
;                           Changed heads A & B to be 1 & 2
;           91-Sep-16   JEC Removed large print from comments.
;           91-Sep-12   JEC Added STRT_VMS_STATE, IPG_CONN and DSP_ST_BUF_SIZE
;           91-Sep-5    JEC Added space in vms register shadows for unused rac addresses.
;           91-Aug-22   JEC Added constants IPG connect -- needed in DPC also.
;           91-Aug-22   RTP Added space DSP56K cal factors in a state
;           91-Aug-21   RTP Added space for head 2 VMS8 chroma cal factors
;           91-Jul-30   JEC Added shadow registers for vms8 and vms20
;           91-Jul-16   RTP Added offsets for calibration
;           91-Jun-21   RTP Added single bit VMS8_DFM_TMP
;           91-Jun-18   RTP  Created from dp/include/dp_dsp_registers.h
;

;------------------------------------------------------------------------------------
;------------------------------------------------------------------------------------

; ldm offsets start here.
; NOTE:  There has been some confusion over the terminology for the ldm in the vms8
;        ldm stands for Local Data Memory, also called Scratch Pad, Static Mem,
;        and Smem.

.define     SCRATCH_PAD     16#9A

; relays must start first at 0

;   CURRENT STATE STARTS HERE.

;-------------------------------------------------------
;------------ DSP Formatter Head Register Offsets ------
;-------------------------------------------------------
.define     STRT_VMS_STATE              0      ; Label for start of state info

;N.B.: the instruction: set dp | vms8/vms20 | <vmsid> head register <word1> to <word2> [ with mask <word3> ]
;   ( see dp/dsp/dp_dsp_general.c )
; writes to these locations:  1, 2, 3, 4, 5, 8, 16, 24, 32, 40, 48, 56, 72, 80, 88, 96, 104
; calculates the correct ldm_offset and updates it
;
.define     START_DSP_SHADOW_OFF  0
;
;   for dsp_d_m_hd_set keep the next 5 together and do not change the order or insert any new values
;                                             ldm_offset              head_adr
.define     DSP_SRC_ATTEN_REG_OFF            START_DSP_SHADOW_OFF       ; 1 Source attenuator register
.define     DSP_SRC_OUT_CONA_REG_OFF     1*8+START_DSP_SHADOW_OFF       ; 2 Source output connect register A
.define     DSP_SRC_OUT_CONB_REG_OFF     2*8+START_DSP_SHADOW_OFF       ; 3 Source output connect register B
.define     DSP_MEA_GAIN_REG_OFF         2*8+START_DSP_SHADOW_OFF       ; 3 Measure gain register
.define     DSP_MEA_INPUT_CTRL_REG_OFF   3*8+START_DSP_SHADOW_OFF       ; 4 Measure input control register
.define     DSP_MEA_CAL_REG_OFF          4*8+START_DSP_SHADOW_OFF       ; 5 Measure calibration register
.define     DSP_MEA_GENERAL_REG_OFF      4*8+START_DSP_SHADOW_OFF       ; 5 Measure miscellaneous register

;   for dsp_d_m_hd_set keep the next 7 together and do not change the order or insert any new values
.define     DSP_SRC_CTRL_REG_OFF         5*8+START_DSP_SHADOW_OFF ; 16#08  8 Source control register
.define     DSP_SRC_GAIN_ADJ_MSB_OFF     6*8+START_DSP_SHADOW_OFF ; 16#10 16 Source gain adjustment high byte
.define     DSP_SRC_GAIN_ADJ_LSB_OFF     7*8+START_DSP_SHADOW_OFF ; 16#18 24 Source gain adjustment low byte (and latch)
.define     DSP_SRC_OFFSET_ADJ_MSB_OFF   8*8+START_DSP_SHADOW_OFF ; 16#20 32 Source offset adjustment high byte
.define     DSP_SRC_OFFSET_ADJ_LSB_OFF   9*8+START_DSP_SHADOW_OFF ; 16#28 40 Source offset adjustment low byte (and latch)
.define     DSP_MEA_CTRL_REG_OFF        10*8+START_DSP_SHADOW_OFF ; 16#30 48 Measure control register
.define     DSP_FILTER_OUTPUT_SEL_OFF   11*8+START_DSP_SHADOW_OFF ; 16#38 56 Filter output selection register

;   for dsp_d_m_hd_set keep the next 6 together and do not change the order or insert any new values
.define     DSP_HEAD_A_SELECT_OFF       12*8+START_DSP_SHADOW_OFF ; 16#48 72 Test head A selection register
.define     DSP_HEAD_B_SELECT_OFF       13*8+START_DSP_SHADOW_OFF ; 16#50 80 Test head B selection register
.define     DSP_CALIB_CTRL_REG_OFF      14*8+START_DSP_SHADOW_OFF ; 16#58 88 Calibrator control register
.define     DSP_CALIB_INPUT_SEL_OFF     15*8+START_DSP_SHADOW_OFF ; 16#60 96 Calibrator input selection register
.define     DSP_GENERAL_TH_REG_OFF      16*8+START_DSP_SHADOW_OFF ; 16#68 104 General
.define     DSP_SRC_COM_MODE_OFF_OFF    17*8+START_DSP_SHADOW_OFF    ; 6 Source common mode offset
.define     DSP_MEA_COM_MODE_OFF_OFF    19*8+START_DSP_SHADOW_OFF    ; 7 Measure common mode offset
.define     S_HR_S_DACL_LIN_T           21*8+START_DSP_SHADOW_OFF ; 16#70 112 src dac latch, lin trim wr sel
.define     START_HR_24_BIT_SHADOW_OFF  22*8+START_DSP_SHADOW_OFF

;   for dsp_hd CIF keep the next 6 together and do not change the order or insert any new values
; N.B.: only 24 bits needed, but to allow a C structure to address them they are 32 bits
.define     S_HR_S_G_O_ADJ                   START_HR_24_BIT_SHADOW_OFF ; 16#88
.define     S_HR_S_DAC1_2_GOT           1*32+START_HR_24_BIT_SHADOW_OFF ; 16#90
.define     S_HR_CALDAC1_VAL            2*32+START_HR_24_BIT_SHADOW_OFF ; 16#98
.define     S_HR_CALDAC2_VAL            3*32+START_HR_24_BIT_SHADOW_OFF ; 16#a0
.define     S_HR_NULDAC_VAL             4*32+START_HR_24_BIT_SHADOW_OFF ; 16#a8
; TH_BUFFER needs 2 also
.define     S_HR_SRC_CMO_SRC            5*32+START_HR_24_BIT_SHADOW_OFF ; 16#81
.define     S_HR_MEA_OFF_SRC            6*32+START_HR_24_BIT_SHADOW_OFF ; 16#82
.define     START_HR_8_BIT_SHADOW_OFF   7*32+START_HR_24_BIT_SHADOW_OFF

.define     START_HR_8_BIT_SUB_SHADOW_OFF    START_HR_8_BIT_SHADOW_OFF

;   for dsp_hd_wr_uncal keep the next 8 together and do not change the order or insert any new values
.define     S_HR_S_DAC_LTV                  START_HR_8_BIT_SUB_SHADOW_OFF

;   for dsp_hd_wr_uncal keep the next 2 together and do not change the order or insert any new values
.define     S_ADC_CLK_DIV_LD               8*8+START_HR_8_BIT_SHADOW_OFF
.define     S_ADC_CLK_DIV_PRE              9*8+START_HR_8_BIT_SHADOW_OFF
.define     START_32_BIT_DSP_SHADOW_OFF   10*8+START_HR_8_BIT_SHADOW_OFF

;   for calibration keep from here through END_CAL_OFFSET together
;   and do not change the order or insert any new values before VMS_CAL_TBL_OFST
.define     VMS8_S_PGM_LUMA_VAL_OFF          START_32_BIT_DSP_SHADOW_OFF    ; Offset to programmed src luma value
.define     VMS8_S_PGM_CHROMA_VAL_OF    1*32+START_32_BIT_DSP_SHADOW_OFF    ; Offset to programmed src chroma value
.define     VMS8_S_PGM_OFFSET_VAL_OF    2*32+START_32_BIT_DSP_SHADOW_OFF    ; Offset to programmed src offset value
.define     VMS8_S_PGM_ALIGNMENT_VAL    3*32+START_32_BIT_DSP_SHADOW_OFF    ; Offset to programmed src alignment value
.define     VMS8_M_PGM_OFFSET_VAL_OF    4*32+START_32_BIT_DSP_SHADOW_OFF    ; Offset to programmed meas offset value

.define     DSP_NEXT_OFFSET_VAL_OFF     5*32+START_32_BIT_DSP_SHADOW_OFF

;   VMS table offsets

.define     N_OFFSET_BITS        4

.define     VMS_CAL_TBL_OFST       DSP_NEXT_OFFSET_VAL_OFF

.define     SRC_GAU_OFFSET        0*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_LPF_OFFSET        1*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_IMP_OFFSET        2*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_END_OFFSET        3*N_OFFSET_BITS+VMS_CAL_TBL_OFST

.define     SRC_CON_OFFSET        4*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_GT2_OFFSET        5*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_RNG_OFFSET        6*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_3_DB_OFFSET       SRC_RNG_OFFSET+N_OFFSET_BITS

.define     MEA_LPF_OFFSET        8*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     MEA_IMP_OFFSET        9*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     MEA_END_OFFSET       10*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     MEA_TERM_OFFSET      11*N_OFFSET_BITS+VMS_CAL_TBL_OFST

.define     MEA_CON_OFFSET       12*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     MEA_GT2_OFFSET       13*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     MEA_RNG_OFFSET       14*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     MEA_3_DB_OFFSET      MEA_RNG_OFFSET+N_OFFSET_BITS

.define     SRC_GATED_OFFSET     16*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_MIXED_BUS_OFS    17*N_OFFSET_BITS+VMS_CAL_TBL_OFST
.define     SRC_REF_OFFSET       18*N_OFFSET_BITS+VMS_CAL_TBL_OFST

.define     END_CAL_OFFSET       20*N_OFFSET_BITS+VMS_CAL_TBL_OFST
;   for calibration keep from VMS8_S_PGM_LUMA_VAL_OFF through here together
;   and do not change the order or insert any new values before VMS_CAL_TBL_OFST

.define     VMS_SRC_DIV_SHDW            ((END_CAL_OFFSET+15)&~16#f)
.define     VMS_SRC_PRE_SHDW            VMS_SRC_DIV_SHDW+8
.define     VMS_MEA_DIV_SHDW            VMS_SRC_DIV_SHDW+16
.define     VMS_MEA_PRE_SHDW            VMS_SRC_DIV_SHDW+24

.define     DSP_56K_CAL_FACT            VMS_SRC_DIV_SHDW+32

.define     DSP56K_RANGE_INFO           35*24+DSP_56K_CAL_FACT
.define     DSP56K_HALF_MAX_FREQ        36*24+DSP_56K_CAL_FACT
.define     DSP56K_CPU_INFOBTS          37*24+DSP_56K_CAL_FACT

.define     DSP_56K_VMSHR               DSP56K_CPU_INFOBTS+0

.define     DSP_56K_2_HEADS             DSP56K_CPU_INFOBTS+21
.define     DSP_56K_HEAD_B              DSP56K_CPU_INFOBTS+22
.define     DSP_56K_VMS20_FLG           DSP56K_CPU_INFOBTS+23

.define     END_DSP_56K_CALS            38*24+DSP_56K_CAL_FACT

;---------------------------------------------------------------
;----------------VMS SHADOW REGISTER DEFINITIONS ---------------
;---------------------------------------------------------------

.define     STRT_VMS_SHDW_REGS          ((END_DSP_56K_CALS+16#f)&~16#f)

.define     V8_ADDR_SEL_SHDW                 STRT_VMS_SHDW_REGS  ;RAC 16#8
.define     V8_BUFF_SEL_SHDW            1*16+STRT_VMS_SHDW_REGS  ;RAC 16#9
.define     V8_MEM_SEL_SHDW             2*16+STRT_VMS_SHDW_REGS  ;RAC 16#A
.define     V8_FORCE_SEL_SHDW           3*16+STRT_VMS_SHDW_REGS  ;RAC 16#B
.define     V8_CHROMA_SHDW              4*16+STRT_VMS_SHDW_REGS  ;RAC 16#C
.define     V8_SYNC_EN_SHDW             5*16+STRT_VMS_SHDW_REGS  ;RAC 16#D
.define     SPACE_1                     6*16+STRT_VMS_SHDW_REGS  ;Space for unused RAC 16#E
.define     V8_LUMA_SHDW                7*16+STRT_VMS_SHDW_REGS  ;RAC 16#F
.define     V8_TH_CNTL_SHDW             8*16+STRT_VMS_SHDW_REGS  ;RAC 16#10
.define     V8_FAIL_CNTL_SHDW           9*16+STRT_VMS_SHDW_REGS  ;RAC 16#11
.define     V8_ALU_CNTL_SHDW            10*16+STRT_VMS_SHDW_REGS ;RAC 16#12
.define     V8_PPP_DATA_SHDW            11*16+STRT_VMS_SHDW_REGS ;RAC 16#13
.define     V8_WAVEFRM_PG_SHDW          12*16+STRT_VMS_SHDW_REGS ;RAC 16#14

.define     IPG_CONN                    13*16+STRT_VMS_SHDW_REGS ;remember igen

;;;;NOTE: VMS20 SHADOW REGISTERS ARE ON TOP OF VMS8 SHADOW REGISTERS.  THIS
;;;;  IS OKAY -- ONLY ONE SET IS USED ON ANY BOARD.

.define     V20_SRC_CNTL_SHDW                 STRT_VMS_SHDW_REGS  ;RAC 16#8
.define     V20_SRC_ADDR_SHDW            1*16+STRT_VMS_SHDW_REGS  ;RAC 16#9
.define     V20_SYNC_EN_SHDW             2*16+STRT_VMS_SHDW_REGS  ;RAC 16#A
.define     V20_HR_DIV_SHDW              3*16+STRT_VMS_SHDW_REGS  ;RAC 16#B (rev D only)
.define     V20_DSP_CNTL_SHDW            4*16+STRT_VMS_SHDW_REGS  ;RAC 16#C
.define     SPACE_3                      5*16+STRT_VMS_SHDW_REGS  ;Space for unused RAC 16#D
.define     SPACE_4                      6*16+STRT_VMS_SHDW_REGS  ;Space for unused RAC 16#E
.define     V20_DSP_MODE_SHDW            7*16+STRT_VMS_SHDW_REGS  ;RAC 16#F
.define     V20_FORCE_SHDW               8*16+STRT_VMS_SHDW_REGS  ;RAC 16#10
.define     V20_COMPUTE_SHDW             9*16+STRT_VMS_SHDW_REGS  ;RAC 16#11
.define     SPACE_5                      10*16+STRT_VMS_SHDW_REGS  ;Space for unused RAC 16#12
.define     SPACE_6                      11*16+STRT_VMS_SHDW_REGS  ;Space for unused RAC 16#13
.define     V20_FAIL_CNTL_SHDW           12*16+STRT_VMS_SHDW_REGS  ;RAC 16#14
.define     SPACE_7                      13*16+STRT_VMS_SHDW_REGS  ;Space for unused RAC 16#15
.define     V20_TH_CNTL_SHDW             14*16+STRT_VMS_SHDW_REGS  ;RAC 16#16
;;;; END OF VMS20 SHADOW REGISTERS

.define     END_VMS_SHDW_REGS           15*16+STRT_VMS_SHDW_REGS

;   DONT MAKE ANY CHANGES TO THE SMEM ADDRESSES BEFORE THIS POINT !!!
;   DONT EVEN THINK ABOUT IT UNTIL 4.3 IS READY TO GO!

;   some bit flags
.define     STRT_VMS_BIT_FLAGS          END_VMS_SHDW_REGS


.define     END_VMS_BIT_FLAGS           STRT_VMS_BIT_FLAGS


;   stay on a WORD boundry
;   N.B.    We will clear to here on initialization!

.define     DSP_ST_BUF_SIZE          ((END_VMS_BIT_FLAGS+16+15)&~16#F)  ; Number of bits to clear on init
.define     DSP_RELAY_MAP_SIZE          DSP_ST_BUF_SIZE  ;;JEC TMP

.define     VMS20_STATE_SIZE_IN_BITS    DSP_RELAY_MAP_SIZE   ; Bits in state

;-----------------------------------------------------------------------------
;-----------------------------------------------------------------------------

;   STATE ENDS HERE

;-----------------------------------------------------------------------------
;-----------------------------------------------------------------------------

.define     VMS_TEMP_LDM_LWORD          ((DSP_RELAY_MAP_SIZE+255)&~255)

;   extra lword for padding or permanent bit flags

.define     VMS_TWO_HEAD_FLG        VMS_TEMP_LDM_LWORD+60
.define     VMS_HEAD_B_FLG          VMS_TWO_HEAD_FLG+1
.define     VMS_56K_STARTED         VMS_TEMP_LDM_LWORD+62
.define     VMS20_SET_COND_FIFO_FLG VMS_TEMP_LDM_LWORD+63

.define     VMS_REVISION_WORD       VMS_TEMP_LDM_LWORD+64    ; set during boot

;  VMS revision bits
;  N.B.:  MUST be duplicated in include/vms_pwrup_structs.h
;   MSB first


.define  HD2_NON_HR_TH_BUFFER   11
.define  HD1_NON_HR_TH_BUFFER   12
.define     NON_HR_CBX_REV      13
.define     NON_HR_CIF_REV      14
.define     NON_HR_FMTR_REV     15


.define  VMS20_FMTR_FLAG        18
.define  VMS8_FMTR_FLAG         19
.define  HD2_PWR_OK             20
.define  HD1_PWR_OK             21
.define     VMSHS_SET           22
.define     VMSHR_SET           23
.define     VMS_ACTIVE          24
.define  HD2_HR_TH_BUFFER       25
.define  HD1_HR_TH_BUFFER       26
.define         HR_CBX_REV      27
.define         HR_CIF_REV      28
.define         HR_FMTR_REV     29
.define       DMEM_FMTR_REV     30
.define       BYTE_FMTR_REV     31

.define  VMS_CONN_BIT           1
.define  VMS_SRC_BIT            2
.define  VMS_MEA_BIT            4

.define     VMS_LDM_PAGE_0_END      VMS_REVISION_WORD+32





;------------------------------------------------------------------------------
;------------------------------------------------------------------------------

; DMEM PAGES.  DMEM ASLO CALLED LSM, LOCAL STATE MEMEORY.

;------------------------------------------------------------------------------
;------------------------------------------------------------------------------

;-----------------------------------------------------
;--------------- LDDM VMS STATE PAGE ADDRESSES -------
;-----------------------------------------------------

.define     STRT_LDDM_STATE_        0

.define     STRT_1_LDDM_STAT        STRT_LDDM_STATE_
.define     STRT_2_LDDM_STAT        ((VMS20_STATE_SIZE_IN_BITS+16#3ff)>>10)*128+STRT_LDDM_STATE_

.define     END_LDDM_STATE_P        ((VMS20_STATE_SIZE_IN_BITS+16#3ff)>>10)*230+STRT_LDDM_STATE_

;------------------------------------------------------------------------------
;--------------- LDDM VMS SRC/MEAS HEAD 1 & 2 CAL FACTOR PAGE ADDRESSES -------
;------------------------------------------------------------------------------

.define     T0_CALIBRATION          END_LDDM_STATE_P
.define     END_T0_CALIBRATI     40+T0_CALIBRATION

.define     STRT_1_LDDM_CAL_        ((END_T0_CALIBRATI+16#3f)&~16#3f)

.define     SRC_DC_CAL_P_O_1        STRT_1_LDDM_CAL_
.define     MEA_DC_CAL_P_O_1     40+SRC_DC_CAL_P_O_1
.define     MEA_CM_CAL_P_O_1     45+MEA_DC_CAL_P_O_1
.define     SRC_AC_F_CAL_F_1      2+MEA_CM_CAL_P_O_1
.define     SRC_AC_GAUS_CA_1     20+SRC_AC_F_CAL_F_1
.define     AC_SLOW_CAL_FR_1     16+SRC_AC_GAUS_CA_1
.define     INV_DELTA_FREQ_1      1+AC_SLOW_CAL_FR_1
.define     SRC_AC_SLOW_CA_1      1+INV_DELTA_FREQ_1
.define     MEA_AC_FILT_CA_1     54+SRC_AC_SLOW_CA_1
.define     MEA_AC_SLOW_CA_1     20+MEA_AC_FILT_CA_1
.define     MISCELLANEOUS_1     243+MEA_AC_SLOW_CA_1
.define     END_1_LDDM_CAL_P      1+MISCELLANEOUS_1

.define     STRT_2_LDDM_CAL_        ((END_1_LDDM_CAL_P+511)&~511)

.define     SRC_DC_CAL_P_O_2    SRC_DC_CAL_P_O_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     MEA_DC_CAL_P_O_2    MEA_DC_CAL_P_O_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     MEA_CM_CAL_P_O_2    MEA_CM_CAL_P_O_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     SRC_AC_F_CAL_F_2    SRC_AC_F_CAL_F_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     SRC_AC_GAUS_CA_2    SRC_AC_GAUS_CA_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     AC_SLOW_CAL_FR_2    AC_SLOW_CAL_FR_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     INV_DELTA_FREQ_2    INV_DELTA_FREQ_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     SRC_AC_SLOW_CA_2    SRC_AC_SLOW_CA_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     MEA_AC_FILT_CA_2    MEA_AC_FILT_CA_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     MEA_AC_SLOW_CA_2    MEA_AC_SLOW_CA_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     MISCELLANEOUS_2      MISCELLANEOUS_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     END_2_LDDM_CAL_P    END_1_LDDM_CAL_P+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_

.define     SIZ_DC_CAL_PAG_N        SRC_DC_CAL_P_O_2-SRC_DC_CAL_P_O_1


;-----------------------------------------------------------------------------------
;--------------- LDDM VMSHR SRC/MEAS HEAD 1 & 2 DC CAL FACTOR PAGE ADDRESSES -------
;-----------------------------------------------------------------------------------

.define     HR_S_DC_CAL_GAIN1        STRT_1_LDDM_CAL_
.define     HR_M_DC_CAL_GAIN1      5+HR_S_DC_CAL_GAIN1
.define     HR_M_DC_CALOF_AD1     20+HR_M_DC_CAL_GAIN1
.define     HR_M_AC_CAL_END_1     20+HR_M_DC_CALOF_AD1

.define     HR_S_DC_CAL_GAIN2    HR_S_DC_CAL_GAIN1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     HR_M_DC_CAL_GAIN2    HR_M_DC_CAL_GAIN1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     HR_M_DC_CALOF_AD2    HR_M_DC_CALOF_AD1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_
.define     HR_M_AC_CAL_END_2    HR_M_AC_CAL_END_1+STRT_2_LDDM_CAL_-STRT_1_LDDM_CAL_


.define     END_LDDM_CAL_PAG        END_2_LDDM_CAL_P

.define     LAST_LDDM_PAG_4M        16#3FFFFF>>10

.define     FRST_LDDM_PAG_1M        16#F00000>>10

;------------------------------------------------------------------------------------

; ------------ END OF DMEM DECLARATIONS HERE ----------------------------------------

;------------------------------------------------------------------------------------


;------------------------------------------------------------------------------------

; ------------ ADDITIONAL LDM OFFSETS START HERE ------------------------------------

;------------------------------------------------------------------------------------


;---------------------------------------------------------
;---------------- VMS STORED STATE CRC LOCATIONS ---------
;---------------------------------------------------------

.define     STRT_STATE_CRC_A        ((VMS_LDM_PAGE_0_END+16#1FF)&~16#1FF)
.define     LAST_LOAD_STATE_CRC     101+STRT_STATE_CRC_A ; Used for debug purposes
.define     END_STATE_CRC_AD        230+STRT_STATE_CRC_A


;--------------------------------------------
;----------- VMSHR MISC CAL FACTORS ---------
;--------------------------------------------

.define     VMSHR_MISC_CAL_H1       ((END_STATE_CRC_AD+16#3FF)&~16#3FF)
.define     VMSHR_MISC_CAL_H2       ((VMSHR_MISC_CAL_H1+800+16#3FF)&~16#3FF)
.define     END_VMS_MISC_CALS       ((VMSHR_MISC_CAL_H2+800+16#3FF)&~16#3FF)

;---------------------------------------------------------
;----------- THE ABSOLUTE END OF vms20 USED LDM ----------
;-------------- EXCLUDING TEMPORARY LOCATIONS ------------
;---------------------------------------------------------

.define     END_VMS20_SAVED_LDM     END_VMS_MISC_CALS

; VMS ldm miscelaneous cal factor offsets from VMSHR_MISC_CAL_H1 or VMSHR_MISC_CAL_H2

.define     CAL_FILE_ID             16#000      ; 2     bytes
.define     EEPROM_COUNT            16#010      ; 2
.define     CAL_DATE_TIME           16#020      ; 4
.define     CAL_TEMPERATURE         16#040      ; 2
.define     FORMATTER_SER_NUM       16#050      ; 10
.define     CIF_SER_NUM             16#0A0      ; 10
.define     TH_BUFFER_SER_NUM       16#0F0      ; 10
.define     VMS_MAX_FREQ            16#140      ; 4


; VMSHR ldm miscelaneous cal factor offsets

.define     VMSHR_CAL_REF_1         16#160      ; 4
.define     VMSHR_CAL_REF_2         16#180      ; 4
.define     VMSHR_CALP_ZERO         16#1A0      ; 4
.define     VMSHR_CAL_REF_DIF       16#1C0      ; 4
.define     SRC_CM_OFF_GAIN         16#1E0      ; 4
.define     SRC_CM_OFF_OFF          16#200      ; 12
.define     MEA_OFFSET_GAIN         16#260      ; 8
.define     LAST_VMSHR_MISC_C       16#2A0      ; 8

; VMSHS ldm miscelaneous cal factor offsets

.define     SRC_CM_DC_CAL_G_O       16#160      ; 24    [ 2 ] [ 3 ]    GT2, CONN
.define     SRC_AC_FILT_CALS        16#220      ; 2
.define     SRC_AC_GAUS_CALS        16#230      ; 2
.define     AC_SLOW_CAL_CALS        16#240      ; 2
.define     MEAS_AC_FILT_CALS       16#250      ; 2
.define     SRC_FILT_DELAY          16#260      ; 10    [ 5 ]
.define     SRC_GAUS_DELAY          16#2B0      ; 2
.define     MEAS_FILT_DELAY         16#2C0      ; 10    [ 5 ]
.define     LAST_VMSHS_MISC_C       16#310
;------------------------------------------------------------------------------
;------------------------------------------------------------------------------

;--------------------------------------------------------
;---------------- VMS8_HEAD_1_PATTERN_CAL_FACTORS -------
;--------------------------------------------------------

.define     VMS8_PAT_CAL_SIZE   1025    ; Size of pattern cal factor table in lwords

.define     VMS8_P_CAL_TAB              ((END_VMS_MISC_CALS+16#3FF)&~16#3FF)

.define     VMS8_P_CAL_TAB_1            VMS8_P_CAL_TAB
.define     VMS8_P_CAL_T1_END           VMS8_PAT_CAL_SIZE*32+VMS8_P_CAL_TAB_1


;--------------------------------------------------------
;---------------- VMS8_HEAD_2_PATTERN_CAL_FACTORS -------
;--------------------------------------------------------

.define     VMS8_P_CAL_TAB_2            ((VMS8_P_CAL_T1_END+16#3FF)&~16#3FF)
.define     VMS8_P_CAL_T2_END           VMS8_PAT_CAL_SIZE*32+VMS8_P_CAL_TAB_2

.define     VMS_END_P_CL_TB             VMS8_P_CAL_T2_END


;--------------------------------------------------------
;----------- THE ABSOLUTE END OF vms8 USED LDM ----------
;------------- EXCLUDING TEMPORARY LOCATIONS ------------
;--------------------------------------------------------

.define     END_VMS8_SAVED_LDM      VMS_END_P_CL_TB

;------------------------------------------------------------------------------
;------------------------------------------------------------------------------
;------------------ STATIC MEMORY NOT PAGE 0 ----------------------------------
;------------------------------------------------------------------------------
;------------------------------------------------------------------------------

;---------------------------------------------------------------------------------
;---------------- VMS TEMPORARY LOCATIONS FOR PAGE NUMBERS WHILE LOADING ---------
;---------------- VMS TEMPORARY LOCATIONS FOR DATA OFFSETS WHILE LOADING ---------
;---------------------------------------------------------------------------------

.define     STRT_CAL_LD_ADDR        ((VMS_END_P_CL_TB+16#FF)&~16#FF)

.define     STRT_CAL_LD_OFFS         8*16+STRT_CAL_LD_ADDR

.define     END_CAL_LD_ADDR         16*16+STRT_CAL_LD_ADDR

;------------------------------------------------------
;----------- INTERMEDIATE RELAY SHADOW VALUES ---------
;------------------------------------------------------

.define     INTERMEDIATE_RBUF       ((END_CAL_LD_ADDR+16#FF)&~16#FF)

.define     END_INTERMEDIATE_RBUF   INTERMEDIATE_RBUF+START_32_BIT_DSP_SHADOW_OFF-START_DSP_SHADOW_OFF


;---------------------------------------------------------
;----------- TEMPORARY STORAGE FOR RELAY SHADOWS ---------
;---------------------------------------------------------

.define     STRT_RELAY_BUF          ((END_INTERMEDIATE_RBUF+16#1FF)&~16#1FF)

.define     END_RELAY_BUF           STRT_RELAY_BUF+START_32_BIT_DSP_SHADOW_OFF-START_DSP_SHADOW_OFF


;--------------------------------------------------------
;---------------- VMS_FOR_STATE_ADR_TEMP_AREA -----------
;--------------------------------------------------------
;-------- MUST START AT SAME OFFSET AS MAIN STATE -------
;---------------- MUST BE SAME SIZE AS MAIN STATE -------
;------- MUST BE A DIFFERENT PAGE FROM MAIN STATE -------
;--------------------------------------------------------

.define     VMS_FOR_STATE_ADR            (((END_RELAY_BUF+16#FFFF)&~16#FFFF)+(STRT_VMS_STATE&16#FFFF))
.define     VMS_FOR_STATE_END            VMS_FOR_STATE_ADR+DSP_ST_BUF_SIZE-STRT_VMS_STATE


;------------------------------------
;---------------- CONSTANTS ---------
;------------------------------------

.define     ONE_X_2_XX_30        1073741824
.define     SQRT_2_X_2_XX_30     1518500250

.define     VMS8_IPG_RUNNING     1
.define     VMS8_RUNNING         2


; -------------------------------------------------------
; ----------- DSP Formatter Head Register Addresses ----
; -------------------------------------------------------


.define     V_SRC_ATTEN_REG             1     ; Source attenuator register
.define     V_SRC_OUT_CONA_REG          2     ; Source output connect register A
.define     V_SRC_OUT_CONB_REG          3     ; Source output connect register B
.define     V_MEA_GAIN_REG              3     ; Measure gain register
.define     V_MEA_INPUT_CTRL_REG        4     ; Measure input control register
.define     V_MEA_CAL_REG               5     ; Measure calibration register
.define     V_MEA_GENERAL_REG           5     ; Measure miscellaneous register
.define     V_SRC_COM_MODE_OFF          6     ; Source common mode offset
.define     V_MEA_COM_MODE_OFF          7     ; Measure common mode offset

.define     V_SRC_CTRL_REG              8     ; Source control register
.define     V_SRC_GAIN_ADJ_MSB      16#10     ; Source gain adjustment high byte
.define     V_SRC_GAIN_ADJ_LSB      16#18     ; Source gain adjustment low byte (and latch)
.define     V_SRC_OFF_ADJ_MSB       16#20     ; Source offset adjustment high byte
.define     V_SRC_OFF_ADJ_LSB       16#28     ; Source offset adjustment low byte (and latch)
.define     V_MEA_CTRL_REG          16#30     ; Measure control register
.define     V_FILTER_OUTPUT_SEL     16#38     ; Filter output selection register
.define     V_HEAD_A_SELECT         16#48     ; Test head A selection register
.define     V_HEAD_B_SELECT         16#50     ; Test head B selection register
.define     V_CALIB_CTRL_REG        16#58     ; Calibrator control register
.define     V_CALIB_INPUT_SEL       16#60     ; Calibrator input selection register
.define     V_GENERAL_TH_REG        16#68     ; Spare


; -------------------------------------------------------
; ---------- VMSHR Formatter Head Register Addresses ----
; -------------------------------------------------------

; ---- VMSHR_TH_BUFFER REGISTER_FUNCTION ADDRESSES ----

.define     V_HR_S_ATN_CON_RG           1
.define     V_HR_S_OFF_CAL_RG           2
.define     V_HR_M_GAIN_CON_R           3
.define     V_HR_M_CAL_CON_RG           4
.define     V_HR_CAL_CONN_REG           5

.define     V_HR_SRC_CMO_SRC        16#81
.define     V_HR_MEA_OFF_SRC        16#82

; ---- TH_BUFFER REGISTER SHADOW ADDRESSES ----

.define     S_HR_S_ATN_CON_RG           START_DSP_SHADOW_OFF
.define     S_HR_S_OFF_CAL_RG       1*8+START_DSP_SHADOW_OFF
.define     S_HR_M_GAIN_CON_R       2*8+START_DSP_SHADOW_OFF
.define     S_HR_M_CAL_CON_RG       3*8+START_DSP_SHADOW_OFF
.define     S_HR_CAL_CONN_REG       4*8+START_DSP_SHADOW_OFF


; ---- CIF REGISTER_FUNCTION ADDRESSES ----

.define     V_HR_S_DAC_SW_MDS       16#08
.define     V_HR_S_A_LPF_FREQ       16#10
.define     V_HR_S_A_FIL_MOD        16#18
.define     V_HR_HD_A_CONN          16#20
.define     V_HR_HD_B_CONN          16#28
.define     V_HR_CAL_S_DVM_CO       16#30
.define     V_HR_M_A_LPF_FREQ       16#38
.define     V_HR_M_A_FIL_MOD        16#48
.define     V_HR_NUL_AMP_MODE       16#50
.define     V_HR_DIG_FIL_MODE       16#58
.define     V_HR_TEST_BUS_CON       16#60
.define     V_HR_HEAD_SH_MODE       16#68
.define     V_HR_S_DACL_LIN_T       16#70
.define     V_HR_S_DAC_LTV          16#78
.define     V_HR_S_G_O_VAL          16#88
.define     V_HR_S_DAC_DIFF_GO      16#90
.define     V_HR_CALDAC1_VAL        16#98
.define     V_HR_CALDAC2_VAL        16#A0
.define     V_HR_NULDAC_VAL         16#A8
                            
.define     V_HR_DIG_FILTER_A       16#B0
.define     V_HR_DIG_FILTER_B       16#B8

; ---- CIF REGISTER SHADOW ADDRESSES ----

.define     S_HR_S_DAC_SW_MDS            5*8+START_DSP_SHADOW_OFF;    16#08
.define     S_HR_S_A_LPF_FREQ            6*8+START_DSP_SHADOW_OFF;    16#10
.define     S_HR_S_A_FIL_MOD             7*8+START_DSP_SHADOW_OFF;    16#18
.define     S_HR_HD_A_CONN               8*8+START_DSP_SHADOW_OFF;    16#20
.define     S_HR_HD_B_CONN               9*8+START_DSP_SHADOW_OFF;    16#28
.define     S_HR_CAL_S_DVM_CO           10*8+START_DSP_SHADOW_OFF;    16#30
.define     S_HR_M_A_LPF_FREQ           11*8+START_DSP_SHADOW_OFF;    16#38
.define     S_HR_M_A_FIL_MOD            12*8+START_DSP_SHADOW_OFF;    16#48
.define     S_HR_NUL_AMP_MODE           13*8+START_DSP_SHADOW_OFF;    16#50
.define     S_HR_DIG_FIL_MODE           14*8+START_DSP_SHADOW_OFF;    16#58
.define     S_HR_TEST_BUS_CON           15*8+START_DSP_SHADOW_OFF;    16#60
.define     S_HR_HEAD_SH_MODE           16*8+START_DSP_SHADOW_OFF;    16#68

.define     S_HR_DIG_FILTER_A       VMS_TEMP_LDM_LWORD
.define     S_HR_DIG_FILTER_B       VMS_TEMP_LDM_LWORD

.define     V_ADC_CLK_DIV_PRE       16#F801
.define     V_ADC_CLK_DIV_LD        16#F804

