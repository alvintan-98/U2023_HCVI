; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       dp_fast.h    Macro definitions for the DSP Static addresses MS byte.
; 
;   Revision:
;
;      JEC   16-Sept-92   Removed unused def,  DSP_PPP_DSEL4
;      SMH   27-Sept-89   Created.
; 

.define WPM_BNK1_818_EN          16#04  ; sma_en_pal dsp_bus & PPP_DSEL1 true select ???
.define WPM_BNK2_818_EN          16#02  ; sma_en_pal dsp_bus & PPP_DSEL1 true select ???
.define LRN_BANK2_818_EN         16#03  ; Digitizier learn bank 2
.define LRN_BANK1_818_EN         16#07  ; Digitizier learn bank 1
.define DIG_CMP_818_EN           16#08  ; Digitizier compare memory 818 select.
.define DIG_PM_818_EN            16#08  ; Digitizier DSP 56000 program memory 818 select.
.define DSP_CPM_DATA_SELECT      16#09  ; sma_en_pal cpm_data control select
.define DSP_CPM_CNTR_SELECT      16#0a  ; sma_en_pal cpm_control select for CNT_LD_EN*
.define TGEN_818_ENABLE          16#0b  ; set sma select pal for STGEN_LD_EN

.define SCRATCH_PAD              16#9a  ; Scratch pad memory
