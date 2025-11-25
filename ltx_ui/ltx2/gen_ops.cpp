/*  gen_ops.c - operator and expression evaluation for sets, lists, arrays
 */
/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *             Copyright 1984-1991, LTX Corporation
 */
/*
 *      REVISION HISTORY    : most recent first
 *
 *      10-22-02    son     Alignment project: Removed unsupported and unused op codes
 *	11-10-91    judd    ANSI Task Force
 *      10-31-91    JHP     removed imports and added prototype file gen_ops.h
 *      12-04-90    EYM     Changed #include <ltx_std.h> to "include/ltx_std.h".
 *      05-07-90    JHP     added negate_op to list of unary operands in 
 *                          g_array_op
 *      22-05-90    JHP     Added array size checking for conf/slice arrays 
 *                          to g_array_op()
 *      04-01-88    JTM     In  get_sclar_to_array_bif Changed NOTEQ calls to 
 *                          F_NEQ_AS_... to correct code gen problem
 *       
 *      04-10-88    NDG     added F_S_TO_A_STRING
 *                          ( in  get_sclr_to_arr_bif )
 *
 *      04-05-88   NDG      Add ST_SHORT logic
 */

#include "include/ltx_std.h"
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/bif.h"   

#include "include/gen_op_types.h"
#include "include/gen_defines.h"
#include "include/gen_opcodes.h"
#include "include/gen_ops.h"
#include "include/gen_instr.h" 
#include "include/gen_expr.h" 
#include "include/gen_lib.h" 
#include "include/gen_fct.h" 
#include "include/tp.h"
#include "include/gen.h"
#include "include/subs.h"


/*-h- COUNT g_array_op (expr) 
 *
 *      E_TERM  *e      - expression tree for array operation
 *
 *      G_array_op generates code to evaluate expr.  Based on the type of 
 *      operator, each side of the expression tree is evaluated and then
 *      a built-in function is called to perform the corresponding operation.
 *      Returns size of the code generated in BYTEs.
 *
 * Revision History:
 *      JHP     22-May-90       Added array size checking for conf/slice arrays
 *      JTM     13-Oct-88       Added code to manipulate stack usage
 */

COUNT g_array_op (E_TERM *e)

    { 

    WORD    bif_no;
    COUNT   code_size;
    LWORD   size;

    code_size = 0;                                                

                   
    bif_no = get_array_bif (e->e_type, e->left->typ.base_typ,&size);
                
    if ( (e->e_type == BIT_NOT_OP) || (e->e_type == BOOL_NOT_OP)  
        || (e->e_type == NEGATE_OP) )
        code_size += g_make_bif_expr (bif_no, e->left, NULL); 
    else                                               
        {
      /*push the two operands*/
        code_size += g_tree (e->left); 
        code_size += g_tree (e->right);
 
      /*check sizes for conf/slice arrays*/ 
        if (is_conf_slice (e->left) || is_conf_slice (e->right)) 
            { 
            code_size += g_put_opcode (OP_CHK_SIZES);            
            }
      /*generate the bif call*/ 
        code_size += g_gen_bif (bif_no);
        }

    decrement_cur_stk(size);
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;
    return (code_size);                                                 
    } 

         
/*-h- COUNT g_array_scalar_op (expr) 
 *
 *      E_TERM  *e      - expression tree for array operation
 *
 *      G_array_scalar_op generates code to evaluate expr.  Based on the 
 *      type of operator, each side of the expression tree is evaluated and
 *      then a built-in function is called to perform the corresponding 
 *      operation.  Returns size of the code generated in BYTEs.
 *
 * Revision History:
 *      JTM     13-Oct-88       Added code to manipulate stack usage
 */

COUNT g_array_scalar_op (E_TERM *e)
    { 
    BOOL    array_on_left;
    WORD    bif_no;
    COUNT   code_size;
    LWORD size;
   
    code_size       = 0;
    array_on_left   = (e->left->typ.dim != NULL);  

    bif_no = get_array_scalar_bif (e->e_type, e->left, e->right, &size);
      
    if (array_on_left)
        code_size += g_make_bif_expr (bif_no, e->left, e->right); 
    else
        code_size += g_make_bif_expr (bif_no, e->right, e->left);     

    decrement_cur_stk(size);
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    return (code_size);                                                 
    } 

         
/*-h- COUNT g_list_op (expr) 
 *
 *      E_TERM  *e      - expression tree for set operation
 *
 *      G_list_op generates code to evaluate expr.  Based on the type of 
 *      operator, each side of the expression tree is evaluated and then
 *      a built-in function is called to perform the corresponding operation.
 *      Returns size of the code generated in BYTEs.
 *  Revision History:
 *      13-Oct-88   JTM     Added code to compute stack usage
 */

COUNT g_list_op (E_TERM *e)

    { 
                        
    WORD    bif_no;
    COUNT   code_size;
    TDEF    tdef;
    LWORD   size;
   
    code_size       = 0;    
    size = 0;
                        
    bif_no = get_list_bif (e->e_type, &size);
                                        
    code_size = g_make_bif_expr (bif_no, e->right, e->left);                     
                                                             
    decrement_cur_stk(size);
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    /* since there is no BIF for "list-not-equal", the BIF for
     * "list-equal" is called and the resultant boolean is NOT(ted)
     */                                   
    if (e->e_type == NOTEQ_OP)
        {
        tdef.dim        = NULL;
        tdef.base_typ   = ST_BOOLEAN; 
        code_size += g_make_mathbool_op (T_NOT, tdef); 
        }

    return (code_size);                                                 
    } 

         
/*-h- COUNT g_scalar_op (expr) 
 *
 *      E_TERM  *e      - expression tree for array operation
 *
 *      G_scalar_op generates code to evaluate expr.  Based on the type 
 *      of operator, each side of the expression tree is evaluated and then
 *      a built-in function is called to perform the corresponding operation.
 *      Returns size of the code generated in BYTEs.
 *
 *  Revision History:
 *      13-Oct-88   JTM     Added code to compute stack usage
 */

COUNT g_scalar_op (E_TERM *e)

    { 
          
    WORD    bif_no;
    COUNT   code_size;
    LWORD   size;

    code_size = 0;
                   
    bif_no = get_scalar_bif (e->e_type, e->left->typ.base_typ, 
                             e->right->typ.base_typ, &size);

    code_size += g_make_bif_expr (bif_no, e->left, e->right);

    decrement_cur_stk(size);
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    return (code_size);                                                 
    } 


/*-h- COUNT g_compute_stack(expr,psize)
 * 
 *  E_TERM  *expr;
 *  LWORD   *psize;
 *
 *  Computes the increase in stack of the calculation of the expression tree
 *  and returns it in psize.  The size of the code generated is returned
 */
COUNT g_compute_stack(E_TERM  *expr, LWORD   *psize)
    {    
    LWORD save_stk;
    COUNT code_size;

    save_stk = cur_stk;  
    code_size = 0;

    if (expr)
        code_size += g_tree(expr);

    *psize = cur_stk - save_stk;
    return(code_size);
    }

         
/*-h- COUNT g_set_op (expr) 
 *
 *      E_TERM  *e      - expression tree for set operation
 *
 *      G_set_op generates code to evaluate expr.  Based on the type of 
 *      operator, each side of the expression tree is evaluated and then
 *      a built-in function is called to perform the corresponding operation.
 *      Returns size of the code generated in BYTEs.
 *
 *  Revision History:
 *      13-Oct-88   JTM     Added code to compute stack usage
 */

COUNT g_set_op (E_TERM *e)
    { 
    WORD    bif_no;
    COUNT   code_size;
    TDEF    tdef;
    LWORD   lsize,rsize,size;


    code_size       = 0;
                        
                               
    if ((e->e_type == GREATEQ_OP) || (e->e_type == INCLUSION_OP))
        {          
        code_size += g_compute_stack(e->right, &rsize);
        code_size += g_compute_stack(e->left,&lsize);
        }
    else
        {
        code_size += g_compute_stack(e->left,&lsize);
        code_size += g_compute_stack(e->right,&rsize);
        }

    bif_no = get_set_bif (e->e_type, lsize, rsize, &size);
                
    code_size += g_gen_bif( bif_no );

    decrement_cur_stk(size);
    if (cur_stk > *stack_use)
        *stack_use = cur_stk;

    /* since there is no BIF for "set-not-equal", the BIF for
     * "set-equal" is called and the resultant boolean is NOT(ted)
     */
    if (e->e_type == NOTEQ_OP)
        {
        tdef.dim        = NULL;
        tdef.base_typ   = ST_BOOLEAN; 
        code_size += g_make_mathbool_op (T_NOT, tdef); 
        }

    return (code_size);                                                 
    } 

         
/*-h- WORD get_array_bif (oper, op_type, psize)
 *
 *      LEX_VAL   oper    - type of operator in expression
 *      BASE_TYP  op_type - base type of operands    
 *      LWORD     *psize  - size of the operators removed from the stack
 *                          by the BIF - size of the result
 *
 *      Get_array_bif returns the built in function number for the
 *      given operator and operand_type.  Returns zero if unrecognized
 *      combination.                                         
 *
 *  Revision History:
 *      01-Dec-88   JTM     Added some missing BIFs
 *      13-Oct-88   JTM     Added code to compute stack usage
 */

WORD get_array_bif (LEX_VAL oper, BASE_TYP op_type, LWORD   *psize)
    {  
    TEXT msg[80];

    op_type = simple_type(op_type);
    switch (oper)
        {
        case ADD_OP:                                         
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_ADD_A_SHORT);
                case ST_INTEGER:    return (F_ADD_A_INTEGER);
                case ST_LWORD:      return (F_ADD_A_UNSIGNED);
                case ST_WORD:       return (F_ADD_A_WORD);
                case ST_FLOAT:      return (F_ADD_A_FLOAT);   
                case ST_DOUBLE:     return (F_ADD_A_DOUBLE); 
                case ST_STRING:     
                case ST_LIST:       
                case ST_PIN_LIST:   return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case DIVIDE_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_DIV_A_SHORT);
                case ST_INTEGER:    return (F_DIV_A_INTEGER);
                case ST_LWORD:      return (F_DIV_A_UNSIGNED);
                case ST_WORD:       return (F_DIV_A_WORD);
                case ST_FLOAT:      return (F_DIV_A_FLOAT);   
                case ST_DOUBLE:     return (F_DIV_A_DOUBLE); 
                default:            break;
                }
            break;

        case MOD_OP:
            *psize = 4;
            switch (op_type)
                {
                case ST_SHORT:      return(F_MOD_A_SHORT);
                case ST_INTEGER:    return(F_MOD_A_INTEGER);
                case ST_UNSIGNED:   return(F_MOD_A_UNSIGNED);
                case ST_WORD:       return(F_MOD_A_WORD);
                default:            break;
                }
            break;

        case GREAT_OP:
            *psize = 6;      /* Removes 2 array refs and leaves a boolean */
            switch (op_type)
                {
                case ST_SHORT:      return (F_GT_A_SHORT);
                case ST_INTEGER:    return (F_GT_A_INTEGER);
                case ST_LWORD:      return (F_GT_A_UNSIGNED);
                case ST_WORD:       return (F_GT_A_WORD);
                case ST_FLOAT:      return (F_GT_A_FLOAT);   
                case ST_DOUBLE:     return (F_GT_A_DOUBLE); 
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case LESS_OP:
            *psize = 6;      /* Removes 2 array refs and leaves a boolean */
            switch (op_type)
                {
                case ST_SHORT:      return (F_LT_A_SHORT);
                case ST_INTEGER:    return (F_LT_A_INTEGER);
                case ST_LWORD:      return (F_LT_A_UNSIGNED);
                case ST_WORD:       return (F_LT_A_WORD);
                case ST_FLOAT:      return (F_LT_A_FLOAT);   
                case ST_DOUBLE:     return (F_LT_A_DOUBLE); 
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case EQUALITY_OP:
            *psize = 6;     /* Removes 2 array refs and leaves a boolean */
            switch (op_type)
                {
                case ST_SHORT:      return (F_EQU_A_SHORT);
                case ST_INTEGER:    return (F_EQU_A_INTEGER);
                case ST_UNSIGNED:   return (F_EQU_A_UNSIGNED);
                case ST_OBJECT:     return (F_EQU_A_UNSIGNED);
                case ST_WORD:       return (F_EQU_A_WORD);  
                case ST_PIN:        return (F_EQU_A_WORD);  
                case ST_PIN_GROUP:  return (F_EQU_A_WORD);  
                case ST_FLOAT:      return (F_EQU_A_FLOAT);
                case ST_DOUBLE:     return (F_EQU_A_DOUBLE);
                case ST_STRUCT:     return (F_EQU_A_WORD);
                case ST_SET:        
                case ST_LIST:       
                case ST_PIN_LIST:   
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case NOTEQ_OP:
            *psize = 6;     /* Removes 2 array refs and leaves a boolean */
            switch (op_type)
                {
                case ST_SHORT:      return (F_NEQ_A_SHORT);
                case ST_INTEGER:    return (F_NEQ_A_INTEGER);
                case ST_UNSIGNED:   return (F_NEQ_A_UNSIGNED);
                case ST_OBJECT:     return (F_NEQ_A_UNSIGNED);
                case ST_WORD:       return (F_NEQ_A_WORD);  
                case ST_PIN:        return (F_NEQ_A_WORD);  
                case ST_PIN_GROUP:  return (F_NEQ_A_WORD);  
                case ST_FLOAT:      return (F_NEQ_A_FLOAT);
                case ST_DOUBLE:     return (F_NEQ_A_DOUBLE);
                case ST_SET:        
                case ST_LIST:       
                case ST_PIN_LIST:   
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case GREATEQ_OP:
            *psize = 6;     /* Removes 2 array refs and leaves a boolean */
            switch (op_type)
                {
                case ST_SHORT:      return (F_GE_A_SHORT);
                case ST_INTEGER:    return (F_GE_A_INTEGER);
                case ST_UNSIGNED:   return (F_GE_A_UNSIGNED);
                case ST_WORD:       return (F_GE_A_WORD);  
                case ST_FLOAT:      return (F_GE_A_FLOAT);
                case ST_DOUBLE:     return (F_GE_A_DOUBLE);
                case ST_SET:        
                case ST_LIST:       
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case LESSEQ_OP:
            *psize = 6;     /* Removes 2 array refs and leaves a boolean */
            switch (op_type)
                {
                case ST_SHORT:      return (F_LE_A_SHORT);
                case ST_INTEGER:    return (F_LE_A_INTEGER);
                case ST_UNSIGNED:   return (F_LE_A_UNSIGNED);
                case ST_WORD:       return (F_LE_A_WORD);  
                case ST_FLOAT:      return (F_LE_A_FLOAT);
                case ST_DOUBLE:     return (F_LE_A_DOUBLE);
                case ST_SET:        
                case ST_LIST:       
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case MULTIPLY_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_MUL_A_SHORT);
                case ST_INTEGER:    return (F_MUL_A_INTEGER);
                case ST_LWORD:      return (F_MUL_A_UNSIGNED);
                case ST_WORD:       return (F_MUL_A_WORD);
                case ST_FLOAT:      return (F_MUL_A_FLOAT);   
                case ST_DOUBLE:     return (F_MUL_A_DOUBLE); 
                default:            break;
                }
            break;

        case SUBTRACT_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_SUB_A_SHORT);
                case ST_INTEGER:    return (F_SUB_A_INTEGER);
                case ST_LWORD:      return (F_SUB_A_UNSIGNED);
                case ST_WORD:       return (F_SUB_A_WORD);
                case ST_FLOAT:      return (F_SUB_A_FLOAT);   
                case ST_DOUBLE:     return (F_SUB_A_DOUBLE);    
                case ST_SET:        
                case ST_LIST:       
                case ST_PIN_LIST:   return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;  

        case POWER_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_PWR_A_SHORT);
                case ST_INTEGER:    return (F_PWR_A_INTEGER);
                case ST_LWORD:      return (F_PWR_A_UNSIGNED);
                case ST_WORD:       return (F_PWR_A_WORD);
                case ST_FLOAT:      return (F_PWR_A_FLOAT);   
                case ST_DOUBLE:     return (F_PWR_A_DOUBLE); 
                default:            break;
                }
            break;            

        case BIT_RSHIFT_OP:
            *psize = 4;         /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_RS_A_SHORT);
                case ST_INTEGER:    return (F_RS_A_INTEGER);
                case ST_UNSIGNED:   return (F_RS_A_UNSIGNED);
                case ST_WORD:       return (F_RS_A_WORD);
                default:            break;
                }
            break;
        
        case BIT_LSHIFT_OP:
            *psize = 4;         /* removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_LS_A_SHORT);
                case ST_INTEGER:    return (F_LS_A_INTEGER);
                case ST_UNSIGNED:   return (F_LS_A_UNSIGNED);
                case ST_WORD:       return (F_LS_A_WORD);
                default:            break;
                }
            break;

        case BIT_RROTATE_OP:
        case BIT_LROTATE_OP:
            *psize = 4;     /* removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      
                case ST_INTEGER:    
                case ST_UNSIGNED:   
                case ST_WORD:       return (F_UNSUPPORTED_BIF);
                default:            break;
                }                         
            break;

        case BOOL_NOT_OP:
        case BIT_NOT_OP:
            *psize = 0;      /* Unary operands remove and add the same type */
            switch (op_type)
                {
                case ST_SHORT:      return (F_NOT_A_SHORT);
                case ST_BOOLEAN:    return (F_NOT_A_BOOL);
                case ST_INTEGER:    return (F_NOT_A_INTEGER);
                case ST_LWORD:      return (F_NOT_A_UNSIGNED);
                case ST_WORD:       return (F_NOT_A_WORD);
                case ST_SET:        return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case BOOL_AND_OP:
        case BIT_AND_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_AND_A_SHORT);
                case ST_BOOLEAN:    return (F_AND_A_BOOL);
                case ST_INTEGER:    return (F_AND_A_INTEGER);
                case ST_LWORD:      return (F_AND_A_UNSIGNED);
                case ST_WORD:       return (F_AND_A_WORD);
                case ST_SET:        return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case BOOL_OR_OP:
        case BIT_OR_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_OR_A_SHORT);
                case ST_BOOLEAN:    return (F_OR_A_BOOL);
                case ST_INTEGER:    return (F_OR_A_INTEGER);
                case ST_LWORD:      return (F_OR_A_UNSIGNED);
                case ST_WORD:       return (F_OR_A_WORD);
                case ST_SET:        return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case BOOL_XOR_OP:
        case BIT_XOR_OP:
            *psize = 4;          /* Removes 2 array refs and leaves one */
            switch (op_type)
                {
                case ST_SHORT:      return (F_XOR_A_SHORT);
                case ST_BOOLEAN:    return (F_XOR_A_BOOL);
                case ST_INTEGER:    return (F_XOR_A_INTEGER);
                case ST_LWORD:      return (F_XOR_A_UNSIGNED);
                case ST_WORD:       return (F_XOR_A_WORD);
                case ST_SET:        return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;      

        case NEGATE_OP:
            *psize = 0;         /* unary operands do not affect the stack */
            switch (op_type)
                {
                case ST_SHORT:      
                case ST_INTEGER:    
                case ST_UNSIGNED:   
                case ST_WORD:       
                case ST_FLOAT:      
                case ST_DOUBLE:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        default:
            break;
        }
             
    sprintf (msg, "bad operator: %d and/or op_type: %lx (get_array_bif)",
             oper, op_type);
    g_panic (msg);

    return (0);
    }


/*-h- WORD get_array_scalar_bif (oper, left_expr, right_expr, psize)
 *
 *      LEX_VAL oper    - type of operator in expression
 *      E_TERM  *left_e     - left hand side of tree
 *      E_TERM  *right_e    - right hand size of tree      
 *      LWORD   *psize      - The size of the stack reduction that the BIF causes
 *
 *      Get_array_scalar_bif returns the built in function number for the
 *      given operator and operand_types.  Returns zero if unrecognized
 *      combination.
 *
 * Revision History:                        
 *      JTM     04-Jan-88       Changed NOTEQ calls to F_NEQ_AS_... to correct code gen problem
 *      JTM     13-Oct-88       Added code to manipulate stack usage
 */

WORD get_array_scalar_bif (LEX_VAL oper, E_TERM  *left_e, E_TERM  *right_e, LWORD   *psize)
    {  
    BOOL    array_on_left; 
    BASE_TYP    left_type;
    BASE_TYP    right_type;
    TEXT    msg[80];  
    
    array_on_left   = (left_e->typ.dim != NULL);
    left_type       = simple_type(left_e->typ.base_typ);
    right_type      = simple_type(right_e->typ.base_typ);

    switch (oper)
        {
        case ADD_OP:                                                             
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            switch (left_type)
                {
                case ST_SHORT:      return (F_ADD_AS_SHORT);
                case ST_INTEGER:    return (F_ADD_AS_INTEGER);
                case ST_LWORD:      return (F_ADD_AS_UNSIGNED);
                case ST_WORD:       return (F_ADD_AS_WORD);
                case ST_FLOAT:      return (F_ADD_AS_FLOAT);   
                case ST_DOUBLE:     return (F_ADD_AS_DOUBLE); 

                case ST_LIST:
                case ST_PIN_LIST:   
                case ST_STRING:     return (F_UNSUPPORTED_BIF);

                default:            break;
                }
            break;

        case DIVIDE_OP:                                                  
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_DIV_AS_SHORT);
                    case ST_INTEGER:    return (F_DIV_AS_INTEGER);
                    case ST_LWORD:      return (F_DIV_AS_UNSIGNED);
                    case ST_WORD:       return (F_DIV_AS_WORD);
                    case ST_FLOAT:      return (F_DIV_AS_FLOAT);   
                    case ST_DOUBLE:     return (F_DIV_AS_DOUBLE); 
                    default:            break;
                    }   
                } 
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_DIV_SA_SHORT);
                    case ST_INTEGER:    return (F_DIV_SA_INTEGER);
                    case ST_LWORD:      return (F_DIV_SA_UNSIGNED);
                    case ST_WORD:       return (F_DIV_SA_WORD);
                    case ST_FLOAT:      return (F_DIV_SA_FLOAT);   
                    case ST_DOUBLE:     return (F_DIV_SA_DOUBLE); 
                    default:            break;
                    }   
                } 
            break;

        case MOD_OP:
            *psize = g_word_size(left_type);
            switch (left_type)
                {
                case ST_SHORT:      
                case ST_INTEGER:    
                case ST_LWORD:      
                case ST_WORD:       return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case MULTIPLY_OP:
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            switch (left_type)
                {
                case ST_SHORT:      return (F_MUL_AS_SHORT);
                case ST_INTEGER:    return (F_MUL_AS_INTEGER);
                case ST_LWORD:      return (F_MUL_AS_UNSIGNED);
                case ST_WORD:       return (F_MUL_AS_WORD);
                case ST_FLOAT:      return (F_MUL_AS_FLOAT);   
                case ST_DOUBLE:     return (F_MUL_AS_DOUBLE); 
                default:            break;
                }
            break;

        case SUBTRACT_OP:  
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_SUB_AS_SHORT);
                    case ST_INTEGER:    return (F_SUB_AS_INTEGER);
                    case ST_LWORD:      return (F_SUB_AS_UNSIGNED);
                    case ST_WORD:       return (F_SUB_AS_WORD);
                    case ST_FLOAT:      return (F_SUB_AS_FLOAT);   
                    case ST_DOUBLE:     return (F_SUB_AS_DOUBLE); 
                    case ST_LIST:       
                    case ST_PIN_LIST:   
                    case ST_SET:        return (F_UNSUPPORTED_BIF);
                    default:            break;
                    } 
                }
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_SUB_SA_SHORT);
                    case ST_INTEGER:    return (F_SUB_SA_INTEGER);
                    case ST_LWORD:      return (F_SUB_SA_UNSIGNED);
                    case ST_WORD:       return (F_SUB_SA_WORD);
                    case ST_FLOAT:      return (F_SUB_SA_FLOAT);   
                    case ST_DOUBLE:     return (F_SUB_SA_DOUBLE); 
                    case ST_LIST:       
                    case ST_PIN_LIST:   
                    case ST_SET:        return (F_UNSUPPORTED_BIF);
                    default:            break;
                    } 
                }
            break;  

        case POWER_OP:
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_PWR_AS_SHORT);
                    case ST_INTEGER:    return (F_PWR_AS_INTEGER);
                    case ST_LWORD:      return (F_PWR_AS_UNSIGNED);
                    case ST_WORD:       return (F_PWR_AS_WORD);
                    case ST_FLOAT:      return (F_PWR_AS_FLOAT);   
                    case ST_DOUBLE:     return (F_PWR_AS_DOUBLE); 
                    default:            break;
                    } 
                }
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_PWR_SA_SHORT);
                    case ST_INTEGER:    return (F_PWR_SA_INTEGER);
                    case ST_LWORD:      return (F_PWR_SA_UNSIGNED);
                    case ST_WORD:       return (F_PWR_SA_WORD);
                    case ST_FLOAT:      return (F_PWR_SA_FLOAT);   
                    case ST_DOUBLE:     return (F_PWR_SA_DOUBLE); 
                    default:            break;
                    } 
                }
            break;  

        case BIT_AND_OP:      
        case BOOL_AND_OP:
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */

            switch (left_type)
                {
                case ST_SHORT:      return (F_AND_AS_SHORT);
                case ST_INTEGER:    return (F_AND_AS_INTEGER);
                case ST_LWORD:      return (F_AND_AS_UNSIGNED);
                case ST_WORD:       return (F_AND_AS_WORD);
                case ST_SET:        
                case ST_BOOLEAN:    return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case BIT_OR_OP:  
        case BOOL_OR_OP:
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            switch (left_type)
                {
                case ST_SHORT:      return (F_OR_AS_SHORT);
                case ST_INTEGER:    return (F_OR_AS_INTEGER);
                case ST_LWORD:      return (F_OR_AS_UNSIGNED);
                case ST_WORD:       return (F_OR_AS_WORD);
                case ST_SET:        
                case ST_BOOLEAN:    return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case BIT_XOR_OP:
        case BOOL_XOR_OP:
            *psize = g_stk_word_size(left_type);     
                /* removes the scalar and leaves the array */
            switch (left_type)
                {
                case ST_SHORT:      return (F_XOR_AS_SHORT);
                case ST_INTEGER:    return (F_XOR_AS_INTEGER);
                case ST_LWORD:      return (F_XOR_AS_UNSIGNED);
                case ST_WORD:       return (F_XOR_AS_WORD);
                case ST_SET:        
                case ST_BOOLEAN:    return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;   

        case BIT_LSHIFT_OP:
            *psize = g_stk_word_size(left_type);
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_LS_AS_SHORT);
                    case ST_INTEGER:    return (F_LS_AS_INTEGER);
                    case ST_LWORD:      return (F_LS_AS_UNSIGNED);  
                    case ST_WORD:       return (F_LS_AS_WORD);
                    default:            break;
                    }
                }
            else
               {
                switch (left_type)
                    {
                    case ST_SHORT:     
                    case ST_INTEGER:    
                    case ST_LWORD:     
                    case ST_WORD:       
                        return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }        
            break;

        case BIT_RSHIFT_OP:
            *psize = g_stk_word_size(left_type);
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_RS_AS_SHORT);
                    case ST_INTEGER:    return (F_RS_AS_INTEGER);
                    case ST_LWORD:      return (F_RS_AS_UNSIGNED);  
                    case ST_WORD:       return (F_RS_AS_WORD);
                    default:            break;
                    }
                }
            else
               {
                switch (left_type)
                    {
                    case ST_SHORT:      
                    case ST_INTEGER:    
                    case ST_LWORD:      
                    case ST_WORD:   
                        return (F_UNSUPPORTED_BIF);    
                    default:            break;
                    }
                } 
            break;

        case BIT_LROTATE_OP:
            *psize = g_stk_word_size(left_type);
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_ROTL_AS_SHORT);
                    case ST_INTEGER:    return (F_ROTL_AS_INTEGER);
                    case ST_LWORD:      return (F_ROTL_AS_UNSIGNED);  
                    case ST_WORD:       return (F_ROTL_AS_WORD);
                    default:            break;
                    }
                }
            else
               {
                switch (left_type)
                    {
                    case ST_SHORT:      
                    case ST_INTEGER:    
                    case ST_LWORD:      
                    case ST_WORD:       
                        return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                } 
            break;

        case BIT_RROTATE_OP:
            *psize = g_stk_word_size(left_type);
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_ROTR_AS_SHORT);
                    case ST_INTEGER:    return (F_ROTR_AS_INTEGER);
                    case ST_LWORD:      return (F_ROTR_AS_UNSIGNED);  
                    case ST_WORD:       return (F_ROTR_AS_WORD);
                    default:            break;
                    }
                }
            else
               {
                switch (left_type)
                    {
                    case ST_SHORT:      
                    case ST_INTEGER:    
                    case ST_LWORD:        
                    case ST_WORD:       
                        return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                } 
            break;
        case EQUALITY_OP:
            *psize =  g_stk_word_size(left_type) + 2;
            switch (left_type)
                {
                case ST_SHORT:      return (F_EQU_AS_SHORT);
                case ST_INTEGER:    return (F_EQU_AS_INTEGER);
                case ST_LWORD:      return (F_EQU_AS_UNSIGNED);
                case ST_OBJECT:     return (F_EQU_AS_UNSIGNED);
                case ST_WORD:       return (F_EQU_AS_WORD);
                case ST_PIN:        return (F_EQU_AS_WORD);
                case ST_PIN_GROUP:  return (F_EQU_AS_WORD);
                case ST_FLOAT:      return (F_EQU_AS_FLOAT);
                case ST_DOUBLE:     return (F_EQU_AS_DOUBLE);
                case ST_SET:        
                case ST_LIST:       
                case ST_PIN_LIST:   
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case NOTEQ_OP:
            *psize = g_stk_word_size(left_type) + 2;
            switch (left_type)
                {
                case ST_SHORT:      return (F_NEQ_AS_SHORT);
                case ST_INTEGER:    return (F_NEQ_AS_INTEGER);
                case ST_LWORD:      return (F_NEQ_AS_UNSIGNED);
                case ST_OBJECT:     return (F_NEQ_AS_UNSIGNED);
                case ST_WORD:       return (F_NEQ_AS_WORD);
                case ST_PIN:        return (F_NEQ_AS_WORD);
                case ST_PIN_GROUP:  return (F_NEQ_AS_WORD);
                case ST_FLOAT:      return (F_NEQ_AS_FLOAT);
                case ST_DOUBLE:     return (F_NEQ_AS_DOUBLE);
                case ST_SET:        
                case ST_LIST:       
                case ST_PIN_LIST:   
                case ST_STRING:     return (F_UNSUPPORTED_BIF);
                default:            break;
                }
            break;

        case LESS_OP:
            *psize = g_stk_word_size (left_type) + 2;
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_LT_AS_SHORT);
                    case ST_INTEGER:    return (F_LT_AS_INTEGER);
                    case ST_LWORD:      return (F_LT_AS_UNSIGNED);
                    case ST_WORD:       return (F_LT_AS_WORD);
                    case ST_FLOAT:      return (F_LT_AS_FLOAT);
                    case ST_DOUBLE:     return (F_LT_AS_DOUBLE);
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_LT_SA_SHORT);
                    case ST_INTEGER:    return (F_LT_SA_INTEGER);
                    case ST_LWORD:      return (F_LT_SA_UNSIGNED);
                    case ST_WORD:       return (F_LT_SA_WORD);
                    case ST_FLOAT:      return (F_LT_SA_FLOAT);
                    case ST_DOUBLE:     return (F_LT_SA_DOUBLE);
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            break;

        case GREAT_OP:
            *psize = g_stk_word_size (left_type) + 2;
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_GT_AS_SHORT);
                    case ST_INTEGER:    return (F_GT_AS_INTEGER);
                    case ST_LWORD:      return (F_GT_AS_UNSIGNED);
                    case ST_WORD:       return (F_GT_AS_WORD);
                    case ST_FLOAT:      return (F_GT_AS_FLOAT);
                    case ST_DOUBLE:     return (F_GT_AS_DOUBLE);
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_GT_SA_SHORT);
                    case ST_INTEGER:    return (F_GT_SA_INTEGER);
                    case ST_LWORD:      return (F_GT_SA_UNSIGNED);
                    case ST_WORD:       return (F_GT_SA_WORD);
                    case ST_FLOAT:      return (F_GT_SA_FLOAT);
                    case ST_DOUBLE:     return (F_GT_SA_DOUBLE);
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            break;       

        case GREATEQ_OP:
            *psize = g_stk_word_size (left_type) + 2;
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_GE_AS_SHORT);
                    case ST_INTEGER:    return (F_GE_AS_INTEGER);
                    case ST_LWORD:      return (F_GE_AS_UNSIGNED);
                    case ST_WORD:       return (F_GE_AS_WORD);
                    case ST_FLOAT:      return (F_GE_AS_FLOAT);
                    case ST_DOUBLE:     return (F_GE_AS_DOUBLE);
                    case ST_SET:        
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_GE_SA_SHORT);
                    case ST_INTEGER:    return (F_GE_SA_INTEGER);
                    case ST_LWORD:      return (F_GE_SA_UNSIGNED);
                    case ST_WORD:       return (F_GE_SA_WORD);
                    case ST_FLOAT:      return (F_GE_SA_FLOAT);
                    case ST_DOUBLE:     return (F_GE_SA_DOUBLE);
                    case ST_SET:        
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            break;

        case LESSEQ_OP:
            *psize = g_stk_word_size (left_type) + 2;
            if (array_on_left)
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_LE_AS_SHORT);
                    case ST_INTEGER:    return (F_LE_AS_INTEGER);
                    case ST_LWORD:      return (F_LE_AS_UNSIGNED);
                    case ST_WORD:       return (F_LE_AS_WORD);
                    case ST_FLOAT:      return (F_LE_AS_FLOAT);
                    case ST_DOUBLE:     return (F_LE_AS_DOUBLE);
                    case ST_SET:        
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            else
                {
                switch (left_type)
                    {
                    case ST_SHORT:      return (F_LE_SA_SHORT);
                    case ST_INTEGER:    return (F_LE_SA_INTEGER);
                    case ST_LWORD:      return (F_LE_SA_UNSIGNED);
                    case ST_WORD:       return (F_LE_SA_WORD);
                    case ST_FLOAT:      return (F_LE_SA_FLOAT);
                    case ST_DOUBLE:     return (F_LE_SA_DOUBLE);
                    case ST_SET:        
                    case ST_STRING:     return (F_UNSUPPORTED_BIF);
                    default:            break;
                    }
                }
            break;



        default:
            break;
        }
                  
    *psize = 0;
    sprintf (msg, 
             "bad operator: %d and/or left_type: %lx (get_array_scalar_bif)",
             oper, left_type);
    g_panic (msg);

    return (0);
    }


/*-h- WORD get_list_bif (oper, psize)
 *
 *      LEX_VAL oper    - type of operator in expression
 *      LWORD   *psize      - size of the stack to remove
 *
 *      Get_array_bif returns the built in function number for the
 *      given operator.  Returns zero if unrecognized type.
 *
 *  Revision History:
 *      13-Oct-88   JTM    Added code to compute stack usage
 */

WORD get_list_bif (LEX_VAL oper, LWORD *psize)
    {  
    TEXT msg[80];

    switch (oper)
        {
        case ADD_OP:
                                *psize = g_stk_word_size(ST_LIST);      
                                    /* removes the address of one of the ops */
                                return (F_ADD_LIST);
        case SUBTRACT_OP:       
                                *psize = g_stk_word_size(ST_LIST);      
                                    /* removes the address of one of the ops */
                                return (F_REMOVE_LIST);                                    

        case EQUALITY_OP:       
                                *psize = 2*g_stk_word_size(ST_LIST)-G_STK_BOOL_WSIZE;
                                    /* Removes both addresses and leaves a BOOL */
                                return (F_EQUALITY_LIST);
        case NOTEQ_OP:          
                                *psize = 2*g_stk_word_size(ST_LIST)-G_STK_BOOL_WSIZE;
                                    /* Removes both addresses and leaves a BOOL */
                                return (F_EQUALITY_LIST);
        case INCLUSION_OP:      
                                *psize = g_stk_word_size(ST_LIST)+G_STK_WORD_WSIZE-G_STK_BOOL_WSIZE;
                                    /* Removes the word, the address and leaves
                                       a bool.  Will depend on type when other base types 
                                       for lists are available            */
                                return (F_INCLUSION_LIST);
        default:                
            sprintf (msg, "bad operator: %d (get_list_bif)", oper);
            g_panic (msg);
            return (0); 
        }
    }


/*-h- WORD get_scalar_bif (oper, left_type, right_type, psize)
 *
 *      LEX_VAL oper    - type of operator in expression
 *      BASE_TYP    l_type      - base type of left hand operand
 *      BASE_TYP    r_type      - base type of right hand operand         
 *      LWORD   *psize      - Size of the operands removed from the stack
 *
 *      Get_scalar_bif returns the built in function number for the
 *      given operator and operand types.  Returns zero if unrecognized
 *      combination.
 */

WORD get_scalar_bif (LEX_VAL oper, BASE_TYP    l_type, BASE_TYP    r_type, LWORD   *psize)
    {  
    TEXT msg[80];

    l_type = simple_type(l_type);
    r_type = simple_type(r_type);

    switch (oper)
        {
        case BIT_LSHIFT_OP:
            *psize = g_stk_word_size(l_type);   /* Removes 2 of type, but leaves one */
            switch (l_type)
                {                                               
                case ST_SHORT:      return (F_L_SHIFT_SHORT);
                case ST_INTEGER:    return (F_L_SHIFT_INTEGER);
                case ST_LWORD:      return (F_L_SHIFT_UNSIGNED);
                case ST_WORD:       return (F_L_SHIFT_WORD);
                default:            break;
                }
            break;

        case BIT_RSHIFT_OP:
            *psize = g_stk_word_size(l_type);   /* Removes 2 of type, but leaves one */
            switch (l_type)
                {
                case ST_SHORT:      return (F_R_SHIFT_SHORT);
                case ST_INTEGER:    return (F_R_SHIFT_INTEGER);
                case ST_LWORD:      return (F_R_SHIFT_UNSIGNED);
                case ST_WORD:       return (F_R_SHIFT_WORD);
                default:            break;
                }
            break;

        case BIT_LROTATE_OP:
            *psize = g_stk_word_size(l_type);   /* Removes 2 of type, but leaves one */
            switch (l_type)
                {
                case ST_SHORT:      return (F_L_ROTATE_SHORT);
                case ST_INTEGER:    return (F_L_ROTATE_INTEGER);
                case ST_LWORD:      return (F_L_ROTATE_UNSIGNED);
                case ST_WORD:       return (F_L_ROTATE_WORD);
                default:            break;
                }
            break;

        case BIT_RROTATE_OP:
            *psize = g_stk_word_size(l_type);   /* Removes 2 of type, but leaves one */
            switch (l_type)
                {
                case ST_SHORT:      return (F_R_ROTATE_SHORT);
                case ST_INTEGER:    return (F_R_ROTATE_INTEGER);
                case ST_LWORD:      return (F_R_ROTATE_UNSIGNED);
                case ST_WORD:       return (F_R_ROTATE_WORD);
                default:            break;
                }
            break;

        case POWER_OP:
            *psize = g_stk_word_size(l_type);   /* Removes 2 of type, but leaves one */
            switch (l_type)
                {
                case ST_SHORT:      return (F_POW_SHORT);
                case ST_INTEGER:    return (F_POW_INTEGER);
                case ST_LWORD:      return (F_POW_UNSIGNED);
                case ST_WORD:       return (F_POW_WORD);
                case ST_FLOAT:      return (F_POW_FLOAT);
                case ST_DOUBLE:     return (F_POW_DOUBLE);
                default:            break;
                }
            break; 

        default:
            break;
        }

    sprintf (msg, 
             "bad operator: %d, l_type: %lx, or r_type: %lx (get_scalar_bif)",
             oper, l_type, r_type);
    g_panic (msg);

    return (0);   
    }


/*-h- COUNT get_sclr_to_arr_bif (e_type)
 *
 *      BASE_TYP  e_type  - base type of elements
 *
 *      Get_sclr_to_arr_bif returns the built-in-function number needed
 *      to assign a scalar to an array.  Returns 0 if unknown type.         
 */

COUNT get_sclr_to_arr_bif (BASE_TYP e_type)
    { 
    TEXT msg[80];

    switch (simple_type(e_type))
        {
        case ST_SHORT:      return (F_S_TO_A_SHORT);
        case ST_INTEGER:    return (F_S_TO_A_INTEGER);
        case ST_LWORD:      return (F_S_TO_A_UNSIGNED);
        case ST_OBJECT:     return (F_S_TO_A_UNSIGNED);
        case ST_WORD:       return (F_S_TO_A_WORD);
        case ST_PIN:        return (F_S_TO_A_WORD);
        case ST_PIN_GROUP:  return (F_S_TO_A_WORD);
        case ST_FLOAT:      return (F_S_TO_A_FLOAT);   
        case ST_DOUBLE:     return (F_S_TO_A_DOUBLE); 
        case ST_SET:        return (F_S_TO_A_SET); 
        case ST_STRING:     return (F_S_TO_A_STRING); 
        case ST_LIST:       return (F_S_TO_A_LIST);
        case ST_PIN_LIST:   return (F_S_TO_A_LIST);
        case ST_BOOLEAN:    return (F_S_TO_A_BOOL);
        default:            
            sprintf (msg, "bad type: %lx in (get_sclr_to_arr_bif)", e_type);
            g_panic (msg);
            return (0);
        }
    }


/*-h- WORD get_set_bif (oper, lsize, rsize, psize)
 *
 *      LEX_VAL oper    - type of operator in expression
 *      LWORD   lsize       - Size of the left hand expression on the stack
 *      LWORD   rsize       - Size of the right hand expression on the stack
 *      LWORD   *psize;     - Size of the operands to remove
 *
 *      Get_array_bif returns the built in function number for the
 *      given operator.  Returns zero if unrecognized type. 
 *
 *  Revision History
 *      13-Oct-88   JTM     Added code to compute stack usage
 */

WORD get_set_bif (LEX_VAL oper, LWORD lsize, LWORD rsize, LWORD *psize)

    {  

    TEXT msg[80];       
    LWORD bigger;
    if (lsize > rsize)
        bigger = lsize;
    else
        bigger = rsize;
    
    switch (oper)
        {
        case BIT_AND_OP:                                  
                            /* Both get removed and the result is as big as the larger */
                            *psize = (lsize+rsize)-bigger;
                            return (F_AND_SET);
        case BIT_OR_OP:         
                            /* Both get removed and the result is as big as the larger */
                            *psize = (lsize+rsize)-bigger;
                            return (F_OR_SET);
        case BIT_XOR_OP:        
                            /* Both get removed and the result is as big as the larger */
                            *psize = (lsize+rsize)-bigger;
                            return (F_XOR_SET);
        case BIT_LSHIFT_OP:     
                            /* The right operand is removed only */
                            *psize = rsize;
                            return (F_LEFT_SHIFT_SET);
        case BIT_RSHIFT_OP:     
                            /* The right operand is removed only */
                            *psize = rsize;
                            return (F_RIGHT_SHIFT_SET);
        case BIT_LROTATE_OP:    
                            /* The right operand is removed only */
                            *psize = rsize;
                            return (F_LFT_ROTATE_SET);
        case BIT_RROTATE_OP:    
                            /* The right operand is removed only */
                            *psize = rsize;
                            return (F_RT_ROTATE_SET);
        case SUBTRACT_OP:       
                            /* Both get removed and the result is as big as the larger */
                            *psize = (lsize+rsize)-bigger;
                            return (F_REMOVE_SET);
        case BIT_NOT_OP:        
                            *psize = 0;
                            return (F_NOT_SET);
        case EQUALITY_OP:              
                            *psize = (lsize+rsize)-G_STK_BOOL_WSIZE;
                            /* Both sets are removed and a boolean is left */
                            return (F_EQUALITY_SET);
        case NOTEQ_OP:          
                            *psize = (lsize+rsize)-G_STK_BOOL_WSIZE;
                            /* Both sets are removed and a boolean is left */
                            return (F_EQUALITY_SET);
        case LESSEQ_OP:         
                            *psize = (lsize+rsize)-G_STK_BOOL_WSIZE;
                            /* Both sets are removed and a boolean is left */
                            return (F_INCLUSION_SET);
        case GREATEQ_OP:        
                            *psize = (lsize+rsize)-G_STK_BOOL_WSIZE;
                            /* Both sets are removed and a boolean is left */
                            return (F_INCLUSION_SET);  
        case INCLUSION_OP:      
                            *psize = (lsize+rsize)-G_STK_BOOL_WSIZE;
                            /* Both sets are removed and a boolean is left */
                            return (F_INCLUSION_SETELEM);
        default:                
            sprintf (msg, "bad operator: %d (get_set_bif)", oper);
            g_panic (msg);
            return (0); 
        }
    }


/*-h- BOOL is_array_or_struct_op (expr)
 *
 *      E_TERM  *e  - expression 
 *
 *      Returns yes if either: 
 *         1) Both e->right or e->left is an array or struct
 *         2) e->left is an array and e->right is NULL;
 */

BOOL is_array_or_struct_op (E_TERM *e)
    {
    if (!e->left)
        return (NO);

    else if (e->left && !e->right)
        {
        if (e->left->typ.dim)
            return (YES);
        else
            return (NO);
        } 

    else
        {
        if ((e->right->typ.dim && e->left->typ.dim) ||
           (is_struct_type(e->right->typ.base_typ) && is_struct_type(e->left->typ.base_typ)))
            return (YES);
        else
            return (NO);
        }
    }


/*-h- BOOL is_array_scalar_op (expr)
 *
 *      E_TERM  *e  - expression 
 *
 *      Is_array_op returns yes if either e->right or e->left is an array.
 */

BOOL is_array_scalar_op (E_TERM *e)

    { 
    if (!e->left || !e->right)
        return (NO);

    else
        {
        if (e->right->typ.dim || e->left->typ.dim)
            return (YES);
        else
            return (NO);
        }
    }


/*-h- BOOL is_list_op (expr)
 *
 *      E_TERM  *e  - expression 
 *
 *      Is_list_op returns yes if both e->right and e->left is a list or
 *      if e->left is present and e->right is a list.
 */

BOOL is_list_op (E_TERM *e)

    {
    if (!e->left || !e->right)
        return (NO);

    else if (is_list_type(e->right->typ.base_typ))
        return (YES);

    else
        return (NO);
    }


/*-h- BOOL is_scalar_op (expr)
 *
 *      E_TERM  *e  - expression 
 *
 *      Is_scalar_op returns yes if e->e_type is a scalar operator
 *      which is to be handled by a call to built-in-function (as apposed
 *      to being an instruction)
 */

BOOL is_scalar_op (E_TERM *e)
                    
    {
    switch (e->e_type)
        {
        case BIT_LSHIFT_OP:
        case BIT_RSHIFT_OP:
        case BIT_LROTATE_OP:
        case BIT_RROTATE_OP:
        case POWER_OP:
            return (YES);
        default:
            return (NO);
        }
    } 


/*-h- BOOL is_set_op (expr)
 *
 *      E_TERM  *e  - expression 
 *
 *      Is_set_op returns yes if either e->right or e->left is a set or
 *      if e->left is an set and e->right is NULL.
 */

BOOL is_set_op (E_TERM *e)

    {
    if (!e->left)
        return (NO);

    else if (e->left && !e->right)
        {
        if (is_set_type(e->left->typ.base_typ))
            return (YES);
        else
            return (NO);
        } 

    else 
        {
        if (is_set_type(e->right->typ.base_typ) ||
            is_set_type(e->left->typ.base_typ))
            return (YES);
        else
            return (NO);  
        }
    }
