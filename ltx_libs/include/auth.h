/*                                                              */
/*  AUTH.H contains information necessary to interpret the data */
/*  in the authorization table.                                 */
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02-06-91    Ruth    modified for ansi and c++
 */

/* Delimeter type definitions starting after TKN_MAX_TYP */
#ifndef AUTH_H 
#define AUTH_H 

#include <util/ltx_trans_path.h>
#include "include/util.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define DLM_DD      0x0021
#define DLM_SLASH   0x0022


/* various layouts of the 8 byte encryption buffer */

typedef union {
    /* it seems this union is not used in any code; so fine for endian issue */
    TEXT    all[8];
    struct  {
            TEXT    node_id[6];
            WORD    flags;
            } b1;
} CRYPT_BUF;


/* definition of bits in the 'flags' field */

#define AUTH_COMMENT    0x8000  /* nat entry contains a comment */
#define AUTH_EXPIRE     0x4000  /* nat entry contains an expiration date */
#define AUTH_OPTIONS    0x2000  /* nat entry contains option bitmap */


/* record of all authorization information */

typedef struct {
    TEXT    node_id[7];
    WORD    flags;
    BYTE    opts[8];
    TEXT    x_date[9];
    TEXT    comment[33];
} AUTH_REC;    

#ifdef _LTX_PROTOTYPES

extern    VOID    bld_key 
    (
    TINY    ks[16][8]
    );
extern    VOID    get_node_id 
    (
    TEXT    *node_id
    );
extern    VOID    set_nat_path 
    (
    TEXT    *nat_path
    );
extern    BOOL    is_auth_opt 
    (
    COUNT       opt
    );
extern    BOOL    is_auth ( void );
extern    BOOL    restricted_node 
    (
    AUTH_REC    *rec
    );
extern    BOOL    date_ok
    (
    TEXT *date
    );
extern    VOID    unscramble_auth_rec 
    (
    AFILE       tab_sid,
    AUTH_REC    *rec,
    TINY        ks[16][8]
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID    bld_key ();
extern    VOID    get_node_id ();
extern    VOID    set_nat_path ();
extern    BOOL    is_auth_opt ();
extern    BOOL    is_auth ();
extern    BOOL    restricted_node ();
extern    BOOL    date_ok ();
extern    VOID    unscramble_auth_rec ();

#endif

#ifdef  _LTX_CXX
    }
#endif          

#endif

