/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: expr_dependents.cxx

        Created: Don Organ  December  13, 1989

	Purpose: Handle the inter-expression dependencies. Each expression
		contains a dependents member. This member is a list of
		pointers to other expressions that are dependent upon this
		expression. A expression is dependent on another if it uses
		the others value. If A=1 and B=A, the B is dependent on A.
		The expressions and their dependents list together form a
		directed graph. When an expression is changed, it must
		notify all of its dependents (who recursively notify their
		dependents). The dependents (and their dependents) are know
		as descendents.

        History:
        
        3/10/04   rrvt    Errors are reported in a new way.

 ***************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <token_type.h>
#include <rpn_list.hxx>
#include "EVO_SpecCompat.hxx"
#include "ZipperTable.hxx"
#include "symtab.hxx"

/*-------------------------------------------
        Expr::DoTheMark()
  -------------------------------------------*/
void Expr::
DoTheMark (ExprStatusType status_flag, boolean mark)
const
{
	if (mark) {		       /* Mark */
	    /* Need to mark this expression, then recursively mark all of its dependents. */
	    if ((status & status_flag) != status_flag) {	/* If not all bits are already set.
								   (don't need to do this if all
								   bits are already set - this test
								   prevents infinite loops) */

		if ((!(status & MULTI_VALUED))
		    && (status_flag & MULTI_VALUED))
		    // Indicates that the state of the expression is changing
		    // from single valued to multi valued, so do the work for
                    // the conversion to make sure that the state of the
                    // expression matches the MULTI_VALUED flag.
		{
                    Expr* This = (Expr*)this;
                    This->DoTheMultiConversion();
		}
                if ((GetProcessType() == EXPR_PROC_UI)
                    && ((status_flag & (NEEDS_EVAL | NEEDS_PARSE)) != 0)
                    && (GetBaseSymbol() != NULL))
                {
                    // Notify UIPC and legacy tools
                    const_cast<Expr*>(this)->NotifyBaseSymbolOfExprChange(EVO_Status::ChangedExpr);
                }
                
		SetStatusFlag (status_flag);	/* Mark this expression (must be before we walk
						   dependents to prevent infinite loops) */
		mark_count++;
		MarkDependents (status_flag);
	    }
	}
	else {			       /* Unmark */
	    if ((status & status_flag) != 0) {	/* if any of the bits are not reset.  (don't do
						   this if they are all reset) */
		ResetStatusFlag (status_flag);
		UnmarkDependents (status_flag);
	    }
	}
}				       /* DoTheMark() */

/*-------------------------------------------
        Expr::WalkDependents()
  -------------------------------------------*/
 /* Notify all descendents. NOTE: This routine will be executed often at run-time - it must be as
    fast as possible! */
void Expr::
WalkDependents (ExprStatusType status_flag, boolean mark)
const
{
    mark_nesting++;

    // Walk through the dependents list.
    int dependents_size = dependents.GetSize ();// put here as loop invariant
    for (int dependents_index = 0; dependents_index < dependents_size; dependents_index++) {
	Expr *ep = dependents[dependents_index].dref ();
	if (ep) {
	    if (!ep -> IsStatusFlagSet (ExprStatusType (JAMMED)))
		// Special case if Jammed, don't propogate this on through. A
                // Jammed expression acts as a constant and essentially cuts off
                // its ancestors from the rest of the directed graph. 
            {
                if ((GetProcessType() == EXPR_PROC_UI)
                    && ((status_flag & (NEEDS_EVAL | NEEDS_PARSE)) != 0))
                {
                    WNQueue SetupNotify (__FILE__, __LINE__);
                    ep->DoTheMark (status_flag, mark);
                    // This needs to be scoped so that the notification queing
                    // works properly. If NEEDS_EVAL or NEEDS_PARSE is being
                    // set, then we're going to tell the visible tools to update
                    // their display.
                }
                else
                    ep->DoTheMark (status_flag, mark);
                    
            }
	}
    }
    mark_nesting--;
};				       /* Expr WalkDependents */


/*-------------------------------------------
        Expr::DoTheMarkNeedsEval()
  -------------------------------------------*/
// SPR 145561 - add special versions for setting NEEDS_EVAL
void Expr::DoTheMarkNeedsEval(ev_SiteNumber sn, bool doDependents)
{
  // Check the needs eval status because we want to stop traversing if it is already set
  // For multi-values the NEEDS_EVAL status flag will be set for the 1st site this is
  // called for so it also has a site specific needs eval indicator.
  //
  // SPR147171 -- added logic so that the per-site flag is checked and dependents are
  // traversed whenever it is not in its needs eval state, even if the expr
  // NEEDS_EVAL is already true. 
  bool needsEval = IsStatusFlagSet(NEEDS_EVAL);
  bool multiNeedsEval = false;
  if (IsStatusFlagSet(MULTI_VALUED)) {
    if (sn == ev_AllSites)
      // SPR150063
      // When sn is ev_AllSites, ev_SiteExprValues::NeedsEval will return true if any
      // site needs eval and then we will not call SetNeedsEval below.
      // But in this context, we want to call SetNeedsEval if any site does not need eval
      multiNeedsEval = multi_values.AllSitesNeedEval();
    else
      multiNeedsEval = multi_values.NeedsEval(sn);
  }

  if (!needsEval  ||  (IsStatusFlagSet(MULTI_VALUED) && !multiNeedsEval)) {
    if (doDependents && GetProcessType() == EXPR_PROC_UI  &&  GetBaseSymbol() != NULL)
        // Notify UIPC and legacy tools
        const_cast<Expr*>(this)->NotifyBaseSymbolOfExprChange(EVO_Status::ChangedExpr);
      //QueueEvent ();
                
    SetStatusFlag(NEEDS_EVAL);	// Mark this expression
    if (IsStatusFlagSet(MULTI_VALUED))
      multi_values.SetNeedsEval(sn);

    if (doDependents) {
      mark_count++;
      MarkDependentsNeedsEval(sn);
    }
  }
}


/*-------------------------------------------
        Expr::WalkDependentsNeedsEval()
  -------------------------------------------*/
// SPR 145561 - add special version for setting NEEDS_EVAL
void Expr::WalkDependentsNeedsEval(ev_SiteNumber sn)
{
  mark_nesting++;

  // Walk throught the dependent list from the end because dependents are put
  // at the end of the list from something Bill Brune changed years ago.
  int dependents_size = dependents.GetSize ();
  for (int dep_index = dependents_size - 1; dep_index >= 0; dep_index--) {
    Expr *ep = dependents[dep_index].dref ();
    if (ep) {
      if (!ep -> IsStatusFlagSet (ExprStatusType (JAMMED)))
        // Special case if Jammed, don't propogate this on through. A
        // Jammed expression acts as a constant and essentially cuts off
        // its ancestors from the rest of the directed graph. 
        {
          if (GetProcessType() == EXPR_PROC_UI) {
            WNQueue SetupNotify (__FILE__, __LINE__);
            ep->DoTheMarkNeedsEval(sn);
          }
          else
            ep->DoTheMarkNeedsEval(sn);
        }
    }
  }
  mark_nesting--;
}


/*-------------------------------------------
        Expr::AddDependent()
  -------------------------------------------*/
void Expr::
AddDependent (const Expr & depend) const
{
    Expr *non_const_this = (Expr*) this;
    ExprPtr dependent = depend;
    

    // new implementation...
    // LTXun24942

    int depSize = dependents.GetSize();
    ExprPtr *depArr = dependents.GetArray();
    int i = 0;
    int dep = *((int *)&dependent);

    // does it already exist in the dependents list?
    int mark_spot = depSize;
    for( i = 0; i < depSize; i++ )
    {
	    int val = *((int *)&(depArr[i]));
	    // compare int values
	    if( !val ) mark_spot = i;
	    if( val == dep ) return;
	    
    }
    non_const_this->dependents[mark_spot] = dependent;
    
};



/*-------------------------------------------
        Expr::RemoveDependent()
  -------------------------------------------*/
void Expr::
RemoveDependent (const Expr & depend) const
{
    Expr *non_const_this = (Expr*) this;
    int length = dependents.GetSize ();

    ExprPtr temp = depend;
    if (temp.dref () != NULL)
    {
    	int old_slot = dependents.FindPtr (temp);
    	if (old_slot >= 0)
	    non_const_this->dependents[old_slot].SetNull();
    }
    //non_const_this->dependents.Compress ();
    // Leave the list as short as possible - to make it faster for
    // MarkDependents() at run-time. This routine (RemoveDependent()) is
    // executed only at User Interface time. -Not true -called from UserExprParsed()
    // at load time -BB
};




/*-------------------------------------------
        Expr::UpdateDependents()
  -------------------------------------------*/
void Expr::
UpdateDependents (ev_SiteNumber sn)  //diana, 9/2012, SPR141649 - added site argument
const
{
	// 040127 - EvB - This update was to force UpdateDependents to recurse at least
	//                one level in and to always evaluate at very least the top level
	//                object if needed.  Any underlying objects will not evaluate/recurse
	//                if they are already parsed and evaluated, or are volatile in any
	//                manner.

	// See is we need to evaluate this expression, and therefore wether or not
	// we need to evaluate its dependents.
	if( NeedsEval(sn) ) {
		
		// Evaluate the expression
		Evaluate (sn);
	}

	// Get the dependent list size
	int dependent_size = dependents.GetSize();

	// Iterate over the dependents
	for (int ii = 0; ii < dependent_size; ii++) {

		// Get the dependent expression's pointer
		Expr* ep = dependents[ii].dref();

		// If the pointer is non-NULL, recurse into it
		if( ep != NULL )
			ep->internal_UpdateDependents (sn);
	}
}

void Expr::
internal_UpdateDependents (ev_SiteNumber sn)
const                              //diana, 9/2012, SPR141649 - added site argument
{
	// See is we need to evaluate this expression, and therefore wether or not
	// we need to evaluate its dependents.
	if( NeedsEvalForUpdate(sn) ) {
		
		// Evaluate the expression
		Evaluate (sn);

		// Get the dependent list size
		int dependent_size = dependents.GetSize();

		// Iterate over the dependents
		for (int ii = 0; ii < dependent_size; ii++) {

			// Get the dependent expression's pointer
			Expr* ep = dependents[ii].dref();
	
			// If the pointer is non-NULL, recurse into it
			if( ep != NULL )
				ep->UpdateDependents (sn);
		}
	}
}




/*-------------------------------------------
        Expr::MarkAncestors()
  -------------------------------------------*/
void Expr::
MarkAncestors (ExprStatusType flag)
const
{
    if (IsStatusFlagSet (flag))
	return;
    SetStatusFlag (flag);
    mark_count++;

    RpnNode *rpn_list = rpnList.GetListPtr();
    if (rpn_list != NULL) {
	/* Walk through the rpn list, recurse for each symbol referenced. */
	for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++) {
	    if (rpn_list[ii].IsExprRef()) {
		Expr *ee = rpn_list[ii].GetExprPtr();

		if ((ee != NULL) && !(ee -> IsStatusFlagSet (JAMMED)))
		    ee -> MarkAncestors (flag);
	    }
	}			       /* for ii */
    }				       /* if ( rpn_list != NULL ) */
};				       /* MarkAncestors */


/*-------------------------------------------
        Expr::UnmarkAncestors()
  -------------------------------------------*/
void Expr::
UnmarkAncestors (ExprStatusType flag)
const
{
    RpnNode *rpn_list = rpnList.GetListPtr();

    ResetStatusFlag (flag);

    if (rpn_list != NULL) {
	/* Walk through the rpn list, recurse for each symbol referenced. */
	for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++) {
	    if (rpn_list[ii].IsExprRef()) {
		Expr *ee = rpn_list[ii].GetExprPtr();

		if ((ee != NULL) && !(ee -> IsStatusFlagSet (JAMMED)))
		    ee -> UnmarkAncestors (flag);
	    }
	}			       /* for ii */
    }				       /* if ( rpn_list != NULL ) */
};				       /* UnmarkAncestors */


void Expr::
MarkParentChange( const EVO_Status& status_flags ) {

	// 040126 - EvB - Originally this was one function.  For the sake of speed it was broken
	//                into two versions.  One which handles 'ChangedExprEquation' which cannot
	//                use the NEEDS_EVAL flag because its dependants have already been marked
	//                with them before parse (we're being called just after parse.)  This
	//                version uses CYCLE_MARK instead, and therefore needs to make another
	//                pass to clear the flag.  The other version gates on NEEDS_EVAL and
	//                therefore doesn't need to clean up.

	// If this involves the ChangedExprEquation flag, then call the specific version
	// for it.  This version ignores NEEDS_EVAL so that it reaches all of the objects
	// (and therfore makes the dirty systems work right.)  It uses CYCLE_CHECK to avoid
	// calling things multiple times.
	if ( status_flags.IsChangeBitSet(EVO_Status::ChangedExprEquation) ) {
		internal_MarkParentChangeEQ( status_flags );
		internal_CycleClear();

	// Otherwise, call the generalized version which listens to NEEDS_EVAL
	} else {
		internal_MarkParentChange( status_flags );
	}
}

void Expr::
internal_MarkParentChangeEQ( const EVO_Status& status_flags ) {

	// If there is a parent object, set the expression change for the status
	// we were given if we need instant update and we weren't jammed.
	if( (GetProcessType() == EXPR_PROC_UI) && (IsStatusFlagSet(JAMMED) == FALSE) ) {
    NotifyBaseSymbolOfExprChange(status_flags);
	}

	// Set both NEEDS_EVAL and CYCLE_MARK.  NEEDS_EVAL notifies the expression dirty
	// system, CYCLE_MARK we use to prevent duplication of efforts
	SetStatusFlag( ExprStatusType(NEEDS_EVAL | CYCLE_MARK) );
	mark_count++;

	// Get the size of our dependent list
	int dependents_size = dependents.GetSize ();

	// Walk out dependents and recurse where we need to
	for (int dependents_index = 0; dependents_index < dependents_size; dependents_index++) {

		// Get the dependent's pointer
		Expr *ep = dependents[dependents_index].dref ();

		// If it's a good pointer and CYCLE_MARK isn't set, recurse into it
		if( ep != NULL && !ep->IsStatusFlagSet(CYCLE_MARK) ) 
			ep->internal_MarkParentChangeEQ (status_flags );
	}
}

void Expr::
internal_MarkParentChange( const EVO_Status& status_flags ) {

	// If we already need evaluation, we don't need to bother traversing further
	// into our dependents.
	if( !IsStatusFlagSet(NEEDS_EVAL) ) {

		// If there is a parent object, set the expression change for the status
		// we were given if we need instant update and we weren't jammed.
		if( (GetProcessType() == EXPR_PROC_UI) && (IsStatusFlagSet(JAMMED) == FALSE) ) {
      NotifyBaseSymbolOfExprChange(status_flags);
		}
		
		// Set the NEEDS_EVAL flag to notify the dirty system and so we don't go down
		// this leg again.
		SetStatusFlag(NEEDS_EVAL);
		mark_count++;

		// Get the size of our dependent list
		int dependents_size = dependents.GetSize ();

		// Walk out dependents and recurse where we need to
		for (int dependents_index = 0; dependents_index < dependents_size; dependents_index++) {

			// Get the dependent's pointer
			Expr *ep = dependents[dependents_index].dref ();

			// If we have a non-NULL dependent, recurse into it
			if( ep != NULL )
				ep->internal_MarkParentChange(status_flags);
		}
	}
}

void Expr::MarkParentChangedEquation(const char *old_string)
{
  const char *new_string = GetString();
  if ((old_string == NULL  &&  new_string != NULL) ||
      (old_string != NULL  &&  new_string == NULL) ||
      (old_string != NULL && new_string != NULL &&
       strcmp(old_string,new_string) != 0)) {

    ParseTransactionCount = ev_ExprAssignTransactionCount();
    
    // TM SPR163482
    // The following is required to mark a multi-valued expression dirty if the first site has not changed value but others have
    // This indicates to the dirty system the entire string must be re-evaluated since we can't trust our internal value for
    // any of the sites anymore.
    // Note this is note the ideal place for this check from a design point of view, this had the lowest performance impact
    // given the current state of the dirty system
    if (IsStatusFlagSet (MULTI_VALUED))
    {
      multi_values.StrobeTransactionCount(ev_AllSites);
      if (Expr::GetProcessType() == EXPR_PROC_EXEC)
          MarkDependentsNeedsEval(ev_AllSites); 	// If the input string has changed and it is a multi-valued expression, then we can assume at least one site has changed
                                                        // Evaluate only executes on the first site and updates the dirty system through SetInternalValue. If that first site's
                                                        // value is not changing, all the dependents do not get updated and the changed site value is not realized. This is not
                                                        // needed in Eager mode as this is always done. Fixing this in Evaluate can significantly impact performance and it has
                                                        // no idea that the input string was changed.
    }

    if (GetProcessType() == EXPR_PROC_UI)
    {
      WNQueue SetupNotify (__FILE__, __LINE__);
      MarkParentChange(EVO_Status::ChangedExprEquation);
    }
    else
      MarkParentChange(EVO_Status::ChangedExprEquation);
  }
}

/*-------------------------------------------
        Expr::MarkAssignedBy()
  -------------------------------------------*/
void Expr::
MarkAssignedBy (ExprStatusType flag)
const
{
    for (int ii = 0; ii < assigned_by.GetSize (); ii++) {
	Expr *ep = assigned_by[ii].dref ();
	if (ep != NULL)
	  {
	    if (GetProcessType() == EXPR_PROC_UI)
	      {
		WNQueue SetupNotify (__FILE__, __LINE__);
		ep -> DoTheMark (flag, (boolean)TRUE);
	      }
	    else
	      ep -> DoTheMark (flag, (boolean)TRUE);
	  }
    }				       /* for */

};				       /* MarkAssignedBy() */

/*-------------------------------------------
        Expr::AddAssignedBy()
  -------------------------------------------*/
void Expr::
AddAssignedBy (const Expr & other)
const
{
    Expr *non_const_this = (Expr*) this;
    ExprPtr temp(other);

    // Set this expression as output expression.
    // The rule is every assigned expression is output expression but converse is not true
    //    if (!IsStatusFlagSet(OUTPUT_EXPR))
    //    {
    //	tr_error_handler (EVERROR, EXPR, TR, "EXPR_ASSIGNED_BY_NOT_OUTPUT_EXPR",
    //			  0, __FILE__, __LINE__, EV_NS(GetName()), EV_NS(other.GetName()));
    //	return;
    //    }

    /* Make sure other doesn't end up in the list more than once */
    int length = assigned_by.GetSize ();

    int ii = 0;
    for (ii = 0; ii < length; ii++)
	if (assigned_by[ii] == temp)
	    non_const_this->assigned_by[ii].SetNull();

    for (ii = 0; !assigned_by[ii].IsNull(); ii++)	/* Find an empty slot (assigned_by will
							   resize if necessary) */
       if(( ii >= 100000 ) && (( ii % 1000 ) == 0 )) // used to be tr_assert, but
          // we should just give them the warning ERT99409
          tr_error_handler( CONTINUE, EXPR, TR, "EXPR_ASSIGNEDBY_EXCEED_LIMIT",
                            0, __FILE__, __LINE__, EV_NS( GetName() ), ii,
                            EV_NS( other.GetName() ));
    non_const_this->assigned_by[ii] = temp;	       /* Convert to ExprPtr and put into the list */

    /* HELP - silent error if other is not a pointer into shared memory */
};				       /* AddAssignedBy() */



/*-------------------------------------------
        Expr::RemoveAssignedBy()
  -------------------------------------------*/
void Expr::
RemoveAssignedBy (const Expr & other)
const
{
    Expr *non_const_this = (Expr*) this;

    int length = assigned_by.GetSize ();

    ExprPtr temp(other);

    if (!temp.IsNull()) {
	for (int ii = 0; ii < length; ii++)	/* Find it in the list */
	    if (assigned_by[ii] == temp) {
		non_const_this->assigned_by[ii].SetNull(); 
		break;
	    }
    }
};				       /* RemoveAssignedBy() */

/*-------------------------------------------
        Expr::CycleCheck()
  -------------------------------------------*/
boolean Expr::
CycleCheck ()
const
{
	// 040122 - EvB - I changed this from a depth first traversal (which marked and unmarked in
	//                one pass) in favor of a two pass function.  The reason behind it is that,
	//                in complex programs, any time a dependant could be reached through more than
	//                one path, it would check it and all its dependants again.  In the cases of
	//                expressions that are used by everything, this could be 10-50 times (depending
	//                on what tester architecture was consuming it, etc...)  This makes for a little
	//                bit more overhead on small cases, but should vastly improve speed in larger
	//                test programs.


	// Do the cycle check for this expression and the clear the marks
	boolean return_value = internal_CycleCheck( this );
	internal_CycleClear();

	return return_value;
}

boolean Expr::
internal_CycleCheck ( const Expr *ptr )
const
{
	boolean return_value = FALSE;

	// Increment the mark count
	mark_count++;

	// Set our cycle mark internally
	SetStatusFlag( CYCLE_MARK );

	// Get the size of the dependant list
	int dependentsSize = dependents.GetSize();

	// Walk the dependants and mark them too
	for ( int ii = 0; ii < dependentsSize && return_value == FALSE; ii++ ) {

		// Get the pointer to the dependant
		Expr* eptr = dependents[ii].dref ();

		// If the pointer isn't NULL, recurse
		if (eptr != NULL) {

			// If we found the starting expression, throw an error and back out
			if ( eptr == ptr ) {
				tr_cycle_error(__FILE__, __LINE__, ERR_EVERROR);
				return_value = TRUE;

			// If we didn't hit a cycle mark, recurse... otherwise it's been checked already
			} else if ( !eptr->IsStatusFlagSet( CYCLE_MARK ) ) {

				// Call recursively
				return_value = eptr->internal_CycleCheck( ptr );
			}
		}
	}

	return return_value;
}

void Expr::
internal_CycleClear()
const
{
	// Clear the cycle check flag before recursing.  This needs to be done in this order
	// to prevent Specs/Parameters from getting in an endless loop because they artificially
	// create a cyclic dependancy.
	ResetStatusFlag( CYCLE_MARK );

	// Get the size of the dependant list
	int dependentsSize = dependents.GetSize();

	// Walk the dependants and mark them too
	for ( int ii = 0; ii < dependentsSize; ii++ ) {

		// Get the pointer to the dependant
		Expr* eptr = dependents[ii].dref ();

		// If the pointer isn't NULL, recurse
		if (eptr != NULL) {

			// If we hit a cycle mark, recurse... otherwise it's been cleared already
			if ( eptr->IsStatusFlagSet(CYCLE_MARK) ) {

				// Call recursively
				eptr->internal_CycleClear();
			}
		}
	}
}


void Expr::PropagateDisplayFormatToDependents(bool formatValueChanged)
{
  int dependentsSize = dependents.GetSize();
  for (int ii = 0; ii < dependentsSize; ii++) {
    Expr* dependent = dependents[ii].dref ();

    // propagate the format only if the dependent is propagatable
    // that means it is a reference to a single named expression
    if (dependent != NULL  && dependent->display_format.IsPropagatable()) {

      // propagate the format if it has changed or if it hasn't already been
      // propagated into this dependent
      if (formatValueChanged  ||  !dependent->display_format.IsPropagated()) {
        dependent->display_format.PropagateFormat(display_format);
        dependent->PropagateDisplayFormatToDependents(formatValueChanged);
      }

    }

  }
}


void Expr::ClearPropagatedDisplayFormat()
{
  int dependentsSize = dependents.GetSize();
  for (int ii = 0; ii < dependentsSize; ii++) {
    Expr* dependent = dependents[ii].dref ();

    if (dependent != NULL  &&  dependent->display_format.IsPropagated()) {
      dependent->display_format.ClearPropagatedFormat(false);
      dependent->ClearPropagatedDisplayFormat();
    }
  }
}
