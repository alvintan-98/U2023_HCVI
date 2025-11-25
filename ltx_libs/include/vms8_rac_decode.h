; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       vms8_rac_decode.h   Macro definitions for the VMS8 register address decode.
; 
;   Revision:
;                   JEC  91-Oct-16   Added FIRST_RAC_REG
;                   RTP  91-Jun-19  moved .define VMS8_SYNC_SHDW_REG 16#9a0000+500
;                                   and .define VMS8_FAIL_SHDW_REG 16#9a0000+500+8
;                                   to dp_dsp_ldm_offsets.h
;                   RTP  91-May-04   Changed the length of the host definitions
;                   Lynn 91-May-03   Added sync and fail control definitions
;                   RTP  91-Feb-28   Added definitions for the host interface
;                   SMH  27-Sept-89  Created.
; 

;       NAME                   HEX              DESCRIPTION
       
.define FIRST_RAC_REG         16#08

.define Reset                 16#01
.define NCMO_RESET            16#02
.define ALU_RESET             16#03
.define RUN_CLEAR             16#04
.define MEA_TGEN_CLR          16#05
.define BURST_CLR             16#06
.define DSP_56K_CLR           16#07

.define ADR_SEL_WR            16#08
.define BUF_SEL_WR            16#09
.define MEM_SEL_WR            16#0a
.define WRITE_FORCE           16#0b
.define WRITE_CHROMA          16#0c
.define WRITE_SYNC            16#0d
.define WRITE_HOST_DSP        16#0e     ;old value
.define WRITE_LUMA            16#0f

.define ADR_SEL_RD            16#08
.define BUF_SEL_RD            16#09
.define MEM_SEL_RD            16#0a
.define READ_FORCE            16#0b
.define READ_CHROMA           16#0c
.define READ_SYNC             16#0d
.define READ_HOST_DSP         16#0e     ;old value
.define READ_LUMA             16#0f

.define WRITE_TH              16#10
.define WRITE_DCNT            16#11
.define WRITE_ALU             16#12
.define PPP_DMODE_CLK         16#13
.define WAVE_PAGE_WR          16#14
.define MEA_SOFT_CLK          16#15
.define BBNK_SEL              16#16
.define NOT_USED2             16#17

.define READ_TH               16#10
.define READ_DCNT             16#11
.define READ_ALU              16#12
.define PPP_SREAD             16#13
.define READ_FAIL             16#14
.define NOT_USED3             16#15
.define NOT_USED4             16#16
.define NOT_USED5             16#17

.define SOFT_CLK1             16#18
.define SOFT_CLK2             16#19
.define SOFT_CLK3             16#1a
.define SOFT_CLK4             16#1b
.define SOFT_CLK5             16#1c
.define NOT_USED7             16#1e
.define NOT_USED8             16#1f

.define BASE_HOST_INTERFACE     16#28
.define ICR_HOST_INTERFACE      0+BASE_HOST_INTERFACE
.define CVR_HOST_INTERFACE      1+BASE_HOST_INTERFACE
.define ISR_HOST_INTERFACE      2+BASE_HOST_INTERFACE
.define IVR_HOST_INTERFACE      3+BASE_HOST_INTERFACE
.define RXH_HOST_INTERFACE      5+BASE_HOST_INTERFACE
.define TXH_HOST_INTERFACE      5+BASE_HOST_INTERFACE
.define RXM_HOST_INTERFACE      6+BASE_HOST_INTERFACE
.define TXM_HOST_INTERFACE      6+BASE_HOST_INTERFACE
.define RXL_HOST_INTERFACE      7+BASE_HOST_INTERFACE
.define TXL_HOST_INTERFACE      7+BASE_HOST_INTERFACE

.define VMS8_FAIL_REG 16#1100                 
.define VMS8_SYNC_REG 16#0d00                 

