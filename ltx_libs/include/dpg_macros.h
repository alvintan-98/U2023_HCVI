; 
; 
;              Copyright 1990, LTX Corporation, Westwood, MA
; 
;       dpg_macros.h    Macro definitions for DPAG
;
;       DPG_WRITE_REG_OLD   -- write to a register on DPA board in old mode
; 
;   Revision:   
;                   Ross    19-Apr-90   Created
; 
;
                         
; DPG_WRITE_REG_OLD (reg_name, value)   .......................................
;       $1 = reg_name                                                         ;
;       $2 = value                                                            ;
;                                                                             ;
;   Write to a register on DPA board (in old mode)                            ;
;.............................................................................;
.macro DPG_WRITE_REG_OLD $2

    i_move data_fld to ix_trnsfr      \ ;  get register value in i2x 
    data   $1                           ;

    i_move  data_fld to snd_nbit      \ ; Prepare to byte load rac
    data    LS_BYTE_FIRST               ; Send LS Byte first, count down

    wait_fast                         \ ; Set rac to DPG_SMA_WORD1_REG
      x_move xi_trnsfr to send_data   \ ; 
      i_move data_fld to fseq_addr    \ ;
      data DPG_LOAD_RAC                 ;
    

    .if $2 == DPG_NO_REG_DATA
        START_FAST DPG_SRPP_ST
    .else
        i_move  data_fld to snd_nbit      \ ; Prepare to byte load rac
        data    MSB_FIRST                   ; Send MSB first, count down

        i_move data_fld to ix_trnsfr      \ ; get register data in i2x
        data   $2                           ; 
             
        wait_fast                         \ ; write DPG_SS_CLOCK_FAIL_MEM to DPG_SS_CLOCK_REG
          x_move xi_trnsfr to send_data   \ ;
          i_move data_fld to fseq_addr    \ ;
          data   DPG_WRT_OLD_REG         
    .endif

.mend

; DPG_WRITE_REG_STYA (reg_name, value)   ......................................
;       $1 = reg_name                                                         ;
;       $2 = value                                                            ;
;                                                                             ;
;   Write to a register on DPA board storing with a sr818:stya cmmd           ;
;.............................................................................;
.macro DPG_WRITE_REG_STYA $2

    i_move data_fld to ix_trnsfr      \ ;  get register value in i2x 
    data   $1                           ;

    i_move  data_fld to snd_nbit      \ ; Prepare to byte load rac
    data    LS_BYTE_FIRST               ; Send LS Byte first, count down

    wait_fast                         \ ; Set rac to DPG_SMA_WORD1_REG
      x_move xi_trnsfr to send_data   \ ; 
      i_move data_fld to fseq_addr    \ ;
      data DPG_LOAD_RAC                 ;
    

    i_move  data_fld to snd_nbit      \ ; Prepare to byte load rac
    data    MSB_FIRST                   ; Send MSB first, count down

    i_move data_fld to ix_trnsfr      \ ; get register data in i2x
    data   $2                           ; 
             
    wait_fast                         \ ; write DPG_SS_CLOCK_FAIL_MEM to DPG_SS_CLOCK_REG
      x_move xi_trnsfr to send_data   \ ;
      i_move data_fld to fseq_addr    \ ;
      data   DPG_WRT_REG_STYA         

.mend
