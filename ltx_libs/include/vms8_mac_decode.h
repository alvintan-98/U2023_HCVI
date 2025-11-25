; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       vms8_mac_decode.h   Macro definitions for the VMS8 memory address decode.
; 
;   Revision:
;               JEC 91-OCT-16   Added SCRATCH_PAD
;               RTP 91-Jun-19   Moved VMS8_P_CAL_TAB and VMS8_END_P_CL_TB to dp_dsp_ldm_offsets.h
;               RTP 91-Mar-08   Changed the offset to the vms8 pattern cal table.
;               RTP 91-Mar-06   Changed the size of the vms8 pattern cal table to 1025.
;               RTP 91-Feb-15   Added VMS_P_CAL_TAB start of the pattern cal factors
;               SMH 27-Sept-89  Created.
; 

;       NAME                 HEX              DESCRIPTION

.define PPP_DSEL0           16#01      
.define PPP_DSEL1           16#02      
.define PPP_DSEL2           16#03      
.define TGEN_LD_EN          16#08      
.define BURST_LD_EN         16#09      
.define LOOP_LD_EN          16#0A      
.define DSP_LD_EN           16#0B      
.define CONT_LD_EN          16#0C      
.define SPAD_LD_EN          16#9A      
.define SCRATCH_PAD         16#9a  ; Duplicate definition of scratch pad memory, SPAD_LD_EN
.define EE_LD_EN            16#DA      

.define DSPBUS_LD_EN        16#11      
.define LRN1_LD_EN          16#7
.define LRN2_LD_EN          16#1
.define PHASE_LD_EN         16#12      
.define FREQ_LD_EN          16#13      
.define CHROMA_LD_EN        16#14      
.define LUMA_LD_EN          16#15      
.define MEAS_LD_EN          16#16      
.define WAVEF_LD_EN         16#17      
.define SEQ_MODE4           16#18      
.define N_C_1               16#00
.define N_C_2               16#00
.define N_C_3               16#00

.define PMBNK1              16#02
.define PMBNK2              16#04
              
.define WALKING_ONES        16#ff

; Measure control bit positions.
.define MEA_TGEN_START      16#80
.define START_BURST         16#40
.define START_LOOP          16#20
.define N_C_4               16#10
.define DSP_CEY             16#08
.define BURST_CEY           16#04
.define LOOP_CEY            16#02
.define MEA_TG_CEY          16#01


