; 
; 
;              Copyright 1988, LTX Corporation, Westwood, MA
; 
;       dsp_rac_decode.h    Macro definitions for the DSP RAC addresses MS byte.
; 
;   Revision:       
;                   JEC 91-Jun-18   Added labels for HR_DIVIDE register new to rev D
;                                      of VMS20 formatter.  This reg is at old DSP56K
;                                      Host Port address that was removed.
;                   JEC 91-Sep-27   Added FIRST_RAC_REG
;                   RTP 91-Jun-19   Added .define VMS20_FAIL_REG & .define VMS20_SYNC_REG
;                   RTP 91-May-31   Added FIFO_LD_SC definition
;                   RTP 91-May-04   Changed the length of the host definitions
;                   RTP 91-Feb-28   Added definitions for the host interface
;                   SMH
; 

.define FIRST_RAC_REG         16#08

.define NOT_USED1             16#00
.define RESET                 16#01
.define CONTROL_PIPES_CLR     16#02
.define FIFO_RESET            16#03
.define MEA_TGEN_CLR          16#04
.define TGEN_CNT_CLR          16#05
.define RUN_CLEAR             16#06
.define DSP_56K_CLR           16#07

.define WRITE_SRC_CONT        16#08
.define WRITE_SADR_CNT        16#09
.define WRITE_SYNC            16#0a
.define WRITE_HR_DIVIDER      16#0b ;new on rev D vms20
.define WRITE_DSP_CONT        16#0c
.define LTX_BUF_WR            16#0d
.define PPP_DWR               16#0e
.define PPP_DMODE_Clk         16#0f

.define READ_SRC_CONT         16#08
.define READ_SADR_CNT         16#09
.define READ_SYNC             16#0a
.define READ_HR_DIVIDER       16#0b ;new on rev D vms20
.define READ_DSP_CONT         16#0c
.define LTX_BUF_RD            16#0d
.define PPP_DRD               16#0e    
.define NOT_USED14            16#0f

.define WRITE_FORCE           16#10
.define WRITE_COMPUTE         16#11
.define NOT_USED2             16#12
.define NOT_USED3             16#13
.define WRITE_DCNT            16#14
.define HOST_WRITE            16#15
.define WRITE_TH              16#16
.define FIFO_LD_SC            16#17
.define NOT_USED4             16#17

.define READ_FORCE            16#10
.define READ_COMPUTE          16#11
.define PPP_SREAD             16#12
.define READ_FAIL             16#13
.define READ_DCNT             16#14
.define NOT_USED5             16#15
.define READ_TH               16#16
.define NOT_USED6             16#17

.define SRC_SOFT_CLOCK        16#18
.define MEA_SOFT_CLK          16#19
.define SRC_ADR_SC            16#1a
.define NOT_USED8             16#1b
.define CPA_ADR_SC            16#1c
.define CNT_PIPE_SC           16#1d
.define CNT_DATA_SC           16#1e
.define START_CLOCK           16#1f

.define VMS20_FAIL_REG        16#1400                 
.define VMS20_SYNC_REG        16#0a00                 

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

