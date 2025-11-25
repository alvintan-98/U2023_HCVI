#ifndef EXPR_ERROR_HXX
#define EXPR_ERROR_HXX

//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
// Author: Eric von Bayer
//
// Module: expr_error.hxx
//
// Created: Sept 23, 2002
//
// Description:
//   This interface is for tracking and accumulating expression errors in a meaningful
//   manner.
//
// History:
//   diana 5/2004  This is now the combination of two files from Bob Van Tuyl's work
//                 for spr82607. His exprEvalError.hxx replaced the classes that Eric
//                 wrote that were originally in this file, and all the error related
//                 declarations from token_type.h were moved here. I decided to put
//                 them back together.
//


/*************************************************************************************
 *
 *  This first part of the file was Bob Van Tuyl's exprEvalError.hxx
 *  These are the classes that were based on the work that Eric did
 *
 */

#include <pointer_base.hxx>
#include <Multisite.hxx>
#include <stdarg.h>

// Forward References

class Expr;
class RpnNode;
class ExprErrorNode;
class token_type;
class ExprError;

// Class for tracking the Expression stack frame (I.e. what is currently being evaluated).
// NOTE: This is done as a class to avoid accidental mismatch of push/pop
class ExprStackFrame {

    friend class Expr;               // To allow abort to be manipulated
    friend class expression_stack;   //     ditto

    private:
        // Global stack that points to individual stack frames
        static PointerStack<ExprStackFrame> expr_stack_frames;
        static ExprStackFrame *             cur_node;

        // Internal data for dealing with the stack frame
        const Expr *                        expr_ptr;
        const RpnNode *                     origin_rpn_ptr;
        const RpnNode * const*              rpn_ptr;
        const token_type *                  token_ptr;
        const ev_SiteNumber *               site_ptr;
        bool                                abort_eval;
        EV_String *                         input_str;
        PointerKeeper<ExprErrorNode> *      errors;
        int                                 num_shown_parse_errors;
        ev_SiteInfo                         site_error_map;   //added to keep track for multiple errors for same expresssion
        
    private:
        // Private to throw compile time errors if misused
        ExprStackFrame();

        // Add an error to this expression stack frame
        void internal_AddError(const char* filename, int lineno,  Severity severity,const ExprError &error );

        // Flush the errors from the expression stack (to the error tool)
        void internal_FlushErrors(void);

	// Reset things for another pass through evaluate
	static void ResetEvalStatus(void);
        void  SetSiteErrorFlag();
        bool  IsSiteErrorFlagSet();
        void  ResetSiteErrorFlags();
    
    public:
        // Push another expression onto the stack
        ExprStackFrame( const Expr *expr_ptrrm );

        // Push another expression onto the stack
        ExprStackFrame( const Expr *expr_ptr, const RpnNode * const * rpn_storage,
                        const ev_SiteNumber &site_storage );

        // Pop that expression off
        ~ExprStackFrame();

        // Return the current stack frame
        static const Expr *GetCurrentExpr() {
            return cur_node ? cur_node->expr_ptr : NULL;
        }

        // Add an error to the current expression stack frame
        static void AddError(const char* filename,int lineno,  Severity severity ,ExprError const &error ) {
            if( cur_node ) cur_node->internal_AddError(filename, lineno, severity, error ); 
        }

        // Return the current rpn from the stack frame
        static const RpnNode *GetCurrentRpn() {
            return ( cur_node && cur_node->rpn_ptr ) ? *(cur_node->rpn_ptr) : NULL;
        }
  
          // Return the current site number from the stack frame
        static const ev_SiteNumber GetCurrentSite() {
            return ( cur_node && cur_node->site_ptr ) ? *(cur_node->site_ptr) : ev_AllSites;
        }

        // Return a status of wether there are any errors
        static bool PendingErrors(void) {
            return cur_node ? ( cur_node->errors != NULL ) : false; 
        }

	// Send all of the expression errors and clear them out
        static void FlushErrors(void) {
            if( cur_node ) cur_node->internal_FlushErrors(); 
        }

	// Test for a valid scope
	static bool IsValid(void) { return cur_node != NULL; }

	// Test to see if we should abort evaluate (if there's no current
        // node there's a big problem, report back that we should abort)
	static bool StatusAbortEval(void) {
            return cur_node ? cur_node->abort_eval : true;
        }

	// Set the flag to abort evaluation
	static void AbortEval(void) {
            if( cur_node ) cur_node->abort_eval = true;
        }

	// Set the flag to abort evaluation
	static void UnAbortEval(void) {
	    if( cur_node ) cur_node->abort_eval = false;
	}

	// Find out if this evaluation or parse
	static bool IsEvaluateContext(void) {
            return ( cur_node && cur_node->rpn_ptr != NULL && cur_node->site_ptr != NULL );
        }

	// Get the input string
	static const char* GetInputString(void);
};

#endif /* EXPR_ERROR_HXX */
