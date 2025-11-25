/*
 *--------------------------------------------------------------------------
 *
 *	****  Copyright (c) 1991 SKY Computers, Inc.    ****
 *	****  27 Industrial Ave., Chelmsford, MA 01824  ****
 >++
 *
 *   FILE: BLTlocbuf.h
 *
 *   Calling Sequence:  None, this is an include file only
 *
 *   Function: 
 *	To define the commonly used structures and data types for the Warrior.
 *
 *   Implementation Details:
 *	1.  Contains structure definitions for Locate Buffer Headers
 *	2.  Contains symbolic names and constants used in relation to the
 *	    defined structures.
 *
 *   Restrictions: 
 *	None.
 *
 >**
 *   Revision Information:
 *	Date	   By	Base Rev	Changes Made....
 *  12/13/93    rjn             Changed size of accumulators LBLGSIZE to 800000 bytes
 *                                              (200k floats)
 *  12/08/93    rjn             Changed size of accumulators LBLGSIZE to 786432 bytes
 *	02/02/91   bwj  2.00            Module rewrite.
 *      06/26/91   bc   3.1             removed use of bitfields via LBDFLAGS
 *                                      union. Use LBFLAGS struct to determine
 *                                      bit layout of flags in LBD struct
 *      09/16/91   bc   4.1             added accum to LBD struct
 >--
 *---------------------------------------------------------------------------
 */

#ifndef BLTLOCBUF_H
#define BLTLOCBUF_H

/*---------------------------------------------------------------------------
 *
 * LBD Flags
 *  LBFLAGS - Structure that allow access to individual flag bits
 *  LBDFLAGS - union that allows access to individual bit fields or as one
 *	    32-bit quantity.
 *
 *	bit #:  31...............15..............0
 *
 *---------------------------------------------------------------------------
 */
#define BITPACKLR

#ifdef BITPACKLR
typedef struct
    {
    H32 spare31 : 4;	/* bit 31 - 28 unused */
    H32 spare27 : 4;	/* bit 27 - 24 unused */
    H32 spare23 : 4;	/* bit 23 - 20 unused */
    H32 dmastat : 4;	/* bit 19 - 16 waiting for DMA or DMA complete */
    H32 spare13 : 4;	/* bit 15 - 12 unused */
    H32 vectype : 4;	/* bit 11 -  8 input/output vector or scratch area */
    H32 bysize  : 4;    /* bit  7 -  4 data byte size */
    H32 iotype  : 4;	/* bit  3 -  0 input/output type, same as dmaio */
    } LBFLAGS;
#endif

#ifdef BITPACKRL
typedef struct
    {
    H32 iotype  : 4;	/* bit  3 -  0 input/output type, same as dmaio */
    H32 bysize  : 4;    /* bit  7 -  4 data byte size */
    H32 vectype : 4;	/* bit 11 -  8 input/output vector or scratch area */
    H32 spare13 : 4;	/* bit 15 - 12 unused */
    H32 dmastat : 4;	/* bit 19 - 16 waiting for DMA or DMA complete */
    H32 spare23 : 4;	/* bit 23 - 20 unused */
    H32 spare27 : 4;	/* bit 27 - 24 unused */
    H32 spare31 : 4;	/* bit 31 - 28 unused */
    } LBFLAGS;
#endif

/*
 *  LBDFLAGS Flag values              bit field
 */
#define IOINPUT  0x0001		    /* these must match VECIN, */
#define IOOUTPUT 0x0002		    /* and VECOUT for damio */
#define IOTYPE   0x000f

			    /* flags.vectype values */
#define LBSMALL  0x00100	    /* Small LB */
#define LBLARGE  0x00200	    /* Large LB */
#define LBSKYWAR 0x00300	    /* data used from skywar data struct */
#define LBACCUM  0x00400	    /* this is for an accumulator */
#define LBVECT   0x00f00
			    /* flags.dmastat values */
#define DMAIN	 0x10000	    /* DMA input */
#define DMAOUT	 0x20000	    /* DMA output */
#define DMADONE	 0x40000	    /* DMA is complete */
#define DMANR	 0x80000	    /* DMA not required */
#define DMAST    0xf0000

typedef union /* no endian issue; this union is not used in code */
    {
    LBFLAGS flagflds;	    /* access individual fields that make up flags */
    H32	    flag32;	    /* access entire field as 32-bit quantity */
    } LBDFLAGS;

/*---------------------------------------------------------------------------
 *
 * Locate Buffer Descriptor
 *	This structure is used to manage Locate Buffers on-board the Warrior.
 *	It contains information about the LB as well as ptrs to create lists
 *	to facilitate data management.
 *	Note that the address of data can either be the starting address of
 *	a Locate Buffer or the starting address of the vector inside the 
 *	SKYWAR data structure.
 *
 *---------------------------------------------------------------------------
 */
typedef struct s_lbd
    {
    struct s_lbd    *prev;	/* pointer to previous LBD in the list */
    struct s_lbd    *next;	/* pointer to next LBD in the list */
    W_LONG	     usecount;	/* number of times buffer is used */
    H32	             flags;	/* flags */
    DATAPTR	     spdatap;	/* address of data in SP virtual space */
    DATAPTR	     apdatap;	/* address of data in AP virtual space */
    DATAPTR	     vmevecp;	/* physical VME address of vector */
    DATAPTR	     vsbvecp;	/* physical VSB address of vector */
    DATAPTR	     hstvecp;	/* host virtual address of vector */
    W_LONG	     elem;	/* number of elements in vector */
    W_LONG	     inc;	/* increment for this vector */
    W_LONG	     size;	/* size, in bytes, of vector */
    DATAPTR	     hstendp;	/* host virt addr of last element in vector */
    struct s_lbd    *scatgat;	/* Set to next LBD if scatter/gather reqd */
    W_ULONG	     accum;	/* accumulator number this LBD is for */
    H32		     dummy3;	/* Pad for hex-word alignment */
    } LBD;

/*
 *  Structure that contains LB resource information.
 */
typedef struct
    {
    W_LONG   nlbd;	    /* number of LBDs required */
    W_LONG   nsmlb;	    /* number of small LBs required */
    W_LONG   nlglb;	    /* number of large LBs required */
    W_LONG   dummy;	    /* Pad for hex word alignment */
    } LBRESOURCE;

/*
 * Structure used to define the head of any lists required.  See WARglobals.c
 */
typedef struct
    {
    LBD	    *first;	    /* ptr to first LBD in list */
    LBD	    *last;	    /* ptr to last entry in list */
    W_LONG   nodes;	    /* number of nodes in list */
    W_LONG   dummy;	    /* pad for hex word alignment */
    } LISTHEAD;


/*
 * Set up constants for use in defining Locate Buffer arrays and
 * variables (see common/WARglobals.c)
 */
#define LBDSURPLUS 64		/* Surplus LBD for things like accums */
#define LBSMMAX  8		    /* Maximum number of small LBs */
#define LBLGMAX  4		    /* Maximum number of large LBs */
#define LBDMAX (LBSMMAX + LBLGMAX + LBDSURPLUS)  /* Maximum number of LBDs */
#define LBSMSIZE 16		    /* size of small LB in bytes */
/********************
#define LBLGSIZE 32768		 * size of large LB in bytes *
 ********************/
#define LBLGSIZE 800000		/* size of large LB in bytes 200K real vectors */

#endif

/*-------------------------- End of Module --------------------------------*/
