//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Don V. Organ
// Module: Expr.cxx
// Created: May 22, 1989
// Description:
//
// HISTORY:   DATE   AUTHOR  DESCRIPTION
//          10-20-00   duan  Added EV_NS in tr_error_handler
//          07-15-98   JT    Modify ValueFormat() to return expression in format
//                           PIN1+PIN2+...+PINn if pgid given is pin group con-
//                           taining PIN1, PIN2, ..., PINn
//          01-05-99   RT    In the copy constructor with base_ptr as part of
//                           the argument, the SetBaseSymbol() should be called
//                           after the CopyConstructorBase(...) since the
//                           CopyConstructorBase() calls Parse() which calls
//                           MarkParentChange().  And MarkParentChange() will
//                           call the virtual function of base_ptr.  The
//                           construction of all the member data of the base_ptr
//                           may not yet done which leads to crash.
//          05-19-99   RT    When requesting a value format for the EXPR_STRING,
//                           the buffer of fixed size is not appropriate.  It
//                           should just return the string.
//
//          3/10/04    rrvt  The class token_type has been changed to better serve error 
//                           messages.  Some of the changes made in this file are in 
//                           response to the changes in token_type.  Error message calls
//                           have been replaced.  Parse has a new argument.

#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include <cinttypes> //32_to_64_porting
#include <token_type.h>
#include <math.h>
#include <rpn_list.hxx>
#include <TestProg.hxx>
#include <func_table.hxx>
#include <UFMid_internal.hxx>
#include <ErrorMgmt.hxx>
#include <UTL_ExprContextID.h>
#include "UTLErrorHandlerSA.hxx"
#include "EventsAPI.h"
#include "include/PrivacyEnum.h"
#include "UTL_UTest.h"
#include "UTL_LimitTable.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

namespace {
    // Unisonif used to be a separate process with the type EXPR_PROC_UI and
    // now it's a thread in utlrt which sets the type to EXPR_PROC_EXEC.
    // This is to treat unisonif as EXPR_PROC_UI.
    ExprProcessType process_type          = EXPR_PROC_UI;
    ExprProcessType process_type_unisonif = EXPR_PROC_UI;
    pthread_t       unisonifTid           = 0;
}

extern int ev_i_am_object_mgr;
int Expr::FinalPhase = 0;

// Determine which phase this is being run in. (Either in the tools or in
// ev_exec. Is an error if not compiled in one or the other). Use this in if
// statements (simpler the # ifdefs). Rely on the compiler to do constant
// folding to optimize out the if statement.  

#if PHASE_EV_LIB
#define CHECK_SHM_SEMAPHORE DEBUG_SHM_SEM_CHECK
// Verifies that the shared memory semaphore is held.
#else
#define CHECK_SHM_SEMAPHORE 
// Verifies that the shared memory semaphore is held. Replace with an empty
// macro (will be faster) once we see there are no problems. 11-07-95 .MED. Made
// EXEC macro a NOP. 
#endif

const ExprValueType EXPR_VALUE_NO_FLOAT(TR_NO_FLOAT);

inline const char *
Submit (const char *string)
{
   return EV_Buffer::Submit (string);
}

const char *Expr::
id () const
{
   char buffer[200];
   sprintf (buffer, "<%p %s>", this, EV_NS(to_cmd_line ()));
   return Submit (buffer);
}

Expr::
~Expr ()
{
   CHECK_SHM_SEMAPHORE;
   if (ev_i_am_object_mgr )  
       RemoveFromList((const Expr*)this);
    
   MarkDependents (ExprStatusType (NEEDS_PARSE | UNRESOLVED));
   // Tell dependents they will need to reparse
   
   MarkAssignedBy (NEEDS_PARSE);

   // If this expr type is an EXPR_ARRAY, then this will remove ourself 
   // from its dependent expression list.
   UpdateArrayDependentExpression(ev_ArrayId(FALSE), ev_AllSites);

   // Must destruct the dependents list manually (C++ won't invoke the
   // destructor since this destructor sets this = 0). 
   int ii = 0;
   for (ii = 0; ii < dependents.GetSize (); ii++)
      // Find each dependent
   {
      if (dependents[ii].dref () != NULL)
      {
         Expr *ptr1 = dependents[ii].dref ();

         ptr1 -> RpnDestroy ();
         // Force dependent to remove itself as a dependent (on this and other
         // expressions). Note that External dependents will not remove
         // themselves from this list. 
         Expr *ptr2 = dependents[ii].dref ();
         // May be different from ptr1 if dependent removed itself from list
         // (and did a compress). Will be same as ptr1 if an External dependent,
         // if so, remove it manually.

         if (ptr1 == ptr2)
            dependents[ii].SetNull();
         else
            ii = -1;
         // Watch out! The RpnDestroy does a Compress() on this dependents
         // list. Therefore the resulting elements may have been pushed down
         // (i.e. the indexes don't correspond for before and after the call to
         // RpnDestory() Therefore, set the loop index to start over at the
         // beginning.
      }
   }
   dependents.Compress ();

   // Must destroy the rpn for the AssignedBy list manually 
   for (ii = 0; ii < assigned_by.GetSize (); ii++)
      // Find each dependent
   {
      if (assigned_by[ii].dref () != NULL)
      {
         Expr *ptr1 = assigned_by[ii].dref ();
         ptr1 -> RpnDestroy ();
      }
   }


   // Frees the dependents list, since all elements are SHMNULLed
//   EV_ASSERT1 (dependents.GetSize () == 0,
//               "Expr::~Expr() Dependents.GetSize()=%d (should be 0!)",
//               dependents.GetSize ());
   EV_ASSERT1( dependents.LargestDefined() == -1,
               "Expr::~Expr() Dependents.LargestDefined() = %d (should be -1!)",
               dependents.LargestDefined() );

   if (!input_str.IsNull())
      input_str.free ();
   RpnDestroy ();
   DecNumberOfExpressions ();
   BaseSymbol *base_symbol_ptr = GetBaseSymbol ();
   if (base_symbol_ptr)
      base_symbol_ptr -> GetExprTable ().Uninstall (my_expr_id);

   // UTL::Expression support - add to list of free'd Expr's
   // if this Expr is being referenced from an Expression
   if (EV_CURTP && GetExprRefPosition() > 0)
   {
        EV_CURTP->UTLFreeExpr(GetExprRefPosition());
        SetExprRefPosition(0);
   }

   ClearFixedTypes();

   // SPR142513 -- for EXPR_PIN we now keep a list of dedicated Pgids to hold all the
   // Pgids we had to allocate, one of which will be the result which, in particular,
   // we don't want to deallocating/reallocating for every parse.
   int numPgids = pgidValues.LargestDefined() + 1;
   for (int pgidIdx = 0; pgidIdx < numPgids; pgidIdx++)
     ev_PG_Deallocate(pgidValues[pgidIdx]);

   // Notify the exprContextTrackers that are dependent on me that I am going away
   // by treating it as if I have changed 
   int len = exprContextTrackers.LargestDefined() + 1;
   for (int i = 0; i < len; i++) {
     UTL_ExprContextID *ctx = exprContextTrackers[i].dref();
     if (ctx != NULL)
         ctx->RemoveExpr(this);
   }

   // NOTE: The Inheritance Manager destructor will get called and it takes care of 
   // telling the expr that I inherit from to remove me from its list and
   // disinherit anything that inherits from me.
}

Expr::
Expr (const char *str)
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     ParentLookupId (0),
     GetChangedValueTransactionCount (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;

   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   boolean result = Parse (str, PARSE_NEW);
   // initalizes rpn, result_type & input_str

   SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   IncNumberOfExpressions ();
}


Expr::
Expr (const Expr & other)
   : BaseSharedObject (),
     my_expr_id (),
     my_expr_array_id (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;

   CopyConstructorBase (other);

   IncNumberOfExpressions ();
}

Expr::
Expr (const Expr & other, const BaseSymbolPtr &base_ptr, const char *, int)
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;
   CopyConstructorBase (other);

   IncNumberOfExpressions ();
   SetBaseSymbol (base_ptr);
}

Expr::
Expr (const Expr & other,
      const BaseSymbolPtr &base_ptr,
      const SharedString * s1,
      const SharedString * s2,
      const SharedString * s3,
      const SharedString * s4,
      const SharedString * s5)
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;
   CopyConstructorBase (other);

   IncNumberOfExpressions ();
   SetBaseSymbol (base_ptr);
   BaseSymbol *base_symbol_ptr = GetBaseSymbol ();
   if (base_symbol_ptr)
   {
      my_expr_id = base_symbol_ptr -> GetExprTable ().Install (this, s1, s2, s3, s4, s5);
   }
}

Expr & Expr::
operator = (const Expr & other)
{
   CHECK_SHM_SEMAPHORE;

   CopyConstructorBase (other);

   return *this;
}


Expr::
Expr (const char *expression_string,
      const BaseSymbolPtr &base_ptr,
      const SharedString * s1,
      const SharedString * s2,
      const SharedString * s3,
      const SharedString * s4,
      const SharedString * s5)
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     ParentLookupId (0),
     GetChangedValueTransactionCount (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;

   UpdateGeneration();
   UpdateUserUnitCount();
   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   SetInternalValue (TR_NO_FLOAT, ev_AllSites);
   result_type.SetType (EXPR_NONE);

   SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   IncNumberOfExpressions ();

   SetBaseSymbol (base_ptr);
   BaseSymbol *base_symbol_ptr = GetBaseSymbol ();
   if (base_symbol_ptr)
   {
      my_expr_id = base_symbol_ptr -> GetExprTable ().Install (this, s1, s2, s3, s4, s5);
   }

   Parse (expression_string, PARSE_NEW);
   
}


// See comments in .hxx file. Use this only with the new operator.
Expr::
Expr (const BaseSymbolPtr &base_ptr,
      const SharedString * s1,
      const SharedString * s2,
      const SharedString * s3,
      const SharedString * s4,
      const SharedString * s5)
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     ParentLookupId (0),
     GetChangedValueTransactionCount (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;

   UpdateGeneration();
   UpdateUserUnitCount();
   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   SetInternalValue (TR_NO_FLOAT, ev_AllSites);
   result_type.SetType (EXPR_NONE);

   SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   IncNumberOfExpressions ();

   SetBaseSymbol (base_ptr);
   BaseSymbol *base_symbol_ptr = GetBaseSymbol ();
   if (base_symbol_ptr)
   {
      my_expr_id = base_symbol_ptr -> GetExprTable ().Install (this, s1, s2, s3, s4, s5);
   }
   /*TR_DEBUG8 (EXPR, BIT_0, 0, "Exit  Expr::Expr(base_ptr=%s,%08x,%s,%s,%s,%s,%s), %s",
              base_ptr.to_cmd_line (), base_ptr.dref (), s1 -> Id (), s2 -> Id (), s3 -> Id (), s4 -> Id (), s5 -> Id (), id ());*/
}

// See comments in .hxx file. Use this only with the new operator.
Expr::
Expr (const BaseSymbolPtr &base_ptr, const char *, int)
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     ParentLookupId (0),
     GetChangedValueTransactionCount (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;
    
   UpdateGeneration();
   UpdateUserUnitCount();
   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   SetInternalValue (TR_NO_FLOAT, ev_AllSites);
   result_type.SetType (EXPR_NONE);

   SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   IncNumberOfExpressions ();
   SetBaseSymbol (base_ptr);
}

Expr::
Expr ()
   : BaseSharedObject (),
     input_str (),
     output_ref_display_str(),
     rpnList (),
     pgidValues(BASE_SHARED_SHMINFO, -1),
     nextPgidIndex(0),
     eval_stack_size( 0 ),
     multi_values (),
     parsed_as_multi(false),
     jammed_as_multi(false),
     dependents (BASE_SHARED_SHMINFO, 16, 0),
     result_type (),
     my_parent (),
     my_expr_id (),
     my_expr_array_id (),
     jam_type (),
     persistance_index (PERSIST_NONE),
     assigned_by(BASE_SHARED_SHMINFO),
     TransactionCount (ev_ExprAssignTransactionCount ()),
     ParseTransactionCount (ev_ExprAssignTransactionCount ()),
     ParseStatusLevel (0),
     ParentLookupId (0),
     GetChangedValueTransactionCount (0),
     utl_ExprRefPosition (0),
     dependentBaseSymbols(BASE_SHARED_SHMINFO),
     fixedTypes(BASE_SHARED_SHMINFO),
     inheritanceMgr(this),
     valueIsLocal(true),
     exprContextTrackers(BASE_SHARED_SHMINFO)
{
   CHECK_SHM_SEMAPHORE;

   UpdateGeneration();
   UpdateUserUnitCount();
   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   SetInternalValue (TR_NO_FLOAT, ev_AllSites);
   result_type.SetType (EXPR_NONE);
   SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   IncNumberOfExpressions ();
}


// LTXun06994: Special Purpose Constructor
// Constructs the expression:   "skip(userExpr, patExpr)"
// as fast as possible. This means that instead of parsing we initialize all the needed
// parts of the expression manually. 
Expr::Expr(Expr &userExpr, Expr &patExpr, const BaseSymbolPtr &base_ptr,
	   const SharedString * s1, const SharedString * s2, const SharedString * s3,
	   const SharedString * s4, const SharedString * s5)
  : BaseSharedObject(),
    input_str(),
    rpnList(),
    pgidValues(BASE_SHARED_SHMINFO, -1),
    nextPgidIndex(0),
    eval_stack_size( 0 ),
    multi_values(userExpr.multi_values),
    parsed_as_multi(false),
    jammed_as_multi(false),
    dependents(BASE_SHARED_SHMINFO, 16, 0),
    result_type(),
    my_parent(),
    my_expr_id(),
    my_expr_array_id(),
    jam_type(),
    persistance_index(PERSIST_NONE),
    assigned_by(BASE_SHARED_SHMINFO),
    TransactionCount(ev_ExprAssignTransactionCount ()),
    ParseStatusLevel(0),
    ParentLookupId (0),
    GetChangedValueTransactionCount (0),
    utl_ExprRefPosition (0),
    dependentBaseSymbols(BASE_SHARED_SHMINFO),
    fixedTypes(BASE_SHARED_SHMINFO),
    inheritanceMgr(this),
    valueIsLocal(true),
    exprContextTrackers(BASE_SHARED_SHMINFO)
{
  CHECK_SHM_SEMAPHORE;

  UpdateGeneration();
  UpdateUserUnitCount();
  status = ExprStatusType(NEEDS_EVAL);
  if (userExpr.IsStatusFlagSet(MULTI_VALUED))
    SetStatusFlag(MULTI_VALUED);
  if (userExpr.IsStatusFlagSet(VOLATILE_EXPR))
    SetStatusFlag(VOLATILE_EXPR);
  if (userExpr.IsStatusFlagSet(RUN_TIME_VARIANT))
    SetStatusFlag(RUN_TIME_VARIANT);
  if (userExpr.IsStatusFlagSet(LIMITED_PERSISTANCE))
    SetStatusFlag(LIMITED_PERSISTANCE);
  
  // This expr type is the type of the userExpr
  result_type = userExpr.GetExprType();

  // Make this a dependent of both input arg expressions.
  userExpr.AddDependent(*this);
  patExpr.AddDependent(*this);

  // Set up the input string so that reparse will work
  const char *userExprName = userExpr.GetLastAliasName();
  const char *patExprName = patExpr.GetLastAliasName();
  if (userExprName  &&  patExprName) {
    input_str.malloc(strlen(userExprName) + strlen(patExprName) + 9,
		     BASE_SHARED_SHMINFO);
    char *input_str_ptr = input_str.dref();
    sprintf(input_str_ptr, "skip(%s, %s)", userExprName, patExprName);
  }

  // Set up the rpn list.
  rpnList.Malloc(5, NULL);
  // setup rpn length for evaluate to use --
  // don't need to include space allotted for END_OF_RPN
  // This nomrally get set when the expr is parsed
  eval_stack_size = 4 * sizeof(ExprValueType);

  RpnNode *rpnNodePtr = rpnList.GetListPtr();

  // skip's first internal arg is the number of var args it has, 1 in our case
  rpnNodePtr->SetTokenType( F_CONST );
  rpnNodePtr->SetValue( 1.0 ); 
  rpnNodePtr++;
  
  // The two expression args to skip.
  // I'd like to set these pointers a little more directly, but I don't see how with the
  // ev_ShmAddr functions I have available. If the shmptr construction/destruction
  // is a bottleneck, then may need to revisit this.
  rpnNodePtr->SetTokenType( NAME );
  rpnNodePtr->SetExprPtr( userExpr );
  rpnNodePtr++;
  rpnNodePtr->SetTokenType( NAME );
  rpnNodePtr->SetExprPtr( patExpr );
  rpnNodePtr++;

  // Find the skip function in the function table - I can't hard code this index
  // because then this code would have to updated whenever a new function is added
  // to the table before skip. I am however relying on the fact that there is only
  // one version of skip!!
  static int func_index = -1;
  if (func_index == -1)
    for (func_index = 0; tr_func_table[func_index].func != NULL; func_index++)
      if (strcmp ("skip", tr_func_table[func_index].name) == 0)
	break;

  // now the skip function reference
  rpnNodePtr->SetTokenType( FUNCTION );
  rpnNodePtr->SetFunction( func_index, 3 ); 
  rpnNodePtr++;
  rpnNodePtr->SetTokenType( END_OF_RPN );

  if (!base_ptr.IsNull()) {
    SetBaseSymbol (base_ptr);
    if (s1 != NULL) {
      BaseSymbol *base_symbol_ptr = GetBaseSymbol();
      my_expr_id = base_symbol_ptr->GetExprTable().Install(this, s1, s2, s3, s4, s5);
    }
  }
  IncNumberOfExpressions ();
}



void Expr::
CopyConstructorBase (const Expr & other)
{
   CHECK_SHM_SEMAPHORE;

   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   ClearFixedTypes();

   SetInternalValue (other.GetInternalValue (1), 1);

   if (other.IsStatusFlagSet (JAM_ONLY))
      SetStatusFlag (JAM_ONLY);
   if (other.IsStatusFlagSet (FIXED_TYPE))
   {
      SetStatusFlag (FIXED_TYPE);
      FixType (other.GetExprType ());
      for (int i = 1; i < other.GetNumFixedTypes(); ++i) {
        const ExprType *otherType = other.GetArrayType(i);

        // I don't expect any NULL entries but check it anyway
        if (otherType != NULL) {
          ExprType *newType = new(BASE_SHARED_SHMINFO) ExprType(*otherType);
          AddFixedType(*newType);
        }
      }
   }
   if (other.IsStatusFlagSet (OUTPUT_EXPR))
      SetStatusFlag (OUTPUT_EXPR);
   if (other.IsStatusFlagSet (JAMMED_TYPE))
   {
      SetStatusFlag (JAMMED_TYPE);
      JamType (other.GetJamType ());
   }
   if (other.IsStatusFlagSet (LIMITED_PERSISTANCE))
   {
      SetStatusFlag (LIMITED_PERSISTANCE);
      persistance_index = other.persistance_index;
   }

   if (other.IsStatusFlagSet (MULTI_VALUED))
      SetStatusFlag (MULTI_VALUED);
   multi_values = other.multi_values;

   const char *other_string = other.GetString ();
   if ((!other.IsStatusFlagSet (JAM_ONLY)) && other_string && *other_string)
      (void) Parse (other_string, PARSE_UI);
   else if (other_string)
      input_str = sm_chrptr (other_string, BASE_SHARED_SHMINFO);

   if (other.IsStatusFlagSet (JAMMED)) {
     if (IsStatusFlagSet(MULTI_VALUED))
       Jam (other.GetInternalValue (1).GetValue(), 1);
     else
       Jam (other.GetInternalValue (1).GetValue() );
   }
   if (other.IsStatusFlagSet (SYSTEM_DEFINED_TYPE))
      SetStatusFlag (SYSTEM_DEFINED_TYPE);
   if (other.IsStatusFlagSet (SYSTEM_DEFAULTED_VALUE))
      SetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   ParseStatusLevel = 0;
   ParentLookupId = 0;
   GetChangedValueTransactionCount = other.GetChangedValueTransactionCount;
   GenerationCounter = other.GenerationCounter;
   userUnitCounter   = other.userUnitCounter;
}

void Expr::
SetAlias( const SharedString* s1, const SharedString* s2, 
	  const SharedString* s3, const SharedString* s4,
	  const SharedString* s5 )
{
   BaseSymbol *base_symbol_ptr = GetBaseSymbol ();
   if (base_symbol_ptr)
   {
      // Note : Upon succesful installation of alias name, we modify the current expression
      // object's my_expr_id, with the new alias_id added in ExprTable. Because of this behavior
      // the GetName(0), always returns the last alias name added on this expression.
      // If any changes are made, so as my_expr_id is not updated with the last alias_id,
      // appropriate changes needs to be made to GetLastAliasName() method to return the
      // last alias name installed.  (Refer to SPR Nr : LTXun15710 for more information)
      ExprId rval = base_symbol_ptr->GetExprTable().Install( this, my_expr_id,
							     s1, s2, s3, s4, s5 );
      if (rval.IsValid ())
         my_expr_id = rval;
   }
}


void Expr::RemoveLastAlias()
{
  if (my_expr_id.IsValid()) {
    BaseSymbol *base_symbol_ptr = GetBaseSymbol();
    if (base_symbol_ptr) {
      // Uninstall returns the previous alias or an invalid ExprId 
      // if there are no more names for this expression.
      my_expr_id = base_symbol_ptr->GetExprTable().Uninstall(my_expr_id, FALSE);
      MarkDependents (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));

      // UTL::Expression support - add to list of free'd Expr's
      // if this Expr is being referenced from an Expression
      if (EV_CURTP && GetExprRefPosition() > 0)
      {
        IntArray & arr = EV_CURTP->getUTLFreedExpressionIds();
        arr[arr.LargestDefined()+1] = GetExprRefPosition();
        SetExprRefPosition(0);
      }
    }
  }
}


void Expr::
Reset ()
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   MarkDependents (NEEDS_PARSE); // Tell dependents they will need to reparse
   MarkAssignedBy (NEEDS_PARSE);

   if (!input_str.IsNull())
      input_str.free ();
   RpnDestroy ();
   status = ExprStatusType (NEEDS_EVAL + NEEDS_PARSE);
   ClearFixedTypes();
   SetInternalType (EXPR_NONE);
   SetInternalValue (TR_NO_FLOAT, ev_AllSites, FALSE);

   SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
}


void Expr::ClearRpn()
{
  // Added for ~UTL_FuncDescriptor() to call
  // Similar to Reset, but does not clear the string or set the expr back to
  // SYSTEM_DEFAULTED_VALUE. 
  //
  // SPR138592 -- I was clearing the fixed types but that should not be done here.
  // This is called for the expressions that reference a user function that being
  // destructed because the RPN node has a pointer to it.  But this expr is likely an 
  // argument in a test block, and we do not want to wipe out its fixed type. We just 
  // want to destroy the RPN so we are not pointing to non-existent objects, and make 
  // the expr reparse so it finds the new version of the function or gets a parse
  // error if it no longer exists at all.
  MarkDependents (NEEDS_PARSE);
  MarkAssignedBy (NEEDS_PARSE);
  RpnDestroy ();
  SetStatusFlag(ExprStatusType (NEEDS_EVAL | NEEDS_PARSE));

  // SPR140760 - Don't clear the type if it is FIXED -- I even say that above where I 
  // stopped clearing the FIXED_TYPE status.  Discovered this problem when a
  // UserFunction got used in the SerMap reference expr -- an AppLib reload put it
  // back to ??? and when it tried to reparse it knew it was FIXED but did not know
  // what its type was suppose to be.  Somehow I was able to get away with clearing
  // out the result_type in the block context -- maybe the block was setting it back.
  // Note that I still need to call SetInternalType because it is doing some value
  // cleanup that I want.
  if (IsStatusFlagSet (FIXED_TYPE))
    SetInternalType (result_type);
  else
    SetInternalType (EXPR_NONE);

  SetInternalValue (TR_NO_FLOAT, ev_AllSites, FALSE);
}


boolean Expr::
Reparse (ExprParseModeType how_to_handle_errors) const
{
   boolean result = FALSE;

   // diana, 12/2009, UTL Project
   // SYSTEM_DEFAULTED_VALUE is used internally so objects know their expressions have
   // the default value they gave them and therefore do not need to be saved to ascii
   // A simple reparse (that is needed say because a dependent changed) should not
   // reset this. Change does need to reset this but it does so explicitly, not
   // because it was done here. This is causing me to save expr that are still in
   // their defaulted state and I am commenting it out.
   //
   //ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   CHECK_SHM_SEMAPHORE;

   SetStatusFlag (ExprStatusType (NEEDS_EVAL | NEEDS_PARSE));
   if (IsStatusFlagSet (FIXED_TYPE))
      result = Parse ((char *) input_str, how_to_handle_errors);
   else
      result = Parse ((char *) input_str, how_to_handle_errors);
   return result;
}

boolean Expr::
Change (const char *expression_str)
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   if (IsStatusFlagSet (JAM_ONLY))
   {

      expressionError(__FILE__, __LINE__, ERR_EVERROR, this, "EXPR_JAM_ONLY_VIOLATION");

      return FALSE;
   }

   ResetStatusFlag (ExprStatusType (BAD_STRING | JAMMED | VOLATILE_EXPR));

   // make a copy of the input string (before we free it)
// SPR LTXun15846 [dls] Shifted Test column values not updated
   char *oldString = NULL;
//   if (!input_str.IsNull()) {
   if (input_str.dref() != NULL)
   {
     oldString = new char[strlen(GetString()) + 1];
     strcpy(oldString, GetString());
     input_str.free ();
   }
// end SPR LTXun15846 [dls]

  // Do inheritance bookeeping
  if (IsInherited()) {
    const Expr* inheritsFrom = GetInheritsFrom();
    const char *inheritsFromStr = inheritsFrom->GetString();

    if ((expression_str == NULL  ||  *expression_str == '\0')) {
      // If expr is being cleared and it is inherited, set it back to its inherited value
      if (inheritsFrom != NULL) {
        Reset();
        *this = *inheritsFrom;
        expression_str = inheritsFromStr;
        valueIsLocal = false;
      }
    }
    else if (inheritsFromStr == NULL  || 
             strcmp(expression_str, inheritsFromStr) != 0) {
      // If the string we received is the inheritsFromStr, then for now I am
      // going to assume that this is the propagation of the inheritance from my
      // inheritance parent.
      // 
      // Otherwise this expr is being made local
      MakeInheritedValueLocal();
    }
  }

  ErrorMgmt errorMgmt("Parse Expression");
  
  CurExprName curExprName(GetName());

  boolean result = Parse (expression_str, PARSE_NEW);

   if (result == FALSE)         // Parse failed
   {
   }
   else                         // successful parse
   {
      MarkParentChangedEquation(oldString);
      if (IsEager ())
      {
	  UpdateDependents ();
          WNQueue SetupNotify (__FILE__, __LINE__, GetName(), expression_str, 0); //no site specified
      }
   }
   if (oldString)
     delete[] oldString;


   // Always propagate new value to who inherits from me if they are not local
   int numInheritsFromMe = inheritanceMgr.NumInheritsFromMe();
   for (int i = 0; i < numInheritsFromMe; i++) {
     Expr *inheritedExpr = inheritanceMgr.GetInheritsFromMe(i);
     if (!inheritedExpr->valueIsLocal)
       inheritedExpr->Change(expression_str);
   }

   // tell all my exprContextTrackers that I have changed
   int len = exprContextTrackers.LargestDefined() + 1;
   for (int i = 0; i < len; i++) {
     UTL_ExprContextID *ctx = exprContextTrackers[i].dref();
     if (ctx != NULL)
       ctx->ExprHasChanged();
   }

  // check to see if there were any errors detected by the parse.
  if (result)
    result = errorMgmt.errorCount() == 0;

  // If an error or warning has occurred, store this message for UIPC
  // Note that the message is used further up the stack, so do not use a stack based buffer.
  if (errorMgmt.errorCount() || errorMgmt.warningCount())
  {
    SetUipcErrorText("Expression parse error. Possibly invalid name, operator, or units.");
  }

   return result;
};


void Expr::UpdateArrayDependentExpression(const ExprValueType &new_value,
                                          ev_SiteNumber sn)
{
    // If this is an EXPR_ARRAY then we need to update the array's
    // dependent expression list. Arrays use this list to notify expressions
    // when the array's values or types change. 
    if (GetFundementalType() == EXPR_ARRAY) {
        
        // Get our current (about to become old) value.
        ExprValueType oldId;
        ev_SiteNumber buffer[2];
        for (const ev_SiteNumber * site_list = GetSiteList(sn, buffer);
             *site_list != ev_NoSite;
             site_list++)
        {
            if (IsStatusFlagSet(MULTI_VALUED) && !multi_values.Valid(*site_list) &&
                value.GetArrayId().IsValid()) {
                // If we are suppose to be multi-valued, but this site is not valid
                // then for the sake of this function, assume that means we
                // are in the middle of converting to multi-valued and haven't
                // made the multi-value array yet. So use our single value as
                // the old one.
                // diana, SPR139235 -- added check into if stmt above to make sure our
                // single value is valid -- we could be converted to multi-valued and 
                // simply have some sites that don't have values. Also, removed the
                // break stmt for the same reason.
                oldId = value;
            }
            else {
                const ExprValueType &thisId = GetInternalValue(*site_list);

                // For multi-valued arrays, the actual multi-valued array data
                // is handled by the array itself. So I expect this expression's
                // multi-values to all be the same array id. If for some
                // reason they aren't, I won't worry about why not - just handle
                // the additional array id values here.
                if (thisId.GetArrayId().IsValid()  &&  oldId.GetArrayId().IsValid()  &&
                    thisId.GetArrayId() != oldId.GetArrayId())
                    oldId.GetArrayId().RemoveDependentExpression(this);

                if (thisId.GetArrayId().IsValid()  &&
                    thisId.GetArrayId() != oldId.GetArrayId())                    
                  oldId = thisId;
            }
        }

        // Remove ourself from the old array's dependent expression list,
        // and add ourself to the new arrays list.
        // We shouldn't be able to get ourself into trouble with these array
        // functions, because the remove function just doesn't do anything if
        // this expression is not in the list, and the add function won't add
        // any duplicates.
        if (oldId.GetArrayId().IsValid())
           oldId.GetArrayId().RemoveDependentExpression(this);
        if (new_value.GetArrayId().IsValid()) {
            ev_ArrayId &newId = new_value.GetArrayId();
            newId.AddDependentExpression(this);
        }
        else { // If new_value is invalid this is being called from ~Expr() - Need to clean up
            if (oldId.GetArrayId().GetCreatingExpression() == this)
                oldId.GetArrayId().SetCreatingExpression(ExprPtr()); // Set ArrayId creating expression to NULL
        }
   }
   
}


boolean Expr::
InternalValuesCompare (const ExprValueType &new_value, ev_SiteNumber sn) const
{
   boolean rval = ev_True;
   if (sn == ev_AllSites)
   {
      for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
           *site_list != ev_NoSite;
           site_list++)
      {
         if (GetInternalValue(*site_list) != new_value)
         {
            rval = ev_False;
            break;
         }
      }
   }
   else
   {
      if (GetInternalValue(sn) != new_value)
         rval = ev_False;
   }
   return rval;
}

boolean Expr::
InternalValuesCompare (const char * new_value, ev_SiteNumber sn) const
{
   int new_null = 0, old_null = 0;
   boolean rval = ev_True;

   if (new_value == NULL)
   {
        new_null = 1;
	new_value = "";
   }
   if (sn == ev_AllSites)
   {
      for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
           *site_list != ev_NoSite;
           site_list++)
      {
         const char *old_string = GetInternalValue (*site_list).GetString();
	 if (old_string == NULL)
	 {
	        old_null = 1;
		old_string = "";
	 }
	 if (new_null != old_null)
         {
            rval = ev_False;
            break;
         }
         if (strcmp(old_string,  new_value) != 0)
         {
            rval = ev_False;
            break;
         }
      }
   }
   else
   {
      const char *old_string = GetInternalValue (sn).GetString();
      if (old_string == NULL)
      {
	  old_null = 1;
	  old_string = "";
      }
      if (new_null != old_null)
	 rval = ev_False;
      else
      {
	if (strcmp(old_string, new_value) != 0)
	    rval = ev_False;
      }
   }
   return rval;
}

const ExprValueType & Expr::
GetInternalValue (ev_SiteNumber sn) const
{
   if (IsStatusFlagSet (MULTI_VALUED))
      return multi_values.GetValue (sn);
   return value;
}


void Expr::
SetInternalValue (const ExprValueType &new_value,
                  ev_SiteNumber sn,
                  boolean update_dependents) const
{
   Expr *non_const_this = (Expr *) this;
   boolean changed_flag = FALSE;
   boolean str_null_needs_ini = FALSE;
   
   ExprValueType *new_value_ptr = const_cast<ExprValueType *>(&new_value);
   
   if ((GetFundementalType () == EXPR_STRING) || (GetFundementalType() == EXPR_ANY_OUTPUT_REF) || (GetFundementalType() == EXPR_OUTPUT_REF))
   {
      if ((new_value.GetValue() == TR_NO_FLOAT) || (new_value.GetValue() == BAD_FLOAT_NUMBER)) {
          new_value_ptr = new ExprValueType(new_value);
          new_value_ptr->SetStringNull();
      }

      // Get the string to compare
      const char *s_new = new_value_ptr->GetString();
      const char *s_old = NULL;

      // Lookup the old string
      if ((IsStatusFlagSet (MULTI_VALUED)) && (multi_values.IsValidSite(sn)))
	  s_old = GetInternalValue(sn).GetString();
      else
	  s_old = value.GetString();

      // Determine if we need to initialize a null string
      if( s_new == NULL && s_old == NULL )
          str_null_needs_ini = TRUE;

      // Figure out if the strings changed
      changed_flag = (s_old == NULL) || boolean( strcmp( s_new ? s_new : "", s_old ) != 0 );
   }
   else
   {
      changed_flag = DifferentValue (sn, *new_value_ptr);
   }

   if (IsStatusFlagSet (FIXED_VALUE)
       && changed_flag
       && (GetProcessType() == EXPR_PROC_EXEC))
   {
      
      expressionError(__FILE__, __LINE__, ERR_EVERROR, this, "EXPR_FIXED_VALUE_VIOLATION");
   }

   // If the value changed, then update array dependents as needed.
   if (changed_flag)
       non_const_this -> UpdateArrayDependentExpression(new_value, sn);
   
   // If we need string initialization, handle that
   if( str_null_needs_ini )
   {

      if( IsStatusFlagSet( MULTI_VALUED ) ) {

         // NOTE: This is horribly wasteful, but the only way to do it
         // without a major rewrite to allow direct calling of SetString()
         // on the underlying site.  This should be revamped eventually. (EvB)

         sm_chrptr str( "", BASE_SHMINFO );
	 non_const_this->multi_values.SetValue( sn, ExprValueType(str) );
         str.free();
      } else {
	 non_const_this->value.SetString( "" );
      }

   // Otherwise, set the value and let the classes handle it
   } else if( changed_flag ) {

      if( IsStatusFlagSet(MULTI_VALUED) ) {
      // TM SPR163482 The StrobeTransactionCount that was here was not
      // in the right place design-wise.
      // The dirty system should not be modified this late in the process.
      // If there was a new value it should have been marked at the Evaluate stage
         non_const_this -> multi_values.SetValue (sn, *new_value_ptr);
      }
      else
         non_const_this -> value = *new_value_ptr;
   }

   if (changed_flag)
   {
      // SPR 145561 - call special version for setting NEEDS_EVAL in dependents 
      non_const_this->MarkDependentsNeedsEval(sn);

      non_const_this->SetTransactionCount(ev_ExprAssignTransactionCount());

      if (GetProcessType() == EXPR_PROC_UI)
      {
         const char *the_value    = NULL;
         int the_site             = 0;
         ExprFundementalType type = GetFundementalType();
         if (type <= EXPR_PIN || type == EXPR_INTEGER || type == EXPR_NONE)
         {
             if ((IsStatusFlagSet(MULTI_VALUED) && multi_values.IsValidSite(sn)))
             {
                 the_value = GetValueConst(NATURAL_FORMAT, sn);
                 the_site  = sn;
             }
             else
             {
                 ev_SiteInfo & LoadedSites = EV_CURTP -> GetLoadedSites ();
                 the_value = GetValueConst(NATURAL_FORMAT);
                 the_site  = LoadedSites.GetFirstValidSite ();
             }
         }
        WNQueue bogus (__FILE__, __LINE__, GetName(), the_value, the_site);
        QueueEvent (); // Keep if the_value
        LTXC::UBI::Events::SendChangedEvent(this, (the_value) ?: "", the_site);

         if (!my_parent.IsNull())
            my_parent -> SetExprChange (EVO_Status::ChangedExprValue, this);
         
         if (update_dependents && IsEager ())
            UpdateDependents (sn);   //diana, 9/2012, SPR141649 - added site argument
      }
   }
   if (new_value_ptr != &new_value)
       delete new_value_ptr;
}

void Expr::
SetInternalType (const ExprType & new_type)
{
   if( new_type.GetType () != EXPR_STRING ) {
      value.FreeString();
   }

   // D. Snitily, 9/99
   // if we have a jammed value and our type is string then doing this will null out
   // our jammed value before we can use it -- so check for that
   if ((new_type.GetType () == EXPR_STRING) && (result_type.GetType () != EXPR_STRING)
       && !IsStatusFlagSet (JAMMED))
     value.SetStringNull();

   result_type = new_type;
}

void Expr::
SetInternalType (const ExprFundementalType new_type)
{
   if( new_type != EXPR_STRING )
   {
      value.FreeString();
   }

   // D. Snitily, 9/99
   // if we have a jammed value and our type is string then doing this will null out
   // our jammed value before we can use it -- so check for that
   if ((new_type == EXPR_STRING) && (result_type.GetType () != EXPR_STRING) &&
       !IsStatusFlagSet (JAMMED))
      value.SetStringNull();

   result_type.SetType (new_type);
}

void Expr::
UpdateAnyRealType (const ExprType & new_type)
{
   result_type.UpdateAnyRealType (new_type);
}

namespace
{
   std::pair<const char *, const char *> ShowMultiRangeAsDouble(const Expr * ptr)
   {
      double min = 0, max = 0;

      ev_SiteNumber minSite = ev_NoSite, maxSite = ev_NoSite;

      ev_SiteNumber buffer[2]{};
      for (const ev_SiteNumber* siteIter = ptr->GetSiteList(ev_AllSites,buffer);
           *siteIter != ev_NoSite;
           siteIter++)
      {
         ev_SiteNumber site = *siteIter;
         double val = ptr->GetValue(site);
         if (minSite == ev_NoSite || val < min)
         {
            minSite = site;
            min = val;
         }
         if (maxSite == ev_NoSite || val > max)
         {
            maxSite = site;
            max = val;
         }
      }

      std::pair<const char *, const char *> ret { "", "" };
      if (minSite != ev_NoSite)
         ret.first = ptr -> GetValue (USER_FORMAT, 0, minSite) ? : "";
      if (maxSite != ev_NoSite)
         ret.second = ptr -> GetValue (USER_FORMAT, 0, maxSite) ? : "";
      return ret;
   }

   std::pair<const char *, const char *> ShowMultiRangeAsArray(const Expr * ptr)
   {
      ev_ArrayFloat min = EV_MIN_CONSTRAINT, max = EV_MAX_CONSTRAINT;
      ev_SiteNumber minSite = ev_NoSite, maxSite = ev_NoSite;

      ev_SiteNumber buffer[2]{};
      for (const ev_SiteNumber* siteIter = ptr->GetSiteList(ev_AllSites,buffer);
           *siteIter != ev_NoSite;
           siteIter++)
      {
         ev_SiteNumber site = *siteIter;
         // diana, LTXun23186, 7/2003: Added this MultiRange code for the array type.
         // Note that it doesn't matter what the array data type is - fundamentally
         // the values are either int or float (we don't support arrays of strings).
         // And GetMin/GetMax returns the min/max as a float for the int values.
         // Also, not sure what is the best choice for which to display as
         // the min and max. Decided (somewhat arbitrarily) to pick the min based
         // on the array min, and the max based on the array max.
         ev_ArrayFloat thisMin = ptr->GetArrayId(site).GetMin(site);
         ev_ArrayFloat thisMax = ptr->GetArrayId(site).GetMax(site);

         if (minSite == ev_NoSite || thisMin < min)
         {
            minSite = site;
            min = thisMin;
         }
         if (maxSite == ev_NoSite || thisMax > max)
         {
            maxSite = site;
            max = thisMax;
         }
      }

      std::pair<const char *, const char *> ret { "", "" };
      if (minSite != ev_NoSite)
         ret.first = ptr -> GetValue (USER_FORMAT, 0, minSite) ? : "";
      if (maxSite != ev_NoSite)
         ret.second = ptr -> GetValue (USER_FORMAT, 0, maxSite) ? : "";
      return ret;
   }

   std::pair<const char *, const char *> ShowMultiRangeAsString(const Expr * ptr)
   {
      const char * min = NULL, * max = NULL;

      ev_SiteNumber buffer[2]{};
      for (const ev_SiteNumber* siteIter = ptr->GetSiteList(ev_AllSites,buffer);
           *siteIter != ev_NoSite;
           siteIter++)
      {
         ev_SiteNumber site = *siteIter;

         const char *str = ptr -> GetValue (USER_FORMAT, 0, site) ? : "";

         if (min == NULL || strcmp (str, min) < 0)
            min = str;
         if (max == NULL || strcmp (str, max) > 0)
            max = str;
      }

      std::pair<const char *, const char *> ret { "", "" };
      if (min)
         ret.first = min;
      if (max)
         ret.second = max;
      return ret;
   }
}

static const char *
ShowMultiRange (const Expr * ptr)
{
   if (!ptr -> IsStatusFlagSet (MULTI_VALUED))
      return ptr -> GetValue (USER_FORMAT);

   std::pair<const char *, const char *> defaultVals { EXPR_BAD_VALUE_STRING, EXPR_BAD_VALUE_STRING };

   switch (ptr -> GetFundementalType ())
   {
      case EXPR_REAL:
      case EXPR_ANY_REAL:
      case EXPR_RATIO:
      case EXPR_EXP_RATIO:
      case EXPR_FS_RATIO:
      case EXPR_DB:
      case EXPR_DB_UNKNOWN_REFERENCE:
      case EXPR_BOOLEAN:
      case EXPR_ENUM:
      case EXPR_INTEGER:
      case EXPR_UNSIGNED:
      case EXPR_PIN:
      case EXPR_PAT_LABEL:
         defaultVals = ShowMultiRangeAsDouble(ptr);
         break;

      case EXPR_ARRAY:
         defaultVals = ShowMultiRangeAsArray(ptr);
         break;

      case EXPR_STRING:
      case EXPR_NONE: // we allow EXPR_NONE, so don't assert when displaying MultiRange
      case EXPR_OBJECT_REF: // alphabetical min/max on names is as good as any
      case EXPR_ANY_OBJECT_REF:
         defaultVals = ShowMultiRangeAsString(ptr);
         break;
      
      case EXPR_SHMPTR:
         defaultVals.first = defaultVals.second = "";
         break;
      default:;
   }
   
   EV_String return_string;
   return_string.sprintf ("%s..%s", EV_NS(defaultVals.first), EV_NS(defaultVals.second));

   return Submit (return_string.getString());
}

static const char *
ShowMultiValue (const Expr * ptr)
{
   if (!ptr -> IsStatusFlagSet (MULTI_VALUED)) {
      const char *valStr = ptr -> GetValue (USER_FORMAT);

      // 8/2013, SPR149366
      // Recheck MULTI_VALUED flag because if the GetValue did a Reparse then we
      // might be MultiValued now. If still not MultiValued, return valStr.
      // Otherwise fall through to get all the values.
      if (!ptr -> IsStatusFlagSet (MULTI_VALUED)) 
        return valStr;
   }

   EV_String return_string;

   ev_SiteInfo & LoadedSites = EV_CURTP -> GetLoadedSites ();
   ev_SiteNumber max_site_index = LoadedSites.GetMaxSite ();
   for (ev_SiteNumber index = 1; index <= max_site_index; index++)
   {
      const char *string = LoadedSites.IsSiteSet (index) ? ptr -> GetValue (USER_FORMAT, 0, index) : "--";
      if (string == NULL) return 0; 
      return_string.concatSprintf("%s,", EV_NS(string));
   }
   if (return_string[return_string.length()-1] == ',')
      return_string.removeTail(1);
   return Submit (return_string.getSafeString());
}

const char *Expr::
DisplayCell (ev_ExprDisplayMode dm) const
{
  // diana, 9/13/2005 - implementation of new user configurable display format
  //
  // The initial approach I decided on is to change DisplayCell, which is primarily
  // called from the GUI, to display ev_ShowValue, ev_ShowMultiValue and
  // ev_ShowMultiRange in the new USER_FORMAT.  This makes the GUI updates less
  // painful but opens up the possibility that we could have issues with the other
  // callers of DisplayCell who might not want USER_FORMAT - if we run into
  // regression issues, then we will have to either add new values to
  // ev_ExprDisplayMode, or add another argument to this function to tell it which
  // format to use. In that case, I recommend making USER_FORMAT the default, and add
  // "NATURAL_FORMAT" in the calls from the places that have the regression issues.
  //

    if (!IsStatusFlagSet(FORCE_PUBLIC_DISPLAY) && !stgcore::PrivacyWrappers::IsDisplayAccessAllowed(this) && !(dm == ev_ShowExprName || dm == ev_ShowUnits))
    return ("????");
    
    if (dm == ev_ShowValue || dm == ev_ShowMultiValue || dm == ev_ShowMultiRange)
    {
        const char* outputRefDisplayString = GetOutputRefDisplayString();
        if (outputRefDisplayString)
            return outputRefDisplayString;
    }

   switch (dm)
   {
      case ev_ShowExpr:
      return GetString ();
      
      case ev_ShowValue:
      return GetValue (USER_FORMAT);
      
      case ev_ShowMultiValue:
      return ShowMultiValue (this);
      
      case ev_ShowMultiRange:
      return ShowMultiRange (this);

      case ev_ShowExprName:
      return ((NumNames() > 0) ? GetName() : to_cmd_line());

      case ev_ShowUnits:
      return GetUnit();
   }
   return "Unknown ev_ExprDisplayMode";
}

const char *Expr::
GetString () const
{
   return ((char *) input_str);
}

const char* Expr::GetOutputRefDisplayString() const
{
    if (IsStatusFlagSet(HAS_VALUE_REF))
    {
        if (!output_ref_display_str.IsNull())
            return output_ref_display_str.dref();
        else
            return "??";
    }
    else
    {
        ExprFundementalType ftype = GetFundementalType();
        if ((ftype == EXPR_ANY_OUTPUT_REF) || (ftype == EXPR_OUTPUT_REF))
        {
            // Walk through all ancestors
            RpnNode* rpn_list = rpnList.GetListPtr();
            if (rpn_list != NULL)
            {
                for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
                {
                    // Walk through rpn list, finding all references to other expressions.
                    if (rpn_list[ii].IsExprRef())
                    {
                        const char* rval = rpn_list[ii].GetExprPtr()->GetOutputRefDisplayString();
                        if (rval)
                            return rval;
                    }
                }
            }
        }
    }
    return nullptr;
}

// helper functions for Expr::FormatValue and Expr::FormatRange
namespace
{
    std::string FormatValueInteger(const Expr* expr, ev_SiteNumber site)
    {
        int ival = expr->GetIntValue(site);
        if (ival == TR_NO_INT)
            return EXPR_NO_VALUE_STRING;
        return std::to_string(static_cast<long long>(ival));
    }

    std::string FormatValueUnsigned(const Expr* expr, ev_SiteNumber site)
    {
        unsigned32 uval;
        bool goodVal = expr->GetUnsignedValue(uval, site);
        if (goodVal)
            return std::to_string(static_cast<long long>(uval));
        return EXPR_NO_VALUE_STRING;
    }

    std::string FormatValueAnyReal(double val, const ExprDisplayFormat& format, const ExprType& resultType)
    {
        static ExprType exprTypeHz("Hz");

        if (exprTypeHz == resultType)
        {
            if (val == EV_SVM_IDENTIFIER)
                return EXPR_SVM_STRING;
            else if (val == EV_DVM_IDENTIFIER)
                return EXPR_DVM_STRING;
            else if (val == EV_DVM2_IDENTIFIER)
                return EXPR_DVM2_STRING;
            else if (val == EV_DVM3_IDENTIFIER)
                return EXPR_DVM3_STRING;
            else if (val == EV_DVM4_IDENTIFIER)
                return EXPR_DVM4_STRING;
        }

        double outval = resultType.ConvertValueToExternal(val);
        EV_String evstr;
        format.Print(evstr, outval, resultType.PrintUnit()); // assumes USER_FORMAT
        return evstr.getString();
    }

    std::string FormatValueDBUnknownReference(const ExprValueType& val, const ExprDisplayFormat& format,
                                              const ExprType& resultType)
    {
        double outval = resultType.ConvertValueToExternal(val.GetValue());
        EV_String evstr;
        format.Print(evstr, outval, resultType.PrintUnit(), EV_NO_PREFIX);
        return evstr.getString();
    }

    std::string FormatValueBoolean(double val)
    {
        if (val == 0)
            return "FALSE";
        return "TRUE";
    }

    std::string FormatValueString(const Expr* expr, const ExprValueType& val, const sm_chrptr& inputString)
    {
        const char* sm_str = val.GetString();
        if (strcmp(sm_str, EXPR_K285_STRING) == 0)
            return EXPR_K285_ID_STRING;

        if (sm_str && *sm_str != '\0')
            return sm_str;

        // If we don't have a string in the value and we do have a string in the
        // input_string, then see if the expr needs parse -- if it does then we
        // don't have a valid value.  Output expressions with # in them are
        // exceptioned because they may be strings that have never been jammed and
        // can be in a NeedsParse() state.
        if (!inputString.IsNull() && *inputString.GetString() != '\0' && expr->NeedsParse() &&
            !expr->IsStatusFlagSet(HAS_POUND))
            return EXPR_NO_VALUE_STRING;

        return "";
    }

    std::string FormatValuePin(const Expr* expr, double val)
    {
        EV_Pgid the_pgid = int(val);
        std::string str = the_pgid.GetExprString();
        if (str.empty())
            str = expr->GetString() ? : "";
        return str; 
    }

    std::string FormatValueNone(const Expr* expr, const ExprValueType& val)
    {
        if (expr->IsStatusFlagSet(JAMMED))
            return std::to_string(static_cast<long double>(val.GetValue()));
        return EXPR_BAD_VALUE_STRING;
    }


    std::string FormatValueEnum(double val, const ExprType& resultType)
    {
        std::stringstream stream;
        stream << EV_NS(ev_EnumTypeName(resultType.GetEnumIndex()))
               << EV_NS(ev_EnumGetElement(resultType.GetEnumIndex(), ev_EnumValueLookup(resultType.GetEnumIndex(), static_cast<int>(val))));

        return stream.str();
    }

    std::string FormatValuePatLabel(double val)
    {
        EV_Plid plid = static_cast<int>(val);
        int offset = plid.SrcVector(EVL_UseAsStart);

        if (offset > 0)
        {
            std::stringstream stream;
            stream << EV_NS(plid.PatObjName()) << "+" << offset;
            return stream.str();
        }
        return EV_NS(plid.PatObjName());
    }

    std::string FormatValueShmPtr(const ExprValueType& val)
    {
        std::string str = val.GetBaseSharedObjectPtr()->to_cmd_line();
        return EV_NS(str.c_str());
    }

    std::string FormatValueAnyObjectRef(const ExprValueType& val)
    {
        const BaseSymbolPtr& baseSymPtr = val.GetBaseSymbolPtr();
        std::string baseSymName = baseSymPtr.IsNull() ? EXPR_NO_VALUE_STRING
                                                      : baseSymPtr->GetFullName();
        // LimitStructs that are refs to their test id have an "@" in their name.
        // don't display that in value mode
        return (baseSymName.at(0) == '@' ? baseSymName.substr(0) : baseSymName);
    }

    std::string FormatValueArray(const Expr* expr, const ExprValueType& val, const ExprDisplayFormat& format, ev_SiteNumber site,
                                 const std::vector<size_t>& indices)
    {
        ev_ArrayId arr = val.GetArrayId();

        if (!arr.IsValid())
            return "INVALID ARRAY";

        std::vector<int> icoords(indices.begin(), indices.end());
        const ev_ArrayCoordinate coords(icoords);
        const ExprType& dataType = arr.GetDataType();
        ExprFundementalType type = dataType.GetType();
        double displayVal = arr.GetDisplayValue(coords, site);

        switch (type)
        {
            case EXPR_BOOLEAN:
                return FormatValueBoolean(displayVal);
            case EXPR_ENUM:
                return FormatValueEnum(displayVal, dataType);
            case EXPR_REAL:
            case EXPR_ANY_REAL:
                return FormatValueAnyReal(displayVal, format, dataType);
            case EXPR_PAT_LABEL:
                return FormatValuePatLabel(displayVal);
            case EXPR_PIN:
                return FormatValuePin(expr, displayVal);
            default:
                return std::to_string(static_cast<long double>(displayVal));
        }
    }

    std::string FormatArrayDimensions(const ev_ArrayId& arr)
    {
        int numDim = arr.GetNumDimensions();
        std::stringstream stream;
        for (int d = 0; d < numDim; ++d)
            stream << "[" << arr.GetNumPoints(d) << "]";
        return stream.str();
    }

    std::string FormatArrayRange(bool isMultiSite, const ev_SiteInfo& sites, const Expr* expr)
    {
        std::pair<std::vector<size_t>, double> minVal(std::vector<size_t>(), TR_NO_FLOAT), maxVal(std::vector<size_t>(), TR_NO_FLOAT);
        ev_SiteNumber minSn, maxSn;
        ev_ArrayId arr;

        // multisite arrays
        if (isMultiSite)
        {
            ev_SiteIterator Iter(sites);

            for (ev_SiteNumber curSn = Iter.Start(); !Iter.Done(); curSn = Iter.Next())
            {
                arr = expr->GetInternalValue(curSn).GetArrayId();
                std::pair<std::vector<size_t>, double> curMin = arr.GetMinIndexValue(curSn);
                if ((std::get<1>(minVal) == TR_NO_FLOAT) || (std::get<1>(curMin) != TR_NO_FLOAT && std::get<1>(curMin) < std::get<1>(minVal)))
                {
                    minVal = curMin;
                    minSn = curSn;
                }
                std::pair<std::vector<size_t>, double> curMax = arr.GetMaxIndexValue(curSn);
                if ((std::get<1>(maxVal) == TR_NO_FLOAT) || (std::get<1>(curMax) != TR_NO_FLOAT && std::get<1>(curMax) > std::get<1>(maxVal)))
                {
                    maxVal = curMax;
                    maxSn = curSn;
                }
            }
        }
        // single-site arrays
        else
        {
            arr = expr->GetInternalValue(ev_NoSite).GetArrayId();
            minVal = arr.GetMinIndexValue(ev_NoSite);
            maxVal = arr.GetMaxIndexValue(ev_NoSite);
            minSn = ev_NoSite;
            maxSn = ev_NoSite;
        }
        std::stringstream stream;
        stream << expr->FormatValue(minSn, std::get<0>(minVal)) << ".." << expr->FormatValue(maxSn, std::get<0>(maxVal)) << FormatArrayDimensions(arr);
        return stream.str();
    }

    std::string FormatMultisiteRange(const ev_SiteInfo& sites, const Expr* expr)
    {
        double minVal, maxVal;
        ev_SiteNumber minSn, maxSn;
        ev_SiteIterator Iter(sites);
        minVal = maxVal = TR_NO_FLOAT;
        for (ev_SiteNumber curSn = Iter.Start(); !Iter.Done(); curSn = Iter.Next())
        {
            double val = expr->GetValueConst(curSn);
            if (minVal == TR_NO_FLOAT || val < minVal)
            {
                minVal = val;
                minSn = curSn;
            }
            if (maxVal == TR_NO_FLOAT || val > maxVal)
            {
                maxVal = val;
                maxSn = curSn;
            }
        }
        std::stringstream stream;
        stream << expr->FormatValue(minSn) << ".." << expr->FormatValue(maxSn);
        return stream.str();
    }
}

std::string Expr::FormatValue(ev_SiteNumber site, const std::vector<size_t>& indices) const
{
    if (!IsStatusFlagSet (JAMMED))
    {
        if (IsStatusFlagSet (JAM_ONLY))
            return EXPR_BAD_VALUE_STRING;
        // expression is Jam-only - but hasn't been Jammed.

        if (input_str.IsNull() || static_cast<const char*>(input_str)[0] == '\0')
            return "";
        if (NeedsEval (site))
            Evaluate(site);
        if (result_type.GetType () == EXPR_NONE)
            return EXPR_BAD_VALUE_STRING;
    }

    const size_t sigDigits = 0;
    ExprValueType val = GetInternalValue(site);

    if (val.GetValue() == BAD_FLOAT_NUMBER)
        return EXPR_BAD_VALUE_STRING;
    if (val.GetValue() == TR_NO_FLOAT)
        return EXPR_NO_VALUE_STRING;
    if ((val.GetValue() == EV_MIN_CONSTRAINT) ||
        (val.GetValue() == EV_MAX_CONSTRAINT))
        return "";

    ExprFundementalType type = GetFundementalType();
    std::stringstream stream;

    switch (type)
    {
        case EXPR_INTEGER:
        {
            stream << FormatValueInteger(this, site);
            break;
        }
        case EXPR_UNSIGNED:
        {
            stream << FormatValueUnsigned(this, site);
            break;
        }
        case EXPR_REAL:
        case EXPR_ANY_REAL:
        {
            stream << FormatValueAnyReal(val.GetValue(), display_format, result_type);
            break;
        }
        case EXPR_RATIO:
        case EXPR_EXP_RATIO:
        case EXPR_FS_RATIO:
        case EXPR_DB:
        case EXPR_DB_UNKNOWN_REFERENCE:
        {
            stream << FormatValueDBUnknownReference(val, display_format, result_type);
            break;
        }
        case EXPR_BOOLEAN:
        {
            stream << FormatValueBoolean(val.GetValue());
            break;
        }
        case EXPR_STRING:
        {
            return FormatValueString(this, val, input_str);
        }
        case EXPR_PIN:
        {
            stream << FormatValuePin(this, val.GetValue());  
            break;
        }
        case EXPR_ARRAY:
        {
            return FormatValueArray(this, val, display_format, site, indices);
            break;
        }
        case EXPR_NONE:
        {
            stream << FormatValueNone(this, val);
            break;
        }
        case EXPR_ENUM:
        {
            stream << FormatValueEnum(val.GetValue(), result_type);
            break;
        }
        case EXPR_PAT_LABEL:
        {
            FormatValuePatLabel(val.GetValue());
            break;
        }
        case EXPR_SHMPTR:
        {
            stream << FormatValueShmPtr(val);
            break;
        }
        case EXPR_OBJECT_REF:
        case EXPR_ANY_OBJECT_REF:
        {
            stream << FormatValueAnyObjectRef(val);
            break;
        }
        case EXPR_ANY: // Should never be the result_type of an expression
        case EXPR_ILLEGAL_TYPE:
        default:
            stream << EXPR_BAD_VALUE_STRING;
    }

    return stream.str();
}

std::string Expr::FormatRange(const ev_SiteInfo& sites) const
{
    if (!IsStatusFlagSet (JAMMED))
    {
        if (IsStatusFlagSet (JAM_ONLY))
            return EXPR_BAD_VALUE_STRING;
        // expression is Jam-only - but hasn't been Jammed.

        if (input_str.IsNull() || static_cast<const char*>(input_str)[0] == '\0')
            return "";
        if (NeedsEval ())
            Evaluate(ev_AllSites);
        if (result_type.GetType () == EXPR_NONE)
            return EXPR_BAD_VALUE_STRING;
    }    

    ExprFundementalType type = GetFundementalType();
    bool isMultiSite = IsStatusFlagSet(MULTI_VALUED);
    // arrays (right now just 1D)
    if (type == EXPR_ARRAY)
        return FormatArrayRange(isMultiSite, sites, this);
    // multisite scalars
    else if (isMultiSite)
        return FormatMultisiteRange(sites, this);
    // single-site scalars
    return FormatValue();
}

const char *Expr::
ValueFormat (const ExprValueType &val,
             ValueDisplayType display,
             int significant_digits,
             ev_SiteNumber sn) const
{
   EV_String buf;

   if (val.GetValue() == BAD_FLOAT_NUMBER)
      return EXPR_BAD_VALUE_STRING;
   if (val.GetValue() == TR_NO_FLOAT)
      return EXPR_NO_VALUE_STRING;
   if ((val.GetValue() == EV_MIN_CONSTRAINT)
       || (val.GetValue() == EV_MAX_CONSTRAINT))
   {
      return "";
   }

   double outval = 0.0;
   static ExprType ExprTypeHz ("Hz");
   
   switch (GetFundementalType ())
   {
      case EXPR_INTEGER:
      {
        // diana, spr 103125 - stop displaying integers in floating format and 
        // print values in the unsigned range as hex
        // diana, 7/2010 in Unison I stopped displaying large ints in hex
        // we have true unsigned now -- if a large unsigned is put into an int, the
        // corresponding IntS will receive the corresponding negative number and to
        // be consistent we should display that in the expr cell, not the hex
        //
        // Note that I am going to assume that EXPR_INTEGER has no units because that
        // is the expression processor's expectations (although I don't think it is
        // strongly enforced). If there's a way to have an EXPR_INTEGER with unitsev_Arra
        // then I'll get an spr for this and I'll also get a test case.
        // Similarly, I am also going to assume that it will not need any value
        // conversion (it can't have value conversion if it has no units).
        int ival = GetIntValue(sn);
        if (ival == TR_NO_INT) {
          buf.sprintf("%s", EXPR_NO_VALUE_STRING);
        }
        else {
          buf.sprintf("%d", ival);
        }
        break;
      }
      case EXPR_UNSIGNED:
      {
        unsigned32 uval;
        bool goodVal = GetUnsignedValue(uval, sn);
        if (goodVal)
          buf.sprintf("%u", uval);
        else
          buf.sprintf("%s", EXPR_NO_VALUE_STRING);
        break;
      }
      case EXPR_REAL:
      case EXPR_ANY_REAL:
      outval = result_type.ConvertValueToExternal(val.GetValue());

      // LTXun08075: update this check so that complex units with a scalar numerator
      // don't format with feng. E.g. 5MHZ/V becomes 5000000/Vs and we don't want
      // that displayed as 5M/Vs because the use of the "M" without a unit is
      // inconsistent with what the expression processor accepts.
      if ((display == NATURAL_FORMAT ||
           (display == USER_FORMAT  &&  !display_format.HasUnits()))
           &&
	  (*result_type.PrintUnit () == '\0' || *result_type.PrintUnit () == '/'))
      {
         display = G_FORMAT;
         // Kluge to use G_FORMAT instead of ENGINEERING for scalars (numbers
         // without units)
      }

      if (ExprTypeHz == result_type) {		// (strcmp (GetUnit (), "Hz") == 0)
	  if (val.GetValue() == EV_SVM_IDENTIFIER)
	      return EXPR_SVM_STRING;
	  else if (val.GetValue() == EV_DVM_IDENTIFIER)
	      return EXPR_DVM_STRING;
	  else if (val.GetValue() == EV_DVM2_IDENTIFIER)
	      return EXPR_DVM2_STRING;
	  else if (val.GetValue() == EV_DVM3_IDENTIFIER)
	      return EXPR_DVM3_STRING;
	  else if (val.GetValue() == EV_DVM4_IDENTIFIER)
	      return EXPR_DVM4_STRING;
      }

      switch (display)
      {
         case USER_FORMAT:
           display_format.Print(buf, outval, result_type.PrintUnit());
           break;
         case NATURAL_FORMAT:
         case ENGINEERING:
           buf.sprintf("%s%s", EV_NS(feng (outval, significant_digits)), EV_NS(result_type.PrintUnit ()));
           break;
         
         case EXPONENTIAL:
         if (significant_digits)
            buf.sprintf("%*e%s", significant_digits - 1, outval, EV_NS(result_type.PrintUnit ()));
         else
            buf.sprintf("%e%s", outval, EV_NS(result_type.PrintUnit ()));
         break;
         
         case FLOATING:
         if (significant_digits)
            buf.sprintf("%*f%s", significant_digits - 1, outval, EV_NS(result_type.PrintUnit ()));
         else
            buf.sprintf("%f%s", outval, EV_NS(result_type.PrintUnit ()));
         break;
         
         case G_FORMAT:
         if (significant_digits)
            buf.sprintf("%*g%s", significant_digits - 1, outval, EV_NS(result_type.PrintUnit ()));
         else
            buf.sprintf("%g%s", outval, EV_NS(result_type.PrintUnit ()));
         break;
         
         default:
           buf.sprintf("%s", EXPR_BAD_VALUE_STRING);

         break;
      }
      break;
        
      case EXPR_RATIO:
      case EXPR_EXP_RATIO:
      case EXPR_FS_RATIO:
      case EXPR_DB:
      case EXPR_DB_UNKNOWN_REFERENCE:
      switch (display)
      {
         case USER_FORMAT:
           outval = result_type.ConvertValueToExternal(val.GetValue());
           display_format.Print(buf, outval, result_type.PrintUnit(), EV_NO_PREFIX);
           break;
           
         case NATURAL_FORMAT:
           outval = result_type.ConvertValueToExternal(val.GetValue());
           buf.sprintf("%g%s", outval, result_type.PrintUnit());
           break;
         
         default:
           buf.sprintf("%s", EXPR_BAD_VALUE_STRING);
         break;
      }			       /* switch display */
      break;
       
      case EXPR_BOOLEAN:
         buf.sprintf("%s", EV_NS(val.GetValue() == 0 ? "FALSE" : "TRUE"));
         break;
      
      case EXPR_STRING:
      {
          const char* sm_str = ( const char* )val.GetString();
	  if (sm_str && *sm_str && strcmp(sm_str, EXPR_K285_STRING) == 0) {
	      return EXPR_K285_ID_STRING;
	  }

          if (sm_str &&  *sm_str != '\0') return sm_str;
          
          // If we don't have a string in the value and we do have a string in the
          // input_string, then see if the expr needs parse -- if it does then we
          // don't have a valid value.  Output expressions with # in them are
          // exceptioned because they may be strings that have never been jammed and
          // can be in a NeedsParse() state.
          if (!input_str.IsNull() && *input_str.GetString() != '\0' && 
              NeedsParse()  &&  !IsStatusFlagSet(HAS_POUND))
            return EXPR_NO_VALUE_STRING;

          return "";
      }
      case EXPR_PIN:
      {
         EV_Pgid the_pgid = int (val.GetValue());
         const char *str = the_pgid.GetExprString ();  // JT 07-15-98
         if (str == NULL)
            str = GetString ();
         if (str)
            buf.copy(str);
      }
      break;
      
      case EXPR_ARRAY:
      {
        if (val.GetArrayId().IsValid()) {
            // Changed this based on feedback from apps as follows:
            // 1. Print min,max for data instead of first/last.
            // 2  Don't print any type on data if there are no units.
            // 3. If array has only one value, don't print values as a range.
            // 4. For index print size.
            const ExprType &dataType = val.GetArrayId().GetDataType();
            int numPoints = val.GetArrayId().GetTotalNumPoints();

	    if (dataType.GetType () == EXPR_PAT_LABEL) {
		int NumLabels = 0;
		int NumPats = 0;
		int MinOffset = TR_NO_INT;
		int MaxOffset = -1;
		const char *PatName = NULL;
            	int numDim = val.GetArrayId().GetNumDimensions();
		if (numDim <= 1) {
		    const int *Arr = val.GetArrayId().GetConstIntArray (sn);
		    for (int ii = 0; ii < numPoints; ii++) {
			EV_Plid lid = EV_Plid (Arr[ii]);
			if (lid.Valid ()) {
			    const char *PName = lid.PatObjName ();
			    if ((PatName != NULL) && (PName != NULL) && (strcmp (PatName, PName) != 0)) {
				NumPats = 2;
				break;
			    }
			    if ((PatName == NULL) && (PName != NULL)) {
				PatName = PName;
				NumPats++;
			    }
			    int offset = lid.Vector ();
			    if (offset < MinOffset)
				MinOffset = offset;
			    if (offset > MaxOffset)
				MaxOffset = offset;
			}
		    }
		}
		if ((NumPats == 1) && (PatName != NULL)) {
		    if (MinOffset != MaxOffset)
		    	buf.sprintf("%s+%d..%d", PatName, MinOffset, MaxOffset);
		    else
		    	buf.sprintf("%s+%d", PatName, MinOffset);
		}
		else
		    buf.sprintf("LABELS[%d]", numPoints);
	    }
	    else if (dataType.GetType () == EXPR_PIN) {
		int numDim = val.GetArrayId().GetNumDimensions();
		const char *PName0 = NULL;
		const char *PName1 = NULL;
		if (numDim <= 1) {
		    if (numPoints > 0) {
			const ev_ArrayInt *Arr = val.GetArrayId().GetConstIntArray (sn);
			const EV_Pgid pgid0 = EV_Pgid (Arr[0]);
			const EV_Pgid pgid1 = EV_Pgid (Arr[numPoints - 1]);
			if ((pgid0.Valid ()) && (pgid1.Valid ())) {
			    if (pgid0.IsPin()) {
				PName0 = pgid0.GetName ();
			    }
			    else {
				EV_PinGroupData *Ptr = pgid0.GetData();
				if (Ptr != NULL) {
				    EVO_PinGroupExpr *expr_ptr = Ptr->GetExprPtr();
				    if (expr_ptr != NULL) {
					   BaseSymbol *symbol = expr_ptr->GetBaseSymbol ();
					   if (symbol != NULL) {
					       if (symbol -> GetType () == EV_PIN_GROUP) {
						   PName0 = symbol -> GetName ();
					       }
					   }
				    }
				}
			    }
			    if (pgid1.IsPin()) {
				PName1 = pgid1.GetName ();
			    }
			    else {
				EV_PinGroupData *Ptr = pgid1.GetData();
				if (Ptr != NULL) {
				    EVO_PinGroupExpr *expr_ptr = Ptr->GetExprPtr();
				    if (expr_ptr != NULL) {
					   BaseSymbol *symbol = expr_ptr->GetBaseSymbol ();
					   if (symbol != NULL) {
					       if (symbol -> GetType () == EV_PIN_GROUP) {
						   PName1 = symbol -> GetName ();
					       }
					   }
				    }
				}
			    }
			}
		    }
		}
		if ((PName0 != NULL) && (PName1 != NULL)) {
		    if (numPoints > 1)
			buf.sprintf("%s..%s[%d]", PName0, PName1, numPoints);
		    else
			buf.sprintf("%s[%d]", PName0, numPoints);
		}
		else
		    buf.sprintf("PINS[%d]", numPoints);
	    }
	    else {
          	const char *minStr = EXPR_NO_VALUE_STRING;
            	const char *maxStr = EXPR_NO_VALUE_STRING;
            	double min = val.GetArrayId().GetMinDouble(sn);
            	double max = val.GetArrayId().GetMaxDouble(sn);

                const char *dType = dataType.PrintAnyUnit(TRUE);
                if (dType == NULL)
                  dType = "";

                char numericMinString[20]; // big enough to hold largest int/uint
                char numericMaxString[20];
                if (dataType.GetType () == EXPR_INTEGER) {
                  sprintf(numericMinString, "%d", (int)min);
                  sprintf(numericMaxString, "%d", (int)max);
                  minStr = numericMinString;
                  maxStr = numericMaxString;
                }
                else if (dataType.GetType () == EXPR_UNSIGNED) {
                  sprintf(numericMinString, "%u", (unsigned32)min);
                  sprintf(numericMaxString, "%u", (unsigned32)max);
                  minStr = numericMinString;
                  maxStr = numericMaxString;
                }
                else if (dataType.GetType () == EXPR_BOOLEAN) {
                  minStr = min ? "TRUE" : "FALSE";
                  maxStr = max ? "TRUE" : "FALSE";
                }
                else if (dataType.GetType () == EXPR_ENUM) {
                  dType = "";
                  minStr = EV_NS(ev_EnumGetElement(dataType.GetEnumIndex(), (int)min));
                  maxStr = EV_NS(ev_EnumGetElement(dataType.GetEnumIndex(), (int)max));
                }
                else {
                  int  sigDigits = 3;
                  bool userUnit  = false;
                  if (display == USER_FORMAT && display_format.HasUnits()) {
                    userUnit = true;
                    dType    = display_format.GetUnits();
                  }
                
                  if (min != TR_NO_FLOAT) {
                    min = dataType.ConvertValueToExternal(min);
                    if (userUnit)
                      min = display_format.GetPrintValue(min);
                    minStr = f2eng(min, sigDigits);
                  }
                  if (max != TR_NO_FLOAT) {
                    max = dataType.ConvertValueToExternal(max);
                    if (userUnit)
                      max = display_format.GetPrintValue(max);
                    maxStr = f2eng(max, sigDigits);
                  }
                }

            	int numDim = val.GetArrayId().GetNumDimensions();
            	if (numDim <= 1) {
                    if (numPoints <= 1)
                    	buf.sprintf("%s%s[%d]",  EV_NS(minStr), EV_NS(dType), numPoints);
                    else {
                        if (val.GetArrayId().MultiSiteEnabled())
                          numPoints = val.GetArrayId().GetNumPointsInSite(sn);
                    	buf.sprintf("%s%s .. %s%s[%d]",  EV_NS(minStr), EV_NS(dType),
                                    EV_NS(maxStr), EV_NS(dType), numPoints);
                    }
            	}
            	else {
                // it seems unlikely that we'd have only 1 data point for a
                // multi-dim array - but stranger things have happened...
                    if (numPoints <= 1)
                    	buf.sprintf("%s%s",  EV_NS(minStr), EV_NS(dType));
                    else
                    	buf.sprintf("%s%s .. %s%s",  EV_NS(minStr), EV_NS(dType),
                                    EV_NS(maxStr), EV_NS(dType));
                
                    for (int i = 0; i < val.GetArrayId().GetNumDimensions(); i++)
                        buf.concatSprintf("[%d]", val.GetArrayId().GetNumPoints(i));
            	}
            }
        }
        else
            buf.sprintf("INVALID ARRAY");
      }
      break;
      
      case EXPR_NONE:
         if (IsStatusFlagSet (JAMMED))
            buf.sprintf("%g", val.GetValue());
         else
            buf.sprintf(EXPR_BAD_VALUE_STRING);
         break;
         
      case EXPR_ENUM:
      buf.sprintf("%s%s", EV_NS(ev_EnumTypeName (result_type.GetEnumIndex ())),
               EV_NS(ev_EnumGetElement (result_type.GetEnumIndex (), ev_EnumValueLookup (result_type.GetEnumIndex (), (int) val.GetValue()))));
      break;
      
      case EXPR_PAT_LABEL:
      {
         EV_Plid plid (int (val.GetValue()));

	 int Offset = plid.SrcVector (EVL_UseAsStart);

	 if (Offset > 0)
             buf.sprintf("%s+%d", EV_NS(plid.PatObjName ()), Offset);
	 else
             buf.sprintf("%s", EV_NS(plid.PatObjName ()));
      }
      break;
      
      case EXPR_SHMPTR: {
      const char *str = val.GetBaseSharedObjectPtr()->to_cmd_line ();
      buf.sprintf("%s", EV_NS(str) );
      break;
      }

      case EXPR_OBJECT_REF:
      case EXPR_ANY_OBJECT_REF:
      {
        const BaseSymbolPtr &baseSymPtr = val.GetBaseSymbolPtr();
        const char *baseSymName = baseSymPtr.IsNull() ? EXPR_NO_VALUE_STRING 
                                                      : baseSymPtr->GetFullName();
        // LimitStructs that are refs to their test id have an "@" in their name.
        // don't display that in value mode
        buf.sprintf("%s", baseSymName[0] == '@' ? baseSymName + 1 : baseSymName);
        break;
      }
      case EXPR_OUTPUT_REF:
      case EXPR_ANY_OUTPUT_REF:
      {
        const char *name = val.GetString();
        if (name == nullptr)
            name = EXPR_NO_VALUE_STRING;
        buf.sprintf("%s", name);
      }
      break;
   
      case EXPR_ANY:            // Should never be the result_type of an expression
      case EXPR_ILLEGAL_TYPE:
      default:
        buf.sprintf("%s", EXPR_BAD_VALUE_STRING);
   }

   return Submit (buf.getString());
}

// Returns a pointer to a character string. This character string will be
// overwritten in subsequent calls. 
const char *Expr::
GetValue(ValueDisplayType display,
         int significant_digits,
         ev_SiteNumber sn) const
{
   if (!IsStatusFlagSet (JAMMED))
   {
      if (IsStatusFlagSet (JAM_ONLY))
         return EXPR_BAD_VALUE_STRING;
      // expression is Jam-only - but hasn't been Jammed.
      if ((input_str.IsNull()) || (*(char *) input_str == '\0'))
         return NULL;
      if (NeedsEval (sn))
      {
         Expr* this_ptr = (Expr*)this; 
         this_ptr->SetInternalValue (GetValueNotify (sn), sn);
      }
      if (result_type.GetType () == EXPR_NONE)
         return EXPR_BAD_VALUE_STRING;
   }

   return ValueFormat (GetInternalValue (sn), display, significant_digits, sn);
}

const char *Expr::
GetValueConst (ValueDisplayType display, ev_SiteNumber sn) const
{
   if (!IsStatusFlagSet (JAMMED))
   {
      if (IsStatusFlagSet (JAM_ONLY))
         return EXPR_BAD_VALUE_STRING;
      // expression is Jam-only - but hasn't been Jammed.
      
      if ((input_str.IsNull()) || (*(char *) input_str == '\0'))
         return NULL;
      if (result_type.GetType () == EXPR_NONE)
         return EXPR_BAD_VALUE_STRING;
   }
   return ValueFormat (GetInternalValue (sn), display, 0, sn);
}

double Expr::
GetValueConst(ev_SiteNumber sn) const
{
   if (result_type.GetType() == EXPR_STRING)
      return TR_NO_FLOAT;
   
   if (!IsStatusFlagSet (JAMMED))
   {
      if (IsStatusFlagSet (JAM_ONLY))
         return BAD_FLOAT_NUMBER; // expr is jam only, but not jammed
      if (result_type.GetType () == EXPR_NONE)
         return BAD_FLOAT_NUMBER;
   }
   return GetInternalValue(sn).GetValue();
}


double Expr::
GetValue (ev_SiteNumber sn) const
{
   const ExprValueType& expr = GetValueFast(sn);
   double rval = expr.GetValue();
   return rval;
}

double Expr::
GetMCLValue(ev_SiteNumber sn) const
{
    return GetValue(sn);
}

int Expr::
GetIntValue(ev_SiteNumber sn) const
{
   return GetValueFast(sn).GetIntValue(GetFundementalType());
}


bool Expr::GetUnsignedValue(unsigned32 &uval, ev_SiteNumber sn) const
{
  // For floats and ints, their "bad value", TR_NO_FLOAT and TR_NO_INT respectively,
  // is a very large float/int, but still a valid float/int. We can get away with
  // this because of how unlikely it is that anyone will actually need their
  // float/int to have precisely those large values. 
  // But with unsigned, since it is likely to be used for a bit field, there is
  // really no valid unsigned value that we can consider the "bad value".
  // Since TR_NO_FLOAT is outside the unsigned range, I am going to use that.
  // And that means this function has to return a status when the value is bad
  // and not return any unsigned value for that case.
  bool goodVal = false;
  if (GetFundementalType() == EXPR_UNSIGNED) {
    const ExprValueType &val = GetValueFast(sn);
    if (val.GetValue() != TR_NO_FLOAT) {
      uval = val.GetUnsignedValue();
      goodVal = true;
    }
  }
  return goodVal;
}


EV_Plid Expr::
GetPlid (ev_SiteNumber sn) const
{
   ExprFundementalType FundementalType = GetFundementalType ();

   EV_ASSERT1 ((FundementalType == EXPR_PAT_LABEL) || (FundementalType == EXPR_NONE),
               "Expr::GetPlid() Illegal Type: %s", GetType ());
   if (FundementalType == EXPR_PAT_LABEL)
   {
      int val = GetIntValue (sn);
      return EV_Plid (val);
   }
   else
   {
      EV_Plid result;
      return result;
   }
}

EV_Pgid Expr::
GetPgid (ev_SiteNumber sn) const
{
   ExprFundementalType FundementalType = GetFundementalType ();

   EV_ASSERT1 ((FundementalType == EXPR_PIN) || (FundementalType == EXPR_NONE),
               "Expr::GetPgid() Illegal Type: %s", GetType ());
   if (FundementalType == EXPR_PIN)
   {
      int val = GetIntValue (sn);
      return EV_Pgid (val);
   }
   else
   {
      EV_Pgid result;
      return result;
   }
}


ev_ArrayId Expr::GetArrayId(ev_SiteNumber sn) const
{
   ExprFundementalType FundementalType = GetFundementalType ();

   EV_ASSERT1 ((FundementalType == EXPR_ARRAY) || (FundementalType == EXPR_NONE),
               "Expr::GetArrayId() Illegal Type: %s", GetType ());
   
   if (FundementalType == EXPR_ARRAY)
      return GetValueFast(sn).GetArrayId();

   return ev_ArrayId(FALSE);
}

//------------------------------------------------------------------------------
const char* Expr::GetStringValue( ev_SiteNumber the_site ) const
{
   ExprFundementalType FundementalType = GetFundementalType();
   EV_ASSERT1( ( FundementalType == EXPR_STRING ) || ( FundementalType == EXPR_NONE ) || ( FundementalType == EXPR_ANY_OUTPUT_REF ) || ( FundementalType == EXPR_OUTPUT_REF ),
	       "Expr::GetStringValue() Illegal Type: %s", GetType() );

   if( FundementalType == EXPR_NONE ) return NULL;

   const ExprValueType& expr = GetValueFast( the_site );

   // If this is a TR_NO_FLOAT as a result, with offset zero, the dref() will
   // return NULL
   return expr.GetString();
}

//------------------------------------------------------------------------------
const char* Expr::GetEnumValueOnly(ev_SiteNumber sn) const
{
  if (GetFundementalType() != EXPR_ENUM) 
    return NULL;

  EV_String buf;
  int enumIndex = result_type.GetEnumIndex();
  if (sn == ev_AllSites && IsStatusFlagSet (MULTI_VALUED)) {
    ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      const char *val = 
        ev_EnumGetElement(enumIndex, ev_EnumValueLookup(enumIndex, GetIntValue(site)));
      buf.concatSprintf("%s,", val == NULL ? "??" : val);
    }
    if (buf[buf.length()-1] == ',')
      buf.removeTail(1);
  }
  else {
    const char *val = 
      ev_EnumGetElement(enumIndex, ev_EnumValueLookup(enumIndex, GetIntValue(sn)));
    buf.sprintf("%s", val == NULL ? "??" : val);
  }

  return Submit(buf.getString());
}


//------------------------------------------------------------------------------
BaseSymbolPtr Expr::GetObjectRefValue(ev_SiteNumber sn) const
{
  BaseSymbolPtr ptr;

  if (result_type.IsObjectRef()) {
    const ExprValueType& exprVal = GetValueFast(sn);
    ptr = exprVal.GetBaseSymbolPtr();
  }

  return ptr;
}



//------------------------------------------------------------------------------
const char* Expr::GetObjectRefExprStr(const char *exprStr) const
{
  if (exprStr == NULL  ||  *exprStr == '\0')
    return exprStr;

  bool haveName = false;

  int exprStrLen = strlen(exprStr);

  // see if we have a positive integer
  bool haveInt = true;
  for (int i = 0; i < exprStrLen  &&  haveInt; i++) {
    if (!isdigit(exprStr[i]))
      haveInt = false;
  }

  // if not an int, see if we have a name 
  // can't begin with a number, so check that first
  if (!haveInt  &&  isalpha(exprStr[0]))  haveName = true;
  for (int i = 1; i < exprStrLen && haveName; i++) {
    if (!isalnum(exprStr[i])  &&  exprStr[i] != '_')
      haveName = false;
  }

  const char *newExprStr = exprStr;

  if ((haveName || haveInt)  && 
      (result_type.IsObjectRef()  ||  !IsStatusFlagSet(FIXED_TYPE))) {
    EV_String newStr;
    BaseSymbol *baseSym = NULL;
    if (haveName) {
      baseSym = TR_FindSymbol(exprStr);
      if (baseSym != NULL) {
        // add ObjectRef syntax
        // If this is a EVO_Parameter, then how do I know if they want the
        // parameter's value or they want an object reference to the param?
        if (baseSym->GetType() == EV_PARAM) {
          // only add the & if this expr knows it is an object ref to a param
          // and if the param itself is not an object ref to a param
          if (result_type.IsObjectRef()  &&  
              result_type.GetObjectGroupType() == EV_PARAM) {
            const ExprType &paramType = ((EVO_Parameter*)baseSym)->GetParameterType();
            if (!(paramType.IsObjectRef() && paramType.GetObjectGroupType() == EV_PARAM))
              newStr.sprintf("&%s", exprStr);
          }
        }
        else if (baseSym->GetType() == EV_TEST_OPTIONS) { // similar issue for OpVars
          // only add the & if this expr knows it is an object ref to an opvar
          // and if the opvar itself is not an object ref to an opvar
          if (result_type.IsObjectRef()  &&  
              result_type.GetObjectGroupType() == EV_TEST_OPTIONS) {
            Expr *opVarExpr = ((EVO_Option*)baseSym)->GetContent();
            if (opVarExpr  &&  
                !(opVarExpr->GetExprType().IsObjectRef() &&
                  opVarExpr->GetExprType().GetObjectGroupType() == EV_TEST_OPTIONS))
              newStr.sprintf("&%s", exprStr);
          }
        }
        else if (baseSym->GetType() == EV_PIN  ||  baseSym->GetType() == EV_PIN_GROUP) {
          if (result_type.IsObjectRef() &&
              result_type.GetObjectGroupType() == baseSym->GetType())
            newStr.sprintf("&%s", exprStr);
        }
        else
          newStr.sprintf("&%s", exprStr);
      }
    }
    else if (result_type.GetObjectGroupType() == EV_LIMIT_STRUCT) { 
      // only add "@" to integers for known LimitStructs
      newStr.sprintf("@%s", exprStr);
      baseSym = TR_FindSymbol(newStr.getString());
    }
    if (baseSym != NULL && !newStr.isEmpty())
      newExprStr = EV_Buffer::Submit(newStr.getString());
  }

  return newExprStr;
}


//------------------------------------------------------------------------------
void Expr::
FixType (const ExprType & new_type, bool resetSysDefaulted)
{
   CHECK_SHM_SEMAPHORE;


   if (IsStatusFlagSet(FIXED_TYPE)) {
     // I only expect to be here for code that predates adding the ability to specify 
     // multiple types. So make sure and ignore request otherwise.
     if (GetNumFixedTypes() > 1)
       return;
   }

   if (resetSysDefaulted )
     ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   if (new_type.GetType () != EXPR_ANY)
      // There can be two interpretations if a user calls FixType(EXPR_ANY). 1)
      // Let the expression be set to any type, but this type becomes fixed and
      // can't be subsequently changed. 2) The type isn't fixed (this makes some
      // sense if the routine calling FixType() is passed in the new_type as an
      // argument). Presently taking the 2nd interpretation.
   {
      if (GetNumFixedTypes() == 0)
         fixedTypes[0] = new(BASE_SHARED_SHMINFO) ExprType();
      ExprType *newFixedType = fixedTypes[0].dref();
      (*newFixedType) = new_type;
      result_type = new_type;

      SetStatusFlag (ExprStatusType (FIXED_TYPE | NEEDS_EVAL | NEEDS_PARSE));
   }
   else
   {
      ResetStatusFlag(FIXED_TYPE);
      ClearFixedTypes();
   }
}

void Expr::
FixType (const ExprFundementalType new_type, bool resetSysDefaulted)
{
  FixType(ExprType(new_type), resetSysDefaulted);
}


void Expr::
FixType (const char *new_units, bool resetSysDefaulted)
{
  FixType(ExprType(new_units), resetSysDefaulted);
}


int Expr::GetNumFixedTypes() const
{
  return fixedTypes.LargestDefined() + 1;
}

bool Expr::AddFixedType(const ExprType &newType)
{
  // This means clear the fixed types -- call FixType to do the bookeeping
  if (newType.GetType () == EXPR_ANY) {
    FixType(newType);
    return true;
  }

  int numTypes = GetNumFixedTypes();

  // if this is the first type added, then set the result_type
  if (numTypes == 0) {
    result_type = newType;
  }
  else {
    // new type must have the same fundemental type as everything else
    const ExprType *firstType = GetArrayType(0);
    if (firstType == NULL  ||  // Note: should never be NULL so something is wrong
        firstType->GetType() != newType.GetType())
      return false;
  }

  ExprType *newFixedType = new(BASE_SHARED_SHMINFO) ExprType(newType);
  fixedTypes[numTypes] = newFixedType;

  SetStatusFlag (ExprStatusType (FIXED_TYPE | NEEDS_EVAL | NEEDS_PARSE));

  return true;
}

const ExprType* Expr::GetArrayType(int which) const
{
  if (which >=0  &&  which < GetNumFixedTypes())
    return fixedTypes[which].dref();
  else
    return NULL;
}

const ExprTypeArray& Expr::GetFixedTypes() const
{
  return fixedTypes;
}

void Expr::ClearFixedTypes()
{
  int numTypes = GetNumFixedTypes();
  for (int i = 0; i < numTypes; i++) {
    ExprType *thisType = fixedTypes[i].dref();
    fixedTypes[i].SetNull();
    delete thisType;
  }
}

void Expr::
SetPersistance (ExprPersistanceType persist) const
{
   Expr* TMP = (Expr*)this; 
   if (persist == PERSIST_NONE)
      TMP->ResetStatusFlag (LIMITED_PERSISTANCE);
   else
      TMP->SetStatusFlag (ExprStatusType (LIMITED_PERSISTANCE));

   TMP->persistance_index = persist;
}

ExprPersistanceType Expr::
GetPersistance () const
{
   if (IsStatusFlagSet (LIMITED_PERSISTANCE))
      return persistance_index;
   else
      return PERSIST_NONE;
}

const char *Expr::
GetType () const
{
   CHECK_SHM_SEMAPHORE;

   return result_type.PrintType ();
}

const char *Expr::
GetUnit () const
{
   CHECK_SHM_SEMAPHORE;

   return result_type.PrintUnit ();
}

const ExprValueType& Expr::
GetValueNotify (ev_SiteNumber sn) const
{
   WNQueue SetupNotify (__FILE__, __LINE__);
   Evaluate (sn);
   const ExprValueType & result = GetInternalValue (sn);

   return result;
}

const char *Expr::
Id () const
{
   EV_String buf;

      const char *get_string = GetString ();
      if (get_string == NULL)
         get_string = "";

      /* diana, 12/14/2012 stop doing this -- Id should not have any side-effects and
         this will evaluate if it NEEDS_EVAL
      const char *get_value = GetValueConst (NATURAL_FORMAT);
      if (get_value == NULL)
         get_value = "";
      buf.sprintf("[Expr(%s)=%s, %s]", get_string, get_value, to_cmd_line ());
      */

      buf.sprintf("[Expr(%s), %s]", get_string, to_cmd_line ());

   return Submit (buf.getString());
}

boolean Expr::
NeedsEval (ev_SiteNumber sn) const
{
   if (IsStatusFlagSet (MULTI_VALUED))
      if (multi_values.NeedsEval (sn))
         return ev_True;

   if (IsStatusFlagSet(LIMITED_PERSISTANCE))
   {
      if (EV_CURTP->GetPersistance(persistance_index) > GetTransactionCount())
         return ev_True;
   }

   if (IsStatusFlagSet(VOLATILE_EXPR)
       && (GetProcessType() == EXPR_PROC_EXEC))
   {
      return ev_True;
   }

   return boolean (IsStatusFlagSet (NEEDS_EVAL) || NeedsParse ());
}

void Expr::
SetNeedsEval(boolean dependents_only)
{
      if (!dependents_only)
	SetStatusFlag(NEEDS_EVAL);
      MarkDependents(NEEDS_EVAL);
   }

void Expr::
SetNeedsParse(boolean dependents_only)
{
      if (!dependents_only)
	SetStatusFlag(NEEDS_PARSE);
      MarkDependents(NEEDS_PARSE);
   }

boolean Expr::
DifferentValue (ev_SiteNumber sn, const ExprValueType & Value) const
{
   if (IsStatusFlagSet (MULTI_VALUED))
      return boolean(!multi_values.ValuesCompare (sn, Value));
   else
      return boolean (GetInternalValue(sn) != Value);
}

const ev_SiteNumber *Expr::
GetSiteList (ev_SiteNumber sn, ev_SiteNumber buffer[2]) const
{
   if ((sn == ev_AllSites) && IsStatusFlagSet (MULTI_VALUED))
   {
      return EV_CURTP -> GetLoadedSites ().GetSiteList ();
   }
   else
   {
      if (sn == ev_AllSites)
	 sn = 1;
      buffer[0] = sn;
      buffer[1] = ev_NoSite;
      return buffer;
   }
}

void Expr::
DoTheMultiConversion()
    // LTXun04909
    // This is code that was split out from ConvertToMultiValued so that it can
    // be called from within DoTheMark in the case of an expression being marked 
    // as MULTI_VALUED.
    //
    // The basic problem is a design/implementation flaw in multisite
    // expressions. Like VOLATILE and RUNTIME_VARIANT expressions, if an
    // expression is multivalued, all of its descendents are also. But the code
    // that converts expressions to be MULTI_VALUED (see ConvertToMultivalued
    // below) used to not mark its descendents multivalued, but rather only mark 
    // them as NEEDS_PARSE. This would cause a problem if an operation (see
    // Expr::Jam(const Expr& other, const ev_SiteInfo& info)) needs to know if
    // an expression is multisite and calls IsStatusFlagSet() to find out. In
    // this case, the expression knows it needs to reparse, but doesn't know
    // that it's multivalued, so the wrong things happen.
    //
    // In order to fix this problem, now we mark the descendents with
    // MULTI_VALUED as weel as NEEDS_PARSE, and in the DoTheMark() code, if
    // we're converting an expression from single-valued to multivalued, we call 
    // DoTheMultiConversion() to make sure that the expression gets set up
    // properly to be a multivalued expression.
{
    SetStatusFlag (MULTI_VALUED);
    ExprValueType old_value = value; 
    for (const ev_SiteNumber *site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
         *site_list != ev_NoSite;
         site_list++)
    {
        SetInternalValue (old_value, *site_list, FALSE);
    }

    // SPR145561, because of the changes made in the handling of the multi-site
    // transaction counts in SPR141649 need to strobe the multi-site transaction
    // count after this conversion so that the sites will re-evaluate the next time
    // their values are asked for
    multi_values.StrobeTransactionCount(1, true);
}

void Expr::
ConvertToMultivalued ()
{
    if ((!IsStatusFlagSet (MULTI_VALUED))
        && (EV_CURTP -> GetOverallLoadedSites ().GetMaxSite () > 1))
    {
        DoTheMultiConversion();

	// diana, 3/24/2004, spr 84404 -- stop setting NEEDS_PARSE for multi-value
	// conversions -- see spr for more details.
        MarkDependents (ExprStatusType(MULTI_VALUED));
        // Dependents must recognize that this is
        // now a multi-valued expression

        // 8/2013, SPR149366
        // Added check for EVAL_CYCLE_MARK status flag.  If this is set then we are
        // in the middle of evaluating this expression via Evaluate's call to
        // Reparse, and then Parse's call to ConvertToMultivalued.  We cannot update
        // the dependents right now because UpdateDependents will see that this expr
        // still NeedsEval (because that isn't finished yet), and it will call
        // Evaluate which will cause a Circular Expression fault.
        if ((GetProcessType() == EXPR_PROC_UI)
            && (IsEager() == TRUE)
            && !IsStatusFlagSet (EVAL_CYCLE_MARK))
        {
            UpdateDependents ();
        }
       
    }
}


void Expr::ConvertToSinglevalued()
{
  if (IsStatusFlagSet (MULTI_VALUED)) {

    ResetStatusFlag (MULTI_VALUED);

    // Tell the dependents to convert -- they will have to check all their other
    // ancestors as part of this process -- that is why this is a separate function
    int dependents_size = dependents.GetSize ();
    for (int dependents_index = 0; dependents_index < dependents_size; dependents_index++) {
      Expr *ep = dependents[dependents_index].dref ();
      if (ep && ep->parsed_as_multi)
        ep->Reparse(PARSE_RUN);  //it might not parse_as_multi now so reparse it and see
      if (ep && !ep->parsed_as_multi && !ep->IsStatusFlagSet(OUTPUT_EXPR)) {
        ep->AncestorConvertedToSV();
      }
    }
  }
}


void Expr::AncestorConvertedToSV() 
{
  // loop through all the ancestors to see if there are still any MV ones
  bool foundMV = false;
  int numAnc = NumberDirectAncestors();
  Expr *anc = NULL;
  for (int ancIndex = 0; !foundMV  && ancIndex < numAnc; ancIndex++) {
    anc = GetDirectAncestor(ancIndex);
    if (anc != NULL)
      foundMV = anc->IsStatusFlagSet(MULTI_VALUED);
  }
  if (!foundMV)
    ConvertToSinglevalued();
}


void Expr::
ResetNeedsEvalFlag ()
{
   if (IsStatusFlagSet (NEEDS_EVAL))
   {
      ResetStatusFlag (NEEDS_EVAL);
   }
}

void Expr::
dbx_DebugDump () const
{
   DebugDump (stderr);
}


void Expr::
DebugDump (FILE * fout, int indent) const
{
   char indent_string[80];

   strcpy (indent_string, BaseSharedObject::Indent (indent));

   fprintf (fout, "%sDump of Expr object %s\n", EV_NS(indent_string), EV_NS(Id ()));

      int num_names = NumNames ();
      for (int name_index = 0; name_index < num_names; name_index++)
         fprintf (fout, "%sName[%d]=%s\n", EV_NS(indent_string), name_index, EV_NS(GetName (name_index, TRUE)));

      fprintf (fout, "%sExprId=%3d\tArrayId=%3d\tmy_parent:\t%20s", 
               EV_NS(indent_string), int (my_expr_id), int (my_expr_array_id), EV_NS(my_parent.to_cmd_line ()));
      BaseSymbol *symbol = GetBaseSymbol ();
      fprintf (fout, "\t(%p)", symbol);
      fprintf (fout, "\t%s\n", EV_NS((symbol != NULL ? symbol -> GetFullName () : "<NULL>")));

      if (GetFundementalType () == EXPR_STRING)
         fprintf (fout, "%svalue.sm_string=%s, %s\n", EV_NS(indent_string), EV_NS(value.StringToCmdLine ()), EV_NS(value.GetString()));
      else if (GetFundementalType () == EXPR_ARRAY) {
          fprintf (fout, "%sEXPR_ARRAY values =\n", EV_NS(indent_string));
          value.GetArrayId().DebugDump(fout, indent + 1);
      }
      else
          fprintf (fout, "%svalue.f=%g\n", EV_NS(indent_string), value.GetValue());
      fprintf (fout, "%smulti_values:\n", EV_NS(indent_string));
      multi_values.DebugDump (fout, indent + 1);
      fprintf (fout, "%sTransactionCount=%" __PRI64_PREFIX "d (system=%" __PRI64_PREFIX "d)\n", EV_NS(indent_string), TransactionCount.GetInt64(), ev_ExprGetTransactionCount ().GetInt64() );//32_to_64_porting
      fprintf (fout, "%sGetChangedValueTransactionCount=%d\n", EV_NS(indent_string), GetChangedValueTransactionCount);

      fprintf (fout, "%sinput_str:\t%20s", EV_NS(indent_string), EV_NS(input_str.to_cmd_line ()));
      fprintf (fout, "\t(%p)", input_str.dref ());
      fprintf (fout, " ->%s<-\n", EV_NS((char *) input_str));

      fprintf (fout, "%soutput_ref_display_str:\t%20s", EV_NS(indent_string), EV_NS(output_ref_display_str.to_cmd_line ()));
      fprintf (fout, "\t(%p)", output_ref_display_str.dref ());
      fprintf (fout, " ->%s<-\n", EV_NS((char *) output_ref_display_str));

      fprintf (fout, "%srpn:\t\t%20s", EV_NS(indent_string), EV_NS(rpnList.to_cmd_line ()));
      fprintf (fout, "\t(%p)", rpnList.GetListPtr());
      fprintf (fout, " ->%s<-\n", EV_NS(GetRpn ()));

      fprintf (fout, "%sstatus=%04x:\n", EV_NS(indent_string), status);
      fprintf (fout, "%s%s\n", EV_NS(indent_string), EV_NS(StatusFlagNames ()));
      fprintf (fout, "%sNeedsEval()=%s\tNeedsParse()=%s\n", EV_NS(indent_string), EV_NS(BooleanName (NeedsEval ())), EV_NS(BooleanName (NeedsParse ())));

      fprintf (fout, "%sattribute=%d\n", EV_NS(indent_string), GetAttribute ());

      fprintf (fout, "%sParseType: ", EV_NS(indent_string));
      if (parseType.IsNull())
        fprintf (fout, "is not set\n");
      else {
        fprintf (fout, "\n");
        parseType->DebugDump (fout, indent + 1);
      }

      fprintf (fout, "%sResultType:\n", EV_NS(indent_string));
      result_type.DebugDump (fout, indent + 1);

      fprintf (fout, "%sFixedTypes: \n", EV_NS(indent_string));
      if (GetNumFixedTypes() == 0) 
        fprintf (fout, "there are no fixed types\n");
      else {
        for (int i = 0; i < GetNumFixedTypes(); i++)
          fixedTypes[i]->DebugDump (fout, indent + 1);
      }

      fprintf (fout, "%sdependents length=%d\n", EV_NS(indent_string), dependents.GetSize ());
      int ii = 0;
      for (ii = 0; ii < dependents.GetSize (); ii++)
         if (dependents[ii].dref () != NULL)
            fprintf (fout, "%s\t%d:\t%20s\n", EV_NS(indent_string), ii, EV_NS((dependents[ii].dref ()) -> Id ()));


      fprintf (fout, "%sEV_CURTP->GetPersistance(%d)=%" __PRI64_PREFIX "d\n", EV_NS(indent_string), persistance_index, EV_CURTP -> GetPersistance (persistance_index).GetInt64() );//32_to_64_porting

      fprintf (fout, "%sassigned_by list length=%d\n", EV_NS(indent_string), assigned_by.GetSize ());
      for (ii = 0; ii < assigned_by.GetSize (); ii++)
         if (!assigned_by[ii].IsNull())
            fprintf (fout, "%s\t%d:\t%20s\n", EV_NS(indent_string), ii, EV_NS(((Expr *) assigned_by[ii].dref ()) -> Id ()));

      fprintf (fout, "%sJamType:\n", EV_NS(indent_string));
      jam_type.DebugDump (fout, indent + 1);

      fprintf (fout, "%sStatic data: mark_count=%d, mark_nesting=%d, process_type=%d (%s), process_type_unisonif=%d (%s), DisplaySite=%d, DisplayMode=%s\n", EV_NS(indent_string),
               mark_count, mark_nesting, process_type, EV_NS(Name (process_type)),
               process_type_unisonif, EV_NS(Name(process_type_unisonif)),
               DisplaySite, EV_NS(Name (DisplayMode)));
      fprintf (fout, "%sIsEager=%s, IsOutputExpr=%s\n", EV_NS(indent_string),
               EV_NS(BooleanName(IsEager())),
               EV_NS(BooleanName(IsStatusFlagSet(OUTPUT_EXPR))));

   fprintf(fout, "%sdisplay_format = ", EV_NS(indent_string));
   display_format.DebugDump(fout);
   fprintf(fout, "\n");
   
   fprintf(fout, "%sInherited status: %s %s\n", EV_NS(indent_string), 
           IsInherited() ? "is inherited from: " : "is not inherited",
           IsInherited() ? GetInheritsFrom()->to_cmd_line(): "");
   for (int fromIndex = 0; fromIndex < NumInheritsFromMe(); fromIndex++) {
     if (fromIndex == 0)
       fprintf(fout, "%sThe following %d expr inherit from me: \n", 
               EV_NS(indent_string), NumInheritsFromMe());
     fprintf(fout, "%s%s\n", BaseSharedObject::Indent (indent+1),
             GetInheritsFromMe(fromIndex)->to_cmd_line());
   }

   int numCtx = exprContextTrackers.LargestDefined() + 1;
   fprintf(fout, "%sNumber of ContextTrackers is %d\n", EV_NS(indent_string), numCtx);
   for (int ctxIndex = 0; ctxIndex < numCtx; ctxIndex++) {
     UTL_ExprContextID *ctx = exprContextTrackers[ctxIndex].dref();
     if (ctx != NULL) {
       fprintf(fout, "%sContext[%d] depends on specs: ", BaseSharedObject::Indent (indent+1), ctxIndex);
       int numSpecs = ctx->GetNumSpecs();
       for (int specIdx = 0; specIdx < numSpecs; specIdx++)
         fprintf(fout, "%s ", ctx->GetSpecName(specIdx));
       fprintf(fout, "\n");
     }
   }

   fprintf (fout, "%sEnd of Expr::DebugDump()\n", EV_NS(indent_string));

}				       /* Expr::DebugDump() */

const char *Expr::
StatusFlagNames () const
{
   char buffer[1000];
   buffer[0] = '\0';
   if (status & JAMMED)
      strcat (buffer, "Jammed ");
   if (status & JAM_ONLY)
      strcat (buffer, "JamOnly ");
   if (status & NEEDS_EVAL)
      strcat (buffer, "NeedsEval ");
   if (status & VOLATILE_EXPR)
      strcat (buffer, "Volatile ");
   if (status & NEEDS_PARSE)
      strcat (buffer, "NeedsParse ");
   if (status & BAD_STRING)
      strcat (buffer, "BadString ");
   if (status & UNRESOLVED)
      strcat (buffer, "Unresolved ");
   if (status & RUN_TIME_VARIANT)
      strcat (buffer, "RTV ");
   if (status & CYCLE_MARK)
      strcat (buffer, "CycleMark ");
   if (status & ATTRIBUTE_MARK)
      strcat (buffer, "AttributeMark ");
   if (status & EXPR_STATUS_SPARE1)
      strcat (buffer, "Spare1 ");
   if (status & FIXED_TYPE)
      strcat (buffer, "FixedType ");
   if (status & OUTPUT_EXPR)
      strcat (buffer, "Output ");
   if (status & FORCE_PUBLIC_DISPLAY)
      strcat (buffer, "ForcePublic ");
   if (status & REDUCIBLE)
      strcat (buffer, "Reducible ");
   if (status & SYSTEM_DEFINED_TYPE)
      strcat (buffer, "SDT ");
   if (status & SYSTEM_DEFAULTED_VALUE)
      strcat (buffer, "SDV ");
   if (status & FIXED_VALUE)
      strcat (buffer, "FixedValue ");
   if (status & HAS_POUND)
      strcat (buffer, "HasPound ");
   if (status & LIMITED_PERSISTANCE)
      strcat (buffer, "Ltd.Persist ");
   if (status & JAMMED_TYPE)
      strcat (buffer, "JammedType ");
   if (status & REDUCE_MARK)
      strcat (buffer, "ReduceMark ");
   if (status & HAS_ASSIGN_TO)
      strcat (buffer, "HasAssignTo ");
   if (status & HAS_VALUE_REF)
      strcat (buffer, "HasValueRef ");
   if (status & EVAL_CYCLE_MARK)
      strcat (buffer, "EvalCycleMark ");
   if (status & DEFINED_MULTI_VALUED)
      strcat (buffer, "DefinedMultiValued ");
   if (status & MULTI_VALUED)
     strcat (buffer, "MultiValued ");
   if (status & INHERITED)
     strcat (buffer, "Inherited ");
   if (status & FIXED_LIMITED_PERSISTANCE)
      strcat (buffer, "FixedLtd.Persist ");
   if (status & SELECTED_SPEC_EXPR)
      strcat(buffer, "SelectedSpecExpr ");
   if (status & USER_SPEC_EXPR)
      strcat(buffer, "UserSpecExpr ");
   if (status & FIXED_RUNTIME_VARIANT)
      strcat(buffer, "FixedRTV ");
   return Submit (buffer);
};

int Expr::
GetNumberOfExpressions (void)
{
   return EV_CURTP ? EV_CURTP -> GetNumberOfExpressions () : -1;
}

void Expr::
IncNumberOfExpressions (void)
{
   if (EV_CURTP)
      EV_CURTP -> IncNumberOfExpressions ();
}

void Expr::
DecNumberOfExpressions (void)
{
   if (EV_CURTP)
      EV_CURTP -> DecNumberOfExpressions ();
}

ExprEnumArray *Expr::
GetExprEnumList (void)
{
   if (EV_CURTP)
      return &(EV_CURTP -> GetExprEnumList ());
   // C++ doesn't allow me to use the conditional operator here!? (DVO 5/8/92) 
   else
      return NULL;
}

ExprAttributeType Expr::
GetAttribute (void)
{
   return EV_CURTP ? EV_CURTP -> GetExprAttribute () : EXPR_NO_ATTRIBUTE;
}

void Expr::
SetAttribute (ExprAttributeType attribute) const
{
   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   ResetAttribute (FALSE);

   tr_assert (EV_CURTP);
   EV_CURTP -> SetExprAttribute (attribute);
   switch (attribute)
   {
      case EXPR_DESCENDENTS:
      MarkDependents (ATTRIBUTE_MARK);
      EV_CURTP -> SetLastAttributeExpr (*this);
      break;
      
      case EXPR_ANCESTORS:
      MarkAncestors (ATTRIBUTE_MARK);
      EV_CURTP -> SetLastAttributeExpr (*this);
      break;
      
      case EXPR_TOOL_EXPR:
      EV_CURTP -> SetLastAttributeExpr (*this);
      break;
      
      case EXPR_JAMMED:
      case EXPR_ERROR:
      case EXPR_VOLATILE_EXPR:
      case EXPR_RUN_TIME_VARIANT:
      case EXPR_CONSTANT:
      case EXPR_RESOLVED:
      case EXPR_UNPARSED:
      case EXPR_RUN_TIME_INVARIANT:
      case EXPR_JAM_ONLY:
      case EXPR_MULTI_VALUED:
      case EXPR_DEFINED_MULTI_VALUED:
      case EXPR_NO_ATTRIBUTE:
      EV_CURTP -> SetLastAttributeExpr (ExprPtr::SHMNULL());
      break;
      
      default:
      EV_ASSERT2 (0, "Expr::SetAttribute() Unknown attribute parameter! (%d) %s", attribute, id ());
      break;
   }
   EV_CURTP -> GlobalUpdate (EV_EXPR_ATTR_CHANGE);
}

void Expr::
ResetAttribute (boolean refresh_tools) const
{
   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   tr_assert (EV_CURTP);
   Expr *ptr = EV_CURTP -> GetLastAttributeExpr ().dref ();
   switch (EV_CURTP -> GetExprAttribute ())
   {
      case EXPR_DESCENDENTS:
      if (ptr)
         ptr -> UnmarkDependents (ATTRIBUTE_MARK);
      break;
      
      case EXPR_ANCESTORS:
      if (ptr)
         ptr -> UnmarkAncestors (ATTRIBUTE_MARK);
      break;
      
      case EXPR_TOOL_EXPR:
      case EXPR_JAMMED:
      case EXPR_ERROR:
      case EXPR_VOLATILE_EXPR:
      case EXPR_RUN_TIME_VARIANT:
      case EXPR_CONSTANT:
      case EXPR_RESOLVED:
      case EXPR_UNPARSED:
      case EXPR_RUN_TIME_INVARIANT:
      case EXPR_JAM_ONLY:
      case EXPR_MULTI_VALUED:
      case EXPR_DEFINED_MULTI_VALUED:
      case EXPR_NO_ATTRIBUTE:
      break;
      
      default:
      break;
   }
   EV_CURTP -> SetExprAttribute (EXPR_NO_ATTRIBUTE);
   EV_CURTP -> SetLastAttributeExpr (ExprPtr::SHMNULL());
   if (refresh_tools)
      EV_CURTP -> GlobalUpdate (EV_EXPR_ATTR_CHANGE);
}

boolean Expr::
IsAttributeSet () const
{
   tr_assert (EV_CURTP);
   switch (EV_CURTP -> GetExprAttribute ())
   {
      case EXPR_DESCENDENTS:
      case EXPR_ANCESTORS:
      if (this == (Expr *) EV_CURTP -> GetLastAttributeExpr ().dref ())
         return FALSE;
      else
         return IsStatusFlagSet (ATTRIBUTE_MARK);
      
      case EXPR_JAMMED:
      return IsStatusFlagSet (JAMMED);
      
      case EXPR_ERROR:
      return IsStatusFlagSet (BAD_STRING);
      
      case EXPR_VOLATILE_EXPR:
      return IsStatusFlagSet (VOLATILE_EXPR);
      
      case EXPR_RUN_TIME_VARIANT:
      return boolean (IsRunTimeVariant ());
      
      case EXPR_CONSTANT:
      return IsConstant ();
      
      case EXPR_RESOLVED:
      return boolean (!NeedsParse ());
      
      case EXPR_UNPARSED:
      return IsStatusFlagSet (BAD_STRING);
      
      case EXPR_RUN_TIME_INVARIANT:
      return boolean (!IsRunTimeVariant ());
      
      case EXPR_JAM_ONLY:
      return IsStatusFlagSet (JAM_ONLY);
      
      case EXPR_TOOL_EXPR:
      return boolean (this == (Expr *)EV_CURTP->GetLastAttributeExpr().dref());
      
      case EXPR_DEFINED_MULTI_VALUED:
      return IsStatusFlagSet (DEFINED_MULTI_VALUED);
      
      case EXPR_MULTI_VALUED:
      return IsStatusFlagSet (MULTI_VALUED);
      
      case EXPR_NO_ATTRIBUTE:
      return FALSE;
      
      default:
      return FALSE;
   }
}

static struct attribute_pair
{
      const char *name;
      ExprAttributeType att_type;
}
attribute_table[] =
{
   {"Descendents"        , EXPR_DESCENDENTS},
   {"Ancestors"          , EXPR_ANCESTORS},
   {"Jammed"             , EXPR_JAMMED},
   {"Error"              , EXPR_ERROR},
   {"Volatile"           , EXPR_VOLATILE_EXPR},
   {"Run Time Variant"   , EXPR_RUN_TIME_VARIANT},
   {"Constant"           , EXPR_CONSTANT},
   {"Fully Resolved"     , EXPR_RESOLVED},
   {"Unparsed"           , EXPR_UNPARSED},
   {"Run Time Invariant" , EXPR_RUN_TIME_INVARIANT},
   {"Jam only"           , EXPR_JAM_ONLY},
   {"Active ExprTool"    , EXPR_TOOL_EXPR},
   {"MultiValued"        , EXPR_MULTI_VALUED},
   {"DefinedMultiValued" , EXPR_DEFINED_MULTI_VALUED},
   {""                   , EXPR_NO_ATTRIBUTE}
   // Use NULL for last entry
};

int Expr::
NumberDirectDescendents () const 
{
   int count = 0;
   int dependentsSize = dependents.GetSize();
   for (int index = 0; index < dependentsSize; index++)
   {
      if (dependents[index].dref () != NULL)
         count++;
   }
   return count;
}

// this routine seems silly to me, I did another version below... BB
#if like_to_loop
Expr *Expr::
GetDirectDescendent (int which) const
{
   int count = 0;
   for (int index = 0; index < dependents.GetSize (); index++)
   {
      if (dependents[index].dref () != NULL)
      {
         if (count == which)
            return dependents[index].dref ();
      }
      count++;
   }
   return NULL;
}
#endif

Expr *Expr::GetDirectDescendent (int which ) const
{
	Expr *ep = NULL;
	if( which < dependents.GetSize() )
		ep = dependents[which].dref();
	return ep;
}

int Expr::
NumberDirectAncestors () const
{
   int count = 0;

   RpnNode *rpn_list = rpnList.GetListPtr();
   if (rpn_list != NULL)
   {
      // Walk through rpn list, finding all references to other expressions.
      for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
      {
        if (rpn_list[ii].IsExprRef())
          count++;
      }
   }
   return count;
}

Expr *Expr::
GetDirectAncestor (int which) const
{
   int count = 0;
   RpnNode *rpn_list = rpnList.GetListPtr();
   if (rpn_list != NULL)
   {
      for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
         // Walk through rpn list, finding all references to other expressions. 
      {
         if (rpn_list[ii].IsExprRef())
         {
            if (count == which)
            {
               return rpn_list[ii].GetExprPtr();
            }
            count++;
         }
      }
   }
   return NULL;
}


void Expr::Inherit(Expr *expr)
{
  if (expr != NULL) {
    inheritanceMgr.Inherit(expr);

    Change(expr->GetString());

    valueIsLocal = false;
    SetStatusFlag(INHERITED);    
  }
}


void Expr::Disinherit()
{
  Expr *expr = inheritanceMgr.GetInheritsFrom();
  if (expr != NULL) {
    inheritanceMgr.Disinherit();

    // TBD - they may want the values cleared, 
    // for now just keep them and make them local
    valueIsLocal = true;
    ResetStatusFlag(INHERITED);
  }
}


bool Expr::IsInherited() const
{
  return inheritanceMgr.IsInherited();
}


const Expr* Expr::GetInheritsFrom() const
{
  return inheritanceMgr.GetInheritsFrom();
}


void Expr::AddInheritsFromMe(Expr *expr)
{
  inheritanceMgr.AddInheritsFromMe(expr);
} 


void Expr::RemoveInheritsFromMe(Expr *expr)
{
  inheritanceMgr.RemoveInheritsFromMe(expr);
}


int Expr::NumInheritsFromMe() const
{
  return inheritanceMgr.NumInheritsFromMe();
}


const Expr* Expr::GetInheritsFromMe(int which) const
{
  return inheritanceMgr.GetInheritsFromMe(which);
}


void Expr::MakeInheritedValueLocal()
{
  valueIsLocal = true;
}


bool Expr::IsValueLocal() const
{
  return valueIsLocal;
}


void Expr::DoInheritanceBookeepingAfterClone(Expr *clonedFrom)
{
  // When cloning a TestGroup, the copy constructor is called and that has already
  // created and populated the expressions in it. If they are inherited, either with
  // or without local values, those expression have the correct value in them, but
  // they don't know about their inheritance.  This API sets the InheritanceManager
  // values and the valueIsLocal flag as needed.
  if (clonedFrom != NULL  &&  clonedFrom->IsInherited()) {
    inheritanceMgr.Inherit((Expr*)(clonedFrom->GetInheritsFrom()));
    valueIsLocal = clonedFrom->valueIsLocal;
    SetStatusFlag(INHERITED);    
  }
}

// An expression is constant if it never can change (even from flow-node to
// flow-node). This is different from RunTimeInvariant; Constants don't
// references (directly or indirectly) parameters. RunTimeInvariants
// may. RunTimeInvariants may change, but they will also change the same way and
// yield the same value at the same place in the flow (i.e. with same category
// and mask selected). 
boolean Expr::
IsConstant (void) const
{
   if (IsStatusFlagSet (OUTPUT_EXPR))
      return FALSE;
   if (IsStatusFlagSet (JAMMED))
      return TRUE;
   if (IsRunTimeVariant ())
      return FALSE;
   if (IsStatusFlagSet (BAD_STRING))
      return FALSE;

   // Walk through all ancestors
   RpnNode *rpn_list = rpnList.GetListPtr();
   if (rpn_list != NULL)
   {
      for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
      {
         // Walk through rpn list, finding all references to other expressions. 
         if (rpn_list[ii].IsExprRef()  &&
             rpn_list[ii].GetExprPtr()->IsConstant() == FALSE)
           return FALSE;
      }
   }

   return TRUE;
}

boolean Expr::
IsRunTimeVariant(boolean CheckSpecs) const
{
    boolean flag =  boolean(IsStatusFlagSet(VOLATILE_EXPR) || IsStatusFlagSet(RUN_TIME_VARIANT));
    if (CheckSpecs && (flag == FALSE)) {
	BaseSymbol *symbol = my_parent.dref ();
	if ((IsStatusFlagSet(ExprStatusType (SELECTED_SPEC_EXPR | USER_SPEC_EXPR))) || ((symbol != NULL) && (symbol -> GetType () == EV_PARAM)))
	    return CheckForMeasure ();
	else {
	    // Walk through all ancestors
	    RpnNode *rpn_list = rpnList.GetListPtr();
	    if (rpn_list != NULL) {
		// Walk through rpn list, finding all references to other expressions. 
		for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
                  if (rpn_list[ii].IsExprRef()  &&
                      rpn_list[ii].GetExprPtr()->IsRunTimeVariant(TRUE))
                    return TRUE;
	    }
	}
    }
    return flag;
}

boolean Expr::
CheckForMeasure () const
{
    EVO_Parameter *param = (EVO_Parameter *) my_parent.dref ();
    if ((param != NULL) && (param -> GetType () == EV_PARAM)) {
	if (NeedsEval ())
	    ((Expr *) this) -> Evaluate (ev_AllSites);
	if (param -> CheckForMeasure (this))
	    return TRUE;
    	if (IsStatusFlagSet(SELECTED_SPEC_EXPR))	/* If it's head of Param, no need to walk RPN list */
	    return FALSE;
    }
   		// Walk through all ancestors
    RpnNode *rpn_list = rpnList.GetListPtr();
    if (rpn_list != NULL) {
         		// Walk through rpn list, finding all references to other expressions. 
      	for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
          if (rpn_list[ii].IsExprRef()  &&
              rpn_list[ii].GetExprPtr()->CheckForMeasure())
            return TRUE;
    }
    return FALSE;
}


boolean Expr::
IsEager (void)
{
   if (GetProcessType() == EXPR_PROC_UI)
      return EV_CURTP ? EV_CURTP -> IsEager () : FALSE;
   return FALSE;
}

void Expr::
SetEager (void)
{
   if (EV_CURTP)
   {
      EV_CURTP -> SetEager ();
      EV_CURTP -> GlobalUpdate (EV_EXPR_ATTR_CHANGE);
   }

}

void Expr::
ResetEager (void)
{
   if (EV_CURTP)
   {
      EV_CURTP -> ResetEager ();
      EV_CURTP -> GlobalUpdate (EV_EXPR_ATTR_CHANGE);
   }
}

void Expr::
StrobePersistance (ExprPersistanceType persist)
{
   if (EV_CURTP)
      EV_CURTP -> StrobePersistance (persist);
}

boolean Expr::
IsCurrentGeneration() const
{
    return EV_CURTP ? GenerationCounter == EV_CURTP->GetCurrentGeneration() : TRUE;
}

void Expr::
UpdateGeneration()
{
    GenerationCounter = EV_CURTP ? EV_CURTP->GetCurrentGeneration() : 0;
}

bool Expr::IsCurrentUserUnitCount() const
{
    return EV_CURTP ? userUnitCounter == EV_CURTP->GetUserUnitCount() : TRUE;
}

void Expr::UpdateUserUnitCount()
{
    userUnitCounter = EV_CURTP ? EV_CURTP->GetUserUnitCount() : 0;
}

static boolean
is_symbol_char (char ch)
{
   return boolean (((ch >= 'a') && (ch <= 'z')) ||
                   ((ch >= 'A') && (ch <= 'Z')) ||
                   ((ch >= '0') && (ch <= '9')) ||
                   (ch == '_'));
   // Be sure - be sure to change this if the definitions in LEX changes!!! 
}


int Expr::
RenameParameter (const char *old_name, const char *new_name)
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   int count = 0;

   for (int ii = 0; ii < dependents.GetSize(); ii++)
      // Walk the dependents list.
   {
      Expr *ep = dependents[ii].dref ();

      if (ep != NULL)
      {
         // 10/2010 - added "primaryOnly" arg for UpdateNameReferences to use
         // pass false so as not to change existing behavior from here
         boolean result = ep -> i_ParmRename (old_name, new_name, false);

         if (result)
         {
            count++;
            ii = -1;
            // This is tricky! - If there is a change in i_ParmRename(), then
            // the dependent will reparse. This may cause the dependent to
            // dropped from this list! Therefore, start the scan through the
            // list from scratch - each time a change is made. 
         }
      }
   }

   return count;
}

boolean Expr::
i_ParmRename (const char *old_name, const char *new_name, bool primaryOnly)
{
   CHECK_SHM_SEMAPHORE;

   // diana, 99182, 4/2005 - I am not updating this for the long names because no one 
   // calls this except an ART test - I know that parameter renaming is not supported
   // in this manner at this time - if it is ever added then we can deal with this
   // diana, 130312, 10/2010 - now replaced fixed size buffer with EV_String.
   int last_copied = 0;
   char *original_str = (char *) input_str;

   if (old_name == NULL  ||  new_name == NULL  ||
       original_str == NULL  ||  *original_str == '\0') return FALSE;

   // size of original string is a good starting point
   // buffer can grow on its own as needed after that
   EV_String buffer(strlen(original_str)); 

   while (1)
   {
      char *ptr = strstr (original_str, old_name);
      if (ptr)
      {
         int index = ptr - original_str;
         boolean do_substitution = TRUE;

         // Make sure it is a token, and not a part of a larger name (i.e. if
         // looking to change "Ta" to "Tb", don't want to change "Tabc" to
         // "Tbbc") 
         if (index > 0)
         {
            if (is_symbol_char (original_str[index - 1]))
               // Then this is a part of a larger symbol !
               do_substitution = FALSE;
            else if (primaryOnly  &&  original_str[index - 1] == '.')
               // primaryOnly says to only substitute names before the first dot
               do_substitution = FALSE;

         }
         if (is_symbol_char (original_str[index + strlen (old_name)]))
            // Then this is a part of a larger symbol!
            do_substitution = FALSE;

         if (do_substitution == TRUE)
         {
            buffer.concat(original_str, index);
            buffer.concat(new_name);

            last_copied += index + strlen (new_name);
            original_str += index + strlen (old_name);
         }
         else
         {
            // No substitution
            buffer.concat(original_str, index + strlen(old_name));

            last_copied += index + strlen (old_name);
            original_str += index + strlen (old_name);
         }
      }
      else
      {
         buffer.concat(original_str);
         break;
      }
   }

   // buffer now contains the editted version of the string.
   if (buffer.compare((char *) input_str) != 0)
   {
      input_str.strcpy (buffer.getStringSafe(), BASE_SHARED_SHMINFO);
      SetStatusFlag (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));
      Reparse (PARSE_UI);
      SetTransactionCount(ev_ExprAssignTransactionCount ());

      return TRUE;
   }

   return FALSE;

}


void Expr::UpdateNameReferences(const char *oldName, const char *newName,
                                bool doDependents)
{
  // Expressions which refer to BaseSymbols put themselves in the dependent list of
  // that BaseSymbol's objRefExpr. So when the BaseSymbol is being renamed it calls
  // this function on its objRefExpr passing true so that we tell each dependent to
  // update itself. Because every referencing expr is explicitly in the list, we
  // don't need to recurse any farther so pass in false to those calls.
  if (doDependents) {
   for (int i = 0; i < dependents.GetSize(); i++)
     if (!dependents[i].IsNull())
       dependents[i]->UpdateNameReferences(oldName, newName, false);
  }
  else {
    // Don't update expr if new name is anonymous. Just set NEEDS_PARSE so the next
    // time the value is asked for an error will happen if name does not exist.
    // Note that we do need to handle the case where the old name is anonymous
    // because going from anonymous to named can happen when an object is being cloned.
    if (EV_IsAnonymous(newName))
      SetNeedsParse();
    else {
      boolean found = i_ParmRename(oldName, newName, true);
      if (!found)
	// if we did not find the old name to replace something is wrong
	// so set NEEDS_PARSE
        SetNeedsParse();
    }
  }
}


int Expr::
NumNames () const
{
   int return_value = 0;
   BaseSymbol *symbol = GetBaseSymbol ();
   if (symbol)
   {
      if (my_expr_id.IsValid ())
         return_value += symbol -> GetExprTable ().NumAliases (int (my_expr_id)) +1;
      // +1 is for the 1st (non-aliased) name.
      if (my_expr_array_id.IsValid ())
         return_value += symbol->GetExprTable().NumAliases(int(my_expr_array_id)) +1;
      // +1 is for the 1st (non-aliased) name.
   }
   return return_value;
}

const char *Expr::
GetName (int name_index, boolean show_anonymous) const
{
   CHECK_SHM_SEMAPHORE;
   static EV_String buffer(EV_SYMBOL_NAME_LEN);
   const char *name_ptr = NULL;

   BaseSymbol *symbol = GetBaseSymbol ();

   if (symbol != NULL) {
      if (my_expr_id.IsValid ())
      {
         int number_of_aliases = symbol -> GetExprTable ().NumAliases (int (my_expr_id)) +1;
         // +1 is for the 1st (non-aliased) name.
         if (name_index <= number_of_aliases)
         {
            name_ptr = symbol -> GetExprTable ().GetString (int (my_expr_id), name_index);
            name_index -= number_of_aliases;
         }
      }

      if (name_ptr == NULL)
      {
         // Didn't yet get the name */
         if (my_expr_array_id.IsValid ())
         {
            int number_of_aliases = symbol -> GetExprTable ().NumAliases (int (my_expr_array_id)) +1;	/* +1 is for the 1st
                                                                                                           (non-aliased) name. */
            if (name_index <= number_of_aliases)
               name_ptr = symbol -> GetExprTable ().GetString (int (my_expr_array_id), name_index);
            name_index -= number_of_aliases;
         }
      }

      if (name_ptr)
      {
         const char *object_name = show_anonymous ? symbol -> GetFullName () : symbol -> GetName ();
         buffer.sprintf("%s.%s", EV_NS(object_name ? object_name : ""), EV_NS(name_ptr));
         return Submit (buffer.getString());
      }
      buffer.sprintf("Unnamed expression in %s", EV_NS(symbol -> GetFullName ()));
      return Submit (buffer.getString());
   }
   buffer.sprintf("<An Unnamed Expression>");
   return Submit (buffer.getString());
}


// returns last name for current expression. Alias names are needed when
// multiple named expressions are given same name (as in case of WFTable)
// Alias names would be created by adding alias names and this method
// returning the last alias name added
const char *Expr::
GetLastAliasName () const
{
   CHECK_SHM_SEMAPHORE;
   static EV_String buffer(EV_SYMBOL_NAME_LEN);
   const char *name_ptr = NULL;

   BaseSymbol *symbol = GetBaseSymbol ();

   if (symbol != NULL) {
      if (my_expr_id.IsValid ())
      {
	  name_ptr = symbol -> GetExprTable ().GetLastAliasString (int (my_expr_id));
      }

      if (name_ptr == NULL)
      {
         // Didn't yet get the name */
         if (my_expr_array_id.IsValid ())
         {
	     name_ptr = symbol -> GetExprTable ().GetLastAliasString (int (my_expr_array_id));
         }
      }

      if (name_ptr)
      {
         const char *object_name = symbol -> GetFullName ();
         buffer.sprintf("%s.%s", EV_NS(object_name ? object_name : ""), EV_NS(name_ptr));
         return Submit (buffer.getString());
      }
      buffer.sprintf("Unnamed expression in %s", EV_NS(symbol -> GetFullName ()));
      return Submit (buffer.getString());
   }
   buffer.sprintf("Unknown BaseSymbol for %s", EV_NS(id ()));
   return Submit (buffer.getString());
}


// return the name if the base symbol object is of the type expected, otherwise
// return input string 
const char *Expr::
GetExprString (ExprFundementalType type) const
{
   CHECK_SHM_SEMAPHORE;

   BaseSymbol *symbol = GetBaseSymbol ();
   const char *ptr = NULL;
   if (symbol != NULL)
   {
      switch (type)
      {
         case EXPR_PIN:
         if (symbol -> GetType () == EV_PIN_GROUP)
         {
            ptr = symbol -> GetName ();
         }
         else
            ptr = GetString ();
         break;
         
         default:
         ptr = GetString ();
         break;
      }
   }
   else
      ptr = GetString ();
   if (ptr != NULL && *ptr != '\0')
   {
      return (Submit (ptr));
   }
   else
      return (Submit ("<nil>"));
}

// Print general information to the standard output.
void Expr::
stats (EV_RefString *output)
{
  // the input string is optional - if it is null use our own local string
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  out->concatSprintf("Number of existing Expr objects=%d (in this TCID)\n", 
                     GetNumberOfExpressions ());
  out->concatSprintf("Size of an Expr object=%d bytes (%d*%d=%d)\n", sizeof (Expr), 
                     GetNumberOfExpressions (),
                     sizeof (Expr), GetNumberOfExpressions () * sizeof (Expr));
  out->concatSprintf("Number of enumeration types=%d\n", ev_EnumNumberOfTypes ());
  out->concatSprintf("Expression Transaction Count=%lld\n", ev_ExprGetTransactionCount ().GetInt64() );


  // if we were not passed an output string then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
};				       /* stats() */

// From here down is stuff used to save the state of expressions */
class ev_ExprSaveData
   : public BaseSharedObject
{
   public:
      ExprStatusType status;
      ExprValueType Value;
      sm_chrptr String;
    
      ev_ExprSaveData (ExprStatusType st,
                       const ExprValueType& value,
                       const char *string);
      
      ~ev_ExprSaveData ();
};

ev_ExprSaveData::
ev_ExprSaveData (ExprStatusType st,
                 const ExprValueType& value,
                 const char *string)
   : BaseSharedObject (),
     status (st),
     Value(value),
     String ( string, BASE_SHARED_SHMINFO)
{
}

ev_ExprSaveData::
~ev_ExprSaveData ()
{
   if (!String.IsNull())
      String.free ();
}

ev_ExprSaveDataPtr Expr::
SaveState (const ev_ShmDebugInfo &debugInfo)
{
   ExprFundementalType tt = result_type.GetType ();
   EV_ASSERT0 (tt != EXPR_SHMPTR, "Illegal expr type to restore: SHMPTR");
   ev_ExprSaveDataPtr ptr = new(debugInfo) ev_ExprSaveData (status, value, (char *) input_str);
   return ptr;
}

void Expr::
RestoreState (ev_ExprSaveDataPtr data_ptr)
{
   if (!data_ptr.IsNull())
   {
      ev_ExprSaveData *data = data_ptr.dref ();
      const char *s1 =  data -> String;
      const char *s2 =  input_str;
      if (s1 == NULL)
         s1 = "";
      if (s2 == NULL)
         s2 = "";

      if (strcmp (s1, s2) == 0)
      {
         if (data->status & JAMMED)
            Jam (data->Value.GetValue());
         else
           UnJam(); // this sets flags to make sure the expr completely reparses, etc
         /*
         else if (data->status & NEEDS_PARSE)
            UnJam ();
         else
         {
            ResetStatusFlag(JAMMED);
            SetNeedsEval();
         }
         */
      }
      delete data;
   }
}

static struct
{
      ExprPersistanceType persistance_type;
      const char *persistance_name;
}
persistance_table[] =
{
   {PERSIST_NONE        , "None"},
   {PERSIST_TEST_OBJECT , "EndOfTestObject"},
   {PERSIST_DEVICE      , "EndOfDevice"},
   {PERSIST_LOT         , "EndOfLot"},
   {PERSIST_LAST        , "Last"},
};

const char *
Name (ExprPersistanceType type)
{
   for (int index = 0;
        persistance_table[index].persistance_type != PERSIST_LAST;
        index++)
   {
      
      if (persistance_table[index].persistance_type == type)
         return persistance_table[index].persistance_name;
   }
   
   return "ILLEGAL";
}

static struct
{
      ExprProcessType process_type;
      const char *process_name;
}
process_table[] =
{
   {EXPR_PROC_FIRST    , "EXPR_PROC_FIRST"},
   {EXPR_PROC_UI       , "EXPR_PROC_UI"},
   {EXPR_PROC_EXEC     , "EXPR_PROC_EXEC"},
   {EXPR_PROC_LOADER   , "EXPR_PROC_EXEC"},
   {EXPR_PROC_OBSERVER , "EXPR_PROC_OBSERVER"},
   {EXPR_PROC_LAST     , "EXPR_PROC_LAST"},
};

const char *
Name (ExprProcessType type)
{
   for (int index = 0;
        process_table[index].process_type != EXPR_PROC_LAST;
        index++)
   {
      if (process_table[index].process_type == type)
         return process_table[index].process_name;
      if (process_table[index].process_type == EXPR_PROC_LAST)
         break;
   }
   return "ILLEGAL";
}

BaseSymbol *Expr::
GetBaseSymbol () const
{
   BaseSymbol *ptr = my_parent.dref ();
   if (ptr)
   {
      EV_ASSERT4 (ptr -> CheckType (), "Expr::GetBaseSymbol() Illegal type for BaseSymbol!\nExpr=%s, BaseSymbol=%s, type=%d, name=%s",
                  Id (), my_parent.to_cmd_line (), ptr -> GetType (), ptr -> GetFullName ());
   }
   return ptr;
}

void Expr::
SetBaseSymbol (const BaseSymbolPtr & new_base_ptr)
{
  // if new_base_ptr is null, that's ok and will result in setting parent to null
  // but it must be a valid BaseSymbol type
  my_parent = new_base_ptr;
  if (!my_parent.IsNull()) {
    ev_type base_symbol_type = my_parent -> GetType ();
    if (base_symbol_type <= EV_BEGIN_TYPES || base_symbol_type >= EV_END_TYPES)
      my_parent.SetNull();
  }
}

void Expr::
SetExprArrayId (const ExprId & new_expr_array_id) const
{
   Expr * /* const */ non_const_this = (Expr *) this;
   non_const_this -> my_expr_array_id = new_expr_array_id;
}

void Expr::
ResolveExpression () const
{
   UpdateDependents ();
}

void Expr::
QueueEvent () const
{
   if ((!my_parent.IsNull()) && (ParseStatusLevel != EVe_EXPR_PARSE_FAIL_QUEUED))
   {
      my_parent -> QueueEvent ();
      if (ParseStatusLevel == EVe_EXPR_PARSE_FAILED)
         ((Expr *) this) -> ParseStatusLevel = EVe_EXPR_PARSE_FAIL_QUEUED;
   }
}

const ExprValueType& Expr::
GetValueFast (ev_SiteNumber sn) const
{
   if ((sn == ev_AllSites)
       && IsStatusFlagSet(MULTI_VALUED))
   {
      return EXPR_VALUE_NO_FLOAT;
   }
   if (NeedsEval (sn))
      Evaluate (sn);
   return GetInternalValue (sn);
}

//
//  This is an array of ExprValueTypes - to be used only on MULTI_VALUED expressions. The index
//     into this array is the ev_SiteNumber (starting at 1). The maximum index into this array is
//     always EV_CURTP->GetLoadedSites().GetMaxSite() (thus, the size is 1 larger).
// 
//  Associated with each element is also a TransactionCount - this is provided to help determine
//     whether each element is valid or not. An element is can be in one of 3 states:
// 
//  Invalid: SetValue() has never been called for this element. The TransactionCount will be 0 (or the
//     Array will not have been created).
// 
//  Valid: SetValue() has been called for this never been called for this element. TransactionCount >
//     EV_CURTP->GetPersistance(PERSIST_DEVICE).
// 
//  Uncertain: SetValue() has been called for this site, but not since the beginning of the most
//     recent socketing (or probing). TransactionCount <  EV_CURTP->GetPersistance(PERSIST_DEVICE).
//     I'm not yet sure how to handle this case (DVO 9/29/94) Note: the elements are not aware of
//     which variation of the ExprValueType they were set to (such as double or ev_ShmAddr or
//     pointer). That is considered the responsibility of the Expr class.
//

class TransAndValues
{
public:
      ExprValueType Value;
      TransCounter64 TransactionCount;

	  TransAndValues& operator =(const TransAndValues &);
};

TransAndValues& TransAndValues::
operator =(const TransAndValues &other) {
	Value = other.Value;
	TransactionCount = other.TransactionCount;

	return *this;
}

inline ev_SiteNumber
MaxLoadedSite ()
{
   return EV_CURTP -> GetOverallLoadedSites ().GetMaxSite ();
};

inline size_t
ev_SiteArraySize ()
{
   return (MaxLoadedSite () + 1);
}

TransAndValues *
ev_SiteExprValues::GetArray (const TransAndValuesPtr & s_ptr) const
{
   return s_ptr.dref ();
}

TransAndValues *
ev_SiteExprValues::GetArray (TransAndValuesPtr & s_ptr)
{
   size_t currentArraySize = ev_SiteArraySize();
   TransAndValues *ptr = s_ptr.dref();
   if (ptr == nullptr)
   {
      s_ptr.malloc( currentArraySize * sizeof(TransAndValues), BASE_SHMINFO );
      ptr = s_ptr.dref ();
      ArrayLen = currentArraySize;
      
      // Only allocate based on the current loaded sites
      // If we need to increase this later, do so then
      for (ev_SiteNumber ii = 0; ii < ArrayLen; ii++)
      {
         ptr[ii].Value.internal_Initialize();
         if (ii == 0)
             ptr[ii].TransactionCount.Invalidate();
         else
             ptr[ii].TransactionCount.Initialize();
      }
   }
   else if (ArrayLen != currentArraySize)
   {
      if (ArrayLen < currentArraySize)
      {
         s_ptr.realloc( currentArraySize * sizeof(TransAndValues), BASE_SHMINFO );
         ptr = s_ptr.dref ();

         // Iterate from the end of the old array size to the new array size
         int numNewTransAndValues = s_ptr.get_size() / sizeof (TransAndValues);
         for (ev_SiteNumber ii = ArrayLen; ii < currentArraySize; ++ii)
         {
            ptr[ii].Value.internal_Initialize();
            ptr[ii].TransactionCount.Initialize();
         }
         ArrayLen = currentArraySize;
      }
   }
   return ptr;
}

ev_SiteExprValues::
ev_SiteExprValues ()
   : ArrayLen(0)
   , Array()
{
}

ev_SiteExprValues::
ev_SiteExprValues (const ev_SiteExprValues & other)
    : ArrayLen(0)
    , Array()
{
    *this = other;
}

ev_SiteExprValues::
~ev_SiteExprValues ()
{
   if (Array.dref ()) {
      // first traverse the array and deallocate any valid array ids
      TransAndValues *ptr = Array.dref ();
      
      for (int i = 0; i < ArrayLen; i++)
         ptr[i].Value.internal_Free();
      
      Array.free ();
      ArrayLen = 0;
   }
}

ev_SiteExprValues &ev_SiteExprValues::
operator = (const ev_SiteExprValues & other)
{
   if (this != &other)
   {
      if (other.Array.dref ())
      {
         (void) GetArray (Array); // Creates the array
                 
         // Find the size of the other array
         // SPR136444, diana, 7/2011 -- see comment above in destructor for change
         // made below
         int other_size = other.ArrayLen;
         int this_size  = ArrayLen;
         int size_to_copy = (other_size < this_size) ? other_size : this_size;

         // Get the pointers for the two data arrays
         TransAndValues *ptr_from = (TransAndValues *) other.Array.dref();
         TransAndValues *ptr_to = (TransAndValues *) Array.dref();

         // Copy the data
         for (int i = 0; i < size_to_copy; i++)
            ptr_to[i] = ptr_from[i];

         // After copying from the other object, clear out the extra memory of
         // current array.
         if (size_to_copy < this_size) {
            for (ev_SiteNumber ii = size_to_copy; ii < this_size; ii++)
            {
               ptr_to[ii].Value.internal_Initialize();
               ptr_to[ii].TransactionCount.Invalidate();
            }
         }
         // Track our new size
         ArrayLen = size_to_copy;
      }
      else
      {                    // other is NULL
         if (Array.dref ())
         {
            Array.free ();
            ArrayLen = 0;
         }
      }
   }
   return *this;
}

const ExprValueType& ev_SiteExprValues::
GetValue (ev_SiteNumber site) const
{
  static ExprValueType TrNoFloatValue;
  if ((site < 1) || (site > ev_MaxSite))
      return TrNoFloatValue;

  if (ArrayLen == 0) 
      return ExprValueType::NIL;
  else if (site >= ArrayLen)
      return TrNoFloatValue;

   const TransAndValues *ptr = Array.dref();
   if (ptr != nullptr)
       return ptr[site].Value;
   return ExprValueType::NIL;
}

void ev_SiteExprValues::
SetValue (ev_SiteNumber site, const ExprValueType & value)
{
   TransAndValues *ptr = GetArray (Array);
   if (ptr == nullptr)		// Can only happen if memory allocation fails
      return;
   if (site == ev_AllSites)
   {
      for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
           *site_list != ev_NoSite;
           site_list++)
      {
         auto site = *site_list;
         ptr[site].Value = value;
         ptr[site].TransactionCount = ptr[0].TransactionCount;
      }
   }
   else
   {
      // SPR146491 - If the site is not valid just return
      if ((site < 1) || (site >= ArrayLen))
        return;

      ptr[site].Value = value;
      ptr[site].TransactionCount = ptr[0].TransactionCount;
   }
   
}


boolean ev_SiteExprValues::
IsValidSite (ev_SiteNumber site) const
{
   if ((site < 1) || (site >= ArrayLen))	// ArrayLen will be either zero or one greater than the max Loaded site
       return ev_False;

   const TransAndValues *ptr = Array.dref();
   if (!ptr)
      return ev_False;

   return ( ptr[site].TransactionCount.IsValid() ) ? ev_True : ev_False;
}


boolean ev_SiteExprValues::
Valid (ev_SiteNumber site) const
{
   if ((site < 1) || (site >= ArrayLen))	// ArrayLen will be either zero or one greater than the max Loaded site
       return ev_False;

   const TransAndValues *ptr = Array.dref();
   if (ptr == nullptr)
       return ev_False;
   
   return (ptr[site].TransactionCount.IsValid()) ? ev_True : ev_False;
}

void ev_SiteExprValues::
StrobeTransactionCount (ev_SiteNumber sn, bool force)
{
  //
  // diana, 9/2012, SPR141649 - added site argument
  // This code originally always bumped the zero position transaction count which is
  // the overall transaction count for all the site values. Then when a site changed
  // it was also setting its count by getting the next one available. This behavior
  // was changed to that the zero'th is changed only if its count is less that the
  // one for the given site, and when a site changes it uses this value as it
  // transaction count.
  //
  // What was happening before was that this strobing of always updating it was
  // basically bumping the transaction count all the time and making it look like the
  // values had changed when they didn't
  //

   TransAndValues *ptr = GetArray (Array);
   if (ptr == nullptr)		// Can only happen if memory allocation fails
       return;

   bool strobeCount = force;
   if (strobeCount == false)
   {
      if (sn == ev_AllSites)
      {
        for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
             *site_list != ev_NoSite  &&  !strobeCount;
             site_list++)
          if (ptr[0].TransactionCount <= ptr[*site_list].TransactionCount)
          {
            strobeCount = true;
            break;
          }
      }
      else if (ptr[0].TransactionCount <= ptr[sn].TransactionCount)
        strobeCount = true;
   }

   if (strobeCount)
     ptr[0].TransactionCount = ev_ExprAssignTransactionCount ();
}

void ev_SiteExprValues::SetNeedsEval(ev_SiteNumber site)
{
  // diana, for SPR145561 invalidate the site number for the given site to make it need eval
  // for SPR150063, handle ev_allSites properly
  TransAndValues *ptr = GetArray(Array);
  if (ptr == nullptr)		// Can only happen if memory allocation fails
      return;

  if (site == ev_AllSites) {
    for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
         *site_list != ev_NoSite;
         site_list++) {
      ptr[*site_list].TransactionCount.Invalidate();
    }
    StrobeTransactionCount(1, true);
  }
  else {
    if (!ValidSite (site)  ||  site > MaxLoadedSite ())
      return;
    if (ptr[0].TransactionCount.IsValid() && (ptr[site].TransactionCount.IsValid() || ptr[site].TransactionCount.IsInitialized())) {
      ptr[site].TransactionCount.Invalidate();
      StrobeTransactionCount(site, true);
    }
  }
}


// True if site is older then reference site (#0)
boolean ev_SiteExprValues::
NeedsEval (ev_SiteNumber site) const
{
    if (ArrayLen == 0)
        return ev_True;
    const TransAndValues *ptr = Array.dref();
    if (!ptr)
        return ev_True;		// should never happen

    if (site == ev_AllSites)
    {
        // Return TRUE if any site needs evaluation
        if (ptr != nullptr)
        {
            for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
                *site_list != ev_NoSite;
                site_list++)
            {
                if (ptr[*site_list].TransactionCount < ptr[0].TransactionCount)
                    return ev_True;
            }
            return ev_False;
        }
        return ev_True;
    }
    else
    {
        if (ArrayLen == 0)	// Array not allocated yet, need to return true so we get called back
            return ev_True;

        if ((site < 1) || (site >= ArrayLen))	// invalid input
            return ev_False;

        return (ptr[site].TransactionCount < ptr[0].TransactionCount) ? ev_True : ev_False;
    }
}

bool ev_SiteExprValues::AllSitesNeedEval() const
{
    if (ArrayLen == 0)
        return true;
  const TransAndValues *ptr = Array.dref();
  if (ptr == nullptr)
     return true;	// should never happen
  bool allNeedEval = true;
  for (const ev_SiteNumber* site_list = EV_CURTP->GetLoadedSites().GetSiteList();
       *site_list != ev_NoSite;
       site_list++)
    if (!NeedsEval(*site_list)) 
    if (ptr[*site_list].TransactionCount == ptr[0].TransactionCount)
       return false;

  return true;;
}

boolean ev_SiteExprValues::
ValuesCompare (ev_SiteNumber site, const ExprValueType & value) const
{
    // It's possible we are just now converting to multi-valued and don't have
    // the array yet - it doesn't get created until the first value is assigned
    if (ArrayLen == 0)
       return ev_False;
    const TransAndValues *ptr = Array.dref();
    if (ptr == nullptr)
       return ev_False;		// should never happen
    if (site == ev_AllSites)
    {
        for (const ev_SiteNumber * site_list = EV_CURTP->GetLoadedSites().GetSiteList ();
        *site_list != ev_NoSite; site_list++)
        {
            auto l_site = *site_list;
            if (!ptr[l_site].TransactionCount.IsValid())
                return ev_False;

            if (ptr[l_site].Value != value)
                return ev_False;
        }
        return ev_True;        // Got through all sites without finding any differences
    }
    if ((site < 1) || (site >= ArrayLen))
       return ev_False;
    return boolean (ptr[site].TransactionCount.IsValid() && (ptr[site].Value == value));
}


ExprValueType::ExprValueType( const sm_chrptr &sp )
  : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
{
  f = 0.0;
  stringVal.strcpy( sp.GetString(), BASE_SHARED_SHMINFO );
}

int ExprValueType::
operator==(const ExprValueType &other) const
{
     if (arrayId.IsValid()  ||  other.GetArrayId().IsValid())
	 return arrayId == other.GetArrayId();

     if (!objectPtr.IsNull()  ||  !other.objectPtr.IsNull())
       return objectPtr == other.objectPtr;
     
     return f == other.GetValue();
}

ExprValueType::
ExprValueType(const ExprValueType &other) : arrayId(FALSE) {
    *this = other;
}

// ExprValueType::internal_Initialize():
// This function will ignore the previous values, this is generally bad,
// but it is needed for TransAndValues because they just use allocated memory
// rather than constructed objects.  This should only be called from
// ev_SiteExprValues::GetArray()

ExprValueType& ExprValueType::
internal_Initialize()
{
    // Copy the simle values directly
    f = TR_NO_FLOAT;
    flags = EVT_NoFlags;

    // Force our string value to null
    stringVal.SetNull();

    // Force our array ID to invalid
    arrayId.idNumber = -1;

    // Force our BaseSymbolPtr to null
    objectPtr.SetNull();
    
    // Return ourself
    return *this;
}

void ExprValueType::
internal_Free()
{
    // Force our string value to null
    stringVal.free();

    // Force our array ID to invalid
    arrayId.Deallocate();
}

ExprValueType& ExprValueType::
operator=(const ExprValueType &other)
{
    f = other.f;
    flags = other.flags;

    // avoid the call to sm_chrptr::strcpy if other string is null 
    // otherwise we end up with a single byte null string
    if (other.stringVal.IsNull()) {
      if (!stringVal.IsNull()) stringVal.free();
    }
    else 
      stringVal.strcpy( other.stringVal.GetString(), BASE_SHARED_SHMINFO );

    if (arrayId.IsValid() || other.arrayId.IsValid())
        arrayId = other.arrayId;

    objectPtr = other.objectPtr;
    
    return *this;
}


//
// diana, 4/18/06 - The function below was written to replace this code in GetIntValue
//     int tempval = int(f); 
//     if (f == double(tempval))
//       rval = tempval;
// There are two problems with the code above
//  1. int(f) will always truncate - so 74.999999 becomes 74 instead of 75
//  2. even if it rounded up to 75 (and for numbers like 75.000000000000014211) 
//     it will fail the comparison
// Both of these resulted in a return value of TR_NO_INT instead of 75 like it should be.
//
// However, this change does carry some risk and is going in a point release.
// So a new control flag/environment variable was added to be able to revert to the
// old behavior - the control flag is EVt_RevertGetIntValue and the environment
// variable is EV_REVERT_GET_INT_VALUE (see TestProg_TRIL.[hxx/cxx])
//
#include <TestProg_TRIL.hxx>  // for control flags used below

const double DOUBLE_PRECISION = 1e-6;
static int ExprDoubleToInt(double val)
{
  int rval = TR_NO_INT;

  if (EV_CURTP->Stage2()->GetControlFlags() & EVt_RevertGetIntValue) {
    int tempval = int(val); 
    if (val == double(tempval))
      rval = tempval;
  }
  else {
    // in order to simulate rounding instead of truncation, add/subtract a small amount
    // that will push numbers like 74.999999 over 75
    // diana, 7/2010 -- it is not that we are simulating "rounding", integer numbers
    // stored in a double end up like this especially if the result of some calculation.
    double dval = val;
    if (val > 0)
      dval += DOUBLE_PRECISION;
    else
      dval -= DOUBLE_PRECISION;

    // diana, 7/6/2010 for Unison
    // This use to check that the value was an integer by making sure that
    //     fabs(dval - ival) < 2*DOUBLE_PRECISION
    // and if not then TR_NO_INT would be returned. We don't want this behavior
    // anymore when values are passed from the expression into an Int structured
    // variable, and that is the primary place where this function comes into
    // play. Now we want the expression behavior to be consistent with how SVs behave
    // between themselves, e.g. if I do this "FloatS floatS(4.8);  IntS intS = floatS;", 
    // then the value is truncated and the IntS has 4 in it.
    rval = int(dval);
  }
 
  return rval;
}

static int ExprDoubleToUInt(double val)
{
  int rval = TR_NO_INT;
  
  if (EV_CURTP->Stage2()->GetControlFlags() & EVt_RevertGetIntValue) {
    unsigned uval = (unsigned)val;

    if (val == double(uval))
      rval = *(int*)&uval;
  }
  else  {
    double dval = val + DOUBLE_PRECISION;
    unsigned uval = (unsigned)dval;

    // diana, 7/2010: removed check "if ((dval - uval) < 2*DOUBLE_PRECISION)"
    // see note in ExprValueToInt 
    rval = *(int*)&uval;
  }
  
  return rval;
}

int ExprValueType::GetIntValue(ExprFundementalType ftype) const
{
   int rval = TR_NO_INT;
   if (ftype == EXPR_PIN)
     rval = TR_NULL_PIN;

   if (f <= INT_MAX  &&  f >= INT_MIN)
   {
     rval = ExprDoubleToInt(f);
   }
   else if (ftype != EXPR_PIN  &&  f > INT_MAX  &&  f <= UINT_MAX)
   {
     rval = ExprDoubleToUInt(f);
   }
   
   return rval;
}

void ev_SiteExprValues::
dbx_DebugDump () const
{
   DebugDump (stderr);
}

void ev_SiteExprValues::
DebugDump (FILE * fout, unsigned int indent, const char *) const
{
   fprintf (fout, "%sev_SiteExprValues::DebugDump(), this=%p\n", EV_NS(ev_Indent (indent)), this);
      fprintf (fout, "%sArray=%s, Shared Memory block size = %d\n", EV_NS(ev_Indent (indent + 1)), 
               EV_NS(Array.to_cmd_line ()), Array.get_size());
      if (Array.dref ())
      {
         const TransAndValues *ptr = GetArray (Array);
	 if (ptr != NULL)
	 {
	    fprintf (fout, "%sSite %3d: TransactionCount %6" __PRI64_PREFIX "d\n", 
		     EV_NS(ev_Indent (indent + 2)), 0, ptr[0].TransactionCount.GetInt64() );//32_to_64_porting
	    for (int ii = 1; ii <= MaxLoadedSite (); ii++)
	    {
	       if( ii < ArrayLen )
	       {
		  fprintf (fout, "%sSite %3d: TransactionCount %6" __PRI64_PREFIX "d: Valid=%s ", 
			   EV_NS(ev_Indent (indent + 2)), ii, ptr[ii].TransactionCount.GetInt64(), EV_NS(BooleanName (Valid (ii))));//32_to_64_porting
		  if (Valid (ii)) {
		     if (GetValue(ii).GetArrayId().IsValid()) {
			fprintf (fout, "EXPR_ARRAY values:\n");
			GetValue(ii).GetArrayId().DebugDump(fout, indent+1);
		     }
		     else
			fprintf (fout, "%10g, %p, %s",  GetValue (ii).GetValue(), GetValue (ii).GetTempPtr(),
				 EV_NS(GetValue (ii).StringToCmdLine ()));
		  }
		  fprintf (fout, "\n");
	    }
	 }
      }
   }
}

const char *
Name (ev_ExprDisplayMode dm)
{
   switch (dm)
   {
      case ev_ShowExpr:
      return "ShowExpr";

      case ev_ShowValue:
      return "ShowValue";
      
      case ev_ShowMultiValue:
      return "ShowMultiValue";
      
      case ev_ShowMultiRange:
      return "ShowMultiRange";

      case ev_ShowUnits:
      return "ShowUnits";
      default: break;
   }
   return "Unknown ev_ExprDisplayMode";
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

/* ***************************************************************************** */

ev_ExprTransport::
ev_ExprTransport () : BaseSharedObject (), Str (), UserExpr (), ResultExpr ()
{
}

ev_ExprTransport::
~ev_ExprTransport ()
{
    Expr *Res = ResultExpr.dref ();
    if (Res != NULL) {			/* We create it, we delete it */
	delete Res;
	ResultExpr.SetNull(); 
    }
}

void ev_ExprTransport::
SetString (const char *str)
{
   if ((str == NULL) || (str[0] == '\0')) {
	Str.free ();
	Str.SetNull();
   }
   else
	Str.strcpy (str, BASE_SHARED_SHMINFO);
}

void ev_ExprTransport::
SetExpr (Expr *ee)
{
    UserExpr = *ee;
}

Expr *ev_ExprTransport::
GetExpr () const
{
    return UserExpr.dref ();
}

Expr *ev_ExprTransport::
GetResult () const
{
    return ResultExpr.dref ();
}

#if PHASE_EV_LIB
#include <GhostExec.hxx>
#endif

boolean ev_ExprTransport::
Execute ()
{
#if PHASE_EV_LIB
    return EV_Command (EXEC_EXPR_ACTION, *this);
#elif PHASE_EXEC_LIB
    Expr *ee = UserExpr.dref ();
    if (ee != NULL) {
    	const char *str = Str.dref ();
    	if (str != NULL)
	    ee -> Change (str);
	Expr *Res = ResultExpr.dref ();
	if (Res == NULL) {
	    Res = EV_CURTP -> CreateRunTimeExpr (BASE_SHARED_SHMINFO, "Temporary");
	    tr_assert (Res != NULL);
	    ResultExpr = *Res;
	}
	Res -> JamType (ee -> GetExprType ());
	Res -> GetExprType () = ee -> GetExprType ();
	Res -> Jam (*ee, EV_CURTP -> GetActiveSites ());
	return TRUE;
    }
    return FALSE;
#endif
}

//------------------------------------------------------------------------------
// RECEIVE: the pointer to the new EVO_UFMid
void Expr::unlinked_user_function( const EVO_UFMidPtr& ptr )
{
   RpnNode *rpn_ptr = rpnList.GetListPtr();
   if( rpn_ptr == 0 ) return;
   MarkNeedsParse();    // need to reparse

   for (; rpn_ptr->GetTokenType() != END_OF_RPN; rpn_ptr++)
      if( rpn_ptr->GetTokenType() == USER_FUNCTION )
      {
         evm_MethodPtrRec* method = rpn_ptr->GetMidPtr();

#if defined(PHASE_EXEC_LIB)
         if( method ) method->DeleteMethodPtr();
#endif // PHASE_EXEC_LIB

         // if the EVO_UFMidPtr is given, the pointer has changed
         if( !ptr.IsNull() )
         {
            method->PutMidPtr( EVO_BaseMidPtr(ptr.dref()) );
         }
      } // if token == user_function
} // Expr::unlinked_user_function */

//------------------------------------------------------------------------------

boolean Expr::
NeedsEvalForUpdate( ev_SiteNumber sn ) const
{
	// If we're volatile or runtime variant, then explicitly evaluating this expression
	// will be useless unless we needed to parse it, as any time it's actually needed we
	// have to evaluate it again.
	if( IsStatusFlagSet( ExprStatusType( VOLATILE_EXPR | RUN_TIME_VARIANT ) ) )
		return NeedsParse();

	// If we're multivalued, ask the values wether or not they need evaluation
	if( IsStatusFlagSet (MULTI_VALUED) && multi_values.NeedsEval(sn) )
		return ev_True;

	// If we're limited persistance, check against the transaction count for our
	// persistance category
	if( IsStatusFlagSet(LIMITED_PERSISTANCE) &&
			EV_CURTP->GetPersistance(persistance_index) > GetTransactionCount())
		return ev_True;

	// If we need eval or parsing, return true so we get updated
	return boolean( IsStatusFlagSet(NEEDS_EVAL) || NeedsParse() );
}

//------------------------------------------------------------------------------
// ReName requires caution. This function only renames a Named expression to a new
// name. Other expression which reference this expr (via its old name) are not
// addressed / nor updated, and become invalid expression.
//------------------------------------------------------------------------------
boolean Expr::ReName (const BaseSymbolPtr &base_ptr,
		      const SharedString *s1,
		      const SharedString *s2,
		      const SharedString *s3,
		      const SharedString *s4,
		      const SharedString *s5,
                      bool unnamed)
{
    BaseSymbol *base_symbol = (BaseSymbol *) base_ptr.dref();
    if (base_symbol != NULL) {
        ev_ExprTable &expr_table = base_symbol->GetExprTable();
        
        Expr *ee = expr_table.GetExpr(my_expr_id);  // ensure the expression exists in this ExprTable

        // to allow renaming of the expr which was uninstalled/unnamed by RemoveLastAlias()
        if (!ee && unnamed && !my_expr_id.IsValid()) {
            my_expr_id = expr_table.Install(this, s1, s2, s3, s4, s5);
            return true;
        }

        if (ee != NULL) {
            expr_table.Uninstall (my_expr_id);
            my_expr_id = expr_table.Install (ee, s1, s2, s3, s4, s5);
            return TRUE;
        }
        // UTL::Expression support - add to list of free'd Expr's
        // if this Expr is being referenced from an Expression
        if (EV_CURTP && GetExprRefPosition() > 0)
        {
            IntArray & arr = EV_CURTP->getUTLFreedExpressionIds();
            arr[arr.LargestDefined()+1] = GetExprRefPosition();
            SetExprRefPosition(0);
        }
    }
    return FALSE;
}

// Added for SPR145360: expression functions for registering context
void Expr::AddExprContext(UTL_ExprContextID *ctx)
{
  int len = exprContextTrackers.LargestDefined() + 1;

  // I don't want any duplicates in the list and this can happen if different
  // expressions that go into the context share any ancestors because the context
  // walks the ancestors and adds itself to the ancestor expressions
  for (int i = 0; i < len; i++) 
    if (exprContextTrackers[i].dref() == ctx)
      return;

  exprContextTrackers[len] = ctx;
}

void Expr::RemoveExprContext(UTL_ExprContextID *ctx)
{
  int len = exprContextTrackers.LargestDefined() + 1;
  bool found = false;
  for (int i = 0; i < len  &&  !found; i++)
    if (exprContextTrackers[i].dref() == ctx)
      exprContextTrackers[i].SetNull();
}
ev_SiteInfo Expr::GetEnabledSites(const ev_SiteInfo &sites) const
{
  ev_SiteInfo enabledSites;
  if (IsStatusFlagSet(MULTI_VALUED)) {
    ev_SiteIterator Iter(sites);
    for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next())
      if (GetIntValue(site)) enabledSites.AddSite(site);
  }
  else if (GetIntValue())
    enabledSites = sites;

  return enabledSites;
}

stgcore::Privacy Expr::GetDerivedPrivacy() const
{
    // First check the privacy of the object that contains the expression
    stgcore::Privacy derivedPrivacy = stgcore::Privacy::Public;
    BaseSymbol *ptr = GetBaseSymbol();
    if (ptr)
    {
        ev_type type = ptr->GetType();
        if (type == EV_TESTGROUP)
            derivedPrivacy = static_cast<EVO_SharedFlowNode*>(ptr)->GetPrivacyForExpression(this);
        else if (type == EV_LIMIT_TABLE)
            derivedPrivacy = static_cast<UTL_LimitTable*>(ptr)->GetPrivacyForExpression(this);
        else 
            derivedPrivacy = ptr->GetDerivedPrivacy();
    }
    if (derivedPrivacy != stgcore::Privacy::Private)
    {
        // Now check the privacy of the ancestors of the expression
        // E.g. the expression equation might have parameters from a private Spec object.
        int numAnc = NumberDirectAncestors();
        Expr *anc = NULL;
        for (int ancIndex = 0; 
            (derivedPrivacy != stgcore::Privacy::Private) && ancIndex < numAnc; 
            ancIndex++) 
        {
            anc = GetDirectAncestor(ancIndex);
            if (anc != NULL)
                derivedPrivacy = anc->GetDerivedPrivacy();
        }
    }
    // If the expression has no parent, treat it as public
    return derivedPrivacy;
}

void Expr::NotifyBaseSymbolOfExprChange(EVO_Status const  & status)
{
  tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
  // Get our parent base symbol
  BaseSymbol* parent = GetBaseSymbol();

  // If it's not NULL, then change the status
  if (!parent)
    return;
  
  parent->SetExprChange(status, this);
}

ExprProcessType Expr::GetProcessType()
{
    return (pthread_self() == unisonifTid ? process_type_unisonif : process_type);
}

void Expr::SetProcessType(ExprProcessType proc)
{
    if (pthread_self() == unisonifTid)
        process_type_unisonif = proc;
    else
        process_type = proc;
}

void Expr::SetUnisonifThreadId(pthread_t tid)
{
    unisonifTid = tid;
}
