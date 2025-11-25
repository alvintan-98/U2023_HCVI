/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: func_parm_stack.cxx - Maintains a stack of the types of
			the parameters to a function call (while being
			parsed in the Expr class). Performs lookup operation
			to find the desired function in the func_table.

	Created: Don Organ - June 1, 1989

  History:
  
  3/11/04   rrvt  The parameter stack was modified to contain a pointer to a token instead 
                  of a reference to an ExprType.  The ramifications of this percolate 
                  thoughout the module.  The token carries with it the ExprType needed by
                  the reduce function, but also a pointer to the token in the input string.
                  Errors are reported using a token pointer to get the pointer to the token
                  in the input string.
                  
                  The concept of an ExprStackFrame was removed from the reduce function and
                  in its place a token_type pointer argument replaced the Expr_Type 
                  reference in all of the return type functions in the function table.  This
                  is useful since the token contains not only the Expr_Type but also a 
                  pointer to the token in the input string that can be used in the event of
                  an error.

                  When reducing, part of the checking if for an argument that is not 
                  defined.  Previously, the user was told that one of the arguments was 
                  not defined, i.e. the message was vague.  Added logic to save all 
                  arguments found in that condition and report them when no matches occur.
                  Note:  Sometimes the information is not output because a suitable match is
                  found and the function returns without indicating the undefined arguments.
  ***************************************************************************/

#include <stdio.h>
#include <func_table.hxx>
#include <TestProg.hxx>
#include <parse.tab.h>
#include <expr_util.hxx>
#include <alloca.h>
#include <UTL_BaseMid.h>

/*-------------------------------------------
	parameter_stack
  -------------------------------------------*/
 /* A stack (rather then a list) is necessary to hold the types of each expression during parsing
    since a function may be used as a parameter for another function. For example: min ( max( 1,
    2), max ( 3, 4 ) ) The parser keeps track of how many parameters each function has based on the
    nesting level. */

// These determine the characteristics for the function parameter stack,
// it will always only ever grow, not shrink.

// Holds the token of each parameter during the parsing.
ParseParameterStack ParseParamStack;

static struct func_table_brother_t *tr_func_table_brother = NULL;

//******************************************************************************

void ParseParameterStack::
Init() {
    tr_init_func_table();
    ptr = 0;
    skip_id = 1;
    cnt_ptr = -1;
}

void ParseParameterStack::
Deallocate( int depth ) {

	// If there's no depth, then it's already at the right place
	if (depth == 0)
	  return;

	// If depth is negative that means deallocate the whole stack
	int num_to_dealloc = depth;
	if (depth < 0 || ptr < depth)
	  num_to_dealloc = ptr;

	// Clear out the parameters
	int start_index = ptr - 1;
	int stop_index = ptr - num_to_dealloc;
	for (int i = start_index; i >= stop_index; i--)
		stack[i] = NULL;

	// Adjust the pointer
	ptr -= num_to_dealloc;
}

bool ParseParameterStack::
internal_Presize( int the_index )
{
	if( the_index >= size && the_index < MaxSize ) {

		// Calculate the new size we'll need
		int new_size = the_index + 1;
		int rmdr = new_size % StepSize;
		new_size += ( rmdr ? StepSize - rmdr : 0 );

		// Alloc/realloc the memory for the stack
		if( stack != NULL ) {
			token_type **new_stack = new token_type*[new_size];
			memcpy( new_stack, stack, size * sizeof(token_type*) );
			memset( &new_stack[size], 0, (new_size-size) * sizeof(token_type*) );
         delete[] stack;
			stack = new_stack;
		} else {
			stack = new token_type*[new_size];			
			memset( stack, 0, new_size * sizeof(token_type*) );
		}

		// Set the new stack size
		size = new_size;
		return true;
	}

    return false;
}

bool ParseParameterStack::
internal_PresizeCount( int the_index )
{
	if( the_index >= cnt_size && the_index < MaxSize ) {

		// Calculate the new size we'll need
		int new_size = the_index + 1;
		int rmdr = new_size % StepSize;
		new_size += ( rmdr ? StepSize - rmdr : 0 );

		// Alloc/realloc the memory for the stack
		if( cnt_stack != NULL ) {
			int *new_stack = new int[new_size];
			memcpy( new_stack, cnt_stack, cnt_size * sizeof(int) );
			memset( &new_stack[cnt_size], 0, (new_size-cnt_size) * sizeof(int) );
         delete[] cnt_stack;
			cnt_stack = new_stack;
		} else {
			cnt_stack = new int[new_size];			
			memset( cnt_stack, 0, new_size * sizeof(int) );
		}

		// Set the new stack size
		cnt_size = new_size;
		return true;
	}

    return false;
}

void ParseParameterStack::
Nest() {
	// Make sure we have enough storage
	if( !PresizeCount( cnt_ptr+1 ) ) return;

	// Bump the count pointer
	cnt_ptr++;
	cnt_stack[cnt_ptr] = 0;
}

bool ParseParameterStack::
Push( token_type *tok )
{
	// Make sure we have enough storage
	if( !Presize( ptr ) ) return false;

	// Push the token on the stack
	stack[ptr++] = tok;
	cnt_stack[cnt_ptr]++;
	return true;
}

void ParseParameterStack::
Unnest() {
	// Clear the count stack
	Deallocate( cnt_stack[cnt_ptr] );
	cnt_stack[cnt_ptr] = 0;

	// Bump the count pointer
	cnt_ptr--;
}

inline const token_type *ParseParameterStack::
GetParameter( int num )	const
{
	// Make sure we don't blow the stack
	return ( num >= ptr ) ? NULL : stack[ptr - 1 - num];
}

inline token_type **ParseParameterStack::
GetPtr( int depth )
{
	// No checks here... this could be dangerous
	return &stack[ptr - depth];
}

/*-------------------------------------------------------------------------------
   tr_process_if(), tr_process_switch(),
   tr_process_select(), tr_process_selectx(),
   tr_finish_select,
   tr_add_macro_tree_nodes()

   Function and helpers for adding nodes into the parse tree to achieve
   the functionality of the macro function.
  ------------------------------------------------------------------------------*/
void tr_process_if(token_type * token_ptr)
{
    // This node should have 3 children, a left son and its 2 brothers.
    // There should be no right son.
    token_type *boolean_child = NULL, *then_child = NULL, *else_child = NULL;
    boolean_child = token_ptr->lson;
    if (boolean_child)
        then_child = boolean_child->brother;
    if (then_child)
        else_child = then_child->brother;

    // Make sure we have the else, but that it has no brother. And make sure
    // there is no right son. This has to be the case if the args in the
    // function table are specified correctly.
    EV_ASSERT0(else_child && !else_child->brother && !token_ptr->rson,
               "Macro 'if' function has incorrect arguments!");

    // insert a skip false
    token_type *skip_token = ev_allocate_parse_block(token_ptr->lexTkn, "SKIP_FALSE", 10, SKIP_FALSE, token_ptr);
    skip_token->value = ParseParamStack.GetSkipGroupID();
    boolean_child->brother = skip_token;
    skip_token->brother = then_child;

    // insert a skip point between the then and else
    skip_token = ev_allocate_parse_block(token_ptr->lexTkn, "SKIP_POINT", 10, SKIP_POINT, token_ptr);
    skip_token->value = ParseParamStack.GetSkipGroupID();
    then_child->brother = skip_token;
    skip_token->brother = else_child;

    // add a skip end after the else
    skip_token = ev_allocate_parse_block(token_ptr->lexTkn, "SKIP_END", 8, SKIP_END, token_ptr);
    skip_token->value = ParseParamStack.GetSkipGroupID();
    else_child->brother = skip_token;

    ParseParamStack.BumpSkipGroupID();
}

static
void tr_finish_switch(token_type *first_boolean, token_type *first_value,
                      token_type *provided_default)
{
    if (first_boolean == NULL || first_value == NULL) return;

    // If there was a default provided, move it out of the tree. It will be
    // reinserted after the last argument. Note that this default was the first arg.
    // Since it was first, no other node points to it, so removing it from the tree just
    // requires nulling the default node's brother.
    // If there was no default, make a new token for the default and set
    // its value to TR_NO_FLOAT.
    token_type *default_arg = NULL;
    if (provided_default) {
      provided_default->brother = NULL;
      default_arg = provided_default;
    }
    else {
      // use TR_NO_FLOAT as the default
      default_arg = ev_allocate_parse_block(first_boolean->lexTkn, "switch_default", 14, F_CONST, first_boolean);
      default_arg->value = TR_NO_FLOAT;
    }


    token_type *switch_boolean = first_boolean;
    token_type *switch_expr = first_value;

    token_type *skip_token = NULL, *last_expr = NULL;
    while (switch_boolean  && switch_expr) {

        // save this so we can add the default after it
        last_expr = switch_expr;
        
        // insert a skip false between the boolean and its expression
        skip_token = ev_allocate_parse_block(first_boolean->lexTkn, "SKIP_FALSE", 10, SKIP_FALSE, first_boolean);
        skip_token->value = ParseParamStack.GetSkipGroupID();
        switch_boolean->brother = skip_token;
        skip_token->brother = switch_expr;

        // advance the boolean ptr
        switch_boolean = switch_expr->brother;
        
        // insert a skip point between the expr and the next boolean
        if (switch_boolean) {
            skip_token = ev_allocate_parse_block(first_boolean->lexTkn, "SKIP_POINT", 10, SKIP_POINT, first_boolean);
            skip_token->value = ParseParamStack.GetSkipGroupID();
            switch_expr->brother = skip_token;
            skip_token->brother = switch_boolean;

            // advance the expr ptr
            switch_expr = switch_boolean->brother;
        }
        else
            switch_expr = NULL;
    }
    
    // Did we exit because we have another boolean but no expression?
    // Then something is wrong!!
    // Note that the SKIP_OTHER and SKIP_END are still added at the end to make sure
    // that evaluate will process this cleanly, but the last boolean will be ignored.
    if (switch_boolean != NULL  &&  switch_expr == NULL)
      exprParseError (__FILE__, __LINE__, ERR_ADVISORY, first_boolean, "EXPR_USER_FUNC_ARG_INCORRECT", "switchx");

    // add a skip other with the default after the last expression
    skip_token = ev_allocate_parse_block(first_boolean->lexTkn, "SKIP_OTHER", 10, SKIP_OTHER, first_boolean);
    skip_token->value = ParseParamStack.GetSkipGroupID();
    last_expr->brother = skip_token;
    skip_token->brother = default_arg;
    
    // add the skip end 
    skip_token = ev_allocate_parse_block(first_boolean->lexTkn, "SKIP_END", 8, SKIP_END, first_boolean);
    skip_token->value = ParseParamStack.GetSkipGroupID();
    default_arg->brother = skip_token;

    ParseParamStack.BumpSkipGroupID();
}


void tr_process_switch(token_type * token_ptr)
{
  // This node should have at least 2 children, a left son and its brother.
  // There should be no right son.
  token_type *first_boolean = NULL, *first_value = NULL;
  first_boolean = token_ptr->lson;
  if (first_boolean)
    first_value = first_boolean->brother;

  if (first_boolean  &&  first_value  &&  !token_ptr->rson)
    tr_finish_switch(first_boolean, first_value, NULL);
  else
    exprParseError(__FILE__, __LINE__, ERR_ADVISORY, token_ptr,
                   "EXPR_USER_FUNC_ARG_INCORRECT", "switch");
}


void tr_process_switchx(token_type * token_ptr)
{
  // This node should have at least 3 children, a left son and its 2 brothers.
  // There should be no right son.
  token_type *default_value = NULL;
  token_type *first_boolean = NULL;
  token_type *first_value = NULL;
  default_value = token_ptr->lson;
  if (default_value)
    first_boolean = default_value->brother;
  if (first_boolean)
    first_value = first_boolean->brother;

  // Make sure we have what we expected.
  if (default_value  &&  first_boolean  &&  first_value  &&  !token_ptr->rson) {
    // change the left son of token_ptr (this is the token for the function name)
    // to point to the first boolean instead of the default value because 
    // tr_finish_switch will move the default to the end of the token list
    token_ptr->lson = first_boolean;
    tr_finish_switch(first_boolean, first_value, default_value);
  }
  else
    exprParseError(__FILE__, __LINE__, ERR_ADVISORY, token_ptr,
                   "EXPR_USER_FUNC_ARG_INCORRECT", "switchx");
}


static
void tr_finish_select(token_type * select_index,
                      token_type * first_clause,
                      token_type * provided_default)
{
    if (!select_index  ||  !first_clause)
        return;
    
    // insert a skip between the index and the first select clause
    token_type *skip_token = ev_allocate_parse_block(select_index->lexTkn, "SKIP_INDEX", 10, SKIP_INDEX, first_clause);
    skip_token->value = ParseParamStack.GetSkipGroupID();
    select_index->brother = skip_token;
    skip_token->brother = first_clause;

    // If there was a default provided, move it out of the tree. It will be
    // reinserted after the last argument. Note that this default was
    // between the index and the first clause. We already changed the brother of
    // the index when we inserted the SKIP. So removing it from the tree just
    // requires nulling the default node's brother.
    // If there was no default, make a new token for the default and set
    // its value to TR_NO_FLOAT.
    token_type *default_arg = NULL;
    if (provided_default) {
        provided_default->brother = NULL;
        default_arg = provided_default;
    }
    else {
        // use TR_NO_FLOAT as the default
        default_arg = ev_allocate_parse_block(select_index->lexTkn, "select_default", 14, F_CONST, select_index);
        default_arg->value = TR_NO_FLOAT;
    }

    // add skip points between all the arguments
    token_type *previous = first_clause;
    token_type *next = previous->brother;
    token_type *new_token = NULL;
    while (next) {
        new_token = ev_allocate_parse_block(select_index->lexTkn, "SKIP_POINT", 10, SKIP_POINT, next);
        new_token->value = ParseParamStack.GetSkipGroupID();

        previous->brother = new_token;
        new_token->brother = next;
        
        previous = next;
        next = previous->brother;
    }

    // add the default after the last argument
    new_token = ev_allocate_parse_block(select_index->lexTkn, "SKIP_OTHER", 10, SKIP_OTHER, default_arg);
    new_token->value = ParseParamStack.GetSkipGroupID();
    previous->brother = new_token;
    new_token->brother = default_arg;

    // add the skip end
    new_token = ev_allocate_parse_block(select_index->lexTkn, "SKIP_END", 8, SKIP_END, select_index);
    new_token->value = ParseParamStack.GetSkipGroupID();
    default_arg->brother = new_token;

    ParseParamStack.BumpSkipGroupID();
}


void tr_process_selectx(token_type * token_ptr)
{
    // This node should have at least 3 children, a left son and its 2 brothers.
    // There should be no right son.
    token_type *first = NULL, *second = NULL, *third = NULL;
    first = token_ptr->lson;
    if (first)
        second = first->brother;
    if (second)
        third = second->brother;

    // Make sure we have what we expected.
    if (!(first && second && third && !token_ptr->rson))
    	exprParseError (__FILE__, __LINE__, ERR_ADVISORY, token_ptr, "EXPR_USER_FUNC_ARG_INCORRECT", "selectX");

    tr_finish_select(first, third, second);
}


void tr_process_select(token_type * token_ptr)
{
    // This node should have at least 2 children, a left son and its brother.
    // There should be no right son.
    token_type *first = NULL, *second = NULL;
    first = token_ptr->lson;
    if (first)
        second = first->brother;

    // Make sure we have what we expected.
    if (!(first && second && !token_ptr->rson))
	exprParseError (__FILE__, __LINE__, ERR_ADVISORY, token_ptr, "EXPR_USER_FUNC_ARG_INCORRECT", "select");

    tr_finish_select(first, second, NULL);
}
    

/*-------------------------------------------
	tr_add_first_parm()
  -------------------------------------------*/
static
token_type *tr_add_first_parm(token_type * token, const char *tok_str, int tok,
                              double value)
{
    token_type *new_token = (token_type *) ev_allocate_parse_block (token->lexTkn, tok_str, strlen(tok_str), tok, token);
    new_token->value = value;
    new_token->brother = token->lson;
    token->lson = new_token;
    return new_token;
}

/*-------------------------------------------
	tr_reduce_parm_stack()
  -------------------------------------------*/
 /* Walk through the function table - try to find a function that has the same name and a
    compatible number and types of parameters. (Note there may be more than one function with the
    same name, but they will have different types of parameters or a different number of
    parameters). If a function in the table has parameters with type of SAMETYPE, this means that
    all of these parameters (identified as SAMETYPE) can be of any type, but they must all be of
    the same type. For example, the table may say that function "min" is of type SAMETYPE and that
    it requires two parameters, both identified as SAMETYPE. If this is called with both actual
    parameters of type VOLTS, then min will return VOLTS. If it is called with the first parameter
    VOLTS and the second parameter SCALAR, it will be an error because they are not both the same
    type.
 
 This has a weak implementation of variable number of arguments (ala var_args, stdargs). The
    present C++ compiler (version 1.2.2 from Glockenspiel) has a bug that does not always support
    variable arguments correctly (the first 6 arguments are passed in registers, subsequent are
    passed on the stack). The variable arguments works: 1) In the function table (in another file)
    the first variable parameter is indicated by "VARIABLE". This means that this parameter is
    optional, and may be followed by any (almost - the evaluation routine has a hardcoded upper
    limit) number of arguments. 2) The typename for the next parameter (after "VARIABLE" in the
    table) is taken as the type of all of the variable arguments. 3) An additional argument is
    created and passed as the first argument to any functions that take variable arguments. The
    value of this argument is the number of actual variable arguments there are (0 through N).
 
 */

void
tr_reduce_parm_stack (token_type * token,
		      const char *name,
		      int &func_index,
		      int &parm_count,
		      boolean & volatile_flag,
                      boolean & multivalue_flag,
		      BaseSymbol * &ufmid_ptr,
		      int &token_id,
		      Expr * this_expr)
{
    int depth = ParseParamStack.GetNumParams();
    if( !ParseParamStack.Presize( depth ) ) return;

    ExprType sametype;
    ExprType samearray;
    ExprType variabletype;
    int variable_arguments = 0;	       /* -1 indicates variable arguments are not used, otherwise
				          (>=0) indicates total number of arguments (including
				          fixed and variable arguments). */
    boolean variable_untyped = FALSE;
    boolean variable_sametype = FALSE;
    boolean variable_samearray = FALSE;

    boolean matched_name = FALSE;      /* For error processing - indicates function name was
				          matched. */

    int numArgsChecked = 0;
    int numBadArg = 0;

    // Make an array the same size as stack
    const token_type **badArg = (const token_type**) alloca(
	sizeof(token_type*) * ParseParamStack.GetSize() );

    for (func_index = 0; tr_func_table[func_index].func != NULL; func_index++)
	/* Walk through each function in the table */
    {
	if (strcmp (name, tr_func_table[func_index].name) == 0)
            /* If the names match */
        {
	    int hidden_reference = 0;

	    matched_name = TRUE;

	    sametype.SetType (EXPR_NONE);
	    samearray.SetType (EXPR_NONE);
            // Mark unknown (i.e. what type will it be?)
	    variabletype.SetType (EXPR_NONE);
	    variable_arguments = -1;
	    variable_untyped = FALSE;
	    variable_sametype = FALSE;
	    variable_samearray = FALSE;

	    // Only report parameter matching errors on last function in table that matches.
	    numArgsChecked = 0;
	    numBadArg = 0;

	    int parm_index = 0;
	    for (parm_index = 0; parm_index < depth; parm_index++)
                // For each actual parameter Reject this table entry if the
                // parameter types are not identical unless they are marked as
                // SAMETYPE.
            {
                const token_type *argToken = ParseParamStack.GetParameter( parm_index );
                const ExprType& argExprType = argToken->TypePtr;
		
	        if (variable_arguments == -1)
                    // Not in a variable argument section. Must match what is in
                    // the table. 
                {
 		    if (tr_func_table[func_index].parameters[parm_index] == NULL)
			break;
                    /* if a parameter on the parameter_stack is EXPR_NONE (implying an 
                       unresolved forward reference). This means that we can't accept a 
                       function based on this unknown information (i.e. this parsing will 
                       fail - but we don't want to generate a load-time error message since 
                       this forward reference will likely be resolved upon further 
                       processing). Note that we can still reject this function if other
                       arguments don't match. 
                    */
                    if (parm_index >= numArgsChecked) {
                      numArgsChecked++;
                      if (argExprType.GetType() == EXPR_NONE)
			badArg[numBadArg++] = argToken;
                    }
		    if ((tr_func_table_brother[func_index].parameters[parm_index]
                         != argExprType)
                        && (strcmp (tr_func_table[func_index].parameters[parm_index],
                             "UNTYPED") != 0))
                    {
			// Get here if not an exact match - but maybe SAMETYPE will work
		        // For SAMETYPE, the actual parameter must NOT be an array.
			if (strcmp (tr_func_table[func_index].parameters[parm_index],
                                    "SAMETYPE") == 0
			    && argExprType.GetType() != EXPR_ARRAY)
                        {
			    if (sametype.GetType () == EXPR_NONE)
                                // First SAMETYPE parameter? - if so then define
                                // the type as that of the actual parameter. 
                            {
				sametype = argExprType;
                            }
                            // else if SAMETYPE already has a type, then make
                            // sure it matches with the actual parameter. 
			    else if (sametype != argExprType)
				break;
			}	       /* func_table == SAMETYPE */
			else if (strcmp(tr_func_table[func_index].parameters[parm_index],
                                         "SAMEARRAY") == 0)
                        {
			    // For samearray, the actual parameter must be an array,
			    // otherwise not a match.
			    if (argExprType.GetType() != EXPR_ARRAY) 
			      break;
			    
			    if (samearray.GetType () == EXPR_NONE)
                                // First SAMEARRAY parameter? - if so then define
                                // the type as that of the actual parameter. 
                            {
				samearray = argExprType;
                            }
                            // else if SAMEARRAY already has a type, then make
                            // sure it matches with the actual parameter. 
			    else if (samearray != argExprType)
				break;
			}	       /* func_table == SAMEARRAY */
                        else if (strcmp(tr_func_table[func_index].parameters[parm_index],
                                         "ARRAY") == 0)
                        {
                            // If the function table specifies a "vanilla" ARRAY
                            // then accept any array. Note that in most of these
                            // cases the function also provides its return_type_func
                            // which can do more precise checking on the argument
                            // array types if it needs to.
                            if (argExprType.GetType() != EXPR_ARRAY)
			      break;
                        }
			else if (strcmp (tr_func_table[func_index].parameters[parm_index],
                                  "VARIABLE") == 0)
                        {
			    // Get here if not an exact match - and not SAMETYPE
                            // - Maybe variable number of arguments. If so, then
                            // the next parameter type in the func_table is the
                            // type that all of the variable arguments must
                            // be. The string VARIABLE is a place-holder only,
                            // it does not occupy an actual parameter that is
                            // passed to the function. 
			    variable_arguments = 1;
                            // Will be incremented for each actual argument. 
			    if (strcmp (tr_func_table[func_index].parameters[parm_index + 1], "UNTYPED") == 0)
				variable_untyped = TRUE;
			    else if (strcmp (tr_func_table[func_index].parameters[parm_index + 1],
                                      "SAMETYPE") == 0)
                            {
				variable_sametype = TRUE;
				if (sametype.GetType () == EXPR_NONE)
                                    // First SAMETYPE parameter? - if so then
                                    // define the type as that of the actual
                                    // parameter.
                                {
				    sametype = argExprType;
                                }
                                // else if SAMETYPE already has a type, then make
                                // sure it matches with the actual parameter. 
                                else if (sametype != argExprType)
                                    break;
			    }
			    else if (strcmp (tr_func_table[func_index].parameters[parm_index + 1],
                                      "SAMEARRAY") == 0)
                            {
				variable_samearray = TRUE;
				if (samearray.GetType () == EXPR_NONE)
                                    // First SAMEARRAY parameter? - if so then
                                    // define the type as that of the actual
                                    // parameter.
                                {
				    samearray = argExprType;
                                }
			    }
			    else
                            {
				variabletype = tr_func_table_brother[func_index].parameters[parm_index + 1];
				if (variabletype != argExprType)
				    break;
			    }
			    if (tr_func_table[func_index].parameters[parm_index + 2])
                            {
				if (strcmp (tr_func_table[func_index].parameters[parm_index + 2], "HIDDEN_REFERENCE") == 0)
				    hidden_reference = 1;
                            }
			} // if VARIABLE
			else
			    break; // else go to next entry in the table.
		    }
		} // if NOT variable_arguments
		else
                {
                    // In a variable argument section. All actual arguments must
                    // match variabletype. 
		    variable_arguments++;
		    if (variable_untyped == TRUE)
			continue; // Don't need to check types.
		    if (variable_sametype == TRUE)
                    {
                        // Make sure sametype matches the actual parameter. 
			if (sametype != argExprType)
			    break;
		    }		       /* variable_sametype */
		    else if (variable_samearray == TRUE)
                    {
                        // Make sure samearray matches the actual parameter. 
			if (samearray != argExprType)
			    break;
		    }		       /* variable_samearray */
		    else if (variabletype != argExprType)	/* Type mismatch - so
												   reject this entry. */
			break;
		}		       /* if variable_arguments */
	    }			       /* for parm_index - the parameter list */

	    /* Get here after either a match of a function and its parameters, or after a rejection
	       of this function. Determine which by how many parameters it got through (parm_index
	       == depth?) */
	    if (parm_index != depth)
		continue;	       /* No match here - go try again */

            // Make sure that we didn't end up with an array for SAMETYPE.
            // If that's what is desired - function table needs to use SAMEARRAY.
            if (sametype.GetType() == EXPR_ARRAY  &&
                strcmp(tr_func_table[func_index].return_type, "SAMETYPE") == 0) {
                
                // Could be there, so keep looking if we have this case.
                continue;
            }
            
	    if (parm_index < MAX_NUM_PARAMETERS) {	/* Handle the special argument types - in case we exited
							the above loop before these were handled. */
		if (tr_func_table[func_index].parameters[parm_index])
		    if (strcmp (tr_func_table[func_index].parameters[parm_index], "VARIABLE") == 0)
			variable_arguments = 0;

		if (tr_func_table[func_index].parameters[parm_index])
		    if (strcmp (tr_func_table[func_index].parameters[parm_index], "HIDDEN_REFERENCE") == 0)
			hidden_reference = 1;
	    }

	    /* Found a match in the number and types of parameters. */
	    if ((variable_arguments != -1) ||
		(tr_func_table[func_index].parameters[parm_index] == NULL) ||
		(hidden_reference != 0)) {	/* Make sure that the func_table doesn't expect
						   more. */

	        // Matched in both function name and number & type of parameters -
	        // found the function!

		// First see if the function table entry defines a return_type_func. 
		// If so call it and use it to set the return type of this function.
		// 
		// This feature was introduced for arrays due to the complexity of the
		// array types, but any function could make use of it particularly when
		// the result type is derived as a combination of the input types.
		//
		// Note that in addition to setting the return type, the return_type_func
		// may also examine the parameters for correctness and reject this as
		// a matching call.
		if (tr_func_table[func_index].return_type_func) {
		  boolean function_match = 
		    (*tr_func_table[func_index].return_type_func)
                               (tr_func_table_brother[func_index].return_type,
                                ParseParamStack.GetPtr(depth), depth);
		  if (!function_match)
                    // the return_type_func rejected this as a match, keep looking
                    continue;
		}
                
	        // Un-nest the stack (removing parameters for this level)
		ParseParamStack.Unnest();

		parm_count = depth;

		token -> TypePtr.SetType (EXPR_NONE);

		if (strcmp (tr_func_table[func_index].return_type, "SAMETYPE") == 0)
		    token -> TypePtr = sametype;
		else if (strcmp (tr_func_table[func_index].return_type, "SAMEARRAY") == 0)
		    token -> TypePtr = samearray;
		else
		    token -> TypePtr = tr_func_table_brother[func_index].return_type;

                // if this is a macro-tized function then update the parse tree
                // diana, 8/2005, spr 98230 - moved this here to make the select
                // macro work with arrays, and realized it needs to be before any 
                // of the extra arguments are added below
                if (tr_func_table[func_index].macroFunc) {
                    token_id = MACRO_FUNCTION;
                    (*tr_func_table[func_index].macroFunc)(token);
                }
                else if (token -> TypePtr.GetType () == EXPR_ARRAY)
                    token_id = ARRAY_FUNCTION;
                else
                    token_id = FUNCTION;

                //
                // For the various cases below, make an additional argument
                //
                /* EXPR_PIN */
		if (strcmp (tr_func_table[func_index].return_type, "PIN") == 0) {
                    // On functions that return pins we must pass in an addition hidden
                    // arguments that is the pin_group id that is to be modified with
                    // the result. The ev_tree_to_rpn() routine will allocate the
                    // pin_index number (the value to be passed as this parameter).
                    tr_add_first_parm(token, "Hidden PinGroup id of the result.",
                                      PIN_CONST, 0);
		    parm_count++;
                }


                /* EXPR_PAT_LABEL */
                if (token -> TypePtr.GetType () == EXPR_PAT_LABEL) {
                    // Similar to EXPR_PIN
		    tr_add_first_parm(token, "Hidden Pattern Label id of the result.",
                                      PL_CONST, 0);
		    parm_count++;
                }


                /* HIDDEN REFERENCE */
		if (hidden_reference) {
		    // Pass the hidden argument as the first argument. 
		    if (strcmp (tr_func_table[func_index].return_type, "STRING") == 0) {
			token_type *new_token = tr_add_first_parm(token,
                                                                  "string reference",
                                                                  STRING_REFERENCE, 0);
			(new_token -> strptr).SetNull();
		    }		       /* if return type is string */
		    else
			tr_add_first_parm(token, "float reference",
                                          FLOAT_REFERENCE, TR_NO_FLOAT);
		    parm_count++;
		}		       /* if hidden_reference */

                /* EXPR_ARRAY */
                if (token -> TypePtr.GetType () == EXPR_ARRAY) {
                    // Similar to EXPR_PIN - create an argument for the pre-allocation
                    // of the array that holds the function result. 
                    //
                    // first determine type for new token
                    int array_token_type = ARRAY_CONST;
                    if (tr_func_table[func_index].Multivalued)
                        array_token_type = ARRAY_MULTI_CONST;
                    
		    token_type *new_token =
                           tr_add_first_parm(token, "Hidden Array id of the result.",
                                             array_token_type, 0);

                    // This needs to have the same array type as the function result.
                    new_token->TypePtr = token->TypePtr;
		    parm_count++;
                }

		if (tr_func_table[func_index].Volatile)
		    volatile_flag = TRUE;
		if (tr_func_table[func_index].Multivalued)
		    multivalue_flag = TRUE;

		return;		       /* This is the normal exit point */
	    }			       /* if func_table == BADTYPE */
	}			       /* if strcmp name */
    }				       /* for func_index - function table walk */


    UTL_FuncDescriptor *funcDesc = (UTL_FuncDescriptor *)TR_FindSymbol(name, EV_MID_FUNC_DESCRIPTOR);
    if (funcDesc != NULL) {
        bool funcMismatch = false;
        int numParam = funcDesc->GetNumParameters();
        if (numParam != depth) {
            exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, token, 
                             "EXPR_USER_FUNC_WRONG_NUM_PARAMS", name, 
                             numParam, numParam == 1 ? "" : "s", depth);
            funcMismatch = true;      
        }
        for (int parm_index = 0; parm_index < depth  &&  !funcMismatch; parm_index++) {
            const token_type *argToken = ParseParamStack.GetParameter(parm_index);
            const ExprType& argExprType = argToken->TypePtr;
            const ExprType& paramExprType = funcDesc->GetParamExprType(parm_index);
            
            // Note: EXPR_ANY is what a plain BasicVar will translate to. We are not
            // actually supporting that in user functions at this time, but I want it
            // to match here and gate off of ValidForUserFunction.
            if (paramExprType != EXPR_ANY  &&  paramExprType != argExprType) {
                exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, argToken, 
                                 "EXPR_USER_FUNC_ARG_MISMATCH", parm_index + 1, 
                                 argExprType.PrintType(), paramExprType.PrintType());
                funcMismatch = true;      
                break;
            }
        }
        if (!funcMismatch) {
            if (funcDesc->ValidForUserFunction()) {
                const ExprType& retType = funcDesc->GetReturnExprType();
                
                // add rpn element to store value from last execution
                // note -- I added the array and object references here for unison
                // the hidden value of array is broken in legacy but I am not fixing it
                // also, I don't need to set a value in the token -- it is not used
                token_type *new_token = NULL;
                if (retType.GetType() == EXPR_STRING) {
                    new_token = ev_allocate_parse_block(token->lexTkn, "string reference", 
                                                        16, STRING_REFERENCE, token);
                }
                else if (retType.GetType() == EXPR_ARRAY) {
                    new_token = ev_allocate_parse_block(token->lexTkn, "array reference", 
                                                        15, ARRAY_REFERENCE, token);
                }
                else if (retType.IsObjectRef()) {
                    new_token = ev_allocate_parse_block(token->lexTkn, "object reference", 
                                                        16, OBJECT_REFERENCE, token);
                }
                else {
                    new_token = ev_allocate_parse_block(token->lexTkn, "float reference", 
                                                        15, FLOAT_REFERENCE, token);
                }
                new_token->lson = token->lson;
                token->lson = new_token;
                
                // for now assume these should be volatile, but I have no way to know if I
                // should set the multisite flag (for legacy we got it from the mid data)
                volatile_flag = TRUE;
                
                token_id = UTL_USER_FUNCTION;
                ufmid_ptr = funcDesc;
                funcDesc->AddClientExpression(this_expr);
                
                token->TypePtr = retType;
            }
            else {
                exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, token, 
                                 "EXPR_NOT_VALID_UNISON_USER_FUNC", name);
            }
            
            return;
        }
    }
    
    if (numBadArg > 0)
      for (int i = 0; i < numBadArg; i++) 
	exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, badArg[i], "EXPR_FUNC_W_UNKNOWN_ARG", EV_NS(badArg[i]->symbol));
    else
     if (matched_name || !EV_CURTP->GetLoadWithNoBinaries() || Expr::GetProcessType() != EXPR_PROC_LOADER)
      tr_parm_stack_yyerror(__FILE__, __LINE__, ERR_EVERROR, token,
			    matched_name ? "EXPR_FUNC_PARM_ERROR" : "EXPR_FUNC_NOT_FOUND");

    tr_undefined_function = 1;
    token -> TypePtr.SetType (EXPR_NONE);
}				       /* tr_reduce_parm_stack */

//------------------------------------------------------------------------------
/*-------------------------------------------
	tr_init_func_table()
  -------------------------------------------*/
 /* tr_func_table_brother corresponds to func_table (defined above), except that it contains the
    expr_type objects instead of the ASCII strings. These may be compared more efficiently at
    run-time. */
//moved this outside so it can be used in other functions
static int func_table_initialized = 0;
static bool func_table_resolved_enums = 0;
int tr_func_table_valid_id = -1;

//call this one to invalidate the 'tr_func_table_brother' shared memory
//members for each envision session end
void tr_delete_func_table()
{
    if (func_table_initialized)
    {
        delete [] tr_func_table_brother;
        func_table_initialized = 0;
        func_table_resolved_enums = 0;

    }
}
        

void
tr_init_func_table (boolean force)
{
    // Don't reload the table if we're fully resolved, unless forced to do so
    if( func_table_resolved_enums && !force )
	return;

    // If we were initialized and we aren't fully reolved, only reload
    // after we can fully resolve
    if( func_table_initialized && !force ) {
	if( !EV_CURTP || !EV_CURTP->IsExprSystemEnumsLoaded() )
	    return;
    }

    // If we have a table set up already, nuke it
    if (func_table_initialized)
        delete [] tr_func_table_brother;
    else
        func_table_initialized = 1;

    // Mark wether or not we're fully resolved (enums are loaded)
    func_table_resolved_enums = EV_CURTP ? EV_CURTP->IsExprSystemEnumsLoaded() : false;

    int sizeof_tr_func_table( void );
    tr_func_table_brother = new struct func_table_brother_t[sizeof_tr_func_table() / sizeof (struct func_table_t)];

    // D. Snitily 8/97 - I removed everything from this that is handled
    // by the char* version of ExprType::SetType. This was part of the updates to
    // ExprType - don't want to have to maintain this type recognition in two places!!
    for (int ii = 0; tr_func_table[ii].name[0]; ii++) {

	if( strcmp( tr_func_table[ii].name, "valid" ) == 0 ) {
	    tr_func_table_valid_id = ii;
	}


	if (strcmp (tr_func_table[ii].return_type, "SAMETYPE") == 0)
	    tr_func_table_brother[ii].return_type.SetType (EXPR_NONE);
	else if (strcmp (tr_func_table[ii].return_type, "SAMEARRAY") == 0)
	    tr_func_table_brother[ii].return_type.SetType (EXPR_ARRAY);
	else if (strcmp (tr_func_table[ii].return_type, "UNTYPED") == 0)	/* HELP */
	    tr_func_table_brother[ii].return_type.SetType (EXPR_REAL);
	else
	    tr_func_table_brother[ii].return_type.SetType (tr_func_table[ii].return_type);
// fprintf(stderr, "%3d) %30s: %3d (", ii, tr_func_table[ii].name, tr_func_table_brother[ii].return_type.GetType());

	for (int jj = 0; jj < MAX_NUM_PARAMETERS; jj++) {
	    if (tr_func_table[ii].parameters[jj] == NULL)
		break;
	    if (strcmp (tr_func_table[ii].parameters[jj], "SAMETYPE") == 0)
		tr_func_table_brother[ii].parameters[jj].SetType (EXPR_NONE);
	    else if (strcmp (tr_func_table[ii].parameters[jj], "SAMEARRAY") == 0) {
                // After this SetType, we have the default SCALAR[INTEGER] array.
                // But we want this type to always test not-equal with actual arrays
                // so that the samearray variable in tr_reduce_parm_stack will be
                // set for the first actual array arg. So explicitly set the
                // array data/index types to NONE... no other array should ever have
                // NONE as a data/index type.
		tr_func_table_brother[ii].parameters[jj].SetType (EXPR_ARRAY);
		tr_func_table_brother[ii].parameters[jj].SetIndirectType(EXPR_NONE);
		tr_func_table_brother[ii].parameters[jj].SetArrayIndexType(EXPR_NONE);
            }
	    else if (strcmp (tr_func_table[ii].parameters[jj], "UNTYPED") == 0)	/* HELP */
		tr_func_table_brother[ii].parameters[jj].SetType (EXPR_REAL);
	    else if (strcmp (tr_func_table[ii].parameters[jj], "VARIABLE") == 0)	/* HELP */
		tr_func_table_brother[ii].parameters[jj].SetType (EXPR_NONE);
	    else if (strcmp (tr_func_table[ii].parameters[jj], "HIDDEN_REFERENCE") == 0)
		tr_func_table_brother[ii].parameters[jj].SetType (EXPR_NONE); /* HELP */
	    else
#if func_parm_stack_cxx_FIX_IN_LINUX_NEXT
		tr_func_table_brother[ii].parameters[jj].SetType (tr_func_table[ii].parameters[jj], 1);
#else
		tr_func_table_brother[ii].parameters[jj].SetType (tr_func_table[ii].parameters[jj], 0);
#endif
// fprintf(stderr, "%s%10s = %3d", jj == 0 ? "" : ", ", tr_func_table[ii].parameters[jj], tr_func_table_brother[ii].parameters[jj].GetType());

	}			       /* for jj */
// fprintf(stderr, ")\n");

    }				       /* for ii */
}				       /* tr_init_func_table() */

//------------------------------------------------------------------------------
/*-------------------------------------------
	tr_dump_func_table()
  -------------------------------------------*/
 /* For debug, print to standard output the function table. */
void
tr_dump_func_table (void)
{
    tr_init_func_table ();
    fprintf (stderr, "Dumping the function table\n");
    for (int ii = 0; tr_func_table[ii].name[0]; ii++) {
	fprintf (stderr, "\tName:%s\t Return type:%s (%s), Volatile: %d Parameters:(", 
		 EV_NS(tr_func_table[ii].name), EV_NS(tr_func_table[ii].return_type),
		 EV_NS(tr_func_table_brother[ii].return_type.PrintType ()), tr_func_table[ii].Volatile);
	for (int jj = 0; jj < MAX_NUM_PARAMETERS && tr_func_table[ii].parameters[jj] != NULL; jj++)
	    fprintf (stderr, "%c %s (%s)", jj ? ',' : ' ', EV_NS(tr_func_table[ii].parameters[jj]),
		     EV_NS(tr_func_table_brother[ii].parameters[jj].PrintType ()));
	fprintf (stderr, " )\n");
    }				       /* for ii */

}				       /* tr_dump_func_table() */

//
// Local Variables:
// c-file-style: "envision"
// End:
//
