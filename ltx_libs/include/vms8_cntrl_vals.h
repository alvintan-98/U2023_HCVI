;
;
;              Copyright 1988, LTX Corporation, Westwood, MA
;
;       vms_cntrl_vals.h    Macro definitions for the VMS8 control register values.
;
;   Revision:
;               JEC 93-Jul-20   Changed definition of PPP_PMEM_SEL from 16#000c to 16#004c
;               RTP 91-Jun-19   Moved .define VMS8_PAT_CAL_SIZE to
;                               f_seq.dir/include/dp_dsp_ldm_offsets.h
;               RTP 91-Mar-06   Change the pattern cal table size to be 1025.
;               RTP 1991-Feb-15 Added VMS8_PAT_CAL_SIZE, Size of pattern cal factor table in lwords
;               RTP 1990-Nov-26 added vms8 byte read and write enables
;               RTP 1990-Jan-23 change LOAD_MODE to 16#8000
;               SMH  02-Oct-89  Created
;

;              NAME           HEX              DESCRIPTION
;----------------------------------------------------------------------------------------
;
    ; Defines for the ADR_SEL_REG

.define     SEL_CPA_PRI     16#0029     ; Select the primary IPG
.define     SEL_CPA_SEC     16#002a     ; Select the secondary IPG
.define     SEL_CPA_PPP     16#0054     ; Give PPP access to the CPM 818's
.define     SEL_MEAS_PPP    16#0054
.define     BURST_SETUP     16#0080

    ; Defines for the BUF_SEL_REG

.define     CPA_ASEL1       16#0010
.define     CPA_ASEL2       16#0020
.define     CPA_ASEL3       16#0040
.define     CPA_ASEL4       16#0080
.define     CPA_ASEL_ALL    16#00f0
.define     DSP_ADR_EN      16#0001
.define     RUN_DEFAULT     16#0000     ; Default for run mode,
.define     SEL_WAVE_LD     16#0054

.define     VMS8_BYT_RD_EN  16#0002   ; To enable byte reads
.define     VMS8_BYT_WR_EN  16#0004   ; To enable byte writes

    ; Defines for the MEM_SEL_REG

.define     MEAS_ASEL1      16#0001
.define     MEAS_ASEL2      16#0002
.define     MEAS_ASEL_ALL   16#0003
.define     PPP_YMEM_SEL    16#0060     ; Select the Y MEM off the DSP bus, NMCO bit set
.define     PPP_XMEM_SEL    16#0054     ; Select the X MEM off the DSP bus, NMCO bit set
.define     PPP_PMEM_SEL    16#004c     ; Select the P MEM off the DSP bus, NMCO bit set
.define     NMCO_CYCLIC     16#0040     ; Set static NMCO full cycle mode

    ; Defines for the WRITE_TH

.define     THA_XFR         16#0001
.define     THB_XFR         16#0002
.define     TH_CIF_XFR      16#0004

    ; Defines for the WRITE_HOST_DSP

.define     BUS_REQUEST     16#8000
.define     BUS_GRANT       16#0000

    ; Defines for the PPP_SREAD register

.define     VMS8_RUN_BIT    16#0004     ; Pattern run bit

    ; Defines for the WRITE_ALU register

.define     ALU_NORM_MODE   16#0000     ; Set alu to f = f(a+b)

    ; Defines for the WRITE_FORCE

.define     LOAD_MODE       16#8000     ; Default force for load mode.
.define     RUN_MODE        16#7000     ; Default force for load mode.

    ; General defines.

.define     IPG_PRIMARY     16#0001     ; Primary IPG

