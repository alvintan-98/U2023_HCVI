#ifndef PPS_CNTRL_HW_H
#define PPS_CNTRL_HW_H

 /* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 *  PPS_CNTRL_HW.H -- header file for pps controller hardware register macros,
 *                      reister bit definitions
 *
 *  Revision:
 *
 *  01-03-12  pssm   SPR LTXun14139 - changed interrupt level references to 'TM_INT*' found at 'tm_arch.h'
 *  98-02-18  rtp    Created from pvi_cntrl_hw.h
 *
 */

#ifdef VXWORKS
#include "processorSupport.h"
#endif

/* ----- Altera FPGA Definitions ----- */
typedef enum { ALTERA_SEQUENCER = 0,
               ALTERA_SHIFT_IN  = 1 } eALTERA_ID;

/* ----- Hardware Register Address Definitions ----- */
#ifdef VXWORKS
#define BOARDBASE                   CBUS_BASE32 /* PPS Controller board  Base Address */
#else
#define BOARDBASE                   0xc2000000  /* PPS Controller board  Base Address */
#endif

#define PPS_FPGA_32BIT_BASE        (BOARDBASE+       0)
#define PPS_SEQ_LCL_BASE           (BOARDBASE+ 0x40000)
#define PPS_TRIGGER_MEM_BASE       (BOARDBASE+0x1C0000)
#define PPS_SEQ_SRAM_BASE          (BOARDBASE+0x400000)

/* CLK CONNECT_REGISTER */
#define CLK_FLG_FIELD         0x000f
#define CLK_FLAG_MASK         0xfff0

/* Controller Status Register Bit Definitions, Macros  */
#define PPS_STAT_NO_MASK            0x0000

#define PPS_STAT_PS_NOT_OK          0x0001
#define PPS_STAT_TH_PWR_OFF         0x0004
#define PPS_STAT_TH_ALARM           0x0008
#define PPS_STAT_PMPC_ALARM         0x0010
 
#define PPS_STAT_ERROR_MASK         (PPS_STAT_PS_NOT_OK | \
                                        PPS_STAT_TH_PWR_OFF)

#define PPS_STAT_HW_ALARM_MASK      (PPS_STAT_PMPC_ALARM | PPS_STAT_TH_ALARM)

#define PPS_STAT_SEQ_CELL_OVERRUN   0x0020
#define PPS_STAT_SEQ_DONE           0x2000
#define PPS_STAT_SEQ_DATA_READY     0x4000
#define PPS_STAT_SEQ_ACTIVE         0x8000

#define PPS_STAT_SEQ_MASK           (PPS_STAT_SEQ_DONE | PPS_STAT_SEQ_ACTIVE | \
                                        PPS_STAT_SEQ_DATA_READY | \
                                        PPS_STAT_SEQ_CELL_OVERRUN)

#ifdef SIM
#define WR_PPS_SEQ_CSR_REG(_val) \
    pps_hdr.fpga_shadow.seq_csr |= _val; \
    pps_hdr.fpga_shadow.seq_csr &= ~(_val<<16); \
    pps_hdr.fpga_shadow.seq_csr &= ~(_val>>16); \
    phdr->rd_fpga_hw->seq_csr = pps_hdr.fpga_shadow.seq_csr;
#else
#define WR_PPS_SEQ_CSR_REG(_val) \
    pps_hdr.fpga_shadow.seq_csr |= _val; \
    pps_hdr.fpga_shadow.seq_csr &= ~(_val<<16); \
    pps_hdr.fpga_shadow.seq_csr &= ~(_val>>16); \
    phdr->wr_fpga_hw->seq_csr = _val;
#endif

#define WR_PPS_TH_PWR(_val) \
    phdr->wr_fpga_hw->th_pwr = _val; \
    pps_hdr.fpga_shadow.th_pwr = _val;

#define WR_PPS_TH_RESET(_val) \
    phdr->wr_fpga_hw->th_reset = _val; \
    pps_hdr.cntrl_shadow.th_reset = _val;

#define WR_PPS_TH_PWR_CLR() \
    phdr->wr_fpga_hw->th_pwr_clr = 1; \
    pps_hdr.cntrl_shadow.th_pwr_clr = 1;

#define RD_PPS_STATUS_REG() \
    phdr->rd_fpga_hw->seq_csr

/* Controller Set Head Register Bit Definitions, Macros */

#define WR_PPS_PMPC_CONFIG(_val) \
    phdr->wr_fpga_hw->config_pmpc = _val; \
    pps_hdr.fpga_shadow.config_pmpc = _val;
#ifdef SIM

#define WR_CTRL_PM(_val) \
    phdr->wr_fpga_hw->fflag_rg = _val; \
    DEBUG_SHDW_(pr("SHDW_WR_EN_SEQ_CLK, ...fpga_shadow.fflag_rg is 0x%4hs\n", _val));

#else

#define WR_CTRL_PM(_val) \
    phdr->wr_fpga_hw->fflag_rg = _val;

#endif

#define FAULT_INTERPT_VECTOR (TM_INT2_VEC)
#define FAULT_INTERPT_LEVEL  (TM_INT2_LVL)
#define ALARM_INTERPT_VECTOR (TM_INT3_VEC)
#define ALARM_INTERPT_LEVEL  (TM_INT3_LVL)


#endif  /* PPS_CNTRL_HW_H */
