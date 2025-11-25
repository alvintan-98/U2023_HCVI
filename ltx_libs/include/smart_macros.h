; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       smart_macros.h    Macro definitions for the smart sequencer.
; 
;   Revision:
;               JEZ      7-Feb-90   Added EXT_CMD... macros
;               Ross     5-Feb-90   Added INIT_SETUP, called at beginning of first SMART  sequence
;               JEZ     18-May-89   Created
; 
;   MACROS(in alphabetical order):
;
;           EXT_CMD_NULL        -- Clear static xcmd bits for PPF A
;           EXT_CMD_PPF_A       -- Set static xcmd bits for PPF A
;           EXT_CMD_PPF_B       -- Set static xcmd bits for PPF B
;           EXT_CMD_PPF_AB      -- Set static xcmd bits for PPF AB
;           INIT_SETUP          -- Set up dpr and page (used at beginng of sequence)
;           START_FAST          -- Call a fast sequence
;

.macro START_FAST $1
    ;   $1 = FAST SEQUENCE

    wait_fast                         \ ; Wait for the fast sequencer to finish
      i_move  data_fld to fseq_addr   \ ; xfer fast seq to fseq_addr
      data    $1                        ; Fast sequence

.mend

.macro EXT_CMD_PPF_A 
    ;   NO PARMETERS

    i_move    data_fld to ppp_xcmd      ; Set static xcmd bits for PPF A
    data      DP_XCMD_CHANA  

.mend

.macro EXT_CMD_PPF_B
    ;   NO PARMETERS

    i_move    data_fld to ppp_xcmd      ; Set static xcmd bits for PPF B
    data      DP_XCMD_CHANB  

.mend


.macro EXT_CMD_PPF_AB
    ;   NO PARMETERS

    i_move    data_fld to ppp_xcmd      ; Set static xcmd bits for PPF AB
    data      DP_XCMD_CHANAB  

.mend

.macro EXT_CMD_NULL 
    ;   NO PARMETERS

    i_move    data_fld to ppp_xcmd      ; Clear static xcmd bits  
    data      DP_XCMD_CHAN  

.mend


.macro INIT_SETUP                       ; Initial setup at beginning of every C --> SMART call

    i_move  alu_chip to dpr_page      \ ; Load the current buffer page number
    alu     move r29 ybus               ; Output the page buffer

    dpr_load                          \ ; Load the parameter address from the IDATA bus
    i_move  proc_cmd  to i_nop          ; Move the parameter address onto the bus

.mend

