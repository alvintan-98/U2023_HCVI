/*
 *             Copyright 1985, 1988 LTX Corporation, Westwood, MA
 */
/*
 * busses.h  -  include file defining the needed addresses
 *              for LBUS, EBUS, CBUS in the TC
 *                  
 *          NO STRUCTURES DEFINED HERE BECAUSE IT IS TO
 *              BE INCLUDED IN ASSEMBLY FILES TOO
 *
 *  Revision History:
 *  
 *  11-14-91    FLB     Added multiple inclusion protection.
 *  03-09-90    FLB     Added BIDIR_ALL_LISTEN and BIDIR_ALL_TALK definitions for
 *                          talking to the CC_PM_CLK_DIR register of crate controllers.
 *  07-13-89    FLB     Added CRATE_MAX_TM_CNT to help with data allocations.
 */
#ifndef BUSSES_H
#define BUSSES_H

#define CRATE_MAX_TM_CNT    16

/* CONSTANTS USED IN TM ADDRESS GENERATION
 */
#define CC_NO_SHIFT         13
#define TM_NO_SHIFT          9

/* LBIF status register bits.
 */
#define LBIF_STS_EE_DATA    0x0001
#define LBIF_STS_DMA_DONE   0x0002
#define LBIF_STS_DMA_ERR    0x0004
#define LBIF_STS_DMA_VEC    0x0008
#define LBIF_STS_TM_INT     0x0010
#define LBIF_STS_TM_NMI     0x0020
#define LBIF_STS_EBUS_TOUT  0x0040
#define LBIF_STS_ARB_ERR    0x0080

/* CRATE CONTROLLER ADDRESSES : WRITES then READS
 */
#define CC_RLY_REG          0x00
#define CC_SLEEP_REG        0x02
#define CC_MULTICAST        0x04
#define CC_PM_CLK_DIR       0x06
#define CC_CBUS_CHECK       0x08
#define CC_EEP_ENA_CLK      0x0A
#define CC_EEP_WDATA        0x0C
#define CC_PWRUP_INT_CLR    0x0E

#define CC_VECTOR_READ      0x00
#define CC_CBUS_CK_LTCH     0x08
#define CC_CHECK_CTRL       0x0A
#define CC_EEP_RDATA        0x0C
#define CC_PWRUP_INT_STS    0x0E

/* DMA offsets
 */
#define TC_DMA_ADDR         0x00
#define TC_DMA_COUNT        0x04

#define TM_DMA_ADDR         0x06
#define TM_DMA_COUNT        0x0A

/* SLEEP REGISTER OFFSET
 */
#define SLEEP_REG           0x02

/* data patterns for controlling PaceMaker bidirectional clock lines.
 */
#define BIDIR_ALL_LISTEN    0x00
#define BIDIR_ALL_TALK      0x0F

#endif /* BUSSES_H */

