/*
 *  include/id_eeproms.h    --  Header file for ID eeprom routines.
 *
 * Revision History:
 *
 *  02-05-15    phu     Removed ALIGN_WORD/ALIGN_BYTE from EE_SELECT
 *                      struct def
 *  98-04-24    ll      #ifdef ID_EEPROMS_H added
 *  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
 *                          enable correct struct alignment on SUNs.
 */

/* The ID EEPROM has the following structure:
 *
 *      [0]     : board id
 *      [1]     : board rev level
 *      [2:3]   : board serial number
 *      [4]     : board variation number (upper byte)
 *      [4]     : first checksum (lower byte)
 *      [5]     : eeprom store count
 *      [6:7]   : tranmittal number
 *      [8]     : manufacturing date
 *      [9]     : user id
 *      [10]    : user rev (upper byte)
 *      [10]    : user variation (lower byte)
 *      [11:12] : error status code
 *      [13]    : error date
 *      [14]    : software version (upper byte)
 *      [14]    : software rev (lower byte)
 *      [15]    : rework center (upper byte)
 *      [15]    : second checksum (lower byte)
 */
#ifndef ID_EEPROMS_H
#define ID_EEPROMS_H
#include "ltx_std.h"

/* This structure is shared between TMs (pps) and TC */
/* NOTE: The pragma only works in workshop, the ALIGN_TYPE only in gcc */


typedef struct
    {
    WORD   id         ALIGN_WORD;    /* [0] */
    WORD   rev        ALIGN_WORD;    /* [1] */
    LWORD  snum       ALIGN_WORD;    /* [2:3] */
    BYTE   var        ALIGN_BYTE;    /* [4] upper byte */
    BYTE   chk1       ALIGN_BYTE;    /* [4] lower byte */
    WORD   store_ct   ALIGN_WORD;    /* [5] */
    LWORD  trnum      ALIGN_WORD;    /* [6:7] */
    WORD   mf_date    ALIGN_WORD;    /* [8] */
    WORD   user_id    ALIGN_WORD;    /* [9] */
    BYTE   user_rev   ALIGN_BYTE;    /* [10] upper byte */
    BYTE   user_var   ALIGN_BYTE;    /* [10] lower byte */
    LWORD  status     ALIGN_WORD;    /* [11:12] */
    WORD   err_date   ALIGN_WORD;    /* [13] */
    BYTE   soft_vers  ALIGN_BYTE;    /* [14] upper byte */
    BYTE   soft_rev   ALIGN_BYTE;    /* [14] lower byte */
    BYTE   rwk_ctr    ALIGN_BYTE;    /* [15] upper byte */
    BYTE   chk2       ALIGN_BYTE;    /* [15] lower byte */
    }   ID_EEPROM ;


#define NULL_INIT_ID_EEPROM  {0,0,0,' ',' ', 0,0,0,0,' ',' ',0,0,' ',' ',' ',' '}

/* revision is two alphanumeric chars */
#define EE_REV_PACK(char1,char2)            ((WORD)( ((char1) << 8) + (char2) ))
#define EE_REV_MAJOR(rev)                   ((char)((rev) >> 8))
#define EE_REV_MINOR(rev)                   ((char)((rev) & 0xff))

/* Serial number is 8 bits char & 24 bits numeric */
#define EE_SNUM_PACK(snumchar,snumnumeric)  ((LWORD)(snumnumeric) | (LWORD)((snumchar) << 24))
#define EE_SNUM_CHAR(snum)                  ((char)((snum) >> 24))
#define EE_SNUM_NUMERIC(snum)               ((snum) & 0xffffff)


/* Eeprom select parameters.
 */
typedef struct
    {
    WORD *en /*ALIGN_WORD*/;              /* enable register */
    WORD *data /*ALIGN_WORD*/;            /* data register */
    WORD *read /*ALIGN_WORD*/;          /* read register */
    WORD mask /*ALIGN_WORD*/;             /* select mask */
    }  EE_SELECT ;
#define NULL_INIT_EE_SELECT {NULL,NULL,NULL,0}

/* Maximum store count.
 */
#define  EE_MAX_STORE           10000


#endif /* ID_EEPROMS_H */

