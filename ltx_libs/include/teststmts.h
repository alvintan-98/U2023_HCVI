/* 
 *  teststmts.h -- Prototype include file for teststmts.c
 *
 *  Revision History:
 *  				04-Nov-91   Wendy	Created 
 */
#ifndef TESTSTMTS_H 
#define TESTSTMTS_H 

#include <util/ltx_trans_path.h>
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"


#ifdef _LTX_CXX
extern "C" 
    {
#endif

extern   const char *d_find_device (LEX_VAL dev);
extern   LEX_VAL next_tok_is_device (VOID);
extern   LEX_VAL get_tok_is_device (VOID);
extern   LEX_VAL get_device (VOID);
extern   LEX_VAL get_extm_device(TEXT *, INT);    
extern   LEX_VAL get_new_extm_device(TEXT *);    
extern   LEX_VAL check_if_device_stmt (LEX_VAL in);
extern   VOID test_statements 
	(
	LEX_VAL clev, 
	LEX_VAL stype, 
	STMT *s
	);



#ifdef _LTX_CXX
    }
#endif

#endif




