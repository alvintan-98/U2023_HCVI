/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* chan_set.h : Definitions and prototypes for an inventory channel set
 *
 * Revision History:
 * 96-10-14  tbuswell  Created.
 * 
 */


#ifndef _CHAN_SET_H
#define _CHAN_SET_H

#include <stdio.h>

#include "include/cadence_set.h"    /* for TC_STACK_SET */

/* Defines to make the tc_set to inv_set conversion work */
#ifdef SET_SIZE
#undef SET_SIZE
#endif
#define SET_SIZE              0x7FFF  /* Strips out the extend bit */
#define EXTEND_FLAG           0x8000
#ifdef SET_NUM_WORDS
#undef SET_NUM_WORDS
#endif
#define SET_NUM_WORDS(x)      1+( (( (x) & SET_SIZE )-1)/BITS(WORD) )
#define TC_SET_SELECT_MASK 0x8000   /* Selects a bit at a time when >> shifted */


/*****************************************
 * General defines stolen from <sys/select.h>
 *****************************************/
/* The number of bits in a byte */
#ifdef NBBY
#undef NBBY
#endif
#define NBBY 8
/* How many bits in our unit of storage (our unit is a BYTE) */
#define NBITS (sizeof(BYTE)*NBBY)

#define BYTE_ONES 0xFF /* A byte that is all one's */

/* If one unit of storage can hold 'y' bits, how many
 * units of storage a required to hold 'x' bits. */
#undef howmany
#define howmany(x,y) (((x)+((y)-1))/(y))

/* Set every available bit to zero */
#define CS_ZERO(cs) memset(cs->setptr, 0, (cs->setlen+1) / NBITS )
/* Set every available bit to one */
#define CS_ONES(cs) memset(cs->setptr, BYTE_ONES, (cs->setlen+1) / NBITS )

/* Return the correct bit number for a given position.
 * This macro is used to take into account the fact that
 * the first byte stores only 7 bits, but all subsequent ones
 * contain 8.  The first bit of the first byte is the FILL_BIT
 */
#define CS_ADJUST(cs,p) ( ( (p)/NBITS ) ? p-1 : p )

/* Macros to set,clear, and get the status for individual bits */
#define CS_SET(cs,p) ( (cs)->setptr[(p)/NBITS] |=  \
                       ((unsigned)1 <<(CS_ADJUST(cs,(p))%NBITS)) )
    
#define CS_CLR(cs,p) ( (cs)->setptr[(p)/NBITS] &=~ \
                       ((unsigned)1 <<(CS_ADJUST(cs,(p))%NBITS)))
#define CS_ISSET(cs,p) ( (cs)->setptr[(p)/NBITS] & \
                         ((unsigned)1 <<(CS_ADJUST(cs,(p))%NBITS)))

/* which bit in the bitmask represents the fill bit */
#define FILL_BIT 0 

#ifndef isdigit
#define isdigit(c)  ('0' <= (c) && (c) <= '9')
#endif

/* The CHAN_SET data structure is a facility for using bitmasks of arbitrary
 * length.
 *
 * The CHAN_SET includes a region of defined bits, as well as a
 * 'fill-to-the-right' attribute.  This is used in the following manner.
 * If the CHAN_SET is defined for bits 1..7, and the fill bit is set to
 * false, queries for bits 8..infinity will return FALSE, while queries
 * on bits 1..7 will return the actual values.  If the fill bit were
 * set to true, then queries on bits 8..infinity would return TRUE.
 *
 * The setlen member tells how many channels are currently represented
 * by a specific bit within the 'setptr'.  Initially, there is one
 * BYTE allocated, so 'setlen = 7' -- not 8 because there is one fill bit.
 */
typedef struct chan_set
    { 
    WORD    setlen  ;        /* length of the set (bits) */
    BYTE    *setptr ;        /* pointer to actual constant set.  The first bit
                              * will be the extend bit, which is the value to
                              * fill in for bits if the mask needs to be
                              * extended in a comparison.
                              */
    } CHAN_SET;


/* The valid operators for channel set operations */
typedef enum { AND, OR, XOR } CHAN_SET_OP ;


CHAN_SET *cs_create(BOOL full);
BOOL cs_init ( CHAN_SET *ret, BOOL full);
VOID cs_destroy(CHAN_SET *cs);
VOID cs_setptr_destroy(CHAN_SET *cs);

BOOL cs_set(CHAN_SET *cs, WORD position); /* Set a specific bit */
BOOL cs_clear(CHAN_SET *cs, WORD position); /* Clear a specific bit */
BOOL cs_isset(CHAN_SET *cs, WORD position); /* Query a specific bit */

WORD cs_last(CHAN_SET *cs);    /* What was the last bit set? */
VOID cs_display(FILE *output, CHAN_SET *cs, BOOL zero_based = FALSE ); /* Dump cs to stdout */
    
BOOL ltx_strtoset ( TEXT *str, TC_STACK_SET *out_set );

/* Operations on two channel sets */
CHAN_SET *cs_copy ( CHAN_SET *cs_to, CHAN_SET *cs_from );
BOOL cs_op(CHAN_SET *op_a, CHAN_SET_OP oper, CHAN_SET *op_b,
           CHAN_SET *result);

/* Functions which convert to and from tc stack format */
BOOL chan_set_to_tc_stack_set ( CHAN_SET *iu_chans, TC_STACK_SET *set ); 
CHAN_SET *tc_stack_set_to_chan_set ( TC_STACK_SET *channel ); 

/* These functions are provided for similarity to classlib/kset.cxx */
WORD cs_next_one (WORD chan, CHAN_SET *cs);
WORD cs_last_contig_one (WORD chan, CHAN_SET *cs);
WORD cs_next_zero (WORD chan, CHAN_SET *cs);
VOID cs_clear_set(CHAN_SET *cs);
INT cs_size (CHAN_SET *cs);
TEXT *cs_settoa ( TEXT *str, WORD limit , CHAN_SET *cs);

#endif



