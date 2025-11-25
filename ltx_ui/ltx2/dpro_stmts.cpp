/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Yufeng Xiong
 * dpro_stmts.c  --  
 *
 * This file defines the functions that are used to parse DSP Receive(aka
 * dpro) related cadence test statements.
 *
 * dpro_execute_stmts - Execute a DSP receive calc
 * dpro_init_stmts    - Initialize DSP Receive
 * dpro_load_stmts    - Load module for a pin group
 * dpro_prepare_stmts - Prepare the DSP Receive system for capture
 * dpro_read_stmts    - Read DSP Receive variables
 * dpro_set_stmts     - Set DSP Receive related stuff, not just variable
 * dpro_select_stmts  - Select which pin group/capture to get data
 * dpro_wait_stmts    - Wait for the finish of a capture or calc
 *
 * The read one is from evx_stmts.c untouched; set one is also from the same
 * file but modified a lot in 3GL+; all other functions are newly added in DSP
 * receive 3GL+ project.
 *
 * Revision History:
 *
 * 06/04/2001   yux    Initial coding
 * 07/24/2001   yux    Use ST_PIN_GROUP type for new dpro statement
 *******************************************************************************
 */

//standard header
#include <stdio.h>
#include <stdlib.h>

//ltx header
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_data_types.h"
#include "include/expr.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/t_stmts_util.h"
#include "include/statement.h"
#include "include/bif.h"
#include "include/dpro_stmts.ph"
#include "include/dpro_stmts.h"
#include "include/evx_stmts.h"
#include "mtplib/ev_type.h"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/lex_defs.h"
#include "include/ltx2_debug.h"
#include "tm_tbox/dsp_supp.dir/dsp_supp_data_types.h"
#include "include/sbif.h"
#include "include/tsc_subs.h"
#include "include/iostmt.h"

//uncomment the following line to see debug message
#define MTP_TESTING

/*-h-   VOID dpro_execute_stmts (STMT *s)
 *
 *      The execute dpro instruction expects the following stack
 *
 *      [pgid        ] - cadence pin type
 *      [calc[ulation] calc_name] - cadence string of calc name
 *
 *      If calc is local to a module(i.e. it is not exported from a module to be
 *      global for the given pin group, it is required that the calc will be of
 *      the format "<module_name>:<calc_name>"
 */
VOID dpro_execute_stmts (STMT *s)
    {
    //pointer to pin arg
    ARG_LIST *p_pg = NULL;
    //pointer to calc name
    ARG_LIST *p_calc = NULL;

    //get the pin arg
    p_pg = need_expr_arg(pin_group_typ, DEFAULT_TC);

    //now expect calc[ulation]
    if (found_id("calc") || found_id("calculation"))
        {
        p_calc = need_expr_arg(string_typ, DEFAULT_TC);
        //construct the link
        p_calc->next = p_pg;
        p_pg->next = NULL;
        //setup the statement
        assert(s != NULL);
        s->s_type = PROC_CALL;
        fill_proc_call(s, F_EVX_EXEC_DPRO_CALC, no_typ, p_calc);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'calc' or 'calculation'");
    }

/*-h-   VOID  dpro_init_stmts (STMT *s)
 *
 *  This function parses the following statement
 *
 *       initialize dsp_receive [pin_group]
 *
 *  Where the pin group argument is optional; if not set, suppose to initialize
 *  for all pin groups that have capture defined
 */
VOID dpro_init_stmts (STMT *s)
    {
    ARG_LIST *p_pg = NULL;
    LEX_VAL t;

    //let's see if we have pin group specified
    if ((t = get_tok()) == L_EOL)  //end of line
        {
        //all pin groups, use -1 (0xFFFF: WORD)
        p_pg = fill_expr_arg(fill_int_expr(ST_WORD, 0xFFFF));
        //put the token back because the caller expect EOL
        back_tok(t);
        }
    else
        {
        //push back the token and see if it's a pin
        back_tok(t);
        p_pg = need_expr_arg(pin_group_typ, DEFAULT_TC);
        }

    //that's it, we got it, send, setup the statement
    assert(s != NULL);
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_EVX_INIT_DPRO, no_typ, p_pg);
    }


/*-h-  VOID dpro_load_stmts (STMT *s)
 *
 *  This function load a module file for a given pin group, the syntax is:
 *
 *      load dsp_receive module file <module_file> into <pin_group>
 */
VOID dpro_load_stmts (STMT *s)
    {
    ARG_LIST *p_pg = NULL; //pin
    ARG_LIST *p_mod = NULL; //module
    ARG_LIST *p_typ = NULL; //pg or pg array

    need (K_MODULE);  //module is a keyword
    need_id ("file");

    p_mod = need_expr_arg(string_typ, DEFAULT_TC);

    need_id ("into");

    //we accept a single pg or an array of it
    p_pg = need_expr_arg(pin_group_arr_typ, SCALAR);

    //get type: scalar or array
    p_typ = p_pg->arg.xpr->typ.dim ?
        fill_expr_arg(fill_int_expr(ST_WORD, 1)) :   //array
        fill_expr_arg(fill_int_expr(ST_WORD, 0));    //scalar

    //construct the link
    p_pg->next = p_typ;
    p_typ->next = p_mod;
    p_mod->next = NULL;

    //fill up the statement
    assert (s != NULL);
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_EVX_LOAD_DPRO_MOD, no_typ, p_pg);
    }


/*-h-   VOID dpro_prepare_stmts (STMT *s)
 *
 *  This function is used to parse the following statement:
 *
 *     prepare dsp_receive for <thread>
 *
 *  Where thread is an id returned by get_expr("")
 */
VOID dpro_prepare_stmts (STMT *s)
    {
    //ARG_LIST *p_pg = NULL;
    ARG_LIST *p_thread = NULL;

    //p_pg = need_expr_arg(pin_typ, DEFAULT_TC);

    need (K_FOR);  //'for' is a keyword
    need_id ("thread");

    //get_expr can only return 'integer' anyway
    p_thread = need_expr_arg(integer_typ, DEFAULT_TC);

    //construct linked list
    //p_thread->next = p_pg;
    //p_pg->next = NULL;
    p_thread->next = NULL;

    //fill up the statement
    assert (s != NULL);

    s->s_type = PROC_CALL;
    fill_proc_call(s, F_EVX_PREPARE_DPRO, no_typ, p_thread);
    }

    
/*-h-   VOID dpro_read_stmts (STMT *s)
 *
 *      The read dpro instruction expects the following stack
 *
 *      [pgid       ]
 *      [status flag]
 *     *[status lval]
 *      [# of records]
 *      --------------------for each source record
 *      [variable name] 
 *      [envision data type]
 *      --------------------for each result record
 *      [envision data type]
 *      [Cadence data type]
 *      [value or lval]
 *
 *    This function was originally designed for dpro-lite read variable,
 *    unfortunately it uses the same statement 'dsp_receive' as the new 3GL+
 *    modle, they have the same syntax but will behave differently for Ev_exec.
 *
 * Change made in the new process model:
 *
 *    In the old days, the stack format is that all result records are pushed
 *    first, then followed by all the source record, it is a good format for
 *    the old process model, where all data can be collectively send and receive.
 *
 *    In the new process model, because we can make direct call, it will be nice if we
 *    can pass the stack directly for each function call (one call for each record), so
 *    the stack format is changed to have one entire record (source data + result data)
 *    push/poped at one time
 */

VOID dpro_read_stmts (STMT *s)
    {
    ARG_LIST  *start_ptr, *move_ptr;
    ARG_LIST  *p_name;
    ARG_LIST  *p_value;
    ARG_LIST  *p_env_type;
    ARG_LIST  *p_cadence_type;
    ARG_LIST  *p_status;
    ARG_LIST  *p_flag;
    ARG_LIST  *p_cntr;
    //the old syntax support using ST_PIN, new syntax requires ST_PIN_GROUP
    ARG_LIST  *p_pin;
    ARG_LIST  *p_pin_type;
    
    VarType   env_type;
    INT       records = 0;
    INT       pin_base_type;

    //all_pin_typ has ST_PIN|ST_PIN_GROUP|ST_PIN_LIST, we dont want ST_PIN_LIST here
    p_pin = need_expr_arg(all_pin_typ, DEFAULT_TC);

    pin_base_type = p_pin->arg.lval->typ.base_typ;
    if (pin_base_type == ST_PIN_LIST)
        p_error(GENERIC, "Can only support pin or pin_group type!");

    //we also pass type
    p_pin_type = fill_expr_arg(fill_int_expr(ST_LWORD, pin_base_type));
    
    need_id ("variable");

    move_ptr = start_ptr = fill_expr_arg(fill_int_expr(ST_LWORD,0));

    do
        {
        env_type = VAR_UNDEF;

        // Parse name 
        p_name = need_expr_arg(string_typ, DEFAULT_TC);

        // Parse the destination
        need_id ("into");
        p_value = getf_lval_arg(std_num_array_typ, SCALAR + MULTIHACK);
            
        TDEF typ = p_value->arg.lval->typ;
        BASE_TYP cadence_type = typ.base_typ;

        DIM_LIST *dim = (is_multisite_type(typ.base_typ) ? typ.dim->next : typ.dim);
        if (dim)
            {
            if (!(typ.base_typ & (ST_FLOAT | ST_DOUBLE | ST_INT)))
                p_error(GENERIC, "Only support arrays of double,float or integer");
            if (dim->next)
                p_error(GENERIC, "Multi-dimensional arrays are not supported");
            env_type = VAR_ARRAY;
            }
                                   
        switch (simple_type(typ.base_typ))
            {
            case ST_DOUBLE:
            case ST_REAL:  // Handles: set_expr(name, 3.14)
                cadence_type = (ST_DOUBLE | (typ.base_typ & ST_MULTISITE));
                env_type = ((env_type == VAR_UNDEF) ? VAR_DVAR : VAR_DARR);
                break;
    
            case ST_LWORD:
            case ST_INTEGER:
            case ST_INT:   // Handles: set_expr(name, 50)
                cadence_type = (ST_INTEGER | (typ.base_typ & ST_MULTISITE));
                env_type = ((env_type == VAR_UNDEF) ? VAR_IVAR : VAR_IARR);
                break;
    
            case ST_FLOAT:
                env_type = ((env_type == VAR_UNDEF) ? VAR_FVAR : VAR_FARR);
                break;
    
            default:
                p_error(GENERIC, "Data type is not supported in read dsp_receive statement");
            }

        p_env_type = fill_expr_arg(fill_int_expr(ST_INTEGER, (INT)env_type));
        p_cadence_type = fill_expr_arg(fill_int_expr(ST_LWORD, cadence_type));

        p_env_type->next      = p_name;
        p_cadence_type->next  = p_env_type;
        p_value->next         = p_cadence_type;

        
        move_ptr->next        = p_value;
        move_ptr              = p_name; //subsequent record are at the top of the stack

        
        records++;

        } while (found (O_COMMA));

    if (found_id ("status"))
        {
        need_id ("into");
        if (pin_base_type == ST_PIN_GROUP)  // 3GL+ case - we return a BOOL instead of LWORD
            {
            p_status = need_lval_arg(&bool_typ);
            }
        else  // ST_PIN
            {
            p_status = need_lval_arg(&lword_typ);
            }

        p_flag = fill_expr_arg(fill_int_expr(ST_WORD, EVX_STATUS));
        move_ptr->next = p_status;
        move_ptr = p_status;
        }
    else
        {
        p_flag = fill_expr_arg(fill_int_expr(ST_WORD, 0));
        }

    p_cntr = fill_expr_arg(fill_int_expr(ST_LWORD,records));  

    move_ptr->next = p_flag;
    p_flag->next = p_cntr;
    p_cntr->next = p_pin_type;
    p_pin_type->next = p_pin;
    p_pin->next = NULL;
        
    s->typ.proc.args = start_ptr->next; //bottom of the stack
    
    // Fill up statement 
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.typ.dim = NULL;
    s->typ.proc.proc_no = F_EVX_READ_DPRO;
    }



/*-h-   VOID dpro_set_stmts (STMT *s)
 *
 *      The read and set dpro instructions expect the following stack
 *
 *      [pgid       ]
 *      [status flag]
 *     *[status lval]
 *      [# of records]
 *      --------------------for each record
 *      [variable name]
 *      [Cadence data type]
 *      [envision data type]
 *      [value or lval]
 *
 *      This function is modified to handle more 'set dsp_receive' stuff, this
 *      include:
 *
 *          - Capture
 *          - Histogram
 *          - Variable
 */

VOID dpro_set_stmts (STMT *s) 
    {
    ARG_LIST  *start;  //linked list head
    ARG_LIST  *arg_ptr; //current position
    //here name is used for capture/histogram/variable
    ARG_LIST  *p_name; //var/capture/histo name
    ARG_LIST  *p_value; //set to value
    ARG_LIST  *p_env_type; //envision type
    ARG_LIST  *p_cadence_type; //cadence type
    ARG_LIST  *p_status; //status
    ARG_LIST  *p_flag; //status flag
    ARG_LIST  *p_cntr;  //number
    ARG_LIST  *p_pin;  //pin or pin_group
    ARG_LIST  *p_pin_type;

    //for capture and histogram
    ARG_LIST  *p_type = NULL;
    ARG_LIST  *p_option= NULL;  //what options are selected
    ARG_LIST  *p_sample = NULL; //sample
    ARG_LIST  *p_wordsize = NULL; //word size
    ARG_LIST  *p_orien = NULL; //orientation
    ARG_LIST  *p_calc = NULL; //calc name
    
    VarType   env_type;
    WORD      option = S_VARIABLE;  //capture/histogram/variable
    INT       records = 0;
    INT       pin_base_type;

    //all pin type has ST_PIN|ST_PIN_GROUP|ST_PIN_LIST, currently we dont
    //support ST_PIN_LIST yet
    p_pin = need_expr_arg(all_pin_typ, DEFAULT_TC);

    pin_base_type = p_pin->arg.lval->typ.base_typ;
    if (pin_base_type == ST_PIN_LIST)
        p_error(GENERIC, "Can only support pin or pin_group type!");

    p_pin_type = fill_expr_arg(fill_int_expr(ST_LWORD, pin_base_type));
    
    if (found_id ("variable"))
        {
        option = S_VARIABLE;
        }
    else if (found_id ("capture"))
        {
        option = S_CAPTURE;
        }
    else if (found_id ("histogram"))
        {
        option = S_HISTOGRAM;
        }
    else
        {
        p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'capture', 'histogram' or 'variable'");
        }

    //error checking, for 'capture' and 'histogram', we only support ST_PIN_GROUP
    if (option != S_VARIABLE && pin_base_type == ST_PIN)
        p_error(GENERIC, "A variable of pin_group type is required for setting capture or histogram");

    //create the option link
    p_type = fill_expr_arg(fill_int_expr(ST_WORD, option));
    //create the head link
    arg_ptr = start = fill_expr_arg(fill_int_expr(ST_LWORD,0));

    //process according to different type
    switch (option)
        {
        case S_CAPTURE:
        case S_HISTOGRAM:
            {
            //there are several reasons I did this in this way:
            // 1. We allow user to specify the options in random order
            // 2. User can specify random number of options(include 0)
            // 3. They can even specify the same option more than once, the one
            //    goes later takes effect
            BASE_TYP cadence_typ = ST_INTEGER;
            LEX_VAL t = L_EOL;
            //get capture name
            p_name = need_expr_arg(string_typ, DEFAULT_TC);
            while ((t = get_tok()) == L_IDENT)
                {
                if (strcmp("samples", curval.vals.id) == 0)
                    {
                    need (K_TO);
                    //accept: integer, lword, word
                    p_sample = need_expr_arg(int_lwrd_wrd_typ, DEFAULT_TC);
                    cadence_typ = p_sample->arg.xpr->typ.base_typ;
                    p_cadence_type = fill_expr_arg(fill_int_expr(ST_LWORD, cadence_typ));
                    //set option
                    p_option = fill_expr_arg(fill_int_expr(ST_WORD, O_SAMPLES));
                    //link together
                    arg_ptr->next = p_sample;
                    p_sample->next = p_cadence_type;
                    p_cadence_type->next = p_option;
                    arg_ptr = p_option;
                    //record record
                    records++;
                    }
                else if (strcmp("wordsize", curval.vals.id) == 0) //word size
                    {
                    need (K_TO);
                    //accept: integer, lword, word
                    p_wordsize = need_expr_arg(int_lwrd_wrd_typ, DEFAULT_TC);
                    cadence_typ = p_wordsize->arg.xpr->typ.base_typ;
                    p_cadence_type = fill_expr_arg(fill_int_expr(ST_LWORD, cadence_typ));
                    //set option
                    p_option = fill_expr_arg(fill_int_expr(ST_WORD, O_WORDSIZE));
                    //link together
                    arg_ptr->next = p_wordsize;
                    p_wordsize->next = p_cadence_type;
                    p_cadence_type->next = p_option;
                    arg_ptr = p_option;
                    //record record
                    records++;
                    }
                else if (strcmp("orientation", curval.vals.id) == 0)
                    {
                    need (K_TO);
                    if (found_id ("MSB_first"))
                        p_orien = fill_expr_arg(fill_int_expr(ST_WORD, O_MSB));
                    else if (found_id("LSB_first"))
                        p_orien = fill_expr_arg(fill_int_expr(ST_WORD, O_LSB));
                    else
                        p_error(GENERIC, "'MSB_first' or 'LSB_first' is expected");
                    //set option
                    p_option = fill_expr_arg(fill_int_expr(ST_WORD, O_ORIEN));
                    //link together
                    arg_ptr->next = p_orien;
                    p_orien->next = p_option;
                    arg_ptr = p_option;
                    //record record
                    records++;
                    }
                else if (strcmp("calc", curval.vals.id) == 0 ||
                         strcmp("calculation", curval.vals.id) == 0)
                    {
                    need (K_TO);
                    p_calc = need_expr_arg(string_typ, DEFAULT_TC);
                    //set option
                    p_option = fill_expr_arg(fill_int_expr(ST_WORD, O_DCALC));
                    //link together
                    arg_ptr->next = p_calc;
                    p_calc->next = p_option;
                    arg_ptr = p_option;
                    //record record
                    records++;
                    }
                else //unknown
                    p_error(UNKNOWN_ARG, curval.vals.id);
                }

            //check if end of line, if not, error! push back the token and
            //caller will check it
            back_tok(t);
            
            //fill in the number of records
            p_cntr = fill_expr_arg(fill_int_expr(ST_LWORD, records));
            arg_ptr->next = p_name;
            //fill in the type
            p_name->next = p_cntr;
            p_cntr->next = p_type;
            }
            break;
        case S_VARIABLE:
            {
            do
                {
                env_type = VAR_UNDEF;

                // Parse name 
                p_name = need_expr_arg(string_typ, DEFAULT_TC);

                // Parse the value
                need (K_TO);
        
                p_value = need_expr_arg(std_num_array_typ, SCALAR + MULTIHACK);
            
                TDEF typ = p_value->arg.xpr->typ;
                BASE_TYP cadence_type = typ.base_typ;

                DIM_LIST *dim = (is_multisite_type(typ.base_typ) ? typ.dim->next : typ.dim);
                if (dim)
                    {
                    if (!(typ.base_typ & (ST_FLOAT | ST_DOUBLE | ST_INT)))
                        p_error(GENERIC, "Only support arrays of double,float or integer");
                    if (dim->next)
                        p_error(GENERIC, "Multi-dimensional arrays are not supported");
                        /* hi field set to 0 or less - conformant */
                        if( dim->hi <= ANY_HI )
                            /* example - an array returned by a function call - e.g. fft( arr ) */
                            p_error( GENERIC, "The size of the Cadence array cannot be determined");
                    env_type = VAR_ARRAY;
                    }
                switch (simple_type(typ.base_typ))
                    {
                    case ST_DOUBLE:
                    case ST_REAL:  // Handles: set_expr(name, 3.14)
                        cadence_type = (ST_DOUBLE | (typ.base_typ & ST_MULTISITE));
                        env_type = ((env_type == VAR_UNDEF) ? VAR_DVAR : VAR_DARR);
                        break;
                        
                    case ST_LWORD:
                    case ST_INTEGER:
                    case ST_INT:   // Handles: set_expr(name, 50)
                        cadence_type = (ST_INTEGER | (typ.base_typ & ST_MULTISITE));
                        env_type = ((env_type == VAR_UNDEF) ? VAR_IVAR : VAR_IARR);
                        break;

                    case ST_FLOAT:
                        env_type = ((env_type == VAR_UNDEF) ? VAR_FVAR : VAR_FARR);
                        break;
                        
                    default:
                        p_error(GENERIC, "Data type is not supported in set dpro statements");
                    }
        
                p_value->arg.xpr->typ.base_typ = cadence_type;
                p_env_type = fill_expr_arg(fill_int_expr(ST_INTEGER, env_type));
                p_cadence_type = fill_expr_arg(fill_int_expr(ST_LWORD, cadence_type));
                
                p_value->next        = p_env_type;
                p_env_type->next     = p_cadence_type;
                p_cadence_type->next = p_name;
                
                
                // Fix the linked list of args
                arg_ptr->next = p_value;
                arg_ptr = p_name;

                records++;
            
                } while (found (O_COMMA));

            if (found_id ("status"))
                {
                need_id ("into");

                if (pin_base_type == ST_PIN_GROUP)  // 3GL+ case - we return a BOOL instead of LWORD
                    {
                    p_status = need_lval_arg(&bool_typ);
                    }
                else  // ST_PIN
                    {
                    p_status = need_lval_arg(&lword_typ);
                    }

                p_flag = fill_expr_arg(fill_int_expr(ST_WORD, EVX_STATUS));
                arg_ptr->next = p_status;
                arg_ptr = p_status;
                }
            else
                {
                p_flag = fill_expr_arg(fill_int_expr(ST_WORD, 0));
                }

            p_cntr = fill_expr_arg(fill_int_expr(ST_LWORD,records));  

            arg_ptr->next = p_flag;
            p_flag->next = p_cntr;
            p_cntr->next = p_type;
            }
            break;
        } //end switch

    //link in type and pin
    p_type->next = p_pin_type;
    p_pin_type->next = p_pin;
    p_pin->next = NULL;
        
    s->typ.proc.args = start->next;
    
    // Fill up statement 
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.typ.dim = NULL;
    s->typ.proc.proc_no = F_EVX_SET_DPRO;
    }


/*-h-  VOID dpro_select_stmts (STMT *s)
 *
 *   This function is used to parse the following statement:
 *
 *     select dsp_receive <pin_group> capture <capture_name> [ measurement mode [ dvm_mux | standard ] ]
 */
VOID dpro_select_stmts (STMT *s)
    {
    ARG_LIST *p_pg      = NULL;  //pin
    ARG_LIST *p_cap     = NULL;  //capture name
    ARG_LIST *p_mode    = NULL;  //measure mode - DVM/Mux or not

    p_pg = need_expr_arg(pin_group_typ, DEFAULT_TC);

    need_id ("capture");

    p_cap = need_expr_arg(string_typ, DEFAULT_TC);

        p_mode = fill_expr_arg(fill_int_expr(ST_WORD, 0));    //scalar

    if (found_id ("measurement"))
	{
	need( K_MODE );
        if (found_id ("dvm_mux"))
	    p_mode = fill_expr_arg(fill_int_expr(ST_WORD, 1));
        else if (found_id("standard"))
	    p_mode = fill_expr_arg(fill_int_expr(ST_WORD, 0));
        else
	    {
	    p_error(GENERIC, "'dvm_mux' or 'standard' is expected");
	    }
	}
    else
	{
        p_mode = fill_expr_arg(fill_int_expr(ST_WORD, 0));    //scalar
	}

    //now create the link
    p_mode->next = p_cap;
    p_cap->next = p_pg;
    p_pg->next = NULL;

    //fill the statement
    assert(s != NULL);

    s->s_type = PROC_CALL;
    fill_proc_call(s, F_EVX_SELECT_DPRO, no_typ, p_mode);
    }

/*-h- VOID dpro_wait_stmts (STMT *s)
 *
 *   This function is used to parse the following statement
 *
 *     wait for dsp_receive <pin_group> ...
 *         | capture <capture_name>    | ...
 *         | calc[ulation] <calc_name> |
 *         [timeout <timeout> [into <status>] ]
 */
VOID dpro_wait_stmts (STMT *s)
    {
    ARG_LIST *p_pg = NULL;  //pin
    ARG_LIST *p_cap = NULL;  //capture
    ARG_LIST *p_calc = NULL; //calc
    ARG_LIST *p_option = NULL; //has timeout and/or status ?

    ARG_LIST *p_timeout = NULL;//timeout
    ARG_LIST *p_datatype = NULL; //timeout data type
    ARG_LIST *p_status = NULL; //timeout status

    ARG_LIST *p_type = NULL; //is this wait for capture or calc?
    ARG_LIST *p_head = NULL; //link list head

    //get pin first
    p_pg = need_expr_arg(pin_group_typ, DEFAULT_TC);
    p_pg->next = NULL;   //top of stack
    p_head = p_pg;

    if (found_id ("capture"))
        {
        p_type = fill_expr_arg(fill_int_expr(ST_WORD, W_CAPTURE));
        p_cap = need_expr_arg(string_typ, DEFAULT_TC);
        p_type->next = p_head;
        p_cap->next = p_type;
        p_head = p_cap;
        }
    else if (found_id("calc") || found_id("calculation"))
        {
        p_type = fill_expr_arg(fill_int_expr(ST_WORD, W_CALC));
        p_calc = need_expr_arg(string_typ, DEFAULT_TC);
        p_type->next = p_head;
        p_calc->next = p_type;
        p_head = p_calc;
        }
    else
        {
        //p_error does a long jump
        p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'capture' or 'calc[ulation]'");
        }

    p_option = fill_expr_arg(fill_int_expr(ST_WORD, O_NONE));
    p_option->next = p_head;
    p_head = p_option;
    
    //now let's see if timeout is specified
    if (found_id("timeout"))
        {
        //update the option value
        p_option->arg.xpr->value.vals.val |= O_TIMEOUT;
        
        p_timeout = need_expr_arg(real_typ, DEFAULT_TC);
        //figure out actual type
        p_datatype = fill_expr_arg(fill_int_expr(ST_WORD, p_timeout->arg.xpr->typ.base_typ));
        p_datatype->next = p_head;
        p_head = p_datatype;
        p_timeout->next = p_head;
        p_head = p_timeout;
        //see if into is there
        if (found_id ("into"))
            {
            //update options
            p_option->arg.xpr->value.vals.val |= O_STATUS;
            p_status = need_lval_arg(&bool_typ); //TRUE or FALSE
            p_status->next = p_head;
            p_head = p_status;
            }
        }

    //now fill up the statement
    assert (s != NULL);
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_EVX_WAIT_DPRO, no_typ, p_head);
    }

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
