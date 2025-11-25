#ifndef TOKEN_TYPE_H
#define TOKEN_TYPE_H

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: token_type.h - defines the data struct used to make
		the parse tree while parsing expressions.

	Created: Don Organ - November 22, 1989
  History:
  
  3/11/04   rrvt  The change to the token is the addition of a const char* pointer 
                  that must contain a pointer to the original source string (or 
		  zero).  The Lexical Analyzer has such a pointer and the
		  ev_allocate_parse_block function allows the name and lexTkn to be
		  specified separately.  The lexTkn component does not
                  point to a zero terminated string containing only the token's 
		  name.  It is zero terminated but points to the remainder of the
		  input string from the first character of the token.

 ***************************************************************************/

#include "expr.hxx"


class EVO_UFMid;
class EVO_Parameter;


struct token_type {	       /* This struct represents each node in the parse tree. This
				          parse tree is used both by lex/yacc which are strictly C,
				          and by the various expr methods (C++ stuff), therefore
				          there is a kluge to overlay C look alikes on some of the
				          C++ members. */
    int token;			       /* An enumeration defined in parse.yacc. */
    double value;		       /* Used if this token is a constant. */
    int first_char_index;        /* Pointers that locate this token in the original string
                                    being parsed. Used for error messages. */

    const char* lexTkn;                /* Pointer that locates this token in the
					  original string being parsed.
					  Used for error messages. */
    
    const char* symbol;

    struct token_type *lson, *rson, *brother;

    int func_index;		       /* only if token == FUNCTION, index into the function table. */
    int parm_count;		       /* if this node is a function, then parm_count has the
				          number of arguements it takes */
    int pin_index;			/* Used if token is a PIN_xxx. Normally this is identifies
						the pin_group to store the result into. */
    int pat_label_index;		/* Used if token is PAT_LABEL_xxx. Normally this identifies
						the pattern label data block to store the result into. */
    EVO_Parameter *parameter_ptr;	/* Dereferences to a parameter object. Used only for
						parameter pointers. */
    ExprType TypePtr;		       /* Identifies the type of this node (actually the result of
				          all sub-nodes if this node is an operator). */
    ExprPtr expr_ptr;		       /* Used only for parameter names. Pointer to the expression
				          that is being referenced. */
    sm_chrptr strptr;		       /* Used only for strings. */
    ev_ArrayOfExprPtr array_ptr;	/* Dereferences to an ev_ArrayOfExpr. */
    shmptr shared_mem_ptr;
    BaseSymbol* ufmid_ptr;		/* For user functions --
                                               legacy points to EVO_UFMid
                                               unison points to UTL_FuncDescriptor */
};

class ParseParameterStack {
    private:
		token_type **stack;	     // Parameter stack
		int          size;	     // Size of the parameter stack
		int          ptr;	     // Offset of current place in the stack
		int          skip_id;	     // Current skip ID
		int         *cnt_stack;	     // Parameter count stack
		int          cnt_size;	     // Size of the parameter count stack
		int          cnt_ptr;        // Offset of the current place in the count stack

    private:
		// Internal part of Presize to allow inlining of the check
		bool internal_Presize( int index );

		// Internal part of PresizeCount to allow inlining of the check
		bool internal_PresizeCount( int index );

    public:
		static const int MaxSize = 8192;
		static const int StepSize = 32;

    public:
		ParseParameterStack() : stack(NULL), size(0), ptr(0), skip_id(1),
			cnt_stack(NULL), cnt_size(0), cnt_ptr(-1) { }

		~ParseParameterStack() {
			if( stack )     { delete [] stack;     stack = NULL; }
			if( cnt_stack ) { delete [] cnt_stack; cnt_stack = NULL; }
		}
	
		bool Presize( int index ) {
			return ( index >= 0 && index < size ) ? true : internal_Presize( index );
		}
	
		bool PresizeCount( int index ) {
			return ( index >= 0 && index < cnt_size ) ? true : internal_PresizeCount( index );
		}
	
		int GetSize() { return size; }
		int GetDepth() { return ptr; }
	
		void Init();
		void Deallocate( int depth = -1 );

		void Nest();
		bool Push( token_type *tok );
		void Unnest();
	
		const token_type *GetParameter( int num ) const;
		token_type **GetPtr( int depth );
	
		int GetNumParams() const {
			return cnt_ptr >= 0 ? cnt_stack[cnt_ptr] : 0;
		}

		int GetNestLevel() const {
			return cnt_ptr+1;
		}

		int GetSkipGroupID() const { return skip_id; }
		void BumpSkipGroupID() { skip_id++; }
};

extern ParseParameterStack ParseParamStack;

 /* Global variables. */
 /* The following are defined in parse.lex, they need to be global throughout the parsing processes
    since Lex and Yacc are limited in how they pass around information. */

extern int tr_undefined_symbol;	       /* Flag that indicates if any unresolved forward references
				          have been encountered. */
extern int tr_ref_expr_any_real;	/* Flag indicates that a reference to another expression
						of type EXPR_ANY_REAL has been encountered. The
						EXPR_ANY_REAL probably won't have its units defined
						until run-time - so this expression should suppress
						many unit mis-match errors at load-time. */
extern int tr_has_assign_to;		/* See HAS_ASSIGN_TO in expr.hxx. */
extern const char *tr_input_string;	/* The input to lex (the expression being parsed).  */

extern int tr_parse_errors;	       /* Flag indicates if any parsing errors have been
				          encountered. */
extern int tr_empty_expression;	       /* Flag indicates that yacc encountered an empty expression. */

extern int tr_undefined_function;	/* This expressions calls a functions that does not presently exits.
						(It may be added as a UserFunction in a future ev_exec). */

extern ExprParseModeType tr_report_errors;/* Flag, may indicate to suppress error messages. */

extern int ev_jammed_value_with_any_real; /* Flag indicates that this expression has a jammed value ("#")
						and the JamType() is EXPR_ANY_REAL. If this occurs at
						load-time, then we will suppress type incompatibility
						errors - we will assume that the JamType() has not yet
						been set to the correct units (i.e. often TestMethods
						do this). */

// to save the first user unit found in the token tree
extern UTL_UserDefinedUnit *utlUserUnits;



/***************************************************************************
			Functions used internally - should
			not be called by other users.

 ***************************************************************************/

EXTERN_CXX_FUNCTION( boolean expr_parse, ());

// All of the old error functions that were here are replaced with the generalized ones below 
// except for these
void tr_type_mismatch(const char* filename, int lineno, Severity severity,const token_type*, const token_type*, const token_type*);
void tr_parm_stack_yyerror(const char* filename, int lineno, Severity severity,const token_type*, const char*);
void tr_unrecognized_unit_yyerror(const char* filename, int lineno, Severity severity,const token_type*, const char*, const char*);
void tr_cycle_error(const char* filename, int lineno, Severity severity);

void tr_argOutOfRange(const char* filename, int lineno, Severity severity,const char* fn, int index, int max);
void exprHexLoadTimeError(const char* filename, int lineno, Severity severity,const token_type* tok, int error);
void exprInvalidRangeType(const char* filename, int lineno, Severity severity,const token_type* tok);


// helper functions
void tr_init_func_table (boolean force = FALSE);

inline boolean ValidExprValue(double value)     { return boolean((value != TR_NO_FLOAT) && (value != BAD_FLOAT_NUMBER)); };

// Generalized Error functions

// Error reported any time it is detected.
void exprParseError(const char* filename, int lineno, Severity severity,const token_type* tok, const char* tag, ...);
// Errors that are reported only at UI time, tr_parse_errors always incrmented even 
// if error is not reported
void exprUIError(const char* filename, int lineno, Severity severity,const token_type* tok, const char* tag, ...);

// Errors that are reported at run time and for new objects rairly at load time, 
// tr_parse_errors always incremented even if error is not reported.
void exprRunTimeError(const char* filename, int lineno, Severity severity,const token_type* tok, const char* tag, ...);

// Errors that are reported only at run time, tr_parse_errors always incremented even if 
// error is not reported.
void exprRunTimeOnlyError(const char* filename, int lineno, Severity severity,const token_type* tok, const char* tag, ...);

// Errors that are reported at New time and run time, tr_parse_errors always incremented 
// even if error is not reported.
void exprNewError(const char* filename, int lineno, Severity severity,const token_type* tok, const char* tag, ...);

void expressionError(const char* filename, int lineno, Severity severity,const Expr* expr, const char* tag, ...);



#endif
