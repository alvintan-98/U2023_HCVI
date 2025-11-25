#ifndef TPA_MEMORY_H
#define TPA_MEMORY_H
/*********************************************************************
 	tpa_memory.h	- contain only the memory location constants
			  for the TPA.
	!!! WARNING !!! do not add anything into this file that is
	unrelated to tpa memory, and only add constants !!! 
	THIS FILE IS ALSO USED TO COMPILE ASSEMBLY SO KEEP THE C STUFF
			>> 	O U T	   <<<
*********************************************************************/
#define EV_START_IO_AREA		0x00280000		/* start of server I/O area */ 

#ifdef PHASE_TPA

#define EV_A16_SPACE			0xFFFF0000	/* start of the A16 VME address space */
#define EV_A24_SPACE			0xCF000000	/* start of the A24 VME address space */

#define EV_TPA_MEM_SIZE			0x02000000	/* size of TPA memory */
#define EV_BOARD_RESERVED_SIZE		0x00080000	/* used by boot prom and monitor */
#define EV_BOOT_IO_START		(0x00058000)	/* start of boot prom's I/O with outside */
#define EV_BOOT_DOWNLOAD		0x00060000	/* start of boot prom's download area */
#define EV_FLASH_MEMORY			0xFF800000	/* Start of flash memory */
#define EV_BP_FLASH_MEMORY		0xFF880000	/* start of bootprom in flash memory */
#define START_MALLOC_PTR		0x00500000	/* starting location of the heap */
#define START_STACK_PTR			EV_TPA_MEM_SIZE	/* starting location of the stack */
#define EV_PROTECTED_SIZE		(EV_TPA_MEM_SIZE - START_MALLOC_PTR)	/* protected DRAM area */
#define EV_BOARD_RESERVED_SIZE		0x00080000	/* used by boot prom and monitor */
#define EV_START_SERVER_TEXT          EV_BOARD_RESERVED_SIZE  /* start of server code */
#define EV_SERVER_SIZE			(EV_START_IO_AREA - EV_START_SERVER_TEXT) /* size of the server area */



#else /* PHASE_TPA */

#define EV_A16_SPACE			0xCFFF0000	/* start of the A16 VME address space */
#define EV_A24_SPACE			0xCF000000	/* start of the A24 VME address space */

#define EV_TPA_MEM_SIZE			0x01000000	/* size of TPA memory */
#define EV_TPA_PROM_SIZE		0x00080000	/* size of the EPROM */

#ifdef FORCE


#define START_MALLOC_PTR		0x00300000	/* starting location of the heap */
#define START_STACK_PTR			EV_TPA_MEM_SIZE	/* starting location of the stack */
#define EV_PROTECTED_SIZE		(EV_TPA_MEM_SIZE - START_MALLOC_PTR)	/* protected DRAM area */
#define EV_BOARD_RESERVED_SIZE		0x00080000	/* used by boot prom and monitor */
#define EV_BOOT_IO_START		(0x00058000)	/* start of boot prom's I/O with outside */


/************************************************************************************************/
/* NOTE: to change the following, the makefile flags for y.text and y.data must also be changed */
/************************************************************************************************/
#ifdef PROM_ONLY
#define EV_START_BOOT_TEXT		0xff040000	/* start of boot prom text */

#else
#define EV_START_BOOT_TEXT		0x00060000	/* start of boot prom text */
#endif
#define EV_START_BOOT_DATA		0x00070000	/* start of boot prom data */
#define EV_START_BOOT_PAGE		0x00078000	/* start of boot prom page table */

#define	EV_BOOT_IO_SIZE			(EV_START_BOOT_TEXT - EV_BOARD_IO_START) /* size of the BOOT I/O */


/************************************************************************************************/
/* Server specific stuff.                                                                       */
/************************************************************************************************/

#define EV_START_SERVER_TEXT          EV_BOARD_RESERVED_SIZE  /* start of server code */
#define EV_SERVER_SIZE			(EV_START_IO_AREA - EV_START_SERVER_TEXT) /* size of the server area */


#define EV_IO_SIZE			(EV_TPA_MEM_SIZE - 	/* RAM available for DUAL port I/O */ \
					EV_PROTECTED_SIZE - 	/* for a server */ \
					EV_SERVER_SIZE - \
					EV_BOARD_RESERVED_SIZE)
#ifdef TPA

#define SBRK_MAGIC_MARK		0xC3C35A5A	/* bit pattern to mark the end of sbrk */

#ifdef TPA_BOOT_PROM

#define DO_CALL_MARK		0x53544341	/* bit patter to mark the start of new stack */

#define PROM_START		0xFF000000	/* address of the PROM */
#define VECTOR_BASE		0x00000000	/* base address of the interrupt vectors */
#define DUSCC_ADDR		0xFF800000	/* address of the MC68562 */
#define MC68230_ADDR		0xFF840000	/* address of PI/T */
#define SRAM_ADDR		0xFF880000	/* SRAM starting address */
#define MC68155_ADDR		0xFF8C0000	/* address of interrupt handler */
#define FORCE_STAT_REG_ADDR	0xFF940000	/* address of FORCE's status register */
#define FORCE_CNTR_REG_ADDR	0xFF900000	/* address of FORCE's control register */
#define FMB_0_ADDR		0xFF980003	/* address of FORCE's FMB 0 */
#define FMB_1_ADDR		0xFF9C0003	/* address of FORCE's FMB 1 */

#define	DUSCC         	((duscc_reg *)	DUSCC_ADDR)   	/* MC68562 DUSCC */
#define MC68230		((mc68230_reg *) MC68230_ADDR)	/* PI/T */
#define SRAM		((sram_t *)	SRAM_ADDR)	/* SRAM starting address */
#define MC68155		((mc68155_reg *)MC68155_ADDR)	/* interrupt handler */
#define FORCE_STAT_REG	((signed int *) 	FORCE_STAT_REG_ADDR)	/* FORCE's status register */
#define FORCE_CNTR_REG	((signed int *)	FORCE_CNTR_REG_ADDR)	/* FORCE's control register */
#define FMB_0		((char *)	FMB_0_ADDR)	/* FORCE's FMB 0 */
#define FMB_1		((char *)	FMB_1_ADDR)	/* FORCE's FMB 1 */

#endif

#endif	/* TPA */


#elif defined TADPOLE


#endif /* board type */

#endif /* PHASE_TPA */

#endif /* TPA_MEMORY */
