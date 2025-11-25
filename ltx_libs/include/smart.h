; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       smart.h    Macro definitions for the smart sequencer.
; 
;   Revision:   
;                   SMH     
;       04/27/89    DST     Created new section for reserved ALU
;                             register definitions
;       05/16/89    DST     Added DISABLE_CLR_FIFO
;       05/25/89    DST     Deleted DISABLE_CLR_FIFO
;                           Changed FAST_HOLD & FAST_RUN to 
;                             include DISABLE_CLR_FIFO function (bit2 set)
;                           Added LOG_CLR = 0x00
;       07/10/89    DST     Added LS_BYTE_FIRST
;       03/22/91    Dan     Added TM_WORD, TM_SET, & TM_LIST for data types
;       03/29/91    Dan     Added DP_MAX_CHAN = 144
;       02/22/94    pk      increase DP_MAX_CHAN from 144 -> 160
;       02/22/94    pk      set DP_MAX_CHAN back to from 144  - changing it will force
;                               a recompile of any test program with patterns
;       03/14/94    JEC     Replaced : with ; so file would assemble.
;

; General defines

.define MSB_FIRST      16#0f      ; MSB first and count down from bit 15
.define MS_BYTE_FIRST  1          ; Send the most significant byte first
.define LS_BYTE_FIRST  0          ; Send the least significant byte first
.define DEF_XFER       16#0000    ; Default transfer control value
.define COUNT_UP       16#10      ; Fast send/receive shift direction up
.define CNT_UP         16#10      ; Fast send/receive shift direction up
.define CNT_DN         16#00      ; Fast send/receive shift direction down
.define COUNT_DOWN     16#00      ; Fast send/receive shift direction down
.define BIT_15         16#0f      ; Bit position 15
.define BIT_14         16#0e      ; Bit position 14
.define BIT_13         16#0d      ; Bit position 13
.define BIT_12         16#0c      ; Bit position 12
.define BIT_11         16#0b      ; Bit position 11
.define BIT_10         16#0a      ; Bit position 10
.define BIT_9          16#09      ; Bit position 9
.define BIT_8          16#08      ; Bit position 8
.define BIT_7          16#07      ; Bit position 7
.define BIT_6          16#06      ; Bit position 6
.define BIT_5          16#05      ; Bit position 5
.define BIT_4          16#04      ; Bit position 4
.define BIT_3          16#03      ; Bit position 3
.define BIT_2          16#02      ; Bit position 2
.define BIT_1          16#01      ; Bit position 1
.define BIT_0          16#00      ; Bit position 0
.define CNT_DN_16      16#0f      ; Count down from the MSB

; DP defines

.define DP_MAX_CHAN    144       ; Maximum number of digital pins

; DPC_MEMBER

.define WORD_ROUND_UP 15
.define BYTE_ROUND     7
.define CNT_UP_16     31
.define DPR_PAGE_0     0
.define DPR_PAGE_1     1
.define REPEAT         6

; DPC_BREAK

.define BREAK_BUFF_ADDR   16#fe ; Break flag address
.define BREAK_BUFF   0         ; Break buffer address
.define BREAK_PAGE_1 1         ; Break buffer page number 1
.define BREAK_PAGE   0         ; Break buffer page number 0
.define SND_B_OFF    72        ; Location of the send nbi
.define BRK_OFF      10        ; Offset to the registers to be restored from DPR
.define ICMD_XFER    16#2000   ; Transfer control to read from the I destination reg's
.define XCMD_XFER    16#1000   ; Transfer control to read from the X destination reg's

; DPC_LOADING

.define FAST_BUFF    16#5004   ; Break buffer address
.define FAST_CS0     16#10     ; Load word 0 (W0) of fast sequence program memory
.define FAST_CS1     16#20     ; Load word 1 (W1) of fast sequence program memory
.define FAST_CS2     16#40     ; Load word 2 (W2) of fast sequence program memory
.define FAST_HOLD    16#84     ; Hold the fast sequencer address - Load Mode, Keep Log fifo
.define FAST_RUN     16#0C     ; Put the fast sequencer in RUN mode, Keep log fifo 
.define LOG_CLR      16#00     ; Clear the log fifo & counter

; DPC_mem_PRIM

.define REG_818L    16#0020

; DPC PRIMITIVES

.define CHAN_A       1         ; DP channel A only 
.define CHAN_B       2         ; DP channel B only 
.define CHAN_AB      4         ; DP channel A and B


; Reserved ALU register defines

.define DPR_PAGE    16#1D   ; R29 = RAM_REG address 16#1D

; Floating point and double precision defines.
.define FLT_EXP_BIAS  127
.define DBL_EXP_BIAS  1023

; DPC EXTENDED COMMAND BITS 

.define DP_XCMD_CHAN            16#0000
.define DP_XCMD_CHANA           16#0200
.define DP_XCMD_CHANB           16#0100
.define DP_XCMD_CHANAB          16#0300

; TM data types: Copied from dp/include/tm_data_types.h

.define TM_WORD    16#01
.define TM_SET     16#07
.define TM_LIST    16#08

