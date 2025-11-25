////////////////////////////////////////////////////////////////////
//
//   pin_stmts.cxx -- Implementation of PinStmts.
//
//   Copyright 1998, LTX Corporation, Westwood, MA
//
//   02-09-2004  Ken  Removed the assertions from the file.  If there is
//                    incorrect input to the compiler, it should not abort.
//                    That is what compile errors are for.  Other assertions
//                    were in place testing for null pointers after the
//                    the pointers had already been used.  The assertions were
//                    dead code.
//
////////////////////////////////////////////////////////////////////

#include <stdlib.h>

#include "include/ltx_std.h"	     
#include "include/ltx2.h"
#include "include/ltx2_error.h"
#include "include/globals.h"
#include "include/subs.h"
#include "include/bif.h"
#include "include/sbif.h"
#include "include/iostmt.h"
#include "include/statement.h"
#include "include/t_stmts_util.h"
#include "include/tsc_subs.h"
#include "include/tm_data_types.h"
#include "include/gsym.hxx"
#include "include/pin_stmts.h"


//-h- VOID PinStmts::parseActivateSite(STMT *s, BOOL bDeactivate)
//
//    Parses an "(de)activate site" statement.  The syntax for the
//    statement is:
//
//    (de)activate site <word | word list>
//
//    If bDeactivate is True, then this is a deactivation.
//
//    The BIF called by this, and the tc stack format for it, are found in
//    .../tc_bifs/pinfct.c
//
VOID PinStmts::parseActivateSite(STMT *s, BOOL bDeactivate)
    {
    ARG_LIST *pSites, *pOptions, *pArgList;
    LWORD options;

    // Parse site or site list.
    pSites = need_expr_arg(list_word_typ, DEFAULT_TC);

    // Load options.
    options = (pSites->arg.xpr->typ.base_typ == ST_LIST ? asList : 0);
    options |= bDeactivate ? asDeactivate : 0;
    
    // Create argument for options.
    pOptions = fill_expr_arg(fill_int_expr(ST_LWORD, options));

    // Assemble the arg list.
    tsc_link_al(pArgList, 2, pOptions, pSites);

    // Set up the statement.
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_PIN_ACTIVATE_SITE, no_typ, pArgList);
    }


//-h- VOID PinStmts::parseActivateConnection(STMT *s, BOOL bDeactivate)
//
//    Parses an "(de)activate connection" statement.  The syntax for the
//    statement is:
//
//    (de)activate connection <pin | pin list>
//
//    If bDeactivate is True, then this is a deactivation.
//
//    The BIF called by this, and the tc stack format for it, are found in
//    .../tc_bifs/pinfct.c
//
VOID PinStmts::parseActivateConnection(STMT *s, BOOL bDeactivate)
    {
    ARG_LIST *pPins, *pOptions, *pArgList;
    LWORD options;

    // Parse pin or pin list.
    pPins = need_expr_arg(list_pin_typ, DEFAULT_TC);

    // Load options.
    options = (pPins->arg.xpr->typ.base_typ == ST_PIN_LIST ? acPinList : 0);
    options |= bDeactivate ? acDeactivate : 0;
    
    // Create argument for options.
    pOptions = fill_expr_arg(fill_int_expr(ST_LWORD, options));

    // Assemble the arg list.
    tsc_link_al(pArgList, 2, pOptions, pPins);

    // Set up the statement.
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_PIN_ACTIVATE_CONN, no_typ, pArgList);
    }


//-h- VOID parseTestValueWithStruct(STMT *stmt, ARG_LIST *pTestVal)
//
//    Parses a "test_value" statement that handles a struct.  This
//    function is called by PinStmts::parseTestValue().  The syntax 
//    for the statement is:
//
//    test_value <test value> with <test_struct>
//
PRIVATE VOID parseTestValueWithStruct(STMT *stmt, ARG_LIST *pTestVal)
    {
    TEXT       error_string[256];
    ARG_LIST  *pArrayOf;
    int        array_of_dim = 0;
    
    // Only a literal will parse as ST_REAL, make it a double
    // so it will pop all 8 bytes off the stack
    if (pTestVal->arg.xpr->typ.base_typ == ST_REAL)
        pTestVal->arg.xpr->typ.base_typ = ST_DOUBLE;
            
    // Get value type
    LWORD tmType = st_to_tm(pTestVal->arg.xpr->typ.base_typ);
    if (tmType == TM_UNDEFINED)
        {
        sprintf(error_string, "Unsupported argument type %8X found as test_value argument.\n", int(tmType) );
        p_error (GENERIC, error_string);
        }

    // Make sure test value is one of the following
    //  scalar, multisite scalar, 1D array, multisite 1D array
    int multisite = (tmType & TM_MULTISITE) != 0;
    int numDims   = num_dims(pTestVal->arg.xpr->typ);
    int arrayDims = numDims - multisite;
    int array_of_tv = is_array_of_type(pTestVal->arg.xpr->typ.base_typ);
    
    if (arrayDims > 1) p_error(MULT_SCAL_MSCAL_M1D, "data value");

    // Array of and multisite but not array.
    if (array_of_tv && multisite && (numDims == 2))
        array_of_dim = pTestVal->arg.xpr->typ.dim->size;
    
    pArrayOf = fill_expr_arg(fill_int_expr(ST_LWORD, array_of_dim));
    
    // Get struct arg
    ARG_LIST *pStruct = getf_lval_arg (struct_anydim_typ, SCALAR);
    if ( (pStruct == NULL) || (pStruct->is_xpr != FALSE))
        p_error (GENERIC, "Invalid or undefined test structure used in test_value.\n");
        
    // Get test value mode
    ARG_LIST *pMode = NULL;
    if (found(K_MODE)) pMode = need_expr_arg(integer_typ, DEFAULT_TC);

    // Make sure types are the same
    LVAL *lval = pStruct->arg.lval;
    StructNum strNum = lval->sym->gsym->get_struct_num();
    switch (simple_tm_type(tmType))
        {
        case TM_INTEGER :
            if (strNum != STRUCT_PARAM_TEST_INT)
                p_error(TEST_STRUCT_REQ_INT_TEST);
            break;
        case TM_FLOAT :
        case TM_DOUBLE :
            if (strNum != STRUCT_PARAM_TEST_FLOAT)
                p_error(TEST_STRUCT_REQ_FLOAT_TEST);
            break;
        default :
            p_error (GENERIC, "Invalid test type in test_value.\n");
        }

    // Don't allow "test_value values with arg[i]"
    if (lval->offset) p_error(TEST_STRUCT_NO_INDEX);

    // Create value type argument
    ARG_LIST *pValueType = fill_expr_arg(fill_int_expr(ST_LWORD, tmType));

    // Create array information argument
    ARG_LIST *pNumDims = fill_expr_arg(fill_int_expr(ST_INTEGER, numDims));

    // Create struct number argument
    ARG_LIST *pStrNum = fill_expr_arg(fill_int_expr(ST_INTEGER, strNum));

    // Assemble arg list
    ARG_LIST *pArgList;
    stmt->s_type = PROC_CALL;
    if (pMode)
        {
        // new BIF
        tsc_link_al(pArgList, 7, pMode, pValueType, pArrayOf, pNumDims, pTestVal, pStrNum, pStruct);
        fill_proc_call(stmt, F_TEST_VALUE_WITH_MODE, no_typ, pArgList);
        }
    else
        {
        // old BIF
        tsc_link_al(pArgList, 6, pValueType, pArrayOf, pNumDims, pTestVal, pStrNum, pStruct);
        fill_proc_call(stmt, F_TEST_VALUE, no_typ, pArgList);
        }
    }


//-h- VOID PinStmts::parseTestValue(STMT *s)
//
//    Parses a "test_value" statement.  The syntax for the statement is:
//
//    test_value <test value> lo <lo value> hi <hi value> [ units <units> ]
//               pins <pin | pin list> [ instrument <instrument name> ]
//        [test <test_id>] [ alarm <alarm value> ] [ comment <text> ] [ into <fail value> ]
//
//    The BIF called by this, and the tc stack format for it, are found in
//    .../tc_bifs/pinfct.c
//
VOID PinStmts::parseTestValue(STMT *s)
    {
    ARG_LIST *pPins    = NULL, *pTestVal  = NULL, *pLoVal      = NULL, *pHiVal   = NULL,
             *pUnits   = NULL, *pAlarm    = NULL, *pFail       = NULL, *pInstr   = NULL,
             *pComment = NULL, *pTestID   = NULL, *pBin        = NULL, *pTmp     = NULL,
             *pLoSup   = NULL, *pHiSup    = NULL, *pValueType  = NULL,
             *pOptions = NULL, *pOptions2 = NULL, *pOptionFlag = NULL;

    LWORD tmType;

    LWORD    options   = 0, options2 = 0, options_flag = TWO_OPT_CODE;
    TDEF     lim_typ   = std_num_arrayx_typ; 
    TEXT     error_string[256];
    BOOL     in_q_safe = in_q_safe_scope(s);
    int      numDims;
    boolean  multisite_tv = YES;
    boolean  array_of_tv = NO;
    COUNT    pos;   
    

    //*NOTE: queue_safe routines cannot have multisite so multisite_tv must be false

    // Parse the line and create all relevant ARG_LISTs.  Note in
    // 'option' variable the presence and types of any optional arguments.

    //
    // Parse test value.   
    //
    pos = next_pos();
    pTestVal = need_expr_arg(std_num_arrayx_typ, SCALAR);
    
    // Is next token "with"?  If so, call function that handles this.
    if (found_id("with"))
        {       
        parseTestValueWithStruct(s, pTestVal);
        return;
        }

    // The argument determines what's allowed in the rest
    // of the statement.  If the value argument is not multisite
    // none of the rest of the arguments can be.
    
    if (!is_multisite_type(pTestVal->arg.xpr->typ.base_typ))
        multisite_tv = NO;

    // There should be no way that this can happen since multisite
    // variables can't be declared or passed to queue_safe procs
    if (in_q_safe && multisite_tv)
        p_error (GENERIC, "Multisite args not allowed in queue_safe test values");

    if(!array_of_tv && multisite_tv &&(pTestVal->arg.xpr->typ.dim->hi != MAX_SITES))
        p_error (GENERIC, "Invalid multisite variable in test_value.");

    numDims = num_dims(pTestVal->arg.xpr->typ);

    // Ken 09/2007 Added check for array of multisite to
    // distinguish it from multisite arrays [115389]
    if ((is_array_of_type(pTestVal->arg.xpr->typ.base_typ)) &&
        (is_multisite_type(pTestVal->arg.xpr->typ.base_typ)) &&
        (numDims == 2))
        p_error (GENERIC, "'array of' multisite arguments are not allowed in test_value without limit structs");

    // Set up a tdef so that the limits will be the same type as tval
    lim_typ.base_typ = simple_type(pTestVal->arg.xpr->typ.base_typ);
    
    // Can't be greater than a 1-d array (multisite or not)
    if (numDims > (multisite_tv ? 2 : 1))
        p_error_pos(MULT_MSCAL_M1D, pos, "data value");

    if (numDims > 0) // Some type of array
        {
        if (multisite_tv)
            {
            // Dimensions = 2 must be multisite 
            if ((numDims == 2) && !is_multisite_type(pTestVal->arg.xpr->typ.base_typ))
                p_error(MULT_SCAL_MSCAL_M1D_1D, "test value");
            
            // Note the type of array.
            if (is_multisite_type(pTestVal->arg.xpr->typ.base_typ))
                if (numDims == 1)
                    options2 |= tvTestValMS;
                else
                    options |= tvTestValMSA;

            else
                options2 |= tvTestValA;  // Just an array of values
            }
        else
            {
            options2 |= tvTestValA;  // Just an array of limits
            }
        }


    while (!found(L_EOL))
        {
        //
        // Parse low value.
        //
        if (found_id ("lo"))
            {
            if (options & tvLoSpecified)
                p_error(MULT_OPTION, "Low limit value");
            pLoVal = need_expr_arg(lim_typ, SCALAR + MULTIHACK);
            if (is_multisite_type(pLoVal->arg.xpr->typ.base_typ) & !multisite_tv)
                p_error(GENERIC, "If the data value is not multisite the limits "
                        "cannot be multisite");
            options |= tvLoSpecified;
            
            if (!(simple_type(pLoVal->arg.xpr->typ.base_typ) &
                  simple_type(pTestVal->arg.xpr->typ.base_typ)))
                p_error(GENERIC, "Low-limit value and test value must be "
                        "the same numeric type");

            numDims = num_dims(pLoVal->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                if (multisite_tv)
                    {
                    // Dimensions greater than max_dims is bad
                    if (numDims > 2)
                        p_error(MULT_SCAL_MSCAL_M1D_1D, "low-limit");
                    // Dimensions = 2 must be multisite 
                    if ((numDims == 2) && !is_multisite_type(pLoVal->arg.xpr->typ.base_typ))
                        p_error(MULT_SCAL_MSCAL_M1D_1D, "low-limit");
                    
                    // Note the type of array.
                    if (is_multisite_type(pLoVal->arg.xpr->typ.base_typ))
                        options |= (numDims == 1 ? tvLoValMS : tvLoValMSA);
                    else
                        options |= tvLoValA;  // Just an array of limits

                    // Check to see if its an array of multisite
                    if ((is_array_of_type(pLoVal->arg.xpr->typ.base_typ)) &&
                        (is_multisite_type(pLoVal->arg.xpr->typ.base_typ)) &&
                        (numDims == 2))
                        p_error (GENERIC, "'array of' multisite arguments are not allowed in test_value without limit structs");
                    }
                else
                    {
                    // Make sure it has the proper number of dimensions and
                    // isn't multisite
                    if (numDims > 1 || is_multisite_type(pLoVal->arg.xpr->typ.base_typ))
                        p_error(SCALAR_1D, "When data is not multisite, lo limit ");

                    // Note if it is an array. For the non multisite version of the
                    // BIF tv*ValMS is scalar and tv*ValMSA is scalar array
                    options |= tvLoValA;  // Just an array of limits
                    }
                }
            }

        //
        // Parse High value.
        //
        else if (found_id("hi"))
            {
            if (options & tvHiSpecified)
                p_error(MULT_OPTION, "High limit value");
            pHiVal = need_expr_arg(lim_typ, SCALAR + MULTIHACK);
            if (is_multisite_type(pHiVal->arg.xpr->typ.base_typ) & !multisite_tv)
                p_error(GENERIC, "If the data value is not multisite the limits "
                        "cannot be multisite");
            options |= tvHiSpecified;

            if (!(simple_type(pHiVal->arg.xpr->typ.base_typ) &
                  simple_type(pTestVal->arg.xpr->typ.base_typ)))
                p_error(GENERIC, "High-limit value and test value must be "
                        "the same numeric type");

            numDims = num_dims(pHiVal->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                if (multisite_tv)
                    {
                    // Make sure it has the proper number of dimensions and is multisite.
                    if (numDims > 2)
                        p_error(MULT_SCAL_MSCAL_M1D_1D, "high-limit");
                    if (numDims == 2 && !is_multisite_type(pHiVal->arg.xpr->typ.base_typ))
                        p_error(MULT_SCAL_MSCAL_M1D_1D, "high-limit");
                    
                    // Note the type of multisite array.
                    if (is_multisite_type(pHiVal->arg.xpr->typ.base_typ))
                        options |= (numDims == 1 ? tvHiValMS : tvHiValMSA);
                    else
                        options |= tvHiValA;  // Just an array of limits

                    // Check to see if its an array of multisite
                    if ((is_array_of_type(pHiVal->arg.xpr->typ.base_typ)) &&
                        (is_multisite_type(pHiVal->arg.xpr->typ.base_typ)) &&
                        (numDims == 2))
                        p_error (GENERIC, "'array of' multisite arguments are not allowed in test_value without limit structs");
                    }
                else
                    {
                    // Make sure it has the proper number of dimensions and
                    // isn't multisite
                    if (numDims > 1 || is_multisite_type(pHiVal->arg.xpr->typ.base_typ))
                        p_error(SCALAR_1D, "When data is not multisite, hi limit ");
                    
                    // Note if it is an array. For the non multisite version of the
                    // BIF tv*ValMS is scalar and tv*ValMSA is scalar array
                    options |= tvHiValA;  // Just an array of limits
                    }
                }
            }
        //
        // Parse optional "units" specifier.
        //
        else if (found_id("units"))
            {
            if (options & tvUnitsSpecified)
                p_error(MULT_OPTION, "Units");
            pUnits = need_expr_arg(str_arr_anydim_typ, SCALAR);

            numDims = num_dims(pUnits->arg.xpr->typ);

            // Note units in options.
            options |= tvUnitsSpecified;
            if (numDims > 0) // Some type of array
                {
                // Make sure it has the proper number of dimensions
                if (numDims > 2 )
                    p_error(GENERIC,"Units must be a string or a one dimensional array of strings");

            // Note if it is an array or not.
                options |= tvUnitsSpecifiedA;
                }
            }

        //
        // Parse pins.
        //
        else if (found_id("pins"))
            {
            if (options & tvPinList)
                p_error(MULT_OPTION, "Pins");
            pPins = need_expr_arg(list_word_pin_typ, DEFAULT_TC);

            options |= tvPin;    // Pin is not defaulted. 

            if (pPins->arg.xpr->typ.base_typ & ST_LIST_TYPE) // A list?
                options |= tvPinList;
            }

        //
        // Parse optional "instrument" specifier.
        //
        else if (found_id("instrument"))
            {
            if (options & tvInstrumentSpecified)
                p_error(MULT_OPTION, "Instrument");
            pInstr = need_expr_arg(str_arr_anydim_typ, SCALAR);

            numDims = num_dims(pInstr->arg.xpr->typ);

            // Note instrument name in options.
            options |= tvInstrumentSpecified;
            if (numDims > 0) // Some type of array
                {
                // Make sure it has the proper number of dimensions
                if (numDims > 2 )
                    p_error(GENERIC,"Instruments must be a string or a one dimensional array of strings");

            // Note if it is an array or not.
                options |= tvInstrumentSpecifiedA;
                }
            }

        //
        // Parse optional "test" specifier.
        //
        else if (found (K_TEST))
            {
            if (options & (tvTestIDSpecifiedA | tvTestIDSpecified))
                p_error(MULT_OPTION, "Test ID");

            pTestID = need_expr_arg(long_array_typ, SCALAR);  // For TID arays
           //pTestID = need_expr_arg(long_typ, SCALAR);  

            // Check for an integer constant and handle special
            if (pTestID->arg.xpr->e_type == L_ICON)
                {
                pTmp = fill_expr_arg(fill_int_expr(ST_LWORD,
                                                   pTestID->arg.xpr->value.vals.val));
                free(pTestID);
                pTestID = pTmp;
                }

            numDims = num_dims(pTestID->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                options |= tvTestIDSpecifiedA;
                // Make sure it has the proper number of dimensions
                if (numDims > 2 )
                    p_error(GENERIC,"Test ID's must be scalars or one dimensional arrays");
                }
            else 
                // Note if it is an array or not.
                options |= tvTestIDSpecified;
            }

        //
        // Parse optional "alarm" specifier.
        //
        else if (found_id("alarm"))
            {
            if (options & tvAlarmSpecified)
                p_error(MULT_OPTION, "Alarm");
            pAlarm = need_expr_arg(bool_arr_anydim_typ, SCALAR);

            // Note alarm value in options.
            options |= tvAlarmSpecified;

            numDims = num_dims(pAlarm->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                if (multisite_tv)
                    {
                    // Make sure it has the proper number of dimensions and is multisite.
                    if (numDims > 2 || !is_multisite_type(pAlarm->arg.xpr->typ.base_typ))
                        p_error(MULT_SCAL_MSCAL_M1D, "alarm");

                    // Note the type of multisite array.
                    options |= (numDims == 1 ? tvAlarmMS : tvAlarmMSA);

                    // Check to see if its an array of multisite
                    if ((is_array_of_type(pAlarm->arg.xpr->typ.base_typ)) &&
                        (is_multisite_type(pAlarm->arg.xpr->typ.base_typ)) &&
                        (numDims == 2))
                        p_error (GENERIC, "'array of' multisite arguments are not allowed in test_value without limit structs");
                    }
                else
                    {
                    // Make sure it has the proper number of dimensions and
                    // isn't multisite
                    if (numDims > 1 || is_multisite_type(pAlarm->arg.xpr->typ.base_typ))
                        p_error(SCALAR_1D, "When data is not multisite, alarm  ");

                    // Note the type of multisite array.
                    options2 |= tvAlarmA;
                    }
                }
            }

        //
        // Parse optional "comment" specifier.
        //
        else if (found_id("comment"))
            {
            if (options & tvCommentSpecified)
                p_error(MULT_OPTION, "Comment");

            //pComment = need_expr_arg(string_array_typ, SCALAR);
            pComment = need_expr_arg(str_arr_anydim_typ, SCALAR);

            numDims = num_dims(pComment->arg.xpr->typ);

            options |= tvCommentSpecified;
            if (numDims > 0) // Some type of array
                {
                // Make sure it has the proper number of dimensions
                if (numDims > 2 )
                    p_error(GENERIC,"Comment must be a string or a one dimensional array of strings");

            // Note if it is an array or not.
                options |= tvCommentSpecifiedA;
                }
            }

        //
        // Parse optional "fail_bin" specifier.
        //
        else if (found_id("fail_bin"))
            {
            if (options & tvBinObjectSpecified)
                p_error(MULT_OPTION, "Fail_bin");

            pBin = need_expr_arg(str_arr_anydim_typ, SCALAR);

            numDims = num_dims(pBin->arg.xpr->typ);

            // Note fail_bin(s) in options
            options |= tvBinObjectSpecified;
            if (numDims > 0) // Some type of array
                {
                // Make sure it has the proper number of dimensions
                if (numDims > 2 )
                    p_error(GENERIC,"Fail bin must be a string or a one dimensional array of strings");

                // Note if it is an array or not.
                options |= tvBinObjectSpecifiedA;
                }
            }

        //
        // Parse optional "into" specifier.
        //
        else if (found_id("into"))
            {
            if (options & tvFailSpecified)
                p_error(MULT_OPTION, "Fail");

            options |= tvFailSpecified;
            pFail = getf_lval_arg(bool_arr_anydim_typ, SCALAR);

            // Note fail value in options.
            options |= tvFailSpecified;

            numDims = num_dims(pFail->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                if (multisite_tv)
                    {
                    // Make sure it has the proper number of dimensions and is multisite.
                    if (numDims > 2 || !is_multisite_type(pFail->arg.xpr->typ.base_typ))
                        p_error(MULT_SCAL_MSCAL_M1D, pFail->arg.lval->sym->name);
                    
                    // Note the type of multisite array.
                    options |= (numDims == 1 ? tvFailMS : tvFailMSA);

                    // Check to see if its an array of multisite
                    if ((is_array_of_type(pFail->arg.xpr->typ.base_typ)) &&
                        (is_multisite_type(pFail->arg.xpr->typ.base_typ)) &&
                        (numDims == 2))
                        p_error (GENERIC, "'array of' multisite arguments are not allowed in test_value without limit structs");
                    }
                else
                    {
                    // Make sure it has the proper number of dimensions and
                    // isn't multisite
                    if (numDims > 1 || is_multisite_type(pFail->arg.xpr->typ.base_typ))
                        p_error(SCALAR_1D, "When data is not multisite, Fail  ");
                    
                    // for non-multisite tvFailMS is a scalar and tvFailMSA is an array
                    options2 |= tvFailA;
                    }
                }
            }

        //
        // Parse optional "orinto" specifier.
        //
        else if (found_id("orinto"))
            {
            if (options & tvFailSpecified)
                p_error(MULT_OPTION, "Fail");

            options |= tvOrFailSpecified;
            pFail = getf_lval_arg(bool_arr_anydim_typ, SCALAR);

            // Note fail value in options.
            options |= tvFailSpecified;

            numDims = num_dims(pFail->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                if (multisite_tv)
                    {
                    // Make sure it has the proper number of dimensions and is multisite.
                    if (numDims > 2 || !is_multisite_type(pFail->arg.xpr->typ.base_typ))
                        p_error(MULT_SCAL_MSCAL_M1D, pFail->arg.lval->sym->name);
                    
                    // Note the type of multisite array.
                    options |= (numDims == 1 ? tvFailMS : tvFailMSA);

                    // Check to see if its an array of multisite
                    if ((is_array_of_type(pFail->arg.xpr->typ.base_typ)) &&
                        (is_multisite_type(pFail->arg.xpr->typ.base_typ)) &&
                        (numDims == 2))
                        p_error (GENERIC, "'array of' multisite arguments are not allowed in test_value without limit structs");
                    }
                else
                    {
                    // Make sure it has the proper number of dimensions and
                    // isn't multisite
                    if (numDims > 1 || is_multisite_type(pFail->arg.xpr->typ.base_typ))
                        p_error(SCALAR_1D, "When data is not multisite, Fail  ");
                    
                    // for non-multisite tvFailMS is a scalar and tvFailMSA is an array
                    options2 |= tvFailA;
                    }
                }
            }
        //
        // Parse optional "lo_suppress" specifier.
        //
        else if (found_id("lo_suppress"))
            {
            if (options & tvLoSuppress)
                p_error(MULT_OPTION, "lo_suppress");

            options |= tvLoSuppress;
            pLoSup = need_expr_arg(bool_arr_anydim_typ, SCALAR);

            numDims = num_dims(pLoSup->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                // Make sure it has the proper number of dimensions and is multisite.
                if (numDims > 1 )
                    p_error(SCAL_1D, "lo_suppress argument");

                // Note the type of multisite array.
                options |= tvLoSuppressA;
                }
            }
        //
        // Parse optional "hi_suppress" specifier.
        //
        else if (found_id("hi_suppress"))
            {
            if (options & tvHiSuppress)
                p_error(MULT_OPTION, "hi_suppress");

            options |= tvHiSuppress;
            pHiSup = need_expr_arg(bool_arr_anydim_typ, SCALAR);

            numDims = num_dims(pHiSup->arg.xpr->typ);

            if (numDims > 0) // Some type of array
                {
                // Make sure it has the proper number of dimensions and is multisite.
                if (numDims > 1 )
                    p_error(SCAL_1D, "hi_suppress argument");

                // Note the type of multisite array.
                options |= tvHiSuppressA;
                }
            }
        else
            {
            p_error (UNKNOWN_STMT, cur_lex_txt (get_tok ()));
            }
        } // end_while (!EOL) 
    
    if ((options & tvLoSpecified) != tvLoSpecified)
        p_error(MISSING_OPTION, "Low limit value", "test_value");

    if ((options & tvHiSpecified) != tvHiSpecified)
        p_error(MISSING_OPTION, "High limit value", "test_value");


    //
    // Assemble ARGs.
    //
    // Create options flag argument. A value of TWO_OPT_CODE means there
    // are two option words to pop, otherwise just one.
    pOptionFlag = fill_expr_arg(fill_int_expr(ST_LWORD,options_flag ));
    assert (pOptionFlag != NULL);

    // Create options argument.
    pOptions = fill_expr_arg(fill_int_expr(ST_LWORD, options));
    assert (pOptions != NULL);

    // Create options2 argument.
    pOptions2 = fill_expr_arg(fill_int_expr(ST_LWORD, options2));
    assert (pOptions2 != NULL);

    // Create symbol data type argument.
    tmType = st_to_tm(simple_type(pTestVal->arg.xpr->typ.base_typ));
    if (tmType == TM_UNDEFINED)
        {
        sprintf(error_string, "Unsupported argument type %8X found as test_value argument.\n", int(tmType) );
        p_error (GENERIC, error_string);
        }
    
    pValueType = fill_expr_arg(fill_int_expr(ST_LWORD, tmType));

    // Assemble the arg list.
    ARG_LIST *pArgList;
    tsc_link_al(pArgList, 17, pValueType, pOptionFlag, pOptions, pOptions2, pTestVal, pLoVal, pHiVal,
                pLoSup, pHiSup, pPins, pUnits, pInstr, pAlarm, pComment, pBin, pFail, pTestID);

    // Set up the statement.
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_PIN_TEST_VALUE, no_typ, pArgList);
    }

inline VOID parseTally(ARG_LIST *& pArg, TDEF &type, int &tally, int ByteSize,
                       LWORD &options, LWORD option)
    {
    pArg = need_expr_arg(type, DEFAULT_TC);

    tally += ByteSize;
    options |= option;
    }
    
