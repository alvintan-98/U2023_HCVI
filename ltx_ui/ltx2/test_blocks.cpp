/* 
 * Test_blocks.c - Routines for parsing the beginning and end of 
 *                 test blocks.  They call the bifs that actually 
 *                 implement test block naming  
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */ 

/*******************************************************************************
 *  REVISION HISTORY : (Most Resent First)
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  06-Nov-91   Wendy	ANSI task force 
 *  12-Dec-90    EYM     Converted into C++
 *******************************************************************************/

/*  Both of these statements assume that the TC knows where the 
 *  test_name static variable is.  This is done by calling the 
 *  test_set_name routine before either of these routines is 
 *  called.  Currently, this is done in the internal on_start. 
 */

#include <util/ltx_trans_path.h>
#include <stdarg.h>
#include "include/ltx_std.h"
#include "include/test_blocks.h"

#include "include/symbol.h"
#include "include/lex.h"    
#include "include/ltx2.h" 
#include "include/dp_pattern.h"
#include "include/dseg.h"
#include "include/globals.h"
#include "include/util.h" 
#include "include/bif.h"
#include "include/subs.h"
#include "include/expr.h"

/************************************************************************************/
/*                external declarations                                             */
/************************************************************************************/

/************************************************************************************/


/*-h-   VOID test_block (s) 
 * 
 *      STMT        *s          - test statement 
 * 
 *      Test_block parses a test statement.  The test statement 
 *      opens a test block.  It accepts a test name argument. 
 *      Integer arguments are converted to strings automatically 
 */ 
 
VOID test_block (STMT *s)
{ 

    E_TERM  *name; 
 
  /*get the test name*/
    name = get_expr (int_str_typ, DEFAULT_TC); 
    if (name->typ.base_typ & ST_INT) 
        name = cast_expression (string_typ, name, CAST_STRING); 
 
  /*make the built-in call to form the test name*/ 
    fill_proc_call (s, F_TEST_BLOCK, no_typ, fill_expr_arg (name));
} 
 
/*-h-   VOID end_test_block (s) 
 * 
 *      STMT        *s      - end_test statement 
 * 
 *      End_test_block generates the correct bif call for the 
 *      end_test_block statement.  The end_test statement clears 
 *      the current level of test name from the test_name variable 
 */

VOID end_test_block (STMT *s)
{ 

    fill_proc_call (s, F_TEST_END, no_typ, (ARG_LIST *)NULL);
}

