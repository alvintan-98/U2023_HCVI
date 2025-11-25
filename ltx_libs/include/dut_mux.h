/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 * include/dut_mux.h -- pm to dut mux header file
 *  
 *  assumes:
 *
 *  Revision History:
 *
 *  03-25-98    cheil   Added definition of PDM_PM_BASE_OFFSET
 *  09-21-90    FLB     Deleted definition of PDM_DATA_SPACE since it is not
 *                          needed now that the driver is part of the PM.
 *                      Deleted definitions for PDM_MAX_CLK_OUT and PDM_MAX_CLK_IN
 *                          since the dut_mux can now use the equivalent definitions
 *                          in the pm_defs.h file.
 *                      Added definition of macros PDM_DRIVEN_LINE and PDM_SENSED_LINE.
 *                      Added documantation of how the dut_mux works so that the
 *                          definitions in this file would make sense.
 *  06-05-89    FLB     Originated file by moving definitions from dut_mux.c.
 *************************************************************************************
 *  
 *      The PM to DUT mux has a single 8-bit communications register which is
 *      used to control the two connections available between the PM and the DUT.
 *      The high-order nibble controls the PM to DUT connection and the low-order
 *      nibble controls the four possible DUT to PM connections.
 *      
 *                   ----------- Enable PM to DUT connection
 *                  /   -------- PM to DUT connection line ID
 *                 /   /     --- DUT to PM connections
 *                /   /     /
 *               ---------------
 *              |7|6-5-4|3-2-1-0|
 *               ---------------
 *  
 *      Whenever a connection is made from the PM to the DUT the high-order bit
 *      must be set to enable the connection.  The connections from the DUT to
 *      the PM are automatically enabled by setting the appropriate bit in the
 *      connections set.
 *  
 *************************************************************************************
 */

#define  PDM_PH_BASE_OFFSET 0x104   /* Register offset from PH base */
#define  PDM_PM_BASE_OFFSET 0x1E4   /* Register offset from PM Combo base */

#define VXTRIG_TO_PM_MASK (0xf<<10)
#define PDM_OUT_MASK       0xf0
#define PDM_IN_MASK        0x0f
#define PDM_OUT_ENABLE     0x80
#define PDM_ALL_CLEAR      0x0000
/*
 * The following macros are needed within the driver for various purposes.
 * Note that they do not return the same type of data for the opposite directions,
 * but this is the type of data needed where they are used.
 */
#define PDM_DRIVEN_LINE_SET(s)  ((s) & ~PDM_OUT_MASK)
#define PDM_SENSED_LINE(s)      (1 + (((s) & ~(PDM_IN_MASK | PDM_OUT_ENABLE)) >> 4))
#define PDM_SENSE_ENABLED(s)    (((s) & PDM_OUT_ENABLE) != 0)

