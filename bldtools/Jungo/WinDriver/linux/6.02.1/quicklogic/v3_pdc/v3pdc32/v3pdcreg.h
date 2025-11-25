/*********************************************************************
 **
 * Module: V3PDCDRV
 **
 * File Name: v3pdcreg.h
 **
 * Authors: Vadim Moshinsky, Phil Sikora
 **
 * Copyright (c) 1997-1998 V3 Semiconductor. All rights reserved.
 *
 * V3 Semiconductor makes no warranties for the use of its products.    V3 does
 * not assume any liability for errors which may appear in these files or
 * documents, however, we will attempt to notify customers of such errors.
 *
 * V3 Semiconductor retains the right to make changes to components,
 * documentation or specifications without notice.
 *
 * Please verify with V3 Semiconductor to be sure you have the latest
 * specifications before finalizing a design.
 **
 * $NoKeywords: $
 *
 **
 * Description:
 **
 * This is the header file for the registers in V3 PDC family of devices.
 * There are two basic approaches to accessing registers, one approach
 * has a known base address of the registers to which an offset is added,
 * for each access.
 * The second approach is to map a data structure matching the registers
 * to the physical device.  Writing and reading values from this data
 * structure has the effect of accessing the physical device's registers.
 * For convenience both methods are supported from this include file.
 *
 * Equates in this file are for the most recent stepping of the PCI
 * bridge devices, check the data sheets for older steppings.
 **
 * This include file CAN support three basic modes each of which may
 * have a little and big endian offset and/or data structures.
 * Check the _V3PDCREG_H_MODE_XX_ defines determine exactly what is
 * currently supported.
 **
 ********************************************************************/

#ifndef _V3PDCREG_H_
#define _V3PDCREG_H_

#ifdef __cplusplus
extern "C" {
#endif

#define V3PDCREG_VER 100
#define V3PDCREG_VER_STR "V3 Semiconductor (c) 1997-1999 V3PDCREG Version 1.00"

/*********************************************************************
 *
 * This section is the base address and offset definition approach
 *
 ********************************************************************/

/*
 * PCI Configuration registers bit definitions
 *
 * For those bit fields larger than one bit a _MASK definition is provide
 * to isolate the value. As well a _SHIFT definition is provide to
 * convert the value to and from its register position and a number
 *
 * The table describes how Register names and their width will be encoded.
 * The DMA_LENGTHX register is a special case since it is 24 bits wide and
 * must be accessed as a 32 bit or 16 and 8 bit quantity or 16 bits with CSR.
 *
 * |--------------------------------------|
 * | Register Name | Suffix       | Width |
 * |--------------------------------------|
 * | LB_IMASK      | LB_IMASK_B   | 8     |
 * |--------------------------------------|
 * | PCI_VENDOR    | PCI_VENDOR_W | 16    |
 * |--------------------------------------|
 * | PCI_CC_REV    | PCI_CC_REV   | 32    |
 * |--------------------------------------|
 * | DMA_LENGHTX   | DMA_LENGHTX  | 24    |
 * |--------------------------------------|
 */

/*
 * Selection of which #defines to select can be determined from
 * the following table:
 **
 * #define _V3PDCREG_H_AL_
 * The Windows Visual "C" enviroment
 * - little endian (only) register offsets
 * - PDC base address plus register offset mode
 * - PDC data structure mapped on to the physical address of the PDC
 **
 * #define _V3PDCREG_H_AB_
 * - big endian is un-tested at this point
 * - no data structures defined
 **
 * #define _V3PDCREG_H_BL_
 * The MIPs assembler enviroment
 * - Same as mode A but never to have data sturcture access
 * - little endian register offsets
 * - PDC base address plus register offset mode
 **
 * #define _V3PDCREG_H_BB_
 * - Same as mode A but never to have data sturcture access
 * - big endian register offsets (is un-tested at this point)
 ** 
 * #define _V3PDCREG_H_CL_
 * The MIPs "C" complier enviroment
 * - little endian register offsets
 * - PDC base address plus register offset mode
 *   Note: The register equate is both base and offset, creating a
 *   pointer to the register in memory. (No function call)
 * - PDC data structure mapped on to the physical address of the PDC
 * Must call the v3pdcreg_init_base() function to initialize the base
 * address of PDC variable defined in this include file. 
 * #define _V3PDCREG_H_CB_
 * - big endian is un-tested at this point
 * - no data structures defined
 */  

/* Mode A - Little Endian */
#ifdef _V3PDCREG_H_AL_

#define V3REGW(x)               (x)
#define V3REGH(x)               (x)
#define V3REGB(x)               (x)
#define _V3PDCREG_H_DATA_STRUCTURE_L_
#endif

/* Mode B - Little Endian */
#ifdef _V3PDCREG_H_BL_

#define V3REGW(x)               (x)
#define V3REGH(x)               (x)
#define V3REGB(x)               (x)
#endif

/* Mode B - Big Endian */
#ifdef _V3PDCREG_H_BB_

#define V3REGW(x)               (x)
#define V3REGH(x)               ((x)^2)
#define V3REGB(x)               ((x)^3)
#endif


/* Mode C - Little Endian */
#ifdef _V3PDCREG_H_CL_

/* To use this mode the v3pdcreg_init_base() function must be */
/* called with the non-cached address of the V370PDC internal registers */

extern char *_v3pdcp;

#define V3REGW(x)               *(volatile unsigned long *)(_v3pdcp + (x))
#define V3REGH(x)               *(volatile unsigned short *)(_v3pdcp + (x))
#define V3REGB(x)               *(volatile unsigned char *)(_v3pdcp + (x))      
#define _V3PDCREG_H_DATA_STRUCTURE_L_
#endif

/* Mode C - Big Endian */
#ifdef _V3PDCREG_H_CB_

/* To use this mode the v3pdcreg_init_base() function must be */
/* called with the non-cached address of the V370PDC internal registers */

extern char *_v3pdcp;

#define V3REGW(x)               *(volatile unsigned long *)(_v3pdcp + (x))
#define V3REGH(x)               *(volatile unsigned short *)(_v3pdcp + ((x)^2))
#define V3REGB(x)               *(volatile unsigned char *)(_v3pdcp + ((x)^3))
#endif
/*
 * PCI Vendor ID
 * - Offset 00h, Size 16 bits
 */

/*
 * PCI Device ID
 * - Offset 02h, Size 16 bits
 */

/*
 * PCI Command Register
 * - Offset 04h, Size 16 bits
 */
#define PCI_CMD_W_IO_EN                         0x0001          /* I/O access                       */
#define PCI_CMD_W_MEM_EN                        0x0002          /* Memory access                    */
#define PCI_CMD_W_PAR_EN                        0x0040          /* Parity error enable      */
#define PCI_CMD_W_SERR_EN                       0x0100          /* System error                     */
                                                                        /* If PAR_EN is enabled then SERR is    */
                                                                        /* driven in response to parity error   */

/*
 * PCI Status Register
 * - Offset 06h, Size 16 bits
 */
#define PCI_STAT_W_NEW_CAP                      0x0010          /* New Capabilites                      */
#define PCI_STAT_W_UDF                          0x0040          /* User Defined Feature         */
#define PCI_STAT_W_FAST_BACK            0x0008          /* Fast Back to Back Target     */
                                                                        /* - Used to indicate ability of this   */
                                                                        /* device to other Bus Masters                  */
#define PCI_STAT_W_DEVSEL_MASK          0x0600          /* 10-9 Bits Device Select  */
                                                                        /* Timing */
#define PCI_STAT_W_DEVSEL_SHIFT         9

#define PCI_STAT_W_SYS_ERR                      0x4000          /* System Error - set in    */
                                                                        /* response to a system error on the    */
                                                                        /* SERR pin                                     */
#define PCI_STAT_W_PAR_ERR                      0x8000          /* Parity Error - set in    */
                                                                        /* response to a parity error on the    */
                                                                        /* PCI bus                      */

/*
 * PCI Class and Revision Register
 * - Offset 08h, Size 32 bits
 */
#define PCI_CC_REV_VREV_MASK            0x000000ff      /* 3-0 Bits Stepping ID     */
#define PCI_CC_REV_VREV_SHIFT           0

#define PCI_CC_REV_PROG_IF_MASK         0x0000ff00      /* 15-8 Bits PCI Programming */
                                                                                                /* Interface code */
#define PCI_CC_REV_PROG_IF_SHIFT        8

#define PCI_CC_REV_SUB_CLASS_MASK       0x00ff0000      /* 23-16 Bits PCI Sub Class      */
#define PCI_CC_REV_SUB_CLASS_SHIFT      16

#define PCI_CC_REV_BASE_CLASS_MASK      0xff000000      /* 32-24 Bits PCI Base Class */
#define PCI_CC_REV_BASE_CLASS_SHIFT 24

/*
 * PCI Header and Configuration Register
 * - Offset 0Ch, Size 32 bits
 */
#define PCI_HDR_CFG_LTL_MASK            0x00000700      /* 10-8 Bits Latency Timer      */
                                                                                                /* lower bits unimplemented     */
#define PCI_HDR_CFG_LTL_SHIFT           8

#define PCI_HDR_CFG_LT_MASK                     0x0000f800      /* 15-11 Bits Latency Timer     */
                                                                                                /*  multiple 8 clocks           */
#define PCI_HDR_CFG_LT_SHIFT            11

#define PCI_HDR_CFG_HDR_TYPE_MASK       0x00ff0000      /* 23-16 Bits Header Type       */
                                                                                                /* unimplemented                        */
#define PCI_HDR_CFG_HDR_TYPE_SHIFT      16

#define PCI_HDR_CFG_BIST_MASK           0xff000000      /* 31-24 Bits Built In          */
                                                                                                /* Self-Test                            */
#define PCI_HDR_CFG_BISTH_SHIFT         24

/*
 * PCI MEM and DRAM Aperture Base Address
 * - Offset 10h, Size 32 bits
 * - Offset 14h, Size 32 bits
 */

#define PCI_MEM_BASEX_IO                        0x00000001      /* I/O 1 - Memory Space       */
#define PCI_MEM_BASEX_TYPE_MASK         0x00000006      /* 2-1 Bit Address range type */
#define PCI_MEM_BASEX_TYPE_SHIFT        1                       
#define PCI_MEM_BASEX_PREFETCH          0x00000008      
#define PCI_MEM_BASEX_ADR_BASE_MASK     0xfff00000      /* 31-20 Bit Base address     */
#define PCI_MEM_BASEX_ADR_BASE_SHIFT    20

/*
 * PCI Access to Internal PDC Register
 * - Offset 18h, Size 32 bits
 */
#define PCI_REG_BASE_IO                         0x00000001      /* I/O 1 - I/O space            */
                                                                                                /* 0 - Memory Space                     */
#define PCI_REG_BASE_TYPE_MASK          0x00000006      /* 2-1 Bits Address range type*/
#define PCI_REG_BASE_TYPE_SHIFT         1
#define PCI_REG_BASE_PREFETCH           0x00000008      /* Prefetchable - no effect     */
#define PCI_REG_BASE_ENABLE                     0x00000040      /* '1' -  decoder enable        */
#define PCI_REG_BASE_REG_EN                     0x00000080      /* '1' -  register enable       */
#define PCI_REG_BASE_ADR_BASE_MASK      0xfffffe00      /* 31-9 Bits Base address       */
                                                                                                /* of PDC registers                     */
#define PCI_REG_BASE_ADR_BASE_SHIFT     9

/*
 * PCI Base Address for Peripheral Access
 * - Offset 1Ch, Size 32 bits
 */
#define PCI_PCU_BASE_IO                         0x00000001      /* I/O 1 - I/O space            */
                                                                                                /* 0 - Memory Space                     */
#define PCI_PCU_BASE_TYPE_MASK          0x00000006      /* 2-1 Bits Address range type*/
#define PCI_PCU_BASE_TYPE_SHIFT         1                       
#define PCI_PCU_BASE_PREFETCH           0x00000008
#define PCI_PCU_BASE_SIZE_MASK          0x000000f0      /* 7-4 Bits size of aperture */
#define PCI_PCU_BASE_SIZE_SHIFT         4
#define PCI_PCU_BASE_BASE_MASK          0xffffff00      /* 31-8 Bits Base address       */
                                                                                                /* of peripheral access         */
#define PCI_PCU_BASE_BASE_SHIFT         8

/*
 * PCI CARDBUS CIS Pointer
 * - Offset 28h, Size 32 bits
 */

/*
 * PCI Sub Vendor ID
 * - Offset 2Ch, Size 16 bits
 * - This value must be assigned by PCI SIG
 */

/*
 * PCI Sub System ID
 * - Offset 2Eh, Size 16 bits
 * - This value is managed by the vendor
 */

/*
 * PCI Read Only Memory Register
 * - Offset 30h, Size 32 bits
 */
#define PCI_ROM_BASE_ENABLE                     0x00000001      /* Expansion ROM enable         */
#define PCI_ROM_BASE_PREFETCH           0x00000008      /* Prefetchable enable          */
#define PCI_ROM_BASE_SIZE_MASK          0x00000030      /* 5-4 Bits Aperture size       */
#define PCI_ROM_BASE_SIZE_SHIFT         4
#define PCI_ROM_BASE_MAP_MASK           0x0000ff00      /* 15-8 Bits Map address        */
#define PCI_ROM_BASE_MAP_SHIFT          8
#define PCI_ROM_BASE_BASE_MASK          0xffff0000      /* 31-16 Bits Base address      */
#define PCI_ROM_BASE_BASE_SHIFT         16

/*
 * PCI Capablities
 * - Offset 34h, Size 8 bits
 */

/*
 * PCI Bus Parameters Register
 * - Offset 3ch, Size 32 bits
 */
#define PCI_BPARAM_INT_LINE_MASK        0x000000ff      /* 7-0 Bits Interrupt Line      */
#define PCI_BPARAM_INT_LINE_SHIFT       0
#define PCI_BPARAM_INT_PIN_MASK         0x00000700      /* 10-8 Bits Interrupt Pin      */
                                                                        /* 0 - disable, 1 - INTA, 2 - INT B             */
                                                                        /* 3 - INT C, 4 - INT C                                 */
#define PCI_BPARAM_INT_PIN_SHIFT        8
#define PCI_BPARAM_MIN_GRANT_MASK       0x00ff0000      /* 23-16 Bits Minimum Grant     */
#define PCI_BPARAM_MIN_GRANT_SHIFT      16
#define PCI_BPARAM_MAX_LAT_MASK         0xff000000      /* 31-24 Bits Maximum Latency */
#define PCI_BPARAM_MAX_LAT_SHIFT        24

/*
 * PCI Power Mamagement Capablity ID
 * - Offset 40h, Size 8 bits
 */

/*
 * PCI Power Mamagement Next Capablity Pointrer
 * - Offset 41h, Size 8 bits
 */

/*
 * PCI Power Mamagement Next Capablity Pointrer
 * - Offset 42h, Size 16 bits
 */
#define PM_CAP_W_PM_VER_MASK            0x0007          /* Power Management verssion */
#define PM_CAP_W_PM_VER_SHIFT           0
#define PM_CAP_W_PME_CLK                        0x0008          /* PME clock                             */
#define PM_CAP_W_AUX_PWR                        0x0010          /* Auxilary power support    */
#define PM_CAP_W_DSI                            0x0020          /* Device specific init      */
#define PM_CAP_W_D1_SUPT                        0x0200          /* D1 support */
#define PM_CAP_W_D2_SUPT                        0x0400          /* D2 support */
#define PM_CAP_W_PME_SUPT_MASK          0x7800          /* PME support */
#define PM_CAP_W_PME_SUPT_SHIFT         11
#define PM_CAP_W_PME_COLD                       0x8000          /* PME support for D3 */

/*
 * PCI Power Mamagement Control/Status Register
 * - Offset 44h, Size 16 bits
 */
#define PM_CSR_W_PWR_STATE_MASK         0x0003  /* Power state: "00"-D0; "01"-D1 */
                                                                                        /* "10" - D2; "11" - D3(cold)    */
#define PM_CSR_W_PWR_STATE_SHIFT        0
#define PM_CSR_W_PME_EN                         0x0100  /* PME enable */
#define PM_CSR_W_DATA_SEL_MASK          0x1E00  /* Data select */
#define PM_CSR_W_DATA_SEL_SHIFT         9
#define PM_CSR_W_DATA_SCALE_MASK        0x6000  /* Data scale */
#define PM_CSR_W_DATA_SCALE_SHIFT       13
#define PM_CSR_W_PME_STAT                       0x8000  /* PME status - always '0'*/

/*
 * PCI Power Mamagement Data Register
 * - Offset 47h, Size 8 bits
 */

/*
 * PCI Power Consumed Data Register
 * - Offset 48h, Size 32 bits
 */
#define PM_PWR_CON_DATA_D0_MASK         0x000000FF      /* Power when state is D0       */
#define PM_PWR_CON_DATA_D0_SHIFT        0
#define PM_PWR_CON_DATA_D1_MASK         0x0000FF00      /* Power when state is D1       */
#define PM_PWR_CON_DATA_D1_SHIFT        8
#define PM_PWR_CON_DATA_D2_MASK         0x00FF0000      /* Power when state is D2       */
#define PM_PWR_CON_DATA_D3_SHIFT        16
#define PM_PWR_CON_DATA_D4_MASK         0xFF000000      /* Power when state is D3       */
#define PM_PWR_CON_DATA_D5_SHIFT        24

/*
 * PCI Power Dissipated Data Register
 * - Offset 4Ch, Size 32 bits
 */
#define PM_PWR_DIS_DATA_D0_MASK         0x000000FF      /* Power when state is D0 */
#define PM_PWR_DIS_DATA_D0_SHIFT        0
#define PM_PWR_DIS_DATA_D1_MASK         0x0000FF00      /* Power when state is D1 */
#define PM_PWR_DIS_DATA_D1_SHIFT        8
#define PM_PWR_DIS_DATA_D2_MASK         0x00FF0000      /* Power when state is D2 */
#define PM_PWR_DIS_DATA_D3_SHIFT        16
#define PM_PWR_DIS_DATA_D4_MASK         0xFF000000      /* Power when state is D3 */
#define PM_PWR_DIS_DATA_D5_SHIFT        24

/*
 * PCI Memory Address Map Register
 * - Offset 50h, Size 32 bits
 * - Offset 54h, Size 32 bits
 */
#define PCI_MEM_MAPX_ENABLE                     0x00000001      /* Enable aperture               */
#define PCI_MEM_MAPX_REG_EN                     0x00000002      /* Register enable               */
#define PCI_MEM_MAPX_RD_POST_INH        0x00000008

#define PCI_MEM_MAPX_SIZE_1MB           0x00000000
#define PCI_MEM_MAPX_SIZE_2MB           0x00000010
#define PCI_MEM_MAPX_SIZE_4MB           0x00000020
#define PCI_MEM_MAPX_SIZE_8MB           0x00000030
#define PCI_MEM_MAPX_SIZE_16MB          0x00000040
#define PCI_MEM_MAPX_SIZE_32MB          0x00000050

#define PCI_MEM_MAPX_BYTE_SWAP_NO       0x00000000      /* No swap 32 bits               */
#define PCI_MEM_MAPX_BYTE_SWAP_16       0x00000100      /* 16 bits                               */
#define PCI_MEM_MAPX_BYTE_SWAP_8        0x00000200      /* 8 bits                                */
#define PCI_MEM_MAPX_BYTE_SWAP_AUTO     0x00000300      /* Auto swap use BE[3:0] */

#define PCI_MEM_MAPX_PCI_RD_MB_00       0x00000000      
#define PCI_MEM_MAPX_PCI_RD_MB_01       0x00001000      
#define PCI_MEM_MAPX_PCI_RD_MB_10       0x00002000      

#define PCI_MEM_MAPX_PCI_WR_MB_00       0x00000000      
#define PCI_MEM_MAPX_PCI_WR_MB_01       0x00004000      
#define PCI_MEM_MAPX_PCI_WR_MB_11       0x0000C000      

#define PCI_MEM_MAPX_W_FLUSH            0x00010000      /* write prefetch reads */
#define PCI_MEM_MAPX_ADR_MASK           0x3ff00000
#define PCI_MEM_MAPX_ADR_SHIFT          20


/*
 * PCI Bus configuration register Register
 * - Offset 5Ch, Size 32 bits
 */
#define PCI_BUS_CFG_CFG_RETRY            0x00000100     /* Configuration retry                                  */
#define PCI_BUS_CFG_PCI_INH                      0x00000200     /* Enable PCI inhibit input                             */
#define PCI_BUS_CFG_PBRST_MAX_00         0x00000000 /* PCI Bus maximum burst size   4 words     */
#define PCI_BUS_CFG_PBRST_MAX_01         0x00010000 /* PCI Bus maximum burst size   8 words     */
#define PCI_BUS_CFG_PBRST_MAX_10         0x00020000 /* PCI Bus maximum burst size  16 words     */
#define PCI_BUS_CFG_PBRST_MAX_11         0x00030000 /* PCI Bus maximum burst size 256 words     */
#define PCI_BUS_CFG_TRDY_STOP            0x00200000     /* TRDY asserted with last stop                 */
#define PCI_BUS_CFG_PCU_SWAP_00          0x00000000     /* no swap                                                              */
#define PCI_BUS_CFG_PCU_SWAP_01          0x01000000 /* 16 bit                                                           */
#define PCI_BUS_CFG_PCU_SWAP_10          0x02000000 /* 8 bit                                                            */
#define PCI_BUS_CFG_PCU_SWAP_11          0x03000000 /* auto swap                                                        */
#define PCI_BUS_CFG_FAST_SCL             0x80000000 /* Fast EEPROM download clock                       */

/*
 * SDRAM Memory Address Register
 * - Offset 60h Size 16 bits
 */

/*
 * SDRAM Command Register
 * - Offset 62h, Size 16 bits
 */
#define SDRAM_CMD_W_CMD_IPR                     0x0001          /* initiate command       */

#define SDRAM_CMD_W_CS_SEL_0            0x2                     /* Chip select bank 0 */
#define SDRAM_CMD_W_CS_SEL_1            0x4                     /* Chip select bank 1 */
#define SDRAM_CMD_W_CS_SEL_2            0x8                     /* Chip select bank 2 */
#define SDRAM_CMD_W_CS_SEL_3            0x10            /* Chip select bank 3 */

#define SDRAM_CMD_W_NOOP                        0x0                     /* SDRAM Commands         */
#define SDRAM_CMD_W_BURST_TERM          0x20
#define SDRAM_CMD_W_READ                        0x40
#define SDRAM_CMD_W_WRITE                       0x60
#define SDRAM_CMD_W_BANK_ACTIVATE       0x80
#define SDRAM_CMD_W_PRECHARGE           0xa0
#define SDRAM_CMD_W_AUTO_REFRESH        0xc0
#define SDRAM_CMD_W_MODE_REGISTER       0xe0


/*
 * SDRAM Timing Parameters
 * - Offset 64h, Size 32 bits
 */
#define SDRAM_CFG_TCAS_RD_1                     0x0                     /* CAS latency                          */
#define SDRAM_CFG_TCAS_RD_2                     0x1                     /* comment is cycles            */
#define SDRAM_CFG_TCAS_RD_3                     0x2

#define SDRAM_CFG_RCD_1                         0x0                     /* RAS to CAS delay                     */
#define SDRAM_CFG_RCD_2                         0x40            /* comment is cycles            */
#define SDRAM_CFG_RCD_3                         0x80

#define SDRAM_CFG_RP_1                          0x0                     /* RAS precharge                        */
#define SDRAM_CFG_RP_2                          0x100           /* comment is cycles            */
#define SDRAM_CFG_RP_3                          0x200
#define SDRAM_CFG_RP_4                          0x300

#define SDRAM_CFG_RAS_2                         0x0                     /* RAS pulse width                       */
#define SDRAM_CFG_RAS_3                         0x400           /* comment is cycles             */
#define SDRAM_CFG_RAS_4                         0x800
#define SDRAM_CFG_RAS_5                         0xc00

#define SDRAM_CFG_DPL_1                         0x0                     /* Last data write precharge */
#define SDRAM_CFG_DPL_2                         0x1000          /* comment is cycles             */

#define SDRAM_CFG_REF_SCALE_MASK        0x00200000
#define SDRAM_CFG_REF_SCALE_SHIFT       21
#define SDRAM_CFG_REF_NDIV_MASK         0x0fc00000
#define SDRAM_CFG_REF_NDIV_SHIFT        22


/*
 * SDRAM Block Control Register
 * - Offset 68h, Size 32 bits
 * - Offset 6Ch, Size 32 bits
 * - Offset 70h, Size 32 bits
 * - Offset 74h, Size 32 bits
 */
#define SDRAM_BANKX_ENABLE                      0x1                     /* Emable Bank  */
#define SDRAM_BANKX_READ_ONLY           0x2                     /* Read only    */

#define SDRAM_BANKX_SIZE_512K           0x0
#define SDRAM_BANKX_SIZE_1M                     0x10
#define SDRAM_BANKX_SIZE_2M                     0x20
#define SDRAM_BANKX_SIZE_4M                     0x30
#define SDRAM_BANKX_SIZE_8M                     0x40
#define SDRAM_BANKX_SIZE_16M            0x50
#define SDRAM_BANKX_SIZE_32M            0x60
#define SDRAM_BANKX_SIZE_64M            0x70
#define SDRAM_BANKX_SIZE_128M           0x80
#define SDRAM_BANKX_SIZE_256M           0x90

#define SDRAM_BANKX_ROW_MUX_MODE_0      0x0
#define SDRAM_BANKX_ROW_MUX_MODE_1      0x100
#define SDRAM_BANKX_ROW_MUX_MODE_2      0x200
#define SDRAM_BANKX_ROW_MUX_MODE_3      0x300
#define SDRAM_BANKX_ROW_MUX_MODE_4      0x400
#define SDRAM_BANKX_ROW_MUX_MODE_5      0x500
#define SDRAM_BANKX_ROW_MUX_MODE_6      0x600
#define SDRAM_BANKX_ROW_MUX_MODE_7      0x700
#define SDRAM_BANKX_ROW_MUX_MODE_8      0x800
#define SDRAM_BANKX_ROW_MUX_MODE_9      0x900
#define SDRAM_BANKX_ROW_MUX_MODE_A      0xa00
#define SDRAM_BANKX_ROW_MUX_MODE_B      0xb00
#define SDRAM_BANKX_ROW_MUX_MODE_C      0xc00

#define SDRAM_BANKX_COL_MUX_MODE_0      0x0
#define SDRAM_BANKX_COL_MUX_MODE_1      0x1000
#define SDRAM_BANKX_COL_MUX_MODE_2      0x2000
#define SDRAM_BANKX_COL_MUX_MODE_3      0x3000
#define SDRAM_BANKX_COL_MUX_MODE_4      0x4000
#define SDRAM_BANKX_COL_MUX_MODE_5      0x5000
#define SDRAM_BANKX_COL_MUX_MODE_6      0x6000
#define SDRAM_BANKX_COL_MUX_MODE_7      0x7000

#define SDRAM_BANKX_OFFSET_MASK         0x3f800000
#define SDRAM_BANKX_OFFSET_SHIFT        19

/*
 * System Register
 * - Offset 78h, Size 8 bits
 */
#define SYSTEM_B_SPROM_EN                       0x01            /* 1 - Software control         */
                                                                                                /* 0 - Hardware control     */
#define SYSTEM_B_SDA_IN                         0x02            /* Serial EEPROM data input     */
#define SYSTEM_B_SDA_IN_SHIFT           1
#define SYSTEM_B_SDA_OUT                        0x04            /* Serial EEPROM data output*/
                                                                                                /* SPROM_EN must be enabled */
#define SYSTEM_B_SCL                            0x08            /* Serial EEPROM clock output*/
#define SYSTEM_B_LOO_EN                         0x10            /* Hot swap LED control         */
#define SYSTEM_B_CFG_LOCK                       0x20            /* Configuration Lock           */
#define SYSTEM_B_LOCK                           0x40            /* Lock Register Contents set*/                                                                         
#define SYSTEM_B_RST_OUT                        0x80            /* Reset output control         */

#define SYSTEM_B_UNLOCK_TOKEN           0xA5

/*
 * Inter cycle time delay Register
 * - Offset 7Bh, Size 8 bits
 */

/*
 * LB_BUS_CFG  Local Bus Configuration
 * - Offset 7Ch, Size 32 bits
 */
#define LB_BUS_CFG_I960_RDY                     0x00200000      /* i960 ready mode                       */
#define LB_BUS_CFG_CLKOUT_DIS           0x00400000      /* CLKOUT output disable         */
#define LB_BUS_CFG_RAM_DIS                      0x00800000      /* RAM disable                           */
#define LB_BUS_CFG_MB_LT_MASK           0xF0000000      /* M BUS arbitration latency */
#define LB_BUS_CFG_MB_LT_SHIFT          28

/*
 * Hot Swap Capability ID
 * - Offset 80h, Size 8 bits
 */

/*
 * Hot Swap Next Capability ID
 * - Offset 80h, Size 8 bits
 */

/*
 * Hot Swap Control/Status Register
 * - Offset 82h, Size 8 bits
 */
#define HS_CSR_B_EIM                            0x02            /* ENUM interrupt mask          */
#define HS_CSR_B_LOO                            0x08            /* LED control                          */
#define HS_CSR_B_EXT                            0x40            /* Pending extraction of board*/
#define HS_CSR_B_INS                            0x80            /* Freshly inserted board       */

/*
 * Peripherial control sub-decode
 * - Offset 84h, Size 32 bits
 * - Offset 88h, Size 32 bits
 * - Offset 8Ch, Size 32 bits
 */
#define PCU_SUBX_SIZE_1M                        0x00
#define PCU_SUBX_SIZE_2M                        0x10
#define PCU_SUBX_SIZE_4M                        0x30
#define PCU_SUBX_SIZE_8M                        0x40
#define PCU_SUBX_SIZE_16M                       0x50
#define PCU_SUBX_SIZE_32M                       0x60
#define PCU_SUBX_SIZE_64M                       0x70

#define PCU_SUBX_SUB_MASK                       0x0FF00000      /* Sub-decode address */
#define PCU_SUBX_SUB_SHIFT                      20

/*
 * I/O timing parameters for write cycles
 * - Offset 94h, Size 32 bits
 * - Offset 98h, Size 32 bits
 * - Offset 9Ch, Size 32 bits
 * - Offset A0h, Size 32 bits
 * - Offset A4h, Size 32 bits
 */
#define PCU_TC_WRX_T_CY_END_MASK        0x0000001F      /* CS generator period */
#define PCU_TC_WRX_T_CY_END_SHIFT       0
#define PCU_TC_WRX_BE_MASK_EN           0x00000080      /* Byte enable */
#define PCU_TC_WRX_T_CS_END_MASK        0x00001F00      /* CSx strobe end */
#define PCU_TC_WRX_T_CS_END_SHIFT       8
#define PCU_TC_WRX_WIDTH_00                     0x00000000      /*  8 bits  */
#define PCU_TC_WRX_WIDTH_01                     0x00004000      /* 16 bits      */
#define PCU_TC_WRX_WIDTH_10                     0x00008000      /* 32 bits      */
#define PCU_TC_WRX_T_MRDY_MASK          0x001F0000      /* Number of cycles from ADS */
#define PCU_TC_WRX_T_MRDY_SHIFT         16
#define PCU_TC_WRX_MRDY_MODE_00         0x00000000
#define PCU_TC_WRX_MRDY_MODE_01         0x00400000
#define PCU_TC_WRX_MRDY_MODE_10         0x00800000
#define PCU_TC_WRX_MRDY_MODE_11         0x00C00000
#define PCU_TC_WRX_T_START_MASK         0x03000000      /* CSx strobe assertion delay */
#define PCU_TC_WRX_T_START_SHIFT        24
#define PCU_TC_WRX_T_BURST_MASK         0x30000000      /* Burst restart delay */
#define PCU_TC_WRX_T_BURST_SHIFT        28
#define PCU_TC_WRX_WR_EN                        0x80000000      /* Write enable */

/*
 * I/O timing parameters for read cycles
 * - Offset ACh, Size 32 bits
 * - Offset B0h, Size 32 bits
 * - Offset B4h, Size 32 bits
 * - Offset B8h, Size 32 bits
 * - Offset BCh, Size 32 bits
 */
#define PCU_TC_RXD_T_CY_END_MASK        0x0000001F      /* CS generator period */
#define PCU_TC_RXD_T_CY_END_SHIFT       0
#define PCU_TC_RXD_CS_MODE                      0x00000040      /* CS mode selection */
#define PCU_TC_RXD_BYTE_PACK            0x00000080      /* Byte packing enable */
#define PCU_TC_RXD_T_CS_END_MASK        0x00001F00      /* CSx strobe end */
#define PCU_TC_RXD_T_CS_END_SHIFT       8
#define PCU_TC_RXD_T_CY_EN                      0x00004000      /* Enable inter-cycle delay     */
#define PCU_TC_RXD_WR_POL                       0x00008000      /* Determine the polarity W/R */
                                                                                                /* pin of M-BUS interface */
#define PCU_TC_RXD_T_MRDY_MASK          0x001F0000      /* Number of cycles from ADS */
#define PCU_TC_RXD_T_MRDY_SHIFT         16
#define PCU_TC_RXD_MRDY_MODE_00         0x00000000
#define PCU_TC_RXD_MRDY_MODE_01         0x00400000
#define PCU_TC_RXD_MRDY_MODE_10         0x00800000
#define PCU_TC_RXD_MRDY_MODE_11         0x00C00000
#define PCU_TC_RXD_T_START_MASK         0x03000000      /* CSx strobe assertion delay */
#define PCU_TC_RDX_T_START_SHIFT        24
#define PCU_TC_RDX_T_BURST_MASK         0x30000000      /* Burst restart delay */
#define PCU_TC_RDX_T_BURST_SHIFT        28
#define PCU_TC_RDX_RD_EN                        0x80000000      /* Read enable */

/*
 * Interrupt configuration register
 * - Offset C4h, Size 32 bits
 * - Offset C8h, Size 32 bits
 * - Offset CCh, Size 32 bits
 * - Offset D0h, Size 32 bits
 */
#define INT_CFGX_INT0                           0x00000100      /* Enable/disable */
#define INT_CFGX_INT1                           0x00000200      
#define INT_CFGX_INT2                           0x00000300      
#define INT_CFGX_INT3                           0x00000800      
#define INT_CFGX_TIMER0                         0x00001000      /* Timer interrupt enable */
#define INT_CFGX_TIMER1                         0x00002000
#define INT_CFGX_ENUM                           0x00004000      /* Hot swap interrupt enable  */
#define INT_CFGX_PWR_STATE                      0x00100000      /* Power state charge enable  */
#define INT_CFGX_HBI                            0x00200000      /* Heartbeat interrupt enable */
#define INT_CFGX_WDI                            0x00400000      /* Watchdog  interrupt enable */
#define INT_CFGX_PSLAVE_PI                      0x00800000  /* PCI slave parity enable */
#define INT_CFGX_DRAM_PI                        0x10000000      /* Parity error on DRAM */
#define INT_CFGX_MODE                           0x20000000      /* interrupt mode */
#define INT_CFGX_DI0                            0x40000000      /* Direct interrupt enable */
#define INT_CFGX_DI1                            0x80000000

/*
 * Interrupt status register
 * - Offset D4h, Size 32 bits
 */
#define INT_STAT_INT0                           0x00000100      /* interrupt N status */
#define INT_STAT_INT1                           0x00000200      
#define INT_STAT_INT2                           0x00000300      
#define INT_STAT_INT3                           0x00000800      
#define INT_STAT_TIMER0                         0x00001000      /* Timer interrupt */
#define INT_STAT_TIMER1                         0x00002000
#define INT_STAT_ENUM                           0x00004000      /* Hot swap interrupt */
#define INT_STAT_PWR_STATE                      0x00100000      /* Power state charge */
#define INT_STAT_HBI                            0x00200000      /* Heartbeat interrupt */
#define INT_STAT_WDI                            0x00400000      /* Watchdog  interrupt */
#define INT_STAT_PSLAVE_PI                      0x00800000  /* PCI slave parity interrupt */
#define INT_STAT_DRAM_PI                        0x10000000      /* Parity error on DRAM */
#define INT_STAT_DI_EN                          0x20000000      /* Direct update enable */
#define INT_STAT_DI0                            0x40000000      /* Direct interrupt             */
#define INT_STAT_DI1                            0x80000000

/*
 * I/O mode select for I/O multiplexer
 * - Offset D8h, Size 32 bits
 */

/*
 * Watchdog and system Heartbeat Timers
 * - Offset DCh, Size 24 bits
 */
#define WD_HBI_X_WD_TC_MASK                     0x0000FF        /* watchdog time constant       */
#define WD_HBI_X_WD_TC_SHIFT            0
#define WD_HBI_X_HB_TC_MASK                     0x03FF00        /* heartbeat time constant      */
#define WD_HBI_X_HB_TC_SHIFT            
#define WD_HBI_X_TEST                           0x080000        /* Test mode bit                        */
#define WD_HBI_X_WD_INIT                        0x100000        /* Reinit the watch dog timer */
#define WD_HBI_X_PRESCALE                       0x200000        /* Prescale divider                     */
#define WD_HBI_X_WD_EN                          0x800000        /* wdt enable                           */

/*
 * General Purpose Timer Data
 * - Offset E0h, Size 32 bits
 * - Offset E4h, Size 32 bits
 */

/*
 * General Purpose Timer Control
 * - Offset EAh, Size 16 bits
 * - Offset EBh, Size 16 bits
 */
#define TIMER_CTLX_W_TI_MODE_00         0x0000          /* Timer input event    */
#define TIMER_CTLX_W_TI_MODE_01         0x0001          
#define TIMER_CTLX_W_TI_MODE_10         0x0002

#define TIMER_CTLX_W_CNT_EN_00          0x0000          /* Count enable                 */
#define TIMER_CTLX_W_CNT_EN_01          0x0004          
#define TIMER_CTLX_W_CNT_EN_10          0x0008
#define TIMER_CTLX_W_CNT_EN_11          0x000C

#define TIMER_CTLX_W_TRG_00                     0x0000          /* Trigger mode                 */
#define TIMER_CTLX_W_TRG_01                     0x0010
#define TIMER_CTLX_W_TRG_10                     0x0020
#define TIMER_CTLX_W_TRG_11                     0x0030

#define TIMER_CTLX_W_TO_MODE_0          0x0000          /* Timer output mode    */
#define TIMER_CTLX_W_TO_MODE_1          0x0100
#define TIMER_CTLX_W_TO_MODE_2          0x0200
#define TIMER_CTLX_W_TO_MODE_3          0x0300
#define TIMER_CTLX_W_TO_MODE_4          0x0400
#define TIMER_CTLX_W_TO_MODE_5          0x0500

#define TIMER_CTLX_W_DLTCH_00           0x0000          /* Data latch mode              */
#define TIMER_CTLX_W_DLTCH_01           0x0800
#define TIMER_CTLX_W_DLTCH_10           0x1000
#define TIMER_CTLX_W_DLTCH_11           0x1800

#define TIMER_CTLX_W_ENABLE                     0x8000

/*
 * PCI Configuration registers offsets
 */
#define V3PDC_PCI_VENDOR_W                      V3REGH(0x00)
#define V3PDC_PCI_DEVICE_W                      V3REGH(0x02)
#define V3PDC_PCI_CMD_W                         V3REGH(0x04)
#define V3PDC_PCI_STAT_W                        V3REGH(0x06)
#define V3PDC_PCI_CC_REV                        V3REGW(0x08)
#define V3PDC_PCI_HDR_CFG                       V3REGW(0x0c)
#define V3PDC_PCI_MEM_BASE0                     V3REGW(0x10)
#define V3PDC_PCI_MEM_BASE1                     V3REGW(0x14)
#define V3PDC_PCI_REG_BASE                      V3REGW(0x18)
#define V3PDC_PCI_PCU_BASE                      V3REGW(0x1c)
#define V3PDC_PCI_CIS                           V3REGW(0x28)
#define V3PDC_PCI_SUB_VENDOR_W          V3REGH(0x2c)
#define V3PDC_PCI_SUB_ID_W                      V3REGH(0x2e)
#define V3PDC_PCI_ROM_BASE                      V3REGW(0x30)
#define V3PDC_PCI_CAPABLITY_B           V3REGB(0x34)
#define V3PDC_PCI_BPARM                         V3REGW(0x3c)
#define V3PDC_PM_CAP_ID_B                       V3REGB(0x40)
#define V3PDC_PM_NEXT_ID_B                      V3REGB(0x41)
#define V3PDC_PM_CAP_W                          V3REGH(0x42)
#define V3PDC_PM_CRS_W                          V3REGH(0x44)
#define V3PDC_PM_DATA_B                         V3REGB(0x47)
#define V3PDC_PM_PWR_CON                        V3REGW(0x48)
#define V3PDC_PM_PWR_DIS                        V3REGW(0x4c)
#define V3PDC_PCI_MEM_MAP0                      V3REGW(0x50)
#define V3PDC_PCI_MEM_MAP1                      V3REGW(0x54)
#define V3PDC_PCI_BUS_CFG                       V3REGW(0x5c)
#define V3PDC_SDRAM_MA_W                        V3REGH(0x60)
#define V3PDC_SDRAM_CMD_W                       V3REGH(0x62)
#define V3PDC_SDRAM_CFG                         V3REGW(0x64)
#define V3PDC_SDRAM_BANK0                       V3REGW(0x68)
#define V3PDC_SDRAM_BANK1                       V3REGW(0x6C)
#define V3PDC_SDRAM_BANK2                       V3REGW(0x70)
#define V3PDC_SDRAM_BANK3                       V3REGW(0x74)
#define V3PDC_SYSTEM_B                          V3REGB(0x78)
#define V3PDC_T_CY_B                            V3REGB(0x7B)
#define V3PDC_LB_BUS_CFG                        V3REGW(0x7C)
#define V3PDC_HS_CAP_ID_B                       V3REGB(0x80)
#define V3PDC_HS_NEXT_ID_B                      V3REGB(0x81)
#define V3PDC_HS_CSR_B                          V3REGB(0x82)
#define V3PDC_PCU_SUB0                          V3REGW(0x84)
#define V3PDC_PCU_SUB1                          V3REGW(0x88)
#define V3PDC_PCU_SUB2                          V3REGW(0x8C)
#define V3PDC_PCU_TC_WR0                        V3REGW(0x94)
#define V3PDC_PCU_TC_WR1                        V3REGW(0x98)
#define V3PDC_PCU_TC_WR2                        V3REGW(0x9C)
#define V3PDC_PCU_TC_WR3                        V3REGW(0xA0)
#define V3PDC_PCU_TC_WR4                        V3REGW(0xA4)
#define V3PDC_PCU_TC_RD0                        V3REGW(0xAC)
#define V3PDC_PCU_TC_RD1                        V3REGW(0xB0)
#define V3PDC_PCU_TC_RD2                        V3REGW(0xB4)
#define V3PDC_PCU_TC_RD3                        V3REGW(0xB8)
#define V3PDC_PCU_TC_RD4                        V3REGW(0xBC)
#define V3PDC_INT_CFG0                          V3REGW(0xC4)
#define V3PDC_INT_CFG1                          V3REGW(0xC8)
#define V3PDC_INT_CFG2                          V3REGW(0xCC)
#define V3PDC_INT_CFG3                          V3REGW(0xD0)
#define V3PDC_INT_STAT                          V3REGW(0xD4)
#define V3PDC_IOS                                       V3REGW(0xD8)
#define V3PDC_WD_HBI_W                          V3REGH(0xDC)
#define V3PDC_TIMER_DATA0                       V3REGW(0xE0)
#define V3PDC_TIMER_DATA1                       V3REGW(0xE4)
#define V3PDC_TIMER_CTL0_W                      V3REGH(0xE8)
#define V3PDC_TIMER_CTL1_W                      V3REGH(0xEA)


/*********************************************************************
 *
 * This section defines some common tables by the registers
 *
 ********************************************************************/

/*
 * PCI Vendor ID
 * - Offset 00h, Size 16 bits
 */
#define V3_VENDOR_ID                            0x11b0          /* V3 PCI Vendor ID */

/*
 * PCI Device ID
 * - Offset 02h, Size 16 bits
 */
#define V960PBC                                         0x1                     /* V3 Device ID for V960PBC */
#define V961PBC                                         0x2                     /* V3 Device ID for V961PBC */
#define V962PBC                                         0x4                     /* V3 Device ID for V962PBC */
#define V292PBC                                         0x10            /* V3 Device ID for V292PBC */
#define V320USC                                         0x100           /* V3 Device ID for V320USC */
#define V320USC_5                                       0x101           /* V3 Device ID for V320USC */
                                                                                                /* MIPS mode 5 bit SYSCMD   */ 
#define V320USC_SH3                                     0x102           /* V3 Device ID for V320USC */
                                                                                                /* SH3 mode */ 
#define V320USC_SH4                                     0x103           /* V3 Device ID for V320USC */
                                                                                                /* SH4 mode */ 
#define V370PDC                                         0x200           /* V3 Device ID for V370PDC */

/*
 * PCI Bus Parameters Register
 * - Offset 3ch, Size 32 bits
 */
#define INTERRUPT_PIN_DISABLE           0x0                     /* Disabled */
#define INTERRUPT_PIN_INTA                      0x1                     /* Use INTA */
#define INTERRUPT_PIN_INTB                      0x2                     /* Use INTA */
#define INTERRUPT_PIN_INTC                      0x3                     /* Use INTA */
#define INTERRUPT_PIN_INTD                      0x4                     /* Use INTA */

/*
 * PCI Base Address for Peripheral Access 
 * - Offset 1ch, Size 32 bits
 * PCI Intelligent I/O Address Translation Unit Local Bus Address Map Register
 * - Offset ??h, Size 32 bits
 */
#define BYTE_SWAP_NO                            0x0                     /* No swap 32 bits */
#define BYTE_SWAP_16                            0x1                     /* 16 bits */
#define BYTE_SWAP_8                                     0x2                     /* 8 bits */
#define BYTE_SWAP_AUTO                          0x3                     /* Auto swap use BE[3:0]   */
#define APERTURE_SIZE_1M                        0x0                     /* Aperture size of 1 MB   */
#define APERTURE_SIZE_2M                        0x1                     /* Aperture size of 2 MB   */
#define APERTURE_SIZE_4M                        0x2                     /* Aperture size of 4 MB   */
#define APERTURE_SIZE_8M                        0x3                     /* Aperture size of 8 MB   */
#define APERTURE_SIZE_16M                       0x4                     /* Aperture size of 16 MB  */
#define APERTURE_SIZE_32M                       0x5                     /* Aperture size of 32 MB  */
#define APERTURE_SIZE_64M                       0x6                     /* Aperture size of 64 MB  */
#define APERTURE_SIZE_128M                      0x7                     /* Aperture size of 128 MB */
#define APERTURE_SIZE_256M                      0x8                     /* Aperture size of 256 MB */
#define APERTURE_SIZE_512M                      0x9                     /* Aperture size of 512 MB */
#define APERTURE_SIZE_1G                        0xa                     /* Aperture size of 1 GB   */

/*
 * Enumerate bits 0-31 for Jungo layer
 */

#define BIT0 = 0x00000001,
#define BIT1 = 0x00000002,
#define BIT2 = 0x00000004,
#define BIT3 = 0x00000008,
#define BIT4 = 0x00000010,
#define BIT5 = 0x00000020,
#define BIT6 = 0x00000040,
#define BIT7 = 0x00000080,
#define BIT8 = 0x00000100,
#define BIT9 = 0x00000200,
#define BIT10 = 0x00000400,
#define BIT11 = 0x00000800,
#define BIT12 = 0x00001000,
#define BIT13 = 0x00002000,
#define BIT14 = 0x00004000,
#define BIT15 = 0x00008000,
#define BIT16 = 0x00010000,
#define BIT17 = 0x00020000,
#define BIT18 = 0x00040000,
#define BIT19 = 0x00080000,
#define BIT20 = 0x00100000,
#define BIT21 = 0x00200000,
#define BIT22 = 0x00400000,
#define BIT23 = 0x00800000,
#define BIT24 = 0x01000000,
#define BIT25 = 0x02000000,
#define BIT26 = 0x04000000,
#define BIT27 = 0x08000000,
#define BIT28 = 0x10000000,
#define BIT29 = 0x20000000,
#define BIT30 = 0x40000000,
#define BIT31 = 0x80000000

#ifdef _V3PDCREG_H_DATA_STRUCTURE_L_

/*
 * Structure definition for PDC registers
 * The registers with multiple words or bytes defined
 * use the register that is at a multiple of four as
 * the name. ie PCI_VENDOR contains the vendor identifier. 
 */

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD pci_vendor :16;           /* vendor id */
                DWORD pci_device :16;           /* device id */
        } _bit; 
} PCI_VENDOR;

typedef union
{
        DWORD _dword;
        struct
        {                               /* PCI CMD                                                      */
                DWORD io_en             :1;                     /* I/O access enable                            */
                DWORD mem_en    :1;                     /* memory access enable                         */
                DWORD master_en :1;                     /* PCI master enable                            */
                DWORD rfu1              :1;
                DWORD mwi_en    :1;                     /* memory write and invalidate          */
                DWORD rfu2              :1;
                DWORD par_en    :1;                     /* parity enable                                        */
                DWORD rfu3              :1;
                DWORD serr_en   :1;                     /* system error                                         */
                DWORD fbb_en    :1;                     /* fast back to back enable                     */
                DWORD rfu4              :6;
                                            /* PCI STAT                                                 */
                DWORD rfu5              :4;
                DWORD new_cap   :1;                     /* new capabilities                                     */
                DWORD rfu6              :1;
                DWORD udf               :1;                     /* user defined features                        */
                DWORD fast_back :1;                     /* fast back to back target enable      */
                DWORD par_rep   :1;                     /* data parity error report                     */
                DWORD devsel    :2;                     /* device select timing                         */
                DWORD rfu7              :1;
                DWORD t_abort   :1;                     /* target abort                                         */
                DWORD m_abort   :1;                     /* master abort                                         */
                DWORD sys_err   :1;                     /* system error                                         */
                DWORD par_err   :1;                     /* parity error                                         */
        } _bit; 
} PCI_CMD;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD vrev              :4;                     /* V3 revision ID                                       */
                DWORD urev              :4;                     /* user revision ID                                     */
                DWORD prog_if   :8;                     /* PCI programming interface code       */
                DWORD sub_class :8;                     /* PCI subclass code                            */
                DWORD base_class :8;            /* PCI base class code                          */
        } _bit;
} PCI_CC_REV;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD line_size :8;                     /* cache line size                                      */
                DWORD ltl               :3;                     /* unimplemented latency timer bits */
                DWORD lt                :5;                     /* latency timer                                        */
                DWORD hdr_type  :8;                     /* unimplemented header type            */
                DWORD bist              :8;                     /* unimplemented builtin self test      */
        } _bit;
} PCI_HDR_CFG;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;
                DWORD type              :2;
                DWORD prefetch  :1;
                DWORD rfu               :16;
                DWORD base              :12;
        } _bit;
} PCI_MEM_BASEX;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;
                DWORD type              :2;
                DWORD prefetch  :1;
                DWORD rfu               :2;
                DWORD enable    :1;
                DWORD reg_en    :1;
                DWORD rfu1              :1;
                DWORD adr_base  :23;
        } _bit;
} PCI_REG_BASE;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;
                DWORD type              :2;
                DWORD prefetch  :1;
                DWORD size              :4;
                DWORD base              :24;
        } _bit;
} PCI_PCU_BASE;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD cis               :32;
        } _bit;
} PCI_CIS;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD pci_sub_vendor :16;       /* subsystem vendor id */
                DWORD pci_sub_device :16;       /* subsystem device id */
        } _bit; 
} PCI_SUB_VENDOR;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;             /* expansion ROM enable */
                DWORD rfu                       :2;
                DWORD size                      :2;
                DWORD map                       :8;
                DWORD base                      :16;    /* expansion ROM base address */
        } _bit; 
} PCI_ROM_BASE;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD offset            :8;
                DWORD rfu                       :24;
        } _bit; 
} PCI_CAPABLITY;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD int_line          :8;             /* interrupt line */
                DWORD int_pin           :3;             /* interrupt pin */
                DWORD rfu                       :5;
                DWORD min_gnt           :8;             /* minimum grant */
                DWORD max_lat           :8;             /* maximum latancy */
        } _bit; 
} PCI_BPARAM;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD id                        :8;
                DWORD offset            :8;
                DWORD pm_ver            :3;
                DWORD pme_clk           :1;
                DWORD aux_pwr           :1;
                DWORD dsi                       :1;
                DWORD rfu1                      :3;
                DWORD d1_supt           :1;
                DWORD d2_supt           :1;
                DWORD pme_supt          :4;
                DWORD pme_cold          :1;
        } _bit; 
} PM_CAP_ID;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD pwr_state         :2;
                DWORD rfu1                      :6;
                DWORD pme_en            :1;
                DWORD data_sel          :4;
                DWORD data_scale        :2;
                DWORD pme_stat          :1;
                DWORD rfu                       :8;
                DWORD data                      :8;
        } _bit; 
} PM_CRS;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD data_d0           :8;
                DWORD data_d1           :8;
                DWORD data_d2           :8;
                DWORD data_d3           :8;
        } _bit; 
} PM_PWR_CON;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD data_d0           :8;
                DWORD data_d1           :8;
                DWORD data_d2           :8;
                DWORD data_d3           :8;
        } _bit; 
} PM_PWR_DIS;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;
                DWORD reg_en            :1;
                DWORD rfu                       :1;
                DWORD rd_post_inh       :1;
                DWORD size                      :4;
                DWORD swap                      :2;
                DWORD rfu1                      :2;
                DWORD pci_rd_mb         :2;
                DWORD pci_wr_mb         :2;
                DWORD w_flush           :1;
                DWORD rfu2                      :3;
                DWORD map_adr           :10;
                DWORD rfu3                      :2;
        } _bit; 
} PCI_MEM_MAPX;


typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :8;
                DWORD cfg_retry         :1;
                DWORD pci_inh           :1;
                DWORD rfu2                      :6;
                DWORD pbrst_max         :2;
                DWORD rfu3                      :3;
                DWORD trdy_stop         :1;
                DWORD rfu4                      :2;
                DWORD pcu_swap          :2;
                DWORD rfu5                      :5;
                DWORD fast_scl          :1;
        } _bit; 
} PCI_BUS_CFG;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD ma                        :15;
                DWORD rfu1                      :1;
                DWORD cmd_ipr           :1;
                DWORD cs_sel            :4;
                DWORD cmd_type          :3;
                DWORD rfu3                      :8;
        } _bit; 
} SDRAM_MA;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD t_cas_rd          :2;
                DWORD rfu1                      :4;
                DWORD t_rcd                     :2;
                DWORD t_rp                      :2;
                DWORD t_ras                     :2;
                DWORD t_dpl                     :1;
                DWORD rfu2                      :8;
                DWORD ref_scale         :1;
                DWORD ref_ndiv          :6;
                DWORD rfu3                      :4;
        } _bit; 
} DRAM_CFG;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;
                DWORD protect           :1;
                DWORD rfu1                      :2;
                DWORD size                      :4;
                DWORD row_mux           :3;
                DWORD rfu2                      :1;
                DWORD col_mux           :3;
                DWORD rfu3                      :4;
                DWORD offset            :11;
                DWORD rfu4                      :2;
        } _bit; 
} DRAM_BLKX;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD sprom_en          :1;
                DWORD sda_in            :1;
                DWORD sda_out           :1;
                DWORD scl                       :1;
                DWORD loo_en            :1;
                DWORD cfg_lock          :1;
                DWORD lock                      :1;
                DWORD rst_out           :1;
                DWORD rfu                       :16;
                DWORD t_cy                      :8;
        } _bit; 
} SYSTEM;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :21;
                DWORD i960_rdy          :1;
                DWORD clkout_dis        :1;
                DWORD ram_dis           :1;
                DWORD rfu2                      :4;
                DWORD mb_lt                     :4;
        } _bit; 
} LB_BUS_CFG;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD id                        :8;
                DWORD offset            :8;
                DWORD rfu1                      :1;
                DWORD eim                       :1;
                DWORD rfu2                      :1;
                DWORD loo                       :1;
                DWORD rfu3                      :2;
                DWORD ext                       :1;
                DWORD ins                       :1;
                DWORD rfu4                      :8;
        } _bit; 
} HS_CAP_ID;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD w_flush0          :2;
                DWORD w_flush1          :2;
                DWORD rfu1                      :3;
                DWORD one_rd_buf        :1;
                DWORD lb_rd_pci         :2;
                DWORD rfu2                      :4;
                DWORD lb_sr_pci         :2;
                DWORD rfu3                      :8;
                DWORD t_cy                      :8;
        } _bit; 
} LB_PCI_CTL;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :4;
                DWORD size                      :4;
                DWORD rfu2                      :12;
                DWORD sub                       :8;
                DWORD rfu3                      :4;
        } _bit; 
} PCU_SUBX;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD t_cy_end          :5;
                DWORD rfu1                      :3;
                DWORD t_cs_end          :5;
                DWORD rfu2                      :1;
                DWORD width                     :2;
                DWORD t_mdry            :5;
                DWORD rfu3                      :1;
                DWORD mrdy_mode         :2;
                DWORD t_start           :3;
                DWORD rfu4                      :1;
                DWORD t_burst           :2;
                DWORD rfu5                      :1;
                DWORD wr_en                     :1;
        } _bit; 
} PCU_TC_WRX;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD t_cy_end          :5;
                DWORD rfu1                      :3;
                DWORD t_cs_end          :5;
                DWORD rfu2                      :1;
                DWORD t_cy_en           :1;
                DWORD wr_pol            :1;
                DWORD t_mrdy            :5;
                DWORD rfu3                      :1;
                DWORD mrdy_mode         :2;
                DWORD t_start           :3;
                DWORD rfu5                      :1;
                DWORD t_burst           :2;
                DWORD rfu6                      :1;
                DWORD rd_en                     :1;
        } _bit; 
} PCU_TC_RDX;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :8;
                DWORD int0                      :1;
                DWORD int1                      :1;
                DWORD int2                      :1;
                DWORD int3                      :1;
                DWORD timer0            :1;
                DWORD timer1            :1;
                DWORD rfu2                      :1;
                DWORD hsenum            :1;
                DWORD rfu3                      :4;
                DWORD pwr_state         :1;
                DWORD hbi                       :1;
                DWORD wdi                       :1;
                DWORD rfu4                      :1;
                DWORD pslave_pi         :1;
                DWORD rfu5                      :3;
                DWORD sdram_di          :1;
                DWORD mode                      :1;
                DWORD di0                       :1;
                DWORD di1                       :1;
        } _bit; 
} INT_CFGX;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :8;
                DWORD int0                      :1;
                DWORD int1                      :1;
                DWORD int2                      :1;
                DWORD int3                      :1;
                DWORD timer0            :1;
                DWORD timer1            :1;
                DWORD rfu2                      :1;
                DWORD hsenum            :1;
                DWORD rfu3                      :4;
                DWORD pwr_state         :1;
                DWORD hbi                       :1;
                DWORD wdi                       :1;
                DWORD rfu4                      :1;
                DWORD pslave_pi         :1;
                DWORD rfu5                      :3;
                DWORD sdram_di          :1;
                DWORD mode                      :1;
                DWORD di0                       :1;
                DWORD di1                       :1;
        } _bit; 
} INT_STAT;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD ic0                       :2;
                DWORD ic1                       :2;
                DWORD ic2                       :2;
                DWORD ic3                       :2;
                DWORD ic4                       :2;
                DWORD ic5                       :2;
                DWORD ic6                       :2;
                DWORD ic7                       :2;
                DWORD ic8                       :2;
                DWORD ic9                       :2;
                DWORD ic10                      :2;
                DWORD ic11                      :2;
                DWORD rfu                       :8;
        } _bit; 
} IOS;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD wd_tc                     :8;
                DWORD hb_tc                     :10;
                DWORD rfu1                      :1;
                DWORD test                      :1;
                DWORD wd_init           :1;
                DWORD prescale          :1;
                DWORD rfu2                      :1;
                DWORD wd_en                     :1;
                DWORD rfu3                      :8;
        } _bit; 
} WD_HBI;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD data                      :32;
        } _bit; 
} TIMER_DATAX;

typedef union
{
        USHORT _word;
        struct
        {
                DWORD ti_mode           :2;
                DWORD cnt_en            :2;
                DWORD trg                       :2;
                DWORD rfu1                      :2;
                DWORD to_mode           :3;
                DWORD dltch                     :2;
                DWORD rfu2                      :2;
                DWORD enable            :1;
        } _bit;
} TIMER_CTLX;

typedef union
{
        DWORD _dword;
        struct {
                TIMER_CTLX      timer0;
                TIMER_CTLX      timer1;
        } _struct;
} TIMER_CTL;

/*
 * PCI Configuration registers structures
 */
typedef struct 
{
        PCI_VENDOR              _pci_vendor;
        PCI_CMD                 _pci_cmd;
        PCI_CC_REV              _pci_cc_rev;
        PCI_HDR_CFG             _pci_io_cfg;
        PCI_MEM_BASEX   _pci_mem_base0;
        PCI_MEM_BASEX   _pci_mem_base1;
        PCI_REG_BASE    _pci_reg_base;
        PCI_PCU_BASE    _pci_pcu_base;
        DWORD                   _rfu1[2];       
        PCI_CIS                 _pci_cis;
        PCI_SUB_VENDOR  _pci_sub_vendor;        
        PCI_ROM_BASE    _pci_rom_base;
        PCI_CAPABLITY   _pci_capablity;
        DWORD                   _rfu2[1];       
        PCI_BPARAM              _pci_bparam;
        PM_CAP_ID               _pm_cap_id;
        PM_CRS                  _pm_crs;
        PM_PWR_CON              _pm_pwr_con;
        PM_PWR_DIS              _pm_pwr_dis;
        PCI_MEM_MAPX    _pci_mem_map0;
        PCI_MEM_MAPX    _pci_mem_map1;
        DWORD                   _rfu3[1];       
        PCI_BUS_CFG             _pci_bus_cfg;           
        SDRAM_MA                _sdram_ma;
        DRAM_CFG                _dram_cfg;
        DRAM_BLKX               _dram_bank0;
        DRAM_BLKX               _dram_bank1;
        DRAM_BLKX               _dram_bank2;
        DRAM_BLKX               _dram_bank3;
        SYSTEM                  _system;
        LB_BUS_CFG              _lb_bus_cfg;
        HS_CAP_ID               _hs_cap_id;
        PCU_SUBX                _pcu_sub0;
        PCU_SUBX                _pcu_sub1;
        PCU_SUBX                _pcu_sub2;
        DWORD                   _rfu5[1];
        PCU_TC_WRX              _pcu_tc_wr0;
        PCU_TC_WRX              _pcu_tc_wr1;
        PCU_TC_WRX              _pcu_tc_wr2;
        PCU_TC_WRX              _pcu_tc_wr3;
        PCU_TC_WRX              _pcu_tc_wr4;
        DWORD                   _rfu6[1];       
        PCU_TC_RDX              _pcu_tc_rd0;
        PCU_TC_RDX              _pcu_tc_rd1;
        PCU_TC_RDX              _pcu_tc_rd2;
        PCU_TC_RDX              _pcu_tc_rd3;
        PCU_TC_RDX              _pcu_tc_rd4;
        DWORD                   _rfu7[1];
        INT_CFGX                _int_cfg0;
        INT_CFGX                _int_cfg1;
        INT_CFGX                _int_cfg2;
        INT_STAT                _int_stat;
        IOS                             _ios;
        WD_HBI                  _wd_hbi;
        TIMER_DATAX             _timer_data0;
        TIMER_DATAX             _timer_data1;
        TIMER_CTL               _timer_ctl;                             /* control for both timers */
} PDC_REG;

#endif /* _V3PDCREG_H_DATA_STRUCTURE_L_ */

#ifdef __cplusplus
}
#endif

#endif /* _V3PDCREG_H_ */
