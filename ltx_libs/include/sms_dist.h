/*
**  This source file is the property of LTX Corporation.
**    Copyright 1998, LTX Corporation, Westwood, MA.
**
** sms_dist.h
**
** Revision History:
**
** 00-04-06  pssm    SPR LTXun10380 - changed structure SMS_DIST_STATUS_BUF
** 00-03-22  bkd     Removed ALIGN_WORD usage and rearranged
**                      SMS_DIST_DATA_SPACE struct for better
**                      alignment.
** 00-01-28  pssm    SPR LTXun07345 - created struct SMS_CHANNEL_MAP and included
**                   in struct SMS_DIST_DATA_SPACE
**
*/

#ifndef SMS_DIST_H
#define SMS_DIST_H

#include "include/sms_status.h"
#include "include/tc_tm_ss.h"
#include "include/head_util.h"

#define SMS_DIST_MAX_STATES  (2000)

#define SMS_DIST_TM_EN   9

#define SMS_DIST_CR1     31
#define SMS_DIST_CR2     32 

/* #ifdef SUN_TCOS */
#define SMS_DIST_SLEEP_REG_CR1_SUN_TCOS    (WORD *)( pVmeOffset + 0xCBE002 )
#define SMS_DIST_SLEEP_REG_CR2_SUN_TCOS    (WORD *)( pVmeOffset + 0xCC0002 )
/* #else */
#define SMS_DIST_SLEEP_REG_CR1_SIM    (WORD *)0xCBE002
#define SMS_DIST_SLEEP_REG_CR2_SIM    (WORD *)0xCC0002
/* #endif */ /* SUN_TCOS */

#define S_D_MEASURE_SIDE     0x0008
#define S_D_SOURCE_SIDE      0x0000

#define S_D_MAST_SLAVE_CTR   0x0080
#define S_D_SYNC_CTR         0x0082
#define S_D_SYNC_DIV_A       0x0084
#define S_D_SYNC_DIV_B       0x0086
#define S_D_ACTION_SEL       0x0088
#define S_D_TC_ACTION_CODE   0x008A
#define S_D_INIT_PM_GATE     0x008C
#define S_D_CR1_CK1_CTR      0x0090
#define S_D_CR1_CK2_CTR      0x0092
#define S_D_CR2_CK1_CTR      0x0094
#define S_D_CR2_CK2_CTR      0x0096
#define S_D_PM_SRC_CTR       0x0098
#define S_D_LCL_SRC_CTR      0x009A
#define S_D_GBL_SRC1_CTR     0x009C
#define S_D_GBL_SRC2_CTR     0x009E
#define S_D_SYNCPORT1_SEL    0x00A0
#define S_D_SYNCPORT2_SEL    0x00A2
#define S_D_SYNCPORT3_SEL    0x00A4
#define S_D_SYNCPORT4_SEL    0x00A6
#define S_D_SYNCPORT_OFF     0x00A8
#define S_D_ACTION_FIFO_CTR  0x00AA
#define S_D_ACTION_CTR       0x00AC
#define S_D_START_ACTION_VAL 0x00AE
#define S_D_LCL_PTS_LD       0x00B0
#define S_D_LCL_PTS_mHz      0x00B2
#define S_D_LCL_PTS_Hz       0x00B4
#define S_D_LCL_PTS_kHz      0x00B6
#define S_D_LCL_PTS_MHz      0x00B8
#define S_D_LCL_PTS_GHz      0x00BA

/*
** values to set  S_D_ACTION_SEL 
*/
#define TC_ACTION            0x0     
#define TC_ACTION_PM_SYNC    0x1
#define ASYNC_ACTION         0x2
#define SYNC_ACTION          0x3

/*
** values to set  S_D_ACTION_FIFO_CTR
*/
#define CLEAR_ACTION_FIFO    0x80
#define FIFO_WCLK_ENBL       0x40
#define FIFO_WCLK_SEL_SS     0x02
#define FIFO_WCLK_SS         0x10
#define FIFO_RCLK_ENBL       0x04
#define FIFO_RCLK_SEL_SS     0x02
#define FIFO_RCLK_SS         0x01

/*
** control bits for
** S_D_ACTION_HD_SEL
*/
#define CLEAR_FOR_ACTIONS    0x80
#define ACTION_HEAD_1        0x00
#define ACTION_HEAD_2        0x01
#define NEAR_LOCK_STEP       0x02
#define TEST_TC_ACTION_FIFO  0x08

/*
** control bit for S_D_START_ACTION_REG
*/
#define START_ON_ACTION      0x1

/*
** control bits for
** S_D_PM_SRC_CTR
** S_D_LCL_SRC_CTR
** S_D_GBL_SRC1_CTR
** S_D_GBL_SRC2_CTR
*/
#define SRC_CTR_ACTION_GATE  0x80
#define SRC_CTR_PM_GATE      0x40
#define SRC_CTR_CLK_DSABL    0x04
#define SRC_CTR_CLK_ENBL     0x00

#define CR_CLK_CTR_DSABL     0x00
#define CR_CLK_CTR_ENBL      0x04

/*
** control bits for
** S_D_START_ACTION_VAL
*/
#define START_ON_ACTION_BIT  0x08

/*
** control bits for S_D_INIT_PM_GATE
*/
#define INIT_PM_GATE         0x01
#define BLOCK_PM_GATE        0x02

/*
** source values used for *SRC_CTR regs
*/
#define LCL_PTS_SOURCE       0x00
#define GBL_SOURCE1          0x01
#define GBL_SOURCE2          0x02
#define PACEMAKER_SOURCE     0x03

#define SMS_UNDEFINED_CRATE 0
#define SMS_MASTER_CRATE    1
#define SMS_SLAVE_CRATE     2


/*
** action clk
*/
#define SYNC_SEQ_START      (0x80)
#define SYNC_DIV_LOAD       (0x08)
#define SYNC_DIV_STEP_ENBL  (0x04)
#define SYNC_DIV_STEP_SEL   (0x02)
#define SYNC_DIV_STEP       (0x01)                                                                                     



typedef struct
    {
    WORD crateType;      /** crate type - SMS_UNDEFINED_CRATE/SMS_MASTER_CRATE/SMS_SLAVE_CRATE **/
    WORD boardNumber;    /** board number in a crate (0-7) **/
    } SMS_CHANNEL_MAP;


typedef struct
    {
      LWORD size;
      LWORD pad;  /** Warning: In the SUN environment, The SMS_DIST_BOARD_STATUS struct
                   **          needs to be 8-byte aligned so we will explicitly add pad
                   **          bytes after the size field to align this correctly and
                   **          make the software compatible with 68K environment.
                   **/
      SMS_DIST_BOARD_STATUS sms_dist_status;
    } SMS_DIST_STATUS_BUF;


typedef struct
    {
    LWORD size;
    BYTE  data[sizeof(DOUBLE)];
    } SMS_DIST_DATA_BUF;


typedef struct
    {
    /* DOUBLE clock_rate; */  /* actual clock rate value */
    BYTE clock_type;    /* uses SMS clock source #defines */
    } SMS_DIST_LINEINFO;


typedef struct
    {
    SMS_DIST_LINEINFO stored_line[2];
    } SMS_DIST_STATE;


/* temp struct until real one ready */
typedef struct
    {
    DOUBLE source1_freq;
    DOUBLE source2_freq;
    WORD   pm_div_src1;
    WORD   pm_div_src2;
    WORD   aws_div;
    WORD   src2_div;
    } TM_CLK_INFO;


typedef struct
    {
    DOUBLE pts_freq;                            /** Clock freq of local PTS     **/

    TM_CLK_INFO gbl_clk_src_inf;                /** info from mclk drvr on gbl src's **/

    SMS_DIST_STATUS_BUF status_buf;

    SMS_DIST_DATA_BUF data_buf;

    LWORD *buffer_pointer;                      /** set to point to data to be  **/
                                                /** sent to TC; ie: status_buf  **/
                                                /** or data_buf                 **/

    TC_TM_SS_T *ss_table_ptr;                   /** set to point to one of      **/
                                                /** 3 ptrs from the array below **/

    TC_TM_SS_T *ss_table[MAX_HEAD_NUM+1];       /** ss_table[] has 3 elements:  **/
                                                /** ptr to ss tables for        **/
                                                /** NO_HEAD(to *NULL), hd1, hd2 **/

    WORD *crate1_base;                          /** crate 1 base address        **/
    WORD *crate2_base;                          /** crate 2 base address        **/

    SMS_DIST_STATE *cur_state_ptr;              /** set to point to one of      **/
                                                /** 3 states from cut_state array below **/

    BOOL pattern_selected;                      /** tracks if pattern has been  **/
                                                /** selected                    **/

    BOOL sms_dist_hw_known;                     /** Flag indicating whether      **/
                                                /** we have recived hw info yet **/

    BOOL master_dist_bd_present;                /** is main dist board found in system? **/
    BOOL slave_dist_bd_present;                 /** is second dist board found in system? **/

    HEAD_ID_TYPE cur_head;
    HEAD_SET_TYPE assigned_heads;

    WORD pm_clk_line;                           /** pm line # going to both clock lines **/

    SMS_CHANNEL_MAP channelMap [MAX_SMS_COUNT]; /** map each channel into a crate/board **/

    SMS_DIST_LINEINFO clk_line[2];              /** clock line info             **/

    SMS_DIST_STATE cur_state[MAX_HEAD_NUM+1];   /** cur_state[] has 3 elements: **/
                                                /** SMS_DIST_STATE structs for  **/
                                                /** NO_HEAD (unused), hd1, hd2  **/
    } SMS_DIST_DATA_SPACE;


/*
** macros used to read relay info from TH BUS
*/
/*
#define SMS_DIST_TH_BUS_REG_SEL_ADDR   (0x0100)

#define SMS_DIST_REG_SEL_CLOCK_LINE    (0)          
#define SMS_DIST_REG_SEL_ENABLE_LINE   (7)
*/

#endif /** SMS_DIST_H **/
