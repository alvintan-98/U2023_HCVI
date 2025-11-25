#define _LTX_ /* !!! Please, keep all LTX modifications inside an #ifdef -> helps on upgrades !!! */

/* LTX Revision History:
 *
 * 01-02-22   pssm SPR LTXun14139 - all LTX modifications are inside an '#ifdef _LTX_' for documentation
 *                                - changed number of UARTs from 2 to 1
 *                                - changed BBRAM_SIZE from 8K to 4K
 *                                - included 'CBUS_INT_VEC' and 'CBUS_INT_LVL'
 *                                - included 'TM_INT1_VEC' and 'TM_INT1_LVL'
 *                                - included 'TM_INT2_VEC' and 'TM_INT2_LVL'
 *                                - included 'TM_INT3_VEC' and 'TM_INT3_LVL'
 *                                - removed definitions of PIC1_BASE_ADR and PIC2_BASE_ADR
*/
/* mv1600.h - Motorola MVME1600 board header */

/* Copyright 1984-1999 Wind River Systems, Inc. */

/*
modification history
--------------------
01r,13mar99,dat  SPR 9087, removed DRAM_SIZE which was incorrect
01q,04nov96,tam  added definition of DEC_CLOCK_FREQ (spr #7423).
01p,30oct96,tam  added CPU_TYPE_603EV definition (spr #7412).
01o,11oct96,tam  added new macros and removed unecessary ones.
		 renamed IO_SYNC to EIEIO_SYNC, SPR #7346.
01n,26sep96,mas  added board-dependent macros for sysCache.c (L2 cache); added
		 generic macros IO_SYNC and EIEIO.
01m,13aug96,tam  changed some VME macro and fixed  PCI2VME_SLV1_END_ADRS
		 definition.
01l,07aug96,mas  fix for SPR 6824&6889: 1305 -> 1300; merged w/1603 code; now
		 supports generic byteNvRam.c NV ram driver.
01k,04jun96,mas  updated to support MVME1305:
		 - added BSP configuration parameters/switches.
		 - added support for second PCI slot.
		 - added support for generic NVRAM driver.
		 - Memory sizes for PCI Mem & PCI ISA Mem increased to 16 Meg 
		 (SPR6594).
01j,01aug96,tam	 added MPC105 MCCR1 bank row bit count definitions.
		 added CPU_TYPE_604E macro to support the PPC604EV.
		 added macros to calculate the memory bus clock speed.
01i,25jul96,tam	 removed RAM_DST_ADRS definition.
01h,22jul96,tam	 added include of timestamDev.h. changed CPU_SPEED to
		 MEMORY_BUS_SPEED. removed CPU_SPEED_MHZ.
01g,10jun96,tam  added RAM_DST_ADRS for rom resident images. Added MV1600_BCR_
		 macros, specific to ultra boards (spr #6696).
01f,23apr96,tam  changed VME_WINDOW_A32_SIZE from 0x04000000 to 0x10000000. 
01e,28mar96,jds  added definitions for the ncr8xx scsi driver
01g,04apr96,tpr  added CPU_TYPE_603E.
01f,20feb96,tpr  cleaned up following PPC603 PPC604 split.
01e,23oct95,kvk  rearranged the addresses mapped by default on the VME.
01d,11oct95,kvk  fixed a bug in the BANK0_VAL and BANK2_VAL macros.
01c,17jul95,kvk  added MPC105 specific stuff.
01b,15feb95,vin	 cleaned up.
01a,14nov94,vin  written.
*/

/*
This file contains I/O addresses and related constants for the
Motorola MVME1600 VME board. 
*/

#ifndef	INCmv160xh
#define	INCmv160xh

#include "drv/vme/vmechip2.h"
#include "drv/timer/timerDev.h"
#include "drv/timer/timestampDev.h"
#include "drv/mem/memDev.h"
#include "drv/intrCtl/i8259a.h"


/* Generic macros */

#ifndef EIEIO_SYNC
# define EIEIO_SYNC  __asm__(" eieio; sync")
#endif  /* EIEIO_SYNC */

#ifndef EIEIO
# define EIEIO	__asm__(" eieio")
#endif  /* EIEIO */

/* Bus dependency
	- Applies to MV1600, MV1300
	- ULTRA cards are stand-alone
*/

#define BUS			VME_BUS

/* serial ports (COM1,COM2)
	- 2 ports on MV1603, 1604, and ULTRA boards
	- 1 port on MV1300 (COM1); optional ports via add-on PCM
*/

#ifdef MV1300
#define COM1_BASE_ADR           (CPU_PCI_ISA_IO_ADRS + 0x03f8)  /* com port 1 */
#else
#define COM1_BASE_ADR		pc87303_COM1	/* serial port 1 */
#endif  /* MV1300 */
#define COM2_BASE_ADR		pc87303_COM2	/* serial port 2 */
#define COM1_INT_LVL            0x04		/* com port 1 interrupt level */
#define COM2_INT_LVL            0x03		/* com port 2 interrupt level */
#define COM1_INT_VEC            (INT_VEC_IRQ0 + COM1_INT_LVL)
#define COM2_INT_VEC            (INT_VEC_IRQ0 + COM2_INT_LVL)
#define UART_REG_ADDR_INTERVAL  1       	/* addr diff of adjacent regs */
#ifdef MV1300
#define N_UART_CHANNELS 	1		/* No. serial I/O channels */
#define N_SIO_CHANNELS	 	1		/* No. serial I/O channels */
#define NUM_PCI_DEVS		5		/* No. PCI devices */
#else
#ifdef _LTX_
#define N_UART_CHANNELS 	1		/* No. serial I/O channels */
#define N_SIO_CHANNELS	 	1		/* No. serial I/O channels */
#else _LTX_
#define N_UART_CHANNELS 	2		/* No. serial I/O channels */
#define N_SIO_CHANNELS	 	2		/* No. serial I/O channels */
#endif _LTX_
#define NUM_PCI_DEVS		4		/* No. PCI devices */
#endif  /* MV1300 */


/* memory map as seen from CPU */

#define CPU_PCI_ISA_IO_ADRS	0x80000000	/* base addr of PCI/ISA/IO */
#define CPU_PCI_ISA_IO_SIZE	0x00010000	/* 64 kbytes */

#define CPU_PCI_CNFG_ADRS	0x80800000	/* base of PCI config space */
#define CPU_PCI_CNFG_SIZE	0x00100000	/* 1 meg */

#define CPU_PCI_IO_ADRS		0x81000000	/* base of PCI I/O addr */
#define CPU_PCI_IO_SIZE		0x00080000	/* 512 kbytes */

#define CPU_PCI_IACK_ADRS	0xbfffe000	/* base of PCI IACK addr */
#define CPU_PCI_IACK_SIZE	0x00002000	/* 8 kbytes */

#define CPU_PCI_ISA_MEM_ADRS	0xc0000000	/* base of PCI ISA mem addr */
#define CPU_PCI_ISA_MEM_SIZE	0x01000000	/* 16 meg */

#define CPU_PCI_MEM_ADRS	0xc1000000	/* base of PCI mem address */
#define CPU_PCI_MEM_SIZE	0x01000000	/* 16 meg */

/* memory map as seen on the PCI bus */

#define PCI_CNFG_ADRS		0x00800000	/* base of PCI config space */
#define PCI_IO_ADRS		0x01000000	/* base of PCI I/O address */
#define PCI_MEM_ADRS		0x01000000	/* base of PCI MEM address */
#define PCI2DRAM_BASE_ADRS	0x80000000	/* memory seen from PCI bus */

/* PCI config space Map */

#define CNFG_IBC_ADRS		(CPU_PCI_CNFG_ADRS + 0x00800) /* IBC */
#define CNFG_SCSI_ADRS		(CPU_PCI_CNFG_ADRS + 0x01000) /* SCSI */
#define CNFG_VME2PCI_ADRS	(CPU_PCI_CNFG_ADRS + 0x02000) /* VME2PCI */
#define CNFG_LN_ADRS		(CPU_PCI_CNFG_ADRS + 0x04000) /* LAN 79970 */
#define CNFG_VGA_ADRS		(CPU_PCI_CNFG_ADRS + 0x08000) /* VGA GD5434 */
#define CNFG_PMC_ADRS		(CPU_PCI_CNFG_ADRS + 0x10000) /* extra  */

/* PCI vendor - device IDs */

#define PCI_ID_IBC		0x04848086	/* Id for I82378 IBC */
#define PCI_ID_VME2PCI 		0x48001057	/* Id for VME2PCI chip */
#define PCI_ID_NCR825           0x00031000      /* Id for NCR53c825 */
#define PCI_ID_NCR810         	0x00011000      /* Id for NCR53c810 */
#define PCI_ID_LN_AMD		0x20001022	/* Id PCNET AMD lance chip */
#define PCI_ID_LN_DEC		0x00021011	/* Id DEC chip 21040 */

/* PCI I/O device map */

#define PCI_IO_IBC_ADRS		(PCI_IO_ADRS + 0x00000)		/* IBC I/O */
#define PCI_IO_SCSI_ADRS	(PCI_IO_ADRS + 0x10000)		/* 53C825 */
#define PCI_IO_LN_ADRS		(PCI_IO_ADRS + 0x20000)		/* PCnet */
#define PCI_IO_VGA_ADRS		(PCI_IO_ADRS + 0x30000)		/* GD5434 */
#define PCI_IO_PMC_ADRS		(PCI_IO_ADRS + 0x40000)		/* extra */
#define PCI_IO_VME2PCI_ADRS	(PCI_IO_ADRS + 0x50000)		/* VME2PCI */

#define SCSI_BASE_ADRS          (CPU_PCI_IO_ADRS + 0x10000)     /* NCR8xx */

/* PCI to memory map */

/* putting out an address 0x80000000 on the PCI BUS, puts out an address 0 
 * on the processor bus.
 */

#define PCI2CPU_TRANSLATE(x)	(0x80000000 + (x))

/* ISA IO device addresses */

/* i82378 ISA bridge Controller (IBC) */

#define IBC_BASE_ADRS		CPU_PCI_ISA_IO_ADRS

/* pc87303 ISA super IO device (ISASIO) keybrd, serial, Parallel port */

#define pc87303_KBD_CTRL	(CPU_PCI_ISA_IO_ADRS + 0x0064)	/* keyboard */
#define pc87303_INDX_REG	(CPU_PCI_ISA_IO_ADRS + 0x0398)	/* index reg */
#define pc87303_DATA_REG	(CPU_PCI_ISA_IO_ADRS + 0x0399)	/* data reg */
#define pc87303_PP		(CPU_PCI_ISA_IO_ADRS + 0x03bc)	/* parallel */
#define pc87303_COM1		(CPU_PCI_ISA_IO_ADRS + 0x03f8)	/* serial 1 */
#define pc87303_COM2		(CPU_PCI_ISA_IO_ADRS + 0x02f8)	/* serial 2 */
#define pc87303_FDC		(CPU_PCI_ISA_IO_ADRS + 0x03f0)	/* floppy */

/* z85230 synchronous & Asynchronous serial communications chip */

#define z85230_PORTB_CTRL	(CPU_PCI_ISA_IO_ADRS + 0x0840)	/* serial 4 */
#define z85230_PORTB_DATA	(CPU_PCI_ISA_IO_ADRS + 0x0841)	
#define z85230_PORTA_CTRL	(CPU_PCI_ISA_IO_ADRS + 0x0842)	/* serial 3 */
#define z85230_PORTA_DATA	(CPU_PCI_ISA_IO_ADRS + 0x0843)

/* z8536 timer chip */

#define	z8536_PORTC_DATA	(CPU_PCI_ISA_IO_ADRS + 0x0844)
#define	z8536_PORTB_DATA	(CPU_PCI_ISA_IO_ADRS + 0x0845)
#define	z8536_PORTA_DATA	(CPU_PCI_ISA_IO_ADRS + 0x0846)
#define	z8536_PORT_CTRL		(CPU_PCI_ISA_IO_ADRS + 0x0847)

/* NON-VOLATILE RAM */

#ifdef MV1300
/* ns28c64 non volatile ram */

#define NV_RAM_LSB_REG          (CPU_PCI_ISA_IO_ADRS + 0x0074)
#define NV_RAM_MSB_REG          (CPU_PCI_ISA_IO_ADRS + 0x0075)
#define NV_RAM_DAT_REG          (CPU_PCI_ISA_IO_ADRS + 0x0077)
#define NV_RAM_DELAY		300
#else
/* m48T18 non volatile ram & RTC*/

#define NV_RAM_LSB_REG		(CPU_PCI_ISA_IO_ADRS + 0x0074)
#define	NV_RAM_MSB_REG		(CPU_PCI_ISA_IO_ADRS + 0x0075)
#define NV_RAM_DAT_REG		(CPU_PCI_ISA_IO_ADRS + 0x0077)
#endif  /* MV1300 */

#define	BBRAM_ADRS		0		/* base address */
#ifdef _LTX_
#define	BBRAM_SIZE 0x2000 /* 8 kbyte total size */
#else _LTX_
#define	BBRAM_SIZE		0x1000		/* 4 kbyte total size */
#endif _LTX_

/* factory ethernet address */
#define	BB_ENET			((char *)(BBRAM_ADRS + 0x1f2c))

/* MK48T08 bb time of day clk */
#define	TOD_CLOCK 		((char *)(BBRAM_ADRS + 0x1ff8))

#define NV_RAM_IO_MAPPED	/* nvram is io mapped in ISA space */

#define NV_RAM_READ(x)		sysNvRead (x)
#define NV_RAM_WRITE(x,y)	sysNvWrite (x,y)

/* board cpu and DRAM configuration registers */

#define	CCR_REG_OFFSET		0x800
#define	SHR_REG_OFFSET		0x801
#define	BCR_REG_OFFSET		0x802
#define	RSR_REG_OFFSET		0x804

#define MV1600_CCR		((char *)(CPU_PCI_ISA_IO_ADRS + CCR_REG_OFFSET))
#define MV1600_SHR		((char *)(CPU_PCI_ISA_IO_ADRS + SHR_REG_OFFSET))
#define MV1600_BCR		((char *)(CPU_PCI_ISA_IO_ADRS + BCR_REG_OFFSET))
#define	MV1600_RSR		((char *)(CPU_PCI_ISA_IO_ADRS + RSR_REG_OFFSET))

#define MV1600_CCR_CLK_MSK	0x0c	/* Bus clock Mask */
#define MV1600_CCR_CPU_MSK	0xf0	/* cpu mask */
#define MV1600_CCR_L2P_MSK	0x03	/* l2 cache mask */

#define MV1600_CCR_CPU_CLK_66	0x0c	/* cpu external Bus clock 66 Mhz */
#define MV1600_CCR_CPU_CLK_50	0x08	/* cpu external Bus clock 50 Mhz */
#define MV1600_CCR_CPU_CLK_40	0x04	/* cpu external Bus clock 40 Mhz */
#define MV1600_CCR_CPU_CLK_33	0x00	/* cpu external Bus clock 33 Mhz */
#define MV1600_CCR_GEN15	0x10	/* genesis 1.5 cpu type */
#define MV1600_CCR_L2_512	0x00	/* 512kb L2 cache */
#define MV1600_CCR_L2_256	0x01	/* 256kb L2 cache */
#define MV1600_CCR_L2_1024	0x10	/* 1Mb L2 cache */
#define MV1600_CCR_L2_NC	0x11	/* no cache */

/* cpu and decrementer speed macros */

#ifdef	ULTRA
#define	MEMORY_BUS_SPEED	33333333
#else

#define	MEMORY_BUS_SPEED	(((*MV1600_CCR & MV1600_CCR_CLK_MSK)	   \
				  == MV1600_CCR_CPU_CLK_66) ? 66666666 :   \
				 (((*MV1600_CCR & MV1600_CCR_CLK_MSK)	   \
				   == MV1600_CCR_CPU_CLK_50) ? 50000000 :  \
				  (((*MV1600_CCR & MV1600_CCR_CLK_MSK)	   \
				    == MV1600_CCR_CPU_CLK_40) ? 40000000 : \
								33333333)))
#endif  /* ULTRA */

#define DEC_CLOCK_FREQ		MEMORY_BUS_SPEED /* decrementer input clock */

#define CPU_TYPE_601		0x01	/* PPC 601 CPU */
#define CPU_TYPE_602		0x02	/* PPC 602 CPU */
#define CPU_TYPE_603		0x03	/* PPC 603 CPU */
#define CPU_TYPE_604		0x04	/* PPC 604 CPU */
#define CPU_TYPE_603E		0x06	/* PPC 603e CPU */
#define CPU_TYPE_603EV		0x07	/* PPC 603ev CPU */
#define CPU_TYPE_604E		0x09	/* PPC 604e CPU */

#define MV1600_BCR_GIOP		0x80	/* genio Module (mvme) */
#define MV1600_BCR_TERMPW	0x80	/* SCSI termination power (ultra) */
#define MV1600_BCR_SCCP		0x40	/* z85230 sync serial Port (mvme) */
#define MV1600_BCR_IDEP		0x40	/* IDE Present (ultra) */
#define	MV1600_BCR_PMCP		0x10	/* pmc Present (mvme) */
#define MV1600_BCR_AUDP		0x10	/* Audio Present (ultra) */
#define MV1600_BCR_VMEP		0x08	/* vme bus Present (mvme) */
#define MV1600_BCR_BUS2X	0x08	/* Bus Speed 2X (ultra) */
#define MV1600_BCR_GFXP		0x04	/* graphics Present */
#define MV1600_BCR_LANP		0x02	/* ethernet Present */
#define MV1600_BCR_SCIP		0x01	/* scsi present */

#define DEVICE_PRESENT(x) 	(!((*MV1600_BCR) & (x)))

#define MV1600_RSR_BANK1_ENBL	0x04
#define	MV1600_RSR_BANK3_ENBL	0x40
#define MV1600_RSR_BANK0_VAL	0x03
#define MV1600_RSR_BANK2_VAL	0x30
#define MV1600_RSR_BANK01_SIZ(n) ((0x01)<<n)	/* SIZn bit value for BANK0-1 */
#define MV1600_RSR_BANK23_SIZ(n) ((0x10)<<n)	/* SIZn bit value for BANK2-3 */
#define MV1600_RSR_BANK01_ASYM	0x08
#define MV1600_RSR_BANK23_ASYM	0x80

#define BANK0_VAL		((MV1600_RSR_BANK0_VAL & *MV1600_RSR) >> 0)
#define BANK1_ENBL		((MV1600_RSR_BANK1_ENBL & *MV1600_RSR) >> 2)
#define BANK2_VAL		((MV1600_RSR_BANK2_VAL & *MV1600_RSR) >> 4)
#define BANK3_ENBL		((MV1600_RSR_BANK3_ENBL  & *MV1600_RSR) >> 6)

#define BANK0_SIZ		(8 * (1 << (2 * (BANK0_VAL - 1))))
#define BANK01_SIZ		(BANK0_SIZ << BANK1_ENBL)
#define BANK2_SIZ		(8 * (1 << (2 * (BANK2_VAL - 1))))
#define BANK23_SIZ		(BANK2_SIZ << BANK3_ENBL)

/* programmable interrupt controller (PIC) */

#ifndef _LTX_
#define	PIC1_BASE_ADR		i82378_INT1_CTRL
#define	PIC2_BASE_ADR		i82378_INT2_CTRL
#endif _LTX_
#define	PIC_REG_ADDR_INTERVAL	1	/* address diff of adjacent regs. */

/* programmable interrupt timers */

#define PIT_BASE_ADR		i82378_TMR1_CNT0	/* timeraddrs */
#define PIT_REG_ADDR_INTERVAL	1
#define PIT_CLOCK		1193180


/* VMECHIP2 defines */

#define VME2PCI_BASE_ADRS	(CPU_PCI_IO_ADRS | PCI_IO_VME2PCI_ADRS)
#define VMECHIP2_BASE_ADRS 	(CPU_PCI_IO_ADRS | PCI_IO_VME2PCI_ADRS) 
#define UTIL_INT_VEC_BASE0      0x50    /* VMEchip2 utility interrupt */
#define UTIL_INT_VEC_BASE1      0x50    /* VMEchip2 utility interrupt */

/* CPU_PCI_VME (master) map */

#define VME_WINDOW_A24_BASE	0xe0000000
#define VME_WINDOW_A24_SIZE	0x01000000		/* 16 Meg */

#define VME_WINDOW_A16_BASE	0xefff0000		
#define VME_WINDOW_A16_SIZE	0x00010000		/* 64k */
#define PCI_VME_PAGE_SIZE	0x10000000		/* 256 Meg */

/* VME - A32 0x08000000, for 16 mb, see config.h for MASTER_ macros */

#define VME_WINDOW_A32_BASE	(0xd0000000 + MASTER_MEM_BUS_A32)
#define VME_WINDOW_A32_SIZE	MASTER_MEM_A32_SIZE		/* 16 Meg */

/* PCI to VME defines */

/* slave 1 register for A24 and A16 */

#define PCI2VME_SLV1_STRT_ADRS	0x20000000
#define PCI2VME_SLV1_END_ADRS	(PCI2VME_SLV1_STRT_ADRS + PCI_VME_PAGE_SIZE \
				 - 1)

/* 040 F page Offset. Adding this offset to PCI memory gives 0xf0XXXXXX */

#define PCI2VME_SLV1_OFFSET	(0xf0000000 - PCI2VME_SLV1_STRT_ADRS)

/* slave 2 register for A32 extended VME addressing mode */

#define PCI2VME_SLV2_STRT_ADRS	0x10000000

/* 256 Mb of A32 VME space */

#define PCI2VME_SLV2_END_ADRS	(PCI2VME_SLV2_STRT_ADRS + PCI_VME_PAGE_SIZE \
				 - 1)

/* Vme A32 offset.  Adding this offset to PCI memory gives vme address */

#define PCI2VME_SLV2_OFFSET	(0xffffffff - PCI2VME_SLV2_STRT_ADRS + 1)


/* interrupt Level definitions */

#define PIT_INT_LVL		0x00	/* programable timer interrup level */
#define KBD_INT_LVL		0x01	/* keyboard interrupt level */
#define PP_INT_LVL		0x07	/* parallel port interrupt level */

#ifdef ULTRA				/* defined in MakeSkel EXTRA_DEFINE */
#define LN_INT_LVL		0x09	/* lance interrupt level */

#else 					/* MV1600 BOARD */

#define Z8536_INT_LVL		0x09	/* z8536 timer interrupt level */
#define LN_INT_LVL		0x0a	/* lance interrupt level */
#endif

#ifdef ULTRA                            /* defined in MakeSkel EXTRA_DEFINE */
#define SCSI_INT_LVL            0x0b    /* scsi interrupt level */

#else

#define SCSI_INT_LVL            0x0e    /* scsi interrupt level */
#endif

#define VME2PCI_INT_LVL		0x0b	/* vme2pci interrupt level */

/* interrupt vector definitions */

#define INT_VEC_IRQ0		0x00	/* vector for IRQ0 */

#define PIT_INT_VEC		INT_VEC_IRQ0 + PIT_INT_LVL
#define KBD_INT_VEC		INT_VEC_IRQ0 + KBD_INT_LVL
#define PP_INT_VEC		INT_VEC_IRQ0 + PP_INT_LVL

#ifndef ULTRA				/* defined in MakeSkel EXTRA_DEFINE */
#define Z8536_INT_VEC		INT_VEC_IRQ0 + Z8536_INT_LVL
#endif

#define LN_INT_VEC		INT_VEC_IRQ0 + LN_INT_LVL
#define VME2PCI_INT_VEC		INT_VEC_IRQ0 + VME2PCI_INT_LVL
#define SCSI_INT_VEC		INT_VEC_IRQ0 + SCSI_INT_LVL

#ifdef _LTX_
#define CBUS_INT_VEC        (INT_VEC_IRQ0 + 0x01)
#define CBUS_INT_LVL        (CBUS_INT_VEC-INT_VEC_IRQ0)
#define TM_INT1_VEC         (INT_VEC_IRQ0 + 0x05)
#define TM_INT1_LVL         (TM_INT1_VEC-INT_VEC_IRQ0)
#define TM_INT2_VEC         (INT_VEC_IRQ0 + 0x06)
#define TM_INT2_LVL         (TM_INT2_VEC-INT_VEC_IRQ0)
#define TM_INT3_VEC         (INT_VEC_IRQ0 + 0x07)
#define TM_INT3_LVL         (TM_INT3_VEC-INT_VEC_IRQ0)
#endif _LTX_

/* MPC105 Registers */

#define	EAGLE_REG		0x8000
#define EAGLE_SELECT_REG 	0x0cf8
#define	EAGLE_DATA_REG		0x0cfc

/*
 * MPC105 board-specific macros for L2 cache.
 * The L2 cache interface is configured via the MPC105's PICR1 and PICR2
 * registers. Some of the settings of these registers are board specific:
 */

#if	defined(ULTRA)
# define SYS_PICR2_WMODE	PICR2_CF_WMODE_EARLY
# define SYS_PICR2_BYTE_DECODE	0
# define SYS_PICR2_SNOOP_WS	PICR2_CF_SNOOP_WS(2)
# define SYS_PICR2_HIT_DELAY	PICR2_CF_L2_HIT_DELAY(2)
# define SYS_PICR1_CACHE_MODE	PICR1_CF_L2_WRITE_THROUGH
#elif   defined(MV1600)
# define SYS_PICR2_WMODE	PICR2_CF_WMODE_NORMAL
# define SYS_PICR2_BYTE_DECODE	PICR2_CF_BYTE_DECODE
# define SYS_PICR2_SNOOP_WS	PICR2_CF_SNOOP_WS(2)
# define SYS_PICR2_HIT_DELAY	PICR2_CF_L2_HIT_DELAY(2)
# define SYS_PICR1_CACHE_MODE	PICR1_CF_L2_COPY_BACK
#endif

/* TCPCI Memory */

#define	BANK0_START_ADDR	0x00000000
#define	BANK1_START_ADDR	0x00800000
#define	BANK2_START_ADDR	0x01000000
#define	BANK3_START_ADDR	0x01800000
#define	BANK4_START_ADDR	0x02000000
#define	BANK5_START_ADDR	0x02800000
#define	BANK6_START_ADDR	0x03000000
#define	BANK7_START_ADDR	0x03800000
#define	BOOTROM_START_ADDR	0xfff00000
#define	PCIMEM_START_ADDR	0xc0000000
#define MV1600_SIOP_HW_REGS    {0,0,0,0,0,1,0,0,0,0,0}

/* Eagle MCCR3 reg. values according to DRAM speed and memory bus speed */

#define	MCCR3_60NS_66MHZ	(MCCR3_RAS6P(4) | MCCR3_CAS5(3) | MCCR3_CP4(1) \
				| MCCR3_CAS3(4) | MCCR3_RCD2 (2) | MCCR3_RP1(3))
#define	MCCR3_60NS_60MHZ	(MCCR3_RAS6P(4) | MCCR3_CAS5(3) | MCCR3_CP4(1) \
				| MCCR3_CAS3(3) | MCCR3_RCD2 (2) | MCCR3_RP1(3))
#define	MCCR3_60NS_50MHZ	(MCCR3_RAS6P(3) | MCCR3_CAS5(2) | MCCR3_CP4(1) \
				| MCCR3_CAS3(3) | MCCR3_RCD2 (2) | MCCR3_RP1(2))
#define	MCCR3_60NS_40MHZ	(MCCR3_RAS6P(3) | MCCR3_CAS5(2) | MCCR3_CP4(1) \
				| MCCR3_CAS3(2) | MCCR3_RCD2 (2) | MCCR3_RP1(2))
#define	MCCR3_60NS_33MHZ	(MCCR3_RAS6P(2) | MCCR3_CAS5(2) | MCCR3_CP4(1) \
				| MCCR3_CAS3(2) | MCCR3_RCD2 (2) | MCCR3_RP1(2))
#define	MCCR3_60NS_25MHZ	(MCCR3_RAS6P(2) | MCCR3_CAS5(1) | MCCR3_CP4(1) \
				| MCCR3_CAS3(1) | MCCR3_RCD2 (2) | MCCR3_RP1(1))

#define	MCCR3_100NS_66MHZ	(MCCR3_RAS6P(7) | MCCR3_CAS5(4) | MCCR3_CP4(1) \
				| MCCR3_CAS3(7) | MCCR3_RCD2 (2) | MCCR3_RP1(5))
#define	MCCR3_100NS_60MHZ	(MCCR3_RAS6P(6) | MCCR3_CAS5(3) | MCCR3_CP4(1) \
				| MCCR3_CAS3(6) | MCCR3_RCD2 (2) | MCCR3_RP1(5))
#define	MCCR3_100NS_50MHZ	(MCCR3_RAS6P(5) | MCCR3_CAS5(3) | MCCR3_CP4(1) \
				| MCCR3_CAS3(5) | MCCR3_RCD2 (2) | MCCR3_RP1(4))
#define	MCCR3_100NS_40MHZ	(MCCR3_RAS6P(4) | MCCR3_CAS5(2) | MCCR3_CP4(1) \
				| MCCR3_CAS3(3) | MCCR3_RCD2 (2) | MCCR3_RP1(3))
#define	MCCR3_100NS_33MHZ	(MCCR3_RAS6P(4) | MCCR3_CAS5(2) | MCCR3_CP4(1) \
				| MCCR3_CAS3(3) | MCCR3_RCD2 (2) | MCCR3_RP1(3))
#define	MCCR3_100NS_25MHZ	(MCCR3_RAS6P(3) | MCCR3_CAS5(2) | MCCR3_CP4(1) \
				| MCCR3_CAS3(2) | MCCR3_RCD2 (2) | MCCR3_RP1(3))

/* definitions to calculate the memory bus clock speed (see sysBusSpeed()) */

#define TTIME_HI        0x20BC  /* total time of countdown in NS (x10)*/
#define TTIME_LO        0xF415  /* total time of countdown in NS (x10)*/
#define TFACT_HI        0x0000  /* period in NS of 1MHZ (x10) */
#define TFACT_LO        0x2710  /* period in NS of 1MHZ (x10) */


#endif /* INCmv160xh */
