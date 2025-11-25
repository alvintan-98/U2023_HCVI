/****************************************************************************
**  evx_stmts.c - Parser for Cadence calling enVision etics, expressions, and
**                objects test statements. 
**
**      Copyright 1988-1998, LTX Corporation, Westwood, MA  
**
** REVISION HISTORY:
**
**  08-11-13    Albert  Added evx_exec_output_summary function which is used to 
**                      parse new output_summary BIF
**  02-04-08    phud    Added CAST_OK to ARG_LIST pointer conversions.
**  98-04-24    jtao    Added calling enVision objects instuctions.
**  98-04-23    jtao    Moved ken's etic instuctions from misc_stmts.c to here.
**  98-04-23    jtao    Created
*/
#include <stdlib.h>
#include <assert.h>
#include "include/ltx2.h"
#include "include/util.h"
#include "include/func_tab.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_data_types.h"
#include "include/saps.h"
#include "include/expr.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/t_stmts_util.h"
#include "include/statement.h"
#include "include/bif.h"
#include "include/evx_stmts.h"
#include "include/evx_stmts.ph"
#include "mtplib/ev_type.h"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/lex_defs.h"
#include "include/ltx2_debug.h"
#include "tm_tbox/dsp_supp.dir/dsp_supp_data_types.h"
#include "include/debugger.h"


/* -------------- ETIC relevant header files ------------------ */

#include "include/decs.h"
#include "include/iostmt.h"
#include "include/sbif.h"
#include "../ltx_mtp/mtplib/mtp_proc_info.hxx"

//#define MTP_TESTING   // Uncomment for debugging printf's

/* ------------  ETIC processing-relevant defines below ---------------------*/
#define ETIC_ARG_NOT_NEEDED 1


PRIVATE VOID parse_get_set_expr(LWORD proc_no, STMT *stmt);
PRIVATE VOID parse_eval_expr(BASE_TYP cadence_type, E_TERM *term);



PRIVATE LWORD get_arg_size (TDEF type)
    {
    if (type.base_typ & ST_FLOAT)
        {
        return (sizeof (FLOAT));
        }
    else if (type.base_typ & (ST_BOOLEAN | ST_SHORT | ST_WORD | ST_PIN | ST_PIN_GROUP))
        {
        return (sizeof (WORD)); // TC's BOOLs are WORD size not LWORD.
        }
    else if (type.base_typ & (ST_LWORD | ST_INTEGER)) 
        {
        return (sizeof (INT));
        }
    else if (type.base_typ & ST_DOUBLE)
        {
        return (sizeof (DOUBLE));
        }
    else
        {
        p_error (GENERIC, "Unidentified argument type to the etic"); 
        }
    return (0);
    }


/*-h- PRIVATE INT cadence_to_envision_type(BASE_TYP cadence_type)
**                                                                           
**      BASE_TYP cadence_type - Cadence data type.  
**                                                                           
**      Returns enVision data type corresponding to the passed-in
**      Cadence data type.
*/

PRIVATE INT cadence_to_envision_type(BASE_TYP cadence_type)
    {
    switch (simple_type(cadence_type))
        {
        case ST_FLOAT:
        case ST_DOUBLE:
            return EXPR_REAL;

        case ST_INTEGER:
        case ST_SHORT:
        case ST_WORD:
        case ST_LWORD:
            return EXPR_INTEGER;

        case ST_BOOLEAN:
            return EXPR_BOOLEAN;

        case ST_STRING:
            return EXPR_STRING;

        case ST_PIN:
        case ST_PIN_GROUP:
        case ST_PIN_LIST:
            return EXPR_PIN;

        default:
            p_error(GENERIC, "This data type is not supported");
            return 0; 
        }
    }


/*  ------------------------------------------------------------------------
   This routine slurps an item from Cadence with the correct datatype-specific
   processing and then allocates an ARG_LIST structure that is also properly filled
   in.
   Furthermore, a running tally of bytes is augmented with the number of bytes
   appropriate for the given datatype.
   WARNING! The allocated memory is never freed. This is indeed a memory leak. This
   is a known and presently accepted practice. 
   ------------------------------------------------------------------------
*/

PRIVATE ARG_LIST * etic_parse_arg (TDEF type, LWORD * p_byte_tally)
    {
    ARG_LIST * p_parsed_item;

    // Etics are only tested on the following argument types.  The code may
    // work with other simple types, but we can't assume that.
    if ((simple_type(type.base_typ) &
            (ST_INTEGER | ST_BOOLEAN | ST_STRING | ST_DOUBLE | ST_PIN_TYPE)) == 0)
        p_error (UNKNOWN_ARG, d_find_types(type));

    // If this is a multisite argument ... 
    if (is_multisite_type(type.base_typ))
        {
        if (type.dim == 0)
            type.dim = &array;             // Make a 1-d array a legal type.
        else 
            type.dim = &dim2_anysize;      // Make a 2-d array a legal type.

        // We support limited casting for multisite numeric types with ETICs.
        // The casting is done in the evx_eval_etic() function in the TC.  We
        // don't use the builtin casts because they don't support arrays
        // (i.e. multisite).
        if (type.base_typ & ST_DOUBLE)
            type.base_typ |= ST_FLOAT; // Double will take float
        else if (type.base_typ & ST_INTEGER)
            type.base_typ |= (ST_WORD | ST_LWORD); // Integer will take l/word.

        // Parse arg, scalars are OK.
        p_parsed_item = need_expr_arg (type, DEFAULT_TC | SCALAR);
        }
    else // Scalar argument or array arg
        {
        // Parse arg, cast to wider type is OK
        p_parsed_item = need_expr_arg (type, CAST_WIDER_NUM);

        if (type.base_typ & (ST_NUMERIC | ST_BOOLEAN | ST_PIN | ST_PIN_GROUP)) 
            (*p_byte_tally) += lwalign(get_arg_size(type));
        }

    return (p_parsed_item);
    }


/*-h-   BOOL evx_exec_output_summary (STMT *s).......................................
**                                                                           :
**      STMT        *s          - the statement that is parsed               :
**                                                                           :
**      Parses a "execute <object>..." test statement.                       :
**      This statement causes the named object to be passed to the envision  :
**      system for execution.  This function returns YES, if the current     :
**      stmt is calling enVision object. NO, otherwise.                      :
**                                                                           :
**      The BIF expects the following stack structure...                     :
**                                                                           :
**      [string ("lot" or "sublot")          ]                               :
**      [string ("partial" or "final")       ]                               :
**                                                                           :
**...........................................................................:
*/
VOID evx_exec_output_summary (BOOL func_call, VOID *arg2)
{
    ARG_LIST *p_report_type, *p_lot_type;
    E_TERM *term;
    STMT *s;

    /* make choice between E_TERM* and STMT* for arg2 */
    /* E_TERMs are used for function calls (the BIF returns a value)   */
    /* STMTs are used for procedures (the BIF does not return a value) */
    term = (func_call? (CAST_OK E_TERM *)arg2: NULL);
    s = (func_call? NULL:  (CAST_OK STMT *)arg2);

    /* Fill the stack */
    p_lot_type = get_expr_arg (string_typ, DEFAULT_TC);
    need (O_COMMA);
    p_report_type = get_expr_arg (string_typ, DEFAULT_TC);

    /*****************************************************************/
    /* Put the last value onto the stack.                            */
    /*****************************************************************/
    p_lot_type->next = p_report_type;
    need (O_RPAREN);

    if (func_call)
    {
       term->typ.base_typ = ST_LWORD;
       term->value.vals.func->args = p_lot_type;
       term->value.vals.func->proc_no = F_EVX_OUTPUT_SUMMARY;
    }
    else
    {
       s->typ.proc.typ.base_typ = ST_LWORD;
       s->typ.proc.args = p_lot_type;
       s->typ.proc.proc_no = F_EVX_OUTPUT_SUMMARY;
    }
} 

/*-h-   BOOL evx_exec_objects (STMT *s).......................................
**                                                                           :
**      STMT        *s          - the statement that is parsed               :
**                                                                           :
**      Parses a "execute <object>..." test statement.                       :
**      This statement causes the named object to be passed to the envision  :
**      system for execution.  This function returns YES, if the current     :
**      stmt is calling enVision object. NO, otherwise.                      :
**                                                                           :
**      The BIF expects the following stack structure...                     :
**                                                                           :
**      [object type (cmd)]                  ]                               :
**      [object name string                  ]                               :
**      [flag to indicate optional items     ]                               :
**      [... optional items put on the stack ]                               :
**                                                                           :
**...........................................................................:
*/
BOOL evx_exec_objects (STMT *s)
    {
    WORD       object_type       = 0;
    WORD       optional_flag     = 0;
    LWORD      data_type_flag    = 0;
    LWORD status_flag            = 0; 

    ARG_LIST *p_object_list_head = NULL, *p_object_list_tail = NULL;
    
    ARG_LIST *p_object_type = NULL, *p_object_name = NULL, *p_optional = NULL,
             *p_object_entry = NULL, *p_object_bin = NULL, *p_object_exit_port = NULL,
             *p_object_index = NULL, *p_object_result = NULL,
             *p_object_status = NULL, *p_data_type_flag = NULL;

    /* OK, so far we've parsed, 'execute ...' and now we need the
     * type and name of the object*/

     /*these commands are defined in cmds.h*/
    if (found_id("flow"))                    object_type = EV_NEW_FLOW;
    else if (found_id("subflow"))            object_type = EV_SUBFLOW;
    else if (found_id("flownode"))           object_type = EV_FLOWNODE;
    else if (found_id("microflow"))          object_type = EV_MICRO_FLOW;
    else if (found_id("levels"))             object_type = EV_LEVELS;
    else if (found_id("pattern_sequence"))   object_type = EV_PAT_SEQ;
    else if (found_id("expr_context"))       object_type = EV_EXPR_CONTEXT;
    else if (found_id("search"))             object_type = EV_SEARCH;
    else if (found_id("bin"))                object_type = EV_BIN;
    else
        return NO;
    /* fill in the object type */
    p_object_type = fill_expr_arg(fill_int_expr (ST_WORD,(LCOUNT)object_type));

    /* fill in the object name */
    p_object_name =  need_expr_arg (string_typ, DEFAULT_TC);
   
    /* set a flag of the optional items. It will be reassigned later */
    p_optional = fill_expr_arg(fill_int_expr (ST_WORD, optional_flag));
    
    /* I begin building up the ARG_LIST linked list where the last thing in
       the linked list will be the first on the TC stack.
       
       [object type (cmd)]<-- top of stack
       [object name]
       [flag]
       [optional items]
    */

    p_object_type->next = NULL;
    p_object_name->next = p_object_type;
    p_optional->next = p_object_name;
    p_object_list_head = p_optional;
    p_object_list_tail = p_object_type;

    /* set optional itmes */
    if (object_type == EV_NEW_FLOW || object_type == EV_BIN)
        {
        if (object_type == EV_NEW_FLOW)
            {
            if (found(K_AT))
                /* set entry point in the object */
                p_object_entry = need_expr_arg (string_typ, DEFAULT_TC);
            else
                /*if the entry point is omitted, then OnStart entry will be used*/
                p_object_entry = fill_expr_arg (fill_str_expr("OnStart"));

            p_object_entry->next = p_object_list_head;
            p_object_list_head = p_object_entry;
            }

        if (found_id("bin"))
            {
            need_id("into");

            if (object_type == EV_BIN)
                p_object_bin =  need_lval_arg(&integer_typ);
            else
                p_object_bin = getf_lval_arg(integer_array_typ, SCALAR);
                
            // Make sure it's sized properly and declared multisite if it's an array.
            int nDims = num_dims(p_object_bin->arg.lval->typ);
            if (nDims > 1 || (nDims == 1 &&
                            !is_multisite_type(p_object_bin->arg.lval->typ.base_typ)))
                {
                char sname[1024];
                sprintf(sname, "'%s'", p_object_bin->arg.lval->sym->name);
                p_error(MULT_SCAL_MSCAL, sname);
                }

            optional_flag |= OBJECT_BIN;

            if (nDims > 0)
                optional_flag |= OBJECT_BIN_MULT;

            p_object_bin->next = p_object_list_head;
            p_object_list_head = p_object_bin;
    	    }
        }
    else if (object_type == EV_SUBFLOW || object_type == EV_FLOWNODE)
        {
        if (found_id("exit"))
            {
            need_id("port");
            need_id("into");

            p_object_exit_port = getf_lval_arg(integer_array_typ, SCALAR);

            // Make sure it's sized properly and declared multisite if it's an array.
            int nDims = num_dims(p_object_exit_port->arg.lval->typ);
            if (nDims > 1 || (nDims == 1 &&
                     !is_multisite_type(p_object_exit_port->arg.lval->typ.base_typ)))
                {
                char sname[1024];
                sprintf(sname, "'%s'", p_object_exit_port->arg.lval->sym->name);
                p_error(MULT_SCAL_MSCAL, sname);
                }

            optional_flag |= OBJECT_EXIT_PORT;

            if (nDims > 0)
                optional_flag |= OBJECT_EXIT_PORT_MULT;

            p_object_exit_port->next = p_object_list_head;
            p_object_list_head = p_object_exit_port;
            }	
        }    
    else if (object_type == EV_MICRO_FLOW || object_type == EV_SEARCH)
        {
        if (object_type == EV_MICRO_FLOW)
            {
            if (found(K_AT))
                {
                need_id("index");
                p_object_index = need_expr_arg(word_typ, DEFAULT_TC);
                }
            else
                //default starting index is 1
                p_object_index = fill_expr_arg(fill_int_expr (ST_WORD, 1));

            p_object_index->next = p_object_list_head;
            p_object_list_head = p_object_index;
            }

        if (found_id("result"))
            {
            need_id("into");

            if (object_type == EV_SEARCH)
                p_object_result = need_lval_arg(&real_typ);
            else
                p_object_result = getf_lval_arg(real_array_typ, SCALAR);

            // Make sure it's sized properly and declared multisite if it's an array.
            int nDims = num_dims(p_object_result->arg.lval->typ);
            if (nDims > 1 || (nDims == 1 &&
                     !is_multisite_type(p_object_result->arg.lval->typ.base_typ)))
                {
                char sname[1024];
                sprintf(sname, "'%s'", p_object_result->arg.lval->sym->name);
                p_error(MULT_SCAL_MSCAL, sname);
                }

            optional_flag |= OBJECT_RESULT;

            if (nDims > 0)
                optional_flag |= OBJECT_RESULT_MULT;

            if (p_object_result->arg.lval->typ.base_typ & ST_DOUBLE)
                {
                data_type_flag |= ST_DOUBLE;
                }
            else if (p_object_result->arg.lval->typ.base_typ & ST_FLOAT)
                {
                data_type_flag |= ST_FLOAT;
                }
            p_data_type_flag = fill_expr_arg(fill_int_expr(ST_LWORD, data_type_flag));
	    
            p_data_type_flag->next = p_object_list_head;
            p_object_result->next = p_data_type_flag;
            p_object_list_head = p_object_result;
            }
        }

    
    if (found_id("status"))
        {
        need_id("into");
        p_object_status = need_lval_arg(&lword_typ);
        optional_flag |= EVX_STATUS;
        }
    else
        p_object_status = fill_expr_arg(fill_int_expr (ST_LWORD, status_flag));
    
    p_object_status->next = p_optional->next;
    p_optional->next = p_object_status;
    
    // Update the value of the flag of the optional items.
    (p_optional->arg.xpr)->value.vals.val = optional_flag;

    s->s_type = PROC_CALL;
    fill_proc_call (s, F_EVX_EVAL_OBJECT, no_typ, p_object_list_head);
    return YES;
    }


/******************************************************************************
** PARSING FUNCTIONS FOR TEST STATEMENTS:                                     **
**    get_expr("expression", variable, [status])                              **
**    get_expr_slice("expression", start_index, end_index, variable, [status])**
**    set_expr("expression", value, [status])                                 **
**    double_variable   = eval_double_expr("expression")                      **
**    pin_variable      = eval_pin_expr("expression")                         **
**    pin_list_variable = eval_pin_list_expr("expression")                    **
******************************************************************************/

/*-h-  VOID p_get_expr(BOOL func, STMT *stmt)
**                                                                           
**      BOOL    func - YES if user calls get_expr() as a function.
**                     This is an error.
**      STMT    *stmt - statement that is parsed.               
**                                                                           
**      Parses a "get_expr(...)" test statement.
**      For details, see comments below for parse_get_set_expr().
*/

EXPORT VOID p_get_expr(BOOL func, STMT *stmt)
    {
    if (func)
        p_error_str(NOT_A_FUNCTION, "get_expr");

    parse_get_set_expr(F_EVX_GET_EXPR, stmt);
    }


/*-h-  VOID p_get_expr_slice(BOOL func, STMT *stmt)
**                                                                           
**      BOOL    func - YES if user calls get_expr_slice() as a function.
**                     This is an error.
**      STMT    *stmt - statement that is parsed.               
**                                                                           
**      Parses a "get_expr_slice(...)" test statement.
**      For details, see comments below for parse_get_set_expr().
*/

EXPORT VOID p_get_expr_slice(BOOL func, STMT *stmt)
    {
    if (func)
        p_error_str(NOT_A_FUNCTION, "get_expr_slice");

    parse_get_set_expr(F_EVX_GET_EXPR_SLICE, stmt);
    }


/*-h-  VOID p_set_expr (BOOL func, STMT *stmt)
**                                                                           
**      BOOL    func - YES if user calls get_expr() as a function.
**                     This is an error.
**      STMT    *stmt - statement that is parsed.               
**                                                                           
**      Parses a "set_expr(...)" test statement.   
**      For details, see comments below for parse_get_set_expr().
*/

EXPORT VOID p_set_expr(BOOL func, STMT *stmt)
    {
    if (func)
        p_error_str(NOT_A_FUNCTION, "set_expr");

    parse_get_set_expr(F_EVX_SET_EXPR, stmt);
    }


/*-h-  VOID p_eval_double_expr(BOOL func, E_TERM *term)
**                                                                           
**      BOOL    func  - YES if user calls eval_double_expr() as a function.
**                      Error if func == NO.
**      E_TERM  *term - Result of parsing.
**                                                                           
**      Parses an "eval_double_expr(...)" test statement.   
**      For details, see comments below for parse_eval_expr().
*/

EXPORT VOID p_eval_double_expr(BOOL func, E_TERM *term)
    {
    if (!func) 
        p_error_str(NOT_A_PROCEDURE, "eval_double_expr");     

    parse_eval_expr(ST_DOUBLE, term);
    }


/*-h-  VOID p_eval_pin_expr(BOOL func, E_TERM *term)
**                                                                           
**      BOOL    func  - YES if user calls eval_pin_expr() as a function.
**                      Error if func == NO.
**      E_TERM  *term - Result of parsing.
**                                                                           
**      Parses an "eval_pin_expr(...)" test statement.   
**      For details, see comments below for parse_eval_expr().
*/

EXPORT VOID p_eval_pin_expr(BOOL func, E_TERM *term)
    {
    if (!func) 
        p_error_str(NOT_A_PROCEDURE, "eval_pin_expr");     

    parse_eval_expr(ST_PIN, term);
    }


/*-h-  VOID p_eval_pin_group_expr(BOOL func, E_TERM *term)
**                                                                           
**      BOOL    func  - YES if user calls eval_pin_group_expr() as a function.
**                      Error if func == NO.
**      E_TERM  *term - Result of parsing.
**                                                                           
**      Parses an "eval_pin_group_expr(...)" test statement.   
**      For details, see comments below for parse_eval_expr().
*/

EXPORT VOID p_eval_pin_group_expr(BOOL func, E_TERM *term)
    {
    if (!func) 
        p_error_str(NOT_A_PROCEDURE, "eval_pin_group_expr");     

    parse_eval_expr(ST_PIN_GROUP, term);
    }


/*-h-  VOID p_eval_pin_list_expr(BOOL func, E_TERM *term)
**                                                                           
**      BOOL    func  - YES if user calls eval_pin_list_expr() as a function.
**                      Error if func == NO.
**      E_TERM  *term - Result of parsing.
**                                                                           
**      Parses an "eval_pin_list_expr(...)" test statement.   
**      For details, see comments below for parse_eval_expr().
*/

EXPORT VOID p_eval_pin_list_expr(BOOL func, E_TERM *term)
    {
    if (!func) 
        p_error_str(NOT_A_PROCEDURE, "eval_pin_list_expr");     

    parse_eval_expr(ST_PIN_LIST, term);
    }


/*-h-  VOID parse_get_set_expr(LWORD proc_no, STMT *stmt)
**                                                                           
**      LWORD   proc_no - Procedure number of function.  This will be
**                        F_EVX_GET_EXPR or F_EVX_SET_EXPR.
**      STMT    *stmt   - statement that is parsed.               
**                                                                           
**      Parses the "get_expr(...)" and "set_expr(...)" test statements.   
**      This statement causes the named expression to be passed to the 
**      envision system for execution.                      
**                                                                           
**      The bifs evx_get_expr() and evx_set_expr() in "tc_bifs/evx_bifs.c" 
**      expect the following stack structure:
**
**          [expression name         ] <-- top of stack
**          [status flag             ]
**          [start index (optional)  ]
**          [end index (optional)    ]
**          [cadence data type flag  ]
**          [envision data type flag ]
**          [return value            ]
**          [status (optional)       ]
*/

PRIVATE VOID parse_get_set_expr(LWORD proc_no, STMT *stmt)
    {
    ARG_LIST  *p_name;
    ARG_LIST  *p_value;
    ARG_LIST  *p_start_index;
    ARG_LIST  *p_end_index;
    ARG_LIST  *p_env_type;
    ARG_LIST  *p_cadence_type;
    ARG_LIST  *p_status;
    ARG_LIST  *p_flag;
    INT       env_type;

    WORD flag = 0;
    
    // Parse name 
    p_name = need_expr_arg(string_typ, DEFAULT_TC);
    need(O_COMMA);

    // Parse value 
    if (proc_no == F_EVX_GET_EXPR)
        p_value = getf_lval_arg(all_typ_arrays, SCALAR);
    else if (proc_no == F_EVX_GET_EXPR_SLICE)
        {
        flag |= EVX_SLICE;
        p_start_index = need_expr_arg(int_typ, DEFAULT_TC);
        need(O_COMMA);
        p_end_index = need_expr_arg(int_typ, DEFAULT_TC);
        need(O_COMMA);
        p_value = getf_lval_arg(all_typ_arrays, SCALAR);
        }
    else  // proc_no == F_EVX_SET_EXPR
        p_value = need_expr_arg(all_typ_arrays, SCALAR);

    // Set types, skip past any multisite dimension, and handle arrays
    TDEF typ = (p_value->is_xpr ? p_value->arg.xpr->typ : p_value->arg.lval->typ);
    BASE_TYP cadence_type = typ.base_typ;

    DIM_LIST *dim = (is_multisite_type(typ.base_typ) ? typ.dim->next : typ.dim);
    if (dim)
        {
        if (!(typ.base_typ & (ST_FLOAT | ST_DOUBLE)))
            p_error(GENERIC, "Only support arrays of double or float");
        if (dim->next)
	    p_error(GENERIC, "Multi-dimensional arrays are not supported");
        env_type = EXPR_ARRAY;
        }
    else // Handle non-arrays for "set_expr" (allows more types than "get_expr")
        {
        if (flag & EVX_SLICE)
            p_error(GENERIC, "get_expr_slice can only be used with arrays");

        switch (simple_type(typ.base_typ))
            {
            case ST_REAL:  // Handles: set_expr(name, 3.14)
                cadence_type = ST_DOUBLE;
                env_type = cadence_to_envision_type(ST_DOUBLE);
                p_value->arg.xpr->typ.base_typ = cadence_type;
                break;
    
            case ST_INT:   // Handles: set_expr(name, 50)
                cadence_type = ST_INTEGER;
                env_type = cadence_to_envision_type(ST_INTEGER);
                p_value->arg.xpr->typ.base_typ = cadence_type;
                break;
    
            case ST_FLOAT:
            case ST_DOUBLE:
            case ST_INTEGER:
            case ST_SHORT:
            case ST_WORD:
            case ST_LWORD:
            case ST_BOOLEAN:
            case ST_STRING:
                env_type = cadence_to_envision_type(cadence_type);
                break;
    
            default:
                p_error(GENERIC, "Data type is not supported in get_expr() and set_expr()");
            }
        }

    // If parsing "get_expr", need a tighter type check
    if (proc_no == F_EVX_GET_EXPR &&
        !(cadence_type & (ST_DOUBLE | ST_FLOAT | ST_STRING | ST_INTEGER | ST_BOOLEAN)))
        p_error(GENERIC, "Only support double, float, integer, boolean, or string");

    p_env_type = fill_expr_arg(fill_int_expr(ST_INTEGER, env_type));
    p_cadence_type = fill_expr_arg(fill_int_expr(ST_LWORD, cadence_type));

    // Parse status (status is optional) 
    if (found(O_COMMA))
	{
	p_status = need_lval_arg(&lword_typ);
	flag |= EVX_STATUS;
	}
    p_flag = fill_expr_arg(fill_int_expr(ST_WORD, flag));

    // Get closing paren 
    need(O_RPAREN);

    // Put pointers in a linked list 
    if (flag & EVX_STATUS)
	{
	stmt->typ.proc.args = p_status;
	p_status->next = p_value;
	}
    else
	stmt->typ.proc.args = p_value;
    
    p_value->next = p_env_type;
    p_env_type->next = p_cadence_type;

    if (flag & EVX_SLICE)
        {
        p_cadence_type->next = p_end_index;
        p_end_index->next = p_start_index;
        p_start_index->next = p_flag;
        }
    else
        p_cadence_type->next = p_flag;

    p_flag->next = p_name;
    p_name->next = NULL;
    
    // Fill up statement 
    stmt->s_type = PROC_CALL;
    stmt->typ.proc.typ.base_typ = 0;
    stmt->typ.proc.typ.dim = NULL;
    stmt->typ.proc.proc_no = proc_no;
    }


/*-h-  VOID parse_eval_expr(BASE_TYP cadence_type, E_TERM *term)
**                                                                           
**      BASE_TYP cadence_type - Cadence data type.  This will be ST_DOUBLE, 
**                              ST_PIN, ST_PIN_LIST, or ST_PIN_GROUP.
**      E_TERM   *term        - Result of parsing.
**                                                                           
**      Parses the "eval_double_expr(...)", "eval_pin_expr(...)",
**      "eval_pin_list_expr(...) and eval_pin_group_expr(...)" test statements.   
**                                                                           
**      The bif evx_eval_expression() in "tc_bifs/evx_bifs.c" expects 
**      the following stack structure:
**
**          [expression name] <-- top of stack
**          [cadence data type flag]
**          [envision data type flag]
*/

PRIVATE VOID parse_eval_expr(LWORD cadence_type, E_TERM *term)
    {
    }

// Stubs to libexec functions that are sucked into LED.
class ev_multi_int32;
int evm_is_sync_table_obj () {return 0;}
