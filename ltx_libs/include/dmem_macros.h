; 
; 
;              Copyright 1993, LTX Corporation, Westwood, MA
; 
;       dmem_macros.h    Macro definitions for the smart sequencer.
; 
;   Revision:
;               RTP     93-Aug-12   Set the number of software refreshes = 93
;               RTP     93-Aug-11   Pass in the number of software refreshes
;                                   Add 2 seq cont's
;               RTP     93-Aug-10   Created
; 
;   MACROS
;
;           REFRESH_OFF
;           REFRESH_ON
; used in:
;           chan_states_s.asm
;           dpc_smart_tools.asm
;           dsp_cal_factors_s.asm
;           dsp_lrn_read.asm
;           vms_states_s.asm
;
;   to turn off the software refreshes,
;   go into s_seq.dir and execute the following
;
; uasm chan_states_s.asm     -debug
; uasm dpc_smart_tools.asm   -debug
; uasm dsp_cal_factors_s.asm -debug
; uasm dsp_lrn_read.asm      -debug
; uasm vms_states_s.asm      -debug
; wd ..
; make dp.seq


; -h- macro REFRESH_OFF
.macro REFRESH_OFF

    wait_fast                          \
      i_move data_fld to seq_ctrl      \ ; disable refresh counter
      data #(FAST_RUN|2)                 ; 16#000e, 2#0000000000001110

    seq cont

    seq cont

    seq cont

    seq cont                            ; wait a while...

.mend

; -h- macro REFRESH_ON   $1
;
;                        $1 == number of microseconds that refresh is off

.macro REFRESH_ON   $1

    wait_fast \
      seq cont

    wait_rcv

    seq cont

.if !DBG
    seq for                       \
      i_move data_fld to seq_chip \ ; number of microseconds that refresh is off
      data    #($1+150)/15

        wait_fast                           \
          seq     end_for                   \
          i_move  data_fld to fseq_addr     \
          data      SOFT_D_REFRESH              ; do a refresh in software
.endif

    wait_fast \
      seq cont

    seq cont

    seq cont

    i_move data_fld to seq_ctrl       \ ; enable refresh counter
      data FAST_RUN                     ; 16#000c, 2#0000000000001100

.mend

