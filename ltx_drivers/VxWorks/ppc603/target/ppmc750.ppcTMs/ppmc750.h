#define _LTX_ /* !!! Please, keep all LTX modifications inside an #ifdef -> helps on upgrades !!! */

/* LTX Revision History:
 *
 * 01-07-06   pssm SPR LTXun16424 - included 'QSPAN_INT_VEC' and 'QSPAN_INT_LVL'
 * 00-11-27   pssm SPR LTXun14139 - all LTX modifications are inside an '#ifdef _LTX_' for documentation
 *                                - included 'CBUS_INT_VEC' and 'CBUS_INT_LVL'
 *                                - included 'TM_INT1_VEC' and 'TM_INT1_LVL'
 *                                - included 'TM_INT2_VEC' and 'TM_INT2_LVL'
 *                                - included 'TM_INT3_VEC' and 'TM_INT3_LVL'
*/
/* ppmc750.h - Motorola PPMC750 board header */

/* Copyright 1984-1999 Wind River Systems, Inc. */
/* Copyright 1999 Motorola, Inc. All Rights Reserved */

/*
modification history
--------------------
01b,26aug99,rhv  Incorporating WRS code review changes.
01a,10jun99,rhv  Written (from version 01p of mv2400/mv2400.h).

*/

/*
This file contains I/O addresses and related constants for the
Motorola PowerPlus board.
*/

#ifndef INCppmc750h
#define INCppmc750h

#ifdef __cplusplus
extern "C" {
#endif

#define INCLUDE_PCI   /* always include pci */

/* User configuration SROM */

#define USR_SROM_ADRS 0xa2
#define USR_SROM_SIZE   256

/* Boot Line parameters are stored in the user SROM */

#define NV_RAM_SIZE       USR_SROM_SIZE

/* PCI I/O function defines */

#define INT_NUM_IRQ0            INT_VEC_IRQ0

#ifndef _ASMLANGUAGE

#ifndef PCI_IN_BYTE
#   define PCI_IN_BYTE(x) sysPciInByte (x)
    IMPORT  UINT8   sysPciInByte  (UINT32 address);
#endif
#ifndef PCI_IN_WORD
#   define PCI_IN_WORD(x) sysPciInWord (x)
    IMPORT  UINT16    sysPciInWord  (UINT32 address);
#endif
#ifndef PCI_IN_LONG
#   define PCI_IN_LONG(x) sysPciInLong (x)
    IMPORT  UINT32    sysPciInLong  (UINT32 address);
#endif
#ifndef PCI_OUT_BYTE
#   define PCI_OUT_BYTE(x,y)  sysPciOutByte (x,y)
    IMPORT  void    sysPciOutByte (UINT32 address, UINT8  data);
#endif
#ifndef PCI_OUT_WORD
#   define PCI_OUT_WORD(x,y)   sysPciOutWord (x,y)
    IMPORT  void         sysPciOutWord (UINT32 address, UINT16 data);
#endif
#ifndef PCI_OUT_LONG
#   define PCI_OUT_LONG(x,y)  sysPciOutLong (x,y)
    IMPORT  void    sysPciOutLong (UINT32 address, UINT32 data);
#endif
#ifndef PCI_INSERT_LONG
#   define PCI_INSERT_LONG(a,m,d) sysPciInsertLong((a),(m),(d))
    IMPORT  void                  sysPciInsertLong(UINT32 adrs, UINT32 mask, \
                                                   UINT32 data);
#endif
#ifndef PCI_INSERT_WORD
#   define PCI_INSERT_WORD(a,m,d) sysPciInsertWord((a),(m),(d))
    IMPORT  void                  sysPciInsertWord(UINT32 adrs, UINT16 mask, \
                                                   UINT16 data);
#endif
#ifndef PCI_INSERT_BYTE
#   define PCI_INSERT_BYTE(a,m,d) sysPciInsertByte((a),(m),(d))
    IMPORT  void                  sysPciInsertByte(UINT32 adrs, UINT8 mask, \
                                                   UINT8 data);
#endif

#endif  /* _ASMLANGUAGE */

/* Cache Line Size - 8 32-bit values = 32 bytes */

#define PCI_CLINE_SZ    (_CACHE_ALIGN_SIZE/4)

/* Latency Timer value - 255 PCI clocks */

#define PCI_LAT_TIMER   0xff

/* clock rates */

/* Calculate Memory Bus Rate in Hertz */

#define MEMORY_BUS_SPEED  ( sysGetBusSpd() )

/* System clock (decrementer counter) frequency determination */

#define DEC_CLOCK_FREQ    ( sysGetBusSpd() )

/*
 * The PowerPC Decrementer is used as the system clock.
 * It is always included in this BSP.  The following defines
 * are used by the system clock library.
 */

#define SYS_CLK_RATE_MIN  10    /* minimum system clock rate */
#define SYS_CLK_RATE_MAX  5000    /* maximum system clock rate */

/*
 * This macro returns the positive difference between two signed ints.
 * Useful for determining delta between two successive decrementer reads.
 */

#define DELTA(a,b)    ( abs((int)a - (int)b) )

/*
 * Auxiliary Clock support is an optional feature that is not supported
 * by all BSPs.  The following defines are used by the aux clock library.
 */

#define AUX_CLK_RATE_MIN  40    /* min auxiliary clock */
#define AUX_CLK_RATE_MAX  5000    /* max auxiliary clock rate */

/* Common I/O synchronizing instructions */

#ifndef EIEIO_SYNC
#   define EIEIO_SYNC  __asm__ volatile ("eieio;sync")
#endif  /* EIEIO_SYNC */
#ifndef EIEIO
#   define EIEIO    __asm__ volatile ("eieio")
#endif  /* EIEIO */

/* Translation macro */

#define TRANSLATE(x,y,z)\
        ((UINT)(x) - (UINT)(y) + (UINT)(z))

/* Legacy ISA space size. Reserved for kybd, com1, com2,... */

#define ISA_LEGACY_SIZE 0x00004000

/* ISA I/O space within PCI I/O space (includes ISA legacy space) */;

#define ISA_MSTR_IO_LOCAL 0x80000000
#define ISA_MSTR_IO_BUS   0x00000000  /* must be zero */
#define ISA_MSTR_IO_SIZE  0x00010000  /* 64 kbytes */

/*
 * PCI I/O space (above ISA I/O space)
 *
 * NOTE: (PCI_MSTR_IO_LOCAL+PCI_MSTR_IO_SIZE) must be less than
 * PCI_MSTR_MEMIO_LOCAL to prevent overlap. PCI_MSTR_IO_SIZE
 * is defined in config.h
 */

#define PCI_MSTR_IO_LOCAL   (ISA_MSTR_IO_LOCAL + ISA_MSTR_IO_SIZE)
#define PCI_MSTR_IO_BUS     TRANSLATE(PCI_MSTR_IO_LOCAL,\
                                      ISA_MSTR_IO_LOCAL,\
                                      ISA_MSTR_IO_BUS)

/*
 * PCI Memory I/O (non-prefetchable)
 *
 * NOTE: PCI_MSTR_MEMIO_SIZE is defined in config.h
 */

#define PCI_MSTR_MEMIO_LOCAL  0xc0000000      /* base of ISA mem space */
#define PCI_MSTR_MEMIO_BUS  0x00000000  /* must be zero */


/*
 * PCI (pre-fetchable) Memory space
 *
 * NOTE: (PCI_MSTR_MEM_LOCAL+PCI_MSTR_MEM_SIZE) must be less than
 * MPIC_BASE_ADRS to prevent overlap. PCI_MSTR_MEM_SIZE is
 * defined in config.h
 */

#define PCI_MSTR_MEM_LOCAL  (PCI_MSTR_MEMIO_LOCAL + PCI_MSTR_MEMIO_SIZE)
#define PCI_MSTR_MEM_BUS  TRANSLATE(PCI_MSTR_MEM_LOCAL,\
                                          PCI_MSTR_MEMIO_LOCAL,\
                                          PCI_MSTR_MEMIO_BUS)
/* PCI Access to local memory space */

#define PCI_SLV_MEM_LOCAL LOCAL_MEM_LOCAL_ADRS
#define PCI_SLV_MEM_BUS   0x80000000
#define PCI_SLV_MEM_SIZE  DRAM_SIZE

/*
 * PCI MASTER MEMORY WINDOW LIMITS
 *
 * These values are strictly defined by the base memory addresses and window
 * sizes of the spaces defined above.  These values must be correct for the
 * sysBusProbe() memory range checks for the PCI bus to work properly.
 */

#define PCI_MSTR_LO_ADRS  (ISA_MSTR_IO_LOCAL)
#define PCI_MSTR_HI_ADRS  (PCI_MSTR_MEM_LOCAL + PCI_MSTR_MEM_SIZE)

/*
 * Base address of HW devices as seen from CPU.
 *
 * Note: The HAWK ASIC is a combined FALCON/RAVEN. So the HAWK SMC
 * (System Memory Contoller) is equivalent to the FALCON and the
 * HAWK PHB (PCI Host Bridge) is equivalent to the RAVEN.
 */

#define HAWK_SMC_BASE_ADRS  0xfef80000
#define HAWK_SMC_REG_SIZE 0x00010000
#define HAWK_SMC_SDRAM_ATTR_AD  0xfef80010
#define HAWK_SMC_SDRAM_BASE_AD  0xfef80018
#define HAWK_SMC_CLOCK_FREQ 0xfef80020
#define HAWK_SMC_SDRAM_ATTR_EH  0xfef800c0
#define HAWK_SMC_SDRAM_BASE_EH  0xfef800c8
#define HAWK_SMC_SDRAM_CNTRL  0xfef800d0

#define HAWK_PHB_BASE_ADRS  0xfeff0000
#define HAWK_PHB_REG_SIZE 0x00010000

#define FLASH_BASE_ADRS   0xFF000000
#define FLASH_MEM_SIZE    0x01000000

/* MPIC configuration defines */

#define MPIC_BASE_ADRS    0xfc000000
#define MPIC_REG_SIZE   0x00040000
#define MPIC_PCI_BASE_ADRS  TRANSLATE(MPIC_BASE_ADRS,\
                                          PCI_MSTR_MEMIO_LOCAL,\
                                          PCI_MSTR_MEMIO_BUS)

/*
 * Primary PCI bus configuration space address and data register addresses
 * as seen by the CPU on the local bus.
 */

#define PCI_PRIMARY_CAR (ISA_MSTR_IO_LOCAL+0xcf8)
#define PCI_PRIMARY_CDR (ISA_MSTR_IO_LOCAL+0xcfc)

/* Special dec21143 configuration device driver area register */

#define PCI_CFG_21143_DA        0x40

/* PCI Device/Vendor IDs */

#define PCI_ID_HAWK             0x48031057      /* Id for HAWK PHB */
#define PCI_ID_IBC              0x056510ad      /* Id for W83C553 PIB */
#define PCI_ID_IDE              0x010510ad      /* Id for IDE */
#define PCI_ID_UNIVERSE         0x000010e3      /* Id for Universe VME chip */
#define PCI_ID_LN_DEC21143      0x00191011      /* Id DEC chip 21143 */
#define PCI_ID_PRI_LAN          PCI_ID_LN_DEC21143 /* Id for Primary LAN */
#define PCI_ID_BR_DEC21554      0x00461011      /* Id DEC 21554 PCI bridge */

/* PCI Space Definitions  -- For configuring the Hawk */

#define CPU2PCI_ATTR_REN     (1<<7)  /* Read enable */
#define CPU2PCI_ATTR_WEN     (1<<6)  /* Write enable */
#define CPU2PCI_ATTR_WPEN    (1<<4)  /* Write post enable */
#define CPU2PCI_ATTR_MEM     (1<<1)  /* PCI memory cycle */
#define CPU2PCI_ATTR_IOM     (1<<0)  /* PCI I/O mode */

/* CPU to PCI definitions */

#define CPU2PCI_MSATT_MEM ( CPU2PCI_ATTR_REN | CPU2PCI_ATTR_WEN | \
          CPU2PCI_ATTR_MEM )

#define CPU2PCI_MSATT_IO  ( CPU2PCI_ATTR_REN | CPU2PCI_ATTR_WEN )
#define CPU2PCI_MSATT_DISABLED  ( CPU2PCI_MSATT_MEM & ~( CPU2PCI_ATTR_REN | \
                     CPU2PCI_ATTR_WEN ) )

/* STANDARD ( PREP ) mapping of PCI space */

/* disable PCI address space 0 */

#define CPU2PCI_ADDR0_START_VAL 0x0000
#define CPU2PCI_ADDR0_END_VAL 0x0000
#define CPU2PCI_OFFSET0_VAL ((0x0-CPU2PCI_ADDR0_START_VAL) & 0xffff)
#define CPU2PCI_MSATT0_VAL  CPU2PCI_MSATT_DISABLED

/* disable PCI address space 1 */

#define CPU2PCI_ADDR1_START_VAL 0x0000
#define CPU2PCI_ADDR1_END_VAL 0x0000
#define CPU2PCI_OFFSET1_VAL ((0x0-CPU2PCI_ADDR1_START_VAL) & 0xffff)
#define CPU2PCI_MSATT1_VAL  CPU2PCI_MSATT_DISABLED

/* setup address space 2 for PCI MEM space */

#define CPU2PCI_ADDR2_START_VAL (PCI_MSTR_MEMIO_LOCAL>>16)
#define CPU2PCI_ADDR2_END_VAL 0xfcff
#define CPU2PCI_OFFSET2_VAL ((0x0-CPU2PCI_ADDR2_START_VAL) & 0xffff)

/* setup address space 3 for PCI I/O space */

#define CPU2PCI_ADDR3_START_VAL (ISA_MSTR_IO_LOCAL>>16)
#define CPU2PCI_ADDR3_END_VAL 0xbf7f
#define CPU2PCI_OFFSET3_VAL ((0x0-CPU2PCI_ADDR3_START_VAL) & 0xffff)

/* defines that are used in hawkPhb.c */

#define CPU2PCI_ADDR0_START CPU2PCI_ADDR0_START_VAL
#define CPU2PCI_ADDR0_END CPU2PCI_ADDR0_END_VAL
#define CPU2PCI_OFFSET0   CPU2PCI_OFFSET0_VAL
#define CPU2PCI_MSATT0    CPU2PCI_MSATT0_VAL
#define CPU2PCI_ADDR1_START CPU2PCI_ADDR1_START_VAL
#define CPU2PCI_ADDR1_END CPU2PCI_ADDR1_END_VAL
#define CPU2PCI_OFFSET1   CPU2PCI_OFFSET1_VAL
#define CPU2PCI_MSATT1    CPU2PCI_MSATT1_VAL
#define CPU2PCI_ADDR2_START CPU2PCI_ADDR2_START_VAL
#define CPU2PCI_ADDR2_END CPU2PCI_ADDR2_END_VAL
#define CPU2PCI_OFFSET2   CPU2PCI_OFFSET2_VAL
#define CPU2PCI_MSATT2    CPU2PCI_MSATT_MEM
#define CPU2PCI_ADDR3_START CPU2PCI_ADDR3_START_VAL
#define CPU2PCI_ADDR3_END CPU2PCI_ADDR3_END_VAL
#define CPU2PCI_OFFSET3   CPU2PCI_OFFSET3_VAL
#define CPU2PCI_MSATT3    CPU2PCI_MSATT_IO

/* PCI to CPU definitions */

#ifdef LOCAL_MEM_AUTOSIZE
#   define DRAM_SIZE    ((ULONG)sysPhysMemTop() - LOCAL_MEM_LOCAL_ADRS)
#else
#   define DRAM_SIZE    (LOCAL_MEM_SIZE - LOCAL_MEM_LOCAL_ADRS)
#endif

/* Hawk Slave Window Attributes */

#define HAWK_PCI_SLV_ATTR_REN_BIT   7 /* allow reads from PCI bus */
#define HAWK_PCI_SLV_ATTR_WEN_BIT   6 /* allow writes from PCI bus */
#define HAWK_PCI_SLV_ATTR_WPEN_BIT  5 /* enable write posting */
#define HAWK_PCI_SLV_ATTR_RAEN_BIT  4 /* enable read-ahead */
#define HAWK_PCI_SLV_ATTR_GBL_BIT   1 /* mark read and write cycles global */
#define HAWK_PCI_SLV_ATTR_INV_BIT   0 /* enable invalidate transactions */

#define HAWK_PCI_SLV_ATTR_REN_MASK  (1<<HAWK_PCI_SLV_ATTR_REN_BIT)
#define HAWK_PCI_SLV_ATTR_WEN_MASK  (1<<HAWK_PCI_SLV_ATTR_WEN_BIT)
#define HAWK_PCI_SLV_ATTR_WPEN_MASK (1<<HAWK_PCI_SLV_ATTR_WPEN_BIT)
#define HAWK_PCI_SLV_ATTR_RAEN_MASK (1<<HAWK_PCI_SLV_ATTR_RAEN_BIT)
#define HAWK_PCI_SLV_ATTR_GBL_MASK  (1<<HAWK_PCI_SLV_ATTR_GBL_BIT)
#define HAWK_PCI_SLV_ATTR_INV_MASK  (1<<HAWK_PCI_SLV_ATTR_INV_BIT)

/* Hawk PCI Slave Window definitions */

#define PCI2CPU_ADDR0_START     (PCI_SLV_MEM_BUS & 0xffff0000)
#define PCI2CPU_ADDR0_END       ((PCI_SLV_MEM_BUS + DRAM_SIZE - 1) >> 16)
#define PCI2CPU_ADDR0_RANGE     (PCI2CPU_ADDR0_START | PCI2CPU_ADDR0_END)
#define PCI2CPU_OFFSET0         (((0x0-PCI_SLV_MEM_BUS)>>16) & 0x0000ffff)
#define PCI2CPU_ATT0            (HAWK_PCI_SLV_ATTR_REN_MASK  | \
         HAWK_PCI_SLV_ATTR_WEN_MASK  | \
         HAWK_PCI_SLV_ATTR_WPEN_MASK | \
         HAWK_PCI_SLV_ATTR_RAEN_MASK | \
         HAWK_PCI_SLV_ATTR_GBL_MASK  | \
         HAWK_PCI_SLV_ATTR_INV_MASK)

/*
 * Address decoders 1, 2 and 3 are not currently used, so they are
 * set to point to an address that is not used on the PCI bus
 */

#define PCI2CPU_ADDR1_RANGE     0xfff0fff0
#define PCI2CPU_OFFSET1         0x0
#define PCI2CPU_ATT1            0x0
#define PCI2CPU_ADDR2_RANGE     0xfff0fff0
#define PCI2CPU_OFFSET2         0x0
#define PCI2CPU_ATT2            0x0
#define PCI2CPU_ADDR3_RANGE     0xfff0fff0
#define PCI2CPU_OFFSET3         0x0
#define PCI2CPU_ATT3            0x0


/* Allocate PCI Memory and I/O Space Offsets for PCI devices */

/* LAN_DEV_SPACE autoconfigured but still needed for clean compile */

#define LAN_DEV_SPACE   0x20000

/* PCI view of PCI I/O Space for PCI devices */

#define PCI_IO_LN_ADRS    (PCI_MSTR_IO_BUS + LAN_DEV_SPACE) /* PCnet */

/* PCI view of PCI Memory Space for PCI devices */

/* Allocated base address of HW devices as seen from CPU */

#define LAN_BASE_ADRS   (PCI_MSTR_IO_LOCAL + LAN_DEV_SPACE )

/* CPU type */

#define CPU_TYPE    ((vxPvrGet() >> 16) & 0xffff)
#define CPU_TYPE_601    0x01  /* PPC 601 CPU */
#define CPU_TYPE_602    0x02  /* PPC 602 CPU */
#define CPU_TYPE_603    0x03  /* PPC 603 CPU */
#define CPU_TYPE_603E   0x06  /* PPC 603e CPU */
#define CPU_TYPE_603P   0x07  /* PPC 603p CPU */
#define CPU_TYPE_750    0x08  /* PPC 750 CPU */
#define CPU_TYPE_604    0x04  /* PPC 604 CPU */
#define CPU_TYPE_604E   0x09  /* PPC 604e CPU */
#define CPU_TYPE_604R   0x0A  /* PPC 604r CPU */
#define CPU_TYPE_MAX            0x0C    /* PPC MAX CPU */

/* Vital Product Data (VPD) Support */

#define SPD_EEPROM_ADRS     0xa8    /* i2c address of first SPD EEPROM */
#define VPD_BRD_EEPROM_ADRS 0xa0    /* i2c address of board's SROM */
#define VPD_BRD_OFFSET      0     /* offset into brd's eeprom for vpd data */
#define VPD_PKT_LIMIT       25      /* Max number of packets expected */

#define DEFAULT_PCI_CLOCK 33333333
#define DEFAULT_BUS_CLOCK 100000000
#define DEFAULT_INTERNAL_CLOCK  350000000
#define DEFAULT_PRODUCT_ID  "Unknown"

/* Generic VPD Product Configuration Options (PCO) */

#define PCO_PCI0_CONN1    0 /* PCI Bus 0, connector 1 populated */
#define PCO_PCI0_CONN2    1 /* PCI Bus 0, connector 2 populated */
#define PCO_PCI0_CONN3    2 /* PCI Bus 0, connector 3 populated */
#define PCO_PCI0_CONN4    3 /* PCI Bus 0, connector 4 populated */

#define PCO_PCI1_CONN1    4 /* PCI Bus 1, connector 1 populated */
#define PCO_PCI1_CONN2    5 /* PCI Bus 1, connector 2 populated */
#define PCO_PCI1_CONN3    6 /* PCI Bus 1, connector 3 populated */
#define PCO_PCI1_CONN4    7 /* PCI Bus 1, connector 4 populated */

#define PCO_ISA_CONN1   8 /* ISA Bus connector 1 populated */
#define PCO_ISA_CONN2   9 /* ISA Bus connector 2 populated */
#define PCO_ISA_CONN3   10  /* ISA Bus connector 3 populated */
#define PCO_ISA_CONN4   11  /* ISA Bus connector 4 populated */

#define PCO_EIDE1_CONN1   12  /* IDE controller 1, conn 1 populated */
#define PCO_EIDE1_CONN2   13  /* IDE controller 1, conn 2 populated */
#define PCO_EIDE2_CONN1   14  /* IDE controller 2, conn 1 populated */
#define PCO_EIDE2_CONN2   15  /* IDE controller 2, conn 2 populated */

#define PCO_ENET1_CONN    16  /* Ethernet 1 connector populated */
#define PCO_ENET2_CONN    17  /* Ethernet 2 connector populated */
#define PCO_ENET3_CONN    18  /* Ethernet 3 connector populated */
#define PCO_ENET4_CONN    19  /* Ethernet 4 connector populated */

#define PCO_SCSI1_CONN    20  /* SCSI controller 1 conn populated */
#define PCO_SCSI2_CONN    21  /* SCSI controller 2 conn populated */
#define PCO_SCSI3_CONN    22  /* SCSI controller 3 conn populated */
#define PCO_SCSI4_CONN    23  /* SCSI controller 4 conn populated */

#define PCO_SERIAL1_CONN  24  /* Serial port 1 connector populated */
#define PCO_SERIAL2_CONN  25  /* Serial port 2 connector populated */
#define PCO_SERIAL3_CONN  26  /* Serial port 3 connector populated */
#define PCO_SERIAL4_CONN  27  /* Serial port 4 connector populated */

#define PCO_FLOPPY_CONN1  28  /* Floppy 1 connector populated */
#define PCO_FLOPPY_CONN2  29  /* Floppy 2 connector populated */
#define PCO_PARALLEL1_CONN  30  /* Parallel port 1 conn populated */
#define PCO_PARALLEL2_CONN  31  /* Parallel port 2 conn populated */

#define PCO_PMC1_IO_CONN  32  /* PMC Site 1 I/O conn populated */
#define PCO_PMC2_IO_CONN  33  /* PMC Site 2 I/O conn populated */
#define PCO_USB0_CONN   34  /* USB 0 connector populated */
#define PCO_USB1_CONN   35  /* USB 1 connector populated */

#define PCO_KEYBOARD_CONN 36  /* Keyboard connector populated */
#define PCO_MOUSE_CONN    37  /* Mouse connector populated */
#define PCO_VGA1_CONN   38  /* VGA connector populated */
#define PCO_SPEAKER_CONN  39  /* Speaker connector populated */

#define PCO_VME_CONN    40  /* VME connector populated */
#define PCO_CPCI_CONN   41  /* cPCI connector populated */
#define PCO_ABORT_SWITCH  42  /* Abort switch present */
#define PCO_BDFAIL_LIGHT  43  /* Board Fail LED present */

#define PCO_SWREAD_HEADER 44  /* Sofware-readable header present */
#define PCO_MEMMEZ_CONN   45  /* Memory mezanine connector present */
#define PCO_PCI0EXP_CONN  46  /* PCI Expansion connector present */

/* BSP configuration error policy */

#define CONTINUE_EXECUTION  0       /* Tolerate VPD/Configuration errors */
#define EXIT_TO_SYSTEM_MONITOR  1       /* Transfer to System Monitor */

#ifdef VPD_ERRORS_NONFATAL
#   define  DEFAULT_BSP_ERROR_BEHAVIOR  CONTINUE_EXECUTION
#else
#   define  DEFAULT_BSP_ERROR_BEHAVIOR  EXIT_TO_SYSTEM_MONITOR
#endif

/* board register addresses */

#define BRD_UART_BASE_ADRS     (HAWK_SMC_BASE_ADRS + 0x8000)
#define BRD_STATUS_REG_ADRS    (HAWK_SMC_BASE_ADRS + 0x8080)
#define BRD_MOD_FAIL_REG_ADRS    (HAWK_SMC_BASE_ADRS + 0x8090)
#define BRD_MOD_RESET_REG_ADRS     (HAWK_SMC_BASE_ADRS + 0x80a0)
#define BRD_PCI_IRQ_ROUTE_REG_ADR  (HAWK_SMC_BASE_ADRS + 0x80b0)
#define BRD_TBEN_REG_ADR           (HAWK_SMC_BASE_ADRS + 0x80c0)

/* bits in the board status register */

#define BRD_STATUS_REG_SYSCON_BIT 0x00
#define BRD_STATUS_REG_BAUD_BIT   0x01
#define BRD_STATUS_REG_SYSCON_MASK  (1<<BRD_STATUS_REG_SYSCON_BIT)
#define BRD_STATUS_REG_BAUD_MASK  (1<<BRD_STATUS_REG_BAUD_BIT)

/* bits in the board module fail register */

#define BRD_MOD_FAIL_BIT    0x00
#define BRD_MOD_FAIL_MASK   (1<<BRD_MOD_FAIL_BIT)

/* bits in the module reset register */

#define BRD_MOD_RESET_BIT   0x00
#define BRD_MOD_RESET_MASK    (1<<BRD_RESET_BIT)

/* bits in the board PCI interrupt routing register */

#define BRD_PCI_IRQ_INTA    0x00
#define BRD_PCI_IRQ_INTB    0x01
#define BRD_PCI_IRQ_INTC    0x02
#define BRD_PCI_IRQ_INTD    0x03

/* bits in the TBEN register */

#define BRD_TBEN_BIT      0x01
#define BRD_TBEN_MASK     (1<<BRD_TBEN_BIT)

/*
 * Bootrom error bits.
 * These bits are set during ROM startup before error annunciation is available
 * to save error conditions for later reporting.
 */

/* bits in Group A (Hawk GPREG0_U [0x0070]) */

#define BOOTROM_NO_VPD_BUS_SPEED       0x80000000     /* Couldn't read VPD */
#define BOOTROM_DEFAULT_SMC_TIMING     0x40000000     /* Couldn't read SPD */

/*
 * Hawk Extensions to Standard PCI Header
 *
 * Type declarations for the PCI Header and the macros in regards to the
 * PCI BUS.  These definitions have been made with respect to PCI LOCAL
 * BUS SPECIFICATION REVISION 2.1.  Every device on the PCI BUS has to
 * support 256 bytes of configuration space of which the first 64 bytes
 * are a predefined header portion defined by the PCI commitee.  Bytes
 * 64 to 255 are dedicated to the device specific registers.
 *
 * Note: the PCI bus is inherently little endian.
 */

#define PCI_CFG_HAWK_PSADD0 0x80
#define PCI_CFG_HAWK_PSATT0 0x84
#define PCI_CFG_HAWK_PSOFF0 0x86
#define PCI_CFG_HAWK_PSADD1 0x88
#define PCI_CFG_HAWK_PSATT1 0x8c
#define PCI_CFG_HAWK_PSOFF1 0x8e
#define PCI_CFG_HAWK_PSADD2 0x90
#define PCI_CFG_HAWK_PSATT2 0x94
#define PCI_CFG_HAWK_PSOFF2 0x96
#define PCI_CFG_HAWK_PSADD3 0x98
#define PCI_CFG_HAWK_PSATT3 0x9c
#define PCI_CFG_HAWK_PSOFF3 0x9e

/* Hawk MPC register offsets */

#define HAWK_MPC_VENID    0x00
#define HAWK_MPC_DEVID    0x02
#define HAWK_MPC_REVID    0x05
#define HAWK_MPC_GCSR   0x08
#define HAWK_MPC_FEAT   0x0a
#define HAWK_MPC_MARB   0x0c
#define HAWK_MPC_HCSR   0x10
#define HAWK_MPC_PADJ   0x13
#define HAWK_MPC_MEREN    0x22
#define HAWK_MPC_MERST    0x27
#define HAWK_MPC_MERAD    0x28
#define HAWK_MPC_MERAT    0x2e
#define HAWK_MPC_PIACK    0x30
#define HAWK_MPC_MSADD0   0x40
#define HAWK_MPC_MSOFF0   0x44
#define HAWK_MPC_MSATT0   0x47
#define HAWK_MPC_MSADD1   0x48
#define HAWK_MPC_MSOFF1   0x4c
#define HAWK_MPC_MSATT1   0x4f
#define HAWK_MPC_MSADD2   0x50
#define HAWK_MPC_MSOFF2   0x54
#define HAWK_MPC_MSATT2   0x57
#define HAWK_MPC_MSADD3   0x58
#define HAWK_MPC_MSOFF3   0x5c
#define HAWK_MPC_MSATT3   0x5f
#define HAWK_MPC_WDT1CNTL 0x60
#define HAWK_MPC_WDT2CNTL 0x68
#define HAWK_MPC_GPREG0_U 0x70
#define HAWK_MPC_GPREG0_L 0x74
#define HAWK_MPC_GPREG1_U 0x78
#define HAWK_MPC_GPREG1_L 0x7c

/*
 * Hawk register bit masks
 *
 * Bits marked with 'C' indicate conditions which can be cleared by
 * writing a 1 to the bits.
 */

/* Hawk MPC Hardware Control/Status register bit masks */

#define HAWK_MPC_HCSR_XPR_MASK  0x07  /* isolates the 60x/pci freq ratio */

#define HAWK_MPC_HCSR_SPRQ_BIT  11  /* PCI speculative request control */

/* Hawk MPC Error Enable (MEREN) register bit masks */

#define HAWK_MPC_MEREN_RTAI 0x0001  /* PCI mstr Recvd Target Abort Int */
#define HAWK_MPC_MEREN_SMAI 0x0002  /* PCI mstr Signld Target Abort Int */
#define HAWK_MPC_MEREN_SERRI  0x0004  /* PCI System Error Int */
#define HAWK_MPC_MEREN_PERRI  0x0008  /* PCI Parity Error Int */
#define HAWK_MPC_MEREN_XDPEI    0x0010  /* MPC Data Parity Error Int */
#define HAWK_MPC_MEREN_MATOI  0x0020  /* MPC Address Bus Time-out Int */
#define HAWK_MPC_MEREN_RTAM 0x0100  /* RTAI machine check enable */
#define HAWK_MPC_MEREN_SMAM 0x0200  /* SMAI machine check enable */
#define HAWK_MPC_MEREN_SERRM  0x0400  /* SERRI machine check enable */
#define HAWK_MPC_MEREN_PERRM  0x0800  /* PERRI machine check enable */
#define HAWK_MPC_MEREN_XDPEM  0x1000  /* XDPEI machine check enable */
#define HAWK_MPC_MEREN_MATOM  0x2000  /* MATOI machine check enable */
#define HAWK_MPC_MEREN_DFLT 0x4000  /* Default MPC Master ID select */
#define HAWK_MPC_MEREN_VALID  0x7F3F  /* Mask for valid MEREN bits */

/* Hawk MPC Error Status (MERST) register bit masks */

#define HAWK_MPC_MERST_RTA  0x01  /* C PCI mstr Recvd Target Abort */
#define HAWK_MPC_MERST_SMA  0x02  /* C PCI mstr Signld Target Abort */
#define HAWK_MPC_MERST_SERR 0x04  /* C PCI System Error */
#define HAWK_MPC_MERST_PERR 0x08  /* C PCI Parity Error */
#define HAWK_MPC_MERST_XDPE 0x10  /* C MPC Data Parity Error */
#define HAWK_MPC_MERST_MATO 0x20  /* C MPC Address Bus Time-out */
#define HAWK_MPC_MERST_OVF  0x80  /* C Error Status Overflow */
#define HAWK_MPC_MERST_VALID  0xBF  /*   Mask for valid MERST bits */
#define HAWK_MPC_MERST_CLR  0xBF  /*   Clears all errors */

/* Hawk PCI Configuration Status register bit masks */

#define HAWK_PCI_CFG_STATUS_FAST    0x0010  /*   Fast back-to-back capable */
#define HAWK_PCI_CFG_STATUS_DPAR    0x0100  /* C Data prity error detected */
#define HAWK_PCI_CFG_STATUS_SELTIM0 0x0200  /*   Device select timing bit 0 */
#define HAWK_PCI_CFG_STATUS_SELTIM1 0x0400  /*   Device select timing bit 1 */
#define HAWK_PCI_CFG_STATUS_SIGTA   0x0800  /* C Signalled Target Abort */
#define HAWK_PCI_CFG_STATUS_RCVTA   0x1000  /* C Received Target Abort */
#define HAWK_PCI_CFG_STATUS_RCVMA   0x2000  /* C Received Master Abort */
#define HAWK_PCI_CFG_STATUS_SIGSE   0x4000  /* C Signalled System Error */
#define HAWK_PCI_CFG_STATUS_RCVPE   0x8000  /* C Detected Parity Error */
#define HAWK_PCI_CFG_STATUS_VALID   0xFF10  /*   Valid status bits */
#define HAWK_PCI_CFG_STATUS_CLR     0xF900  /*   Clears all conditions */

/* Hawk PCI Configuration Command register bit masks */

#define HAWK_PCI_CFG_CMD_IOSP       0x0001  /* IO Space Enable */
#define HAWK_PCI_CFG_CMD_MEMSP      0x0002  /* Memory Space Enable */
#define HAWK_PCI_CFG_CMD_MSTR       0x0004  /* Bus Master Enable */
#define HAWK_PCI_CFG_CMD_PERR       0x0040  /* Parity Err Response Enable */
#define HAWK_PCI_CFG_CMD_SERR       0x0100  /* System Error Enable */

/*
 * Hawk SMC Register Offsets
 */

#define HAWK_SMC_DPE_LOG_REG 0x68   /* CPU Data Bus Parity error log register */
#define HAWK_SMC_DPE_ENA_REG 0x6a   /* CPU Data Bus Parity error enable reg */
#define HAWK_SMC_APE_LOG_REG 0xe0   /* CPU Adrs Bus Parity error log register */
#define HAWK_SMC_APE_ENA_REG 0xe2   /* CPU Adrs Bus Parity error enable reg */

#define HAWK_SMC_DPELOG    (1 << 7) /* assuming byte-wide access */
#define HAWK_SMC_DPE_CKALL (1 << 1) /* assuming byte-wide access */
#define HAWK_SMC_DPE_ME    (1 << 0) /* assuming byte-wide access */

#define HAWK_SMC_APELOG    (1 << 7) /* assuming byte-wide access */
#define HAWK_SMC_APE_ME    (1 << 0) /* assuming byte-wide access */

/* serial ports (COM1 - COM4) */

#ifdef INCLUDE_I8250_SIO
#   define COM1_BASE_ADR      BRD_UART_BASE_ADRS       /* serial port 1 */
#   define UART_REG_ADDR_INTERVAL   0x10        /* addr diff of adjacent regs */
#   define N_UART_CHANNELS      1   /* No. serial I/O channels */
#endif /* INCLUDE_I8250_SIO */

/* total number of serial ports */

#  define N_SIO_CHANNELS  1   /* No. serial I/O channels */

#define NV_RAM_READ(x)    sysNvRead (x)
#define NV_RAM_WRITE(x,y) sysNvWrite (x,y)

/* Dec2155x (Drawbridge) related defines */

#define DEC2155X_MAILBOX_INT_VEC (DEC2155X_DOORBELL0_INT_VEC + \
          DEC2155X_SM_DOORBELL_BIT)
#ifdef INCLUDE_DEC2155X


#   define DEC2155X_BIST_VAL         0x00
#   define DEC2155X_PRI_PRG_IF_VAL   0x00
#   define DEC2155X_PRI_SUBCLASS_VAL 0x20
#   define DEC2155X_PRI_CLASS_VAL    0x0b
#   define DEC2155X_SEC_PRG_IF_VAL   0x00
#   define DEC2155X_SEC_SUBCLASS_VAL 0x80
#   define DEC2155X_SEC_CLASS_VAL    0x06
#   define DEC2155X_MAX_LAT_VAL      0x00
#   define DEC2155X_MIN_GNT_VAL      0xff

#   define DEC2155X_CHP_CTRL0_VAL 0x0000
#   define DEC2155X_CHP_CTRL1_VAL 0x0000

#   define DEC2155X_PRI_SERR_VAL (DEC2155X_SERR_DIS_DLYD_TRNS_MSTR_ABRT | \
                DEC2155X_SERR_DIS_DLYD_RD_TRNS_TO     | \
                DEC2155X_SERR_DIS_DLYD_WRT_TRNS_DISC  | \
                DEC2155X_SERR_DIS_PSTD_WRT_DATA_DISC  | \
                DEC2155X_SERR_DIS_PSTD_WRT_TRGT_ABRT  | \
                DEC2155X_SERR_DIS_PSTD_WRT_MSTR_ABRT  | \
                DEC2155X_SERR_DIS_PSTD_WRT_PAR_ERROR)

#   define DEC2155X_SEC_SERR_VAL (DEC2155X_SERR_DIS_DLYD_TRNS_MSTR_ABRT | \
                DEC2155X_SERR_DIS_DLYD_RD_TRNS_TO     | \
                DEC2155X_SERR_DIS_DLYD_WRT_TRNS_DISC  | \
                DEC2155X_SERR_DIS_PSTD_WRT_DATA_DISC  | \
                DEC2155X_SERR_DIS_PSTD_WRT_TRGT_ABRT  | \
                DEC2155X_SERR_DIS_PSTD_WRT_MSTR_ABRT  | \
                DEC2155X_SERR_DIS_PSTD_WRT_PAR_ERROR)

#endif /* INCLUDE_DEC2155X */

/* Interrupt bases  */

#define ISA_INTERRUPT_BASE  0x00
#define EXT_INTERRUPT_BASE  0x10
#define TIMER_INTERRUPT_BASE  0x20
#define IPI_INTERRUPT_BASE  0x24
#define ERR_INTERRUPT_BASE  0x28
#define ESCC_INTERRUPT_BASE 0x00

#define DEC2155X_INTERRUPT_BASE 0x60

/* interrupt Level definitions */

/* Host INT0 interrupt */
#define HOST_INT_LVL0   ( 0x00 + EXT_INTERRUPT_BASE )

/* UART interrupt */
#define COM1_INT_LVL    ( 0x01 + EXT_INTERRUPT_BASE )

/* Debug interrupt level */
#define DEBUG_INT_LVL   ( 0x02 + EXT_INTERRUPT_BASE )

/* Watchdog Timer Level 1 interrupt level */
#define WDTL1_INT_LVL           ( 0x03 + EXT_INTERRUPT_BASE )

/* Watchdog Timer Level 2 interrupt level */
#define WDTL2_INT_LVL           ( 0x04 + EXT_INTERRUPT_BASE )

/* Abort interrupt level */
#define ABORT_INT_LVL   ( 0x05 + EXT_INTERRUPT_BASE )

/* Host INT1 interrupt level */
#define HOST_INT_LVL1   ( 0x06 + EXT_INTERRUPT_BASE )

/* Host INT2 interrupt level */
#define HOST_INT_LVL2   ( 0x07 + EXT_INTERRUPT_BASE )

/* Host INT3 interrupt level */
#define HOST_INT_LVL3   ( 0x08 + EXT_INTERRUPT_BASE )

/* PCI INTA# */
#define PCI_INT_LVL1    ( 0x09 + EXT_INTERRUPT_BASE )

/* PCI INTB# */
#define PCI_INT_LVL2    ( 0x0a + EXT_INTERRUPT_BASE )

/* PCI INTC# */
#define PCI_INT_LVL3    ( 0x0b + EXT_INTERRUPT_BASE )

/* PCI INTD# */
#define PCI_INT_LVL4    ( 0x0c + EXT_INTERRUPT_BASE )

/* Timer interrupt level (IPI0) */
#define TIMER0_INT_LVL          ( 0x00 + TIMER_INTERRUPT_BASE )

#define DEC2155X_DOORBELL0_INT_LVL  ( 0x00 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL1_INT_LVL  ( 0x01 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL2_INT_LVL  ( 0x02 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL3_INT_LVL  ( 0x03 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL4_INT_LVL  ( 0x04 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL5_INT_LVL  ( 0x05 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL6_INT_LVL  ( 0x06 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL7_INT_LVL  ( 0x07 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL8_INT_LVL  ( 0x08 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL9_INT_LVL  ( 0x09 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL10_INT_LVL   ( 0x0a + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL11_INT_LVL   ( 0x0b + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL12_INT_LVL   ( 0x0c + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL13_INT_LVL   ( 0x0d + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL14_INT_LVL   ( 0x0e + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_DOORBELL15_INT_LVL   ( 0x0f + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_PWR_MGMT_INT_LVL ( 0x10 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_I2O_INT_LVL    ( 0x11 + DEC2155X_INTERRUPT_BASE )
#define DEC2155X_PG_CRSSNG_INT_LVL  ( 0x12 + DEC2155X_INTERRUPT_BASE )

/* interrupt vector definitions */

#define INT_VEC_IRQ0      0x00  /* vector for IRQ0 */

/* PCI/MPIC interrupt vectors */

#define HOST_INT_VEC0     INT_VEC_IRQ0 + HOST_INT_LVL0
#define COM1_INT_VEC      INT_VEC_IRQ0 + COM1_INT_LVL
#define BEBUG_INT_VEC     INT_VEC_IRQ0 + DEBUG_INT_LVL
#define WDTL1_INT_VEC     INT_VEC_IRQ0 + WDTL1_INT_LVL
#define WDTL2_INT_VEC     INT_VEC_IRQ0 + WDTL2_INT_LVL
#define HOST_INT_VEC1     INT_VEC_IRQ0 + HOST_INT_LVL1
#define HOST_INT_VEC2     INT_VEC_IRQ0 + HOST_INT_LVL2
#define HOST_INT_VEC3     INT_VEC_IRQ0 + HOST_INT_LVL3
#define PCI_INTA_VEC      INT_VEC_IRQ0 + PCI_INT_LVL1
#define PCI_INTB_VEC      INT_VEC_IRQ0 + PCI_INT_LVL2
#define PCI_INTC_VEC      INT_VEC_IRQ0 + PCI_INT_LVL3
#define PCI_INTD_VEC      INT_VEC_IRQ0 + PCI_INT_LVL4
#define LN_INT_VEC      INT_VEC_IRQ0 + LN_INT_LVL

#ifdef _LTX_
#define CBUS_INT_VEC        (HOST_INT_VEC0)
#define CBUS_INT_LVL        (CBUS_INT_VEC-INT_VEC_IRQ0)
#define TM_INT1_VEC         (HOST_INT_VEC1)
#define TM_INT1_LVL         (TM_INT1_VEC-INT_VEC_IRQ0)
#define TM_INT2_VEC         (HOST_INT_VEC2)
#define TM_INT2_LVL         (TM_INT2_VEC-INT_VEC_IRQ0)
#define TM_INT3_VEC         (HOST_INT_VEC3)
#define TM_INT3_LVL         (TM_INT3_VEC-INT_VEC_IRQ0)
#define QSPAN2_INT_VEC      (PCI_INTA_VEC)
#define QSPAN2_INT_LVL      (QSPAN2_INT_VEC-INT_VEC_IRQ0)
#endif _LTX_

/* Timer interrupt vectors */

#define TIMER0_INT_VEC              ( INT_VEC_IRQ0 + TIMER0_INT_LVL )

#define DEC2155X_DOORBELL0_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL0_INT_LVL)
#define DEC2155X_DOORBELL1_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL1_INT_LVL)
#define DEC2155X_DOORBELL2_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL2_INT_LVL)
#define DEC2155X_DOORBELL3_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL3_INT_LVL)
#define DEC2155X_DOORBELL4_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL4_INT_LVL)
#define DEC2155X_DOORBELL5_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL5_INT_LVL)
#define DEC2155X_DOORBELL6_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL6_INT_LVL)
#define DEC2155X_DOORBELL7_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL7_INT_LVL)
#define DEC2155X_DOORBELL8_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL8_INT_LVL)
#define DEC2155X_DOORBELL9_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_DOORBELL9_INT_LVL)
#define DEC2155X_DOORBELL10_INT_VEC (INT_VEC_IRQ0 + DEC2155X_DOORBELL10_INT_LVL)
#define DEC2155X_DOORBELL11_INT_VEC (INT_VEC_IRQ0 + DEC2155X_DOORBELL11_INT_LVL)
#define DEC2155X_DOORBELL12_INT_VEC (INT_VEC_IRQ0 + DEC2155X_DOORBELL12_INT_LVL)
#define DEC2155X_DOORBELL13_INT_VEC (INT_VEC_IRQ0 + DEC2155X_DOORBELL13_INT_LVL)
#define DEC2155X_DOORBELL14_INT_VEC (INT_VEC_IRQ0 + DEC2155X_DOORBELL14_INT_LVL)
#define DEC2155X_DOORBELL15_INT_VEC (INT_VEC_IRQ0 + DEC2155X_DOORBELL15_INT_LVL)
#define DEC2155X_PWR_MGMT_INT_VEC   (INT_VEC_IRQ0 + DEC2155X_PWR_MGMT_INT_LVL)
#define DEC2155X_I2O_INT_VEC        (INT_VEC_IRQ0 + DEC2155X_I2O_INT_LVL)
#define DEC2155X_PG_CRSSNG_INT_VEC  (INT_VEC_IRQ0 + DEC2155X_PG_CRSSNG_INT_LVL)

/*
 * Address range definitions for PCI bus.
 *
 * Used with vxMemProbe() hook sysBusProbe().
 */

#define IS_PCI_ADDRESS(adrs) (((UINT32)(adrs) >= (UINT32)PCI_MSTR_LO_ADRS) && \
((UINT32)(adrs) < (UINT32)PCI_MSTR_HI_ADRS))

#ifdef SYS_SM_ANCHOR_POLL_LIST
#   ifndef _ASMLANGUAGE

        /* Shared memory anchor polling list */

        typedef struct sysSmAnchorPollingList
            {
            UINT devVend;
            UINT subIdVend;
            } SYS_SM_ANCHOR_POLLING_LIST;
#   endif
#endif

/*
 * Support for determining if we're ROM based or not.  _sysInit
 * saves the startType parameter at location ROM_BASED_FLAG.
 */

#define PCI_AUTOCONFIG_FLAG_OFFSET ( 0x4c00 )
#define PCI_AUTOCONFIG_FLAG        ( *(UCHAR *)(LOCAL_MEM_LOCAL_ADRS + \
             PCI_AUTOCONFIG_FLAG_OFFSET) )
#define PCI_AUTOCONFIG_DONE ( PCI_AUTOCONFIG_FLAG != 0 )

#ifdef __cplusplus
}
#endif

#endif /* INCppmc750h */
