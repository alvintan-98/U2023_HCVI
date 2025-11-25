/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: expr_error.cxx -  error processing for the expression class.

        Created: Don Organ  December 4, 1989
        
        History:
        
 For all ENUM related errors, added a delay of 5 seconds to handle with the case
 where Ev_exec comes up too fast with an error(so far found only if user edited
 ExprEnum.x, where x is from 0 to 9, and copied the file to where enVision++ starts,
 on a fast tester, Ev_exec may comes up so fast that the error will not be delivered
 to ErrorTool(basically Ev_exec check the file and finds out there's error, which
 is ENUM related(5 types of error defined here).

 --Yufeng Xiong  11/09/00

 //Note: this case is moved inside of tr_error_handler call since many other cases
 //may have the same problem - yux 05/05/2003
 

    3/10/04   rrvt    Heavily modified to "improve" the error messages for the parsing and
                      evaluating expressions.  The form of the improvement for parsing is
                      to use the same error output logic as is used by the "Hand Parser", 
                      i.e. the ErrorMgmt module.  
  
                      Within limits of the processing itself, every error message contains
                      a title line, the original string and an error description.  The Yacc
                      parser has been modified to produce the actual source strings that 
                      were expected at the site of the error.  When the error is generated
                      during the parse of an expression, a '^' is placed under the first 
                      character of the token which caused the error message.
  
                      The ability of find the token in error in the string being parsed
                      depends on two things:  a pointer to the string and a pointer to the
                      token in that string.  A pointer to the string being parsed is 
                      provided by the interface to the Yacc compiler for parsing expression,
                      'Expr::Parse'.  The Parse function sets 'tr_input_string', a global
                      variable to a pointer to the expression being parsed before Yacc is 
                      called.  It sets tr_input_string to zero when it is finished with the
                      parse.  Thus when an error is reported during parse, the input string
                      is known.
                      
                      The pointer to the token in the string is provided by Yacc itself with
                      some assistance from the semantic routines in the Lexical Analyzer 
                      created for the expression parser.  A token object represents an 
                      aggregate of characters in the input stream (i.e. string) of 
                      characters with a defined syntax.  The Lexical Analyzer is responsible
                      for discovering these aggregates, placing their attributes in a 
                      "token" data structure and "removing" them from the input.  The token
                      then is passed to the parser for further analysis and processing.  It
                      is the token that carries all of the attributes of the piece of the 
                      input string that can be used to carry the pointer we desire in the
                      error messages.  To that end there is a new component of the 
                      "token_type" struct:  "lexTkn".  The component, "lexTkn" is set from
                      the Yacc function that actually points to the aggregate in the input
                      string.  Unfortunately, there are a lot of places in the semantic code
                      where a traditional 'C' string containing the characters of the 
                      aggregate is needed.  So there is a second component of token_type
                      which points to a string body with containing the characters of the
                      aggregate and a zero terminator.  The second component is called 
                      "name".  Only the error functions should use lexTkn since it is not
                      a zero terminated string containing only the token's aggregate 
                      characters.
        
 ***************************************************************************/


#include <expr_error.hxx>
#include <ErrorMgmt.hxx>
#include <expr_util.hxx>
#include <rpn_list.hxx>
#include <TestProg.hxx>
#include <sys/errno.h>

/********************************************************************************
 *
 * diana, 5/2004 This first part of the file contains the new error API
 * written by Bob Van Tuyl in spr 82607 - this is what he had in expr_error.cxx
 * but I reformatted it.
 *
 */


// Error reported any time it is detected.
void exprParseError( const char* filename , int lineno, Severity severity,const token_type* tok, const char* tag, ...) {
    va_list	args;
    
    tr_parse_errors++;
    
    va_start(args, tag);
    Expr::ParseError(filename, lineno, severity, tok, tag, args );
    va_end(args);
}


// Errors that are reported only at UI time, tr_parse_errors always incrmented even if 
// error is not reported
void exprUIError( const char* filename , int lineno, Severity severity,const token_type* tok, const char* tag, ...) {
    va_list	args;
    
    tr_parse_errors++;
    
    if (tr_report_errors > PARSE_UI || Expr::GetProcessType() == EXPR_PROC_LOADER)
    return;
    
    va_start(args, tag);
    Expr::ParseError(filename, lineno, severity, tok, tag, args );
    va_end(args);
}


// Errors that are reported at run time and for new objects rarely at load time, 
// tr_parse_errors always incremented even if error is not reported.
void exprRunTimeError( const char* filename , int lineno, Severity severity,const token_type* tok, const char* tag, ...) {
    va_list	args;
    
    tr_parse_errors++;
    if (tr_report_errors > PARSE_RUN)
    return;
    
    va_start(args, tag);
    Expr::ParseError(filename, lineno, severity, tok, tag, args );
    va_end(args);
}


// Errors that are reported only at run time, tr_parse_errors always incremented even if 
// error is not reported.
void exprRunTimeOnlyError( const char* filename , int lineno, Severity severity,const token_type* tok, const char* tag, ...) {
    va_list	args;
    
    tr_parse_errors++;
    
    if (tr_report_errors > PARSE_RUN || Expr::GetProcessType() == EXPR_PROC_LOADER)
    return;
    
    va_start(args, tag);
    Expr::ParseError(filename, lineno, severity, tok, tag, args );
    va_end(args);
}


// Errors that are reported at New time and run time, tr_parse_errors always incremented 
// even if error is not reported.
void exprNewError( const char* filename , int lineno, Severity severity,const token_type* tok, const char* tag, ...) {
    va_list	args;
    
    tr_parse_errors++;
    if (tr_report_errors > PARSE_NEW)
    return;
    
    va_start(args, tag);
    Expr::ParseError(filename, lineno, severity, tok, tag, args );
    va_end(args);
}

void expressionError( const char* filename , int lineno, Severity severity,const Expr* expr, const char* tag, ...) {
    bool    active = ErrorMgmt::isActive();
    va_list args;

    tr_parse_errors++;

    va_start(args, tag);

    if( active ) {
        Expr::ParseError(filename, lineno, severity,NULL, tag, args );
    } else {
        ExprStackFrame stack_frame( expr );
        Expr::ParseError(filename, lineno, severity, NULL, tag, args );
    }

    va_end(args);
}

void exprInvalidRangeType( const char* filename , int lineno, Severity severity,const token_type* tok) {
    exprRunTimeError(filename, lineno, severity,tok, "EXPR_ARRAY_INVALID_RANGE_TYPE", EV_NS(tok->symbol), 
                   EV_NS(tok->TypePtr.PrintType()));
}


void exprHexLoadTimeError( const char* filename , int lineno, Severity severity,const token_type* tok, int error) {
    const char* tag;
    
    switch (error) {
    
        case 0      : tag = "EXPR_BASE_ERROR";      break;
        
        case ERANGE : tag = "EXPR_NUMBER_OVERFLOW"; break;
        
        case EINVAL :
        default     : tag = "EXPR_MANTISSA_ERROR";  break;
    }
    
    exprRunTimeError(filename, lineno, severity,tok, tag, EV_NS(tok->symbol));
}

/* Do not have good way to point to the offending string 

  Only called from ExprType::parse.  Should rename parse to toInternalUnit find all calls
  and see if the current token can be sent to this error routine
*/
void tr_unrecognized_unit_yyerror( const char* filename , int lineno, Severity severity,const token_type* tok, const char* unit, 
				  const char* suffix) {
    tr_parse_errors++;
    if (tr_report_errors > PARSE_RUN)
        return;
    
    if (!ErrorMgmt::isActive()) {
        ErrorMgmt errorMgmt("Units Error", FALSE);
        Expr::ParseError(filename, lineno, severity, tok, "EXPR_UNREC_UNIT", EV_NS(unit), EV_NS(suffix) );
    }
    else
       Expr::ParseError(filename, lineno, severity, tok, "EXPR_UNREC_UNIT", EV_NS(unit), EV_NS(suffix) );
}


void tr_parm_stack_yyerror( const char* filename , int lineno, Severity severity,const token_type* tok, const char* errTxt) {

    tr_parse_errors++;
    if( tr_report_errors > PARSE_RUN || tr_undefined_symbol )
        return;

    if( tr_ref_expr_any_real && Expr::GetProcessType () == EXPR_PROC_LOADER )
        return;

    Expr::ParseError(filename, lineno, severity, tok, errTxt, EV_NS(tok->symbol) );
}


// Type mismatch or incompatible type for unary operator.
// Called when type mismatch errors are encountered during parsing. (e.g. 1V + 2A) or
// operands are the same but may not be combined with the operator chosen.
// When right and left are equal the operator is an unary operator.
void tr_type_mismatch( const char* filename , int lineno, Severity severity,const token_type* op, const token_type* left, 
                      const token_type* right) {
    const char* lUnit;
    const char* rUnit;

    tr_parse_errors++;
    if( tr_undefined_symbol )
        return;

    if( tr_report_errors > PARSE_RUN )
        return;

    if( (tr_ref_expr_any_real || ev_jammed_value_with_any_real) && 
        Expr::GetProcessType() == EXPR_PROC_LOADER )
        return;

    lUnit = left->TypePtr.PrintType();

    if( left == right ) {
        Expr::ParseError(filename, lineno, severity, op, "EXPR_UNARY_TYPE_MISMATCH", lUnit, op->symbol);
        return;
    }

    rUnit = right->TypePtr.PrintType();

    if( !strcmp(lUnit, rUnit) )
        Expr::ParseError(filename, lineno, severity, op, "EXPR_TYPE_NON_OP",  lUnit, op->symbol);
    else
        Expr::ParseError(filename, lineno, severity, op, "EXPR_UNITS_NON_OP", lUnit, rUnit, op->symbol);
}


// Boundary checks on counter and timer functions -- only called during evaluation so no 
// token or line output
void tr_argOutOfRange( const char* filename , int lineno, Severity severity,const char* fn, int index, int max) {
    Expr::EvalError(filename, lineno, severity, "EXPR_ARGUMENT_OUT_OF_RANGE", fn, index, max );
}


// Report circular errors
void tr_cycle_error(const char* filename , int lineno, Severity severity) {
    if( tr_report_errors > PARSE_RUN )
        tr_parse_errors++;
    else
        Expr::ParseError(filename, lineno, severity, NULL, "EXPR_CYCLE" );
}

// ---------------------------------------------------------------------------
// Local class definitions
// ---------------------------------------------------------------------------

typedef void* ExprErrorHandle;

// Class for storing expression error information during runtime or parse 
class ExprError {
    private:
        ExprErrorHandle             handle;
	int                         offset;
        ev_SiteInfo                 site_map;
        EV_String                   error_msg;
        const Expr *                cur_exp;
        const RpnNode *             cur_rpn;

    private:
        // Prevent the default constructor from being called
        ExprError();

    public:
	// Evaluation style error (char* version)
        ExprError( ExprErrorHandle handle, const char *err_msg );

	// Evaluation style error (EV_String version)
        ExprError( ExprErrorHandle handle, const EV_String &err_msg );

	// Parse style error (char* version)
	ExprError( ExprErrorHandle handle, int input_offset, const char *err_msg );

	// Parse style error (EV_String version)
	ExprError( ExprErrorHandle handle, int input_offset, const EV_String &err_msg );

	// Copy constructor
	ExprError( const ExprError &other );

	// Destructor
        ~ExprError();

	// Return the error message string
        inline const char *ErrorString(void) const {
            return error_msg.getSafeString();
        }

	// Return a site info structure detailing which sites failed
        inline const ev_SiteInfo& ErrorSites(void) const {
            return site_map;
        }

	// Merge together two similar errors
        inline void Merge( ExprError const &other ) {
            site_map |= other.site_map;
        }

	// Test if the errors are equivalent (Mergable)
        int operator ==( ExprError const &other ) const;

	// Format the error to a string for output
        void FormatErrorToString( EV_String &rval ) const;
};

// Class for storing all of the expression errors at a given point in execution or parse
class ExprErrorNode {
    private:
        PointerKeeper<ExprError> errors;
        Severity _severity;
        char _filename[256];
        int _lineno;
    
    public:
	// Default constructor
        ExprErrorNode();

	// Default destructor
        ~ExprErrorNode();

	// Add an error to this node
        void AddError( const ExprError &new_err );

	// Format the error(s) in this node to a string
        void FormatErrorToString( EV_String &rval ) const;
        // store the severity for this error for now it is ok as we are
        //flushing one error per site
        void  SetSeverity(Severity severity) {_severity = severity;}
        Severity GetSeverity() const { return _severity;  }
        void  SetFileName(const char* filename) {(filename) ? strcpy(_filename ,filename) : strcpy(_filename," ");}
        char* GetFileName()  { return _filename;  }
        void  SetLineNumber(int lineno) {_lineno = lineno;}
        int   GetLineNumber() const { return _lineno;  }
        
};

// Sets the length of the context for the error messages
#define ERR_CONTEXT_LEN 70

// ---------------------------------------------------------------------------
// Parse/Evaluate Error Subsection
// ---------------------------------------------------------------------------

// Pointer Keeper for the stack frames
PointerStack<ExprStackFrame> ExprStackFrame::expr_stack_frames( 64, "ExprStackFrame::expr_stack_frames" );

// Pointer to the current node
ExprStackFrame *ExprStackFrame::cur_node = NULL;

// Reset things for another pass through evaluate
void ExprStackFrame::
ResetEvalStatus(void) {

    // If we have a node, fix the status flags and internals
    if( cur_node ) {
        cur_node->abort_eval = false;
        cur_node->origin_rpn_ptr = *(cur_node->rpn_ptr);
    }
}

// Push another expression onto the stack
ExprStackFrame::
ExprStackFrame( const Expr * cur_expr ) : expr_ptr( cur_expr ), rpn_ptr(NULL),
        origin_rpn_ptr(NULL), token_ptr(NULL), site_ptr( NULL ), errors(NULL),
        num_shown_parse_errors(0), abort_eval( false ), input_str(NULL)
{
    expr_stack_frames.push( this );
    cur_node = expr_stack_frames.peek();
}

// Push another expression onto the stack
ExprStackFrame::
ExprStackFrame( const Expr * cur_expr, const RpnNode * const * cur_rpn, const ev_SiteNumber &sn ) :
        expr_ptr( cur_expr ), rpn_ptr( cur_rpn ), origin_rpn_ptr( *cur_rpn ),
        token_ptr(NULL), site_ptr( &sn ), errors(NULL), num_shown_parse_errors(0),
        abort_eval( false ), input_str(NULL)
{
    expr_stack_frames.push( this );
    cur_node = expr_stack_frames.peek();
}

// Pop that expression off
ExprStackFrame::
~ExprStackFrame() {
    
    // If there are errors, send them to error tool
    if( PendingErrors() ) {
        internal_FlushErrors();
    }

    // Delete the input string if it exists
    delete input_str;

    // Pop ourself
    expr_stack_frames.pop();
    cur_node = expr_stack_frames.peek();
}

const char* ExprStackFrame::
GetInputString(void) {

    if( cur_node ) {
        ExprStackFrame *non_const_node = cur_node;
        
        // Store the input string
        if( cur_node->input_str == NULL ) {
            if( IsEvaluateContext() && cur_node->expr_ptr->GetString() ) {
                non_const_node->input_str = new EV_String( cur_node->expr_ptr->GetString() );
            } else if( tr_input_string ) {
                non_const_node->input_str = new EV_String( tr_input_string );
            }
        }

        return cur_node->input_str ? cur_node->input_str->getString() : NULL;
    }

    return NULL;
}

void ExprStackFrame::
internal_AddError( const char* filename, int lineno ,Severity severity ,const ExprError &error ) {

    if(IsSiteErrorFlagSet())
	return ;  //don't add error anymore for this site
    // Make the error section
    if( errors == NULL ) {
        errors = new PointerKeeper<ExprErrorNode>;
    }

    // Lock in the input string
    GetInputString();

    // Find the offset in the rpn list (if we can)
    int rpn_off = origin_rpn_ptr != NULL ? (*rpn_ptr - origin_rpn_ptr) : 0;

    // If there's no error node at that location, allocate it
    if( (*errors)[rpn_off] == NULL ) { 
        errors->insert_pointer_address( rpn_off, new ExprErrorNode );
    }

    // Add the error to that node
    (*errors)[rpn_off]->AddError( error );
    (*errors)[rpn_off]->SetSeverity(severity);
    (*errors)[rpn_off]->SetFileName(filename);
    (*errors)[rpn_off]->SetLineNumber(lineno);
    SetSiteErrorFlag();
}

void ExprStackFrame::
internal_FlushErrors(void) {

    // Only flush if we have errors
    if( errors ) {
        EV_String err_hdr;
        EV_String err_txt;
	const char *in_str = GetInputString();
	const char *name = expr_ptr ? expr_ptr->GetName( 0, TRUE ) : NULL;
	EV_String disp_name;

        // Build the proper name for this
        if( name != NULL ) {
            disp_name.sprintf( "\"%s\"", name );
        } else {
            disp_name.copy( "<unknown>" );
        }

        // Find out how many we have
        int max = errors->get_last();

	// If the string isn't going to be truncated, don't bother printing another copy
	if( in_str ) {

	    // Put a header on this
	    err_hdr.sprintf( "Error(s) in expression \"%s\"",
			     EV_NS( disp_name.getString() ) );
            err_txt.sprintf( "  \"%s\"\n\n", EV_NS( in_str ) );
	} else {

	    // Put a header on this
	    err_hdr.sprintf( "Error(s) in expression \"%s\" that had no associated input string:",
			     EV_NS( disp_name.getString() ) );
	}
	ErrorMgmt *errorMgmt = NULL;
	// Push a context for an error with the given heading
	if (!ErrorMgmt::isActive())
	    errorMgmt = new ErrorMgmt( err_hdr.getSafeString() );

	// Initialize for checking if this was the first error
	int first = 1;

        // Walk the list looking for the same error
        for( int iter = 0; iter <= max; iter++ ) {

	    // If we have an error node, process it
	    if( (*errors)[iter] != NULL ) {

		// Add extra line breaks in
		if( first ) {
		    first = 0;
		} else {
		    err_txt += "\n";
		}

                // Increment the number of errors reported
		switch((*errors)[iter]->GetSeverity()){
		case ERR_ADVISORY:
		    ErrorMgmt::incWarnings();break;
		case ERR_EVERROR: 
		    ErrorMgmt::inc();break;
		default :
		   ErrorMgmt::incWarnings();break; 
		}
		ErrorMgmt::SetFileName((*errors)[iter]->GetFileName());
		ErrorMgmt::SetLineNumber((*errors)[iter]->GetLineNumber());
		// Format all the errors for this rpn node
		(*errors)[iter]->FormatErrorToString(err_txt);
	    }
        }
    
        // Nuke the errors
        delete errors;
        errors = NULL;


        // Send the complete error message
        ErrorMgmt::store("%s\n", err_txt.getSafeString() );
	if (errorMgmt ) delete errorMgmt;
	
    }
    ResetSiteErrorFlags();
    // Reset the parse errors visibility
    num_shown_parse_errors = 0;
}

//Below 3 functions are added to provide functionality
//for stoping the multiple errors for same expression

void ExprStackFrame::SetSiteErrorFlag() {

    if(EV_CURTP -> GetLoadedSites().GetMaxSite() >= GetCurrentSite()) {
	 if ( (GetCurrentExpr() != NULL) && GetCurrentExpr()->IsStatusFlagSet(MULTI_VALUED) ) {
	    site_error_map.AddSite(GetCurrentSite());
	    return ;
	 }
     }
     site_error_map.AddSite(1); //if it is not multi valued expression
}


bool ExprStackFrame::IsSiteErrorFlagSet() {

    if(EV_CURTP -> GetLoadedSites().GetMaxSite() >= GetCurrentSite()) 
	if ( (GetCurrentExpr() != NULL) && GetCurrentExpr()->IsStatusFlagSet(MULTI_VALUED) )
	    return site_error_map.IsSiteSet(GetCurrentSite());
    
    return site_error_map.IsSiteSet(1);//if it is not multi valued expression
}

void ExprStackFrame::ResetSiteErrorFlags() {

    ev_SiteIterator Iter(site_error_map);
    for (ev_SiteNumber site_no = Iter.Start();
	 !Iter.Done();
	 site_no = Iter.Next())
    {
	if(site_error_map.IsSiteSet(site_no))
	    site_error_map.RemoveSite(site_no);
	
    }
}


// ---------------------------------------------------------------------------

ExprErrorNode::
ExprErrorNode() : errors( "ExprErrorNode::errors", 8 ) {
    // Nothing to do here
}

ExprErrorNode::
~ExprErrorNode() {
    // Nothing to do here
}

void ExprErrorNode::
AddError( const ExprError &new_err ) {
    // Find out how many we have
    int max = errors.get_last();

    // Walk the list looking for the same error
    for( int iter = 0; iter <= max; iter++ ) {
        if( *errors[iter] == new_err ) {

            // We have the same error, merge the data
            errors[iter]->Merge( new_err );
            return;
        }
    }

    // If we walked off the end of the list, tack a copy on
    errors.add_pointer_address( new ExprError( new_err ) );
}

void ExprErrorNode::
FormatErrorToString( EV_String &rval ) const {
    // Find out how many we have
    int max = errors.get_last();

    // Walk the list looking for the same error
    for( int iter = 0; iter <= max; iter++ ) {
	// Insert a line break if it's not the first one
	if( iter != 0 )
	    rval += "\n";

	// Get the actual error
        errors[iter]->FormatErrorToString(rval);
    }
}

// ---------------------------------------------------------------------------

ExprError::
ExprError( ExprErrorHandle err_handle, const char *err_msg ) :
	handle(err_handle), error_msg(err_msg) {

    site_map.AddSite( ExprStackFrame::GetCurrentSite() );
    cur_exp = ExprStackFrame::GetCurrentExpr();
    cur_rpn = ExprStackFrame::GetCurrentRpn();
    offset = cur_rpn->GetInputOffset();
}

ExprError::
ExprError( ExprErrorHandle err_handle, const EV_String &err_msg ) :
	handle(err_handle), error_msg(err_msg) {

    site_map.AddSite( ExprStackFrame::GetCurrentSite() );
    cur_exp = ExprStackFrame::GetCurrentExpr();
    cur_rpn = ExprStackFrame::GetCurrentRpn();
    offset = cur_rpn->GetInputOffset();
}

ExprError::
ExprError( ExprErrorHandle err_handle, int input_offset, const char *err_msg ) :
	handle(err_handle), error_msg(err_msg), offset( input_offset ) {

    site_map.AddSite( ExprStackFrame::GetCurrentSite() );
    cur_exp = ExprStackFrame::GetCurrentExpr();
    cur_rpn = NULL;
}

ExprError::
ExprError( ExprErrorHandle err_handle, int input_offset, const EV_String &err_msg ) :
	handle(err_handle), error_msg(err_msg), offset( input_offset ) {

    site_map.AddSite( ExprStackFrame::GetCurrentSite() );
    cur_exp = ExprStackFrame::GetCurrentExpr();
    cur_rpn = NULL;
}

ExprError::
ExprError( const ExprError &other ) :
	handle(other.handle), site_map(other.site_map), error_msg(other.error_msg),
        cur_exp(other.cur_exp), cur_rpn(other.cur_rpn), offset(other.offset) {
}

ExprError::
~ExprError() { }

int ExprError::
operator ==( const ExprError &other ) const {
    return ( handle == other.handle );
}


void ExprError::
FormatErrorToString( EV_String &rval ) const {
    EV_String irval, site_str;

    if( cur_exp->IsStatusFlagSet(MULTI_VALUED) && ErrorSites().NumberOfSites() ) { 
	// Make the initial string
	site_str.copy( ErrorSites().NumberOfSites() == 1 ? " with site " : " with sites " );
	
	// Enumerate the sites
	EV_String sitenstr;
	ev_SiteIterator siter(ErrorSites());
    
	// Walk all the sites
	int first = 1;
	for( siter.Start(); !siter.Done(); siter.Next() ) {
	    if( first ) {
		first = 0;
		sitenstr.sprintf( "%d", siter.Site() );
	    } else {
		sitenstr.sprintf( ", %d", siter.Site() );
	    }
	    site_str += sitenstr;
	}
    }
    
    // Allocate the input string section
    const char *in_str = ExprStackFrame::GetInputString();
    EV_String input;
    int is_len = -1;

    // Get the length of the string if we need it
    // (i.e. we have an offset)
    if( offset >= 0 ) {
	is_len = strlen( in_str );
    }

    // If we have an offset, show the context
    if( offset >= 0 && offset < is_len ) {

	// Lead in
	input.sprintf( " (Offset %d):\n\n  ", offset );

	// Get the position in the string
	int is_err = offset;
       
	if( is_len <= ERR_CONTEXT_LEN ) {
    
	    // String is shorter than context, copy it all
	    input.concat( in_str );
	
	} else if( is_err >= (is_len - (ERR_CONTEXT_LEN - 3)) ) {
	    
	    // The error point is in the tail end of the string, preappend an elipses and copy the rest
	    input.concat( "..." );
	    input.concat( in_str + (is_len - (ERR_CONTEXT_LEN - 3)) );
	    is_err -= (is_len - ERR_CONTEXT_LEN);
	
	} else if( is_err <= (ERR_CONTEXT_LEN / 2) ) {
    
	    // The error point is below half of the context, postappend an elipses
	    input.concat( in_str, ERR_CONTEXT_LEN - 3 );
	    input.concat( "..." );
    
	} else {
    
	    // The error is in the middle, put elipses on both sides
	    input.concat( "..." );
	    input.concat( in_str + (is_err - ((ERR_CONTEXT_LEN - 6)/2) ), ERR_CONTEXT_LEN - 6 );
	    input.concat( "..." );
	    is_err -= (is_err - (ERR_CONTEXT_LEN/2) );
	}
    
	// Generate the error point
	char errpt[ERR_CONTEXT_LEN+1];
	memset( errpt, ' ', sizeof(errpt) );
	errpt[ERR_CONTEXT_LEN] = '\0';
	errpt[ is_err ] = '^';
    
	input.concat( "\n  " );
	input.concat( errpt );
    } else {
	// No context so add something to indicate this
	input = "";
    }

    // Format the whole error
    // diana, 3/2009 - I have new errors for unsigned where I am not passing in a
    // context, and that was printing out "Error encountered parsing to" with nothing 
    // after it. Updated this so if there is no context it says "while parsing"...
    if (input.isEmpty())
      irval.sprintf( "Error encountered%s while %s:\n%s",
                     site_str.getSafeString(),
                     ExprStackFrame::IsEvaluateContext() ? "evaluating" : "parsing",
                     ErrorString() );
    else
      irval.sprintf( "Error encountered%s %s to%s\n%s",
                     site_str.getSafeString(),
                     ExprStackFrame::IsEvaluateContext() ? "evaluating" : "parsing",
                     input.getSafeString(), ErrorString() );

    // Append the return value to the string
    rval += irval;
}

//--------------------------------------------------------------
//Following 3 functions are introduced for ART test use 
//---------------------------------------------------------------

const char *err_tag_buff[10];
static int art_error_count = 0;

void StoreErrorTag(const char *err_tag)
{
   
	if(art_error_count >= 9) art_error_count = 0 ;
	if(err_tag ) {
	    err_tag_buff[art_error_count] = err_tag ;
	    art_error_count++;
	}
    
}

const char *GetErrorTag(int number) 
{
    return EV_NS(err_tag_buff[number]);
    
}

void ResetErrorTagBuff()
{
    for(int i = 0 ; i < 10 ;i++) err_tag_buff[i] = NULL;
    art_error_count = 0;
}

// ---------------------------------------------------------------------------
// Functions to hookup to Expr Class for customer use
// ---------------------------------------------------------------------------
static void internal_AddError( const char* filename , int lineno, Severity severity,int/*isParseErr*/, int offset, const char *err_tag, va_list &args ) {

    // Local variables
    EV_String err_fmt, err_body;

    // Look up the error (returned in err_fmt)
    if( tr_error_lookup( EV_String(err_tag), err_fmt ) ) {
        // Build the final error
        err_body.vsprintf( err_fmt, args );
    } else {
        // Failed to lookup, use the resulting tag as a format string
        err_body.vsprintf( err_tag, args );
    }
    StoreErrorTag(err_tag);
    // If we're not valid, send a standard error
    if( !ExprStackFrame::IsValid() ) {
        ErrorMgmt mgmt("Expression error in unknown scope");

	ErrorMgmt::store( "(Site: %d, Offset: %d)\n\n%s",
		     ExprStackFrame::GetCurrentSite(), offset, err_body.getSafeString() );
	ErrorMgmt::inc();
	return;
    }
    
	// Create and error object
	ExprError error( (ExprErrorHandle)(err_tag), offset, err_body ); 

	// Add or merge the error object
	ExprStackFrame::AddError(filename, lineno, severity, error );

}

// Add an evaluation error to the current expression stack frame
void Expr::
EvalError( const char* filename , int lineno, Severity severity, const char *err_tag, ... ) {

    // Inform the parse engine there were errors (mirrors behavior of Bob
    // Van Tuyll's changes... I don't think we need this, but I don't have
    // the time to look into it.
    tr_parse_errors++;
    
    // Initialize the vararg list
    va_list args;
    va_start( args, err_tag );

    const RpnNode *rpn = ExprStackFrame::GetCurrentRpn();
    
    // Build the final error
    internal_AddError(filename, lineno, severity,0, ( rpn ? rpn->GetInputOffset() : -1 ), err_tag, args );
		       
    // Terminate the vararg list
    va_end( args );
}

// Add a parse error to the current expression stack frame
void Expr::
ParseError( const char* filename , int lineno, Severity severity,const token_type* tok, const char *err_tag, va_list &args ) {
    
    // Inform the parse engine there were errors
    tr_parse_errors++;    

    // Get the offset
    int off = tok ? tok->lexTkn - tr_input_string : -1;

    // Build the final error
    internal_AddError(filename, lineno, severity, 1, off, err_tag, args );
}


// Add a parse error to the current expression stack frame
void Expr::
ParseError( const char* filename , int lineno, Severity severity,const token_type* tok, const char *err_tag, ... ) {
    
    // Inform the parse engine there were errors
    tr_parse_errors++;

    // Add to the parse error counter
    //if( ExprStackFrame::IncShownParseErrors() > 0 )
    //    return;

    // Initialize the vararg list
    va_list args;
    va_start( args, err_tag );

    // Get the offset
    int off = tok ? tok->lexTkn - tr_input_string : -1;

    // Build the final error
    internal_AddError(filename, lineno, severity,1, off, err_tag, args );
		       
    // Terminate the vararg list
    va_end( args );
}

// The suspend and resume member functions are here because they will not compile in 
// ErrorMgmt module (expr.hxx is not allowed there).
void Expr::
SuspendErrorReports() {
    ErrorMgmt::off();
}

void Expr::
ResumeErrorReports() {
    ErrorMgmt::on();
}
