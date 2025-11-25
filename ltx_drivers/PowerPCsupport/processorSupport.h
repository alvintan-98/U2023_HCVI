/*
 *  processorSupport.h - support for processor boards used by VxWorks TMs
 *
 *  Copyright 1997, 2001 LTX Corporation
 *
 *  Revision history:
 *    04-07-26  pk                  - complete changes to PCI device map for PRPMC800
 *    04-03-11  tyf  SPR 84538      - Added PrPMC800 for PPS TM.
 *    01-07-09  pssm SPR LTXun16424 - changed PPMC750 memory map
 *    01-01-12  pssm SPR LTXun14139 - created
 */
#ifndef _PROCESSOR_SUPPORT_H_
#define _PROCESSOR_SUPPORT_H_

/*
    Supported processor boards: MVME1603, PPMC750
                                ========  =======
 */

#if 0 /* change to #if 1 to turn on trace messages in cbusInterface.c for PCI map debugging */
    /* PCI debugging... */
    #define DEBUG_PCI(args)    args
    #define DEBUG_PCI_TRUE     
#else
    #define DEBUG_PCI(args)    /* args */
#endif

enum _processor_board_
{
  PB_INVALID = 0,     /* 0 is an invalid processor */
  PB_MVME1603,        /* PowerPC 603 processor */
  PB_PPMC750,         /* PowerPC 750 processor */
  PB_PRPMC800,        /* PowerPC PrPMC800 SBC (750 or 7400 uP - PPC604 family) */  
  
  /* ------------------------------------------------ */
  PB_NUMBER_OF_BOARDS /* !! must be the last entry !! */
};

extern unsigned long _cpu2cbus16;
extern unsigned long _cpu2cbus32;
extern unsigned long _cbus2cpu;
extern unsigned long _processorBoard;

/*
-------------------------------------------------------------------------------------------------------------
  CPU address -> (host/PCI bridge) -> PCI address -> (PCI/QBus bridge) -> QBus address
   -----------                         -----------                         ------------
   CPU2PCI_START + X                   PCI_START_FROM_CPU + X              ? (not all addresses are mapped)
   CPU2PCI_START + 0x00XXXXXX          PCI_START_FROM_CPU + 0x00XXXXXX     ** not mapped **
   CBUS_BASE16                         PCI_START_FROM_CPU +                QBUS_BASE16
                                       + (CBUS_BASE16 - CPU2PCI_START)
   CBUS_BASE32                         PCI_START_FROM_CPU +                QBUS_BASE32
                                       + (CBUS_BASE32 - CPU2PCI_START)
-------------------------------------------------------------------------------------------------------------
   QBus address -> (QBus/PCI bridge) -> PCI address -> (PCI/host bridge) -> CPU address
   ------------                         -----------                         -----------
   QBUS2CPU_START                       PCI_START_FROM_QSPAN                0
   QBUS2PCI_START + X                   PCI_START_FROM_QSPAN +              CPU_START_FROM_PCI +
                                        + (X % PCI_SPACE_SIZE_FROM_QSPAN)   + (X % PCI_SPACE_SIZE_FROM_QSPAN)
   
   Note: QBus == bus connected to QSpan and used to interface to CBus. Since no mapping exists
         between QBus and CBus, all addresses generated in the QBus are duplicated in the CBus.
         (for addressing purposes, CBus == QBus)
-------------------------------------------------------------------------------------------------------------
 */

#if defined (MV1600) /* MVME1603 board */
  
  #include "mv1600.h"
  
  /* identify processor board */
  #define PROCESSOR_BOARD PB_MVME1603 /* identify processor board */
  #define DRIVER_SIGNATURE 0x0        /* driver unique signature (0000b) */
  
  /* CPU -> PCI mapping */
  #define CPU2PCI_START      (0xC0000000) /* start address of PCI mapping (CPU view) */
  #define PCI_START_FROM_CPU (0x00000000) /* CPU2PCI_START is mapped into PCI_START_FROM_CPU address (PCI view) */
  
  /* PCI <- QBus mapping */
  #define QBUS2PCI_START           (0x80000000) /* start address of PCI mapping (QBus view) */
  #define PCI_START_FROM_QBUS      (0x80000000) /* QBUS2PCI_START is mapped into PCI_START_FROM_QBUS address (PCI view) */
  #define PCI_SPACE_SIZE_FROM_QBUS (0x80000000) /* address range mapped into PCI space */
  
  /* CPU <- PCI mapping */
  #define PCI2CPU_START      (0x80000000) /* start address of CPU mapping (PCI view) */
  #define CPU_START_FROM_PCI (0x00000000) /* PCI2CPU_START is mapped into CPU_START_FROM_PCI (CPU view) */
  
  /* CPU <- QBus mapping */
  #define QBUS2CPU_START (QBUS2PCI_START) /* 32 bits bus address to access CPU memory starting at 0x00000000 (QBus address) */
  
  /* CPU addresses */
  #define LEGACY_MEMORY_IO_BASE_ADDRESS (0x80000000) /* area assigned to memory io with legacy isa addresses */
  #define QSPAN_BASE_ADDR               (0xFEFFF000) /* area of 4k bytes in length for QSpan use */
  #define CBUS_BASE16                   (0xC1000000) /* area of 16M bytes in length for CBus 16 bits use */
  #define CBUS_BASE16_SIZE              (0x01000000) /* 16M bytes (24 bits address space) */
  #define CBUS_BASE32                   (0xC2000000) /* area of 16M bytes in length for CBus 32 bits use */
  #define CBUS_BASE32_SIZE              (0x01000000) /* 16M bytes (24 bits address space) */
  
  /* QBus addresses */
  #define QBUS_BASE16 (0x00000000) /* 16 bits data area addressed at 0x00XXXXXX (CBus address) */
  #define QBUS_BASE32 (0x01000000) /* 32 bits data area addressed at 0x01XXXXXX (CBus address) */
  
  /* RAM disk */
  #define RAMDRIVE_SIZE 0x5C0000 /* virtual drive space do load driver */

#elif defined (PPMC750) /* PPMC750 board */
  
  #include "ppmc750.h"
  #define QSPANII_TYPE
  
  /* identify processor board */
  #define PROCESSOR_BOARD PB_PPMC750 /* identify processor board */
  #define DRIVER_SIGNATURE 0x1       /* driver unique signature (0001b) */
  
  /* CPU -> PCI mapping */
  #define CPU2PCI_START      (0xC0000000) /* start address of PCI mapping (CPU view) */
  #define PCI_START_FROM_CPU (0x00000000) /* CPU2PCI_START is mapped into PCI_START_FROM_CPU address (PCI view) */
  
  /* PCI <- QBus mapping */
  #define QBUS2PCI_START           (0x80000000) /* start address of PCI mapping (QBus view) */
  #define PCI_START_FROM_QBUS      (0x80000000) /* QBUS2PCI_START is mapped into PCI_START_FROM_QBUS address (PCI view) */
  #define PCI_SPACE_SIZE_FROM_QBUS (0x80000000) /* address range mapped into PCI space */
  
  /* CPU <- PCI mapping */
  #define PCI2CPU_START      (0x80000000) /* start address of CPU mapping (PCI view) */
  #define CPU_START_FROM_PCI (0x00000000) /* PCI2CPU_START is mapped into CPU_START_FROM_PCI (CPU view) */
  
  /* CPU <- QBus mapping */
  #define QBUS2CPU_START (QBUS2PCI_START) /* 32 bits bus address to access CPU memory starting at 0x00000000 (QBus address) */

  /* CPU addresses */
  #define LEGACY_MEMORY_IO_BASE_ADDRESS (0x80000000) /* area assigned to memory io with legacy isa addresses */
  #define QSPAN_BASE_ADDR               (0xC0FFF000) /* area of 4k bytes in length for QSpan use */
  #define CBUS_BASE16                   (0xC1000000) /* area of 16M bytes in length for CBus 16 bits use */
  #define CBUS_BASE16_SIZE              (0x01000000) /* 16M bytes (24 bits address space) */
  #define CBUS_BASE32                   (0xC2000000) /* area of 32M bytes in length for CBus 32 bits use */
  #define CBUS_BASE32_SIZE              (0x02000000) /* 32M bytes (25 bits address space) */

  /* QBus addresses */
  #define QBUS_BASE16 (0x00000000) /* 16 bits data area addressed at 0x00XXXXXX (CBus address) */
  #define QBUS_BASE32 (0x02000000) /* 32 bits data area addressed at 0x02XXXXXX (CBus address) */
  
  /* RAM disk */
  #define RAMDRIVE_SIZE 0x800000 /* virtual drive space do load driver */

#elif defined (PRPMC800) /* PrPMC800 board */
  
  #include "prpmc800.h"  /* file from '/vobs/ltx_drivers/VxWorks/ppc603/target/prpmc800.ppcTMs' ... */
  #define QSPANII_TYPE
  
  /* identify processor board */
  #define PROCESSOR_BOARD PB_PRPMC800     /* identify processor board */
  #define DRIVER_SIGNATURE 0x2            /* driver unique signature  */
  
  /* CPU -> PCI mapping */
  #define CPU2PCI_START      (0x40000000) /* PCI_MSTR_MEMIO_BUS - (0x40000000) start address of PCI mapping (CPU view) */
  #define PCI_START_FROM_CPU (0x40000000) /* CPU2PCI_START is mapped into PCI_START_FROM_CPU address (PCI view) */
  
  /* PCI <- QBus mapping */
  #define QBUS2PCI_START           (0x80000000) /* start address of PCI mapping (QBus view) */
  #define PCI_START_FROM_QBUS      (0x44000000) /* QBUS2PCI_START is mapped into PCI_START_FROM_QBUS address (PCI view) */
  #define PCI_SPACE_SIZE_FROM_QBUS (0x80000000) /* address range mapped into PCI space */
  
  /* CPU <- PCI mapping */
  #define PCI2CPU_START      (0x44000000) /* start address of CPU mapping (PCI view) */
  #define CPU_START_FROM_PCI (0x00000000) /* PCI2CPU_START is mapped into CPU_START_FROM_PCI (CPU view) */
  
  /* CPU <- QBus mapping */
  #define QBUS2CPU_START (QBUS2PCI_START) /* 32 bits bus address to access CPU memory starting at 0x00000000 (QBus address) */

  /* CPU addresses */
  #define LEGACY_MEMORY_IO_BASE_ADDRESS ISA_MSTR_IO_LOCAL /* (0xFD000000) area assigned to memory io with legacy isa addresses */
  
  #define QSPAN_BASE_ADDR               (0x40FFF000) /* area of 4k bytes in length for QSpan use */

  #define CBUS_BASE16                   (0x41000000) /* area of 16M bytes in length for CBus 16 bits use */
  #define CBUS_BASE16_SIZE              (0x01000000) /* 16M bytes (24 bits address space) */
  
  #define CBUS_BASE32                   (0x42000000) /* area of 32M bytes in length for CBus 32 bits use */
  #define CBUS_BASE32_SIZE              (0x02000000) /* 32M bytes (25 bits address space) */

  /* QBus addresses */
  #define QBUS_BASE16 (0x00000000) /* 16 bits data area addressed at 0x00XXXXXX (CBus address) */
  #define QBUS_BASE32 (0x02000000) /* 32 bits data area addressed at 0x02XXXXXX (CBus address) */
  
  /* RAM disk */
  #define RAMDRIVE_SIZE 0x800000 /* virtual drive space do load driver */

#else
  
  #error Using an unknown BSP!

#endif

#define DRIVER_SIGNATURE_MASK (0x0000000F) /* if more than 8 processor boards are used, this mask MUST increase and the new
                                              signatures must END with the following binary pattern to keep compatibility: (1XXXb) */
#endif /* _PROCESSOR_SUPPORT_H_ */

