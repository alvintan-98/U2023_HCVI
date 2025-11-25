; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       dsp_ctrl_vals.h    Macro definitions for the DSP control register values.
; 
;   Revision:
;
;    JEC 1992-Nov18  Changed all def's for compute reg to make lsm a 1. spr3509
;    JEC 1992-Sep-17 Changed def of FAIL_FLAG_MSK, deleted def of ORED_FAIL_BIT
;    JEC 1992-Sep-17 Added def of DECODER_DISABLE
;    JEC 1992-Apr-17 Added def of JITADR_STB and ENABLE_TGEN_LD
;    JEC 1992-Apr-08 Added def of RUN_STOP_FORCE
;    RTP 1990-Nov-26 added dsp byte read and write enables
;    RTP 1990-Feb-01 added source gain bit addresses
;                           added set source start adr bits
;    SMH   8-MAR-89  Updated for the learn memory load.
;    SMH  29-FEB-89  Created
; 

.define NOT_USED9             16#00
.define NOT_USED10            16#00
.define NOT_USED11            16#00
.define BYTE_EN1              16#00
.define NOT_USED12            16#00
.define BYTE_EN2              16#00
.define NOT_USED13            16#00
.define BYTE_EN3              16#00


.define MUX_OSC               16#02
.define FAIL_0                16#20
.define FAIL_1                16#21
.define FAIL_2                16#22
.define FAIL_3                16#23  
.define CLOCK_HI              16#04
.define CLOCK_LO              16#00

; Write DSP control ( WRITE_DSP_CONT ) register settings.

.define PPP_YMEM_SEL          16#0040   ; Select a Y memory destination
.define DIG_CMP_SEL           16#0006   ; To write to the digitizier compare memory
.define DIG_DSP_PM_SEL        16#0005   ; To write to the digitizier DSP 56000 program memory

.define DSP_BYT_RD_EN         16#0010   ; To enable byte reads
.define DSP_BYT_WR_EN         16#0008   ; To enable byte writes

; Write source control ( WRITE_SRC_CONT ) register settings.

.define WSRC_SEL_CPA_PPP      16#000c   ; For the CPM load
.define RUN_DEF_IPG_PRI       16#1404   ; Pattern runtime default for IPG primary.
.define RUN_DEF_IPG_SEC       16#1408   ; Pattern runtime default for IPG secondary.
.define WPM_LOAD_SRC_CTRL     16#210c   ; To Sel_CPA_Pry and DSP_Adr_En and SAdr_Count_Mux
.define DIS_TGEN_CNT_EN       16#0000   ; To disable address counter from counting
.define ENABLE_TGEN_CNT       16#1000   ; To enable address counter (Adr_Cnt_En*)
.define DIG_LRN_SRC_CTRL      16#200c   ; To write to the digitizier learn memory
.define DIG_CMP_ACCESS        16#2000   ; For the digitizier compare memory
.define DIG_DSP_PM_ACCESS     16#2000   ; For the digitizier DSP 56000 program memory
.define ENABLE_TGEN_LD        16#0200   ; Enable address load    

.define CPM_CTRL_FIFO_POP     16#2019   ; For set source start adr - ld start ad, push, pop, ld adr gen

.define DEF_WR_SRC_CTRL       16#1500   ; Default write source control
.define STEP_DEF_SRC_PRI      16#1504   ; Default write source control
.define STEP_DEF_SRC_SEC      16#1508   ; Default write source control

.define SEL_CPA_PRI           16#1404
.define SEL_CPA_SEC           16#1408
.define SEL_CPA_PPP           16#0c


; CPM Control field settings.
.define TGEN_ST_FIELDS        16#1f00   ; Fields that require a soft clock to execute
.define DIGADR_LD             16#c001   ; Enable load of the learn start address.
.define JITADR_LD             16#6001   ; Enable load of the jitter start address.
.define JITADR_CLK            16#6006   ; Clear load, clock of the jitter address.
.define WPM_LOAD_ENB          16#0001   ; Enable loadinh of the WPM address
.define SRCST                 16#0600   ; Start source TGEN
.define SRCSP                 16#0600   ; Stop source TGEN
.define JITADR_STB            16#6000   ; Strobe load of the jitter start address.


; Force register values.
.define LRN_FORCE             16#000e   ; Set force for learn memory 818s
.define CPM_DATA_FRC          16#0002   ; Force bit for the CPM data 818
.define CPM_CTRL_FRC          16#0004   ; Force bit for the CPM control 818
.define CPM_DATA_CTRL_FRC     16#0006   ; Force bit for the CPM control 818
.define DEF_FORCE             16#0000   ; Default force setting
.define RUN_DEF_FORCE         16#0030   ; Pattern runtime default force setting
.define STEP_DEF_FORCE        16#0038   ; Pattern runtime default force setting
.define RUN_STOP_FORCE        16#0080   ; Asserts run_stop bit in force reg.

; General control values
.define IPG_PRIMARY           1         ; Primary IPG 

; Jitter readdefine
.define JIT_CTRL_MASK         16#e000   ; Mask for the jitter control field

; Test head selections
.define DSP_HEAD_A_SEL        1         ; Select test head A
.define DSP_HEAD_B_SEL        2         ; Select test head B

; TGEN Load stuff
.define TGEN_LOAD_EN          16#2000   ; Load enable for the TGEN count

; General bit field defines and masks.
.define PATTERN_RUN_BIT       16#8000   ; Mask to save the pattern run bit
.define FAIL_FLAG_MSK         16#01fe   ; Mask to only the fail flags requested
.define DSP_56K_BUSY_BIT      16#8000   ; Mask to save the 56K busy bit

; DSP_COMPUT REGISTER defines.
.define COMP_IPG_PRI          16#0021   ; Listen to IPG primary
.define COMP_IPG_SEC          16#0011   ; Listen to IPG secondary
.define NO_CLOCKS             16#0031   ; No clocks
.define CON_CLOCK_ONLY        16#0071   ; Connect to IPG clock only

; SOURCE GAIN AND OFFSET DAC ADDRESSES
.define SRC_GAIN_MSBITS         16#10   ; GAIN      4 MSB's
.define SRC_GAIN_LSBITS         16#18   ;                   8 LSB's
.define SRC_OFFSET_MSBITS       16#20   ; OFFSET    4 MSB's
.define SRC_OFFSET_LSBITS       16#28   ;                   8 LSB's

; FAIL CONTROL LOGIC, also called DCNT
.define DECODER_DISABLE         16#10   ; Disable decoder on PPP addressing

