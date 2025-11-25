/*
 *--------------------------------------------------------------------------
 *
 *	****  Copyright (c) 1993 SKY Computers, Inc.    ****
 *	****  27 Industrial Ave., Chelmsford, MA 01824  ****
 >++
 *
 *   File: BLTstruct.h
 *
 *   Calling Sequence:  None, this is an include file only
 *
 *   Function: 
 *	To define the commonly used structures and data typesfor the Warrior.
 *
 *   Implementation Details:
 *	1.  Contains all structure definitions that are used on the Warrior-III
 *	2.  Contains symbolic names and constants used in relation to the
 *	    defined structures.
 *
 *   Restrictions: 
 *	None.
 *
 >**
 *   Revision Information:
 *	Date	   By	Base Rev	Changes Made....
 *	04/10/90   bc	00.00		Created this file.
 *      11/15/90   bbs                  Added DMA_BLOCK structure
 *	12/01/90   bwj  0.30            Purged comments, aligned adttdata.
 *	03/13/91   bbs  3.00            Changed BOLTCONFIG for stand-alone
 *					loader.
 *      04/05/91   bc   3.00            changed pad in BLTCONFIG from 44 to 11
 *      04/10/91   bbs  3.00            Added flag to SPIN_I860
 *      07/03/91   bc   3.1             Added VBUS defines
 *      09/16/91   bc   4.1             changed accumlbdpp in SPGLOBAL struct
 *                                      and added accumusep in same.
 *      09/24/93   bwj  4.2             Added comments for VME Burst mode.
 *
 >--
 *--------------------------------------------------------------------------
 *
 *  The following is for reference:
 *	AP - Array Processor
 *	CB - Command Block
 *	MCB - Math Command Block
 *	SP - System Processor
 *----------------------------------------------------------------------------
 */
#ifndef BLTSTRUCT_H
#define BLTSTRUCT_H

/*----------------------------------------------------------------------------
 * SP Opcode
 *
 *  SPCBOP - structure that allows access to the # vectors and function using
 *	     bitfields.
 *  SPOPCODE - union that allows access to the opcode as bit fields or as
 *	     one 32-bit quantity (for reads and writes).
 *
 *	bit #:  31...............15..............0
 *----------------------------------------------------------------------------
 */
#ifdef BITPACKLR
typedef struct
    {
    H32 unused : 12;	    /* bit 31 - 20 */
    H32	nvec   : 4;	    /* bit 19 - 16 */
    H32 func   : 16;	    /* bit 15 -  0 */
    } SPCBOP;
#else
#ifdef BITPACKRL
typedef struct
    {
    H32 func   : 16;	    /* bit 31 - 16 */
    H32	nvec   : 4;	    /* bit 15 - 12 */
    H32 unused : 12;	    /* bit 11 -  0 */
    } SPCBOP;
#endif
#endif

typedef union /* no endian issue; this union is not used in code */
    {
    SPCBOP  opfields;	    /* access individual fields that make up opcode */
    H32	    op32;	    /* access entire opcode as a 32-bit quantity */
    } SPOPCODE;

/*
 * DMA and I/O Indicator and information
 *
 *  VECINFO - structure that gives access to information about individual
 *	    vectors. Upper nibble indicates I/O and lower indicates DMA data
 *	    type.  See defines below.
 *  SPDMAIO - union that allows access to DMA I/O info for individual vectors
 *	    or as an entire 32-bit quantity (for reads and writes).
 *
 *	bit #:  31...............15..............0
 */
#ifdef BITPACKLR
typedef struct
    {
    H32 vec4 : 8;	    /* bit 31 - 24 */
    H32 vec3 : 8;	    /* bit 23 - 16 */
    H32 vec2 : 8;	    /* bit 15 -  8 */
    H32 vec1 : 8;	    /* bit  7 -  0 */
    } VECINFO;

#else
#ifdef BITPACKRL
typedef struct
    {
    H32 vec1 : 8;	    /* bit 31 - 24 */
    H32 vec2 : 8;	    /* bit 23 - 16 */
    H32 vec3 : 8;	    /* bit 15 -  8 */
    H32 vec4 : 8;	    /* bit  7 -  0 */
    } VECINFO;

#endif
#endif

typedef union /* no endian issue; this union is not used in code */
    {
    VECINFO vecs;	    /* access individual vector info */
    H32	    dmaio;	    /* access all vector info */
    } SPDMAIO;

/*
 * DMA_BLOCK information for block mode transfers.
 * Each block to be transfered has its own DMA_BLOCK
 * created by setup_dma.
 */
typedef struct
    {
    H32    vme_physical;    /* VME physical address for this block */
    H32    i960_physical;   /* i960 physical address for this block */
    W_LONG block_size;      /* Number of bytes in this block */
    } DMA_BLOCK;

/*
 * The following structure is used as an overlay on the SPCB structure to
 * facilitate access to individual vector information.  The order of the 
 * 3 elements of this structure MUST be the same as the corresponging elements
 * in SPCB for each vector grouping.
 */
typedef struct
    {
    DATAPTR	vecp;	    /* pointer to vector (host virtual addr) */
    W_LONG	elem;	    /* number of elements */
    W_LONG	inc;	    /* increment */
    } VECDESC;

/*----------------------------------------------------------------------------
 * SP Command Block 
 *	This structure makes up the Command Queue. 
 *	The size of this structure must be 16 32-bit words.
 *----------------------------------------------------------------------------
 */
typedef struct
    {
    SPOPCODE	opcode;	    /* Warrior-III SP opcode */
    SPDMAIO	dmainfo;    /* DMA and I/O info */
    VECDESC	vec1;	    /* Vector 1 descriptor info */
    VECDESC	vec2;	    /* Vector 2 descriptor info */
    VECDESC	vec3;	    /* Vector 3 descriptor info */
    VECDESC	vec4;	    /* Vector 4 descriptor info */
    W_LONG	unused1;    /* not used */
    W_LONG	unused2;    /* not used */
    } SPCB;

/*----------------------------------------------------------------------------
 * AP Command Block 
 *	This structure makes up the commands that are entered into the
 *	AP Math Queue.
 *	The size of this structure must be 16 32-bit words.
 *----------------------------------------------------------------------------
 */
typedef struct
    {
    SPOPCODE	 opcode;    /* Warrior-III opcode */
    W_ULONG	 cbstat;    /* command block status */
    LBD		*lbdp[4];   /* pointer to LBD, AP virt addr */
    LBD		*lbdsp[4];  /* pointer to LBD, SP phys addr */
    W_LONG	 unused1;   /* not used */
    W_LONG	 unused2;   /* not used */
    W_LONG	 unused3;   /* not used */
    W_LONG	 unused4;   /* not used */
    W_LONG	 unused5;   /* not used */
    W_LONG	 unused6;   /* not used */
    } APCB;

/*----------------------------------------------------------------------------
 * AP Call
 *	This structure makes up the entries in the dispatch table
 *	for the vector processing routines.
 *	The structure contains the address of the vector routine
 *	and the address of the wrapper routine which calls it.
 *----------------------------------------------------------------------------
 */
typedef struct
    {
    CODEPTR AP_routine;
    CODEPTR AP_wrapper;
    } AP_CALL;

/*
 *  The following structure is used to store the address of the various
 *  globals used by the SPmonitor code.  They must be accessible to the host
 *  for debug purposes therefore the addresses stored here are Host Virtual
 *  addresses.  Note that the BOLTCONFIG structure maintains a pointer to 
 *  this structure, therefore a pointer to it will be maintained for each of
 *  the 3 processors.
 */
typedef struct
    {
    /*
     * The following pointers point to data specific to the SP monitor
     * code on board the Warrior.
     */
    LISTHEAD	 *dmalistp;	/* ptr to DMA list header in SP code */
    LISTHEAD	 *rdylistp;	/* ptr to RDY list header in SP code */
    LISTHEAD	 *lbdlistp;	/* ptr to LBD list header in SP code */
    APCB	**apmqinpp;	/* ptr to APMQinp global in SP code */
    APCB	**apmqdonepp;	/* ptr to APMQdonep global in SP code */
    APCB	**apmqrdypp;	/* ptr to APMQrdyp global in SP code */
    W_ULONG	 *apmqcountp;	/* ptr to APMQcount global in SP code */
    SPCB	**spcqcurpp;	/* ptr to SPCQcurp global in SP code */
    W_ULONG	 *lbsmavailp;	/* ptr to LBsmavail global in SP code */
    W_ULONG	 *lblgavailp;	/* ptr to LBlgavail global in SP code */
    DATAPTR	 *lbsmfreep;	/* ptr to LBsmfree array in SP code */
    DATAPTR	 *lblgfreep;	/* ptr to LBlgfree array in SP code */
    DATAPTR	 *accumpp;	/* ptr to array of accumulator ptrs */
    W_ULONG      *accumusep;    /* ptr to array of use counts for accums */
    W_ULONG	 *accmagicp;	/* ptr to ACCmagic global in SP code */
    W_ULONG	  unused1;	/* pad value */
    } SPGLOBAL;

/*----------------------------------------------------------------------------
 *
 *  Structure that contains all configuration info for the SKYBolt
 *  As of release 3.00 all the address (except where noted) in 
 *  BOLTCONFIG are i960 physical addresses (offsets from the start 
 *  of BOLT memory).
 *  
 *
 *----------------------------------------------------------------------------
 */
typedef struct
    {
    W_TEXT    version[128];	/* safety string */
    W_ULONG   bltstartmem;	/* addr of start of bolt mem */
    W_LONG    bltmemsize;	/* size of bolt memory in bytes */
    LBD      *lbdstrtp;		/* starting address of LBD area */
    W_ULONG   lbdsize;		/* size of LBD area */
    DATAPTR   smlbstrtp;	/* starting address of small LB area */
    W_ULONG   smlbsize;		/* size of small LB area */
    DATAPTR   lglbstrtp;	/* starting address of large LB area */
    W_ULONG   lglbsize;		/* size of large LB area */
    SPCB     *spcqstrtp;	/* starting address of SP Command Queue */
    W_ULONG   spcqsize;		/* size of SP Command Queue */
    APCB     *apmqstrtp;	/* starting address of AP Math Queue */
    APCB     *v_apmqstrtp;	/* i860 virtual address of AP Math Queue */
    W_ULONG   apmqsize;		/* size of AP Math Queue */
    DATAPTR   accp;		/* starting address of accumulator area */
    W_ULONG   accnum;		/* number of accumulators */
    W_ULONG   accsize;		/* size of the accumulator area */
    DATAPTR   skystrtp;		/* starting address of SKYWAR data struct */
    DATAPTR   skyendp;		/* ending address of SKYWAR data struct */
    W_ULONG   skysize;		/* size of SKYWAR data structure */
    SPGLOBAL *spglobsp;		/* ptr struct for SP globals */
    W_ULONG   commbuffoff;	/* offset to comm buff area from bltmemstart */

    W_ULONG   lbdcnt;           /* number of buffer descriptors */
    W_ULONG   smlbcnt;          /* number of small buffers */
    W_ULONG   lglbcnt;          /* number of large buffers */
    W_ULONG   spcqentries;      /* number of command queue entries */
    W_ULONG   apmqentries;      /* number of AP math queue entries */
    W_ULONG   pad[7];		/* Structure padded */
    } BOLTCONFIG;

/*
 * This is the memory configuration map for the user data area on the SKYBOLT
 * for the Warrior-3 configuration.
 * The first element in the structure is a version string.  This memmap area
 * comes immediatly after the accumulator area in memory and it is conceivable
 * that the user might set up his prgram using accumulators such that they
 * may cross over into our memory map area.  A good indicator of that is to
 * see if you can still read the contents of the version string.  This will be 
 * printed as part of the debug information that can be obtained by enableing
 * the WAR_QDUMP bit with a call to vdebug.
 */
typedef struct
    {
    W_TEXT     version[128];	/* safety string */
    BOLTCONFIG hostv;		/* for host virtual addresses */
    BOLTCONFIG spp;		/* for SP physical addresses */
    BOLTCONFIG apv;		/* for AP virtual addresses */
    } BLTMEMMAP;

/*----------------------------------------------------------------------------
 *
 * Symbolic names and constants used for the various fields in the above
 * defined structures.
 *
 *----------------------------------------------------------------------------
 */

/* 
 * Defines used to specify which bus to use for DMA transfers
 */
#define VBUS_VME 0
#define VBUS_VSB 1

/*
 *  Define struct to contain VME/VSB DMA information which gets initialized
 *  by SPdmaconfig.
 *  This information may be changed via the host VDMA function.
 *     bus    Select which bus is used, VME or VSB.          default = VME
 *     mode   DMA transfer mode, single items (bus arbitrate each cycle),
 *            Block mode, single items burst mode (do not arbitrate each
 *            cycle, VME only).                              default = single
 */
W_typedef struct dmainfo
    {
    W_ULONG bus;           /* 0=VBUS_VME, 1=VBUS_VSB */
    W_ULONG mode;          /* 0=single item mode, 1=block mode, 2=burst */
    } DMA_INFO;

#define DMA_SINGLE_MODE  0x00     /* VME/VSB single mode transfers, default */
#define DMA_BLOCK_MODE   0x01     /* VME_VSB block mode */
#define DMA_BURST_MODE   0x02     /* VME burst mode */

#define DMA_BLKENA  0x080    /* mask to get the block enable bit for vdma */
#define DMA_BSTENA  0x100    /* mask to get the burst enable bit for vdma */

/*
 * DMA Data types - used to set up elements of VECINFO structure combined 
 *	with DMA I/O indicator.  Lower nibble of each field in VECINFO.
 *	These defines can be used as an index into DMAdatsize array to get 
 *	the number of bytes for a sparticular size, useful for calculating
 *	the size of a vector in bytes (see BLTglobals.c)
 */
#define DMABITS 0x0f	    /* bit fields for DMA info */
#define	DMA8	0x01	    /* 8 bit - byte */
#define DMA16	0x02	    /* 16 bit - integer */
#define DMA32	0x03	    /* 32 bit - long, real single precision */
#define DMA64	0x04	    /* 64 bit - complex, real double precision */
#define DMA128	0x05	    /* 128 bit - complex double precision */

/*
 *  The following are the sizes of each corresponding transfer defined
 *  above.  The DMAx transfer number is used as an index into DMAdatsize
 *  array (BLTglobals.c) to obtain the corresponding size defined here.
 */
#define SZDMA8	 1	    /* number of bytes for 8-bit transfer */
#define SZDMA16	 2	    /* number of bytes for 16-bit transfer */
#define SZDMA32  4	    /* number of bytes for 32-bit transfer */
#define SZDMA64  8	    /* number of bytes for 64-bit transfer */
#define SZDMA128 16	    /* number of bytes for 128-bit transfer */

/*
 * Vector I/O indicator - used to set up elements of VECINFO structure combined
 *	with DMA Data types.  Upper nibble of each field in VECINFO.
 */
#define DMADIR	0xf0	    /* to get to the bit fields */
#define VECIN	0x10	    /* Vector contains input data */
#define VECOUT	0x20	    /* Vector is for output data */
#define VECSCRATCH 0x30	    /* Allocate a scratch vector */

/*
 *  Macros to get individual nibbles of the dmainfo element of the SPCB
 *  structure.
 */
#define VECDMASZ(vdmaio)    ((vdmaio) & 0x0F)
#define VECIOSCR(vdmaio)    (((vdmaio) & 0xF0) >> 4)

/*
 * AP CB Status - used in the APCBOP struct to indicate the status of
 *	that Command Block. Bit field 3-0 in APCBOP.
 */
#define APCBFREE    0x1	    /* Command Block is free */
#define APCBWAIT    0x2	    /* Waiting for SP to finish init of CB */
#define APCBNEW	    0x3	    /* New Command Block from SP */
#define APCBDONE    0x4	    /* AP done processing Command Block */

#define APMQMAX    64	    /* (256) max number of commands allowed in APMQ */
#define SPCQMAX    64	    /* (256) max number of commands allowed in SPCQ */

#define SPIN_I860  0xdead   /* Flag for i960->i860 control */

#endif	    /* end of ifndef BLTSTRUCT_H */

/*-------------------------- End of Module ---------------------------------*/

