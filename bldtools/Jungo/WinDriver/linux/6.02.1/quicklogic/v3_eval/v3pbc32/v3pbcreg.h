/*********************************************************************
 **
 * Module: V3PBCDRV
 **
 * File Name: v3pbcreg.h
 **
 * Authors: Phil Sikora
 **
 * Copyright (c) 1997-1999 V3 Semiconductor. All rights reserved.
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
 **
 * Description:
 **
 * This is the header file for the registers in V3 PBC family of devices.
 * There are two basic approaches to accessing registers, one approach
 * has a known base address of the registers to which an offset is added,
 * for each access.
 * The second approach is to map a data structure matching the registers
 * to the physical device.  Writing and reading values from this data
 * structure has the effect of accessing the physical device's registers.
 * For convenience both methods are supported from this include file.
 * The sturcture method also has  both the normal and the I2O register
 * configurations defined.
 *
 * Equates in this file are for the most recent stepping of the PCI
 * bridge devices, check the data sheets for older steppings.
 **
 * This include file CAN support three basic modes each of which may
 * have a little and big endian offset and/or data structures.
 * Check the _V3PBCREG_H_MODE_XX_ defines determine exactly what is
 * currently supported.
 **
 ********************************************************************/

#ifndef _V3PBCREG_H_
#define _V3PBCREG_H_

#ifdef __cplusplus
extern "C" {
#endif

#define V3PBCREG_VER 106
#define V3PBCREG_VER_STR "V3 Semiconductor (c) 1997-1999 V3PBCREG Version 1.06"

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
 * #define _V3PBCREG_H_AL_
 * The Windows Visual "C" enviroment
 * - little endian (only) register offsets
 * - PBC base address plus register offset mode
 * - PBC data structure mapped on to the physical address of the PBC
 **
 * #define _V3PBCREG_H_AB_
 * - big endian is un-tested at this point
 * - no data structures defined
 **
 * #define _V3PBCREG_H_BL_
 * The MIPs assembler enviroment
 * - Same as mode A but never to have data sturcture access
 * - little endian register offsets
 * - PBC base address plus register offset mode
 **
 * #define _V3PBCREG_H_BB_
 * - Same as mode A but never to have data sturcture access
 * - big endian register offsets (is un-tested at this point)
 ** 
 * #define _V3PBCREG_H_CL_
 * The MIPs "C" complier enviroment PMON
 * - little endian register offsets
 * - PBC base address plus register offset mode
 *   Note: The register equate is both base and offset, creating a
 *   pointer to the register in memory. (No function call)
 * - PBC data structure mapped on to the physical address of the PBC
 * Must call the v3pbcreg_init_base() function to initialize the base
 * address of PBC variable defined in this include file. 
 * #define _V3PBCREG_H_CB_
 * - big endian is un-tested at this point
 * - no data structures defined
 */  

/* Mode A - Little Endian */
#ifdef _V3PBCREG_H_AL_

#define V3REGW(x)               (x)
#define V3REGH(x)               (x)
#define V3REGB(x)               (x)
#define _V3PBCREG_H_DATA_STRUCTURE_L_
#endif

/* Mode B - Little Endian */
#ifdef _V3PBCREG_H_BL_

#define V3REGW(x)               (x)
#define V3REGH(x)               (x)
#define V3REGB(x)               (x)
#endif

/* Mode B - Big Endian */
#ifdef _V3PBCREG_H_BB_

#define V3REGW(x)               (x)
#define V3REGH(x)               ((x)^2)
#define V3REGB(x)               ((x)^3)
#endif


/* Mode C - Little Endian */
#ifdef _V3PBCREG_H_CL_

/* To use this mode the v3pbcreg_init_base() function must be */
/* called with the non-cached address of the PBC internal registers */

extern char *_v3pbcp;

#define V3REGW(x)               *(volatile unsigned long *)(_v3pbcp + (x))
#define V3REGH(x)               *(volatile unsigned short *)(_v3pbcp + (x))
#define V3REGB(x)               *(volatile unsigned char *)(_v3pbcp + (x))      
#define _V3PBCREG_H_DATA_STRUCTURE_L_
#endif

/* Mode C - Big Endian */
#ifdef _V3PBCREG_H_CB_

/* To use this mode the v3pbcreg_init_base() function must be */
/* called with the non-cached address of the PBC internal registers */

extern char *_v3pbcp;

#define V3REGW(x)               *(volatile unsigned long *)(_v3pbcp + (x))
#define V3REGH(x)               *(volatile unsigned short *)(_v3pbcp + ((x)^2))
#define V3REGB(x)               *(volatile unsigned char *)(_v3pbcp + ((x)^3))
#endif

/*
 * PCI Vendor ID
 * - Offset 00h, Size 16 bits
 */

/*
:q * PCI Device ID
 * - Offset 02h, Size 16 bits
 */

/*
 * PCI Command Register
 * - Offset 04h, Size 16 bits
 */
#define PCI_CMD_W_IO_EN                         0x0001          /* I/O access */
#define PCI_CMD_W_MEM_EN                        0x0002          /* Memory access */
#define PCI_CMD_W_MASTER_EN                     0x0004          /* PCI Master */
#define PCI_CMD_W_PAR_EN                        0x0040          /* Parity error */
#define PCI_CMD_W_SERR_EN                       0x0100          /* System error */
                                                                        /* If PAR_EN is enabled then SERR is  */
                                                                        /* driven in response to parity error */
#define PCI_CMD_W_FBB_EN                        0x0200          /* Fast back to back */
                                                                        /* transfers when Bus Master     */

/*
 * PCI Status Register
 * - Offset 06h, Size 16 bits
 */
#define PCI_STAT_W_FAST_BACK            0x0008          /* Fast Back to Back Target */
                                                                        /* - Used to indicate ability of this   */
                                                                        /* device to other Bus Masters          */
#define PCI_STAT_W_PAR_REP                      0x0010          /* Data Parity Report when    */
                                                                        /* PBC is a Bus Master and PERR is driven */
#define PCI_STAT_W_DEVSEL_MASK          0x0600          /* 10-9 Bits Device Select */
                                                                        /* Timing                              */
#define PCI_STAT_W_DEVSEL_SHIFT 9

#define PCI_STAT_W_T_ABORT                      0x1000          /* Target Abort - set in */
                                                                        /* response to a target abort detected */
                                                                        /* while PBC was a Bus Master          */
#define PCI_STAT_W_M_ABORT                      0x2000          /* Master Abort - set in   */
                                                                        /* response to a master abort detected */
                                                                        /* while PBC was a Bus Master          */
#define PCI_STAT_W_SYS_ERR                      0x4000          /* System Error - set in */
                                                                        /* response to a system error on the */
                                                                        /* SERR pin                          */
#define PCI_STAT_W_PAR_ERR                      0x8000          /* Parity Error - set in */
                                                                        /* response to a parity error on the */
                                                                        /* PCI bus                           */

/*
 * PCI Class and Revision Register
 * - Offset 08h, Size 32 bits
 */
#define PCI_CC_REV_VREV_MASK            0x0000000f      /* 3-0 Bits Stepping ID  */
                                                                        /* Rev A = 0,Rev B0 = 1, Rev B1 = 2, */
                                                                        /* Rev B2 = 3 */
#define PCI_CC_REV_VREV_SHIFT           0

#define PCI_CC_REV_UREV_MASK            0x000000f0      /* 7-4 Bits User Revision ID */
                                                                        /* user definable for system revisions   */
#define PCI_CC_REV_UREV_SHIFT           4

#define PCI_CC_REV_PROG_IF_MASK         0x0000ff00      /* 15-8 Bits PCI Programming */
                                                                        /* Interface code                        */
#define PCI_CC_REV_PROG_IF_SHIFT        8

#define PCI_CC_REV_SUB_CLASS_MASK       0x00ff0000      /* 23-16 Bits PCI Sub Class */
#define PCI_CC_REV_SUB_CLASS_SHIFT      16

#define PCI_CC_REV_BASE_CLASS_MASK      0xff000000      /* 32-24 Bits PCI Base Class */
#define PCI_CC_REV_BASE_CLASS_SHIFT 24

/*
 * PCI Header and Configuration Register
 * - Offset 0ch, Size 32 bits
 */
#define PCI_HDR_CFG_LINE_SIZE_MASK      0x000000ff      /* Cache Line Size */
#define PCI_HDR_CFG_LINE_SIZE_SHIFT     0

#define PCI_HDR_CFG_LTL_MASK            0x00000700      /* 10-8 Bits Latency Timer */
                                                                        /* lower bits unimplemented            */
#define PCI_HDR_CFG_LTL_SHIFT           8

#define PCI_HDR_CFG_LT_MASK                     0x0000f800      /* 15-11 Bits Latency Timer */
                                                                        /*  multiple 8 clocks                   */
#define PCI_HDR_CFG_LT_SHIFT            11

#define PCI_HDR_CFG_HDR_TYPE_MASK       0x00ff0000      /* 23-16 Bits Header Type */
                                                                        /* unimplemented                      */
#define PCI_HDR_CFG_HDR_TYPE_SHIFT      16

#define PCI_HDR_CFG_BIST_MASK           0xff000000      /* 31-24 Bits Built In */
                                                                        /* Self-Test                       */
#define PCI_HDR_CFG_BISTH_SHIFT         24

/*
 * PCI Access to Internal PBC Registers
 * - Offset 10h, Size 32 bits
 * - Offset 18h, Size 32 bits (I2O mode)
 */
/* Previously defined PCI_IO_BASE, PCI_BASE0, and PCI_BASE1 */
#define PCI_IO_BASE_IO                          0x00000001      /* I/O 1 - I/O space */
                                                                        /* 0 - Memory Space              */
#define PCI_IO_BASE_TYPE_MASK           0x00000006      /* 2-1 Bits Address range */
                                                                        /* type                               */
#define PCI_IO_BASE_TYPE_SHIFT          1                       /* 0 - device can be mapped */
                                                                        /* any where in a 32 bit address space  */
#define PCI_IO_BASE_PREFETCH            0x00000008      /* Prefetchable - no effect */
#define PCI_IO_BASE_ADR_BASE_MASK       0xffffff00      /* 31-8 Bits Base address */
#define PCI_IO_BASE_ADR_BASE_SHIFT      8

/*
 * PCI Intelligent I/O Address Registers
 * - Offset 10h, Size 32 bits
 */
#define PCI_I2O_BASE_IO                         0x00000001      /* I/O 1 - I/O space */
                                                                        /* 0 - Memory space              */
#define PCI_I20_BASE_TYPE                       0x00000006      /* 2-1 Bits Address range */
                                                                        /* type                               */
#define PCI_I2O_BASE_TYPE_SHIFT         1                       /* 0 - device can be mapped */
                                                                        /* any where in a 32 bit address space  */
#define PCI_I2O_BASE_PREFETCH           0x00000008      /* Prefetchable reads */
#define PCI_I2O_BASE_ADR_BASE_MASK      0xfff00000      /* 31-20 Bits Base address */
                                                                        /* of ATU                              */
#define PCI_I2O_BASE_ADR_BASE_SHIFT     20

/*
 * PCI to Local Bus Apertures Zero and One Registers
 * - Offset 14h, Size 32 bits
 * - Offset 18h, Size 32 bits
 * - PCI_BASE1 disabled in I2O mode
 */
#define PCI_BASEX_IO                            0x00000001      /* I/O 1 - I/O space */
                                                                        /* 0 - Memory space              */
#define PCI_BASEX_TYPE                          0x00000006      /* 2-1 Bits Address range */
                                                                        /* type                               */
#define PCI_BASEX_TYPE_SHIFT            1
#define PCI_BASE_PREFETCH                       0x00000008      /* Prefetchable reads */
#define PCI_BASEX_ADR_BASE_MASK         0xfff00000      /* 31-20 Bits Base address */
#define PCI_BASEX_ADR_BASE_SHIFT        20

/*
 * PCI to Local Bus Aperture BASE0 Register
 * - Offset 14h, Size 32 bits
 */
#define PCI_BASE0_ADR_BASEL_MASK        0x000fff00      /* 19-8 Bits Lower order */
                                                                        /* address                           */
#define PCI_BASE0_ADR_BASEL_SHIFT       8

/*
 * PCI to Local Bus Aperture BASE1 Register
 * - Offset 18h, Size 32 bits
 */
#define PCI_BASE1_DOS_MEM_MASK          0x00000700      /* 10-8 Bits DOS Mode */
                                                                        /* memory size                    */
#define PCI_BASE1_DOS_MEM_SHIFT         8
#define PCI_BASE1_ADR_BASEL_MASK        0x000fc000      /* 19-14 Bits Lower order */
                                                                        /* address                            */
#define PCI_BASE1_ADR_BASEL_SHIFT       14

/*
 * PCI Sub Vendor ID
 * - Offset 2ch, Size 16 bits
 * - This value must be assigned by PCI SIG
 */

/*
 * PCI Sub System ID
 * - Offset 2eh, Size 16 bits
 * - This value is managed by the vendor
 */

/*
 * PCI Read Only Memory Register
 * - Offset 30h, Size 32 bits
 */
#define PCI_ROM_ENABLE                          0x00000001      /* Expansion ROM enable */
#define PCI_ROM_ROM_BASE_MASK           0xfffff000      /* 31-12 Bits Base address */
#define PCI_ROM_ROM_BASE_SHIFT          12

/*
 * PCI Bus Parameters Register
 * - Offset 3ch, Size 32 bits
 */
#define PCI_BPARAM_INT_LINE_MASK        0x000000ff      /* 7-0 Bits Interrupt Line */
#define PCI_BPARAM_INT_LINE_SHIFT       0
#define PCI_BPARAM_INT_PIN_MASK         0x00000700      /* 10-8 Bits Interrupt Pin */
                                                                        /* 0 - disable, 1 - INTA, 2 - INT B    */
                                                                        /* 3 - INT C, 4 - INT C                */
#define PCI_BPARAM_INT_PIN_SHIFT        8
#define PCI_BPARAM_MIN_GRANT_MASK       0x00ff0000      /* 23-16 Bits Minimum Grant */
#define PCI_BPARAM_MIN_GRANT_SHIFT      16
#define PCI_BPARAM_MAX_LAT_MASK         0xff000000      /* 31-24 Bits Maximum Latency */
#define PCI_BPARAM_MAX_LAT_SHIFT        24

/*
 * PCI Bus to Local Bus Address Map Zero and One Registers
 * - Offset 40h, Size 32 bits
 * - Offset 44h, Size 32 bits
 * - PCI_MAP1 disabled in I2O mode
 */
#define PCI_MAPX_ENABLE                         0x00000001      /* Aperture enable */
#define PCI_MAPX_REG_EN                         0x00000002      /* PCI_BASEX register enable */
#define PCI_MAPX_ADR_SIZE_MASK          0x000000f0      /* 7-4 Bits Aperture size */
#define PCI_MAPX_ADR_SIZE_SHIFT         4
#define PCI_MAPX_SWAP_MASK                      0x00000300      /* 9-8 Bits Byte Swap Control */
#define PCI_MAPX_SWAP_SHIFT                     8
#define PCI_MAPX_RD_POST_INH            0x00008000      /* Read Posting Inhibit */
#define PCI_MAPX_MAP_ADR_MASK           0xfff00000      /* 31-20 Bits Local address */
                                                                        /* space                                    */
#define PCI_MAPX_MAP_ADR_SHIFT          20

/*
 * PCI Bus to Local Bus Address Map Zero Registers
 * - Offset 40h, Size 32 bits
 */
#define PCI_MAP0_ROM_SIZE_MASK  0x00000c00              /* 11-10 Bits ROM size */
#define PCI_MAP0_ROM_SIZE_SHIFT 10

/*
 * PCI Intelligent I/O Address Translation Unit Local Bus Address Map Register
 * - Offset 44h, Size 32 bits
 */
#define PCI_I2O_MAP_ENABLE                      0x00000001      /* Aperture enable */
#define PCI_I2O_MAP_REG_EN                      0x00000002      /* PCI_BASE1 register enable */
#define PCI_I2O_MAP_ADR_SIZE_MASK       0x000000f0      /* 7-4 Bits Aperture size */
#define PCI_I2O_MAP_ADR_SIZE_SHIFT      4
#define PCI_I2O_MAP_SWAP_MASK           0x00000300      /* 9-8 Bits Byte swap control */
#define PCI_I2O_MAP_SWAP_SHIFT          8
#define PCI_I2O_MAP_RD_POST_DIS         0x00008000      /* Read post disable */
#define PCI_I20_MAP_MAP_ADR_MASK        0xfff00000      /* 31-20 Bits Map address in */
                                                                                                /* local address space */
#define PCI_I2O_MAP_MAP_ADR_SHIFT       20

/*
 * PCI Interrupt Status Register
 * - Offset 48h, Size 32 bits
 */
#define PCI_INT_STAT_INTB_TO_A          0x00000002      /* INTB Out from INTA Input */
#define PCI_INT_STAT_INTC_TO_A          0x00000004      /* INTC Out from INTA Input */
#define PCI_INT_STAT_INTD_TO_A          0x00000008      /* INTD Out from INTA Input */
#define PCI_INT_STAT_INTA_TO_B          0x00000010      /* INTA Out from INTB Input */
#define PCI_INT_STAT_INTC_TO_B          0x00000040      /* INTC Out from INTB Input */
#define PCI_INT_STAT_INTD_TO_B          0x00000080      /* INTD Out from INTB Input */
#define PCI_INT_STAT_INTA_TO_C          0x00000100      /* INTA Out from INTC Input */
#define PCI_INT_STAT_INTB_TO_C          0x00000200      /* INTB Out from INTC Input */
#define PCI_INT_STAT_INTD_TO_C          0x00000800      /* INTD Out from INTC Input */
#define PCI_INT_STAT_INTA_TO_D          0x00001000      /* INTA Out from INTD Input */
#define PCI_INT_STAT_INTB_TO_D          0x00002000      /* INTB Out from INTD Input */
#define PCI_INT_STAT_INTC_TO_D          0x00004000      /* INTC Out from INTD Input */
#define PCI_INT_STAT_DMA0                       0x01000000      /* DMA channel 0 interrupt */
#define PCI_INT_STAT_DMA1                       0x02000000      /* DMA channel 0 interrupt */
#define PCI_INT_STAT_LOCAL                      0x40000000      /* Local Bus Direct Interrupt */
#define PCI_INT_STAT_MAILBOX            0x80000000      /* Mailbox Interrupt */

/*
 * PCI Interrupt Configuration Register
 * - Offset 4ch, Size 32 bits
 */
#define PCI_INT_CFG_INTA_TO_LB          0x00000001      /* INTA will request local */
                                                                        /* interrupt when input is active      */
#define PCI_INT_CFG_INTB_TO_A           0x00000002      /* INTB will act as interrupt */
                                                                        /* request for INTA output                */
#define PCI_INT_CFG_INTC_TO_A           0x00000004      /* INTC will act as interrupt */
                                                                        /* request for INTA output                */
#define PCI_INT_CFG_INTD_TO_A           0x00000008      /* INTD will act as interrupt */
                                                                        /* request for INTA output                */
#define PCI_INT_CFG_INTA_TO_B           0x00000010      /* INTA will act as interrupt */
                                                                        /* request for INTB output                */
#define PCI_INT_CFG_INTB_TO_LB          0x00000020      /* INTB will request local */
                                                                        /* interrupt when input is active      */
#define PCI_INT_CFG_INTC_TO_B           0x00000040      /* INTC will act as interrupt */
                                                                        /* request for INTB output                */
#define PCI_INT_CFG_INTD_TO_B           0x00000080      /* INTD will act as interrupt */
                                                                        /* request for INTB output                */
#define PCI_INT_CFG_INTA_TO_C           0x00000100      /* INTA will act as interrupt */
                                                                        /* request for INTC output                */
#define PCI_INT_CFG_INTB_TO_C           0x00000200      /* INTB will act as interrupt */
                                                                        /* request for INTC output                */
#define PCI_INT_CFG_INTC_TO_LB          0x00000400      /* INTC will request local */
                                                                        /* interrupt when input is active      */
#define PCI_INT_CFG_INTD_TO_C           0x00000800      /* INTD will act as interrupt */
                                                                        /* request for INTC output                */
#define PCI_INT_CFG_INTA_TO_D           0x00001000      /* INTA will act as interrupt */
                                                                        /* request for INTD output                */
#define PCI_INT_CFG_INTB_TO_D           0x00002000      /* INTB will act as interrupt */
                                                                        /* request for INTD output                */
#define PCI_INT_CFG_INTC_TO_D           0x00004000      /* INTC will act as interrupt */
                                                                        /* request for INTD output                */
#define PCI_INT_CFG_INTD_TO_LB          0x00008000      /* INTD will request local */
                                                                        /* interrupt when input is active      */
#define PCI_INT_CFG_MODE_A_MASK         0x00030000      /* 17-16 Bits INTA interrupt */
                                                                        /* Mode                                  */
#define PCI_INT_CFG_MODE_A_SHIFT        16
#define PCI_INT_CFG_MODE_B_MASK         0x000c0000      /* 19-18 Bits INTB interrupt */
                                                                        /* Mode                                  */
#define PCI_INT_CFG_MODE_B_SHIFT        18
#define PCI_INT_CFG_MODE_C_MASK         0x00300000      /* 21-20 Bits INTB interrupt */
                                                                        /* Mode                                  */
#define PCI_INT_CFG_MODE_C_SHIFT        20
#define PCI_INT_CFG_MODE_D_MASK         0x00c00000      /* 23-22 Bits INTB interrupt */
                                                                        /* Mode                                  */
#define PCI_INT_CFG_MODE_D_SHIFT        22
#define PCI_INT_CFG_DMA0                        0x01000000      /* DMA 0 interrupt enable */
#define PCI_INT_CFG_DMA1                        0x02000000      /* DMA 1 interrupt enable */
#define PCI_INT_CFG_LOCAL                       0x40000000      /* Local bus direct interrupt */
                                                                        /* enable                                 */
#define PCI_INT_CFG_MAILBOX                     0x80000000      /* Mailbox Interrupt enable */

#define PCI_INT_CFG_MASK_INTERRUPTS ~(PCI_INT_CFG_DMA0 | PCI_INT_CFG_DMA1 | PCI_INT_CFG_LOCAL | PCI_INT_CFG_MAILBOX)


/*
 * Local Bus to PCI Bus Aperture Zero and One Registers
 * - Offset 54h, Size 32 bits
 * - Offset 58h, Size 32 bits
 */
#define PCI_BASEX_ENABLE                        0x00000001      /* Aperture enable */
#define PCI_BASEX_REG_EN                        0x00000002      /* PCI_BASE1 register enable */
#define PCI_BASEX_ADR_SIZE_MASK         0x000000f0      /* 7-4 Bits Aperture size */
#define PCI_BASEX_ADR_SIZE_SHIFT        4
#define PCI_BASEX_SWAP_MASK                     0x00000300      /* 9-8 Bits Byte swap control */
#define PCI_BASEX_SWAP_SHIFT            8
#define PCI_BASEX_RD_POST_DIS           0x00008000      /* Read post disable */
#define PCI_BASEX_MAP_ADR_MASK          0xfff00000      /* 31-20 Bits Map address in */
                                                                                                /* local address space */
#define PCI_BASEX_MAP_ADR_SHIFT         20
                                                                                                /* local address space */
/*
 * Local Bus to PCI Bus Address Map Zero and One Register
 * - Offset 5eh, Size 16 bits
 * - Offset 62h, Size 16 bits
 */
#define LB_MAPX_AD_LOW_EN                       0x00000001      /* Low address override */
                                                                                                /* 1 - AD[1:0] = AD_LOW */
                                                                                                /* 0 - AD[1:0] are 0 */
#define LB_MAPX_W_TYPE_MASK                     0x000e          /* 3-1 Bits Access Type */
#define LB_MAPX_W_TYPE_SHIFT            1
#define LB_MAPX_W_MAP_ADR_MASK          0xfff0          /* 15-4  Bits Map Address */
#define LB_MAPX_W_MAP_ADR_SHIFT         4

/*
 * Local Bus to PCI Bus I/O Aperture Address Two Register
 * - Offset 64h, Size 16 bits
 */
#define LB_BASE2_W_ENABLE                       0x0001          /* Aperture enable */
#define LB_BASE2_W_SWAP_MASK            0x00c0          /* 7-6 Bits Byte swap control */
#define LB_BASE2_W_SWAP_SHIFT           6
#define LB_BASE2_W_ADR_BASE_MASK        0xff00          /* 15-8 Bits Map address in */
#define LB_BASE2_W_ADR_BASE_SHIFT       8                       /* local address space */

/*
 * Local Bus to PCI Bus I/O Address Map Register
 * - Offset 66h, Size 16 bits
 */
#define LB_MAP2_W_MAP_ADR_MASK          0xff00          /* 15-8 Bits Map address */
#define LB_MAP2_W_MAP_ADR_SHIFT         8

/*
 * Local Bus Size Register
 * - Offset 68h, Size 32 bits
 */
#define LB_SIZE_REGION_0_MASK           0x00000003      /* 1-0 Bits Local bus width */
                                                                        /* for region 0x00000000 to 0x0fffffff  */
#define LB_SIZE_REGION_0_SHIFT          0
#define LB_SIZE_REGION_1_MASK           0x0000000c      /* 3-2 Bits Local bus width */
                                                                        /* for region 0x10000000 to 0x1fffffff  */
#define LB_SIZE_REGION_1_SHIFT          2
#define LB_SIZE_REGION_2_MASK           0x00000030      /* 5-4 Bits Local bus width */
                                                                        /* for region 0x20000000 to 0x2fffffff  */
#define LB_SIZE_REGION_2_SHIFT          4
#define LB_SIZE_REGION_3_MASK           0x000000c0      /* 7-6 Bits Local bus width */
                                                                        /* for region 0x30000000 to 0x3fffffff  */
#define LB_SIZE_REGION_3_SHIFT          6
#define LB_SIZE_REGION_4_MASK           0x00000300      /* 9-8 Bits Local bus width */
                                                                        /* for region 0x40000000 to 0x4fffffff  */
#define LB_SIZE_REGION_4_SHIFT          8
#define LB_SIZE_REGION_5_MASK           0x00000c00      /* 11-10 Bits Local bus width */
                                                                        /* for region 0x50000000 to 0x5fffffff    */
#define LB_SIZE_REGION_5_SHIFT          10
#define LB_SIZE_REGION_6_MASK           0x00003000      /* 13-12 Bits Local bus width */
                                                                        /* for region 0x60000000 to 0x6fffffff    */
#define LB_SIZE_REGION_6_SHIFT          12
#define LB_SIZE_REGION_7_MASK           0x0000c000      /* 15-14 Bits Local bus width */
                                                                        /* for region 0x70000000 to 0x7fffffff    */
#define LB_SIZE_REGION_7_SHIFT          14
#define LB_SIZE_REGION_8_MASK           0x00030000      /* 17-16 Bits Local bus width */
                                                                        /* for region 0x80000000 to 0x8fffffff    */
#define LB_SIZE_REGION_8_SHIFT          16
#define LB_SIZE_REGION_9_MASK           0x000c0000      /* 19-18 Bits Local bus width */
                                                                        /* for region 0x90000000 to 0x9fffffff    */
#define LB_SIZE_REGION_9_SHIFT          18
#define LB_SIZE_REGION_A_MASK           0x00300000      /* 21-20 Bits Local bus width */                                                                        /* for region 0xa0000000 to 0xafffffff    */
#define LB_SIZE_REGION_A_SHIFT          20
#define LB_SIZE_REGION_B_MASK           0x00c00000      /* 23-22 Bits Local bus width */
                                                                        /* for region 0xb0000000 to 0xbfffffff    */
#define LB_SIZE_REGION_B_SHIFT          22
#define LB_SIZE_REGION_C_MASK           0x03000000      /* 25-24 Bits Local bus width */
                                                                        /* for region 0xc0000000 to 0xcfffffff    */
#define LB_SIZE_REGION_C_SHIFT          24
#define LB_SIZE_REGION_D_MASK           0x0c000000      /* 26-25 Bits Local bus width */
                                                                        /* for region 0xd0000000 to 0xdfffffff    */
#define LB_SIZE_REGION_D_SHIFT          26
#define LB_SIZE_REGION_E_MASK           0x30000000      /* 29-28 Bits Local bus width */
                                                                        /* for region 0xe0000000 to 0xefffffff    */
#define LB_SIZE_REGION_E_SHIFT          28
#define LB_SIZE_REGION_F_MASK           0xc0000000      /* 31-30 Bits Local bus width */
                                                                        /* for region 0xf0000000 to 0xffffffff    */
#define LB_SIZE_REGION_F_SHIFT          30

/*
 * Local Bus I/O Base Register
 * - Offset 6eh, Size 16 bits
 */

/*
 * FIFO Configuration Register
 * - Offset 70h, Size 16 bits
 */
#define FIFO_CFG_W_LB_RD_PCI0_MASK      0x0003          /* 1-0 Bits FIFO Local Bus */
                                                                        /* read from PCI aperture zero         */
#define FIFO_CFG_W_LB_RD_PCI0_SHIFT     0
#define FIFO_CFG_W_LB_RD_PCI1_MASK      0x000c          /* 3-2 Bits FIFO Local Bus */
                                                                        /* read from PCI aperture zero         */
#define FIFO_CFG_W_LB_RD_PCI1_SHIFT     2
#define FIFO_CFG_W_LB_WR_PCI_MASK       0x0030          /* 5-4 Bits FIFO Local Bus */
                                                                        /* write to PCI apertures              */
#define FIFO_CFG_W_LB_WR_PCI_SHIFT      4
#define FIFO_CFG_W_LBRST_MAX_MASK       0x00c0          /* 7-6 Bits Local Bus Max. */
                                                                        /* Burst Size                          */
#define FIFO_CFG_W_LBRST_MAX_SHIFT      6
#define FIFO_CFG_W_PCI_RD_LB0_MASK      0x0300          /* 9-8 Bits Read FIFO fill  */
                                                                        /* strategy for Local Bus Aperture zero */
#define FIFO_CFG_W_PCI_RD_LB0_SHIFT     8
#define FIFO_CFG_W_PCI_RD_LB1_MASK      0x0c00          /* 11-10 Bits Read FIFO fill */
                                                                        /* strategy for Local Bus Aperture one   */
#define FIFO_CFG_W_PCI_RD_LB1_SHIFT     10
#define FIFO_CFG_W_PCI_WR_LB_MASK       0x3000          /* 13-12 Bits Write FIFO */
                                                                        /* drain stategy                     */
#define FIFO_CFG_W_PCI_WR_LB_SHIFT      12
#define FIFO_CFG_W_PBRST_MAX_MASK       0xc000          /* 15-14 Bits PCI bus max. */
                                                                        /* burst size                          */
#define FIFO_CFG_W_PBRST_MAX_SHIFT      14

/*
 * FIFO Priority Control Register
 * - Offset 72h, Size 16 bits
 */
#define FIFO_PRIORITY_W_PCI_RD0_MASK 0x0003             /* 1-0 Bits PCI Read Flush */
                                                                         /* Strategy                           */
#define FIFO_PRIORITY_W_PCI_RD0_SHIFT 0
#define FIFO_PRIORITY_W_PCI_RD1_MASK 0x000c             /* 3-2 Bits PCI Read Flush */
                                                                         /* Strategy                           */
#define FIFO_PRIORITY_W_PCI_RD1_SHIFT 2
#define FIFO_PRIORITY_W_PCI                     0x0010          /* PCI Bus Request Priority  */
                                                                        /* 0 - Local write has priority over     */
                                                                        /* local bus read from PCI               */
                                                                        /* 1 - Local read has priority over      */
                                                                        /* local bus write from PCI              */
#define FIFO_PRIORITY_W_LB_RD0_MASK     0x0300          /* 9-8 Bits Local Bus Read */
                                                                        /* Flush Strategy Aperture 0           */
#define FIFO_PRIORITY_W_LB_RD0_SHIFT 8
#define FIFO_PRIORITY_W_LB_RD1_MASK     0x0c00          /* 11-10 Bits Local Bus Read */
                                                                        /* Flush Strategy Aperture 0             */
#define FIFO_PRIORITY_W_LB_RD1_SHIFT 10
#define FIFO_PRIORITY_W_LOCAL           0x1000          /* Local Bus Request Priority */
                                                                        /* 0 - PCI write has priority over        */
                                                                        /* PCI bus read from local bus            */
                                                                        /* 1 - PCI read has priority over         */
                                                                        /* PCI bus write from local bus           */

/*
 * FIFO Status Register
 * - Offset 74h, Size 15 bits
 */
#define FIFO_STAT_W_P2L_RD0_MASK        0x0003          /* 1-0 Bits Local bus read */
                                                                        /* from PCI                            */
#define FIFO_STAT_W_P2L_RD0_SHIFT       0                       /* bus aperture 0 Status */
#define FIFO_STAT_W_P2L_RD1_MASK        0x000c          /* 3-2 Bits Local bus read */
                                                                        /* from PCI                            */
#define FIFO_STAT_W_P2L_RD1_SHIFT       2                       /* bus aperture 1 Status */
#define FIFO_STAT_W_P2L_WR_MASK         0x0030          /* 5-4 Bits Status PCI to */
                                                                        /* local write                        */
#define FIFO_STAT_W_P2L_WR_SHIFT        4                       /* FIFO */
#define FIFO_STAT_W_L2P_RD0_MASK        0x0300          /* 9-8 Bits PCI read from */
                                                                        /* local bus                          */
#define FIFO_STAT_W_L2P_RD0_SHIFT       8                       /* aperture 0 FIFO status */
#define FIFO_STAT_W_L2P_RD1_MASK        0x0c00          /* 11-10 Bits PCI read from */
                                                                        /* local bus                            */
#define FIFO_STAT_W_L2P_RD1_SHIFT       10                      /* aperture 1 FIFO status */
#define FIFO_STAT_W_L2P_WR_MASK         0x3000          /* 13-12 Bits Status local to *                                                                         /* PCI                                    */
#define FIFO_STAT_W_L2P_WR_SHIFT        12                      /* write FIFO */

/*
 * Local Bus Interrupt Control and Status Register
 * - Offset 76h, Size 8 bits
 */
#define LB_ISTAT_B_DMA0_LB                      0x01            /* DMA channel 0 requested an */
                                                                        /* interrupt                              */
#define LB_ISTAT_B_DMA1_LB                      0x02            /* DMA channel 1 requested an */
#define LB_ISTAT_B_I2O_QWR                      0x04            /* I2O inbound post queue */
                                                                        /* write interrupt                    */
#define LB_ISTAT_B_PCI_PERR                     0x08            /* PCI parity error interrupt */
#define LB_ISTAT_B_PCI_INT                      0x10            /* PCI interrupt pin        */
                                                                        /* requested an interrupt.              */
#define LB_ISTAT_B_PCI_WR                       0x20            /* Target Abort or lack of */
                                                                        /* Device Select during local to       */
                                                                        /* PCI bus write                       */
#define LB_ISTAT_B_PCI_RD                       0x40            /* Target Abort or lack of */
                                                                        /* Device Select during local to       */
                                                                        /* PCI bus read                        */
#define LB_ISTAT_B_MAILBOX_LB           0x80            /* Mailbox requested an */
                                                                        /* interrupt                        */

/*
 * Local Bus Interrupt Mask Register
 * - Offset 77h, Size 8 bits
 */
#define LB_IMASK_B_DMA0_LB                      0x01            /* DMA channel 0 mask */
#define LB_IMASK_B_DMA1_LB                      0x02            /* DMA channel 1 mask */
#define LB_IMASK_B_I2O_QWR                      0x04            /* I2O inbound post queue */
                                                                        /* write mask                         */
#define LB_IMASK_B_PCI_PERR                     0x08            /* PCI parity error mask */
#define LB_IMASK_B_PCI_INT                      0x10            /* PCI interrupt pin mask */
                                                                        /* an interrupt.                      */
#define LB_IMASK_B_PCI_WR                       0x20            /* Target Abort or lack of */
                                                                        /* Device Select during local to       */
                                                                        /* PCI bus write mask                  */
#define LB_IMASK_B_PCI_RD                       0x40            /* Target Abort or lack of */
                                                                        /* Device Select during local to       */
                                                                        /* PCI bus read  mask                  */
#define LB_IMASK_B_MAILBOX_LB           0x80            /* Mailbox mask            */

/*
 * System Register
 * - Offset 78h, Size 16 bits
 */
#define SYSTEM_W_PCI_WR_LB                      0x0001          /* PCI to local write FIFO */
                                                                        /* flush                               */
#define SYSTEM_W_PCI_RD_LB0                     0x0002          /* PCI read from local bus */
                                                                        /* aperture 0 FIFO flush               */
#define SYSTEM_W_PCI_RD_LB1                     0x0004          /* PCI read from local bus */
                                                                        /* aperture 1 FIFO flush               */
#define SYSTEM_W_LB_WR_PCI                      0x0010          /* Local to PCI write FIFO */
                                                                        /* flush                               */
#define SYSTEM_W_LB_RD_PCI0                     0x0020          /* Local read from PCI bus */
                                                                        /* aperture 0 FIFO flush               */
#define SYSTEM_W_LB_RD_PCI1                     0x0040          /* Local read from PCI bus */
                                                                        /* aperture 1 FIFO flush               */
#define SYSTEM_W_FAST_REQ                       0x0100          /* 0 - strict Am29030      */
                                                                        /* 1 - high performance Am29K protocol */
                                                                        /* No affect on devices other than     */
                                                                        /* V292PBC.                            */
#define SYSTEM_W_POE                            0x0200          /* Local bus parity 1 - odd */
                                                                        /* 0 - even                             */
#define SYSTEM_W_SDA_IN                         0x0400          /* Serial EEPROM data input */
#define SYSTEM_W_SDA_IN_SHIFT           10
#define SYSTEM_W_SDA_OUT                        0x0800          /* Serial EEPROM data output */
                                                                        /* SPROM_EN must be enabled              */
#define SYSTEM_W_SCL                            0x1000          /* Serial EEPROM clock output */
#define SYSTEM_W_SPROM_EN                       0x2000          /* 1 - Serial EEPROM enable */
                                                                        /* 0 - Local parity pin                 */
#define SYSTEM_W_LOCK                           0x4000          /* Lock Register Contents set *                                                                         /* to 1 the contents become unwritable    */
                                                                        /* Clear lock by writing 0xa05f Writing   */                                                                    /* 0xa05f will not overwrite the current  */                                                                    /* system status values                   */
#define SYSTEM_W_UNLOCK_TOKEN           0xa05f
#define SYSTEM_W_RST_OUT                        0x8000          /* Reset output control */

/*
 * Local Bus Configuration Register
 * - Offset 7ah, Size 16 bits
 */
#define LB_CFG_W_ENDIAN                         0x0020          /* Endian Mode */
#define LB_CFG_W_BE_OMODE                       0x0040          /* Byte enable output mode */
#define LB_CFG_W_BE_IMODE                       0x0080          /* Byte enable input mode */
#define LB_CFG_W_RDY_EN                         0x0100          /* Ready Enable 1 - PBC will */
                                                                        /* assert local bus *RDY signal for one  */
                                                                        /* clock whenever a timeout occurs       */
#define LB_CFG_W_EER_EN                         0x0200          /* BTERM/ERR Enable when this */                                                                        /* bit is enabled the V962PBC, V961PBC    */                                                                    /* will assert the local bus *BTERM or    */
                                                                        /* the *ERR signal on V292PBC for one     */
                                                                        /* clock whenever a timeout occurs        */
#define LB_CFG_W_LB_INT                         0x0400          /* Local bus interrupt enable */
                                                                        /* by a timeout event                     */
#define LB_CFG_W_PPC_RDY                        0x0800  /* Power PC ready                 */
                                                                        /* this bit is enabled PCI_RD and         */
                                                                        /* PCI_WR can cause an interrupt for      */
                                                                        /* the specified timeout event            */
#define LB_CFG_W_TO_LENGTH                      0x2000          /* Local bus time out 1 - 256 */
                                                                        /* cycles 0 - 64 cycles                   */
/*
 * PCI Bus Configuration Register
 * - Offset 7ch, Size 16 bits
 */
#define PCI_CFG_W_DMA_WTYPE_MASK        0x000e          /* 3-1 Bits DMA write to PCI */
                                                                        /* bus command type                      */
#define PCI_CFG_W_DMA_WTYPE_SHIFT       1
#define PCI_CFG_W_DMA_RTYPE_MASK        0x00e0          /* 7-5 Bits DMA read from PCI */
                                                                        /* bus command type                       */
#define PCI_CFG_W_DMA_RTYPE_SHIFT       5
#define PCI_CFG_W_AD_LOW_MASK           0x0300          /* 9-8 Bits PCI AD[1:0] bits */
#define PCI_CFG_W_AD_LOW_SHIFT          8
#define PCI_CFG_W_EN3V                          0x1000          /* Enable I/O buffer for 3.3V */
                                                                        /* operation                              */
#define PCI_CFG_W_IO_DIS                        0x2000          /* Disable PCI_IO_BASE decoder*/
#define PCI_CFG_W_IO_REG_DIS            0x4000          /* Disable PCI_IO_BASE */
                                                                        /* register read back will be zero */
#define PCI_CFG_W_I2O_EN                        0x8000          /* I2O Enable */

/*
 * PCI DMA Address Zero and One Register
 * - Offset 80h, Size 32 bits
 * - Offset 90h, Size 32 bits
 */
#define DMA_PCI_ADDRX_ADR_MASK          0xfffffffc      /* 31-2 Bits PCI address */
#define DMA_PCI_ADDRX_ADR_SHIFT         2

/*
 * Local DMA Address Zero and One Registers
 * - Offset 84h, Size 32 bits
 * - Offset 94h, Size 32 bits
 */
#define DMA_LOCAL_ADDRX_ADR_MASK        0xfffffffc      /* 31-2 Bits PCI address */
#define DMA_LOCAL_ADDRX_ADR_SHIFT       2

/*
 * DMA Transfer Length Zero and One Registers
 * - Offset 88h, Size 24 bits
 * - Offset 98h, Size 24 bits
 */
#define DMA_LENGTHX_COUNT_MASK          0x0fffff        /* 19-0 Bits Transfer Count Remaining */
#define DMA_LENGTHX_COUNT_SHIFT         0                       /* Hold the initial count and */

/*
 * DMA Control Zero and One Registers
 * - Offset 8bh, Size 8 bits
 * - Offset 9bh, Size 8 bits
 */
#define DMA_CSRX_B_DMA_IPR                      0x01            /* DMA initiate process  */
                                                                        /* Write 1 = begin DMA operation     */
                                                                        /* Read 1 - DMA in progress 0 - idle */
#define DMA_CSRX_B_ABORT                        0x02            /* Abort current DMA transfer */
#define DMA_CSRX_B_SWAP_CSR__MASK       0x0c            /* 3-2 Bits Byte swap control */
#define DMA_CSRX_B_SWAP_CSR_SHIFT       2
#define DMA_CSRX_B_DIRECTION            0x10            /* DMA direction 0 - local */
                                                                        /* to PCI 1 - PCI to local             */
#define DMA_CSRX_B_PRIORITY                     0x20            /* Control relative priority */
                                                                        /* of DMA channels See DMA controller    */
#define DMA_CSRX_B_CHAIN                        0x80            /* DMA chaining  1 - enable */
                                                                        /* chaining 0 - disable                 */
#define DMA_CSRX_SHIFT                          24                      /* Shift to a 32 bit quantity */

/*
 * DMA Control Block Address Zero and One Registers
 * - Offset 8ch, Size 32 bits
 * - Offset 9ch, Size 32 bits
 */
#define CMA_CTLB_ADDRX_CTLB_ADR_MASK 0xfffffff0 /* 31-4 Bits DMA control block*/
#define CMA_CTLB_ADDRX_CTLB_ADR_SHIFT 4                 /* address The local address */
                                                                        /* space must contain the DMA chain      */
                                                                        /* address on 16 byte boundary           */

/*
 * Mailbox Data Registers
 * - Offset c0h-cfh, Size 8 bits
 */
/* These are byte registers that have offsets defined below */

/*
 * PCI Bus Mailbox Write Interrupt Control Register
 * - Offset d0h, Size 16 bits
 */
#define PCI_MAIL_W_IEWR_W_EN0           0x0001          /* Enable interrupt mailbox 0 */
#define PCI_MAIL_W_IEWR_W_EN1           0x0002          /* Enable interrupt mailbox 1 */
#define PCI_MAIL_W_IEWR_W_EN2           0x0004          /* Enable interrupt mailbox 2 */
#define PCI_MAIL_W_IEWR_W_EN3           0x0008          /* Enable interrupt mailbox 3 */
#define PCI_MAIL_W_IEWR_W_EN4           0x0010          /* Enable interrupt mailbox 4 */
#define PCI_MAIL_W_IEWR_W_EN5           0x0020          /* Enable interrupt mailbox 5 */
#define PCI_MAIL_W_IEWR_W_EN6           0x0040          /* Enable interrupt mailbox 6 */
#define PCI_MAIL_W_IEWR_W_EN7           0x0080          /* Enable interrupt mailbox 7 */
#define PCI_MAIL_W_IEWR_W_EN8           0x0100          /* Enable interrupt mailbox 8 */
#define PCI_MAIL_W_IEWR_W_EN9           0x0200          /* Enable interrupt mailbox 9 */
#define PCI_MAIL_W_IEWR_W_EN10          0x0400          /* Enable interrupt mailbox 10*/
#define PCI_MAIL_W_IEWR_W_EN11          0x0800          /* Enable interrupt mailbox 11*/
#define PCI_MAIL_W_IEWR_W_EN12          0x1000          /* Enable interrupt mailbox 12*/
#define PCI_MAIL_W_IEWR_W_EN13          0x2000          /* Enable interrupt mailbox 13*/
#define PCI_MAIL_W_IEWR_W_EN14          0x4000          /* Enable interrupt mailbox 14*/
#define PCI_MAIL_W_IEWR_W_EN15          0x8000          /* Enable interrupt mailbox 15*/

/*
 * PCI Bus Mailbox Read Interrupt Control Register
 * - Offset d2h, Size 16 bits
 */
#define PCI_MAIL_W_IERD_W_EN0           0x0001          /* Enable interrupt mailbox 0 */
#define PCI_MAIL_W_IERD_W_EN1           0x0002          /* Enable interrupt mailbox 1 */
#define PCI_MAIL_W_IERD_W_EN2           0x0004          /* Enable interrupt mailbox 2 */
#define PCI_MAIL_W_IERD_W_EN3           0x0008          /* Enable interrupt mailbox 3 */
#define PCI_MAIL_W_IERD_W_EN4           0x0010          /* Enable interrupt mailbox 4 */
#define PCI_MAIL_W_IERD_W_EN5           0x0020          /* Enable interrupt mailbox 5 */
#define PCI_MAIL_W_IERD_W_EN6           0x0040          /* Enable interrupt mailbox 6 */
#define PCI_MAIL_W_IERD_W_EN7           0x0080          /* Enable interrupt mailbox 7 */
#define PCI_MAIL_W_IERD_W_EN8           0x0100          /* Enable interrupt mailbox 8 */
#define PCI_MAIL_W_IERD_W_EN9           0x0200          /* Enable interrupt mailbox 9 */
#define PCI_MAIL_W_IERD_W_EN10          0x0400          /* Enable interrupt mailbox 10*/
#define PCI_MAIL_W_IERD_W_EN11          0x0800          /* Enable interrupt mailbox 11*/
#define PCI_MAIL_W_IERD_W_EN12          0x1000          /* Enable interrupt mailbox 12*/
#define PCI_MAIL_W_IERD_W_EN13          0x2000          /* Enable interrupt mailbox 13*/
#define PCI_MAIL_W_IERD_W_EN14          0x4000          /* Enable interrupt mailbox 14*/
#define PCI_MAIL_W_IERD_W_EN15          0x8000          /* Enable interrupt mailbox 15*/

/*
 * Local Bus Mailbox Write Interrupt Control Register
 * - Offset d4h, Size 16 bits
 */
#define LB_MAIL_W_IEWR_W_EN0            0x0001          /* Enable interrupt mailbox 0 */
#define LB_MAIL_W_IEWR_W_EN1            0x0002          /* Enable interrupt mailbox 1 */
#define LB_MAIL_W_IEWR_W_EN2            0x0004          /* Enable interrupt mailbox 2 */
#define LB_MAIL_W_IEWR_W_EN3            0x0008          /* Enable interrupt mailbox 3 */
#define LB_MAIL_W_IEWR_W_EN4            0x0010          /* Enable interrupt mailbox 4 */
#define LB_MAIL_W_IEWR_W_EN5            0x0020          /* Enable interrupt mailbox 5 */
#define LB_MAIL_W_IEWR_W_EN6            0x0040          /* Enable interrupt mailbox 6 */
#define LB_MAIL_W_IEWR_W_EN7            0x0080          /* Enable interrupt mailbox 7 */
#define LB_MAIL_W_IEWR_W_EN8            0x0100          /* Enable interrupt mailbox 8 */
#define LB_MAIL_W_IEWR_W_EN9            0x0200          /* Enable interrupt mailbox 9 */
#define LB_MAIL_W_IEWR_W_EN10           0x0400          /* Enable interrupt mailbox 10*/
#define LB_MAIL_W_IEWR_W_EN11           0x0800          /* Enable interrupt mailbox 11*/
#define LB_MAIL_W_IEWR_W_EN12           0x1000          /* Enable interrupt mailbox 12*/
#define LB_MAIL_W_IEWR_W_EN13           0x2000          /* Enable interrupt mailbox 13*/
#define LB_MAIL_W_IEWR_W_EN14           0x4000          /* Enable interrupt mailbox 14*/
#define LB_MAIL_W_IEWR_W_EN15           0x8000          /* Enable interrupt mailbox 15*/

/*
 * Local Bus Mailbox Read Interrupt Control Register
 * - Offset d6h, Size 16 bits
 */
#define LB_MAIL_W_IERD_W_EN0            0x0001          /* Enable interrupt mailbox 0 */
#define LB_MAIL_W_IERD_W_EN1            0x0002          /* Enable interrupt mailbox 1 */
#define LB_MAIL_W_IERD_W_EN2            0x0004          /* Enable interrupt mailbox 2 */
#define LB_MAIL_W_IERD_W_EN3            0x0008          /* Enable interrupt mailbox 3 */
#define LB_MAIL_W_IERD_W_EN4            0x0010          /* Enable interrupt mailbox 4 */
#define LB_MAIL_W_IERD_W_EN5            0x0020          /* Enable interrupt mailbox 5 */
#define LB_MAIL_W_IERD_W_EN6            0x0040          /* Enable interrupt mailbox 6 */
#define LB_MAIL_W_IERD_W_EN7            0x0080          /* Enable interrupt mailbox 7 */
#define LB_MAIL_W_IERD_W_EN8            0x0100          /* Enable interrupt mailbox 8 */
#define LB_MAIL_W_IERD_W_EN9            0x0200          /* Enable interrupt mailbox 9 */
#define LB_MAIL_W_IERD_W_EN10           0x0400          /* Enable interrupt mailbox 10*/
#define LB_MAIL_W_IERD_W_EN11           0x0800          /* Enable interrupt mailbox 11*/
#define LB_MAIL_W_IERD_W_EN12           0x1000          /* Enable interrupt mailbox 12*/
#define LB_MAIL_W_IERD_W_EN13           0x2000          /* Enable interrupt mailbox 13*/
#define LB_MAIL_W_IERD_W_EN14           0x4000          /* Enable interrupt mailbox 14*/
#define LB_MAIL_W_IERD_W_EN15           0x8000          /* Enable interrupt mailbox 15*/

/*
 * Mailbox Write Interrupt Status
 * - Offset d8h, Size 16 bits
 */
#define MAIL_WR_STAT_W_WR_STAT0         0x0001          /* Interrupt status mailbox 0 */
#define MAIL_WR_STAT_W_WR_STAT1         0x0002          /* Interrupt status mailbox 1 */
#define MAIL_WR_STAT_W_WR_STAT2         0x0004          /* Interrupt status mailbox 2 */
#define MAIL_WR_STAT_W_WR_STAT3         0x0008          /* Interrupt status mailbox 3 */
#define MAIL_WR_STAT_W_WR_STAT4         0x0010          /* Interrupt status mailbox 4 */
#define MAIL_WR_STAT_W_WR_STAT5         0x0020          /* Interrupt status mailbox 5 */
#define MAIL_WR_STAT_W_WR_STAT6         0x0040          /* Interrupt status mailbox 6 */
#define MAIL_WR_STAT_W_WR_STAT7         0x0080          /* Interrupt status mailbox 7 */
#define MAIL_WR_STAT_W_WR_STAT8         0x0100          /* Interrupt status mailbox 8 */
#define MAIL_WR_STAT_W_WR_STAT9         0x0200          /* Interrupt status mailbox 9 */
#define MAIL_WR_STAT_W_WR_STAT10        0x0400          /* Interrupt status mailbox 10*/
#define MAIL_WR_STAT_W_WR_STAT11        0x0800          /* Interrupt status mailbox 11*/
#define MAIL_WR_STAT_W_WR_STAT12        0x1000          /* Interrupt status mailbox 12*/
#define MAIL_WR_STAT_W_WR_STAT13        0x2000          /* Interrupt status mailbox 13*/
#define MAIL_WR_STAT_W_WR_STAT14        0x4000          /* Interrupt status mailbox 14*/
#define MAIL_WR_STAT_W_WR_STAT15        0x8000          /* Interrupt status mailbox 15*/

/*
 * Mailbox Read Interrupt Status
 * - Offset dah, Size 16 bits
 */
#define MAIL_RD_STAT_W_RD_STAT0         0x0001          /* Interrupt status mailbox 0 */
#define MAIL_RD_STAT_W_RD_STAT1         0x0002          /* Interrupt status mailbox 1 */
#define MAIL_RD_STAT_W_RD_STAT2         0x0004          /* Interrupt status mailbox 2 */
#define MAIL_RD_STAT_W_RD_STAT3         0x0008          /* Interrupt status mailbox 3 */
#define MAIL_RD_STAT_W_RD_STAT4         0x0010          /* Interrupt status mailbox 4 */
#define MAIL_RD_STAT_W_RD_STAT5         0x0020          /* Interrupt status mailbox 5 */
#define MAIL_RD_STAT_W_RD_STAT6         0x0040          /* Interrupt status mailbox 6 */
#define MAIL_RD_STAT_W_RD_STAT7         0x0080          /* Interrupt status mailbox 7 */
#define MAIL_RD_STAT_W_RD_STAT8         0x0100          /* Interrupt status mailbox 8 */
#define MAIL_RD_STAT_W_RD_STAT9         0x0200          /* Interrupt status mailbox 9 */
#define MAIL_RD_STAT_W_RD_STAT10        0x0400          /* Interrupt status mailbox 10*/
#define MAIL_RD_STAT_W_RD_STAT11        0x0800          /* Interrupt status mailbox 11*/
#define MAIL_RD_STAT_W_RD_STAT12        0x1000          /* Interrupt status mailbox 12*/
#define MAIL_RD_STAT_W_RD_STAT13        0x2000          /* Interrupt status mailbox 13*/
#define MAIL_RD_STAT_W_RD_STAT14        0x4000          /* Interrupt status mailbox 14*/
#define MAIL_RD_STAT_W_RD_STAT15        0x8000          /* Interrupt status mailbox 15*/

/*
 * Locating the Queue in Local Memory Register
 * - Offset dch, Size 32 bits
 */
#define QBA_MAP_ONLINE                          0x00000001      /* I2O Device Online */
#define QBA_MAP_QSIZE_MASK                      0x000000f0      /* 10-8 Bits Queue size */
#define QBA_MAP_QSIZE_SHIFT                     8
#define QBA_MAP_BASE_MASK                       0xfff00000      /* 31-20 Bits Queue base */
                                                                        /* address                           */
#define QBA_MAP_BASE_SHIFT                      20

/*
 * PCI Configuration registers offsets
 */
#define V3PBC_PCI_VENDOR_W              V3REGH(0x00)
#define V3PBC_PCI_DEVICE_W              V3REGH(0x02)
#define V3PBC_PCI_CMD_W                 V3REGH(0x04)
#define V3PBC_PCI_STAT_W                V3REGH(0x06)
#define V3PBC_PCI_CC_REV                V3REGW(0x08)
#define V3PBC_PCI_HDR_CFG               V3REGW(0x0c)
#define V3PBC_PCI_IO_BASE               V3REGW(0x10)
#define V3PBC_PCI_BASE0                 V3REGW(0x14)
#define V3PBC_PCI_BASE1                 V3REGW(0x18)
#define V3PBC_PCI_SUB_VENDOR_W  V3REGH(0x2c)
#define V3PBC_PCI_SUB_ID_W              V3REGH(0x2e)
#define V3PBC_PCI_ROM                   V3REGW(0x30)
#define V3PBC_PCI_BPARM                 V3REGW(0x3c)
#define V3PBC_PCI_MAP0                  V3REGW(0x40)
#define V3PBC_PCI_MAP1                  V3REGW(0x44)
#define V3PBC_PCI_INT_STAT              V3REGW(0x48)
#define V3PBC_PCI_INT_CFG               V3REGW(0x4c)
#define V3PBC_LB_BASE0                  V3REGW(0x54)
#define V3PBC_LB_BASE1                  V3REGW(0x58)
#define V3PBC_LB_MAP0_W                 V3REGH(0x5e)
#define V3PBC_LB_MAP1_W                 V3REGH(0x62)
#define V3PBC_LB_IO_BASE_W              V3REGH(0x6e)
#define V3PBC_FIFO_CFG_W                V3REGH(0x70)
#define V3PBC_FIFO_PRIORITY_W   V3REGH(0x72)
#define V3PBC_FIFO_STAT_W               V3REGH(0x74)
#define V3PBC_LB_ISTAT_B                V3REGB(0x76)
#define V3PBC_LB_IMASK_B                V3REGB(0x77)
#define V3PBC_SYSTEM_W                  V3REGH(0x78)
#define V3PBC_LB_CFG_W                  V3REGH(0x7a)
#define V3PBC_PCI_CFG_W                 V3REGH(0x7c)
#define V3PBC_DMA_PCI_ADDR0             V3REGW(0x80)
#define V3PBC_DMA_LOCAL_ADDR0   V3REGW(0x84)
#define V3PBC_DMA_LENGTH0               V3REGW(0x88)
#define V3PBC_DMA_CSR0_B                V3REGB(0x8b)
#define V3PBC_DMA_CTLB_ADR0             V3REGW(0x8c)
#define V3PBC_DMA_PCI_ADDR1             V3REGW(0x90)
#define V3PBC_DMA_LOCAL_ADDR1   V3REGW(0x94)
#define V3PBC_DMA_LENGTH1               V3REGW(0x98)
#define V3PBC_DMA_CSR1_B                V3REGB(0x9b)
#define V3PBC_DMA_CTLB_ADR1             V3REGW(0x9c)
#define V3PBC_IFL_TAIL                  V3REGW(0xa0)
#define V3PBC_IFL_HEAD                  V3REGW(0xa4)
#define V3PBC_IPL_TAIL                  V3REGW(0xa8)
#define V3PBC_IPL_HEAD                  V3REGW(0xac)
#define V3PBC_OPL_TAIL                  V3REGW(0xb0)
#define V3PBC_OPL_HEAD                  V3REGW(0xb4)
#define V3PBC_OFL_TAIL                  V3REGW(0xb8)
#define V3PBC_OFL_HEAD                  V3REGW(0xbc)
#define V3PBC_MAIL_DATA0_B              V3REGB(0xc0)
#define V3PBC_MAIL_DATA1_B              V3REGB(0xc1)
#define V3PBC_MAIL_DATA2_B              V3REGB(0xc2)
#define V3PBC_MAIL_DATA3_B              V3REGB(0xc3)
#define V3PBC_MAIL_DATA4_B              V3REGB(0xc4)
#define V3PBC_MAIL_DATA5_B              V3REGB(0xc5)
#define V3PBC_MAIL_DATA6_B              V3REGB(0xc6)
#define V3PBC_MAIL_DATA7_B              V3REGB(0xc7)
#define V3PBC_MAIL_DATA8_B              V3REGB(0xc8)
#define V3PBC_MAIL_DATA9_B              V3REGB(0xc9)
#define V3PBC_MAIL_DATA10_B             V3REGB(0xca)
#define V3PBC_MAIL_DATA11_B             V3REGB(0xcb)
#define V3PBC_MAIL_DATA12_B             V3REGB(0xcc)
#define V3PBC_MAIL_DATA13_B             V3REGB(0xcd)
#define V3PBC_MAIL_DATA14_B             V3REGB(0xce)
#define V3PBC_MAIL_DATA15_B             V3REGB(0xcf)
#define V3PBC_MAIL_IEWR_W               V3REGH(0xd0)
#define V3PBC_MAIL_IERD_W               V3REGH(0xd2)
#define V3PBC_LB_MAIL_IEWR_W    V3REGH(0xd4)
#define V3PBC_LB_MAIL_IERD_W    V3REGH(0xd6)
#define V3PBC_MAIL_WR_STAT_W    V3REGH(0xd8)
#define V3PBC_MAIL_RD_STAT_W    V3REGH(0xda)
#define V3PBC_QBA_MAP                   V3REGW(0xdc)
#define V3PBC_DMA_DELAY_B               V3REGB(0xe0)

/*
 * I2O redefines the V3PBC_PCI_IO_BASE and V3PBC_PCI_MAP1 Registers
 * PCI_IO_BASE is relocated to PCI_BASE1 (offset 0x18)
 * PCI_BASE1, PCI_BASE0 and PCI_MAP1 are disabled
 */

#define V3PBC_PCI_I2O_BASE      V3PBC_PCI_IO_BASE
#define V3PBC_PCI_I2O_MAP       V3PBC_PCI_MAP1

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

/*
 * PCI Access to Internal PBC Registers
 * - Offset 10h, Size 32 bits
 */
#define DOS_MODE_16K                            0x4                     /* Size is 16K bytes */
#define DOS_MODE_32K                            0x5                     /* Size is 32K bytes */
#define DOS_MODE_64K                            0x6                     /* Size is 64K bytes */
#define DOS_MODE_128K                           0x7                     /* Size is 128K bytes */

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
 * PCI Bus to Local Bus Address Map Zero Registers
 * - Offset 40h, Size 32 bits
 * PCI Bus to Local Bus Address Map One Registers
 * - Offset 44h, Size 32 bits
 * PCI Intelligent I/O Address Translation Unit Local Bus Address Map Register
 * - Offset 44h, Size 32 bits
 * Local Bus to PCI Bus Aperture Zero and One Registers
 * - Offset 54h, Size 32 bits
 * - Offset 58h, Size 32 bits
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
#define APERTURE_SIZE_2G                        0xb                     /* Aperture size of 2 GB   */
                                                                        /* LB_BASE zero and one registers only */
#define APERTURE_SIZE_1M_DOS            0xc                     /* Aperture size of 1 MB DOS  */
#define APERTURE_SIZE_256                       0x4                     /* Aperture size of 256 bytes */
#define APERTURE_SIZE_512                       0x5                     /* Aperture size of 512 bytes */
#define APERTURE_SIZE_1024                      0x6                     /* Aperture size of 1024 bytes*/
#define APERTURE_SIZE_2048                      0x7                     /* Aperture size of 2048 bytes*/

/*
 * PCI Interrupt Configuration Register
 * - Offset 4ch, Size 32 bits
 */
#define INT_CFG_MODE_LEVEL                      0x0                     /* Interrupt pin is active */
                                                                        /* low level triggered input           */
#define INT_CFG_MODE_EDGE                       0x1                     /* Interrupt pin is active   */
                                                                        /* on a high to low edge triggered input */
#define INT_CFG_MODE_SOFTWARE           0x2                     /* Interrupt pin is asserted */
                                                                        /* by event cleared through the PCI_STAT */

/*
 * Local Bus to PCI Bus Address Map Zero and One Register
 * - Offset 5eh, Size 16 bits
 * - Offset 62h, Size 16 bits
 */
#define ACCESS_TYPE_INT_ACK                     0x0                     /* Interrupt Acknowledge */
#define ACCESS_TYPE_IO                          0x1                     /* I/O Read/Write */
#define ACCESS_TYPE_MEMORY                      0x3                     /* Memory Read/Write */
#define ACCESS_TYPE_CONFIGURATION       0x5                     /* Configuration Read/Write */
#define ACCESS_TYPE_MULTIPLE            0x6                     /* Memory Read Multiple Write */

/*
 * Local Bus Size Register
 * - Offset 68h, Size 32 bits
 */
/* For V292PBC, V961PBC, 962PBC */
#define LB_WIDTH_32                                     0x0                     /* Bus width 32 bits */
#define LB_WIDTH_16_PACKED                      0x1                     /* Bus width 16 bits packed */
#define LB_WIDTH_8                                      0x2                     /* Bus width 8 bits */
#define LB_BUS_WIDTH_16_UNPACKED        0x3                     /* Bus width 16 bits unpacked */
/* For V960PBC */
#define V960_LB_WIDTH_16_UNPACKED       0x0                     /* Bus width 16 bits unpacked */
#define V960_LB_WIDTH_8                         0x1                     /* Bus width 8 bits */
#define V960_LB_WIDTH_16_PACKED         0x2                     /* Bus width 16 bits packed */
#define V960_LB_WIDTH_32                        0x3                     /* Bus width 32 bits */

/*
 * FIFO Configuration Register
 * - Offset 70h, Size 16 bits
 */
#define BUS_BURST_4                                     0x0                     /* PCI/Local burst 4 words */
#define BUS_BURST_8                                     0x1                     /* PCI/Local burst 8 words */
#define BUS_BURST_16                            0x2                     /* PCI/Local burst 16 words */
#define BUS_BURST_256                           0x3                     /* PCI/Local burst 256 words */
#define WRITE_FIFO_DRAIN_NOT_EMPTY      0x0                     /* Assert local bus request */
                                                                        /* when corresponding FIFO not empty    */
#define WRITE_FIFO_DRAIN_3_OR_MORE      0x2                     /* Assert local bus request  */
                                                                        /* when corresponding FIFO has 3 or more */
                                                                        /* words pending                         */
#define WRITE_FIFO_DRAIN_END_BURST      0x3                     /* Assert local bus request  */
                                                                        /* when corresponding FIFO has 3 or more */
                                                                        /* words pending or PCI bus master ends  */
#define READ_FIFO_FILL_NOT_FULL         0x0                     /* Assert local bus request  */
                                                                        /* when the read FIFO is not full        */
#define READ_FIFO_FILL_HALF_FULL        0x1                     /* Assert local bus request  */
                                                                        /* when the read FIFO is half full       */
#define READ_FIFO_FILL_EMPTY            0x2                     /* Assert local bus request  */
                                                                        /* when the read FIFO is empty           */
#define FIFO_CTL_LB_WR_NOT_EMPTY        0x0                     /* Assert PCI bus request    */
                                                                        /* when the FIFO is not empty            */
#define FIFO_CTL_LB_WR_3_OR_MORE        0x2                     /* Assert PCI bus request    */
                                                                        /* when the FIFO has 3 or more pending   */
#define FIFO_CTL_LB_WR_END_BURST        0x3                     /* Assert PCI bus request    */
                                                                        /* when the FIFO has 3 or more pending   */
                                                                        /* or PCI bus master ends burst write    */
#define FIFO_CTL_LB_RD_NOT_FULL         0x0                     /* Assert PCI bus request  */
                                                                        /* when the read FIFO is not full        */
#define FIFO_CTL_LB_RD_HALF_FULL        0x1                     /* Assert PCI bus request  */
                                                                        /* when the read FIFO is half full       */
#define FIFO_CTL_LB_RD_EMPTY            0x2                     /* Assert PCI bus request  */
                                                                        /* when the read FIFO is empty           */

/*
 * FIFO Priority Control Register
 * - Offset 72h, Size 16 bits
 */
#define LB_BUS_RD_FLUSH_NEVER           0x0                     /* LB to PCI never cause flush*/
#define LB_BUS_RD_FLUSH_APERTURE        0x2                     /* LB to PCI Write to     */
                                                                        /* Aperture cause flush note priority */
                                                                        /* over the other aperture            */
#define LB_BUS_RD_FLUSH_ANY                     0x3                     /* Any PCI to LB Write to */
                                                                        /* Aperture cause flush               */

#define PCI_BUS_RD_FLUSH_NEVER          0x0                     /* PCI to LB never cause flush*/
#define PCI_BUS_RD_FLUSH_APERTURE       0x2                     /* PCI to LB Write to     */
                                                                        /* Aperture cause flush note priority */
                                                                        /* over the other aperture            */
#define PCI_BUS_RD_FLUSH_ANY            0x3                     /* Any PCI to LB Write to */
                                                                        /* Aperture cause flush               */


/*
 * FIFO Status Register
 * - Offset 74h, Size 15 bits
 */
#define WR_FIFO_STAT_EMPTY                      0x0                     /* Write FIFO empty */
#define WR_FIFO_STAT_FILLING            0x1                     /* Write FIFO one or */
                                                                        /* more words in FIFO            */
#define WR_FIFO_STAT_FULL                       0x2                     /* Write FIFO is full */
#define WR_FIFO_STAT_ONE                        0x3                     /* Write FIFO has room */
                                                                        /* for only one more word          */
#define RD_FIFO_STAT_BETWEEN            0x0                     /* Read FIFO between */
                                                                        /* and full                      */
#define RD_FIFO_STAT_EMPTY                      0x1                     /* Read FIFO is empty */
#define RD_FIFO_STAT_FULL                       0x2                     /* Read FIFO is full */
#define RD_FIFO_STAT_BETWEEN_1          0x3                     /* Read FIFO between */
                                                                        /* and full                      */

/*
 * PCI Bus Configuration Register
 * - Offset 7ch, Size 16 bits
 */
#define OVERRIDE_PCI_AD_00                      0x0                     /* PCI AD[1:0] = 00     */
#define OVERRIDE_PCI_AD_01                      0x1                     /* PCI AD[1:0] = 01     */
#define OVERRIDE_PCI_AD_10                      0x2                     /* PCI AD[1:0] = 10     */
#define OVERRIDE_PCI_AD_11                      0x3                     /* PCI AD[1:0] = 11     */

/*
 * Mail box registers short equates
 */
#define EN0                                                     0x0001          /* mailbox bit 0 */
#define EN1                                                     0x0002          /* mailbox bit 1 */
#define EN2                                                     0x0004          /* mailbox bit 2 */
#define EN3                                                     0x0008          /* mailbox bit 3 */
#define EN4                                                     0x0010          /* mailbox bit 4 */
#define EN5                                                     0x0020          /* mailbox bit 5 */
#define EN6                                                     0x0040          /* mailbox bit 6 */
#define EN7                                                     0x0080          /* mailbox bit 7 */
#define EN8                                                     0x0100          /* mailbox bit 8 */
#define EN9                                                     0x0200          /* mailbox bit 9 */
#define EN10                                            0x0400          /* mailbox bit 10*/
#define EN11                                            0x0800          /* mailbox bit 11*/
#define EN12                                            0x1000          /* mailbox bit 12*/
#define EN13                                            0x2000          /* mailbox bit 13*/
#define EN14                                            0x4000          /* mailbox bit 14*/
#define EN15                                            0x8000          /* mailbox bit 15*/

/*
 * Locating the Queue in Local Memory Register
 * - Offset dch, Size 32 bits
 */
#define I2O_QUEUE_SIZE_4K                       0x0                     /* Aperture size 4 entries */
#define I2O_QUEUE_SIZE_8K                       0x0                     /* Aperture size 8 entries */
#define I2O_QUEUE_SIZE_16K                      0x0                     /* Aperture size 16 entries */
#define I2O_QUEUE_SIZE_32K                      0x0                     /* Aperture size 32 entries */
#define I2O_QUEUE_SIZE_64K                      0x0                     /* Aperture size 64 entries */

/*
 * Enumerate bits 0-31 for Jungo layer
 */

#define BIT0    0x00000001
#define BIT1    0x00000002
#define BIT2    0x00000004
#define BIT3    0x00000008
#define BIT4    0x00000010
#define BIT5    0x00000020
#define BIT6    0x00000040
#define BIT7    0x00000080
#define BIT8    0x00000100
#define BIT9    0x00000200
#define BIT10   0x00000400
#define BIT11   0x00000800
#define BIT12   0x00001000
#define BIT13   0x00002000
#define BIT14   0x00004000
#define BIT15   0x00008000
#define BIT16   0x00010000
#define BIT17   0x00020000
#define BIT18   0x00040000
#define BIT19   0x00080000
#define BIT20   0x00100000
#define BIT21   0x00200000
#define BIT22   0x00400000
#define BIT23   0x00800000
#define BIT24   0x01000000
#define BIT25   0x02000000
#define BIT26   0x04000000
#define BIT27   0x08000000
#define BIT28   0x10000000
#define BIT29   0x20000000
#define BIT30   0x40000000
#define BIT31   0x80000000


#ifdef _V3PBCREG_H_DATA_STRUCTURE_L_

/*
 * Structure definition for PBC registers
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
        {                               /* PCI CMD */
                DWORD io_en             :1;                     /* I/O access enable */
                DWORD mem_en    :1;                     /* memory access enable */
                DWORD master_en :1;                     /* PCI master enable */
                DWORD rfu1              :3;
                DWORD par_en    :1;                     /* parity enable */
                DWORD rfu2              :1;
                DWORD serr_en   :1;                     /* system error */
                DWORD fbb_en    :1;                     /* fast back to back enable */
                DWORD rfu3              :6;
                                            /* PCI STAT */
                DWORD rfu4              :7;
                DWORD fast_back :1;                     /* fast back to back target enable */
                DWORD par_rep   :1;                     /* data parity error report */
                DWORD devsel    :2;                     /* device select timing */
                DWORD rfu5              :1;
                DWORD t_abort   :1;                     /* target abort */
                DWORD m_abort   :1;                     /* master abort */
                DWORD sys_err   :1;                     /* system error */
                DWORD par_err   :1;                     /* parity error */
        } _bit; 
} PCI_CMD;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD vrev              :4;                     /* V3 revision ID */
                DWORD urev              :4;                     /* user revision ID */
                DWORD prog_if   :8;                     /* PCI programming interface code */
                DWORD sub_class :8;                     /* PCI subclass code */
                DWORD base_class :8;            /* PCI base class code */
        } _bit;
} PCI_CC_REV;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD line_size :8;                     /* cache line size */
                DWORD ltl               :3;                     /* unimplemented latency timer bits */
                DWORD lt                :5;                     /* latency timer */
                DWORD hdr_type  :8;                     /* unimplemented header type */
                DWORD bist              :8;                     /* unimplemented builtin self test */
        } _bit;
} PCI_HDR_CFG;


typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;                     /* PCI to internal aperture select */
                DWORD type              :2;                     /* address range type */
                DWORD prefetch  :1;                     /* prefetchable */
                DWORD rfu               :4;
                DWORD adr_base  :24;            /* base address */
        } _bit;
} PCI_IO_BASE;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;                     /* PCI to internal aperture select */
                DWORD type              :2;                     /* address range type */
                DWORD prefetch  :1;                     /* prefetchable */
                DWORD rfu               :16;
                DWORD adr_base  :12;            /* base address */
        } _bit;
} PCI_I2O_BASE;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;                     /* PCI-to-local aperture 0 select */
                DWORD type              :2;                     /* address range type */
                DWORD prefetch  :1;                     /* prefetchable */
                DWORD reserved1 :4;
                DWORD adr_basel :12;            /* low order base address */
                DWORD adr_base  :12;            /* base address */
        } _bit;
} PCI_BASE0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD io                :1;                     /* PCI-to-local aperture 0 select */
                DWORD type              :2;                     /* address range type */
                DWORD prefetch  :1;                     /* prefetchable */
                DWORD reserved2 :4;
                DWORD dos_mem   :3;                     /* DOS memory size */
                DWORD rfu               :3;
                DWORD adr_basel :6;                     /* low order base address */
                DWORD adr_base  :12;            /* base address */
        } _bit;
} PCI_BASE1;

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
                DWORD rfu                       :11;    /* */
                DWORD rom_base          :20;    /* expansion ROM base address */
        } _bit; 
} PCI_ROM;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD int_line          :8;             /* interrupt line */
                DWORD int_pin           :3;             /* interrupt pin */
                DWORD reserved          :5;             /* */
                DWORD min_gnt           :8;             /* minimum grant */
                DWORD max_lat           :8;             /* maximum latancy */
        } _bit; 
} PCI_BPARAM;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;   /* PCI base0 aperture enable */
                DWORD reg_enable        :1;   /* PCI base0 register enable */
                DWORD rfu1                      :2;
                DWORD adr_size          :4;   /* aperture size */
                DWORD swap                      :2;   /* byte swap control */
                DWORD rom_size          :2;   /* ROM size */
                DWORD rfu2                      :3;
                DWORD rd_post_inh       :1;   /* read posting inhibited */
                DWORD rfu3                      :4;
                DWORD map_adr           :12;  /* map address */
        } _bit;
} PCI_MAP0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;   /* PCI base0 aperture enable */
                DWORD reg_enable        :1;   /* PCI base0 register enable */
                DWORD rfu1                      :2;
                DWORD adr_size          :4;   /* aperture size */
                DWORD swap                      :2;   /* byte swap control */
                DWORD rfu2                      :5;
                DWORD rd_post_inh       :1;   /* read posting inhibited */
                DWORD rfu3                      :4;
                DWORD map_adr           :12;  /* map address */
        } _bit;
} PCI_MAP1;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;   /* PCI base1 aperture enable */
                DWORD reg_en            :1;   /* PCI base1 register enable */
                DWORD rfu1                      :2;
                DWORD adr_size          :4;   /* aperture size */
                DWORD swap                      :2;   /* byte swap control */
                DWORD rfu2                      :5;
                DWORD rd_post_dis       :1;   /* read post disable */
                DWORD rfu3                      :4;
                DWORD map_adr           :12;  /* map address */
        } _bit;
} PCI_I2O_MAP;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :1;
                DWORD intb_to_a         :1;   /* these are PCI bus interrupt routing */
                DWORD intc_to_a         :1;
                DWORD intd_to_a         :1;
                DWORD inta_to_b         :1;
                DWORD rfu2                      :1;
                DWORD intc_to_b         :1;
                DWORD intd_to_b         :1;
                DWORD inta_to_c         :1;
                DWORD intb_to_c         :1;
                DWORD rfu3                      :1;
                DWORD intd_to_c         :1;
                DWORD inta_to_d         :1;
                DWORD intb_to_d         :1;
                DWORD intc_to_d         :1;
                DWORD rfu4                      :9;
                DWORD dma0                      :1;   /* DMA channel 0 interrupt */
                DWORD dma1                      :1;   /* DMA channel 1 interrupt */
                DWORD rfu5                      :4;
                DWORD local                     :1;   /* local bus direct interrupt */
                DWORD mailbox           :1;   /* mailbox interrupt */
        } _bit;
} PCI_INT_STAT;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD inta_to_lb        :1;   /* interrupt routing configuration */
                DWORD intb_to_a         :1;
                DWORD intc_to_a         :1;
                DWORD intd_to_a         :1;
                DWORD inta_to_b         :1;
                DWORD intb_to_lb        :1;
                DWORD intc_to_b         :1;
                DWORD intd_to_b         :1;
                DWORD inta_to_c         :1;
                DWORD intb_to_c         :1;
                DWORD intc_to_lb        :1;
                DWORD intd_to_c         :1;
                DWORD inta_to_d         :1;
                DWORD intb_to_d         :1;
                DWORD intc_to_d         :1;
                DWORD intd_to_lb        :1;
                DWORD mode_a            :2;   /* INTA_ interrupt mode */
                DWORD mode_b            :2;   /* INTB_ interrupt mode */
                DWORD mode_c            :2;   /* INTC_ interrupt mode */
                DWORD mode_d            :2;   /* INTD_ interrupt mode */
                DWORD dma0                      :1;   /* DMA channel 0 interrupt enable */
                DWORD dma1                      :1;   /* DMA channel 1 interrupt enable */
                DWORD rfu                       :4;
                DWORD local                     :1;   /* local bus direct tnterrupt enable */
                DWORD mailbox           :1;   /* mailbox interrupt enable */
        } _bit;
} PCI_INT_CFG;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;   /* local to PCI aperture enable */
                DWORD rfu1                      :2;
                DWORD prefetch          :1;   /* prefetch enable */
                DWORD adr_size          :4;   /* aperture size */
                DWORD swap                      :2;   /* byte swap control */
                DWORD rfu2                      :10;
                DWORD adr_base          :12;  /* base address */
        } _bit;
} LB_BASE0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;   /* local to PCI aperture enable */
                DWORD rfu1                      :2;
                DWORD prefetch          :1;   /* prefetch enable */
                DWORD adr_size          :4;   /* aperture size */
                DWORD swap                      :2;   /* byte swap control */
                DWORD rfu2                      :10;
                DWORD adr_base          :12;  /* base address */
        } _bit;
} LB_BASE1;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :17;
                DWORD type                      :3;   /* access type */
                DWORD map_adr           :12;  /* map address */
        } _bit;
} LB_MAP0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu                       :17;
                DWORD type                      :3;   /* access type */
                DWORD map_adr           :12;  /* map address */
        } _bit;
} LB_MAP1;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD enable            :1;   /* local to PCI aperture enable */
                DWORD rfu1                      :5;
                DWORD swap                      :2;   /* byte swap control */
                DWORD adr_base          :8;   /* base address */
                                                                  /* LB_MAP */
                DWORD rfu2                      :8;
                DWORD map_addr          :8;   /* map address */
        } _bit;
} LB_BASE2;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD region_0          :2;   /* LB_SIZE */
                DWORD region_1          :2;   /* local bus width region 1 */
                DWORD region_2          :2;   /* local bus width region 2 */
                DWORD region_3          :2;   /* local bus width region 3 */
                DWORD region_4          :2;   /* local bus width region 4 */
                DWORD region_5          :2;   /* local bus width region 5 */
                DWORD region_6          :2;   /* local bus width region 6 */
                DWORD region_7          :2;   /* local bus width region 7 */
                DWORD region_8          :2;   /* local bus width region 8 */
                DWORD region_9          :2;   /* local bus width region 9 */
                DWORD region_a          :2;   /* local bus width region a */
                DWORD region_b          :2;   /* local bus width region b */
                DWORD region_c          :2;   /* local bus width region c */
                DWORD region_d          :2;   /* local bus width region d */
                DWORD region_e          :2;   /* local bus width region e */
                DWORD region_f          :2;   /* local bus width region f */
        } _bit;
} LB_SIZE;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu                       :16;
                DWORD adr_base          :16;  /* internal to local register map base address */
        } _bit;
} LB_IO_BASE;

typedef union
{
        DWORD _dword;
        struct
        {                             /* FIFO_CFG */
                DWORD lb_rd_pci0        :2;   /* FIFO control local bus read from PCI aperture 0 */
                DWORD lb_rd_pci1        :2;   /* FIFO control local bus read from PCI aperture 1 */
                DWORD lb_wr_pci         :2;   /* FIFO control local bus write from PCI aperture 0 & 1 */
                DWORD lbrst_max         :2;   /* local bus max burst size */
                DWORD pci_rd_lb0        :2;   /* FIFO control PCI bus read from local bus aperture 0 */
                DWORD pci_rdlb1         :2;   /* FIFO control PCI bus read from local aperture 1 */
                DWORD pci_wr_lb         :2;   /* FIFO control PCI bus read from local aperture 0 & 1 */
                DWORD pbrst_max         :2;   /* PCI bus max burst size */

                                  /* FIFO_PRIORITY */
                DWORD pci_rd0           :2;   /* PCI read flush strategy for aperture 0 */
                DWORD pci_rd1           :2;   /* PCI read flush strategy for aperture 1 */
                DWORD pci                       :1;   /* PCI bus request priority */
                DWORD rfu1                      :1;
                DWORD lb_rd0            :2;   /* local bus read flush strategy for aperture 0 */
                DWORD lb_rd1            :1;   /* local bus read flush strategy for aperture 1 */
                DWORD local                     :1;   /* local bus request priority */
                DWORD rfu2                      :3;
        } _bit;
} FIFO_CFG;

typedef union
{
        DWORD _dword;
        struct
        {                                 /* FIFO_STAT */
                DWORD p2l_rd0           :2;   /* local bus read from PCI bus aperture 0 FIFO read status */
                DWORD p2l_rd1           :2;   /* local bus read from PCI bus aperture 1 FIFO read status */
                DWORD p2l_wr            :2;   /* local bus write read from PCI bus aperture FIFO read status */
                DWORD rfu1                      :2;
                DWORD l2p_rd0           :2;   /* PCI bus read from local bus aperture 0 FIFO read status */
                DWORD l2p_rd1           :2;   /* PCI bus read from local bus aperture 1 FIFO read status */
                DWORD l2p_wr            :2;   /* PCI bus write read from local bus aperture FIFO read status */
                DWORD rfu2                      :2;
                                                                  /* LB_ISTAT */
                DWORD dma0                      :1;   /* interrupt request */
                DWORD dma1                      :1;   /* interrupt request */
                DWORD rfu3                      :2;
                DWORD pci_int           :1;   /* interrupt request */
                DWORD pci_wr            :1;   /* interrupt request */
                DWORD pci_rd            :1;   /* interrupt request */
                DWORD mailbox           :1;   /* interrupt request */
                                                                  /* LB_IMASK */
                DWORD dma0_mask         :1;   /* interrupt enable */
                DWORD dma1_mask         :1;   /* interrupt enable */
                DWORD rfu4                      :2;
                DWORD pci_int_mask      :1;   /* interrupt enable */
                DWORD pci_wr_mask       :1;   /* interrupt enable */
                DWORD pci_rd_mask       :1;   /* interrupt enable */
                DWORD mailbox_mask      :1;   /* interrupt enable */
        } _bit;
} FIFO_STAT;
 
typedef union
{
        DWORD _dword;
        struct
        {                                                         /* SYSTEM */
                DWORD pci_wr_lb         :1;   /* PCI to local bus FIFo flush */
                DWORD pci_rd_lb0        :1;   /* PCI read from local bus (aperture 0) FIFO flush */
                DWORD pci_rd_lb1        :1;   /* PCI read from local bus (aperture 1) FIFO flush */
                DWORD rfu1                      :1;
                DWORD lb_wr_pci         :1;   /* local to PCI write FIFo flush */
                DWORD lb_rd_pci0        :1;   /* local read from PCI bus (aperture 0) FIFO flush */
                DWORD lb_rd_pci1        :1;   /* local read from PCI bus (aperture 1) FIFO flush */
                DWORD rfu2                      :1;
                DWORD fast_req          :1;   /* follow Am29030 protocol */
                DWORD poe                       :1;   /* local bus parity */
                DWORD sda_in            :1;   /* serial PROM data in */
                DWORD sda_out           :1;   /* serial PROM data out */
                DWORD scl                       :1;   /* serial PROM clock output */
                DWORD sprom_en          :1;   /* serial PROM software access enable */
                DWORD lock                      :1;   /* lock system register contents */
                DWORD rst_out           :1;   /* reset output control */
                DWORD rfu3                      :8;
                                                                  /* LB_CFG */
                DWORD rdy_en            :1;   /* ready enable */
                DWORD err_en            :1;   /* BTERM/ERR enable */
                DWORD lb_int            :1;   /* local bus interrupt enable */
                DWORD rfu4                      :2;
                DWORD to_length         :1;   /* local bus timeout time constant */
                DWORD rfu5                      :2;
        } _bit;
} SYSTEM;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu1                      :1;
                DWORD dma_wtype         :3;   /* DMA Write to PCI Bus */
                DWORD rfu2                      :1;
                DWORD dma_rtype         :3;   /* DMA Read from PCI Bus */
                DWORD ad_low            :2;   /* PCI AD[0:1] override value */
                DWORD rfu3                      :2;
                DWORD en3v                      :1;   /* Enable I/O buffers for 3.3V */ 
                DWORD io_dis            :1;   /* Disable PCI_IO_BASE decoder */
                DWORD io_reg_dis        :1;   /* Disable PCI_IO_BASE register */
                DWORD i2o_en            :1;   /* I2O enable */ 
                DWORD rfu4                      :16;
        } _bit;
} PCI_CFG;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD adr                       :32;  /* PCI byte address */
        } _bit;
} DMA_PCI_ADDR0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD adr                       :32;  /* local byte address */
        } _bit;
} DMA_LOCAL_ADDR0;

typedef union
{
        DWORD _dword;
        struct
        {
                                                                  /* DMA_LENGTH0 */
                DWORD count                     :20;  /* tranfser count */
                DWORD rfu1                      :4;
                                  /* DMA_CSR0 */
                DWORD dma_ipr           :1;   /* DMA initiate process*/
                DWORD abort                     :1;   /* abort current DMA */
                DWORD swap                      :2;   /* byte swap control */
                DWORD direction         :1;   /* DMA direction */
                DWORD priority          :1;   /* relative DMA channel priority */
                DWORD rfu2                      :1;
                DWORD chain                     :1;   /* enable DMA chaining */
        } _bit;
} DMA_LENGTH0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu                       :4;
                DWORD ctlb_adr          :28;  /* DMA control block address */
        } _bit;
} DMA_CTLB_ADR0;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD adr                       :32;  /* PCI byte address */
        } _bit;
} DMA_PCI_ADDR1;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD adr                       :32;  /* local byte address */
        } _bit;
} DMA_LOCAL_ADDR1;

typedef union
{
        DWORD _dword;
        struct
        {
                                                                  /* DMA_LENGTH1 */
                DWORD count                     :20;  /* tranfser count */
                DWORD rfu1                      :4;
                                  /* DMA_CSR1 */
                DWORD dma_ipr           :1;   /* DMA initiate process*/
                DWORD abort                     :1;   /* abort current DMA */
                DWORD swap                      :2;   /* byte swap control */
                DWORD direction         :1;   /* DMA direction */
                DWORD priority          :1;   /* relative DMA channel priority */
                DWORD rfu2                      :1;
                DWORD chain                     :1;   /* enable DMA chaining */
        } _bit;
} DMA_LENGTH1;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD rfu                       :4;
                DWORD ctlb_adr          :28;  /* DMA control block address */
        } _bit;
} DMA_CTLB_ADR1;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD ptr               :32;  /* pointer to I2O queue */
        } _bit;
} I2O_POINTER;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD mail_data3        :8;
                DWORD mail_data2        :8;
                DWORD mail_data1        :8;
                DWORD mail_data0        :8;
        } _bit;
} MAIL_DATA0_3;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD mail_data7        :8;
                DWORD mail_data6        :8;
                DWORD mail_data5        :8;
                DWORD mail_data4        :8;
        } _bit;
} MAIL_DATA4_7;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD mail_data11       :8;
                DWORD mail_data10       :8;
                DWORD mail_data9        :8;
                DWORD mail_data8        :8;
        } _bit;
} MAIL_DATA8_11;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD mail_data15       :8;
                DWORD mail_data14       :8;
                DWORD mail_data13       :8;
                DWORD mail_data12       :8;
        } _bit;
} MAIL_DATA12_15;

typedef union
{
        DWORD _dword;
        struct
        {
                                                                  /* PCI_MAIL_IEWR */
                DWORD wr_en0            :1;   /* write interrupt enable for mailbox 0 */
                DWORD wr_en1            :1;
                DWORD wr_en2            :1;
                DWORD wr_en3            :1;
                DWORD wr_en4            :1;
                DWORD wr_en5            :1;
                DWORD wr_en6            :1;
                DWORD wr_en7            :1;
                DWORD wr_en8            :1;
                DWORD wr_en9            :1;
                DWORD wr_en10           :1;
                DWORD wr_en11           :1;
                DWORD wr_en12           :1;
                DWORD wr_en13           :1;
                DWORD wr_en14           :1;
                DWORD wr_en15           :1;
                                                                  /* PCI_MAIL_IERD */
                DWORD rd_en0            :1;   /* read interrupt rd_enable for mailbox 0 */
                DWORD rd_en1            :1;
                DWORD rd_en2            :1;
                DWORD rd_en3            :1;
                DWORD rd_en4            :1;
                DWORD rd_en5            :1;
                DWORD rd_en6            :1;
                DWORD rd_en7            :1;
                DWORD rd_en8            :1;
                DWORD rd_en9            :1;
                DWORD rd_en10           :1;
                DWORD rd_en11           :1;
                DWORD rd_en12           :1;
                DWORD rd_en13           :1;
                DWORD rd_en14           :1;
                DWORD rd_en15           :1;
        } _bit;
} PCI_MAIL_IEWR;

typedef union
{
        DWORD _dword;
        struct
        {
                                                                  /* LB_MAIL_IEWR */
                DWORD wr_en0            :1;   /* write interrupt enable for mailbox 0 */
                DWORD wr_en1            :1;
                DWORD wr_en2            :1;
                DWORD wr_en3            :1;
                DWORD wr_en4            :1;
                DWORD wr_en5            :1;
                DWORD wr_en6            :1;
                DWORD wr_en7            :1;
                DWORD wr_en8            :1;
                DWORD wr_en9            :1;
                DWORD wr_en10           :1;
                DWORD wr_en11           :1;
                DWORD wr_en12           :1;
                DWORD wr_en13           :1;
                DWORD wr_en14           :1;
                DWORD wr_en15           :1;
                                                                  /* LB_MAIL_IERD */
                DWORD rd_en0            :1;   /* read interrupt enable for mailbox 0 */
                DWORD rd_en1            :1;
                DWORD rd_en2            :1;
                DWORD rd_en3            :1;
                DWORD rd_en4            :1;
                DWORD rd_en5            :1;
                DWORD rd_en6            :1;
                DWORD rd_en7            :1;
                DWORD rd_en8            :1;
                DWORD rd_en9            :1;
                DWORD rd_en10           :1;
                DWORD rd_en11           :1;
                DWORD rd_en12           :1;
                DWORD rd_en13           :1;
                DWORD rd_en14           :1;
                DWORD rd_en15           :1;
        } _bit;
} LB_MAIL_IEWR;

typedef union
{
        DWORD _dword;
        struct
        {
                                                                  /* MAIL_WR_STAT */
                DWORD wr_stat0          :1;   /* write interrupt status for mailbox 0 */
                DWORD wr_stat1          :1;
                DWORD wr_stat2          :1;
                DWORD wr_stat3          :1;
                DWORD wr_stat4          :1;
                DWORD wr_stat5          :1;
                DWORD wr_stat6          :1;
                DWORD wr_stat7          :1;
                DWORD wr_stat8          :1;
                DWORD wr_stat9          :1;
                DWORD wr_stat10         :1;
                DWORD wr_stat11         :1;
                DWORD wr_stat12         :1;
                DWORD wr_stat13         :1;
                DWORD wr_stat14         :1;
                DWORD wr_stat15         :1;
                                                                  /* MAIL_RD_STAT */
                DWORD rd_stat0          :1;   /* read interrupt status for mailbox 0 */
                DWORD rd_stat1          :1; 
                DWORD rd_stat2          :1;
                DWORD rd_stat3          :1;
                DWORD rd_stat4          :1;
                DWORD rd_stat5          :1;
                DWORD rd_stat6          :1;
                DWORD rd_stat7          :1;
                DWORD rd_stat8          :1;
                DWORD rd_stat9          :1;
                DWORD rd_stat10         :1;
                DWORD rd_stat11         :1;
                DWORD rd_stat12         :1;
                DWORD rd_stat13         :1;
                DWORD rd_stat14         :1;
                DWORD rd_stat15         :1;
        } _bit;
} MAIL_WR_STAT;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD online            :1;   /* I2O device online */
                DWORD rfu1                      :7;
                DWORD qsize                     :3;   /* queue size */
                DWORD rfu2                      :9;
                DWORD base                      :12;  /* queue base address */
        } _bit;
} QBA_MAP;

typedef union
{
        DWORD _dword;
        struct
        {
                DWORD delay                     :8;  /* delay between discriptors */ 
                DWORD rfu                       :24;
        } _bit;
} DMA_DELAY;

/*
 * PCI Configuration registers structures
 */
typedef struct 
{
        PCI_VENDOR              _pci_vendor;
        PCI_CMD                 _pci_cmd;
        PCI_CC_REV              _pci_cc_rev;
        PCI_HDR_CFG             _pci_io_cfg;
        PCI_IO_BASE             _pci_io_base;
        PCI_BASE0               _pci_base0;
        PCI_BASE1               _pci_base1;
        DWORD                   _rfu1[4];       
        PCI_SUB_VENDOR  _pci_sub_vendor;        
        PCI_ROM                 _pci_rom;
        DWORD                   _rfu2[2];       
        PCI_BPARAM              _pci_bparam;
        PCI_MAP0                _pci_map0;      
        PCI_MAP1                _pci_map1;
        PCI_INT_STAT    _pci_int_stat;  
        PCI_INT_CFG             _pci_int_cfg;           
        DWORD                   _rfu3;  
        LB_BASE0                _lb_base0;
        LB_BASE1                _lb_base1;      
        LB_MAP0                 _lb_map0;
        LB_MAP1                 _lb_map1;
        LB_BASE2                _lb_base2;
        LB_SIZE                 _lb_size;
        LB_IO_BASE              _lb_io_base;            
        FIFO_CFG                _fifo_cfg;
        FIFO_STAT               _fifo_stat;             
    SYSTEM                      _system;
        PCI_CFG                 _pci_cfg;
        DMA_PCI_ADDR0   _dma_pci_addr0;
        DMA_LOCAL_ADDR0 _dma_local_addr0;    
        DMA_LENGTH0             _dma_length0; 
    DMA_CTLB_ADR0       _dma_ctlb_adr0;
        DMA_PCI_ADDR1   _dma_pci_addr1;
        DMA_LOCAL_ADDR1 _dma_local_addr1;
        DMA_LENGTH1             _dma_length1; 
    DMA_CTLB_ADR1       _dma_ctlb_adr1;
        DWORD                   _rfu6[8];       
        MAIL_DATA0_3    _mail_data0_3;
        MAIL_DATA4_7    _mail_data4_7;
        MAIL_DATA8_11   _mail_data8_11;
        MAIL_DATA12_15  _mail_data12_15;
        PCI_MAIL_IEWR   _pci_mail_iewr;
        LB_MAIL_IEWR    _lb_mail_iewr;
        MAIL_WR_STAT    _mail_wr_stat;
        DWORD                   _rfu7;
        DMA_DELAY               _dma_delay;
        DWORD                   _rfu8[7];
} PBC_REG;

/*
 * PCI Configuration registers I2O structures
 */
typedef struct 
{
        PCI_VENDOR              _pci_vendor;
        PCI_CMD                 _pci_cmd;
        PCI_CC_REV              _pci_cc_rev;
        PCI_HDR_CFG             _pci_io_cfg;
        PCI_I2O_BASE    _pci_i2o_base;
        DWORD                   _rfu0;
        PCI_IO_BASE             _pci_io_base;
        DWORD                   _rfu1[4];       
        PCI_SUB_VENDOR  _pci_sub_vendor;        
        PCI_ROM                 _pci_rom;
        DWORD                   _rfu2[2];       
        PCI_BPARAM              _pci_bparam;
        PCI_MAP0                _pci_map0;      
        PCI_I2O_MAP             _pci_i2o_map;
        PCI_INT_STAT    _pci_int_stat;  
        PCI_INT_CFG             _pci_int_cfg;           
        DWORD                   _rfu3;  
        LB_BASE0                _lb_base0;
        LB_BASE1                _lb_base1;      
        LB_MAP0                 _lb_map0;
        LB_MAP1                 _lb_map1;
        LB_BASE2                _lb_base2;
        LB_SIZE                 _lb_size;
        LB_IO_BASE              _lb_io_base;            
        FIFO_CFG                _fifo_cfg;
        FIFO_STAT               _fifo_stat;             
    SYSTEM                      _system;
        PCI_CFG                 _pci_cfg;
        DMA_PCI_ADDR0   _dma_pci_addr0;
        DMA_LOCAL_ADDR0 _dma_local_addr0;    
        DMA_LENGTH0             _dma_length0; 
    DMA_CTLB_ADR0       _dma_ctlb_adr0;
        DMA_PCI_ADDR1   _dma_pci_addr1;
        DMA_LOCAL_ADDR1 _dma_local_addr1;
        DMA_LENGTH1             _dma_length1; 
    DMA_CTLB_ADR1       _dma_ctlb_adr1;
        I2O_POINTER             _ifl_tail;
        I2O_POINTER             _ifl_head;
        I2O_POINTER             _ipl_tail;
        I2O_POINTER             _ipl_head;
        I2O_POINTER             _opl_tail;
        I2O_POINTER             _opl_head;
        I2O_POINTER             _ofl_tail;
        I2O_POINTER             _ofl_head;
        MAIL_DATA0_3    _mail_data0_3;
        MAIL_DATA4_7    _mail_data4_7;
        MAIL_DATA8_11   _mail_data8_11;
        MAIL_DATA12_15  _mail_data12_15;
        PCI_MAIL_IEWR   _pci_mail_iewr;
        LB_MAIL_IEWR    _lb_mail_iewr;
        MAIL_WR_STAT    _mail_wr_stat;
        QBA_MAP                 _qba_map;
        DMA_DELAY               _dma_delay;
        DWORD                   _rfu8[7];
} PBC_I2O_REG;

#endif /* _V3PBCREG_H_DATA_STRUCTURE_L_ */

#ifdef __cplusplus
}
#endif

#endif /* _V3PBCREG_H_ */
