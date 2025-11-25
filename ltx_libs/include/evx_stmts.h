/* 
 *  evx_stmts.h -- Include file for evx_stmts.c
 *
 *  Revision History:
 *  
 */
#ifndef EVX_STMTS_H 
#define EVX_STMTS_H 

#include "ltx_std.h"

/*----------enVision object flags-------------*/

enum { OBJECT_BIN            = BIT0,
       OBJECT_EXIT_PORT      = BIT1,
       OBJECT_RESULT         = BIT2,
       OBJECT_BIN_MULT       = BIT3,
       OBJECT_EXIT_PORT_MULT = BIT4,
       OBJECT_RESULT_MULT    = BIT5 };

#define EVX_STATUS       0x1000
#define EVX_SLICE        0x2000

#define GET_EXPR              1
#define SET_EXPR              2
#define SET_MULTISITE_EXPR    3


/*------- enVision etics flags ---------------*/
enum { ETIC_ARG_SPECIAL  = 0x0000,     /* Must be zero... */
       ETIC_ARG_TYPES    = 0x0001 };

#endif
