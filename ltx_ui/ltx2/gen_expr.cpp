/*  gen_expr.c - expression evaluation
 *
 *  This source file is the property of LTX Corporation.
 *  Copyright 1984-1991, LTX Corporation
 *
 *  REVISION HISTORY   :  most recent first 
 *
 *  02-03-11    phud    Used dynamic_cast to downcast a class pointer.
 *        26-jun-90    JHP   : changed g_push_dummy to push the smallest  
 *                             possible arrays, sets, lists, and strings
 *        04-OCT-88    NDG   :  add processing of array of strings 
 *                              ( in g_pop_simple_into_array )
 *        13-sep-88    NDG   :  fix g_pop_simple_into_array.
 *                              in case of an array of lists push the number of
 *                              array elements on the stack.
 *        30-aug-88    NDG   :  change the way g_push_dummy pushes the IMMED flag
 *                              for lists.
 *                              before IMMED_FLAG = 0x80000000  
 *                              now    IMMED_FLAG = 0x8000 and the second word contains
 *                                     the size of allocated space in words
 */

#include "include/ltx_std.h"
#include <stdio.h>
#include <util/ltx_trans_path.h>
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"  
#include "include/util.h"
#include "include/bif.h"   
#include "include/dseg.h"
#include "include/align.hxx"
#include "include/gen_op_types.h"
#include "include/gen_defines.h"
#include "include/gen_opcodes.h"
#include "include/gen_expr.h" 
#include "include/subs.h" 
#include "include/gen_lib.h" 
#include "include/gen_fct.h" 
#include "include/tp.h"
#include "include/gen.h" 
#include "include/gen_ops.h"
#include "include/gen_instr.h"
#include "include/gen_dseg.h" 
#include "include/decs.h" 
#include "include/globals.h"
#include "include/gsym.hxx"
#include "include/ltx2_debug.h"

/*  Optional compilation switch for checking individual array index
 *  expressions for overflow, rather than just the array bounds alone.
 *  If chk_index is NO, bounds checking is always done.
 */
EXPORT BOOL chk_index = {NO};

PRIVATE COUNT g_push_cfield_ref(SYMBOL *sym, BOOL index_on_stack, 
                                LCOUNT index_val, LWORD *descr_size);


/*-h-   COUNT   g_tree (e_term)
 *      E_TERM  *e   - points to the expression term tree to generate
 *
 *   G_tree generate code for an expression tree. Returns size of code 
 *   generated.
 *
 *  Revision History:   
 *      22-may-90   JHP     Added support for slices and conformant arrays
 *      05-Dec-88   JTM     Changed code generation for array <-> scalar BIFS get checked before set and list
 *      01-Dec-88   JTM     Changed code generation for BIF's, array's get checked before set and list
 *      19_Oct-88   JTM     Added code to do proper checking on multiple array indicies
 *      14-Oct-88   JTM     Added code to fix stack usage for BIF calls returning arrays
 */

COUNT   g_tree (E_TERM  *e)
    {
    LWORD   code_size; 
    E_TERM *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array;
    BOOL    is_list;
    BOOL    is_set; 
    BOOL    is_string; 
    BOOL    is_struct; 
    SYMBOL *sym;
    LWORD  *bra_adr;
    LWORD   bra_offset;
    WORD    bool_true = YES;
    WORD    bool_false = NO;
    LVAL    *lval;

    code_size       = 0;

    if (!e)
        return (0); 

    /* identifiers - simple variable, arrays, strings, string arrays */

    if (e->e_type == L_IDENT)
        {          
        lval        = &(e->value.vals.lval);
        sym         = e->value.vals.lval.sym;
        index_expr  = e->value.vals.lval.offset;
        is_array    = (e->typ.dim != NULL);
        is_list     = is_list_type(sym->typ.base_typ);
        is_set      = is_set_type(sym->typ.base_typ);
        is_string   = is_string_type(sym->typ.base_typ);
        is_struct   = is_struct_type(sym->typ.base_typ);

        if (is_struct)
            code_size += g_push_struct_descr (lval);

        /* offset for array index */ 
        if (index_expr)
            {    
            /* optimize for constant index expression */ 
            if (is_const (index_expr->e_type)) 
                {
                if (gen_debug)    
                    printf("%sg_tree: Generating CONST index\n", indent_text(g_indent));

                index_on_stack  = NO; 
                index_val       = index_expr->value.vals.val;
                }
            /* index is not a constant, so calculate it */
            else
                {
                if (gen_debug) 
                    {
                    printf("%sg_tree: Generating index expr\n", indent_text(g_indent));
                    g_indent++;
                    }

                code_size      += g_tree (index_expr); 
                index_on_stack  = YES;
                index_val       = 0;  
                }
            }
        else 
            {
            index_on_stack  = NO;
            index_val       = 0;
            }

        if (is_struct)
            code_size += g_push_struct (lval, index_on_stack, index_val);

        else if (is_array)
            code_size += g_push_array (lval, index_on_stack, index_val); 

        else if (is_string)
            code_size += g_push_string (sym, index_on_stack, index_val);

        else if (is_list)
            code_size += g_push_list (sym, index_on_stack, index_val);

        else if (is_set)
            code_size += g_push_set (sym, index_on_stack, index_val);

        else  // Simple type
            {
            LCOUNT tmp_word_size = g_stk_word_size(sym->typ.base_typ);
            code_size += g_push_simple (sym, index_on_stack, index_val, tmp_word_size);
            }
        }

    else if (is_const (e->e_type))
        code_size += g_push_constant (e->e_type, e->value, e->typ);

    else if (e->e_type == FUNC_CALL)
        {
        code_size += g_bif (e); 

        /* Explicitly called BIF's returning array types are sized as normal array refs
           of an address and a size
        */
        if (e->typ.dim)
            cur_stk += 4;
        else
            switch (e->typ.base_typ)
                {
                case ST_LIST:                               
                case ST_PIN_LIST:                               
                    cur_stk += g_stk_word_size(ST_LIST);
                    break;
                case ST_STRING:
                    cur_stk += g_stk_word_size(ST_STRING);
                    break;
                }

        }
         
    else if (e->e_type == USER_FUNC_CALL || e->e_type == SERVICE_FUNC_CALL)
        code_size += g_user_or_service_func_call (e); 
   
    /* resolve each side of tree, then generate the code for the operator */

    else    
        {      
        if (is_array_or_struct_op (e))           
            code_size += g_array_op (e);

        else if (is_array_scalar_op (e))    
            code_size += g_array_scalar_op (e);

        else if (is_list_op (e))                 
            code_size += g_list_op (e); 

        else if (is_set_op (e))             
            code_size += g_set_op (e); 

        else if (is_scalar_op (e))          /* must be last test */
            code_size += g_scalar_op (e);

        else if (e->e_type == BOOL_AND_OP || e->e_type == BOOL_OR_OP) 
            {
            /* short circuit evaluation of boolean */
            code_size += g_tree (e->left);
            bra_adr = tput + 1;   /* branch address for later patch */
            bra_offset = code_size + OPCODE_SIZE;
            code_size += g_make_branch (e->e_type == BOOL_AND_OP ? T_BRF_NP : T_BRT_NP, 0);
            
            code_size += g_tree (e->right);
            code_size += g_make_mathbool_op (g_find_op_fam (e->e_type),
                                             e->left->typ);
            bra_offset = code_size - bra_offset;
            *bra_adr   = bra_offset; 
            }
        else if (e->e_type == CHECK_OP)
            {
            code_size += g_tree(e->left);
            code_size += g_make_chk_indx(e->value.vals.val);
            }
        else if (e->e_type == L_TMID)
            {
            code_size += g_make_psh_imm (G_STK_INTG_WSIZE, &(e->value.vals.val), ST_INTEGER);
            }
         else    /* other scalar type which generates instructions */
            {
            code_size += g_tree (e->right);
            code_size += g_tree (e->left);
            code_size += g_make_mathbool_op (g_find_op_fam (e->e_type),
                                             e->left->typ); 
            }
        }  
                  
    return (code_size);
    } /* g_tree */

/*-h-   COUNT   g_make_copy (sym);
 *      SYMBOL  *sym            - destination 
 *
 *  G_make_copy will generate the code to copy a simple from the TOS.
 *  It returns the code size.
 */

COUNT   g_make_copy (SYMBOL  *sym)
    {
    BOOL    by_ref;
    COUNT   code_size; 

    if (gen_debug)
        {
        printf ("%sMaking: COPY\n", indent_text (g_indent));
        g_indent++;
        }

    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));
    if (by_ref)
        code_size = g_make_cpy_ind (sym, g_word_size (sym->typ.base_typ));
    else
        code_size = g_make_cpy (sym, g_word_size (sym->typ.base_typ));

	if (gen_debug) 
        {
		printf ("\n");
        g_indent--;
        }

    return (code_size);
    } /* g_make_copy */

/*-h-   COUNT   g_make_inc_dec (type, sym, t_def)
 *      LWORD   type;   - increment or decrement
 *      SYMBOL  *sym;   - symbol to inc/dec
 *      TDEF    t_def;  - symbol type
 *
0 *  G_make_inc_dec will generate the code for an increment or decrement
 */

COUNT   g_make_inc_dec (LWORD   type, SYMBOL  *sym, TDEF    /* t_def */)
    {
    BOOL    by_ref;
    COUNT   code_size; 
    TEXT    msg[80];

    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));
    switch (type)
        {
        case (T_INC):
            if (by_ref)
                code_size = g_make_inc_ind (sym);
            else
                code_size = g_make_inc (sym);
            break;

        case (T_DEC):
            if (by_ref)
                code_size = g_make_dec_ind (sym);
            else
                code_size = g_make_dec (sym);
            break;

        default:
            sprintf (msg, "Illegal INC/DEC: type = %d", (int)type);
            g_panic (msg);
            return (0);
        }

    return (code_size);
    } /* g_make_inc_dec */

/*-h-   COUNT   g_pop_array (lval, expr) 
 * 
 *      LVAL    *lval           - array to pop into 
 *      E_TERM  *expr           - expression on stack
 *
 *  G_pop_array generates the code to pop an array from the stack.
 *  Must call a built-in whose argument is the address of the array. 
 *  If the lval is a conf/slice array, it generates code to check 
 *  the sizes of the array.  Unlike some other calls, g_pop_array 
 *  generates any index information needed for the lval
 *
 *  Revision History:
 *      23-May-90   JHP     Added code to support conf/slice arrays
 *      13-Oct-88   JTM     Added code to compute stack usage
 */

COUNT   g_pop_array (LVAL    *lval, E_TERM  *expr)
{                    
    COUNT   code_size = 0;
    LWORD   lval_size;
    BOOL    index_on_stack;
    LCOUNT  index_val;
         
    if (gen_debug)
        printf ("%sPopping an array\n", indent_text (g_indent++));  

  /*calculate the size of the destination array*/ 
    lval_size = (lval->typ.dim->hi * lval->typ.dim->size);

  /*if the destination is a conf/slice array*/ 
    if (lval_size == 0) 
        { 
      /*push the address of the destination array on the stack*/
        code_size += push_array_index (lval, &index_on_stack, &index_val);
        code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);

      /*push the size on the stack*/
        code_size += push_arr_size (lval, NO);
 
      /*check the source vs destination size*/
        code_size += g_put_opcode (OP_CHK_SIZES);            
 
      /*pop off the size*/ 
        code_size += g_make_clr (G_INTG_WSIZE);
        } 
  /*else if the expression is a conf/slice array*/
    else if (is_conf_slice (expr))
        { 
      /*check the expression size against the known size of the destination*/
        code_size += g_make_chk_size (lval_size);

      /*push the address of the destination array on the stack*/
        code_size += push_array_index (lval, &index_on_stack, &index_val);
        code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);
        }
    else /* normal arrays */
        {
      /*push the address of the destination array on the stack*/
        code_size += push_array_index (lval, &index_on_stack, &index_val);
        code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);
        }   

  /*pop off the array into the destination*/
    code_size  += g_gen_bif (F_POP_ARRAY);                
                                            
  /*Pop array takes two addresses and the size */
    decrement_cur_stk(6);
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;
             
    if (gen_debug)
        g_indent--;

    return (code_size);

} /* g_pop_array */
 

/*-h-   COUNT   g_pop_struct (lval, index_on_stack, index_val)
 *      LVAL    *lval           - destination 
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_pop_struct generates the code to pop a struct from the stack.
 *  Must call a built-in whose argument is the address of the struct.
 *  Returns the size of the code generated in BYTEs.
 */

COUNT   g_pop_struct (LVAL *lval, BOOL index_on_stack, LCOUNT  index_val)
    {                    
    COUNT code_size = 0; 
         
    if (gen_debug)
        printf ("%sPopping a struct\n", indent_text (g_indent++));  

  /*push the address of the destination struct on the stack*/
    code_size += g_push_sym_ref(lval->sym, index_on_stack, index_val);

  /*pop off the struct into the destination -- F_POP_ARRAY will handle it*/
    code_size  += g_gen_bif(F_POP_ARRAY);                
                                            
/*
Assume that the stack used is zero after a pop_struct (must be an assignment right??)
*/
    cur_stk = 0;
             
    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_pop_struct */

 
/*-h-   COUNT   g_pop_list (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - destination array
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_pop_list generates the code to pop a list from the stack.
 *  Must call a built-in whose argument is the address of the array.
 *  Returns the size of the code generated in BYTEs.
 *
 *  Revision History:
 *      13-Oct-88   Added code to calculate stack usage
 */

COUNT   g_pop_list (SYMBOL  *sym, BOOL index_on_stack, LCOUNT  index_val)
    {                    
    BOOL    by_ref;
    LWORD   descr_size;
    LWORD   list_len;
    COUNT   code_size = 0;
    LCOUNT  index_to_len;
         
    if (gen_debug)
        printf ("%sPopping a list\n", indent_text (g_indent++));  

    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));
                
    if (sym->field_offset < 0)        // Conformant list in a struct
        {
        /* using C++ dynamic_cast to downcast a pointer */
        GSYM_STRUCT *gsym = dynamic_cast<GSYM_STRUCT *>(sym->left_sym->gsym);
        code_size += g_push_cfield_ref(sym, index_on_stack, index_val, &descr_size);
        code_size += g_make_psh (sym, -descr_size + gsym->conformant_size_offset(sym), G_USGN_WSIZE);
        }
    else
        {
        code_size += g_push_sym_ref (sym, index_on_stack, index_val);
        if (!by_ref || sym->typ.dim)  // list size is specified for in params 
                                      // and array params
            {
            list_len = g_get_list_len (sym);
            code_size += g_make_psh_imm (G_USGN_WSIZE, &list_len, ST_LWORD);
            }                        
        else    /* by ref */
            {
            /* note: hidden length is 4 bytes*/
            index_to_len = HIDDEN_LEN_SIZE;
            code_size += g_make_psh (sym, -index_to_len, G_USGN_WSIZE);
            }
        }
            
    code_size += g_gen_bif (F_POP_LIST);
/*
Assume that the stack used is zero after a pop_list (must be an assignment right??)
*/
    cur_stk = 0;
             
    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_pop_list */
 
/*-h-   COUNT   g_pop_set (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - destination set
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_pop_set generates the code to pop a set from the stack.
 *  Must call a built-in whose argument is the address of the set and 
 *  its size.  Returns the size of the code generated in BYTEs.
 *
 *  Revision History:
 *      13-Oct-88   Added code to calculate stack usage
 */

COUNT   g_pop_set (SYMBOL  *sym, BOOL index_on_stack, LCOUNT  index_val)
    {                    
    BOOL    by_ref;
    COUNT   code_size; 
    LWORD   set_len;
    LCOUNT  index_to_len;
         
    if (gen_debug)
        printf ("%sPopping a set\n", indent_text (g_indent++));  
                    
    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);
                          
  /*the size is specified on in-params and all array params*/
    if (!by_ref || sym->typ.dim)
        {
        set_len     = g_get_set_len (sym);
        code_size  += g_make_psh_imm (G_USGN_WSIZE, &set_len, ST_LWORD);
        }
    else    /* by ref */
        {
        /* note: hidden length is 4 bytes*/
        index_to_len = HIDDEN_LEN_SIZE;
        code_size  += g_make_psh (sym, -index_to_len, G_USGN_WSIZE);
        }

    code_size  += g_gen_bif (F_POP_SET);
             
/*
Assume that the stack used is zero after a pop_set (must be an assignment right??)
*/
    cur_stk = 0;

    if (gen_debug)
        g_indent--;
    
    return (code_size);
    } /* g_pop_set */
 

/*-h-   COUNT   g_pop_set_into_ap (symbol, index_on_stack, index_val, dual_ap, ap_len)
 *      SYMBOL  *sym            - destination set
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *      BOOL    swap_set        - whether or not to swap the set data before placing into ap
 *
 *  G_pop_set_into_ap generates the code to pop a set from the stack.
 *  Must call a built-in whose argument is the address of the set and 
 *  its size.  Returns the size of the code generated in BYTEs.
 *
 *  If dual_ap is true, then a different bif is called that pops both a regular
 *    version of the set, and a swapped version.
 *
 */

COUNT   g_pop_set_into_ap (SYMBOL  *sym, BOOL index_on_stack, LCOUNT  index_val, BOOL swap_set)
    {                    
    BOOL    by_ref;
    COUNT   code_size; 
    LWORD   set_len;
    LCOUNT  index_to_len;
    WORD    swap_flag;

    swap_flag = swap_set ? 1 : 0; // BOOL is an INT
         
    if (gen_debug)
        printf ("%sPopping a set\n", indent_text (g_indent++));  
                    
    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);
                          
  /*the size is specified on in-params and all array params*/
    if (!by_ref || sym->typ.dim)
        {
        set_len     = g_get_set_len (sym);
        code_size  += g_make_psh_imm (G_USGN_WSIZE, &set_len, ST_LWORD);
        }
    else    /* by ref */
        {
        /* note: hidden length is 4 bytes*/
        index_to_len = HIDDEN_LEN_SIZE;
        code_size  += g_make_psh (sym, -index_to_len, G_USGN_WSIZE);
        }

    code_size  += g_make_psh_imm (G_WORD_WSIZE, &swap_flag, ST_WORD);
    code_size  += g_gen_bif (F_POP_SET_INTO_AP);
             
/*
Assume that the stack used is zero after a pop_set (must be an assignment right??)
*/
    cur_stk = 0;

    if (gen_debug)
        g_indent--;
    
    return (code_size);
    } /* g_pop_set */
 

/*-h-   COUNT   g_pop_simple (symbol, index_on_stack, index_val, wd_size)
 *      SYMBOL  *sym            - destination 
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *      LCOUNT  wd_size         - word_size of variable being pushed.
 *                                If word_size == 0, call g_word_size() to get
 *                                word size of variable.
 *
 *  G_pop_simple generates the code to pop a non-array, non-string
 *  variable from the stack.  Returns the size of the code generated
 *  in BYTEs.  
 */

COUNT g_pop_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT wd_size)
    {
    BOOL    by_ref;
    COUNT   code_size; 

    if (gen_debug)
        printf ("%sPopping a simple\n", indent_text (g_indent++));

    if (wd_size == 0)
        wd_size = g_word_size(sym->typ.base_typ);

    code_size = 0;
    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {
        if (!index_on_stack) 
            code_size += g_make_pop (sym, index_val, wd_size);
        else
            code_size += g_make_ppx (sym, index_val, wd_size); 
        } 

    else    /* by_ref */
        {
        if (index_on_stack) 
            code_size += g_make_ppx_ind (sym, index_val, wd_size);
        else
            {
            if (index_val == 0)
                code_size += g_make_pop_ind (sym, index_val, wd_size);
            else
                {
                code_size += g_make_psh_imm (G_STK_INTG_WSIZE, &index_val, ST_INTEGER);
                code_size += g_make_ppx_ind (sym, 0, wd_size);
                }
            } 
        } 

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_pop_simple */
 
/*-h-   COUNT   g_pop_simple_into_ap (symbol, index_on_stack, index_val, wd_size, dual_ap)
 *      SYMBOL  *sym            - destination 
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *      LCOUNT  wd_size         - word_size of variable being pushed.
 *                                If wd_size == 0, call g_word_size() to get
 *                                word size of variable.
 *      BOOL    use_swap_op     - indicates whether to use swap version of opcode
 *
 *  G_pop_simple generates the code to pop a non-array, non-string
 *  variable from the stack into an action packet. Because action packets will
 *  remain packed on word boundaries, special unaligned dest pop instructions
 *  may need to be generated.  Returns the size of the code generated
 *  in BYTEs.  
 */

COUNT g_pop_simple_into_ap (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT wd_size, BOOL use_swap_op)
    {
    BOOL    by_ref;
    COUNT   code_size; 


    if (gen_debug)
        printf ("%sPopping a simple into action packet\n", indent_text (g_indent++));

    if (wd_size == 0)
        wd_size = g_word_size(sym->typ.base_typ);

    code_size   = 0;
    by_ref      = ((sym->sym_class == SC_REFPARM) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {
        if (!index_on_stack) 
            code_size += g_make_pop_into_ap (sym, index_val, wd_size, use_swap_op);
        else
            code_size += g_make_ppx (sym, index_val, wd_size, use_swap_op);
        } 

    else    /* by_ref */
        {
        if (index_on_stack) 
            code_size += g_make_ppx_ind (sym, index_val, wd_size);
        else
            {
            if (index_val == 0)
                code_size += g_make_pop_ind (sym, index_val, wd_size);
            else
                {
                code_size += g_make_psh_imm (G_STK_INTG_WSIZE, &index_val, ST_INTEGER);
                code_size += g_make_ppx_ind (sym, 0, wd_size);
                }
            } 
        } 

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_pop_simple_into_ap */
 
/*-h-   COUNT   g_pop_simple_into_array (lval) 
 *
 *      LVAL    *lval           - destination array
 *
 *  g_pop_simple_into_array generates code to pop a simple type into 
 *  an array.  The simple type is copied into each element of the array.
 *  Returns the size of the code generated in BYTEs.         
 * 
 *  Unlike some similar calls, g_pop_simple_into_array calculates the array 
 *  index (if needed) here.  It should not be done in advance. 
 *                         
 *        14-Jun-90    JHP   :  Changed to calculate array index here rather than
 *                              before this is called.  Necessary because adjusting 
 *                              the size of the expression and some other items 
 *                              cannot be done if the index is already on the 
 *                              stack.
 *        23-May-90    JHP   :  Added support for conf/slice arrays
 *        12-Dec-88    JTM   :  Fixed processing of multi-dimensional string and
 *                              list arrays
 *        04-OCT-88    NDG   :  add processing of array of strings 
 *        13-sep-88    NDG   :  in case of an array of lists push the number of
 *                              array elements on the stack 
 */

COUNT   g_pop_simple_into_array (LVAL    *lval)
{    
    WORD    bif;
    COUNT   set_len;
    COUNT   code_size; 
    TDEF    typ;
    BOOL    index_on_stack;
    LCOUNT  index_val;
         
    if (gen_debug)
        printf ("%sPopping a simple into an array\n", 
                indent_text (g_indent++));

    typ = lval->typ;
    code_size = 0;

  /* 
   * If the expression is a list, set, or string, the expression must be sized  
   * to the size of the array size element before the assignment can be made.   
   * This must be done before the index calculation that follows.   
   */

    code_size += adj_simple_size (lval); 

  /*push size info for sclr to array bif*/
    if (is_list_type(typ.base_typ))
        code_size  += push_n_arr_elems (lval);
    else if (is_set_type(typ.base_typ))
        {
        set_len     = g_get_set_len (lval->sym);
        code_size  += g_make_psh_imm (G_WORD_WSIZE, &set_len, ST_WORD);
        }
     else if (is_string_type(typ.base_typ))
        code_size  += push_n_arr_elems (lval);
 
    code_size += push_array_index (lval, &index_on_stack, &index_val);
    code_size += g_push_sym_ref (lval->sym, index_on_stack, index_val);

    code_size += push_arr_size (lval, NO);

    bif = get_sclr_to_arr_bif (lval->sym->typ.base_typ); 

    code_size += g_gen_bif (bif);
/*
This routine can only get called by g_gets and it is assumed that the BIF behaves
correctly
*/
    cur_stk = 0;   
    if (gen_debug)
        g_indent--;

    return (code_size);

} /* g_pop_simple_into_array */
 
/*-h-   INT adj_simple_size (lval) 
 * 
 *      LVAL        *lval       - lval to assign into 
 * 
 *      adj_simple_size adjusts the size of a simple type to be the same 
 *      as the element size of the array in lval.  This only needs to be 
 *      done for lists, sets, and strings (other types are always the same 
 *      size).  The size of the generated code is returned (in bytes)
 */ 
 
INT adj_simple_size (LVAL *lval)
{ 
    TDEF    typ; 
    INT     code_size;
    COUNT   list_len;  
    COUNT   set_len;
    COUNT   string_len;  
 
    typ = lval->typ;
    code_size = 0;

    if (is_list_type(typ.base_typ))
        {
        list_len    = g_get_list_len (lval->sym);
        code_size  += g_make_psh_imm (G_WORD_WSIZE, &list_len, ST_WORD);
        code_size  += g_gen_bif (F_FIX_LIST_ON_STK); 
        }
    else if (is_set_type(typ.base_typ))
        {
        set_len     = g_get_set_len (lval->sym);
        code_size  += g_make_psh_imm (G_WORD_WSIZE, &set_len, ST_WORD);
        code_size  += g_gen_bif (F_ADJUST_SET_SIZE);
        }
    else if (is_string_type(typ.base_typ))
        {
        string_len  = lval->sym->size;
        code_size  += g_make_psh_imm (G_WORD_WSIZE,&string_len, ST_WORD);
        code_size  += g_gen_bif (F_ADJUST_STR_SIZE);
        }
 
    return (code_size); 
 
}

/*-h-   COUNT   g_pop_string (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - destination string
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_pop_string generates the code to pop a string off of the stack.
 *  Str_pop needs absolute address of dest string.  Returns size of
 *  code generated in BYTEs.
 *                   
 * Revision History:
 *      13-Oct-88   Added code to compute stack usage
 */

COUNT   g_pop_string (SYMBOL  *sym, BOOL index_on_stack, LCOUNT  index_val)
    {
    COUNT   code_size;
    LWORD   descr_size;

    if (gen_debug)
        printf ("%sPopping a string\n", indent_text (g_indent++));

    code_size = 0;
          
    if (sym->field_offset < 0)        // Conformant string in a struct
        code_size = g_push_cfield_ref(sym, index_on_stack, index_val, &descr_size);
    else
        code_size = g_push_sym_ref (sym, index_on_stack, index_val);
                
    code_size  += g_make_str_op (T_POP_C);
                    
    if (gen_debug)
        g_indent--;

/* Assume that a string will only be popped as the last thing in an expression */
    cur_stk = 0;

    return (code_size);
    } /* g_pop_string */


/*-h-   COUNT   g_push_struct_descr (lval)
 * 
 *      LVAL    *lval           - struct lval
 *
 *  Generates code to push a struct descriptor on the stack.  
 *  Returns size of code generated in BYTEs.
 *
 *  NOTE: Currently, this function pushes the address of the struct descriptor 
 *        and the address of the struct.  It also assumes that the protocol 
 *        for user routine argument passing has structs coming over as a 1-D 
 *        conformant arrays.  This is valid for structs that are not arrays 
 *        and for 1-D conformant structs.   
 *
 *  IMPORTANT: 
 *        Arrays of dimension >= 2 of conformant structs are not handled yet.
 */

COUNT g_push_struct_descr (LVAL *lval)
{
    if (gen_debug)
        printf ("%sPushing a struct descriptor\n", indent_text (g_indent++));

    // Push address of struct descriptor
    COUNT code_size = g_make_pea (lval->sym, -CONF_DESCR_SIZE_1D_ARRAY);  

    if (gen_debug)
        g_indent--;

    return (code_size);
} 


/*-h-   COUNT   g_push_struct (lval, index_on_stack, index_val)
 * 
 *      LVAL    *lval           - struct lval
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_struct generates the code to push a struct on the stack.
 *  Returns the size of the code generated in BYTEs.
 */

COUNT g_push_struct (LVAL *lval, BOOL index_on_stack, LCOUNT index_val)
{
    if (gen_debug)
        printf ("%sPushing a struct\n", indent_text (g_indent++));

    // Push address of struct
    COUNT code_size = g_push_sym_ref (lval->sym, index_on_stack, index_val);

    if (gen_debug)
        g_indent--;

    return (code_size);
} 
 

/*-h-   COUNT   g_push_array (lval, index_on_stack, index_val)
 * 
 *      LVAL    *lval           - array lval
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_array generates the code to push an array on the stack.
 *  Arrays here (in expressions) are pushed as size in BYTEs and an
 *  address.  Returns the size of the code generated in BYTEs.
 */

COUNT   g_push_array (LVAL *lval, BOOL  index_on_stack, LCOUNT  index_val)
{
    COUNT   code_size;
         
    if (gen_debug)
        printf ("%sPushing an array\n", indent_text (g_indent++));

  /*push the address of the array*/
    code_size  = g_push_sym_ref (lval->sym, index_on_stack, index_val);

  /*push the size of the array*/ 
    code_size += push_arr_size (lval, NO);

    if (gen_debug)
        g_indent--;

    return (code_size);
} /* g_push_array */
 
/*-h-   COUNT   g_push_array_ref (lval, parm, index_on_stack, index_val)
 * 
 *      LVAL    *lval           - array to pass by reference 
 *      SYMBOL  *parm           - parameter symbol
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_array_ref generates the code to push an array by reference 
 *  on the stack.  Returns size of code generated in BYTEs.
 * NOTE:
 *      JHP     24-MAY-90   added support for conf/slice arrays
 *      JTM     06-JUN-88   Added logic to correctly push arrays of strings and
 *                          lists onto the stack.
 */

COUNT   g_push_array_ref (LVAL *lval, SYMBOL  *parm, BOOL index_on_stack, LCOUNT
                          index_val, BOOL in_queue)
    {     
    BOOL    is_list;
    BOOL    is_set;  
    LCOUNT  set_len;
    LCOUNT  list_len;
    SYMBOL  *sym;
          
    COUNT code_size;

    if (gen_debug)
        printf ("%sPushing an array by reference\n", indent_text (g_indent++));
                   
    sym = lval->sym;

  /*push the address of the array*/
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);
                                                 
  /*if the parameter is conformant*/ 
    if (parm->flags & ST_CONF_ARR) 
        { 
      /*push the conformant descriptor and check any specified dimensions*/
        code_size += push_conf_descr (lval, parm, in_queue);
        } 
    else /* normal parameter */ 
        {
      /*if the lval is a conf/slice*/
        if ((lval->typ.dim->hi * lval->typ.dim->size) == 0)
            { 
          /*check the size vs the declared size of the parameter*/
            code_size += push_arr_size (lval, in_queue);

            // Pretend the parameter is a multisite declaration so that
            // the check size will match correctly with the multisite arg.
            if (in_queue && is_multisite_type(lval->typ.base_typ))
                code_size += g_make_chk_size (MAX_SITES * parm->typ.dim->hi * parm->typ.dim->size); 
            else
                code_size += g_make_chk_size (parm->typ.dim->hi * parm->typ.dim->size); 
            code_size += g_make_clr (G_INTG_WSIZE); 
            } 
        }
        
/* If the object being pushed by reference is an array of lists or sets, push the
   max size of the list or set onto the stack. The size is known by the compiler 
   except for simple (non-array) sets and lists passed by reference.  Arrays  
   must be specified with a size even when passed by reference */

    is_list = is_list_type(sym->typ.base_typ);
    is_set  = is_set_type(sym->typ.base_typ);

    if (is_set) 
        if (is_ref_arg(sym->sym_class) && !sym->typ.dim) 
            code_size += g_make_psh (sym, -HIDDEN_LEN_SIZE, G_INTG_WSIZE);
        else  
            {
            set_len     = g_get_set_len (sym);
            code_size  += g_make_psh_imm (G_INTG_WSIZE, &set_len, ST_INTEGER);
            }

    if (is_list)
        if (is_ref_arg(sym->sym_class) && !sym->typ.dim)
            code_size   += g_make_psh (sym, -HIDDEN_LEN_SIZE, G_INTG_WSIZE);
        else  
            {
            list_len = g_get_list_len (sym);
            code_size   += g_make_psh_imm (G_INTG_WSIZE, &list_len, ST_INTEGER);
            }

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_array_ref */

 
/*-h-   COUNT   g_push_constant (e_type, value, tdef)
 *      LEX_VAL e_type  - type of constant
 *      VAL     value   - value of constant
 *      TDEF    tdef    - type definition
 *
 *  G_push_constant generates the code to push a constant on the stack.
 *  Returns the size of the code generated in BYTEs.
 */

COUNT   g_push_constant (LEX_VAL e_type, VAL  value, TDEF    tdef)
    {
    COUNT       code_size; 
    COUNT       i;    
    TEXT        msg[80];
    COUNT       set_bit_len;
    COUNT       set_wd_len;
    TEXT        *str;
    SYMBOL      *sym;
    DOUBLE      temp_d;
    FLOAT       temp_f;
    WORD        temp_w;

    if (gen_debug)
        printf ("%sPushing a constant\n", indent_text (g_indent++));

    code_size = 0;
       
    switch (e_type)  
        {
        case L_BCON:
            temp_w     = (WORD) (value.vals.val);
            code_size += g_make_psh_imm (G_BOOL_WSIZE, &temp_w, ST_BOOLEAN);
            break;

        case L_ECON:
            code_size += g_make_psh_imm (G_INTG_WSIZE, &value.vals.val, ST_INTEGER);
            break;

        case L_ICON:  
            switch (simple_type(tdef.base_typ))
                {
                case ST_WORD:
                    temp_w      = (WORD) value.vals.val;
                    code_size  += g_make_psh_imm (G_WORD_WSIZE, &temp_w, tdef.base_typ);
                    break; 
                        
                case ST_SHORT: 
                    temp_w      = (WORD) value.vals.val;            
                    code_size += g_make_psh_imm (G_SHORT_WSIZE, &temp_w, tdef.base_typ);                      
                    break ;
   
                case ST_LWORD:
                case ST_INTEGER:
                case ST_OBJECT:
                    code_size += g_make_psh_imm (G_INTG_WSIZE, &value.vals.val, tdef.base_typ);
                    break;

                case ST_FLOAT:
                    temp_f = (FLOAT) value.vals.val;
                    code_size += g_make_psh_imm (G_FLT_WSIZE, &temp_f, tdef.base_typ);
                    break;

                case ST_DOUBLE:
                    temp_d = (DOUBLE) value.vals.val;
                    code_size += g_make_psh_imm (G_DBL_WSIZE, &temp_d, tdef.base_typ);
                    break;

                default:
                    sprintf (msg, "bad type: %lx (g_push_constant)", tdef.base_typ);
                    g_panic (msg);
                    break; 
                }
            break;

        case L_FCON:
            if (tdef.base_typ == ST_FLOAT)
                {
                temp_f = (FLOAT) value.vals.dn;
                code_size += g_make_psh_imm (G_STK_FLT_WSIZE, &temp_f, tdef.base_typ);
                }
            else
                code_size += g_make_psh_imm (G_STK_DBL_WSIZE, &value.vals.dn, tdef.base_typ);
            break;
    
        case L_SCON:
            sym = get_string_sym (value.vals.str.sptr, value.vals.str.slen);
                                             
            code_size += g_make_pea (sym, 0);

            // Tell string routines that this is a reference.
            // Top word of temp_lw is YES, bottom word is 0 for clean gdmps.
            temp_w = YES;  
            code_size  += g_make_psh_imm (G_WORD_WSIZE, &temp_w, ST_WORD);

            if (gen_debug)
                {
                printf ("%sString @ <%08X> => ", indent_text (g_indent),
                                                (unsigned int)g_find_offset (sym));

                str = value.vals.str.sptr;
                for (i = value.vals.str.slen; 0 <= --i; )
                    printf ("%c", *str++); 

                printf ("\n");
                }      
            break;  

        case X_SETCON: 
            /* push set */
            set_bit_len = value.vals.set.setlen;
            set_wd_len  = bit_to_word (set_bit_len); 
            code_size  += g_make_psh_imm (set_wd_len, value.vals.set.setptr, ST_WORD);

            /* push length in bits (msb is extend flag) */
            if (value.vals.set.extend)
                set_bit_len |= 0x8000;
            code_size  += g_make_psh_imm (G_WORD_WSIZE, &set_bit_len, ST_WORD);
            break;  

        case X_LISTCON: 
            sym = get_list_sym (value.vals.list.listptr, 
                                value.vals.list.list_len);
                                             
            code_size += g_make_pea (sym, 0);
            break;

        default:
            sprintf (msg, "bad constant type: %d (g_push_constant)", e_type);
            g_panic (msg);
            return (0);
        }

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_constant */
 

/*-h-   COUNT   g_push_dummy (typ, s )
 *      TDEF    typ     - typ of thing to push
 *      STMT    *s      - pointer to stmt that currently declares the func
 *
 *  G_push_dummy pushes a zero argument for the typ specified in typ.
 *  Returns size of code generated in BYTEs.
 */

COUNT   g_push_dummy (TDEF typ, STMT *s)
    {
    COUNT       code_size; 
    LWORD       imm_flag;
    LWORD       size;
    COUNT       size_w;
    WORD        zero = 0;
    DIM_LIST    *dim;

    code_size   = 0;
    imm_flag    = 0x80000000;

    if (typ.dim)   /* array */
        {       
        if (gen_debug)
            printf ("%sPushing a dummy array\n", indent_text (g_indent++));
      
            size =  typ.dim->hi * typ.dim->size ;       
 
          /*find the minimum size if its a conformant*/
            if (!size) 
                { 
                size = 1; 
                for (dim = typ.dim; dim; dim = dim->next) 
                    {
                    if (dim->hi) 
                        size *= dim->hi; 
                    if (!dim->next) 
                        size *= dim->size; 
                    } 
                }

            /* allocate size words on the stack for the array  */
            code_size += g_make_psh_imm_zeroes (size/2);
            code_size += g_make_psh_imm (G_INTG_WSIZE, &imm_flag, ST_INTEGER);
            code_size += g_make_psh_imm (G_INTG_WSIZE, &size, ST_INTEGER);      

        }
    else
        {
        switch (typ.base_typ)
            {
            case ST_LIST:  
            case ST_PIN_LIST:  
                if (gen_debug)
                    printf ("%sPushing a dummy list\n", 
                            indent_text (g_indent++));
                         
                if ( s )
                   {
                    if (s->typ.subr.return_len) 
                        size_w =  (COUNT) ( s->typ.subr.return_len/2  - 1 ); 
                    else
                        size_w = 1;
                    code_size += g_make_psh_imm_zeroes (size_w );
                    code_size += g_make_psh_imm (G_WORD_WSIZE, &size_w, ST_WORD);   
                    size_w += 1;
                    code_size += g_make_psh_imm (G_WORD_WSIZE, &size_w, ST_WORD);     
                    code_size += g_make_psh_imm (G_INTG_WSIZE, &imm_flag, ST_INTEGER);     
                   }
                break;

            case ST_SET:  
                if (gen_debug)
                    printf ("%sPushing a dummy set\n", 
                            indent_text (g_indent++));
                
                if ( s )   
                   {
                    if (s->typ.subr.return_len)
                        size = s->typ.subr.return_len ;     
                    else 
                        size = 16;

                    size_w = (COUNT)size ;
                 /* convert the size_w from bits to bytes */
                    size = ( size + 15 ) / 16  ;
                    code_size += g_make_psh_imm_zeroes (size);
                    code_size += g_make_psh_imm (G_WORD_WSIZE, &size_w, ST_WORD);   
                   }
                break;

            case ST_STRING:  
                if (gen_debug)
                    printf ("%sPushing a dummy string\n", 
                            indent_text (g_indent++));
                
                if ( s )
                   {
                    if (s->typ.subr.return_len)
                        size_w = ( (COUNT) s->typ.subr.return_len/2 - 1) ;      
                    else
                        size_w = 1;
                    code_size += g_make_psh_imm_zeroes( size_w );   
                /*  now place the size_w into the maxlen byte in bytes ; 0 for len ) 
                 *  size_w = ( size_w * 2 ) * 256     
                 */   
                    if ( size_w == 128   )     
                       // gnu warns overflow in assignment, (COUNT) 0xff00 is -256
                       // (COUNT)0xff00 stills gives warning here but not in small test case?
                       // the test case yields -256 with or without cast (6.9 and gnu)

                       //size_w = 0xff00 ;
                         size_w = -256;
                    else
                       size_w = size_w * 512 ;  
                    code_size += g_make_psh_imm (G_WORD_WSIZE, &size_w, ST_WORD);

                /*  push ref_flag = 0 */
                    code_size += g_make_psh_imm (G_WORD_WSIZE, &zero, ST_WORD);
                   }
                break; 
        
            case ST_STRUCT:  
                if (gen_debug)
                    printf ("%sPushing a dummy struct\n", 
                            indent_text (g_indent++));
                if (s)   
                    {
                    if (s->typ.subr.return_len)
                        size = s->typ.subr.return_len;     
                    else 
                        size = 0;

                    /* allocate size words on the stack for the struct  */
                    code_size += g_make_psh_imm_zeroes (size/2);
                    code_size += g_make_psh_imm (G_INTG_WSIZE, &imm_flag, ST_INTEGER);
                    code_size += g_make_psh_imm (G_INTG_WSIZE, &size, ST_INTEGER);      
                    }
                break;

            default:
                if (gen_debug)
                    printf ("%sPushing a dummy scalar\n", 
                            indent_text (g_indent++));        
                if ( typ.base_typ )
                    code_size += g_make_psh_imm_zeroes (g_word_size (typ.base_typ));
            } 
        }

    if (gen_debug)      
        {
        g_indent--;
        printf ("\n");
        }

    return (code_size);
    } /* g_push_dummy */

/*-h-   COUNT   g_push_list (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - array to push
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_list generates the code to push a list on the stack. 
 *  Lists are pushed by reference.  Returns the size of the code 
 *  generated in BYTEs.
 *
 *  Note:  The size of a list is contained in the 0th element of the 
 *          list so it does not have to be pushed (as with arrays).
 */

COUNT   g_push_list (SYMBOL  *sym, BOOL index_on_stack, LCOUNT  index_val)
    {
    COUNT   code_size;
    LWORD   descr_size;
         
    if (gen_debug)
        printf ("%sPushing a list\n", indent_text (g_indent++));

    if (sym->field_offset < 0)        // Conformant list in a struct
        code_size = g_push_cfield_ref(sym, index_on_stack, index_val, &descr_size);
    else
        code_size = g_push_sym_ref (sym, index_on_stack, index_val);
       
    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_list */
 
/*-h-   COUNT   g_push_list_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - array to push reference for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_list generates the code to push a list by reference 
 *  on the stack.  Returns size of code generated in BYTEs.
 */

COUNT   g_push_list_ref (SYMBOL  *sym, BOOL index_on_stack, LCOUNT  index_val)
    {                                             
    COUNT   code_size;
    LCOUNT  list_len;

    if (gen_debug)
        printf ("%sPushing a list by reference\n", indent_text (g_indent++));
                   
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);

    /* push list length in elements as a hidden parameter */

  /*if current size is only on the stack as a hidden parameter*/
    if (is_ref_arg(sym->sym_class) && !sym->typ.dim)
        code_size   += g_make_psh (sym, -HIDDEN_LEN_SIZE, G_INTG_WSIZE);
    else  
        {
        list_len = g_get_list_len (sym);
        code_size   += g_make_psh_imm (G_INTG_WSIZE, &list_len, ST_INTEGER);
        }
        
    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_list_ref */
 
/*-h-   COUNT   g_push_set (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - set to push
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_set generates the code to push a set on the stack followed
 *  by the size in bits.  Returns the size of the code generated in
 *  BYTEs.  
 *
 *  Note: If the set was passed by reference, a built-in is called
 *        after pushing the the size of the set at sym->offset - 4
 *        and the address at sym->offset.
 */

COUNT   g_push_set (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)
    {
    BOOL    by_ref;
    COUNT   code_size;
    WORD    set_len;
    WORD    set_size;
    LCOUNT  index_to_len;

    if (gen_debug)
        printf ("%sPushing a set\n", indent_text (g_indent++));

    code_size = 0;
    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {  
        /* push set */
        set_size = g_get_set_wd_size (sym);

        if (!index_on_stack)
            code_size += g_make_psh (sym, index_val, set_size);

        else
            code_size += g_make_psx (sym, 0, set_size);     
    
        /* push length of set in bits */  
        set_len     = g_get_set_len (sym);
        code_size  += g_make_psh_imm (G_WORD_WSIZE, &set_len, ST_WORD);
        }

    else    /* by_ref */
        {
        /* push sym offset */
        code_size  += g_push_sym_ref (sym, index_on_stack, index_val);

        /*push set size -- size is known for arrays, but not for simples*/
        if (sym->typ.dim) 
            {
            LWORD setLen = g_get_set_len (sym);
            code_size  += g_make_psh_imm (G_USGN_WSIZE, &setLen, ST_LWORD);
            } 
        else /* must get size from hidden parameter on stack */
            {
            /*hidden length is 4 bytes*/
            index_to_len = HIDDEN_LEN_SIZE;
            code_size  += g_make_psh (sym, -index_to_len, G_USGN_WSIZE);
            }
        
        /* call bif to push set */                                 
        code_size  += g_gen_bif (F_PUSH_SET);
        } 

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_set */
 
/*-h-   COUNT   g_push_set_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - set to push reference for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_set generates the code to push a set by reference on the 
 *  stack, then the set size in bits.  Returns the size of the 
 *  code generated in BYTEs.  
 *
 *  Note:  If the set was passed by reference, the size of the set
 *         is at sym->offset - 4
 */

COUNT   g_push_set_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)

    {                          
    
                     
    COUNT   code_size;
    LCOUNT  set_len;

    if (gen_debug)
        printf ("%sPushing a set by reference\n", indent_text (g_indent++));
       
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);
       
    /* push set size in bits */

  /*if non-array reference parameter*/
    if (is_ref_arg(sym->sym_class) && !sym->typ.dim)
        code_size += g_make_psh (sym, -HIDDEN_LEN_SIZE, G_INTG_WSIZE);
    else  /* size is known */
        {
        set_len     = g_get_set_len (sym);
        code_size  += g_make_psh_imm (G_INTG_WSIZE, &set_len, ST_INTEGER);
        }
        
    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_set_ref */
 
/*-h-   COUNT   g_push_simple (symbol, index_on_stack, index_val, wd_size)
 *      SYMBOL  *sym            - simple to push
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *      LCOUNT  wd_size       - word_size of variable being pushed.
 *                                If wd_size == 0, call g_word_size() to get
 *                                word size of variable.
 *
 *  G_push_simple generates the code to push a non-array, non-string
 *  variable on the stack.  Returns the size of the code generated in
 *  BYTEs.
 */

COUNT g_push_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT wd_size)
    {
    BOOL    by_ref;
    COUNT   code_size;

    if (gen_debug)
        printf ("%sPushing a simple\n", indent_text (g_indent++));

    if (wd_size == 0)
        wd_size = g_word_size(sym->typ.base_typ);

    code_size = 0;
    by_ref = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {
        if (!index_on_stack) 
            code_size += g_make_psh (sym, index_val, wd_size);
        else
            code_size += g_make_psx (sym, index_val, wd_size); 
        } 

    else    /* by_ref */
        {
        if (index_on_stack) 
            code_size += g_make_psx_ind (sym, index_val, wd_size);
        else
            {
            if (index_val == 0)
                code_size += g_make_psh_ind (sym, index_val, wd_size);
            else
                {
                code_size += g_make_psh_imm (G_INTG_WSIZE, &index_val, ST_INTEGER);
                code_size += g_make_psx_ind (sym, 0, wd_size);
                }
            } 
        } 

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_simple */
 
/*-h-   COUNT   g_push_simple_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - simple to push reference for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_simple generates the code to push a non-array, non-string
 *  variable by reference on the stack.  Returns the size of the code 
 *  generated in BYTEs.
 */

COUNT   g_push_simple_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)

    {     
    
          
    COUNT code_size;

    if (gen_debug)
        printf ("%sPushing a simple by reference\n", indent_text (g_indent++));
                   
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_simple_ref */
 
/*-h-   COUNT   g_push_string (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - string to push
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_string generates the code to push a string on the stack.
 *  Note: Strings are pushed by reference.  Returns the size of the
 *  code generated in BYTEs.
 */

COUNT   g_push_string (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)
    {
    COUNT   code_size;
    LWORD   descr_size;
    WORD    temp_w;

    if (gen_debug)
        printf ("%sPushing a string\n", indent_text (g_indent++));
                    
    if (sym->field_offset < 0)        // Conformant string in a struct
        code_size = g_push_cfield_ref(sym, index_on_stack, index_val, &descr_size);
    else
        code_size = g_push_sym_ref (sym, index_on_stack, index_val);

    temp_w      = YES;   /* indicates string REFERENCE */

    code_size  += g_make_psh_imm (G_WORD_WSIZE, &temp_w, ST_WORD);
       
    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_string */
 
/*-h-   COUNT   g_push_string_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - string to push reference for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_simple_ref generates the code to push string variable by 
 *  reference on the stack.  Returns the size of the code generated 
 *  in BYTEs.
 */

COUNT   g_push_string_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)

    {     
    
          
    COUNT code_size;

    if (gen_debug)
        printf ("%sPushing a string by reference\n", 
                indent_text (g_indent++));
                   
    code_size = g_push_sym_ref (sym, index_on_stack, index_val);

    if (gen_debug)
        g_indent--;

    return (code_size);
    } /* g_push_string_ref */
 
/*-h-   COUNT   g_push_sym_ref (symbol, index_on_stack, index_val)
 *      SYMBOL  *sym            - symbol to push offset of array index for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *
 *  G_push_sym_ref generates the code to push the reference to symbol
 *  on the stack.  Returns the size of the code generated in BYTEs.
 */

COUNT   g_push_sym_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val)
    {
    BOOL    by_ref;
    COUNT   code_size; 
    TDEF    tdef;

    code_size       = 0;
    tdef.dim        = (DIM_LIST *)NULL;
    tdef.base_typ   = ST_INTEGER; 
    by_ref          = (is_ref_arg(sym->sym_class) || (sym->flags & ST_CONF_ARR));

    if (!by_ref)
        {
        code_size += g_make_pea (sym, index_val);  

        if (index_on_stack)
            code_size  += g_make_mathbool_op (T_ADD, tdef); 
        }
    else    /* by_ref */
        {
        if (!index_on_stack && (index_val == 0)) 
            code_size += g_make_psh (sym, index_val, G_INTG_WSIZE);

        else    /* index_on_stack (or need one) */
            { 
            if (!index_on_stack)
                code_size += g_make_psh_imm (G_INTG_WSIZE, &index_val, ST_INTEGER);

            code_size  += g_make_psh (sym, 0, 2);
            code_size  += g_make_mathbool_op (T_ADD, tdef);
            } 
        }
    return (code_size);
    } /* g_push_sym_ref */ 
 
/*-h-   INT push_n_arr_elems (lval) 
 * 
 *      LVAL    *lval       - lval to push element count of 
 * 
 *      push_n_arr_elems pushes the number of elements in the specified array  
 *      on the stack.  It returns the number of bytes of generated code. 
 */ 
 
INT push_n_arr_elems (LVAL *lval)
{ 

    LWORD       size; 
    DIM_LIST    *dim;
    INT         code_size; 
    LWORD       n_elem;
    LWORD       sym_size;
 
    code_size = 0;
 
    dim = lval->typ.dim; 
    if (!dim) 
        g_panic ("No dimensions in push_n_arr_elems"); 

    size = dim->hi * dim->size; 
 
    if (size)  
        {
        n_elem = size / lval->sym->size;
        code_size += g_make_psh_imm (G_INTG_WSIZE, &n_elem, ST_INTEGER); 
        }
    else  
        { 
      /*calculate the number of elements by: (arr_size / element_size) */ 
        sym_size = lval->sym->size;
        code_size += g_make_psh_imm (G_INTG_WSIZE, &sym_size, ST_INTEGER);
        code_size += push_arr_size (lval, NO); 
        code_size += g_make_mathbool_op (T_DIV, integer_typ);
        }
 
    return (code_size); 
}

/*-h-   INT push_arr_size (lval, in_queue) 
 * 
 *      LVAL    *lval       - lval to push size of
 *      BOOL    in_queue    - is the code part of a queue instruction
 * 
 *      push_arr_size pushes the size of the specified array on the stack. 
 *      It returns the number of bytes of generated code. 
 */ 
 
INT push_arr_size (LVAL *lval, BOOL in_queue)
{ 

    LWORD       size; 
    DIM_LIST    *dim, *tmp_dim;
    INT         code_size; 
    INT         dim_num;
    BOOL    flag_bool;
    WORD    flag_val;
    SYMBOL  *sym_ptr;
 
    sym_ptr =  lval->sym;
    flag_val =  sym_ptr->flags;
    flag_bool =  ((flag_val & ST_CONF_ARR) != 0);

    code_size = 0;
 
    dim = lval->typ.dim; 
    if (!dim) 
        g_panic ("No dimensions in push_arr_size"); 

    // If ms and in_queue, skip the multisite dimension
    if (in_queue && is_multisite_type(lval->typ.base_typ) && (tmp_dim = lval->typ.dim->next)) 
        size = tmp_dim->hi * tmp_dim->size;
    else
        size = dim->hi * dim->size; 
 
  /*if array size is known*/
    if (size) 
        {
      /*push known size*/
        code_size += g_make_psh_imm (G_INTG_WSIZE, &size, ST_INTEGER); 
        } 
  /*else if there is an expression to calculate the size (slice)*/
    else if (lval->size) 
        { 
      /*evaluation the size expression*/
        code_size += g_tree (lval->size); 
        }
  /*else if its a conformant*/
    else if (flag_bool)
        { 
      /*calculate which dimension in the conformant it is*/
        dim_num = calc_dim_num (lval); 
 
      /*if its the whole array*/
        if (dim_num == 0)   
            {            
          /*push the size from the descriptor*/
            code_size += g_make_psh (lval->sym, -conf_descriptor_size (sym_ptr->typ.dim), 
                                    G_INTG_WSIZE); 
            }
        else /* not entire array */ 
            {
          /*use the conf size operator to calculate the size*/
            code_size += g_make_conf_size (dim_num, lval->sym); 
            }
        } 
    else /* non-conformant w/out size info -- error */
        g_panic ("No size information for conf/slice array in push_arr_size"); 

    return (code_size); 
}

/*-h-   INT calc_dim_num (lval) 
 * 
 *      LVAL        *lval       - lval whose dimension is desired 
 * 
 *      calc_dim_num returns the dimension of the index into lval.  This is 
 *      obtained by comparing the dimension list of the lval with the 
 *      dimension list of its originating symbol.  Zero is returned if lval 
 *      is the entire array, 1 is returned for sym[n], 2 for sym[n,n] and 
 *      so on. 
 */ 
 
INT calc_dim_num (LVAL *lval)
{ 
    INT         sym_dims; 
    INT         lval_dims; 
    DIM_LIST    *dim;
    SYMBOL  *sym_ptr;
 
    sym_ptr =  lval->sym;
    sym_dims = 0;
    for (dim = sym_ptr->typ.dim; dim; dim = dim->next) 
        sym_dims++; 
 
    lval_dims = 0; 
    for (dim = lval->typ.dim; dim; dim = dim->next) 
        lval_dims++; 
 
    return (sym_dims - lval_dims); 
} 
 
/*-h-   INT push_array_index (lval, index_on_stack, index_val) 
 * 
 *      LVAL    *lval               - variable whose index is desired
 *      BOOL    *index_on_stack     - Returns TRUE if index left on stack 
 *      LCOUNT  *index_val          - Returns Positive if should be added to array 
 *                                    offset, 0 if no array offset 
 * 
 *      push_array_index examines the lval and handles its index if necessary. 
 *      If there is no index expression, index_on_stack == FALSE, and  
 *      index_val == 0.  If the index is an expression, index_on_stack is TRUE 
 *      and index_val is 0.  If the index is a constant expression,  
 *      index_on_stack is FALSE, and index_val is the value to be added to the 
 *      array address to obtain the correct position in the array.
 */ 
 
INT push_array_index (LVAL *lval, BOOL *index_on_stack, LCOUNT *index_val)
{
    INT     code_size; 
 
    code_size = 0;

  /*offset for array index (on stack) */
    if (lval->offset)
        {
      /*optimize for constant index expression */ 
        if (is_const (lval->offset->e_type)) 
            {
            *index_on_stack  = NO; 
            *index_val       = lval->offset->value.vals.val;
            }
        else /* index is not a constant, so calculate it */
            { 
            if (gen_debug)    
                {
                printf ("%spush_array_index: Generating index expr\n", 
                        indent_text (g_indent));
                g_indent++;
                }

            code_size       += g_tree (lval->offset);
            *index_on_stack  = YES;
            *index_val       = 0; 
            /* index_val is 0 (zero) because it has already been
                calculated on the stack */

            if (gen_debug)
                {
                printf ("%sShould be checking individual indices...\n",
                         indent_text (g_indent));
                printf ("\n"); 
                g_indent--;
                }
            }
        }
    /* no index (on stack) */
    else 
        {
        *index_on_stack  = NO;
        *index_val       = 0;
        }

    return (code_size); 
}


/*-h-   COUNT g_push_cfield_ref(SYMBOL *sym, BOOL index_on_stack, 
 *                              LCOUNT index_val, LWORD *descr_size)
 *      SYMBOL  *sym            - symbol to push offset of array index for
 *      BOOL    index_on_stack  - whether or not array reference
 *      LCOUNT  index_val       - if !index_on_stack, add this to symbol
 *                                offset (for constant index)
 *      LWORD   *descr_size     - descriptor size
 *
 *  g_push_cfield_ref generates the code to push the reference to symbol
 *  on the stack.  Returns the size of the code generated in BYTEs.
 */

COUNT g_push_cfield_ref(SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, 
                        LWORD *descr_size)
    {
    TDEF        tdef;
    COUNT       code_size = 0;
    /* Using C++ dynamic_cast to downcast a class pointer */
    GSYM_STRUCT *gsym = dynamic_cast<GSYM_STRUCT *>(sym->left_sym->gsym);
    /* must check if gsym is null */
    if (!gsym)
        {
            fprintf(stderr, "Warning: in g_push_conf_field_ref() of gen_expr.c\n");
            fprintf(stderr, "\t gsym is not a GSYM_STRUCT object.\n");
            return code_size;
        }

    tdef.dim      = (DIM_LIST *)NULL;
    tdef.base_typ = ST_INTEGER; 
        
    // NOTE: Could later optimize first conformant field since it's offset is
    //   constant and equals size of non-conformant fields (= gsym->get_size)

    // BOBG: Make sure descr_size is working properly and is needed. 
    //       What about the case when index_on_stack is NO?
    *descr_size = cstruct_descriptor_size(gsym);
    if (index_on_stack)
        *descr_size += CONF_DESCR_SIZE_1D_ARRAY;
    else
        code_size += g_make_psh_imm(G_INTG_WSIZE, &index_val, ST_INTEGER);

    code_size += g_make_psh(sym, 0, 2);   // Push address of array of conf structs
    code_size += g_make_mathbool_op(T_ADD, tdef);

    return (code_size);
    }
