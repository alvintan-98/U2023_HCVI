/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* modev.h  -   header file containing definitions needed for
 *              handling mode variables in the TC
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  25-jul-94   sherryl Changed ALIGN_WORD to ALIGN_BYTE for 8 bit elements.
 *  21-feb-94   sherryl Added ALIGN_WORD to structures so will compile packed 
 *                          correctly on SUN.
 *  01-14-91    jfs     Converted to be C++ compatible.
 *  08/24/90    JHP     Added MV_SHORT
 */

/*  Mode Variable Table structure 
 */
                                                       
#ifndef MODEV_H
#define MODEV_H

typedef struct mvtab_hdr_h MVTAB_HDR_H;

struct mvtab_hdr_h 
    { 
    COUNT mvar_cnt;         /* number of entries in table */ 
    } ;


typedef struct mvtab_hdr MVTAB_HDR;

struct mvtab_hdr
    {
    COUNT mvar_cnt;         /* Number of entries in table */
    LWORD offset[1];         /* Table of offsets to entries from */
                                        /* beginning of the table */
    } ;


typedef struct modesym_h MODESYM_H;

struct modesym_h
    {
    LWORD    offset;    /* offset from beginning of dseg      */
    COUNT    size;      /* size of basic element of variable  */
                                   /* bytes for all but sets (bits here) */
    WORD     type;      /* LTX2.h-ish definition of data type */
    WORD     flags;     /* access flags                       */
    TEXT     name[34];  /* symbol name text for comparisons   */
    WORD     proc_num;  /* procedure to be run on change      */
    WORD     dims;      /* number of dimensions               */
    } ;


typedef struct modesym MODESYM;

struct modesym
    {
    LWORD    offset;    /* offset from beginning of dseg      */
    COUNT    size;      /* size of basic element of variable  */
                                   /* bytes for all but sets (bits here) */
    WORD     type;      /* LTX2.h-ish definition of data type */
    WORD     flags;     /* access flags                       */
    TEXT     name[34];  /* symbol name text for comparisons   */
    WORD     proc_num;  /* procedure to be run on change      */
    WORD     dims;      /* number of dimensions               */
    LWORD    dimval[1]; /* table of dimensions                */
    } ;


/* type flags (flags are necessary because in certain instances 
 * more than one type is valid) 
 */ 
#define MV_BOOLEAN      0x0001 
#define MV_INTEGER      0x0002 
#define MV_WORD         0x0004 
#define MV_LWORD        0x0008
#define MV_FLOAT        0x0010 
#define MV_DOUBLE       0x0020 
#define MV_STRING       0x0040
#define MV_SET          0x0080 
#define MV_LIST         0x0100 
#define MV_SHORT        0x0200

/* modev set and inquiry structures
 */
#define MV_SEND_SYM     1
#define MV_SEND_VAL     2
#define MV_SEND_ALL     (MV_SEND_SYM | MV_SEND_VAL)

/* NOTE: added ALIGN_BYTE to last 2 members even though commented
   out, in case they will be brought back in one day - sherryl */
typedef struct mv_set_t MV_SET_T;


struct mv_set_t
    {
    LWORD namelen ALIGN_WORD;          /* length of the name */
    LWORD dsize ALIGN_WORD;            /* size of the data   */
    LWORD offset ALIGN_WORD;           /* offset to nth element for arrays */
                            /* ZERO FOR ALL BUT ARRAY ELEMENTS  */
/*  TEXT  name[namelen] ALIGN_BYTE;       actual name next   */
/*  BYTE  data[dsize] ALIGN_BYTE;         actual data next   */
    } ;


            
typedef struct mv_inq_t MV_INQ_T;


struct mv_inq_t
    {          
    WORD  val_req ALIGN_WORD; /* if 0 send symbol only, 1 data only, 2 both */
    LWORD namelen ALIGN_WORD;
    };



#endif /* MODEV_H */


