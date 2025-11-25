/* 
 *  vti_dseg.h -- Structure to initialize data in the data segment.
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *  06-11-02    ming    Added comments for DINIT changes. -- ALIGNMENT project
 *  12-07-01    yux     Changed the structs so they are all 4 bytes aligned
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  94-Mar-29   alski   Added ALIGN_WORD to structs.
 *  91-Nov-19	judd	ANSI Task Force
 */

/* Structure to initialize data in the data segment.  This structure is used 
 * both to store the data initializations in the compiler and to communicate 
 * them to the TC 
 */

/* 
 *  The data initialization structure is a recursive one that  
 *  allows complex repetitive structures to be initialized. 
 *  The DINIT structure contains offset data pairs where the data  
 *  is filled in at the specified offset.  Each pair 
 *  is structured as follows:
 *  
 *  DOFFSET :=  offset DI  
 *  DI      :=  M_DREC 0
 *  M_DREC  :=  R_DREC [M_DREC] 
 *  R_DREC  :=  repeat_count DI | DREC
 *  DREC    :=  count data 
 * 
 *  The first (most significant) bit of the count and repeat_count  
 *  is used to distinguish between the two.  That bit is always 0  
 *  for DRECs and is always 1 for R_DRECs.  Since the DREC count is  
 *  only a word value that limits the number of bytes of data for a 
 *  particular DREC to 32767.  If more words are necessary multiple 
 *  DRECs can be used.  The repeat_count for R_DRECs is a 4 byte 
 *  integer.  The lower three bytes are used for the actual  
 *  repeat count and the upper byte for flags.  As already mentioned
 *  the most significant bit is always on.  The second bit is 
 *  used to distinguish the repeat count from an offset (also a 4 
 *  byte integer subdivided in the same fashion)  The second bit 
 *  is on for the repeat count and off for the offset.  
 *
 *               msb (1)                  lsb (32)
 *               ----------------------------------
 *               |        |       |       |       |
 *               ----------------------------------
 * offset:       flags   | actual offset value    | 
 *               10000000|xxxxxxxxxxxxxxxxxxxxxxxx| 
 * repeat count: flags   | actual repeat count    | 
 *               11000000|xxxxxxxxxxxxxxxxxxxxxxxx| 
 * count:        f|actual count   | 
 *               0|xxxxxxxxxxxxxxx|
 *
 *
 *  A zero length (as shown) is used to terminate a series of  
 *  R_DRECs.  Since repeat counts always have their first bit on 
 *  and the count in a DREC will never be zero this is a unique 
 *  occurrence.  The next offset will also terminate a DI.  This 
 *  allows simple offset - count - data records to incur a minimum 
 *  amount of overhead.  One final zero word is used to terminate 
 *  the offset - data pairs.  The following examples should make 
 *  this more clear.  The offsets, repeat_counts, and counts are 
 *  always split into their flags (binary) and actual values (decimal).
 *
 *  Consider an array initialization of the form: 
 * 
 *      {20 of 10, 25 of {30 of {12, 15}, 23}, 73} 
 * 
 *      10   0      -- offset of zero (from start of array) 
 *      11  20      -- Repeat count (11 flags) of 20 
 *      0    2      -- count (0 flag) of actual data 
 *          10      -- actual data value (assuming word values)
 *      0    0      -- terminator word for the 20 repeat count 
 *      11  25      -- Repeat count (11 flags) of 25 
 *      11  30      -- Repeat count (11 flags) of 30 
 *      0    4      -- count (0 flag) of actual data 
 *          12      -- actual data value 
 *          15      -- actual data value 
 *      0    0      -- terminator word for 30 repeat count 
 *      0    2      -- count (0 flag) of actual data 
 *          23      -- actual data value 
 *      0    0      -- terminator word for the 25 repeat count 
 *      0    2      -- count (0 flag) of actual data 
 *          73      -- actual data value 
 *      0    0      -- terminate complete data initialization
 * 
 *  Consider an action packet in which the 3rd, 5th, 8th, 10th, 
 *  11th, and 12th words should be initialized to 37, 15, 29, 
 *  98, 97, and 96 respectively (the other words are determined 
 *  at run time)
 *
 *      10   3      -- offset of 3 
 *      0    2      -- count of 1 word of actual data 
 *          37      -- actual data 
 *      10   5      -- offset of 5 
 *      0    2      -- count of 1 word of actual data 
 *          15      -- actual data 
 *      10   8      -- offset of 8 
 *      0    2      -- count of 1 word of actual data 
 *          29      -- actual data 
 *      10  10      -- offset of 10 
 *      0    6      -- count of 3 words (coallesced 10, 11 and 12) 
 *          98      -- actual data 
 *          97      -- actual data 
 *          96      -- actual data 
 *      0    0      -- terminate the data initialization 
 * 
 *  It is important to note that there was no need for terminator 
 *  words between the offset data pairs.  The following offset 
 *  performs the terminator function. 
 * 
 *  All of the lengths are in bytes even though all of the actual 
 *  values must be word aligned.  This implies that if three bytes 
 *  are being initialized (as in a string), the data count should 
 *  be three, but four bytes of actual space should be allocated. 
 *  This guarantees that a word and lword values will be word aligned.
 */

/* Note: 06-11-02 ming -- ALIGNMENT project
 *   count and terminator are now both LWORD in length;
 *   The MSB of count should be zero to keep the flags working.
 * 
 */


/* 
 * The structure names with the _h are just the headers of the  
 * structures with no data fields.  These are useful when trying 
 * to calculate the size of items to be allocated.  When changing 
 * any of these structures it is necessary to change both typedefs 
 */

#ifndef VTI_DSEG_H 
#define VTI_DSEG_H

#include "include/ltx_std.h"

typedef struct dinit  DINIT; 
typedef struct di_list DI_LIST;

#define MAX_DINIT_SIZE  16384   /* max expected size of dinit struct */

struct dinit 
    { 
    LWORD   address ;        /* address in DSEG to init */
    LWORD   typ ;            /* flags describing the initialization */
    LWORD   len ;            /* total amount of data (in bytes) */
    LWORD   elem_type ;      /* flag to describe the basic type of element */
    LWORD   option ;         /* optional LWORD value; currently used by ST_AP DINIT to hold tmid */
    WORD    data[1] ;        /* first word of data */ 
    } ; 


struct di_list { 
    DI_LIST     *next ;          /* next item in list */ 
    DINIT       *dinit ;         /* pointer to item to initialize */ 
    }; 


typedef struct { 
    LWORD   address ;        /* address in DSEG to init */
    LWORD   typ ;            /* flags describing the initialization */
    LWORD   len ;            /* total amount of data (in bytes) */
    LWORD   elem_type ;      /* flag to describe the basic type of element */
    LWORD   option;          /* optional LWORD value; currently used by ST_AP DINIT to hold tmid */
    } DINIT_H; 

#define  DINIT_HDRSIZE  (sizeof(DINIT_H))
 

typedef struct { 
    LWORD   size ;           /* number of bytes to initialize to 0 */
    } DINIT_ZERO;



typedef struct struct_DREC { 
    LWORD    len ;            /* number of bytes in this data record */
    WORD    data[1] ;        /* first word of data */ 
    } DREC;

 

typedef struct { 
    LWORD    len ;            /* number of bytes in this data record */
    } DREC_H;



typedef struct { 
    LWORD   rc ;             /* number of times to repeat this data rec */
    WORD    data[1] ;        /* first word of data */
    } R_DREC;



typedef struct { 
    LWORD   rc ;             /* number of times to repeat this data rec */
    } R_DREC_H;



typedef struct {
    LWORD   offset ;         /* offset within the item being initialized */
    WORD    data[1] ;        /* first word of data */ 
    } DOFFSET;



typedef struct {
    LWORD   offset ;         /* offset within the item being initialized */
    } DOFFSET_H;

 
/* Shorthand structures for common subcases */


typedef struct struct_DR_OFFSET { 
    LWORD   offset ;         /* offset within the item being initialized */
    LWORD    len ;            /* number of bytes in the drec */ 
    WORD    data[1] ;        /* first word of data */
    } DR_OFFSET;



typedef struct { 
    LWORD   offset ;         /* offset within the item being initialized */
    LWORD    len ;            /* number of bytes in the drec */ 
    } DR_OFFSET_H;



typedef struct { 
    LWORD   offset ;         /* offset within the item being initialized */
    LWORD   rc ;             /* repeat count */ 
    LWORD    len ;            /* number of bytes in the drec */ 
    WORD    data[1] ;        /* first word of data */ 
    } RDR_OFFSET;



typedef struct { 
    LWORD   offset ;         /* offset within the item being initialized */
    LWORD   rc ;             /* repeat count */ 
    LWORD    len ;            /* number of bytes in the drec */ 
    } RDR_OFFSET_H;


/* typ flags for DINIT 
 */
#define DI_GLOBAL     0x0001        /* Global data initialization */
#define DI_STATIC     0x0002        /* Static data initialization */
#define DI_CONST      0x0004        /* Constant data initialization */
#define DI_ZERO       0x0008        /* Zero out data init */
#define DI_LAST       0x0010        /* Last record in a group */
#define DI_CLASS      0x0020        /* Class data initialization */

/* Flags for offsets, repeat counts and lengths */ 
#define DI_LONG     0x80000000      /* one of the long words (offset or repeat count) */
#define DI_RC       0x40000000      /* Repeat count (only if already long) */
#define DI_OFFSET   0x80000000      /* Offset */

/* List structure for Data initialization records.  Used to store 
 * all of the new records for the TC
 */ 



 
/*-h-   LWORD dinit_size (dinit) 
 * 
 *      DINIT       *dinit      - data initalization record whose size is desired
 * 
 *      Dinit_size returns the actual size of a data initialization record 
 *      in bytes 
 */ 
 
#define dinit_size(dinit) ((dinit) ? (sizeof(DINIT_H) + (dinit)->len) : 0)

#endif /* VTI_DSEG_H */
