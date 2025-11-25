#ifndef PPS_SEQ_HW_H
#define PPS_SEQ_HW_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 *  PPS_SEQ_HW.H --  header file containing pps sequencer register
 *                      macros, bit definitions
 *
 *  Revision:
 *
 *    1998-02-18    rtp created from pvi_seq_hw.h and the design spec
 *      04/13/92    pk  sequencer memory is paged (ugh!!) - define
 *                          PPS_SEQ_MEM_HD_A_BASE_ADDR, PPS_SEQ_MEM_HD_B_BASE_ADDR
 *      08/28/91    pk  cloned from pps_sequence.h, pps.h
 */

#include "pps_pmpc_hw.h"

#ifdef OBSOLETE
typedef struct 
{
  /* Following Registers are inside of  Sequencer FPGA */
    LWORD    seq_pc     ;  /* 0x0 (0x0) Sequencer PC for Read and PC to be loaded for WR 20 lower bits  */
    LWORD    seq_tmr25  ;  /* 0x1 (0x4) Sequencer PC Timer 25 bit RD only */
    LWORD    unused0[2] ;  /* Copy of above registers */ 
    LWORD    seq_csr    ;  /* 0x4 (0x10) Sequencer CSR R/W  */
    LWORD    seq_cnt0   ;  /* 0x5 (0x14) Sequencer Counter #0 R/W 16 low bits RD only */   
    LWORD    seq_cnt1   ;  /* 0x6 (0x18) Sequencer Counter #1 R/W 16 low bits RD only */  
    LWORD    seq_tmr16  ;  /* 0x7 (0x1C) Sequencer PC Timer 16 low bits RD only */

  /* Following Registers are inside of  Decoder  FPGAs or controld by them  */

    LWORD    fault_rg   ;  /* 0x8 (0x20) WRite Fault Mask, ReaD Faults from 8 lower bits */
    LWORD    alarm_rg   ;  /* 0x9 (0x24) WRite Alarm Mask, ReaD Alarms from 8 lower bits */
    LWORD    fflag_rg   ;  /* 0xA (0x28) WRite PMaker Signals, ReaD FIFO and FPGA Flags from 8 lower bits */
    LWORD    unused1    ;  /* 0xB (0x2C) Unused */
    LWORD    fifo_dc    ;  /* 0xC (0x30) Any WRite resets FIFO, ReaD FIFO Data 32 bit */
    LWORD    hd_sel     ;  /* 0xD (0x34) WRites and ReaDs Head Select Lines 8 of 32 bit Mask = 0x1111.1111 */
    LWORD    fpga_c     ;  /* 0xE (0x38) FPGA programming Control */
    LWORD    fpga_d     ;  /* 0xF (0x3C) FPGA programming Data and Readback */
    LWORD    unused2[15];  /* Empty Space */
    LWORD    trbus_rg   ;  /* 0x1F(0x7C) Trigger Bus control Register */   

}  PPS_SEQ_RE;
#endif

#define ALTERA50V_SIZE    77655
#define ALTERA100A_SIZE  149134

/* Following are bits used for onboard FPGA programming */
/* Bit Definition for FPGA_C / Control register for programming FPGAs: for WRite */

#define INFP_CONF          0x1  /* Input FIFO  FPGA Config  */
#define SEQFP_CONF         0x2  /* Sequencer FPGA Config  */
#define INFP_CS            0x4  /* Input FIFO   FPGA CS */
#define SEQFP_CS           0x8  /* Sequencer FPGA Config */
#define PMPC_HEAD_AMP_RUN 0x40  /* All I/O RUN Line - Active "1" WAS AIO_RESET */
#define PMPC_HEAD_AMP_RESET  0  /* All I/O Reset Line */
#define FPGA_DEN          0x80  /* "1" - enales data output to program FPGA */

/* Bit Definition for  FFLAG_RG / Control register for programming FPGAs: for ReaD */

#define SEQFP_STAT         0x1  /* Sequencer FPGA Program Status */
#define SEQFP_DONE         0x2  /* Sequencer FPGA Program Done */
#define INFP_STAT          0x4  /* Input FIFO FPGA Program Status */
#define INFP_DONE          0x8  /* Input FIFO FPGA Program Done */

#define PPS_SET_HEAD_1          0x400000
#define PPS_SET_HEAD_2          0x40

#define PPS_SEQ_CTRL_RUN         0x1
#define PPS_SEQ_CTRL_ABORT       0x10000

#define PPS_SEQ_CTRL_STOP          0x080

#define PPS_SEQ_CTRL_SEQ_BUS     0x2
#define PPS_SEQ_CTRL_CPU_BUS     0x20000

#define PPS_SEQ_CTRL_LD_STRT_ADR     0x4

/* FIFO_STATUS_REGISTER */
#define PPS_DATA_FIFO_HALF           0x20
#define PPS_DATA_FIFO_FULL           0x40
#define PPS_DATA_FIFO_EMPTY          0x80

#define PPS_SEQ_STAT_RUNNING         0x1
#define PPS_SEQ_STAT_INT_BUS         0x2
#define PPS_SEQ_STAT_WAIT            0x4
#define PPS_SEQ_STAT_WT_REQUSTED     0x8
#define PPS_SEQ_STAT_HD_A           0x10
#define PPS_SEQ_STAT_HD_B           0x20
#define PPS_SEQ_STAT_FLAG         (1<<14)

#define SERIALIZER_WR_L_REG_CMD      0x41000000
#define SERIALIZER_RD_S_REG_CMD      0x81000000
#define SERIALIZER_WR_S_GBL_CMD      0x01000000
#define SERIALIZER_WR_LVL_CMD                 0

#define SERIALIZER_WR_BUSY_BIT              0X4

#define SERIALIZER_REG_SHIFT         16
#define SERIALIZER_CHAN_SHIFT        25
#define SERIALIZER_NEXT_CHAN         ( 1 << SERIALIZER_CHAN_SHIFT )

#define SERIALIZER_WAIT_COUNT         20
#define SERIALIZER_BUS                 1

#define SHORT_REG_FLAG         (1 <<  8)
#define SERIALIZER_CHAN_SHIFT         25
#define SERIALIZER_CHAN_MASK        0x1f

/* Sequencer Control / Data Register Macros */


#ifdef SIM
#define WR_SEQ_PC(_val)    phdr->rd_fpga_hw->seq_pc = _val; \
                           phdr->wr_fpga_hw->seq_pc = _val; \
                           phdr->fpga_shadow.seq_pc = _val;

#define WR_SEQ_CSR(_val)   phdr->rd_fpga_hw->seq_csr = _val; \
                           phdr->wr_fpga_hw->seq_csr = _val; \
                           phdr->fpga_shadow.seq_csr = _val;
#else
#define WR_SEQ_PC(_val)    phdr->wr_fpga_hw->seq_pc = _val; \
                           phdr->fpga_shadow.seq_pc = _val;

#define WR_SEQ_CSR(_val)   phdr->wr_fpga_hw->seq_csr = _val; \
                           phdr->fpga_shadow.seq_csr = _val;
#endif

#define SEQ_RUNNING    ( pps_hdr.rd_fpga_hw->seq_csr & PPS_SEQ_STAT_RUNNING )

#ifdef SIM
#define WR_SEQ_LOOP_CNTR() ;
#else
#define WR_SEQ_LOOP_CNTR() WR_SEQ_CSR(PPS_SEQ_CTRL_STOP);
#endif

#define RESET_MEAS_FIFO() phdr->wr_fpga_hw->fifo_dc = 1;

#ifdef SIM
#define WR_SEQ_ABORT()    WR_SEQ_CSR(PPS_SEQ_CTRL_ABORT);
#else
#define WR_SEQ_ABORT() \
    phdr->wr_fpga_hw->seq_csr = CMD_SEQ_REQ_HALT; \
    phdr->wr_fpga_hw->seq_csr = CMD_SEQ_REQ_HALT; \
    pps_hdr.wr_seq_lcl_hw->ser_reg_file = CMD_SEQ_HALT;
#endif

#ifdef SIM
#define WR_SEQ_STOP()               WR_SEQ_CSR(PPS_SEQ_CTRL_STOP);
#else
#define WR_SEQ_STOP()               WR_SEQ_CSR(PPS_SEQ_CTRL_ABORT);
#endif

#define RD_SEQ_MEAS_FIFO_STATUS()   phdr->rd_fpga_hw->fflag_rg

#ifdef SIM
#define RD_SEQ_MEAS_FIFO(val)       pps_sim_get_data_fifo()
#else
#define RD_SEQ_MEAS_FIFO(val)       {__asm__ ( "eieio" ); val = phdr->rd_fpga_hw->fifo_dc;}
                                    /* "Look-ahead" reads may, in certain cases, be generated by
                                       the PPC603e. If this read is not required, based on the
                                       outcome of a condition, the read is discarded by the PPC.
                                       The hardware sees the read signal, however, and this causes
                                       the FIFO to be out of sync with the code. Hence the assembler
                                       code to prevent the "look-ahead' read.
                                     */  
#endif

#define READ_FROM_PMPC(_set)    WR_CHAN_SET(PMPC_HD2_CABLE_LOOP, _set, PPS_PMPC_READ_ENABLE);
   
#define READ_FROM_HEAD(_set)    WR_CHAN_SET(PMPC_HD2_CABLE_LOOP, _set, PPS_HEAD_READ_ENABLE);


#ifdef SIM
#define SEND_TO_SERIALIZER(write_data) ;
#else
#define SEND_TO_SERIALIZER(write_data) \
    if ( pps_hdr.rd_fpga_hw->seq_csr & SERIALIZER_WR_BUSY_BIT ) \
        { \
        serializer_wait = SERIALIZER_WAIT_COUNT; \
        do { \
            if (!( pps_hdr.rd_fpga_hw->seq_csr & SERIALIZER_WR_BUSY_BIT )) \
                break; \
           } while ( --serializer_wait > 0); \
        } \
    pps_hdr.wr_seq_lcl_hw->ser_reg_file = write_data;

#define READ_FROM_SERIALIZER( ) \
    serializer_wait = SERIALIZER_WAIT_COUNT; \
    if ( pps_hdr.rd_fpga_hw->fflag_rg & PPS_DATA_FIFO_EMPTY ) \
        { \
        do { \
            if (!( pps_hdr.rd_fpga_hw->fflag_rg & PPS_DATA_FIFO_EMPTY )) \
                break; \
           } while ( --serializer_wait > 0); \
        }
#endif

/* Sequencer Local Regsiter Bit Definitions  */
#define PPS_SEQ_FLAG_OFF    0x0000
#define PPS_SEQ_FLAG_ON     0x0001        

/* Sequencer Local Register MACROS */
#ifdef SIM
#define WR_SEQ_EOC()      ;
#define WR_SEQ_FLAG(_val)       ;
#else
#define WR_SEQ_EOC()         ;
#define WR_SEQ_FLAG(_val)       ;
#endif  /* SIM */

#endif  /* PPS_SEQ_HW_H */
