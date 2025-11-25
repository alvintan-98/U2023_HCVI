#define _LTX_ /* !!! Please, keep all LTX modifications inside an #ifdef -> helps on upgrades !!! */
/* config.h - Motorola PowerPlus board configuration header */

/* Copyright 1984-1999 Wind River Systems, Inc. */
/* Copyright 1996,1997,1998,1999 Motorola, Inc., All Rights Reserved */

/*
modification history
--------------------
01n,17mar99,db   changed RAM_HIGH_ADRS to 0x00300000(SPR #25757).
01m,10mar99,jkf  made MTX default #undef INCLUDE_ECC. SPR#25649.
                 see new target.nr comment re: ECC support.
01l,25feb99,dat  merge from motorola drop (SPR 25357)
01k,11aug98,sbs  changed WDB_COMM_TYPE to WDB_COMM_END.
01j,30jul98,tb   enabled ECC support in Falcon.
01i,10jul98,sut  changed BSP_VERSION to "1.2" and BSP_REV to "/0"
                 added BSP_VER_1_2 macro, defined INCLUDE_END, removed
                 END_OVERRIDE ( Tornado 2.0 release ).
01h,09jun98,mas  rev 1 -> 2 for mcp750 release.
01g,02jun98,tm   revert to Mot autoconfig code and MCP750 dependencies
01f,14may98,tm   added INCLUDE_PCI_AUTOCONF and INCLUDE_ECC
01e,16apr98,db   added floppy disk support
01d,13apr98,db   merge from Motorola bsp(macro INCLUDE_PCI added).
01c,15jan98,srr  changed auxiliary clock for MCP750 to use Raven timer.
01b,13jan98,srr  changed revision to 0.2 for MCG factory release.
01a,09jan98,rhk  created (from ver 02d, mv2600/config.h)
*/

/*
This file contains the configuration parameters for the
Motorola PowerPlus architecture
*/

#ifndef	INCconfigh
#define	INCconfigh

#ifdef __cplusplus
extern "C" {
#endif

/* The following defines must precede configAll.h */

/* BSP version/revision identification */

#define BSP_VER_1_1     1
#define BSP_VER_1_2     1
#define BSP_VERSION     "1.2"
#define BSP_REV         "/0"		/* 0 for first revision */

/* PRIMARY INCLUDES */

#ifdef _LTX_
#ifndef BOOTROM
#define STANDALONE_NET  /* st version only - comment out for bootrom */
#endif
#endif

#ifdef _LTX_
#include "prjComps.h"
#endif
    
#ifdef  _LTX_
#ifndef BOOTROM
#define INCLUDE_STANDALONE_SYM_TBL  /* st version only - comment out for bootrom */ /* compiled-in symbol table */
#define INCLUDE_POSIX_SEM  /* st version only - comment out for bootrom */
#define INCLUDE_POSIX_TIMERS  /* st version only - comment out for bootrom */
#endif /* BOOTROM */
#endif /* _LTX_ */

#include "configAll.h"

/* defines */

#if (CPU == PPC603)
#   define DEFAULT_BOOT_LINE \
	"dc(0,0)host:/tornado/mv2603/vxWorks h=90.0.0.1 e=90.0.0.2 u=vxworks"
#   define WRONG_CPU_MSG "A PPC603 VxWorks image cannot run on a PPC604!\n";

#elif (CPU == PPC604)

#   define DEFAULT_BOOT_LINE \
	"dc(0,0)host:/tornado/mv2604/vxWorks h=90.0.0.1 e=90.0.0.2 u=vxworks"
#   define WRONG_CPU_MSG "A PPC604 VxWorks image cannot run on a PPC603!\n";
#endif	/* (CPU == PPC604) */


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

#ifdef  MTX
#    undef	INCLUDE_ECC		/* DRAM ECC support */
#    define	INCLUDE_CACHE_L2	/* L2 cache support */
#    define	INCLUDE_I8250_SIO       /* COM1 and COM2 via i8250 */
#    define	INCLUDE_Z85230_SIO      /* serial ports 3 & 4 via Z85230 */
#    define	INCLUDE_PRIMARY_ENET	/* DEC 21140 */
#    undef	INCLUDE_SECONDARY_ENET	/* [NOT AVAILABLE] */
#    undef	INCLUDE_PRIMARY_SCSI	/* NCR 875 */
#    undef	INCLUDE_SECONDARY_SCSI	/* [NOT AVAILABLE] */
#    define	INCLUDE_AUXCLK		/* Z 8536 */
#    define	INCLUDE_I2C		/* I2C Bus Controller support */
#    undef	INCLUDE_ATA		/* ATA-2 portion of EIDE support */
#    define	INCLUDE_PCI		/* include the PCI library support */
#    undef 	INCLUDE_FD		/* [OPTIONAL] Floppy Disk  */
#endif

#ifdef  MCP750
#    define     INCLUDE_ECC             /* DRAM ECC support */
#    define	INCLUDE_CACHE_L2	/* L2 cache support */
#    define	INCLUDE_I8250_SIO       /* COM1 and COM2 via i8250 */
#    define	INCLUDE_Z85230_SIO      /* serial ports 3 & 4 via Z85230 */
#    define	INCLUDE_PRIMARY_ENET	/* DEC 21140 */
#    undef	INCLUDE_SECONDARY_ENET	/* [NOT AVAILABLE] */
#    undef	INCLUDE_PRIMARY_SCSI	/* [NOT AVAILABLE] */
#    undef	INCLUDE_SECONDARY_SCSI	/* [NOT AVAILABLE] */
#    define	INCLUDE_AUXCLK		/* Z 8536 */
#    undef	INCLUDE_I2C             /* [NOT AVAILABLE] */
#ifdef _LTX_
#    define	INCLUDE_ATA		/* ATA-2 portion of EIDE support */
#else   /* _LTX_ */
#    undef	INCLUDE_ATA		/* ATA-2 portion of EIDE support */
#endif  /* _LTX_ */
#    undef 	INCLUDE_FD		/* [OPTIONAL] Floppy Disk  */
#    define	INCLUDE_PCI		/* include the PCI library support */
     /*
      * The following define is designed to work around a problem with
      * certain Elma cPCI chassis on which the cPCI interrupts were not
      * routed to the system slot per the spec.  Set the value to TRUE
      * for chassis that conform to the spec, FALSE for those that do
      * not.  This affects the interrupt line programming in the PCI
      * header.
      */

#    define     CHASSIS_INT_MAP_PER_SPEC  TRUE
#endif

/* MMU and Cache options */

#define	INCLUDE_MMU_BASIC       /* bundled mmu support */
#undef	USER_D_CACHE_MODE
#define	USER_D_CACHE_MODE       (CACHE_COPYBACK | CACHE_SNOOP_ENABLE)

#ifdef  INCLUDE_CACHE_L2
#    define	USER_L2_CACHE_ENABLE			/* enable L2 cache */
#    define	L2_CACHE_MODE	CACHE_WRITETHROUGH	/* Only 1 supported */
#endif  /* INCLUDE_CACHE_L2 */

/* timestamp option not included by default;  #define to include it */

#undef  INCLUDE_TIMESTAMP

/* De-select unused (default) network drivers selected in configAll.h */

#undef  INCLUDE_EX              /* include Excelan Ethernet interface */
#undef  INCLUDE_ENP             /* include CMC Ethernet interface*/

/* De-select unused advanced network driver support */

/* try undefine it for bootrom - yux*/
        /*#ifndef BOOTROM*/
        /*#define	INCLUDE_END*/             /* Enhanced Network Driver (see configNet.h) */
        /*#endif*/
        
#ifdef  INCLUDE_END
#undef  WDB_COMM_TYPE	/* WDB agent communication path is END device */ 
#define WDB_COMM_TYPE        WDB_COMM_END    
#endif  /* INCLUDE_END */

/*
 * Primary Ethernet = DEC21140 = device unit #0
 *
 * The dec21140 driver can handle up to 4 devices.
 * Currently, it is only possible to boot from unit #0.
 */

#ifdef  INCLUDE_PRIMARY_ENET
#define INCLUDE_DC
#define DC_POOL_SIZE    0x0000C000                      /* memory pool size */
#define DC_POOL_ADRS    (RAM_LOW_ADRS - DC_POOL_SIZE)   /* memory pool adrs */
#define DC_MODE         0x08                            /* Dec21140 */
#endif  /* INCLUDE_PRIMARY_ENET */

/* Primary SCSI support */

#define INCLUDE_SCSI2		/* Use SCSI2 library, not SCSI1 */

#ifdef  INCLUDE_PRIMARY_SCSI
#define INCLUDE_SCSI
#define INCLUDE_SCSI_BOOT	/* include ability to boot from SCSI */
#define INCLUDE_DOSFS		/* file system to be used */
#undef	SCSI_AUTO_CONFIG	/* scan bus for devices on startup */
#undef	SCSI_WIDE_ENABLE	/* enable wide SCSI, 16-bit data transfers */
#define	SYS_SCSI_CONFIG		/* call sysScsiConfig in sysScsi.c */
#endif  /* INCLUDE_PRIMARY_SCSI */

/* ATA-2 portion of EIDE support */

#ifdef	INCLUDE_ATA
#ifndef	INCLUDE_DOSFS
#    define	INCLUDE_DOSFS		/* file system to be used */
#endif	/* INCLUDE_DOSFS */

/*
 *	The ATA_DEVx_STATE determines whether the ATA driver should probe
 *	for a device.  DEV_PRESENT = probe; DEV_NOT_PRESENT = don't probe.
 *
 *	To probe for all devices connect to both buses,
 *	change all ATA_DEVx_STATE values to DEV_PRESENT.
 *
 *	ATA_DEV0_STATE = cntlr 0 / device 0
 *	ATA_DEV1_STATE = cntlr 0 / device 1
 *	ATA_DEV2_STATE = cntlr 1 / device 0
 *	ATA_DEV3_STATE = cntlr 1 / device 1
 */

#define	DEV_PRESENT	1
#define	DEV_NOT_PRESENT	0
#    define	ATA_DEV0_STATE	DEV_PRESENT
#    define	ATA_DEV1_STATE	DEV_NOT_PRESENT /* Do not alter for MCP750 */
#    define	ATA_DEV2_STATE	DEV_NOT_PRESENT
#    define	ATA_DEV3_STATE	DEV_NOT_PRESENT
#endif	/* INCLUDE_ATA */

/* PCI bus numbers for secondary and subordinate buses */

#define PCI_SECONDARY_BUS       1
#define PCI_SUBORD_BUS          1
#define PCI_MAX_BUS             2       /* Max. number of PCI buses in system */

/* PMC Span (PCI Bridge) configuration parameters */

#ifdef _LTX_
	/* Changed by MAD 6/1/98 */
#define INCLUDE_PMC_SPAN
#else   /* _LTX_ */
#undef	INCLUDE_PMC_SPAN        /* PMC Span support not included by default */
#endif  /* _LTX_ */

/* PMC Span configuration values */

#define	P2P_IO_BASE              0x01060000	/* PCI I/O window */
#define	P2P_IO_SIZE              0x00040000
#define	P2P_PREF_MEM_BASE        0x02000000	/* PCI prefetch mem window */
#define	P2P_PREF_MEM_SIZE        0x01000000
#define	P2P_PREF_HI32_BASE       0x00000000	/* hi 32 bits of address */
#define	P2P_NONPREF_MEM_BASE     0x03000000	/* PCI non-prefech mem window */
#define P2P_NONPREF_MEM_SIZE	 0x01000000
#define P2P_CACHE_LINE_SIZE      8		/* cache line size */
#define P2P_PRIM_LATENCY         0		/* latency */

/* serial parameters */

#undef	NUM_TTY
#define	NUM_TTY			N_SIO_CHANNELS

/*
 * Auxiliary Clock support is an optional feature that is not supported
 * by all BSPs.
 */

#ifdef  INCLUDE_AUXCLK
#ifdef  MCP750
#    define INCLUDE_RAVEN_AUXCLK                /* specify aux clock device */
#else
#    define INCLUDE_Z8536_AUXCLK                /* specify aux clock device */
#endif /* MCP750 */
#endif /* INCLUDE_AUXCLK */

/*
 * Local Memory definitions
 *
 * By default, the available DRAM memory is sized at bootup (LOCAL_MEM_AUTOSIZE
 * is defined).  If auto-sizing is not selected, make certain that
 * LOCAL_MEM_SIZE is set to the actual amount of memory on the board.
 * By default, it is set to the minimum memory configuration: 16 MB.
 * Failure to do so can cause unpredictable system behavior!
 */

#define	LOCAL_MEM_AUTOSIZE			/* undef for fixed size */
#define LOCAL_MEM_LOCAL_ADRS	0x00000000	/* fixed at zero */
#define LOCAL_MEM_SIZE		0x01000000	/* Default: Min memory: 16MB */

#ifdef _LTX_
#define RAM_HIGH_ADRS		0x00500000  	/* RAM address for ROM boot */
#else
#define RAM_HIGH_ADRS		0x00300000  	/* RAM address for ROM boot */
#endif
#define RAM_LOW_ADRS		0x00100000	/* RAM address for kernel */

/* user reserved memory, see sysMemTop() */

#define USER_RESERVED_MEM	(0)	/* number of reserved bytes */

/*
 * The constants ROM_TEXT_ADRS, ROM_SIZE, RAM_LOW_ADRS and RAM_HIGH_ADRS 
 * are defined in config.h, Makefile.
 * All definitions for these constants must be identical.
 */

#undef INCLUDE_MOT_BUG_ROM			/* define this to use */

#ifdef INCLUDE_MOT_BUG_ROM
#   define	ROM_BASE_ADRS	(LOCAL_MEM_SIZE)
#   define	ROM_TEXT_ADRS	ROM_BASE_ADRS
#else
#   define	ROM_BASE_ADRS	0xfff00000	/* base address of ROM */
#   define	ROM_TEXT_ADRS	(ROM_BASE_ADRS + 0x100)
#endif /* INCLUDE_MOT_BUG_ROM */

#define	ROM_SIZE		0x00100000	/* 1MB ROM space */

/* Shared-memory Backplane Network parameters */

/*
 * INCLUDE_SM_NET and INCLUDE_SM_SEQ_ADDR are the shared memory backplane
 * driver and the auto address setup which are defined in configAll.h.
 */

#undef  INCLUDE_SM_NET
#undef  INCLUDE_SM_SEQ_ADDR

/* Include MPIC support by default */

#define	INCLUDE_MPIC
#ifdef MCP750
#  ifndef INCLUDE_MPIC
#    error "MPIC Must Be Defined For MPC750"
#  endif
#endif

/*
 * These defines are used to initialize the External Source
 * Vector/Priority registers in the MPIC.  The following can
 * be defined: interrupt sensitivity, polarity and interrupt priority.
 *
 * Note: by default a 0 into the sense bit(22) will setup for level
 * sensitive, and a 0 into the polarity bit(23) will setup for low
 * polarity.
 *
 * At initialization all external interrupt sources are disabled
 * except for the 8259 input, which is enabled in the MPIC driver.
 *
 * All currently unused interrupt sources are set to a priority of
 * 0, which will not allow them to be enabled.  If any one of these
 * levels is to be used, the priority value must be changed here.
 */
 
#define INIT_EXT_SRC0           ( INT_MASK_BIT | HIGH_POLARITY | LEVEL_SENSE |\
                                  PRIORITY_LVL8 )   /* PIB (8259) */
 
#define INIT_EXT_SRC1           ( INT_MASK_BIT | PRIORITY_LVL0 ) /* Falcon ECC*/
 
#define INIT_EXT_SRC2           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL14 )  /* primary ethernet */
 
#define INIT_EXT_SRC3           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL3 )   /* primary SCSI */
 
#define INIT_EXT_SRC4           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* graphics */

#define INIT_EXT_SRC5           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL10 )  /* Universe LINT0 */
 
#define INIT_EXT_SRC6           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* Universe LINT1 */
 
#define INIT_EXT_SRC7           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* Universe LINT2 */
 
#define INIT_EXT_SRC8           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* Universe LINT3 */
 
#define INIT_EXT_SRC9           ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL7 )   /* PCI PMC1/PMC2 INTA */
 
# define INIT_EXT_SRC10         ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL6 )  /* PCI INTB */
 
# define INIT_EXT_SRC11         ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL5 )   /* PCI INTC */
 
#define INIT_EXT_SRC12          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL4 )   /* PCI PMC1/PMC2 INTD */
 
#define INIT_EXT_SRC13          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* LM/SIG int 0 */
 
#define INIT_EXT_SRC14          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL15 )  /* LM/SIG int 0/mailbox */
 
#define INIT_EXT_SRC15          ( INT_MASK_BIT | LEVEL_SENSE |\
                                  PRIORITY_LVL0 )   /* NOT USED */
#ifdef MCP750

/* 
 * The following NETIF... macros augment the NETIF table defined in
 * "usrNetwork.c".  The NETIF table entry defined here will be compiled
 * at the beginning of the table and thus be found first prior to the
 * "dcattach()" call.  Instead of calling "dcattach()" directly, the
 * function "sysDynDcAttach()" is called which in turn calls "dcattach()"
 * with a DYNAMICALLY determined CPU based I/O address, rather than
 * the statically compiled address IO_ADRS_DC.
 */
 
#define NETIF_USR_DECL  IMPORT STATUS sysDynDcAttach(); \
                        IMPORT STATUS dcattach();
#define NETIF_USR_ENTRIES \
    { "dc", sysDynDcAttach, (char*)IO_ADRS_DC, INT_VEC_DC, INT_LVL_DC, \
      DC_POOL_ADRS, DC_POOL_SIZE, DC_DATA_WIDTH, DC_RAM_PCI_ADRS, \
      DC_MODE },
#endif

#include "mv2600.h"


#ifdef __cplusplus
}
#endif

#if defined(PRJ_BUILD)
#include "prjParams.h"
#endif
#endif	/* INCconfigh */

