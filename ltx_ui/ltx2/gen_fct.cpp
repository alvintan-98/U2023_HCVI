/*  gen_fct.c -- Code generator function routines (user and built-in).
 *
 *  This source file is the property of LTX Corporation.
 *
 *             Copyright 1984-1991, LTX Corporation
 *
 *
 *      REVISION HISTORY   : most recent first
 *
 *       05-23-02   ming    Changed IN_CONF_INFO to use LL. -- ALIGNMENT project
 *       03-11-02   phud    Used dynamic_cast to downcast class pointers.
 *       Mar-21-95  jfs    : fixed bug in g_bif_proc to handle calling bifs
 *                              as procedures. spr5933
 *       01/01/95    Ken     Broke up long dereference chain for gnu 94q4 compiler quirk
 *       09/11/92   jfs    : added generation of trap_eol to g_bif_proc ()
 *       12-Jan-92  JHP    : further changed g_user_proc_end() to insure that
 *                           the procedure's symbol is actually the procedures
 *                           declaration.  This is NOT the case when a procedure
 *                           with the same name as an existing global is added.
 *       11-Jan-90  JHP    : changed g_user_proc_end() to insure that the
 *                           procedure's symbol has an active decl rather than
 *                           using the pinfo's declaration.  This prevents a
 *                           segment violation when the active_decl is used
 *                           later in the routine
 *       22-Aug-90  JHP    : Changed size check g_process_user_args to correctly 
 *                           check for size of parameter being passed to
 *       04-Jun-90  JHP    : added support for gather_1d, scatter_1d, and 
 *                           transpose.  Must be added in backend because of 
 *                           the need to push dimension sizes (which are not 
 *                           known in the front end for conf/slice arrays
 *       26-Jun-90  JHP    : Restore pushing of dummies at end_body for  
 *                           functions, because we no longer allocate space 
 *                           in advance.
 *       30-may-90  JHP    : added support for conf/slice arrays in  
 *                           g_process_user_args
 *       21-may-90  JHP    : add in-line support for the conformant built-ins 
 *                           F_CONF_OFFSET, F_CONF_SIZE, and F_N_ELEM.
 *       10-jun-88  NDG    : do change of 27-may-88 for all other types 
 *       06-JUN-88  JTM    : in pushing parameters to functions/procedures
 *                           make sure that sets and lists get pushed properly
 *       27-may-88  NDG    : in case of an array 
 *                           allocate space on the stack for the returning 
 *                           result on a function call first.
 *                           ( g_user_func_call, g_user_proc_call )
 *                           Also change the way of processing the return of a
 *                           function accordingly. 
 *                           ( g_user_return , g_user_proc_end )
 */      

#include "include/ltx_std.h"
#include <stdio.h>
#include <stdlib.h>
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h" 
#include "include/ltx2_debug.h" 
#include "include/bif.h"
#include "include/ftab.h"
#include "include/gen_op_types.h"
#include "include/gen_defines.h"
#include "include/gen_fct.h"
#include "include/gen_opcodes.h"
#include "include/gen_lib.h"
#include "include/tp.h"
#include "include/gen.h"
#include "include/gen_instr.h" 
#include "include/gen_expr.h" 
#include "include/expr.h"
#include "include/decs.h" 
#include "include/heap.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/dbg_cmds.h"
#include "include/gsym.hxx"
#include "include/ll.hxx"
#include "include/tm_data_types.h"

//#define DEBUG_BGC


/* 
 * Type used to store information about in-conformant arrays between  
 * processing phases in g_process_user_args 
 */ 
 
typedef struct in_conf_info IN_CONF_INFO;
struct in_conf_info : public LL_ENTRY
{
    E_TERM           *expr;      /* Expression conttaining the array so that it
                                   can be pushed using g_tree. */
    SYMBOL          *addr;      /* local that contains the address of the result  
                                    of the in-conf expression on the stack */ 
    LVAL            *lval;      /* lval that determines the array dimensions of  
                                   the array.  If NULL no lval can be found in 
                                   the expression */ 
    SYMBOL          *size;      /* local that contains the size of the conf. 
                                   Used to calculate the unknown dimensions when 
                                   no lval can be found */
    BOOL             on_stack;  /* If the system doesn't push the array on the
                                   stack with a FIX_ARRAY opcode, this will be
                                   NO */
    in_conf_info()
        {
        expr = NULL;
        addr = NULL;
        lval = NULL;
        size = NULL;
        on_stack = NO;
        }
    ~in_conf_info() {}
};

DEFINE_LL (IN_CONF_INFO);
/* 
 * Structure used to store the dimension info for a conformant parameter 
 */ 

typedef struct { 
    DIM_LIST    *param; 
    DIM_LIST    *arg; 
    } DDIM; 

 
/* 
 * Forward Declarations 
 */ 

PRIVATE INT build_ddim (DDIM *ddim, DIM_LIST *parm_dim, DIM_LIST *arg_dim);
PRIVATE INT push_cstruct_info (LVAL *lval, SYMBOL *parm, LWORD& descr_size);
PRIVATE INT push_lval_dim_size (LVAL    *lval, DDIM    *ddim, INT     dim);
PRIVATE INT push_expr_dim_size (E_TERM  *expr, SYMBOL  *size, DDIM    *ddim, INT     dim, INT     elem_size);
 
PRIVATE COUNT g_in_line_bif (PROC *proc);
PRIVATE COUNT g_process_user_args (PROC *proc, LWORD   *psize);
PRIVATE COUNT g_process_bif_args (ARG_LIST *args, LWORD   *psize);
PRIVATE BOOL is_in_line_bif (COUNT bif_no);   

PRIVATE INT  dummy_size (TDEF typ, STMT *s);  // BOBG: Remove function for R12
 

/*-h- COUNT g_bif (expr) 
 *
 *      E_TERM *e   - pointer to the E_TERM referring to the func
 *
 *      G_bif generates code needed to evaluate all parameter 
 *      expressions then generates the built-in-function call instruction.
 *      Returns the size of the code generated.  
 * 
 *      Note: Some built-ins are done in-line.  If so, the in-line routine
 *            is dispatched from here.
 *  NOTE:
 *      12-Oct-88   JTM     Added code to compute stack usage for BIF calls
 */ 

EXPORT COUNT g_bif (E_TERM *e)
    {                                             
    LWORD       code_size;
    PROC        *func;
    ARG_LIST    *args;
    BASE_TYP    ty;  
    LWORD       size;
                       
    if (gen_debug)  
        printf ("%sBuilt-in-function call\n", indent_text (g_indent++));  

    code_size   = 0;
    func        = e->value.vals.func;
    args        = func->args;
    size = 0;                 

    if (is_in_line_bif (func->proc_no))
        code_size += g_in_line_bif (func);   
    else 
        {
        code_size += g_process_bif_args (args, &size);
        code_size += g_make_bif_call (func->proc_no);
        }
      
    decrement_cur_stk(size);
    ty = e->typ.base_typ;         
    if (!(is_list_type(ty) || is_set_type(ty) || is_string_type(ty) || e->typ.dim))
        cur_stk += g_stk_word_size(ty); 

    if (cur_stk > *stack_use)
        *stack_use = cur_stk;
        
    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (code_size);
    }

      
/*-h- STMT *g_bif_proc (stmt, code_size) 
 *
 *      STMT    *s          - points to built-in procedure statement
 *      LWORD   code_size   - size of code already generated
 *
 *      G_bif_proc generates call to a built-in procedure.
 *      Puts code block on statement structure.
 *      Returns pointer to next statement in statement list.
 *
 *  NOTE:
 *      09/15/92    jfs     Added trap_eol after return from bif (for ^Q).
 *      12-Oct-88   JTM     Added code to compute stack usage for BIF calls
 */ 

EXPORT STMT *g_bif_proc (STMT *s, LWORD   code_size)
    {
    ARG_LIST    *args;
    BOOL        is_func; 
    PROC        *proc;  
    LWORD       size;
    BASE_TYP    ty;
                  
    if (gen_debug)  
        {
        printf ("PROC BIF : %s\n\n", (s->txt)? "NULL_PTR":s->txt );
        g_indent++;
        }
                     
    proc    = &s->typ.proc;
    args    = proc->args; 
    is_func = (proc->typ.base_typ != 0);
    size = 0;

  /*process in-line calls directly*/ 
    if (is_in_line_bif (proc->proc_no)) 
        code_size += g_in_line_bif (proc);

    else /* not in-line */
        {
    /*  get all parameter expressions and lvalues onto the stack  */ 
        code_size += g_process_bif_args (args, &size);
    
    /*  make the function call */
        code_size += g_make_bif_call (proc->proc_no);
        decrement_cur_stk(size);
        }    

    /*  if the 'procedure' is a function returning a result (which is to be 
     *  ignored), the return value on the stack should be discarded 
     */
    if (is_func)
        {
        ty = proc->typ.base_typ;         
        if (!(is_list_type(ty) || is_set_type(ty) || is_string_type(ty) || proc->typ.dim))
            cur_stk += g_stk_word_size(ty);
        code_size += g_discard_ret_val (proc->typ);
        }

    code_size += g_make_trap (T_TRP_EOL);
    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
    }    


/*-h- COUNT g_discard_ret_val (typ)
 *
 *      TDEF  typ       - type describing value being returned
 *
 *      G_discard_ret_val produces code to clear the return value off of
 *      the stack (for functions called as procedures).  The code is
 *      a clr instruction or a call to a bif (for arrays, list, sets, strings).
 *      Returns size of code generated in bytes.
 */

EXPORT COUNT g_discard_ret_val (TDEF typ)
    {       
    BOOL    is_array;
    BOOL    is_list;
    BOOL    is_set; 
    BOOL    is_string;   
    COUNT   code_size;
                  
    if (gen_debug)  
        printf ("%sDiscarding returned value\n", indent_text (g_indent++));  
                              
    code_size   = 0;
    is_array    = (typ.dim != NULL);
    is_list     = is_list_type(typ.base_typ);
    is_set      = is_set_type(typ.base_typ);
    is_string   = is_string_type(typ.base_typ);
                               
    if (is_array) 
        code_size += g_gen_bif (F_CLR_ARRAY);
    else if (is_list)
        code_size += g_gen_bif (F_CLR_LIST);
        
    else if (is_set)
        code_size += g_gen_bif (F_CLR_SET);

    else if (is_string)
        code_size += g_gen_bif (F_CLR_STR);

    else /* scalar */
        code_size += g_make_clr (g_word_size (typ.base_typ));

    return (code_size);
    }


/*-h- COUNT g_gen_bif (func_no) 
 *
 *      WORD func_no    - number of the backend builtin to be called
 *
 *      G_gen_bif generates a function call to a backend builtin 
 *      function.  Returns size of code generated in BYTEs.
 */ 
 
EXPORT COUNT g_gen_bif (WORD func_no)
    {
    LCOUNT  code_size;

    if (gen_debug)
        printf ("%sMaking: Backend BIF call\n", indent_text (g_indent++));
      
    code_size = g_make_bif_call (func_no);

    if (gen_debug) 
        {
        printf("\n");
        g_indent--;
        }

    return (code_size);
    }  
    
  
/*-h- COUNT g_in_line_bif (proc)
 *
 *      PROC *proc      - procedure definition
 *
 *      G_in_line_bif generates in-line code to perform the built-in
 *      function.  Returns size of code generated in BYTEs.
 */

PRIVATE COUNT g_in_line_bif (PROC *proc)
    {
    ARG_LIST    *args;
    ARG_LIST    *carg;
    INT         num_dims;
    COUNT       code_size;
    LCOUNT      list_len;
    TEXT        msg[80];
    LCOUNT      set_len;
    SYMBOL      *sym;
    DIM_LIST    *dim;
    LVAL        *lval;
    E_TERM      *arr;
    BOOL        index_on_stack; 
    LCOUNT      index_val; 
    LCOUNT      elem_size;
    INT         field_no;
    INT         tm_type;

    if (gen_debug)  
        printf ("%sGenerating BIF in-line: proc_no=%d\n", indent_text (g_indent++), (INT)proc->proc_no);  
                                                        
    code_size   = 0;
    args        = proc->args;

    switch (proc->proc_no)
        {
        case F_MAXLEN_SET:
            sym = args->arg.lval->sym; 
            if (is_ref_arg(sym->sym_class))
                code_size += g_make_psh (sym, -HIDDEN_LEN_SIZE, G_INTG_WSIZE);
            else  
                {
                set_len     = g_get_set_len (sym);
                code_size  += g_make_psh_imm (G_INTG_WSIZE, &set_len, ST_INTEGER);
                }
            break;
        
        case F_MAXLEN_LIST:
            sym = args->arg.lval->sym;
            if (is_ref_arg(sym->sym_class)) 
                code_size   += g_make_psh (sym, -HIDDEN_LEN_SIZE, 
                                            G_INTG_WSIZE);
            else  
                {
                list_len    = g_get_list_len (sym);
                code_size  += g_make_psh_imm (G_INTG_WSIZE,
                                              &list_len,
                                              ST_INTEGER);
                }
            break;
        
        case F_CONF_OFFSET: 
          /*get the conformant array symbol from the first arg*/
            sym = args->arg.lval->sym; 
 
          /*determine the number of indices*/
            args = args->next; 
            num_dims = 0; 
            for (carg = args; carg; carg = carg->next) 
                num_dims++; 
 
          /*push the indices on the stack*/ 
            for (carg = args; carg; carg = carg->next) 
                code_size += g_tree (carg->arg.xpr); 

          /*put out the opcode, number of dimensions, and descriptor offset*/
            code_size += g_make_conf_offset (num_dims, sym);  
            break;                

        case F_CONF_SIZE:
          /*get the conformant array symbol from the first arg*/
            sym = args->arg.lval->sym; 
            args = args->next;
 
          /*put out the opcode, dimension number, and descriptor offset*/
            code_size += g_make_conf_size ((INT) args->arg.xpr->value.vals.val, sym);
            break; 

        case F_GET_DIM_SIZE: 
          /*get the conformant array symbol from the first arg*/
            lval = args->arg.lval; 
            args = args->next;

          /*if constant dim number*/
            if (is_const (args->arg.xpr->e_type)) 
                {
              /*push the upper bound*/ 
                code_size += push_conf_bound (lval, (INT) args->arg.xpr->value.vals.val);
                } 
            else /* must use OP_DIM_SIZE instruction */ 
                {
                code_size += g_tree (args->arg.xpr); 
                code_size += g_make_dim_size (lval->sym);
                }
            break; 

        case F_CSTRUCT_OFFSET: 
            sym = args->arg.lval->sym;
            args = args->next; 

            /* Push indices on stack and count them.  Start counting at -1
             * because field offset is in args and it's not a dimension. */
            num_dims = -1;
            for (carg = args; carg; carg = carg->next) 
                {
                num_dims++; 
                code_size += g_tree (carg->arg.xpr); 
                }

          /*generate the instruction*/
            code_size += g_make_cstruct_offset (sym, num_dims);  
            break;                

        case F_CFIELD_OFFSET: 
            sym = args->arg.lval->sym;
            args = args->next; 
            tm_type = args->arg.xpr->value.vals.val;
            args = args->next; 
            field_no = args->arg.xpr->value.vals.val;
            args = args->next; 

            /* Push indices on stack and count them */ 
            num_dims = 0;
            for (carg = args; carg; carg = carg->next) 
                {
                num_dims++; 
                code_size += g_tree (carg->arg.xpr); 
                }

          /*put out the opcode, number of dimensions, and descriptor offset*/
            code_size += g_make_cfield_offset(sym, num_dims, tm_type, field_no);  
            break;                

        case F_N_ELEM: 
          /*Get the array symbol from the first arg*/ 
            sym = args->arg.lval->sym; 
            args = args->next; 
         
          /*get the dimension number from the second arg*/ 
            num_dims = (INT) args->arg.xpr->value.vals.val; 
            args = args->next; 
 
          /*push the lower and upper index on the stack*/ 
            code_size += g_tree (args->arg.xpr); 
            code_size += g_tree (args->next->arg.xpr); 
 
          /*push the maximum dimension on the stack*/ 
            if (sym->flags & ST_CONF_ARR) 
                code_size += g_make_psh (sym,  
                               -conf_descriptor_dim_loc (sym->typ.dim, num_dims), 
                                G_INTG_WSIZE); 
            else /* not a conformant */ 
                { 
                for (dim = sym->typ.dim; --num_dims; dim = dim->next) 
                    ; 
                if (!dim) 
                    g_panic ("bad num_dims in g_in_line_bif");
                code_size  += g_make_psh_imm (G_INTG_WSIZE, &dim->hi, ST_INTEGER);
                } 

          /*generate the instruction*/
            code_size += g_make_n_elem ();
            break; 

        case F_TRANSPOSE: 
          /*get the first argument*/
            arr = args->arg.xpr;
            args = args->next; 
 
          /*push it on the stack*/
            code_size += g_tree (arr);

          /*push the size of the last dimension on the stack*/ 
            code_size += push_dim_size (arr, 2); 
 
          /*push the element size on the stack*/ 
            dim = arr->typ.dim->next; 
            elem_size = dim->size; 
            code_size += g_make_psh_imm (G_INTG_WSIZE, &elem_size, ST_INTEGER); 
 
          /*push the second array on the stack*/
            code_size += push_array_index (args->arg.lval, &index_on_stack, &index_val); 
            code_size += g_push_array (args->arg.lval, index_on_stack, index_val);
 
          /*call the built-in*/ 
            code_size += g_make_bif_call (proc->proc_no); 
            break; 

        case F_GATHER_1D: 
          /*get the first argument*/ 
            arr = args->arg.xpr; 
            args = args->next; 
 
          /*push array on stack*/ 
            code_size += g_tree (arr); 
 
          /*push the size of the last dimension on the stack*/ 
            code_size += push_dim_size (arr, 2); 
 
          /*push the element size on the stack*/ 
            dim = arr->typ.dim->next; 
            elem_size = dim->size; 
            code_size += g_make_psh_imm (G_INTG_WSIZE, &elem_size, ST_INTEGER); 
            
          /*push the desired index on the stack*/ 
            code_size += g_tree (args->arg.xpr); 
 
          /*call the built-in*/
            code_size += g_make_bif_call (proc->proc_no); 
            break; 

        case F_SCATTER_1D: 
          /*get the first array argument*/ 
            arr = args->arg.xpr; 
            args = args->next; 

          /*push the source array on the stack*/ 
            code_size += g_tree (arr); 
 
          /*push the element size of source array on stack*/ 
            elem_size = arr->typ.dim->size; 
            code_size += g_make_psh_imm (G_INTG_WSIZE, &elem_size, ST_INTEGER); 
            
          /*push the destination array on stack*/ 
            code_size += push_array_index (args->arg.lval, &index_on_stack, &index_val); 
            code_size += g_push_array (args->arg.lval, index_on_stack, index_val);
 
          /*push the size of the last dimension on the stack*/ 
            code_size += push_dim_size (lval_to_expr (args->arg.lval), 2); 
 
          /*push the element size of this array on the stack*/ 
            elem_size = args->arg.lval->typ.dim->next->size; 
            code_size += g_make_psh_imm (G_INTG_WSIZE, &elem_size, ST_INTEGER); 
            
          /*push the index into the destination array*/ 
            args = args->next;
            code_size += g_tree (args->arg.xpr); 
 
          /*call the built-in*/ 
            code_size += g_make_bif_call (proc->proc_no); 
            break;

        default: 
            sprintf (msg, "bad bif num: %d (g_in_line_bif)", (INT)proc->proc_no);
            g_panic (msg);
            break;
        }

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }
 
    return (code_size);     
    }


/*-h-   COUNT g_process_user_args (proc, psize)
 *
 *      PROC *proc      - procedure    
 *      LWORD *psize    - parameter size on stack
 *
 *      G_process_args pushes arguments to a user function or procedure call 
 *      on the stack.  Arguments are pushed in their order in the arg_list 
 *      (which is from left to right in the user call).   
 * 
 *      The address of the return value is passed as parameter 0 (the first 
 *      parameter).  This is used by functions to determine where to put their 
 *      return values and by functions and procedures to determine where to 
 *      clear the stack to. 
 *
 *      In general, parameters are stored on the stack in the same manner as 
 *      locals.  g_tree is used to push each parameter that is passed by value 
 *      and special bifs are called when necessary to adjust the parameter on  
 *      the stack (eg remove the size information for arrays).  Parameters that  
 *      are passed by reference have their absolute address placed on the stack. 
 * 
 *      Some parameters have hidden information that is passed with them for 
 *      the compiler.  Lists and sets passed by reference include a maximum 
 *      length field that is immediately after their address.  Conformant arrays 
 *      are passed with an array descriptor that describes each of their  
 *      actual dimensions. 
 * 
 *      Conformant arrays that are passed by value are another special case. 
 *      Since the size is not known at compile time, space cannot be allocated 
 *      in the parameter list for the array.  They are pushed on the stack 
 *      before all of the other parameters and then passed in the parameter 
 *      list by reference.  The called routine then treats them exactly like 
 *      conformant arrrays passed by reference.
 * 
 *      The size of the generated code is returned in bytes.
 *
 *  Revision History:
 *      24-May-90   JHP     Added support for conf/slice arrays
 *      12-Oct-88   JTM     Added code to compute stack usage
 */  

PRIVATE COUNT g_process_user_args (PROC *proc, LWORD   *psize)
    {                                              
    PRIVATE TDEF addr_typ = {ST_LWORD, NULL, NULL};

    ARG_LIST        *args;
    LWORD           code_size; 
    E_TERM          *expr;
    E_TERM          *index_expr;
    BOOL            index_on_stack; 
    LCOUNT          index_val;
    BOOL            is_array;
    BOOL            is_list;  
    BOOL            is_set;  
    BOOL            is_string;
    BOOL            is_cstruct;
    COUNT           list_len;  
    LVAL            *lval;
    LCOUNT          parms_size;
    COUNT           set_len;
    SYMBOL          *sym;   
    LCOUNT          temp;
    LWORD           save_stk;
    SYMBOL          *return_addr;
    IN_CONF_INFO_LL in_conf_info;
    IN_CONF_INFO    *cur_in_conf;
    LWORD           arr_size, descr_size;
    LWORD           stk_diff;

    if (gen_debug)  
        printf ("%sProcessing Arguments\n", indent_text (g_indent++));  

    code_size       = 0;
    return_addr     = NULL; 

  /* Loop over each argument, looking for in-conformant arrays */
    for (args = proc->args; args; args = args->next)
        { 
      /*if it's an in-conformant array*/ 
        if ((args->sym->sym_class == SC_PARM || args->sym->sym_class == SC_TMETHOD_PARM)
            && (args->sym->flags & ST_CONF_ARR))
            { 
          /*panic if the argument isn't an expression*/ 
            if (!args->is_xpr) 
                g_panic ("lvalue passed to in-conf array in g_process_user_args"); 
 
          /*if this is the first one, save the return value address*/ 
            if (!return_addr) 
                { 
                return_addr = g_get_local (cur_stmt, addr_typ); 
                code_size += g_make_save_tos (return_addr); 
                }                

          /*push the array*/ 
            code_size += g_tree (args->arg.xpr); 
 
          /*allocate the info structure for this array*/
            cur_in_conf = new IN_CONF_INFO; 

          /*if necessary, save the size*/
            cur_in_conf->lval = find_arr_lval (args->arg.xpr); 
            arr_size = args->arg.xpr->typ.dim->hi * args->arg.xpr->typ.dim->size;
            if (!cur_in_conf->lval && !arr_size)
                { 
                cur_in_conf->size = g_get_local (cur_stmt, addr_typ); 
                code_size += g_make_cpy (cur_in_conf->size, G_INTG_WSIZE); 
                }

          /*remove the size and force the array on the stack by value*/
            code_size += g_gen_bif (F_FIX_ARRAY_ON_STK);
 
          /*save the address of the array on the stack*/
            cur_in_conf->addr = g_get_local (cur_stmt, addr_typ);
            code_size += g_make_save_tos (cur_in_conf->addr);
 
          /*add this conformants info into the list*/ 
             in_conf_info.append(cur_in_conf);
            } 
        } 
 
  /* 
   * The address for the return value is passed as parameter 0.  If there were 
   * no in-conformant arrays, then this is the current top of stack and that 
   * address is pushed.  If there were in-conformant arrays, then the return 
   * value address was saved in the internal local 'return_addr'.  The value 
   * need only be pushed 
   */

    if (!return_addr)
        code_size += g_make_push_tos(); 
    else /* return address stored in local */ 
        code_size += g_push_simple (return_addr, 0, 0, 0); 
    cur_stk += 4;  /* sizeof address */ 

    args            = proc->args;
    parms_size      = 4;   /* sizeof return value address */

  /* Loop over each argument and generate code */
    cur_in_conf = in_conf_info.iterate();
    for (; args; args = args->next)
        {
      /*if in-conformant array*/
        if (args->is_xpr && (args->sym->flags & ST_CONF_ARR))
            { // if begin
            /*push the address of the array*/ 
            code_size += g_push_simple (cur_in_conf->addr, 0, 0, 0);

          /*if there was an lval for this array*/ 
            if (cur_in_conf->lval) 
                { 
              /*create the descriptor from the lval*/ 
                code_size += push_conf_descr (cur_in_conf->lval, args->sym, NO);
                }
            else /* have to calculate from the size */ 
                { 
              /*calculate the conformant descriptor using the size*/
                code_size += calc_conf_descr (args->arg.xpr, args->sym, cur_in_conf->size);
                }                

          /*keep track of parameter size and stack usage*/ 
            parms_size += 4;  /* address size */ 
            parms_size += conf_descriptor_size (args->sym->typ.dim); 
            cur_stk += 4 + conf_descriptor_size (args->sym->typ.dim); 
            if (cur_stk > *stack_use) 
                *stack_use = cur_stk;

            cur_in_conf = in_conf_info.next(); 
            }
        else if (args->is_xpr) /* pass by value */ 
            {            
            save_stk = cur_stk;     /* In case BIF is needed to generate argument */

            if (gen_debug)  
                printf ("\n%sIN parameter\n", indent_text (g_indent++));  
                   
            expr        = args->arg.xpr;

            code_size  += g_tree (expr);
                   
            is_array    = (expr->typ.dim != NULL);
            is_list     = is_list_type(expr->typ.base_typ);
            is_set      = is_set_type(expr->typ.base_typ);
            is_string   = is_string_type(expr->typ.base_typ);
                        
            if (is_array)
                {
                temp = lwalign(args->sym->typ.dim->size * args->sym->typ.dim->hi);
                parms_size += temp;

                if (is_conf_slice (expr)) 
                    g_make_chk_size (temp);
                                        
                code_size += g_gen_bif (F_FIX_ARRAY_ON_STK);
                stk_diff = cur_stk - save_stk;
                cur_stk += temp/2;
                decrement_cur_stk(stk_diff);
                } 

            else if (is_list)
                { 
                /* push list size in elements */
                list_len    = g_get_list_len (args->sym);
                code_size  += g_make_psh_imm (G_WORD_WSIZE,
                                              &list_len, ST_WORD);

                /* adjust it to be the correct length, and remove imm flag */
                code_size  += g_gen_bif (F_FIX_LIST_ON_STK);
                temp = lwalign(args->sym->size);
                parms_size += temp;

                /* Take off a word and add on the size of this parameter */

                stk_diff = cur_stk - save_stk;
                cur_stk += temp/2;
                decrement_cur_stk(stk_diff);
                if (cur_stk > *stack_use)
                    *stack_use = cur_stk;
                }

            else if (is_set)
                { 
                /* push set size in bits */
                set_len     = g_get_set_len (args->sym);
                code_size  += g_make_psh_imm (G_WORD_WSIZE,
                                              &set_len, ST_WORD);

                /* adjust it to be the correct length */
                code_size  += g_gen_bif (F_ADJUST_SET_SIZE);

                temp = lwalign(args->sym->size);
                parms_size += temp;

                /* Take off a word and add on the size of this parameter */

                stk_diff = cur_stk - save_stk;
                cur_stk += temp/2;
                decrement_cur_stk(stk_diff);
                if (cur_stk > *stack_use)
                    *stack_use = cur_stk;
                }

            else if (is_string)
                {
                code_size += g_make_psh_imm (G_WORD_WSIZE,
                                             &args->sym->size,
                                             ST_WORD);
                code_size += g_gen_bif (F_ADJUST_STR_SIZE);

                temp = lwalign(args->sym->size);
                parms_size += temp;

                /* Take off a word and add on the size of this parameter */

                stk_diff = cur_stk - save_stk;
                cur_stk += temp/2;
                decrement_cur_stk(stk_diff);
                if (cur_stk > *stack_use)
                    *stack_use = cur_stk;
                }

            else  // Simple type
                { 
                parms_size += lwalign(args->sym->size);
                } 

            if (gen_debug)
                {
                printf ("\n");
                g_indent--;
                } 
            }

        else    /* pass by reference */
            {
            if (gen_debug)  
                printf ("\n%sIN_OUT or OUT parameter\n", 
                        indent_text (g_indent++));  
                               
            lval        = args->arg.lval;
            sym         = lval->sym;
            index_expr  = lval->offset;
            is_array    = (lval->typ.dim != NULL);
            is_list     = is_list_type(sym->typ.base_typ);
            is_set      = is_set_type(sym->typ.base_typ);
            is_string   = is_string_type(sym->typ.base_typ);
            is_cstruct  = is_conformant_struct(sym);

            if (index_expr)   /* offset for array index */ 
                {    
                /* optimize for constant index expression */ 
                if (is_const (index_expr->e_type)) 
                    {
                    index_on_stack  = NO; 
                    index_val       = index_expr->value.vals.val;
                    }
                else
                    {
                    if (gen_debug) 
                        printf ("%sg_process_user_args: Generating index expr\n",
                                indent_text (g_indent++));

                    code_size      += g_tree (index_expr); 
                    index_on_stack  = YES;
                    index_val       = 0;  

                    if (gen_debug)
                        {
                        printf ("\n"); 
                        g_indent--;
                        }
                    }
                }
            else 
                {
                index_on_stack  = NO;
                index_val       = 0;
                }

            if (is_cstruct)           
                {
                if (is_ref_arg(lval->sym->sym_class))
                    {
                    code_size += g_push_sym_ref(lval->sym, index_on_stack, index_val);
                    code_size += push_cstruct_info(lval, args->sym, descr_size);
                    parms_size += descr_size;
                    }
                else
                    g_panic("ERROR: Can only pass test structures that are reference arguments");
                }

            else if (is_array)           
                {
                code_size += g_push_array_ref (lval, args->sym, index_on_stack, 
                                               index_val, NO); 
                if (is_set || is_list)
                    parms_size += HIDDEN_LEN_SIZE;
                if (args->sym->flags & ST_CONF_ARR) 
                    parms_size += conf_descriptor_size (args->sym->typ.dim);
                }

            else if (is_list) 
                {
                code_size += g_push_list_ref (sym, index_on_stack, index_val); 
                parms_size += HIDDEN_LEN_SIZE;
                }    

            else if (is_set)
                {
                code_size  += g_push_set_ref (sym, index_on_stack, index_val); 
                parms_size += HIDDEN_LEN_SIZE;  /* set by ref pushes len */
                }    

            else if (is_string)
                {
                code_size += g_push_string_ref (sym, index_on_stack, index_val);
                }

            else  // Simple type 
                {
                code_size += g_push_simple_ref (sym, index_on_stack, index_val);
                }

            parms_size += 4;  /* references are 4 bytes of address */

            if (gen_debug)
                {
                printf ("\n");
                g_indent--;
                } 
            }
        }

    if (gen_debug)  
        printf ("\n%sPushing Parameters size\n", indent_text (g_indent++));  

    code_size += g_make_psh_imm (G_INTG_WSIZE, &parms_size, ST_LWORD);
                               
    if (gen_debug)
        {
        printf ("\n");
        g_indent -= 2;
        }                    

/* parms_size is in bytes and the 2 is for the parameter size on the stack */
    *psize = parms_size/2 + 2;
    if (*psize & 1)
        printf ("UNALIGNED PARAMETER SIZE FOUND!!\n");
    return (code_size);     
    }                 
    

/*-h- COUNT g_process_bif_args (arg_list, psize)
 *
 *      ARG_LIST *args  - points to list of arguments to a function
 *      LWORD   *psize  - space for result of parameter size calculation
 *
 *      G_process_bif_args puts arguments to a built-in function or 
 *      procedure call on the stack in the order they are listed.  
 *      Expressions are fully evaluated by g_tree () and passed by VALUE 
 *      except for strings which are passed by REFERENCE (see g_tree()).
 *      LVALUES are passed by REFERENCE.  Returns size of code generated.
 *                                                 
 *  Revision History:
 *  13-Oct-88   Added code to calculate stack usage
 */  

PRIVATE COUNT g_process_bif_args (ARG_LIST *args, LWORD   *psize)
    {
    LWORD   code_size;
    E_TERM  *index_expr;
    BOOL    index_on_stack; 
    LCOUNT  index_val;
    BOOL    is_array; 
    BOOL    is_list;
    BOOL    is_set;
    BOOL    is_string; 
    BOOL    is_struct; 
    LVAL    *lval;
    SYMBOL  *sym;
    LWORD   stack_save;
                
    if (gen_debug)  
        printf ("%sProcessing BIF Arguments\n", indent_text (g_indent++));  

    code_size       = 0;
    stack_save = cur_stk;
   
    for (; args; args = args->next)
        {
        if (args->is_xpr)  
            {
            if (gen_debug)  
                printf ("\n%sIN parameter\n", indent_text (g_indent++));  

            code_size += g_tree (args->arg.xpr); 

            if (gen_debug)
                {
                printf ("\n");
                g_indent--;
                } 
            }

        else
            {
            if (gen_debug)  
                printf ("\n%sIN_OUT or OUT parameter\n", 
                        indent_text (g_indent++));  
            
            lval        = args->arg.lval;
            sym         = lval->sym;

            index_expr  = lval->offset;
            is_array    = (lval->typ.dim != NULL);
            is_list     = is_list_type(sym->typ.base_typ);
            is_set      = is_set_type(sym->typ.base_typ);
            is_string   = is_string_type(sym->typ.base_typ);
            is_struct   = is_struct_type(sym->typ.base_typ);

            if (is_struct)
                code_size += g_push_struct_descr (lval);

            if (index_expr)   /* offset for array index */ 
                {    
                /* optimize for constant index expression */ 
                if (is_const (index_expr->e_type)) 
                    {
                    index_on_stack  = NO; 
                    index_val       = index_expr->value.vals.val;
                    }
                else
                    {
                    if (gen_debug) 
                        printf ("%sg_process_bif_args: Generating index expr\n",
                                indent_text (g_indent++));

                    code_size      += g_tree (index_expr); 
                    index_on_stack  = YES;
                    index_val       = 0;  

                    if (gen_debug)
                        {
                        printf ("\n"); 
                        g_indent--;
                        }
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
                              
            else if (is_list)
                code_size += g_push_list_ref (sym, index_on_stack, index_val);

            else if (is_set)
                code_size += g_push_set_ref (sym, index_on_stack, index_val);

            else if (is_string)
                code_size += g_push_string (sym, index_on_stack, index_val);

            else  // Simple type 
                code_size += g_push_simple_ref (sym, index_on_stack, index_val);

            if (gen_debug)
                {
                printf ("\n");
                g_indent--;
                } 
            }
        }

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }
    
    *psize = (cur_stk - stack_save);
    return (code_size);     
    }                 
    

/*-h-   COUNT   g_make_service_call (proc, loc, psize)
 *          PROC   *proc        - points to proc def for service procedure
 *          LCOUNT  loc         - current code location
 *          LWORD   psize       - parameter size 
 * 
 *  Generates call to a service function.
 *  Returns size of instruction generated in BYTEs.
 */ 

EXPORT  COUNT   g_make_service_call (PROC *proc, LCOUNT   loc, LWORD   psize)
    {
    COUNT code_size = 0; 
        
    if (gen_debug)
        {
        printf ("%sMaking: SERVICE_CLL (Service call: '%s' (%d))\n", 
                indent_text (g_indent), proc->proc_def->name, (INT)proc->proc_no);
        }

    code_size += g_put_opcode(OP_SERVICE_CLL);
    code_size += g_put_lword(proc->proc_no);
    
    add_to_off_list (proc->proc_def, loc + OPCODE_SIZE, /*index_val*/ 0);

    if (gen_debug)
        printf ("\n");
                
/* Assume for the time being that procedure calls will clear the stack correctly
   would like to have the size of the procedure parameters */
    decrement_cur_stk(lwalign(psize) / sizeof(WORD));
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    return (code_size);
    }


/*-h- COUNT g_user_or_service_func_call (expr) 
 *
 *      E_TERM *e   - pointer to the E_TERM referring to the func
 *
 *      Generates code to evaluate all parameter expressions, 
 *      then generates user or service function call instruction.
 *      Returns the size of the code generated.  
 *
 *      Note: This subroutine is only called from expr.  It should not
 *            have to be concerned with a function called as a procedure.
 */ 

EXPORT COUNT g_user_or_service_func_call (E_TERM *e)
    {
    LWORD  code_size;
    PROC   *func;
    LWORD  parm_size;
                      
    if (gen_debug)  
        printf ("%sUser function call\n", indent_text (g_indent++));  

    code_size   = 0;
    func        = e->value.vals.func;       
 
    // Generate code to push parameter expressions and lvalues on stack
    code_size += g_process_user_args (func, &parm_size);

    // Generate routine or service call
    if (e->e_type == USER_FUNC_CALL)  
        code_size += g_make_user_call (func, code_size, parm_size);
    else
        code_size += g_make_service_call (func, code_size, parm_size);

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (code_size);
    }


/*-h- STMT *g_user_queue_proc_call (stmt, code_size) 
 *
 *      STMT    *s          - points to user procedure statement
 *      LWORD   code_size   - size of code already generated
 *
 *      Generates code to evaluate all parameter expressions, 
 *      then generates user or queueing instruction.
 *      Puts code block on statement structure.
 *      Returns pointer to next statement in statement list.
 */ 

EXPORT STMT *g_user_queue_proc_call (STMT  *s, LWORD   code_size)
    {                                              
    PRIVATE TDEF addr_typ = {ST_LWORD, NULL, NULL};

    PROC           *proc;
    ARG_LIST       *args;
    E_TERM         *expr;
    E_TERM         *index_expr;
    SYM_LIST       *parms;
    SYMBOL         *sym;   
    LVAL           *lval;
    SYMBOL         *return_addr;

    BOOL            index_on_stack;
    BOOL            in_conf_array = FALSE;
    BOOL            cstruct_arg = FALSE;
    LCOUNT          index_val;
    BOOL            is_array;
    BOOL            is_list;  
    BOOL            is_set;  
    BOOL            is_string;
    BOOL            is_cstruct;
    BOOL            is_array_of;
    LWORD           len;  
    BOOL            is_multisite;
    BOOL            is_expression;
    LWORD           parms_size;
    INT             p_num;
    INT             queue_size;
    INT             arg_size;
    LWORD           site_size;
    INT             num_args;
    LCOUNT          temp;
    LWORD           save_stk;
    IN_CONF_INFO_LL in_conf_info;
    IN_CONF_INFO    *cur_in_conf;
    LWORD           arr_size, descr_size, total_size, sym_size;
    TDEF    tdef;

    tdef.dim        = (DIM_LIST *)NULL;
    tdef.base_typ   = ST_INTEGER; 

    if (gen_debug)  
        printf ("%sUSER QUEUE PROC CALL: %s\n\n", indent_text (g_indent++), (s->txt)? "NULL_PTR":s->txt);

    proc    = &s->typ.proc;
    code_size = 0;
    queue_size = 8;               /* start with 2 longwords: proc # and queue size */
    p_num   = proc->proc_no;
    num_args   = 0;
    return_addr     = NULL; 

    // Save the current stack position in a local, and push it before the
    // call to exec_que so the stack can be restored once the queueu task is created.
    return_addr = g_get_local (cur_stmt, addr_typ); 
    code_size += g_make_save_tos (return_addr); 

    /* Loop over each argument, looking for in-conformant arrays and calculate */
    /*    needed queue space                                                   */
    parms = proc->proc_def->value.vals.func_def->parms;
    args = proc->args;

    for (; parms && args ;args = args->next, parms = parms->next )
        { 
        num_args++;
        queue_size += 4;  /* allocate space for 4-byte argument flag */
            
        /*  Leave all the conformant array stuff for now.  Later we can optimize
         *   it so that the array doesn't HAVE to put on the stack, but can be
         *   copied directly to the queue if its not an expression
         */
        if ((args->sym->sym_class == SC_PARM || args->sym->sym_class == SC_TMETHOD_PARM)
            && (args->sym->flags & ST_CONF_ARR))
            { 
            /*panic if the argument isn't an expression*/ 
            if (!args->is_xpr) 
                g_panic ("lvalue passed to in-conf array in g_user_queue_proc_call"); 
 
            expr = args->arg.xpr;
            
            is_multisite  = is_multisite_type (expr->typ.base_typ);
            is_array      = (expr->typ.dim != NULL);
            is_array_of   = is_array_of_type(expr->typ.base_typ);
            is_list       = is_list_type(expr->typ.base_typ);
            is_set        = is_set_type(expr->typ.base_typ);
            is_string     = is_string_type(expr->typ.base_typ);
            is_expression = ((expr->left != NULL) || (expr->right != NULL));
            
            if (is_multisite)
                queue_size += 4;  /* allocate space for 4-byte site size */
            
            /*allocate the info structure for this array*/
            cur_in_conf = new IN_CONF_INFO; 

            /*if necessary, save the size*/
            cur_in_conf->lval = find_arr_lval (args->arg.xpr); 
            arr_size = args->arg.xpr->typ.dim->hi * args->arg.xpr->typ.dim->size;
            
            /*################################################################*/
            /* Does this mean we don't know the size of the input conformant  */
            /* array at compile time?!?!  How do we set the queue size then?  */
            /* Added a panic to catch this situation during development.      */
            /*################################################################*/
            if (!cur_in_conf->lval && !arr_size)
                { 
                cur_in_conf->size = g_get_local (cur_stmt, addr_typ); 
                code_size += g_make_cpy (cur_in_conf->size, G_INTG_WSIZE); 
                g_panic("ERROR: Can't tell the size of an input conf array in g_user_queue_proc_call");
                }

            /* Figure out what array sizes we can */
            if (arr_size)
                {
                arg_size = arr_size;
                arg_size += conf_descriptor_size(args->arg.xpr->typ.dim);
                }
            else if (cur_in_conf->lval)
                {
                /*###  Note: This will be 0 for a conformant passed as input array ###*/
                arg_size = cur_in_conf->lval->typ.dim->hi * cur_in_conf->lval->typ.dim->size;
                if (arg_size == 0)
                    in_conf_array = TRUE;
                arg_size += conf_descriptor_size(cur_in_conf->lval->typ.dim);
                }

            queue_size += arg_size;
	    /* Allocate queue space for the QUEn_xx byte count if necessary */
	    if (arg_size != 2 && arg_size != 4 && arg_size != 8)
                queue_size += 4;
                           
            /* Optimize if the array doesn't need to be on the stack */
            expr = args->arg.xpr;
            is_expression = ((expr->left != NULL) || (expr->right != NULL));

            if ((args->arg.xpr->e_type != L_IDENT) || (is_expression))
                {
                /*push the array*/ 
                code_size += g_tree (args->arg.xpr); 
 
                cur_in_conf->on_stack = YES;
                /*remove the size and force the array on the stack by value*/
                code_size += g_gen_bif (F_FIX_ARRAY_ON_STK);
                
                /*save the address of the array on the stack*/
                cur_in_conf->addr = g_get_local (cur_stmt, addr_typ);
                code_size += g_make_save_tos (cur_in_conf->addr);
                }
            else
                {
                cur_in_conf->on_stack = NO;    /* Indicate the array is not fixed */
                cur_in_conf->expr = args->arg.xpr;
                cur_in_conf->addr = expr->value.vals.lval.sym;
                }
 
            /*add this conformants info into the list*/ 
             in_conf_info.append(cur_in_conf);
            }

        /* Now do the non_input conformant stuff */

        else if (args->is_xpr)   /* Pass by value */
            {
            expr = args->arg.xpr;
            
            is_multisite  = is_multisite_type (expr->typ.base_typ);
            is_array      = (expr->typ.dim != NULL);
            is_expression = ((expr->left != NULL) || (expr->right != NULL));
            
            if (is_multisite)
                queue_size += 4;  /* allocate space for 4-byte site size */
            
            if (is_array && (args->sym->flags & ST_CONF_ARR))
                {
                // Queue size is the size of the data plus the size of the
                // conformant descriptor
                arg_size = lwalign(expr->typ.dim->size * expr->typ.dim->hi);
                arg_size += conf_descriptor_size (args->sym->typ.dim); 
                }
            else if (is_array) 
	        {
                arg_size = lwalign(expr->typ.dim->size * expr->typ.dim->hi);
		}
	    else
	        {
                arg_size = lwalign(parms->sym->size);
		}

	    queue_size += arg_size;

	    /* Allocate queue space for the QUEn_xx byte count if necessary */
            queue_size += 4;
            
#ifdef DEBUG_BGC
	    printf ("By Val arg # %d, arg_size = %d, cumulative queue size = %d\n", num_args,
                    arg_size, queue_size);
#endif
            }
        else  // The argument is passed by reference
            {
            lval        = args->arg.lval;
            sym         = lval->sym;
            is_cstruct  = is_conformant_struct(sym);
            is_multisite = is_multisite_type(sym->typ.base_typ);
            is_array      = (sym->typ.dim != NULL);

            if (is_multisite)
                queue_size += 4;  /* allocate space for 4-byte site size */

            // We actually copy the data into the task, so we need to allocate
            // space for it, even though its by reference.
            if (is_cstruct)
                 {
                 cstruct_arg = TRUE;
                 queue_size += cstruct_array_descriptor_size((GSYM_STRUCT *)sym->gsym, sym->typ.dim);
                 queue_size += sym->gsym->get_size();  //Have to pass the limits
                 }

            // If its an array being passed to conf argument.
            if ((is_array) && (args->sym->flags & ST_CONF_ARR))
                {
                queue_size += conf_descriptor_size(sym->typ.dim);
                queue_size += 4;  /* allocate space for 4-byte address size */
                }

            // If its not a conformant array, we at least need to alloc room for
            // the ptr to the data.
            else
                queue_size += 4;  /* allocate space for 4-byte address size */
            
            
#ifdef DEBUG_BGC
            printf ("By Ref arg # %d, arg_size = %d, cumulative queue size = %d\n", num_args,
                    arg_size, queue_size);
#endif
            }
        
        } 
    
    // Send out the buffer size, proc number and number of args
    code_size += g_make_psh_imm (G_INTG_WSIZE, (void *)&queue_size, ST_LWORD);

    // We may need to calculate the size of the task
    if (in_conf_array || cstruct_arg)
        {
        /* Loop over each argument, looking for in-conformant arrays and */
        /*   add code to increment task size                             */
        parms = proc->proc_def->value.vals.func_def->parms;
        args = proc->args;
        for ( ; parms && args ;args = args->next, parms = parms->next )
            { 
            is_cstruct = (args->is_xpr) ? FALSE : is_conformant_struct(args->arg.lval->sym);

            if (is_cstruct)
                {
                lval = args->arg.lval;

                if (lval->typ.dim)  //Its an array of?
                    code_size += push_arr_size (lval, NO);
                else
                    {
                    /*push the element size */ 
                    sym_size = conf_descriptor_size (lval->typ.dim);
                    code_size += g_make_psh (lval->sym, -(sym_size - sizeof(LWORD)), 2);
                    }
                code_size += g_make_mathbool_op (T_ADD, tdef);
                }

            else if ((args->sym->flags & ST_CONF_ARR) && (args->is_xpr))
                {
                  lval = find_arr_lval (args->arg.xpr); 
                  
                  if(lval)                    
                    {
                      arr_size = arg_size = 0;
                      
                      if(args->arg.xpr->typ.dim)
                        arr_size = args->arg.xpr->typ.dim->hi * args->arg.xpr->typ.dim->size;                      
                      if(lval->typ.dim)
                        arg_size = lval->typ.dim->hi * lval->typ.dim->size;
                      
                      if (!arr_size && !arg_size)
                        {
                          code_size += push_arr_size (lval, NO); 
                          code_size += g_make_mathbool_op (T_ADD, tdef);
                        }
                    }
                }
            } 
        }
    
    code_size += g_make_proc_que();
    code_size += g_make_que_imm(G_INTG_WSIZE, (void *)&p_num, ST_LWORD);
    code_size += g_make_que_imm(G_INTG_WSIZE, (void *)&num_args, ST_LWORD);

    /* Loop over each argument and generate code */
    cur_in_conf = in_conf_info.iterate();
    for (args = proc->args; args; args = args->next)
        {
        expr = args->arg.xpr;

        is_multisite = is_multisite_type (expr->typ.base_typ);
        is_expression = (args->is_xpr && ((expr->left != NULL) || (expr->right != NULL))); 

        /*if in-conformant array*/
        if (args->is_xpr && (args->sym->flags & ST_CONF_ARR))
            {
            /*push the address of the array*/
            if (cur_in_conf->on_stack)
                code_size += g_push_simple (cur_in_conf->addr, 0, 0, 0);
            else
                {
                /*push the array*/ 
                code_size += g_tree (args->arg.xpr);
                /*pop off the size*/ 
                code_size += g_make_clr (G_INTG_WSIZE);
                }
            
            /*if there was an lval for this array*/ 
            if (cur_in_conf->lval) 
                { 
                /*create the descriptor from the lval*/ 
                code_size += push_conf_descr (cur_in_conf->lval, args->sym, YES);
                }
            else /* have to calculate from the size */ 
                { 
                /*calculate the conformant descriptor using the size*/
                code_size += calc_conf_descr (expr, args->sym, cur_in_conf->size);
                }                
            /* Create the queue instructions */
            code_size += g_put_opcode (is_multisite ? OP_QUE_MS_CONF : OP_QUE_CONF);
            
            cur_in_conf = in_conf_info.next();
#ifdef REMOVED_FOR_NOW
            /* Code to use if input array is simple var and we didn't push the
               array on the stack */
            else if (cur_in_conf->lval && !is_expression) 
                {
                code_size += g_push_array_ref (cur_in_conf->lval, args->sym, index_on_stack = NO,
                                               index_val = 0, YES); 

                code_size += g_put_opcode (is_multisite ? OP_QUE_MS_CONF : OP_QUE_CONF);
                if (is_multisite)
                    {
                    site_size = cur_in_conf->lval->typ.dim->size;
                    code_size += g_put_lword (site_size);
                    }
                }
#endif
            }
        else if (args->is_xpr) /* pass by value */ 
            {            
            save_stk = cur_stk;     /* In case BIF is needed to generate argument */

            if (gen_debug)  
                printf ("\n%sIN parameter\n", indent_text (g_indent++));  
                   
            expr = args->arg.xpr;

            is_multisite  = is_multisite_type (expr->typ.base_typ);
            is_array      = (expr->typ.dim != NULL);
            is_array_of   = is_array_of_type(expr->typ.base_typ);
            is_list       = is_list_type(expr->typ.base_typ);
            is_set        = is_set_type(expr->typ.base_typ);
            is_string     = is_string_type(expr->typ.base_typ);
            is_expression = ((expr->left != NULL) || (expr->right != NULL));
            BOOL is_only_multisite = (is_multisite && expr->typ.dim->next == NULL);
            
            if (is_multisite)
                queue_size += 4;  /* allocate space for 4-byte site size */
                        
            if (is_list && (!is_multisite || is_only_multisite))
                { 
                len = g_get_list_len (args->sym);
                code_size += g_tree (expr);
                if (is_multisite)
                    code_size += g_make_que_copy_op (OP_QUE_MS_LIST, &len);
                else
                    code_size += g_make_que_copy_op (OP_QUE_LIST, &len);
                }

            else if (is_set && (!is_multisite || is_only_multisite))
                { 
                len = g_get_set_len (args->sym);
                code_size += g_tree (expr);
                if (is_multisite)
                    code_size += g_make_que_copy_op (OP_QUE_MS_SET, &len);
                else
                    code_size += g_make_que_copy_op (OP_QUE_SET, &len);
                }

            else if (is_string && (!is_multisite || is_only_multisite))
                {
                len = (LWORD) args->sym->size;
                code_size += g_tree (expr);
                if (is_multisite)
                    code_size += g_make_que_copy_op (OP_QUE_MS_STR, &len);
                else
                    code_size += g_make_que_copy_op (OP_QUE_STR, &len);
                }

            else if (is_array)
                {
                // what we know is that the argument is an array.  If it is
                // multisite, then the param may not be.
                temp = lwalign(expr->typ.dim->size * expr->typ.dim->hi); // size of arg

                /* ######################################################## */
                /* Check size gets complicated because the argument and the
                   the parameter can differ if the argument is multisite.
                   Need to put this check back in with the multisite adjeustment
                */
                //if (is_conf_slice (expr)) 
                //    g_make_chk_size (temp);
                                        
                temp /= sizeof(WORD);
                
                // offset is non-zero for struct fields, such as:
                //    "test_limits[i].low_limit"
                if (is_expression || expr->value.vals.lval.offset)
                    {
                    code_size  += g_tree (expr);
                    if (is_multisite_type(expr->typ.base_typ))
                        code_size += g_make_que_ms_s_arg(temp);
                    else
                        code_size += g_make_que_s_arg(temp);
                    }
                else
                    code_size += g_queue_simple (expr->value.vals.lval.sym, NO, 0, temp); 
                } 

            else  // Simple type
                { 
                // Push numeric expression and QUE_NUM_EXPR opcode
                len = lwalign(args->sym->size);
                code_size += g_tree (expr);
                code_size += g_make_que_copy_op (OP_QUE_NUM_EXPR, &len);
                } 

/* Ken's optimization work for the last case
            else  // Simple type
                { 
                if (is_expression) 
                    {
                    code_size  += g_tree (expr);
                    val_len = g_word_size(expr->typ.base_typ);
                    if (is_multisite_type(expr->typ.base_typ))
                        code_size += g_make_que_ms_s_arg(val_len * MAX_SITES);
                    else
                        code_size += g_make_que_s_arg(val_len);
                    }
                else
                    {
                    LCOUNT tmp_word_size = g_stk_word_size(expr->value.vals.lval.sym->typ.base_typ);
                    code_size += g_queue_simple (expr->value.vals.lval.sym, NO,
                                                 0, tmp_word_size);
                    }
                } 
*/

            if (gen_debug)
                {
                printf ("\n");
                g_indent--;
                } 
            }

        else    /* pass by reference */
            {
                               
            lval        = args->arg.lval;
            sym         = lval->sym;
            index_expr  = lval->offset;
            is_array    = (lval->typ.dim != NULL);
            is_array_of = is_array_of_type(sym->typ.base_typ);
            is_list     = is_list_type(sym->typ.base_typ);
            is_set      = is_set_type(sym->typ.base_typ);
            is_string   = is_string_type(sym->typ.base_typ);
            is_cstruct  = is_conformant_struct(sym);

            if (index_expr)   /* offset for array index */ 
                {    
                /* optimize for constant index expression */ 
                if (is_const (index_expr->e_type)) 
                    {
                    index_on_stack  = NO; 
                    index_val       = index_expr->value.vals.val;
                    }
                else
                    {
                    if (gen_debug) 
                        printf ("%sg_user_queue_proc_call: Generating index expr\n",
                                indent_text (g_indent++));

                    code_size      += g_tree (index_expr); 
                    index_on_stack  = YES;
                    index_val       = 0;  

                    if (gen_debug)
                        {
                        printf ("\n"); 
                        g_indent--;
                        }
                    }
                }
            else 
                {
                index_on_stack  = NO;
                index_val       = 0;
                }

            if (is_cstruct)           
                {
                if (is_ref_arg(lval->sym->sym_class))
                    {
                    code_size += g_push_sym_ref(lval->sym, index_on_stack, index_val);
                    code_size += push_cstruct_info(lval, args->sym, descr_size);
                    total_size = descr_size + sizeof(LWORD);
                    code_size += g_make_que_copy_op(OP_QUE_CONF_STRUCT, &total_size);
                    }
                else
                    g_panic("ERROR: Can only queue test structures that are reference arguments");
                }

            else if (is_array)           
                {
                code_size += g_push_array_ref (lval, args->sym, index_on_stack, 
                                               index_val, YES); 
                if (is_list)
                    {
                    parms_size += HIDDEN_LEN_SIZE;
                    code_size += g_put_opcode (is_multisite ? OP_QUE_MS_LIST_EA_S : OP_QUE_LIST_EA_S);
                    if (is_multisite)
                        {
                        site_size = lval->sym->typ.dim->size;                      
                        code_size += g_put_lword (site_size);
                        }
                    }
                else if (is_set)
                    {
                    parms_size += HIDDEN_LEN_SIZE;
                    code_size += g_put_opcode (is_multisite ? OP_QUE_MS_SET_EA_S : OP_QUE_SET_EA_S);
                    if (is_multisite)
                        {
                        site_size = lval->sym->typ.dim->size;                      
                        code_size += g_put_lword (site_size);
                        }
                    }

                else if (args->sym->flags & ST_CONF_ARR) 
                    {
                    code_size += g_put_opcode (is_multisite ? OP_QUE_MS_CONF_EA_S : OP_QUE_CONF_EA_S);
                    }
                else
                    {
                    if (is_multisite)
                        {
                        code_size += g_put_opcode (OP_QUE_MS_EA_S);
                        if (is_array_of)  // Skip the first array of dimension
                            site_size = lval->sym->typ.dim->next->size;
                        else
                            site_size = lval->sym->typ.dim->size;
                        code_size += g_put_lword (site_size);
                        }
                    else
                        code_size += g_put_opcode(OP_QUE_EA_S);
                    }
                }

            else if (is_list) 
                {
                code_size += g_push_list_ref (sym, index_on_stack, index_val); 
                parms_size += HIDDEN_LEN_SIZE;
                code_size += g_put_opcode (is_multisite ? OP_QUE_MS_LIST_EA_S : OP_QUE_LIST_EA_S);
                if (is_multisite)
                    {
                    site_size = lval->sym->typ.dim->size;                      
                    code_size += g_put_lword (site_size);
                    }
                }    

            else if (is_set)
                {
                code_size  += g_push_set_ref (sym, index_on_stack, index_val); 
                parms_size += HIDDEN_LEN_SIZE;  /* set by ref pushes len */
                code_size += g_put_opcode (is_multisite ? OP_QUE_MS_SET_EA_S : OP_QUE_SET_EA_S);
                if (is_multisite)
                    {
                    site_size = lval->sym->typ.dim->size;                      
                    code_size += g_put_lword (site_size);
                    }
                }    

            else if (is_string)
                {
                code_size += g_push_string_ref (sym, index_on_stack, index_val);
                code_size += g_put_opcode (is_multisite ? OP_QUE_MS_EA_S : OP_QUE_EA_S);
                }

            else  // Simple type 
                {
                code_size += g_push_simple_ref (sym, index_on_stack, index_val);
                code_size += g_put_opcode (is_multisite ? OP_QUE_MS_EA_S : OP_QUE_EA_S);
                if (is_multisite)
                    {
                    site_size = expr->value.vals.lval.sym->typ.dim->size;
                    code_size += g_put_lword (site_size);
                    }
                }

            if (gen_debug)
                {
                printf ("\n");
                g_indent--;
                } 
            }
        }

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    /* Execute the queue */
    code_size += g_push_simple (return_addr, 0, 0, 0);
    /* Any I/O arguments? */
    if ((proc->proc_def->active_decl == NULL) ||
                (proc->proc_def->active_decl->typ.subr.q_flags & Q_REF_ARGS))
        code_size += g_make_exec_que(YES);
    else
        code_size += g_make_exec_que(NO);

    code_size += g_make_trap(T_TRP_EOL);
    g_make_code_block (s);

#ifdef DEBUG_BGC
    printf ("Generated %d bytes of background code\n", code_size);
#endif

    return s->next;
    }                 
    

/*-h- STMT *g_user_or_service_proc_call (stmt, code_size) 
 *
 *      STMT    *s          - points to user procedure statement
 *      LWORD   code_size   - size of code already generated
 *
 *      Generates code to evaluate all parameter expressions, 
 *      then generates user or service call instruction.
 *      Puts code block on statement structure.
 *      Returns pointer to next statement in statement list.
 */ 

EXPORT STMT *g_user_or_service_proc_call (STMT  *s, LWORD   code_size)
    {   
    BOOL   is_func;               
    PROC   *proc;
    LWORD  parm_size;
            
    if (gen_debug)  
        {
        printf ("%sUSER %s CALL: %s\n\n", indent_text (g_indent++), 
                (s->s_type == SERVICE_PROC_CALL ? "SERVICE" : ""), (s->txt)? "NULL_PTR":s->txt);
        }

    proc    = &s->typ.proc;
    is_func = (proc->typ.base_typ != 0);
    code_size = 0;

    // Generate code to push parameter expressions and lvalues on stack
    code_size += g_process_user_args (proc, &parm_size);

    // Generate routine or service call
    if (s->s_type == USER_PROC_CALL)
        code_size += g_make_user_call (proc, code_size, parm_size);
    else
        code_size += g_make_service_call (proc, code_size, parm_size);

    // If routine or service is a function, generate code to pop return
    // value off stack.  In this case, the return value is ignored.
    if (is_func)
        code_size += g_discard_ret_val (proc->typ);

    code_size += g_make_trap(T_TRP_EOL);
    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
    }    


/*-h- STMT *g_user_proc_body (stmt, code_size)
 *
 *      STMT    *s          - points to a declaration statement
 *      LWORD   code_size   - count of code already generated.
 *
 *      Returns a pointer to next statement in the statement list.
 */ 

EXPORT STMT *g_user_proc_body (STMT *s, LWORD)
    { 
    if (gen_debug)
        printf ("PROC BODY: %s\n\n", (s->txt)? "NULL_PTR":s->txt); 

    return (s->next);
    }
    

/*-h- STMT *g_user_proc_def (stmt, code_size)
 *
 *      STMT    *s          - points to a declaration statement
 *      LWORD   code_size   - count of code already generated.
 *
 *      G_user_proc_def doesn't do a damn thing.
 *      Returns a pointer to next statement in the statement list.
 */ 

EXPORT STMT *g_user_proc_def (STMT    *s, LWORD   /* code_size */)
    { 
    if (gen_debug)
        printf ("PROC DEF : %s\n\n", (s->txt)? "NULL_PTR":s->txt); 

    return (s->next);
    }
    

/*-h- STMT *g_user_proc_end (stmt, code_size)
 *
 *      STMT    *s          - points to a declaration statement
 *      LWORD   code_size   - count of code already generated.
 *
 *      G_user_proc_end generates code for the end_body statement.  This
 *      is either a procedure or function return.  Returns a pointer to  
 *      next statement in the statement list.
 *      
 */ 

EXPORT STMT *g_user_proc_end (STMT *s, LWORD code_size)
    {
    TDEF typ;

    code_size = 0;

    // If there is a valid declaration for this routine get the return type 
    // from the declaration, otherwise assume the routine is a procedure.
    if (pinfo->sym && pinfo->sym->active_decl && (pinfo->sym->active_decl == pinfo->decl))
        typ = pinfo->sym->active_decl->typ.subr.typ;
    else
        typ.base_typ = 0;

    // For a procedure: Generate a return.
    // For a function:  Generate a TRP_NO_RETURN.  If a user forgets a return,
    //    this causes a runtime trap that tells the user about the missing
    //    return.
    if (typ.base_typ == 0)  // procedure
        {                                    
        code_size += g_make_ret_proc();
        }
    else  // function
        {
        // the previous size of following string, 2 * MAX_TC_NAME_LEN + 2, is not big enough
        TEXT *module_and_program_name = (TEXT *) calloc(1, 2 * MAX_TC_NAME_LEN + 2 + 10);
        TEXT *p = strrchr(cur_mod->use_path, '/');

        sprintf(module_and_program_name, "%s/%s", (p ? p + 1: cur_mod->use_path), pinfo->sym->name);
        // check the string length; otherwise may cause memory corruption later, which is hard to debug
        if(strlen(module_and_program_name) >= 2 * MAX_TC_NAME_LEN + 2 + 10)
            g_panic ("module and function names too long"); 

        E_TERM *term = tree(L_ICON, 0, (E_TERM *)NULL, (E_TERM *)NULL);
        term->typ.base_typ = ST_LWORD;
        term->value.vals.val = dummy_size(typ, pinfo->sym->active_decl);
        code_size += g_tree(term);

        term = tree(L_SCON, 0, (E_TERM *)NULL, (E_TERM *)NULL);
        term->value.vals.str.slen = strlen(module_and_program_name);
        term->value.vals.str.sptr = module_and_program_name;
        term->typ.base_typ = ST_STRING;
        code_size += g_tree(term);

        code_size += g_make_bif_call (F_MISSING_RETURN);

        // Don't want dummy 0's on stack to count for stack size.
        // They will be handled with runtime check in missing_return() in tc_bifs.
        LWORD save_cur_stk = cur_stk;
        code_size += g_push_dummy (typ, pinfo->sym->active_decl);    
        code_size += g_make_ret_func (typ);
        *stack_use = save_cur_stk;

        free(module_and_program_name);

        // BOBG: For R12:  Replace all code in "else" by: 
        // code_size += g_make_trap(T_TRP_NO_RETURN);
        }

    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
    }
    

/*-h- STMT *g_user_return (stmt, code_size)
 *
 *      STMT    *s          - points to a declaration statement
 *      LWORD   code_size   - count of code already generated.
 *
 *      G_user_return generates code for a return statement.  This
 *      is either a procedure or function return.  Returns a pointer to  
 *      next statement in the statement list.
 */ 

EXPORT STMT *g_user_return (STMT    *s, LWORD   code_size)
    { 
    E_TERM *ret_expr;
    if (gen_debug)  
        printf ("%sRETURN : %s\n\n", indent_text (g_indent++), (s->txt)? "NULL_PTR":s->txt);
           
    ret_expr = s->typ.rval.expr;
           
    if (ret_expr == NULL)                   
        {
        code_size += g_make_ret_proc ();
        }
    else 
        {
        if (gen_debug)  
            printf ("%sGenerating return expression\n", 
                    indent_text (g_indent++));   

        g_tree (ret_expr); 

        if (gen_debug)   
            {
            g_indent--;
            printf ("\n");
            }                   
        code_size += g_make_ret_func (ret_expr->typ);
        }

    g_make_code_block (s);

    if (gen_debug)
        {
        printf ("\n");
        g_indent--;
        }

    return (s->next);
    }
    

/*-h- BOOL is_in_line_bif (bif_no)
 *
 *      COUNT   bif_no      - built-in-function number
 *
 *      Is_in_line_bif returns YES if bif_no is a built-in which is done
 *      with in-line code instead of a build_in_function call.
 */

PRIVATE BOOL is_in_line_bif (COUNT bif_no)   
    {
    switch (bif_no)
        {
        case F_MAXLEN_SET:
        case F_MAXLEN_LIST:
        case F_CONF_OFFSET: 
        case F_CONF_SIZE:
        case F_CSTRUCT_OFFSET: 
        case F_CFIELD_OFFSET: 
        case F_N_ELEM:
        case F_GET_DIM_SIZE:
        case F_TRANSPOSE: 
        case F_SCATTER_1D: 
        case F_GATHER_1D:
            return (YES);
        default:
            return (NO);
        }
    }
 
/*-h-   INT push_conf_descr (lval, parm) 
 * 
 *      LVAL        *lval       - array being passed 
 *      SYMBOL      *parm       - formal parameter
 *      BOOL         queue      - True if queue command
 * 
 *      push_conf_descr pushes the conformant array descriptor that  
 *      corresponds to lval on the stack.  The descriptor has the following 
 *      format: 
 * 
 *          LWORD   size            -- total size in bytes  
 *          LWORD   elem_size       -- size of each element (in bytes) 
 *          LWORD   num_dim         -- number of dimensions in the array 
 *          LWORD   dim1_size       -- number of elements in dimension 1 
 *          LWORD   dim2_size       -- number of elements in dimension 2 
 *            :        :                            : 
 *          LWORD   dimN_size       -- number of elements in dimension N 
 * 
 *      It returns the size of the generated code (in bytes).
 *
 *      NOTE:  The param and argument number of dimensions may differ if this
 *             an argument in a queue call and the argument is multisite.
 */ 
 
INT push_conf_descr (LVAL *lval, SYMBOL *parm, BOOL in_queue)
{ 
    DDIM        dim[200];
    LCOUNT      max_dim, dim_cntr; 
    LWORD       sym_size;
    INT         i;
    INT         code_size;
    BOOL        ms_que_arg;
    DIM_LIST    q_dim;
    
    code_size = 0;
 
  /*build an array with the formal and actual parameter's dimensions*/
    max_dim = build_ddim (dim, parm->typ.dim, lval->typ.dim);

    /* If this is a queue command and the argument is multisite, the
     *  number of dimensions of the argument will be one more than the
     *  parameter
     */
    if ((ms_que_arg = (in_queue && is_multisite_type(lval->sym->typ.base_typ))))
        {
        /* build a fake multisite dimension for the param */
        q_dim.hi = 16;
        q_dim.size = dim[0].param->size * dim[0].param->hi;
        q_dim.next = dim[0].param;
        // Max_dim must be for lval size
        dim_cntr = max_dim;
        while (--dim_cntr)
            dim[dim_cntr].param = dim[dim_cntr-1].param;
        dim[0].param = &q_dim;
        }

    /*process the dimensions in reverse order*/ 
    for (i = (INT) max_dim; --i >= 0; ) 
        { 
      /*Push the size of this dimension*/
        code_size += push_lval_dim_size (lval, dim, i);
 
      /*if the formal parameter's dimension is specified check the actual's*/ 
        if (dim[i].param->hi != ANY_HI) 
            { 
            if (dim[i].arg->hi != ANY_HI) 
                {
                if (dim[i].arg->hi != dim[i].param->hi) 
                    g_panic ("dimension size mismatch in push_conf_descr"); 
                }
            else /* don't know actual size */ 
                { 
                code_size += g_make_chk_size (dim[i].param->hi); 
                } 
            }                 
        } 
 
  /*push the number of dimensions in the array*/  
    code_size += g_make_psh_imm (G_INTG_WSIZE, &max_dim, ST_INTEGER); 
 
  /*push the element size */ 
    if (lval->sym->gsym)
        {
        sym_size = conf_descriptor_size (lval->typ.dim);
        code_size += g_make_psh (lval->sym, -(sym_size - sizeof(LWORD)), 2);
        }
    else
        {
        sym_size = lval->sym->size;
        code_size += g_make_psh_imm (G_INTG_WSIZE, &sym_size, ST_INTEGER); 
        }
 
    // Push the total size of the array.  Lie about it being in a queue
    // instruction since we need the ms dimension to be factored in.
    
    code_size += push_arr_size (lval, NO); 
 
    return (code_size);
} 
 
/*-h-   INT push_cstruct_descr (lval, parm) 
 * 
 *      LVAL        *lval       - struct being passed 
 *      SYMBOL      *parm       - formal parameter 
 * 
 *      push_cstruct_descr pushes the conformant struct descriptor that  
 *      corresponds to lval on the stack.  The descriptor has the following 
 *      format: 
 * 
 *          LWORD   struct_size     -- size of conformant struct 
 *          LWORD   cfield1_offset  -- offset of 1st conformant field
 *          LWORD   cfield1_size    -- size of 1st conformant field
 *          LWORD   cfield2_offset  -- offset of 2nd conformant field
 *          LWORD   cfield2_size    -- size of 2nd conformant field
 *            :        :                         : 
 *          LWORD   cfieldN_offset  -- offset of Nth conformant field
 *          LWORD   cfieldN_size    -- size of Nth conformant field
 *
 *      The descriptor size is (N * 2 + 1) * sizeof(LWORD).
 *      This function returns the size of the generated code (in bytes).
 */ 
 
/* BOBG (4/18/03): Don't need push_cstruct_descr() until we support creating
 *     structs in Cadence.  Currently, the 3 conformant structs--boolean_test, 
 *     float_test, and integer_test--are created in enVison so we just use
 *     push_cstruct_info(), whose g_make_psh() copies the existing cstruct
 *     descriptor to the stack.
 *
 * INT push_cstruct_descr (LVAL *lval, SYMBOL *parm)
 * { 
 * } 
 *
 * End BOBG comment */


PRIVATE INT push_cstruct_info (LVAL *lval, SYMBOL *parm, LWORD& descr_size)
{ 
    INT code_size, size;

    SYMBOL *sym = lval->sym;
    descr_size = cstruct_array_descriptor_size((GSYM_STRUCT *)sym->gsym, sym->typ.dim);

    if (parm->typ.dim)  // Currently, never occurs: Can't pass an "array of" structs
        {
        size = cstruct_descriptor_size((GSYM_STRUCT *)sym->gsym);
        code_size  = push_conf_descr(lval, parm, NO);
        code_size += g_make_psh(sym, -descr_size, size / sizeof(WORD));
        }
    else  // Treat as an array of 1 dimension (handles slice ft[i] where ft is an array of float_test)
        {
        code_size  = g_put_opcode(OP_PSH2_1);  // Make "dim #1 size" equal to 1
        code_size += g_make_psh(sym, -descr_size, descr_size / sizeof(WORD) - 2);
        }

    return code_size;
} 

 
/*-h-   INT calc_conf_descr (expr, parm, size) 
 * 
 *      E_TERM      *expr       - conformant array expression
 *      SYMBOL      *parm       - formal parameter 
 *      SYMBOL      *size       - local symbol containing the size of the array 
 *                                expression 
 * 
 *      calc_conf_descr pushes the conformant array descriptor for expr  
 *      on the stack.  A single unknown dimension can be calculated from the 
 *      size.  Multiple unknown dimensions are not allowed.  The descriptor has 
 *      the following format: 
 * 
 *          LWORD   size            -- total size in bytes  
 *          LWORD   elem_size       -- size of each element (in bytes) 
 *          LWORD   num_dim         -- number of dimensions in the array 
 *          LWORD   dim1_size       -- number of elements in dimension 1 
 *          LWORD   dim2_size       -- number of elements in dimension 2 
 *            :        :                            : 
 *          LWORD   dimN_size       -- number of elements in dimension N 
 * 
 *      It returns the size of the generated code (in bytes) 
 * 
 *      Calc_conf_descr should only be called if no lval can be found in the 
 *      expression to base the descriptor on.
 */ 
 
INT calc_conf_descr (E_TERM *expr, SYMBOL *parm, SYMBOL *size)
{ 
    DDIM        dim[200]; 
    INT         num_dims; 
    INT         i;
    INT         code_size;
    LWORD       elem_size; 
    LWORD       arr_size;
 
    code_size = 0;

  /*build the array describing each dimension*/
    num_dims = build_ddim (dim, parm->typ.dim, expr->typ.dim);

  /*determine the element size from the last dimension*/ 
    elem_size = dim [num_dims - 1].arg->size; 
    if (!elem_size) 
        g_panic ("element size unknown in calc_conf_descr");

  /*process the dimensions in reverse order*/ 
    for (i = num_dims; --i >= 0; )
        { 
      /*push the size of the current dimension*/ 
        push_expr_dim_size (expr, size, dim, i, (INT) elem_size); 
 
      /*check this dimensions size against the formal parameter's*/ 
        if (dim[i].param->hi != ANY_HI) 
            code_size += g_make_chk_size (dim[i].param->hi); 
        } 

  /*push the number of dimensions in the array*/  
    code_size += g_make_psh_imm (G_INTG_WSIZE, &num_dims,  ST_INTEGER); 
 
  /*push the size of each element*/ 
    code_size += g_make_psh_imm (G_INTG_WSIZE, &elem_size, ST_INTEGER); 
 
  /*push the total size of the array*/ 
    if (size) 
        g_push_simple (size, 0, 0, 0);
    else /* no unknowns -- calc from dimlist */ 
        { 
        arr_size = expr->typ.dim->hi * expr->typ.dim->size; 
        if (!arr_size) 
            g_panic ("No size info in calc_conf_descr");
        code_size += g_make_psh_imm (G_INTG_WSIZE, &arr_size, ST_INTEGER);
        } 
 
    return (code_size);
}    


/*-h-   LVAL *find_arr_lval (expr) 
 * 
 *      E_TERM      *expr       - expression to search for lval 
 * 
 *      Find_arr_lval searches the expression tree for an array lval that 
 *      determines the dimensions of the tree.  It is used when an expression 
 *      is passed to a conformant array to determine the dimensions of the 
 *      expressions (so that the conformant descriptor can be filled) 
 * 
 *      It returns a pointer to an LVAL if one is found, NULL otherwise.
 */ 
 
LVAL *find_arr_lval (E_TERM *expr)
{  
    PROC        *func; 
    FUNC_DESCR  *fdescr;
    LVAL        *lval;
 
  /*check for NULL*/ 
    if (!expr) 
        return (NULL); 
 
  /*expressions that are not arrays can't be it*/ 
    if (!expr->typ.dim) 
        return (NULL);

  /*if its an lval -- return it*/
    if (expr->e_type == L_IDENT) 
        return (&expr->value.vals.lval); 
 
  /*if its a function call whose type is determined by the first arg, look 
   *at the tree for the first arg*/
    if (expr->e_type == FUNC_CALL) 
        { 
        func = expr->value.vals.func; 
        if (func->proc_def && func->proc_def->sym_class == SC_BIF)
            {
            fdescr = func->proc_def->value.vals.bif;                 
            if (fdescr->flags & (RES_TYP | ARR_XFER)) 
                { 
                if (func->args->is_xpr) 
                    return (find_arr_lval (func->args->arg.xpr)); 
                else /* is an lval */ 
                    return (func->args->arg.lval); 
                } 
            }  
            return (NULL);
        }

  /*try the left and right sub-trees*/
    lval = find_arr_lval (expr->left);
    if (lval) 
        return (lval); 
    return (find_arr_lval (expr->right)); 
}
 
/*-h-   INT build_ddim (ddim, parm_dim, arg_dim) 
 * 
 *      DDIM        *ddim       - array of dimensions (returned).  Must have 
 *                                room for at least 200 dimensions
 *      DIM_LIST    *parm_dim   - formal parameter dimlist 
 *      DIM_LIST    *arg_dim    - argument dimlist 
 * 
 *      build_ddim builds an array of dimension information for the parameter 
 *      and argument.  It returns the number of dimensions found. 
 */ 
 
PRIVATE INT build_ddim (DDIM *ddim, DIM_LIST *parm_dim, DIM_LIST *arg_dim)
{ 
    INT     num_dims; 
 
  /*fill up the parameter dimensions*/
    for (num_dims = 0; parm_dim; parm_dim = parm_dim->next)
        { 
        ddim[num_dims++].param = parm_dim;
        if (num_dims >= 200) 
            g_panic ("more than 200 dimensions in push_conf_descr"); 
        }

  /*fill up the argument dimensions*/ 
    for (num_dims = 0; arg_dim; arg_dim = arg_dim->next) 
        {
        ddim[num_dims++].arg = arg_dim; 
        if (num_dims >= 200) 
            g_panic ("more than 200 dimensions in push_conf_descr"); 
        } 
 
    return (num_dims); 
}

/*-h-   INT push_conf_bound (lval, dim_num) 
 * 
 *      LVAL        *lval       - conformant array whose upper bound is desired 
 *      INT         dim_num     - dimension number whose upper bound is desired 
 * 
 *      Push_conf_bound pushes the upper bound from the conformant descriptor 
 *      of the array.  It returns the size of the generated code (in bytes) 
 * 
 *      The dim_num is the dimension number in the INDEXED lval.  For example, 
 *      consider: 
 * 
 *              in integer  : arr_3d [?,?,?] 
 * 
 *              foo (arr_3d[a]) 
 * 
 *      foo is expecting a two dimensional array.  Push_conf_bound will be 
 *      called for dimensions 1 and 2.  The corresponding dimensions are 
 *      stored in dimensions 2 and 3 of the conformant descriptor for arr_3d. 
 *      Push_conf_bound adds the difference between the two dim lists so that 
 *      the correct bound is pushed. 
 */ 
 
INT push_conf_bound (LVAL    *lval, INT     dim_num)
{

    INT dim_loc; 

  /*if indexing into the array, add the number of dimensions in the index*/
    dim_num += calc_dim_num (lval);
    dim_loc = conf_descriptor_dim_loc (lval->sym->typ.dim, dim_num);
    return (g_make_psh (lval->sym, -dim_loc, G_INTG_WSIZE));
} 
 
/*-h-   INT push_lval_dim_size (lval, ddim, dim) 
 * 
 *      LVAL    *lval       - lval whose dim size is desired 
 *      DDIM    *ddim       - array of dimension information (see build_ddim) 
 *      INT     dim         - dimension whose size is desired (first dim is 0)
 * 
 *      push_lval_dim_size pushes the size of the specified dimension on 
 *      the stack.  It returns the size of the generated code (in bytes) 
 */ 
 
PRIVATE INT push_lval_dim_size (LVAL    *lval, DDIM    *ddim, INT     dim)
{ 
    INT code_size; 
    BOOL    flag_bool;
    WORD    flag_val;
    SYMBOL  *sym_ptr;
 
    sym_ptr =  lval->sym;
    flag_val =  sym_ptr->flags;
    flag_bool =  ((flag_val & ST_CONF_ARR) != 0);
    code_size = 0;

  /*push the size of this dimension*/ 
    if (ddim[dim].arg->hi != ANY_HI) 
        code_size += g_make_psh_imm (G_INTG_WSIZE, &(ddim[dim].arg->hi), 
                                     ST_INTEGER); 
    else /* size of this dimension not known */ 
        { 
      /*if this dimension is a slice*/
        if (lval->size && (dim == 0)) 
            { 
          /*push the number of elements in the slice*/ 
            code_size += g_tree (lval->size->right); 
            } 
        else if (flag_bool) 
            { 
          /*push the upper bound from the conformant descriptor*/
            code_size += push_conf_bound (lval, dim+1);
            } 
        else /* we shouldn't be here */ 
            g_panic ("No size info for array in push_lval_dim_size"); 
        } 

    return (code_size);
} 

/*-h-   INT push_expr_dim_size (expr, size, ddim, dim, elem_size)
 *
 *      E_TERM  *expr       - expression whose dim size is desired 
 *      SYMBOL  *size       - local containing the size of the array expression
 *      DDIM    *ddim       - array of dimension information (see build_ddim) 
 *      INT     dim         - dimension whose size is desired (first dim is 0)
 *      INT     elem_size   - size of each array element (bytes)
 * 
 *      push_expr_dim_size pushes the size of the specified dimension on 
 *      the stack.  It returns the size of the generated code (in bytes) 
 */ 
 
PRIVATE INT push_expr_dim_size (E_TERM  *expr, SYMBOL  *size, DDIM    *ddim, INT     dim, INT     elem_size)
{ 
    INT         code_size; 
    INT         elems; 
    INT         unknown_cnt;
    DIM_LIST    *d;
 
    code_size = 0;

  /*if we know this dimension -- push it*/ 
    if (ddim[dim].arg->hi != ANY_HI) 
        { 
        code_size += g_make_psh_imm (G_INTG_WSIZE, &(ddim[dim].arg->hi), 
                                     ST_INTEGER); 
        return (code_size);
        } 
 
  /*make sure we have size info*/ 
    if (!size) 
        g_panic ("No size info in push_expr_dim_size");

  /*calculate the number of elements in the other dimensions*/ 
    elems = 1;
    unknown_cnt = 0;
    for (d = expr->typ.dim; d; d = d->next)        
        { 
        if (d->hi != ANY_HI) 
            elems = elems * (INT) d->hi; 
        else /* unknown size */ 
            unknown_cnt++;
        } 
    if (unknown_cnt >= 2) 
        g_panic ("multiple unknown dimensions in push_expr_dim_size");

  /* 
   * The number of elements in this dimension can be calculated from the 
   * total size of the array and the number of elements in the other  
   * dimensions and the element size of the array: 
   * 
   *    arr_size / (elems * elem_size) 
   */

    elems = elems * elem_size; 
    code_size += g_make_psh_imm (G_INTG_WSIZE, &elems, ST_INTEGER); 
    code_size += g_push_simple (size, 0, 0, 0);
    code_size += g_make_mathbool_op (T_DIV, size->typ); 

    return (code_size); 
 
}

/*-h-   INT push_dim_size (expr, dim) 
 * 
 *      E_TERM      *expr       - array expression whose upper bound is desired 
 *      INT         dim         - dimension number whose upper bound is desired 
 * 
 *      push_dim_size pushes the upper bound of the specified dimension on 
 *      the stack.  It returns the size of the generated code in bytes.  The 
 *      size of the array whose dimension is requested must already be on the 
 *      top of the stack.
 */ 
 
INT push_dim_size (E_TERM *expr, INT dim)
{ 
    PRIVATE TDEF addr_typ = {ST_LWORD, NULL, NULL};

    LVAL    *lval; 
    DDIM    ddim[200]; 
    INT     num_dims;
    INT     code_size; 
    SYMBOL  *size;
    INT     elem_size;
 
    code_size = 0;
 
  /*determine if there is an lval to size the expression*/
    lval = find_arr_lval (expr); 
 
  /*build the dimension descriptor*/
    num_dims = build_ddim (ddim, NULL, expr->typ.dim);

  /*if there was an lval*/
    if (lval) 

      /*push the size*/
        code_size += push_lval_dim_size (lval, ddim, dim - 1); 

    else /* can't find lval */ 
        { 
      /*if some dimensions are unknown, save the array size in a local*/ 
        if ((expr->typ.dim->hi * expr->typ.dim->size) == 0)        
            {
            size = g_get_local (cur_stmt, addr_typ); 
            code_size += g_make_cpy (size, G_INTG_WSIZE); 
            } 
        else 
            size = NULL;   

      /*determine the element size*/ 
        elem_size =  (INT) ddim[num_dims - 1].arg->size;

      /*push the size*/
        code_size += push_expr_dim_size (expr, size, ddim, dim - 1, elem_size);
        } 
 
    return (code_size); 
}


// BOBG: Remove code for R12

/*-h-   INT   dummy_size (typ, s )
 *      TDEF    typ     - typ of thing to push
 *      STMT    *s      - pointer to stmt that currently declares the func
 *
 *  dummy_size returns size of dummy arg that is pushed for a missing return
 */

PRIVATE INT dummy_size (TDEF typ, STMT *s)
    {
    LCOUNT      size;
    DIM_LIST    *dim;

    if (typ.dim)   /* array */
        {       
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

        return size;
        }
    else
        {
        switch (typ.base_typ)
            {
            case ST_LIST:  
            case ST_PIN_LIST:  
                if ( s )
                   {
                    if (s->typ.subr.return_len) 
                        size = s->typ.subr.return_len;
                    else
                        size = 2;
                    return size;
                   }
                break;

            case ST_SET:  
                if ( s )   
                   {
                    if (s->typ.subr.return_len)
                        size = s->typ.subr.return_len;     
                    else 
                        size = 16;

                    size = (size + 15) / 16;
                    return (size * sizeof(WORD));
                   }
                break;

            case ST_STRING:  
                if (s)
                   {
                    if (s->typ.subr.return_len)
                        size = s->typ.subr.return_len/2;
                    else
                        size = 2;
                    return (size * sizeof(WORD));
                   }
                break; 
        
            case ST_STRUCT:  
                return s->typ.subr.return_len;     

            default:
                if (typ.base_typ)
                    return g_word_size(typ.base_typ);
            } 
        }

    return 0;
    }
