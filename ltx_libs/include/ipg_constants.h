; 
; 
;              Copyright 1990, LTX Corporation, Westwood, MA
; 
;       vms_constants.h    Macro and constant definitions for the IGEN
; 
;   Revision:   
;                   Dan     15-Sep-91   Added constants for IPG faults
;                   Ross    06-Feb-90   Created
; 

; General defines
.define IPG_WORD8_BIT_POS  13
.define IPG_WORD12_BIT_POS 14

; Constant needed to load the fail_ctr value
.define IPG_DBG_MASK_LD_PE_CTR 0

; IPG fault values
.define IPG_NO_FAULTS      16#00
.define IPG_BAD_NUMBER     16#01
.define IPG_BAD_FAIL_SEL   16#02
.define IPG_IS_RUNNING     16#03
.define IPG_BAD_DIVIDER    16#04
.define IPG_BAD_RATE       16#05

