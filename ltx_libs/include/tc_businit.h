/* 
 *  tc_businit.ph -- Prototype include file for tc_businit.c
 *
 *  Revision History:
 *  
 */
#ifndef TC_BUSINIT_H
#define TC_BUSINIT_H

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#define NO_LBIF           0
#define LBIF_YES          1
#define GLBIF_YES         2

#define LBIF_BASE           0
#define CC_GLOBAL_BASE      1
#define MULTICAST_BASE      2
#define GLOBAL_BASE         3
#define CC_BASE             4
#define TM_BASE             5
#define CC_RESET            6
#define TM_WAKE_UP          7
#define CC_CLEAR_NMI        8
                                                     

/* LBIF ADDRESSES : WRITES, then READS
 */

#define LBIF_CABLE_MASK     9
#define LBIF_GPIB_WRITE     10
#define LBIF_CL_BARB_ERR    11
#define LBIF_CL_TOUT_ERR    12
#define LBIF_SET_EBUS_CK    13
#define LBIF_CLR_EBUS_CK    14
#define LBIF_VCT_INT_POL    15
#define LBIF_VCT_INT_MSK    16
#define LBIF_EEP_ENA_CLK    17
#define LBIF_EEP_DATA       18
#define LBIF_EBUS_CTL_CK    19
#define LBIF_EBUS_DAT_CK    20
#define LBIF_TO_TC_HI       21
#define LBIF_TO_TC_LO       22
#define LBIF_TO_TC_CNT      23
#define LBIF_TO_TM_HI       24
#define LBIF_TO_TM_LO       25
#define LBIF_TO_TM_CNT      26

#define LBIF_DMA_WD_CNT     28
#define LBIF_STATUS         29
#define LBIF_EB_CABLE_ST    30
#define LBIF_EBIF1_U_CTL    31
#define LBIF_EBIF1_U_DAT    32
#define LBIF_EBIF1_L_CTL    33
#define LBIF_EBIF1_L_DAT    34
#define LBIF_EBIF2_U_CTL    35
#define LBIF_EBIF2_U_DAT    36
#define LBIF_EBIF2_L_CTL    37
#define LBIF_EBIF2_L_DAT    38

/* EEPROM LBIF ADDRESSES 
 */
#define  TC_EEPROM_READ    27         /* TC eeprom data read */
#define  TC_EEPROM_EN      17         /* TC eeprom bus */
#define  TC_EEPROM_DATA    18         /* enable TC eeprom data bus */

/* GPIB LBIF ADDRESSES 
 */
#define  SGPIB              39     /* Read/write register     */
#define  SGP_INTR_BASE      40     /* Interrupt status reg    */
#define  SGP_CONTR_REG      41     /* Interrupt mask register */
#define  SGP_EN_STB         42     /* Enable register         */

/* GLBIF IRQ MASK ADDRESSES 
 */
#define  GLBIF_GPIB                  43     /* Read/write register     */
#define  GLBIF_COUNTERS              44     /* Read/write register     */
#define  GLBIF_PHIF                  45     /* Read/write register     */
#define  GLBIF_EBUS                  46     /* Read/write register     */
#define  GLBIF_LBUS                  47     /* Read/write register     */
#define  GLBIF_POWER                 48     /* Read/write register     */
#define  GLBIF_DMA                   49     /* Read/write register     */
#define  GLBIF_SA                    50     /* Read/write register     */
#define  GLBIF_COOLER                51     /* Read/write register     */


#define MAX_LBIF_REGS       60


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
                                                     
#ifdef _LTX_CXX
    }
#endif

#endif



