/*  gen_cadence.c -- Test statement code generation functions for cadence drivers
 *
 *  This source file is the property of LTX Corporation.
 *  Copyright 1984, LTX Corporation
 * 
 *          
 *    revision history  : most recent first       
 *
 *    10-31-91      JHP  : changed call to is_conf_slice() in gen_cadence_ap_read()
 *                         to check lval->size instead.  There will only be 
 *                         a slice expression if there is slice.  is_conf_slice() 
 *                         can't be called because it expects an expression not 
 *                         an lval.  It is not clear what this code is trying 
 *                         to do.  The previous check for lval_size == 0 should 
 *                         catch all conf/slice arrays.
 *    91-Apr-30     RTP  : Changed gen_cadence_ap_read to read arrays also
 *    08/14/90    JHP    : changed gen_cadence_ap_write to call the cadence 
 *                         routine with the new calling sequence implemented 
 *                         for conformant arrays
 *    10/24/89    JFS    : Fixed bug in gen_cadence_ap_write to add internal 
 *                         symbols for the constant APs to lists for updating 
 *                         during compress_statics();
 *    08/01/89    JFS    : Implemented gen_cadence_ap_read for returned values
 *    08/01/89    JFS    : Reduced gen_cadence_ap_write to push AP by reference
 *    06/26/89    JTM    : Added cadence driver test and code generation
 */
     
#include <util/ltx_trans_path.h>
#include <stdio.h>

#include "include/ltx_std.h"
#include "include/gen_opcodes.h"
#include "include/gen_defines.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/bif.h"
#include "include/environment.h"
#include "include/tm_types.h"
#include "include/global_opcodes.h"
#include "include/gen_cadence.h"
#include "include/subs.h" 
#include "include/gen_fct.h" 
#include "include/gen_instr.h" 
#include "include/gen_lib.h"
#include "include/tp.h"
#include "include/gen.h"
#include "include/gen_expr.h" 
#include "include/gen_lib.h"


/*-h-   STMT    *gen_cadence_ap_read (s, code_size)
 *      STMT    *s          - points to an READ_AP statement structure
 *      LWORD   code_size   - count of code already generated
 *
 *  G_gets generates code for an assignment statement.
 *  Returns pointer to next statement in statement list, and
 *  sets code_block pointer in the statement.
 */   

EXPORT STMT    *gen_cadence_ap_read (STMT *s, LWORD code_size)
    {                                          
    E_TERM  *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array;
    BOOL    is_list;
    BOOL    is_set;
    BOOL    is_string;
    SYMBOL  *sym;
    LCOUNT  lval_size;
    LVAL    *lval;

    if (!s)
        return (s);     

    if (gen_debug) 
        {
        printf ("Gen_cadence_ap_read : %s\n\n", s->txt);
        g_indent++;
        }
     
    lval        = &s->typ.read_ap.l_value;
    sym         = lval->sym;
    index_expr  = lval->offset; 
    is_array    = (lval->typ.dim != NULL);
    is_list     = is_list_type(sym->typ.base_typ);
    is_set      = is_set_type(sym->typ.base_typ);
    is_string   = is_string_type(sym->typ.base_typ);

    if (is_array)    
        {
        if (s->typ.read_ap.l_value.typ.dim)
            {
            if (gen_debug)
                printf ("%sPopping an array\n", indent_text (g_indent++));  

            /*calculate size of destination array*/ 
            lval_size = (lval->typ.dim->hi * lval->typ.dim->size);

            if (lval_size == 0) 
                { 
                code_size += push_array_index (lval, &index_on_stack, &index_val);
                code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);
                code_size += push_arr_size (lval, NO);
                code_size += g_put_opcode (OP_CHK_SIZES);            
                code_size += g_make_clr (G_INTG_WSIZE);
                } 
            else if (lval->size) 
                { 
                code_size += g_make_chk_size (lval_size);
                code_size += push_array_index (lval, &index_on_stack, &index_val);
                code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);
                }
            else
                {
                code_size += g_make_chk_size (lval_size);
                code_size += push_array_index (lval, &index_on_stack, &index_val);
                code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);
                }   

            /*pop array into destination*/
            code_size  += g_gen_bif (F_POP_ARRAY);                
                                                    
            /*Pop array takes two addresses and the size */
            decrement_cur_stk(6);
            if (cur_stk > *stack_use)
                *stack_use = cur_stk;
                     
            if (gen_debug)
                g_indent--;
            }
        else 
            code_size += g_pop_simple_into_array (lval); 
        }          
    else  
        { 
        code_size += push_array_index (lval, &index_on_stack, &index_val);
        if (is_list)
            code_size += g_pop_list (sym, index_on_stack, index_val);
        else if (is_set)
            code_size += g_pop_set (sym, index_on_stack, index_val);
        else if (is_string) 
            code_size += g_pop_string (sym, index_on_stack, index_val);
        else  // Simple type
            code_size += g_pop_simple (sym, index_on_stack, index_val, 0);
        }

    g_make_code_block (s);

    if (gen_debug)  
        {
        printf ("\n"); 
        g_indent -= 2;
        }

    return (s->next);
    } 


/*-h-    STMT    *gen_cadence_ap_write( s, code_size, ap, tm )
 *    STMT      *s;
 *    LWORD      code_size;
 *    WRITE_AP  *ap;
 *    ENV       *tm;
 *    SYMBOL    *sym;
 *
 *    Generates a cadence driver call based on the driver entry point defined in the
 *    environment tables .
 *
 *    Revision History:
 *        08/14/90    JHP        changed to support new call sequence
 *        08/01/89    JFS        Reduced code to pushing AP by reference
 *        06/26/89    JTM        Added a routine to generate a cadence driver call
 */

EXPORT STMT    *gen_cadence_ap_write (STMT *s, LWORD code_size, WRITE_AP *ap, ENV *, SYMBOL  *sym)
    {
    CADENCE_DRIVER_TABLE    *tab;
    LCOUNT    parm_size;
    LCOUNT    tmp;


    for (tab = cadence_driver_tab; tab->device; tab++)
        if (tab->device == ap->device)
            break;    

    if (tab->device)
        {
          
      /*push the address of where to put the return value*/
        code_size += g_make_push_tos();
                                                             
      /*push the action packet address*/
        code_size += g_make_pea (sym, 0);

      /* 
       * The action packet is passed as a conformant array.  Build a conformant 
       * array descriptor on the stack 
       */ 
 
      /*push the size of the array (in words, because it is a word array)*/ 
        tmp = s->typ.write_ap.length / sizeof (WORD);
        code_size += g_make_psh_imm (G_INTG_WSIZE, &tmp, ST_LWORD); 
 
      /*push the number of dimensions in the array*/ 
        tmp = 1;
        code_size += g_make_psh_imm (G_INTG_WSIZE, &tmp, ST_INTEGER);

      /*push the size of each element*/ 
        tmp = sizeof (WORD); 
        code_size += g_make_psh_imm (G_INTG_WSIZE, &tmp, ST_INTEGER); 
 
      /*push the total size of the array*/ 
        tmp = s->typ.write_ap.length; 
        code_size += g_make_psh_imm (G_INTG_WSIZE, &tmp, ST_INTEGER);

      /*parm size if sizeof conf descriptor + action packet ref + return val addr */
        parm_size = 24;     

        code_size += g_make_psh_imm (G_INTG_WSIZE, &parm_size, ST_LWORD);

        code_size += g_make_user_call (s->typ.write_ap.func, code_size, parm_size);


/*  When the driver returns nothing, i.e. the statement was a "set" or
 *  "connect" statement, the return value should be discarded.  This is
 *  signalled by the absence of a "continuation" statement, 
 *  i.e. (s->cont == NULL).
 */
        if (!s->cont) 
                code_size += g_discard_ret_val( tab->return_type );
        }
    return (s); 
    }
