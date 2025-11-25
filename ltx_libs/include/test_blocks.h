/* 
 *  test_blocks.h -- Prototype include file for test_blocks.cxx
 *
 *  Revision History:
 *  				04-Nov-91   Wendy	Created 
 */
#ifndef TEST_BLOCKS_H 
#define TEST_BLOCKS_H 

#include <util/ltx_trans_path.h>
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"


#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern   VOID test_block (STMT *s);
extern   VOID end_test_block (STMT *s);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern   VOID test_block ();
extern   VOID end_test_block ();

#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




