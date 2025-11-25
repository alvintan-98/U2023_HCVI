#ifndef FUNC_TABLE_HXX
#define FUNC_TABLE_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: func_table.hxx - local header file in the expr class define
		the table for functions that can be called from an expression.

	Created: Don Organ June 1, 1989
  
  History:
  
  3/11/04   rrvt  Changed argument in frtnptr function from ExprType* to token_type*.  Added
                  export of the tr_func_stack_index to this header file of the module.

 ***************************************************************************/

#include <expr.hxx>

// This defines the number of fixed parameters supported by the internal function system,
// including the VARIABLE and following token.  The actual number of variable args is
// effectively unlimited.
#define MAX_NUM_PARAMETERS 10

typedef ExprValueType (*fptr)( EXPR_FUNC_ARGS );		// Pointer to a function

// Pointer to a function that determines a function return type.
// Gets passed 1) a reference to the return type which this function will set,
//             2) the parsed function parameter stack and
//             3) the number of arguments in the stack for this function

struct token_type;
typedef boolean (*frtnptr)(ExprType&, token_type** stack, int depth);

// Pointer to a function that augments the parse tree so as to
// implement the functionality of the particular function table entry.
// As a result, at evaluation time no actual function is called.
// This mechanism was used to remove side effects from the conditional
// functions, e.g. see if, select and switch.
typedef void (*macroptr)(token_type*);


struct func_table_t {
	const char *name;				// The function's name (as is visible to the user).
	fptr func;				// The address of the function (pointer to a C function).
                                                // NULL if the function is a macro.
        boolean Volatile;			// The function has side effects or dependends on other
						// conditions - its result can not be determined from only
						// its arguments - don't optimize out the call.
	boolean Multivalued;			// Evaluate each site independently (applicable only
						// to multis-site testing. If TRUE, this forces the
						// expression to be MULTI_VALUED.
	macroptr macroFunc;		        // If this function ptr is provided then it is 
                                                // called at parse time and is expected to augment
                                                // the parse tree to produce the functionality
                                                // of this function table entry. 
                                                // At eval time - no function will be called.
                                                // e.g. see if, select and switch.
	const char * HyperLink;			// Non-null only on functions that are in the
						// Expression help document.
        frtnptr return_type_func;               // Function to call that will determine return type 
                                                // based on actual types of the function arguments
	const char * return_type;			// The return type of the function if it can be hardcoded.
        const char * parameters[MAX_NUM_PARAMETERS];	// Contains the number and types of the formal parameters.
	};

struct func_table_brother_t {
	ExprType return_type;
	ExprType parameters[MAX_NUM_PARAMETERS];
	};

extern struct func_table_t tr_func_table[];	// The function table itself (is terminated with a NULL struct).
						// The function table is a lookup table that associates a
						// functions ASCII name (as may be entered in enVision)
						// with the C function.

extern int tr_func_stack_index;                 // index into the func_parameter_cnt_stack


void tr_process_if(token_type * token_ptr);
void tr_process_select(token_type * token_ptr);
void tr_process_selectx(token_type * token_ptr);
void tr_process_switch(token_type * token_ptr);
void tr_process_switchx(token_type * token_ptr);

void ev_install_func(const char *name, fptr func_ptr);

#endif

