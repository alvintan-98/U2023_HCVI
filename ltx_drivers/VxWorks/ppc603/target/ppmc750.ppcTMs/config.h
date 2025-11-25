#define _LTX_ /* !!! Please, keep all LTX modifications inside an #ifdef -> helps on upgrades !!! */

/* LTX Revision History:
 *
 * 00-11-28   pssm SPR LTXun14139 - all LTX modifications are inside an '#ifdef _LTX_' for documentation
 *                                - changed 'DEFAULT_BOOT_STRING'
 *                                - changed interrupt configs to support CBus, TM_INT1, TM_INT2 & TM_INT3
 *                                - undefined DISABLE_SPRQ, INCLUDE_SM_NET and INCLUDE_SM_SEQ_ADDR
 *
*/
/* config.h - Motorola PowerPlus board configuration header */

/* Copyright 1984-1999 Wind River Systems, Inc. */
/* Copyright 1996-1999 Motorola, Inc. */

/*
modification history
--------------------
01e,26aug99,rhv  Incorporating WRS code review changes.
01d,27jul99,rhv  Correcting an error in Upstream Memory 1 translation and
                 bumped BSP_REV.
01c,30jun99,rhv  Added interrupt routing for IDSEL 19 (21143 Ethernet on
                 standalone PPMC750EXT).
01b,25jun99,rhv  Added Tornado 2.0 support: BSP_VER_1_2, project build
01a,27may99,rhv  Written. (from ver 01j, mv2400/config.h)

*/

/*
This file contains the configuration parameters for the
Motorola PowerPlus architecture
*/

#ifndef INCconfigh
#define INCconfigh

#ifdef __cplusplus
extern "C" {
#endif

/* The following defines must precede configAll.h */

/* BSP version/revision identification */

#define BSP_VER_1_1     1
#define BSP_VER_1_2     1
#define BSP_VERSION     "1.2"
#define BSP_REV         "/0"    /* 0 for first revision */

/* PRIMARY INCLUDES */

#include "configAll.h"
#include "sysMotCpci.h"

/* defines */


#ifdef _LTX_
#define DEFAULT_BOOT_LINE \
  "dc(0,0)host:/tornado/ppmc750/vxWorks h=90.0.0.1 e=90.0.0.2 u=vxworks f=0x8"
#else _LTX_
#define DEFAULT_BOOT_LINE \
  "dc(0,0)host:/tornado/ppmc750/vxWorks h=90.0.0.1 e=90.0.0.2 u=vxworks"
#endif _LTX
#define WRONG_CPU_MSG "A PPC604 VxWorks image cannot run on a PPC603!\n";

/*
 * The following cPCI address accesses the beginning of system
 * (cPCI master) DRAM.  This should be set to:
 *     0x80000000 if the cPCI master is an MCP750;
 *     0x00000000 if the cPCI master is a CPV5000.
 */

#define CPCI_MSTR_MEM_BUS 0x80000000

/*
 * Default board configurations
 *
 * If a supported feature is desired,
 *         change to: #define
 * If a feature is not desired or not supported
 *         change to: #undef
 *
 * NOTE: Not all functionality is supported on all boards
 */

#ifdef  PPMC750

#    define     INCLUDE_MPIC            /* REQUIRED */
#    define INCLUDE_I8250_SIO       /* COM1 via i8250 REQUIRED */
#    define INCLUDE_PCI_AUTOCONF  /* REQUIRED */
#    define INCLUDE_CACHE_L2  /* L2 cache support */
#    define     INCLUDE_ECC   /* Hawk SMC ECC */
#    define     INCLUDE_BPE   /* Processor bus Parity checking */
#    define     INCLUDE_DPM   /* Dynamic Power Management */
#    define     INCLUDE_DEC2155X  /* Intel/DEC 21554 PCI-to-PCI bridge */
#    define INCLUDE_AUXCLK          /* Hawk aux clock */

    /*
     * NONFATAL_VPD_ERRORS is a debug build switch which, when defined, allows
     * the BSP to tolerate what would otherwise be fatal VPD errors.
     */

#    undef     NONFATAL_VPD_ERRORS  /* define to debug VPD info */

    /*
     * BYPASS_VPD_PCO is a debug build switch which, when defined, causes the
     * BSP to ignore the VPD Product Configuration Options bit array and use
     * a default configuration which assumes one serial port (debug console) and
     * one Ethernet device (Unit 0).
     */

#    undef     BYPASS_VPD_PCO       /* define to ignore VPD PCO */

    /*
     * BYPASS_SPD is a debug build switch which, when defined, forces the BSP
     * to ignore SPD information and assume a 32MB SDRAM array and configures
     * the Hawk SMC for default (worst case) memory timing. It will also
     * produce a Group A 0x40000000 Bootrom Error message at startup as a
     * reminder that default timing is in use.
     */

#    undef     BYPASS_SPD     /* define to debug SPD info */

    /*
     * PCI_MSTR_IO_SIZE, PCI_MSTR_MEMIO_SIZE and PCI_MSTR_MEM_SIZE control the
     * sizes of the available PCI address spaces. The windows defined by these
     * parameters must be large enough to accommodate all of the PCI memory and
     * I/O space requests found during PCI autoconfiguration. If they are not,
     * some devices will not be autoconfigured.
     *
     * Be aware that these values alter entries in the sysPhysMemDesc[] array
     * (in sysLib.c) and affect the size of the resulting MMU tables at the
     * rate of 128:1. For each 128K of address space, a 1K piece of RAM will be
     * used for MMU tables.  If the region is very large, modifications to
     * sysLib.c can be made to use BAT (Block Address Translation) registers
     * instead of MMU page tables to map the memory.
     *
     * NOTE: Since PCI auto-configuration is performed by the bootroms,
     * changing any of these values requires the creation of new bootroms.
     */

#   define PCI_MSTR_IO_SIZE 0x00800000  /* 8MB */
#   define PCI_MSTR_MEMIO_SIZE  0x04000000  /* 64MB */
#   define PCI_MSTR_MEM_SIZE  0x00800000  /* 8MB */

#endif

/*
 * NOTE: The following define works around a problem encountered with the
 * 21554's secondary bus arbiter. By default, the Hawk PHB will perform
 * a speculative PCI request when a PCI-bound transaction has been retried
 * due to PCI lock resolution. This behavior is not compatible with the 21554's
 * secondary bus arbiter. To prevent arbiter lock-ups, speculative PCI bus
 * requests should be disabled if a 21554 is used as the PCI bus arbiter.
 */

#ifdef _LTX_
#undef DISABLE_SPRQ
#else _LTX_
#define DISABLE_SPRQ  /* undef if not using 21554 as PCI bus arbiter */
#endif

/*
 * This table describes the PCI IDSEL-to-MPIC interrupt routing. The default
 * table supports the PPMC750/PPMC750EXT mated to the PPMCBASE-001 carrier
 * board and the standalone PPMC750EXT. If this BSP is adapted to a customer
 * designed carrier board, this table must be modified to reflect the
 * IDSEL-to-PCI interrupt routing implemented by the board designers. PCI
 * Auto-Configuration uses this table to determine the proper value for the
 * intLine field of the PCI header.
 */

#define INTERRUPT_ROUTING_TABLE \
static UCHAR intLine [][4] = \
    { \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 0/31, PCI Host bridge */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 1  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 2  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 3  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 4  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 5  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 6  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 7  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 8  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 9  - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 10 - not available */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 11 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 12 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 13 */ \
        { PCI_INTD_VEC,             /* device number 14, DEC 21143 Ethernet */\
          0xff,\
          0xff,\
          0xff },\
        { 0xff, 0xff, 0xff, 0xff }, /* device number 15 */ \
        { PCI_INTB_VEC,             /* device number 16, PMC slot 1 */\
          PCI_INTC_VEC,\
          PCI_INTD_VEC,\
          PCI_INTA_VEC },\
        { PCI_INTB_VEC, /* device number 17 PMC 2 Alt Device */ \
          0xff,\
          0xff,\
          0xff },\
        { PCI_INTC_VEC, /* device number 18 PMC 1 Alt Device */ \
          0xff,\
          0xff,\
          0xff },\
        { PCI_INTB_VEC, /* device number 19 21143 on standalone PPMC750EXT */ \
          0xff,\
          0xff,\
          0xff },\
        { PCI_INTA_VEC, /* device number 20 DEC21554 */ \
          0xff,\
          0xff,\
          0xff },\
        { 0xff, 0xff, 0xff, 0xff }, /* device number 21 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 22 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 23 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 24 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 25 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 26 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 27 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 28 */ \
        { 0xff, 0xff, 0xff, 0xff }, /* device number 29 */ \
        { 0xff, 0xff, 0xff, 0xff }  /* device number 30 */ \
    };

/*
 * static define for ethernet chip interrupt. Only used if PCI Auto-Config
 * is disabled (debug).
 */

#define LN_INT_LVL  PCI_INT_LVL4

/* MMU and Cache options */

#define INCLUDE_MMU_BASIC       /* bundled mmu support */
#undef  USER_D_CACHE_MODE
#define USER_D_CACHE_MODE       (CACHE_COPYBACK | CACHE_SNOOP_ENABLE)

#ifdef  INCLUDE_CACHE_L2
#   define USER_L2_CACHE_ENABLE /* enable the L2 cache */
#endif  /* INCLUDE_CACHE_L2 */

/* timestamp option not included by default;  #define to include it */

#undef  INCLUDE_TIMESTAMP

/* De-select unused (default) network drivers selected in configAll.h */

#undef  INCLUDE_EX              /* include Excelan Ethernet interface */
#undef  INCLUDE_ENP             /* include CMC Ethernet interface*/

#define INCLUDE_END   /* Enhanced Network Driver (see configNet.h) */

/* PCI bus numbers for secondary and subordinate buses */

#define PCI_SECONDARY_BUS       1
#define PCI_SUBORD_BUS          1
#define PCI_MAX_BUS             2       /* Max. number of PCI buses in system */

#ifdef INCLUDE_DEC2155X
    /* Dec2155x (Drawbridge) configuration parameters */

#   define DEC2155X_SUB_VNDR_ID_VAL MOT_SUB_VNDR_ID_VAL
#   define DEC2155X_SUB_SYS_ID_VAL  PPMC750_SUB_SYS_ID_VAL

#   define DEC2155X_PCI_DEV_NUMBER 0x14
#   define DEC2155X_PCI_BUS_NUMBER 0x00

/*
 * the following define assigns all PCI arbiter inputs to the high-priority
 * group. for details, consult the 21554 user's manual.
 */

#   define DEC2155X_ARB_CTRL_VAL    DEC2155X_ARB_CTRL_MSK

    /*
     * a PCI read from the following cPCI memory address is used to flush the
     * Dec2155x write post buffer. It must be a valid location and free of
     * side effects. The default value targets location 0x00000000 in host DRAM.
     */

#   define CPCI_FLUSH_ADDR CPCI_MSTR_MEM_BUS

    /*
     * NOTE: Window sizes must be an integral power of 2 and translation
     * values must be an even multiple of the window size. To enable
     * prefetch on a memory window "or" in PCI_BAR_MEM_PREFETCH.
     */

    /* Downstream windows (for access from Compact PCI backpanel) */

    /*
     * note that downstream translation values are relative to the local PCI
     * memory map not the local processor address map. PCI_SLV_MEM_BUS is
     * the base of the local DRAM as seen from the local PCI bus (secondary
     * side of the 2155x).  Hawk will translate this into a local DRAM address.
     */

    /* 4MB window into local DRAM (first 4KB accesses 2155x CSR reg set). */

#   define DEC2155X_CSR_AND_DS_MEM0_SIZE 0x00400000

#   define DEC2155X_CSR_AND_DS_MEM0_TYPE (PCI_BAR_SPACE_MEM | \
                                          PCI_BAR_MEM_ADDR32)

#   define DEC2155X_CSR_AND_DS_MEM0_TRANS PCI_SLV_MEM_BUS

    /* Downstream windows 1, 2 and 3 not used (disabled) */

#   define DEC2155X_DS_IO_OR_MEM1_SIZE   0x00000000
#   define DEC2155X_DS_IO_OR_MEM1_TYPE   (PCI_BAR_SPACE_MEM | \
                                          PCI_BAR_MEM_ADDR32)
#   define DEC2155X_DS_IO_OR_MEM1_TRANS   0x00000000

#   define DEC2155X_DS_MEM2_SIZE         0x00000000
#   define DEC2155X_DS_MEM2_TYPE         (PCI_BAR_SPACE_MEM| \
                                          PCI_BAR_MEM_ADDR32 )
#   define DEC2155X_DS_MEM2_TRANS        0x00000000

#   define DEC2155X_DS_MEM3_SIZE         0x00000000
#   define DEC2155X_DS_MEM3_TYPE         (PCI_BAR_SPACE_MEM| \
                                          PCI_BAR_MEM_ADDR32 )
#   define DEC2155X_DS_MEM3_TRANS        0x00000000

    /* Upstream windows (for access to Compact PCI backpanel) */

    /*
     * note that upstream translation values are relative to the Compact PCI
     * memory map not the local processor address map. 0x00000000 is the
     * base of PCI memory space as seen from the Compact PCI bus (primary
     * side of the 2155x).
     */

    /* 4MB window into host (system slot) DRAM. */

#    define DEC2155X_US_IO_OR_MEM0_SIZE 0x00400000
#    define DEC2155X_US_IO_OR_MEM0_TYPE (PCI_BAR_SPACE_MEM | \
                                         PCI_BAR_MEM_ADDR32)

#   define DEC2155X_US_IO_OR_MEM0_TRANS CPCI_MSTR_MEM_BUS /* map to DRAM */

    /*
     * 32MB window into Compact PCI memory space to access non-system boards
     * NOTE: this window must be large enough to cover the pci memory area
     * configured in the host for dynamic pci device allocation. the
     * translation value for this window should equal the pci memory base
     * address for this area.
     */

#   define DEC2155X_US_MEM1_SIZE 0x02000000
#   define DEC2155X_US_MEM1_TYPE (PCI_BAR_SPACE_MEM | \
                                  PCI_BAR_MEM_ADDR32)

#   define DEC2155X_US_MEM1_TRANS 0x00000000 /* 0xc0000000 from pci bus */

#   define DEC2155X_US_MEM2_PG_SZ 0x00000000 /* close window */

#endif /* INCLUDE_DEC2155X */

/* serial parameters */

#undef  NUM_TTY
#define NUM_TTY     N_SIO_CHANNELS

/*
 * Auxiliary Clock support is an optional feature that is not supported
 * by all BSPs.
 */

#ifdef  INCLUDE_AUXCLK
#    define INCLUDE_HAWK_AUXCLK                /* specify aux clock device */
#endif /* INCLUDE_AUXCLK */

/*
 * Local Memory definitions
 *
 * By default, the available DRAM memory is sized at bootup (LOCAL_MEM_AUTOSIZE
 * is defined).  If auto-sizing is not selected, make certain that
 * LOCAL_MEM_SIZE is set to the actual amount of memory on the board.
 * By default, it is set to the minimum memory configuration: 32 MB.
 * Failure to do so can cause unpredictable system behavior!
 */

#define LOCAL_MEM_AUTOSIZE      /* undef for fixed size */
#define LOCAL_MEM_LOCAL_ADRS  0x00000000  /* fixed at zero */
#define LOCAL_MEM_SIZE    0x02000000  /* Default: Min memory: 32MB */

#define RAM_HIGH_ADRS   0x00800000    /* RAM address for ROM boot */
#define RAM_LOW_ADRS    0x00100000  /* RAM address for kernel */

/* user reserved memory, see sysMemTop() */

#define USER_RESERVED_MEM (0) /* number of reserved bytes */

/*
 * The constants ROM_TEXT_ADRS, ROM_SIZE, RAM_LOW_ADRS and RAM_HIGH_ADRS
 * are defined in config.h, Makefile.
 * All definitions for these constants must be identical.
 */

#undef INCLUDE_MOT_BUG_ROM      /* define this to use */

#ifdef INCLUDE_MOT_BUG_ROM
#   define  ROM_BASE_ADRS (LOCAL_MEM_SIZE)
#   define  ROM_TEXT_ADRS ROM_BASE_ADRS
#else
#   define  ROM_BASE_ADRS 0xfff00000  /* base address of ROM */
#   define  ROM_TEXT_ADRS (ROM_BASE_ADRS + 0x100)
#endif /* INCLUDE_MOT_BUG_ROM */

#define ROM_SIZE    0x00100000  /* 1 Meg ROM space */

/* Shared-memory Backplane Network parameters */

#ifdef _LTX_
#undef INCLUDE_SM_NET
#undef INCLUDE_SM_SEQ_ADDR
#else _LTX_
/*
 * INCLUDE_SM_NET and INCLUDE_SM_SEQ_ADDR are the shared memory backplane
 * driver and the auto address setup which are defined in configAll.h.
 * To exclude them, uncomment the following lines:
 *
 * #undef INCLUDE_SM_NET
 * #undef INCLUDE_SM_SEQ_ADDR
 */
#endif _LTX_

#ifndef INCLUDE_DEC2155X
#   undef INCLUDE_SM_NET  /* requires 2155X support */
#   undef INCLUDE_SM_SEQ_ADDR /* requires 2155X support */
#endif

#if defined(INCLUDE_SM_NET)

#   define STANDALONE_NET
#   define INCLUDE_NET_SHOW
#   define INCLUDE_BSD

#   define SM_OFF_BOARD TRUE       /* Memory pool is off-board */

   /*
    * If the anchor is offboard (SM_OFF_BOARD == TRUE) then place the
    * anchor SM_ANCHOR_OFFSET at 0x4100 if the actual anchor is on an
    * MCP750 or MCPN750, or place it at 0x1100 if the actual anchor is
    * on a CPV5000.
    */

#   undef SM_ANCHOR_ADRS
#   if (SM_OFF_BOARD == TRUE)
#      undef SM_ANCHOR_OFFSET
#      define SM_ANCHOR_OFFSET 0x4100  /* define as 0x1100 for CPV5000 master */
#      define SM_ANCHOR_ADRS    (sysSmAnchorAdrs())
#      define SM_MEM_ADRS    (SM_ANCHOR_ADRS + (0x4d00 - SM_ANCHOR_OFFSET))
#   else
#      define SM_MEM_ADRS    0x00004d00
#      define SM_ANCHOR_ADRS ((char *)(LOCAL_MEM_LOCAL_ADRS + SM_ANCHOR_OFFSET))
#   endif

    /*
     * The following defines are only used by the master.
     * The slave only uses the "Anchor" address.
     */

#   define SM_MEM_SIZE    0x00010000
#   define SM_OBJ_MEM_ADRS  (SM_MEM_ADRS+SM_MEM_SIZE) /* SM Objects pool */
#   define SM_OBJ_MEM_SIZE  0x00010000

    /*
     * Finding the shared memory anchor:
     *
     * There are three ways to communicate the location of the anchor to the
     * initialization code:
     *
     * 1) If "sm=xxxxxxxx" is specified as a boot parameter, then "xxxxxxxx"
     *    is used as the local address of the anchor.
     *
     * 2) If case (1) above is not satisfied, then if SM_OFF_BOARD is FALSE,
     *    the address LOCAL_MEM_LOCAL_ADRS + SM_ANCHOR_OFFSET is used as the
     *    local address of the anchor.
     *
     * 3) If neither (1) or (2) above is satisfied (that is "sm=xxxxxxxx" is
     *    NOT specified AND SM_OFF_BOARD is defined as TRUE) then the shared
     *    memory anchor is found via a polling algorithm as described below:
     *
     *    Devices on the compactPCI bus (defined by SYS_SM_CPCI_BUS_NUMBER)
     *    are queried through the first memory BAR.  Memory at offset
     *    SM_ANCHOR_OFFSET is examined to determine if the anchor is there.
     *
     *    If SYS_SM_ANCHOR_POLL_LIST is defined then only those
     *    devices whose device/vendorID and subsystem device/vendorID
     *    are defined in this list are queried.  If SYS_SM_ANCHOR_POLL_LIST
     *    is NOT defined then ALL devices found on SYS_SM_CPCI_BUS_NUMBER
     *    are queried.
     *
     *    In addition if SYS_SM_SYSTEM_MEM_POLL is defined, the
     *    system memory (at compact PCI address CPCI_MSTR_MEM_BUS +
     *    SM_ANCHOR_OFFSET) is also queried for a possible location for
     *    the anchor.  If SYS_SM_SYSTEM_MEM_POLL is not defined, then
     *    system memory is not polled.  This option would typically be
     *    used if the anchor resided on an MCP750 and the initialization
     *    code was running on an MCPN750.
     */

#   define SYS_SM_SYSTEM_MEM_POLL

    /*
     * When shared memory anchor polling is enabled, the following defines the
     * PCI bus number on which to poll devices for the shared memory anchor.
     */

#   define SYS_SM_CPCI_BUS_NUMBER    1

#   ifndef _ASMLANGUAGE
        IMPORT  char * sysSmAnchorAdrs();
        IMPORT  int    smIntArg1;
  int sysSmArg2Compute (void);
#   endif

#   define  SM_INT_TYPE  SM_INT_MAILBOX_1  /* "doorbell" register int. */
#   define  SM_INT_ARG3  (1 << (DEC2155X_SM_DOORBELL_BIT % 8))

    /*
     * SM_INT_ARG1 is calculated in sysSmParamsCompute(), "sysLib.c"
     * SM_INT_ARG2 is dynamically calculated in sysSmArg2Compute(), "sysLib.c"
     */

#   define SM_INT_ARG1  (smIntArg1)
#   define SM_INT_ARG2  (sysSmArg2Compute())

#   if (SM_OFF_BOARD == TRUE)
# define SYS_SM_ANCHOR_POLL_LIST \
      SYS_MOT_SM_ANCHOR_POLL_LIST
#   endif /* (SM_OFF_BOARD == TRUE */

#endif /* defined(INCLUDE_SM_NET) */

/*
 * Note: PPMC750 requires a modified software Test and Set algorithm.
 * SM_TAS_TYPE is set to SM_TAS_HARD despite the lack of a hardware TAS
 * mechanism to force the use of a BSP-specific software TAS algorithm. The
 * modified algorithm is required to work around a problem encountered with
 * PCI-to-PCI bridges.
 */

#undef SM_TAS_TYPE
#define SM_TAS_TYPE   SM_TAS_HARD

/*
 * The following must be a value between 0 and 15.  It represents the
 * bit number of the primary doorbell register used to interrupt the
 * MCP750 for shared memory bus interrupts.
 */

#define DEC2155X_SM_DOORBELL_BIT 0

/*
 * These defines are used to initialize the External Source
 * Vector/Priority registers in the MPIC.  The following can
 * be defined: interrupt sensitivity, polarity and interrupt priority.
 *
 * Note: by default a 1 into the sense bit(22) will set up for active
 * low (interrupt sources 1 thru 15).  A 1 into the polarity bit
 * affects only interrupt source zero and sets it up for high level
 * sensitive interrupts.
 *
 * At initialization all external interrupt sources are disabled
 * except for the Comm1 input, which is enabled in the MPIC driver.
 *
 * All currently unused interrupt sources are set to a priority of
 * 0, which will not allow them to be enabled.  If any one of these
 * levels is to be used, the priority value must be changed here.
 */

#ifdef _LTX_
#define INIT_EXT_SRC0           ( INT_MASK_BIT | LEVEL_SENSE | HIGH_POLARITY | \
                                  PRIORITY_LVL10 )   /* HOST INT0 - CBus */
#else _LTX_
#define INIT_EXT_SRC0           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* HOST INT0 */
#endif _LTX_

#define INIT_EXT_SRC1           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL8 )  /* Comm1 */

#define INIT_EXT_SRC2           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )  /* DEBUG INT */

#define INIT_EXT_SRC3           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* Hawk WDT1 */

#define INIT_EXT_SRC4           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* Hawk WDT2 */

#define INIT_EXT_SRC5           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* ABORT */
#ifdef _LTX_
  #define INIT_EXT_SRC6           ( INT_MASK_BIT | \
                                    PRIORITY_LVL9 )   /* HOST INT1 - TM_INT1 */
  #define INIT_EXT_SRC7           ( INT_MASK_BIT | \
                                    PRIORITY_LVL9 )   /* HOST INT2 - TM_INT2 */
  #define INIT_EXT_SRC8           ( INT_MASK_BIT | \
                                    PRIORITY_LVL9 )   /* HOST INT3 - TM_INT3 */
#else _LTX_
  #define INIT_EXT_SRC6           ( INT_MASK_BIT | LEVEL_SENSE |\
                                    PRIORITY_LVL0 )   /* HOST INT1 */
  #define INIT_EXT_SRC7           ( INT_MASK_BIT | LEVEL_SENSE |\
                                    PRIORITY_LVL0 )   /* HOST INT2 */
  #define INIT_EXT_SRC8           ( INT_MASK_BIT | LEVEL_SENSE |\
                                    PRIORITY_LVL0 )   /* HOST INT3 */
#endif _LTX_

#define INIT_EXT_SRC9           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL7 )  /* PCI INTA */

#define INIT_EXT_SRC10          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL7 )  /* PCI INTB */

#define INIT_EXT_SRC11          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL7 )  /* PCI INTC */

#define INIT_EXT_SRC12          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL7 )  /* PCI INTD */

#define INIT_EXT_SRC13          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* NOT USED */

#define INIT_EXT_SRC14          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )  /* NOT USED */

#define INIT_EXT_SRC15          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* NOT USED */


/* BSP-specific includes */

#include "ppmc750.h"

#ifdef __cplusplus
}
#endif

#if defined(PRJ_BUILD)
#include "prjParams.h"
#endif

#endif  /* INCconfigh */
