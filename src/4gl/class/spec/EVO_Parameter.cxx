//
//
// Copyright (C) Trillium A Division of LTX 1995 ALL RIGHTS RESERVED
//
// 
// Author: Michael D. Carney 
// Module: EVO_Parameter.cxx
// Created: Apr 13, 1995
// Description:
//     Implementation of the EVO_Parameter class.
// History:
//    04-07-97  RST  Added AutoProfiler.
//

#include <alloca.h>
#include <TestProg.hxx>
#include <expr_func.hxx>
#include "PrivacyEnum.h"


// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"

// diana, spr99182
// make a constant for this and make it a multiple of the NAME_LEN defined in symtab.hxx
const int PARAM_MAX_EXPR_LEN = EV_SYMBOL_NAME_LEN * 10;

inline
const SharedString *
EVO_Parameter::GetSharedString(const char*string)
{
   	if (string == NULL) return NULL;
   	else 		    return EV_CURTP -> GetSharedStringTable ().Submit (EV_PARAM, string);
}

ExprValueType
EVP_GetParamValue( EXPR_FUNC_ARGS )
// This function is called from the expression FUNC_TABLE. It's only here
// because this is more convenient to access parameter member functions.
{
   EXTRACT_EXPR_FUNC_ARGS3( value_index, dummy1, Parameter_ptr );
   int vindex = (int)value_index.GetValue();
   if ((vindex != TR_NO_INT)
       && (vindex != (double)EVO_Parameter::NO_PARAM_EXPR))
   {
      const EVO_Parameter* Parameter = Parameter_ptr.GetParameterPtr();
      if (Parameter != NULL)
      {
         Expr* ee = Parameter->GetExpr(vindex);
         if (ee != NULL)
         {
            extern ev_SiteNumber ev_ExprSite;
            if (ee->NeedsEval(ev_ExprSite))
               (void)ee->GetValue(ev_ExprSite);
                
            return ee->GetInternalValue(ev_ExprSite);
         }
      }
   }
   return TR_NO_FLOAT;
}

ExprValueType
EVP_GetParamValueString( EXPR_FUNC_ARGS )
// This function is called from the expression FUNC_TABLE. It's only here
// because this is more convenient to access parameter member functions.
{
   EXTRACT_EXPR_FUNC_ARGS3( value_index, dummy1, Parameter_ptr );
   int vindex = (int)value_index.GetValue();

   // D. Snitily, LTXun10668 - Spec tool was crashing when a string
   // was entered in a parameter cell. We were here trying to dref
   // the Selected value when there was no mask, which means the index
   // will be pointing to NO_PARAM_EXPR.
   // Add that check just like EVP_GetParamValue does.
   if (vindex != TR_NO_INT
       && (vindex != (double)EVO_Parameter::NO_PARAM_EXPR))
   {
      EVO_Parameter* Parameter = (EVO_Parameter*) Parameter_ptr.GetTempPtr();
      if (Parameter != NULL)
      {
         Expr* ee = Parameter->GetExpr(vindex);
         if (ee != NULL)
         {
            extern ev_SiteNumber ev_ExprSite;
            if (ee->NeedsEval(ev_ExprSite))
               (void)ee->GetValue(ev_ExprSite);

            return EV_Buffer::Submit( ee->GetInternalValue(ev_ExprSite).GetString() );
         }
      }
   }
   return EV_Buffer::Submit("");
}

ExprValueType
EVP_GetParamIndex( EXPR_FUNC_ARGS )
// This function is called from the expression FUNC_TABLE. It's only here
// because this is more convenient to access parameter member functions.
{
   EXTRACT_EXPR_FUNC_ARGS2( mask_val, cat_val );
   return EVO_Parameter::ParamIndex((int)mask_val.GetValue(),
                                    (int)cat_val.GetValue());
}

ExprValueType
EVP_CalcValueRatio( EXPR_FUNC_ARGS )
{
   EXTRACT_EXPR_FUNC_ARGS2( value, ratio );
   double rval = TR_NO_FLOAT; 
   if ((value.GetValue() != TR_NO_FLOAT)
       && (ratio.GetValue() != TR_NO_FLOAT))
   {
      rval = value.GetValue() * ratio.GetValue(); 
   }
   return rval;
}

static struct
// This struct stores some information about internal expressions for the
// parameter. Information such as the Tag (for expr table lookups), Format
// (for internally generated expressions), etc. can be put in this
// table. Note that the order in the table is not important, since the
// lookup routines search the table and do not depend on the position inside
// it.
{
   EVO_Parameter::ParamExpression ParamExprVal;
   // The enumeration value.
    
   const char* Tag;
   // The internal name of the expression as it is in the symbol table. Note
   // that most of these should be hidden from the consumer of the class.

   ExprFundementalType DefaultType;
   // Default exprtype for the expression. If DefaultType is other than
   // EXPR_ANY, FixType() the expression to the DefaultType.

   ExprStatusType DefaultStatus;
   // Default expression status bits.
}
ParamExprTags[] =
// ParamExpression to string mapping
{
   {
      EVO_Parameter::NO_PARAM_EXPR,
      "ParamType",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE),
   },
   {
      EVO_Parameter::MASK,
      "Mask",
      EXPR_INTEGER,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE),
   },
   {
      EVO_Parameter::SELECTED,
      NULL,
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE
                     | SELECTED_SPEC_EXPR
                     | USER_SPEC_EXPR),
   },
   {
      EVO_Parameter::ISELECTED,
      "ISelected",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE
                     | SELECTED_SPEC_EXPR
                     | USER_SPEC_EXPR),
   },
   {
      EVO_Parameter::VOUT,
      "VOut",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE),
   },
   {
      EVO_Parameter::MEASURED,
      "Meas",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE
                     | OUTPUT_EXPR),
   },
   {
      EVO_Parameter::MINIMUM,
      "Min",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE
                     | USER_SPEC_EXPR),
   },
   {
      EVO_Parameter::TYPICAL,
      "Typ",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE
                     | USER_SPEC_EXPR),
   },
   {
      EVO_Parameter::MAXIMUM,
      "Max",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE
                     | USER_SPEC_EXPR),
   },
   {
      EVO_Parameter::MIN_CONSTRAINT,
      "MinConstraint",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE),
   },
   {
      EVO_Parameter::MAX_CONSTRAINT,
      "MaxConstraint",
      EXPR_ANY,
      ExprStatusType(SYSTEM_DEFINED_TYPE
                     | SYSTEM_DEFAULTED_VALUE),
   }
};

EVO_Parameter::
EVO_Parameter(const char*     const name,
              const EVO_Spec* const parent,
              bool anonymousOk)
   : BaseSymbol(name, EV_PARAM, NULL, TRUE, anonymousOk),
     Parent(*parent),
     Value(NO_PARAM_EXPR,
           START_EXTERNAL_EXPRS - NO_PARAM_EXPR,
           EXPR_NONE,
           this,
           GetSharedString("Values")),
     NumAllocedExprs(0),
     Category(0,1,EXPR_INTEGER,this, GetSharedString("Categories")),
     NumMasksWithMeas(0),
     TransactionCount(ev_ExprAssignTransactionCount())
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
   AddAncestor(parent);
   InitInternalExpressions();

   // If this object was overlayed, this will replace the EVO_NullSymbols
   // in its ancestors with this object.
   CheckNullReplace();

}

EVO_Parameter::
EVO_Parameter(const char* the_name )
   : BaseSymbol(the_name, EV_PARAM),
     Parent(),
     Value(NO_PARAM_EXPR,
           START_EXTERNAL_EXPRS - NO_PARAM_EXPR,
           EXPR_NONE,
           this,
           GetSharedString("Values")),
     NumAllocedExprs(0),
     Category(0,1,EXPR_INTEGER,this, GetSharedString("Categories")),
     NumMasksWithMeas(0),
     TransactionCount(ev_ExprAssignTransactionCount())
{
   // If this object was overlayed, this will replace the EVO_NullSymbols
   // in its ancestors with this object.
   CheckNullReplace();
}

EVO_Parameter::
EVO_Parameter(const EVO_Spec* const parent)
   : BaseSymbol(EV_PARAM),
     Value(NO_PARAM_EXPR,
           START_EXTERNAL_EXPRS - NO_PARAM_EXPR,
           EXPR_NONE,
           this,
           GetSharedString("Values")),
     NumAllocedExprs(0),
     Category(0,1,EXPR_INTEGER,this,GetSharedString("Categories")),
     NumMasksWithMeas(0),
     TransactionCount(ev_ExprAssignTransactionCount())
{
   if (parent)
     Parent = BaseSymbolPtr(*parent);
   else 
     Parent = BaseSymbolPtr();

   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
   AddAncestor(parent);
   InitInternalExpressions();
}

EVO_Parameter::
EVO_Parameter(const EVO_Parameter&  other,
              const EVO_Spec*      const parent)
  
   : BaseSymbol(other),
     Value(NO_PARAM_EXPR,
           START_EXTERNAL_EXPRS - NO_PARAM_EXPR,
           EXPR_NONE,
           this,
           GetSharedString("Values")),
     NumAllocedExprs(0),
     Category(0,1,EXPR_INTEGER,this,GetSharedString("Categories")),
     NumMasksWithMeas(0),
     TransactionCount(ev_ExprAssignTransactionCount())
{
   if (parent)
     Parent = BaseSymbolPtr(*parent);
   else 
     Parent = BaseSymbolPtr();

   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   AddAncestor(parent);
   InitInternalExpressions();

   // I can't initialize this directly by using the ev_ArrayOfExpr copy constructor
   // because the internal expressions they refer to wouldn't exist at that point.
   // I'm calling AllocExpr so that we get the aliases and the category expressions
   // set up.
   int len = other.Value.GetLen();
   for (int valIndex = 0; valIndex < len; valIndex++) {
     Expr *otherExpr = other.Value.GetElement(valIndex);
     if (otherExpr) {
       Expr* newExpr = AllocExpr(valIndex);
       newExpr->Change(otherExpr->GetString());
     }
   }

}

EVO_Parameter::
~EVO_Parameter()
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // diana, 7/31/07, spr113977
   // Trying to get overlay of a spec object to work which means that the Mask
   // ancestors of the Parameter need to handle the EVO_NullObject/EVO_Parameter
   // swapping.  I added that then discover this code below. This will result in the
   // EVO_Mask::SetAncChange function reacting to the delete before it gets the null
   // object to switch in.  I am not sure why this is here because
   // BaseStatusObj::Destruct takes care of this for the delete case.
   // I am going to comment it out and hope for the best.
   /*
   int num = NumAncestors();
   BaseStatusObj** ancestor = (BaseStatusObj**)(alloca(num*sizeof(BaseStatusObj**)));
   // use alloca() instead of malloc so I don't need to worry about freeing it.
    
   int ii = 0; 
   for ( ii = 0; ii < num; ii++)
      // Notify all the ancestors that this parameter is being deleted. This
      // should most affect Mask objects.
   {
      ancestor[ii] = GetAncestor(ii);
   }
   for (ii = 0; ii < num; ii++)
   {
      ancestor[ii]->SetAncChange(this, EVO_Status::DeletedSubObj);
   }
   */
   
   // diana, 12/11/03, (found in ostore)
   // I changed this to delete the expression from the end of the list first because
   // our internal expressions, which are at the beginning of the list, were added
   // explicitly as dependents of the expressions in the categories by
   // EVO_Parameter::UserExprParsed. If we delete the internal expressions first then
   // they will still be in those dependent lists when those expressions are deleted. 
    int min = Value.GetMin();
    int len = Value.GetLen();
    for (int ee = (min + len - 1); ee >= min; ee--)
    {
       delete GetExpr(ee);
       Value.RemoveElement(ee);
    }

    min = Category.GetMin();
    len = Category.GetLen();
    for (int cc = min; cc < (min + len); cc++)
    {
       delete Category.GetElement(cc);
    }
}

Expr* EVO_Parameter::
GetExpr(int const value_index) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* rval = NULL;
   if ((value_index >= Value.GetMin())
       && (value_index <= LargestValueIndex()))
   {
      rval = Value.GetElement(value_index);
   }
   return rval;
}

Expr* EVO_Parameter::
GetMaskedExpr() const
{
   return GetExpr(GetMaskIndex());
}

boolean EVO_Parameter::
CheckForMeasure (const Expr *expr) const
{
    if (expr != NULL) {
	if (expr == GetExpr(MEASURED))		/* Measured does not have USER_SPEC_EXPR set */
	    return TRUE;
	if (expr -> IsStatusFlagSet(SELECTED_SPEC_EXPR)) {		/* This is the selected expression */
    	    int mask_index = GetMaskIndex ();
    	    if (mask_index == MEASURED)
	    	return TRUE;
	    /* test for volatile/run time variant */
	    EVO_Spec* spec_ptr = GetParentSpec();
	    if (spec_ptr) {
		if ((spec_ptr -> IsCachedCatExprStatusSet(VOLATILE_EXPR) == TRUE) ||
		    (spec_ptr -> IsCachedCatExprStatusSet(RUN_TIME_VARIANT) == TRUE))
		    return TRUE;
	    }
	    
    	    Expr *ee = GetExpr(mask_index);
    	    if (ee != NULL)
	    	return ee -> CheckForMeasure();
	}
	else if (expr -> IsStatusFlagSet(USER_SPEC_EXPR)) {		/* One of the internal spec expressions */
					/* Search in the category expressions to see if it's there */
      	    int min = Category.GetMin();
            int len = Category.GetLen();
      	    for (int ii = min; ii < (min + len); ii++) {
         	Expr* ee = Category.GetElement(ii);
         	if (ee == expr) {
		    int pindex = ParamIndex (GetExpr(MASK)->GetIntValue(), ii);
		    if (pindex == MEASURED)
			return TRUE;
		    Expr *ee2 = GetExpr (pindex);
		    if (ee2 != NULL)
			return ee2 -> CheckForMeasure();
		}
	    }
	}
    }
    return FALSE;
}

Expr* EVO_Parameter::
AllocExpr(int const value_index)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* rval = NULL;
   if (value_index >= 0)
   {
      rval = GetExpr(value_index);
      if (rval == NULL)
      {

         int category_number = EVO_Spec::GetCategoryNumber(value_index);
         if( GetParentSpec() ) GetParentSpec()->VerifyCategoryExists(category_number);
         AllocCategoryExpression(category_number);

         EVO_Parameter::ParamExpression subcat_num = GetSubcategory(value_index);
         const char* subcat_tag                    = GetParamExprTag(subcat_num);
         const SharedString& i_cat_tag             = GetCategoryIName(category_number);
         const SharedString& e_cat_tag             = GetCategoryName(category_number);
         rval = new(BASE_SYMBOL_SHMINFO) Expr(*this, GetSharedString(subcat_tag),
					      &i_cat_tag);
         rval->SetAlias(GetSharedString(subcat_tag), &e_cat_tag);
         if (Value.GetType().GetType() != EXPR_NONE)
            rval->FixType(Value.GetType());
         if (value_index >= (Value.GetMin() + Value.GetLen()))
            Value.InsertElement(value_index, rval);
         else
            Value.SetElement(value_index, rval);
         NumAllocedExprs++; 
         MarkInternalNeedsParse();
         // Make sure to force the internal expressions to reparse 
      }
   }
   return rval;
}

void EVO_Parameter::InternalDeleteExpr(int value_index)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* expr = GetExpr(value_index);

   if (expr != NULL)
   {
      delete expr;
      Value.RemoveElement(value_index);

      // Now reinherit for the deleted expression as needed.
      if (value_index >= 0)
	PropagateCategoryInheritance(value_index);
   }
}

void EVO_Parameter::
DeleteExpr(int const value_index)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // Note - not allowed to deleted the exprs generated from category inheritance
   // The user can override them by simply changing them, but they can't be deleted.
   // Also, the only internal expressions the user can delete are the min and max
   // constraint -- and we don't actually want to delete those expressions,
   // just reset them.
   if (!IsInheritedExpr(value_index)) {
     if (value_index >= 0)
       InternalDeleteExpr(value_index);
     else if (value_index == MIN_CONSTRAINT  ||  value_index == MAX_CONSTRAINT) {
       Expr *constraint = GetExpr(value_index);
       if (constraint) {
	 constraint->Change("");
	 if (value_index == MIN_CONSTRAINT)
	   constraint->Jam(EV_MIN_CONSTRAINT);
	 else 
	   constraint->Jam(EV_MAX_CONSTRAINT);
       }
     }
   }
}





int findFirstAndLastChar(const char *str, const char *&first, const char *&last)
{
  int actualLength = 0;
  if (str == NULL)
    return actualLength;

  // find the first non-whitespace character
  const char *firstChar = NULL;
  for (const char *strVal = str; strVal && *strVal != '\0' && firstChar == NULL;
       strVal++)
    if (*strVal != ' ' &&  *strVal != '\t' && *strVal != '\n')
      firstChar = strVal;

  // find the last non-whitespace character
  int len = strlen(str);
  const char *lastChar = NULL;
  int numChecked = 0;
  for (const char *strEnd = str + len - 1; lastChar == NULL  &&  numChecked != len;
       strEnd--, numChecked++)
    if (*strEnd != ' ' &&  *strEnd != '\t' && *strEnd  != '\n')
      lastChar = strEnd;

  // if the string is all whitespace, first and last are not set
  if (firstChar && lastChar) {
    first = firstChar;
    last = lastChar;
    actualLength = lastChar - firstChar + 1;
  }
  
  return actualLength;
}

boolean EVO_Parameter::ChangeExpr(int value_index, const char *expr_str)
{
  boolean status = TRUE;

  // Find the first/last non-whitespace characters in the given expression string.
  // We use this to determine if the string is empty (null or all whitespace)
  // as well as to determine if the expression has really been changed.
  const char *firstNewChar = NULL;
  const char *lastNewChar = NULL;
  int newLen = findFirstAndLastChar(expr_str, firstNewChar, lastNewChar);
  
  Expr *expr = GetExpr(value_index);
  if (newLen == 0) {
    // The string was empty or all white space.
    // If we have an expression then delete it - this version of DeleteExpr won't
    // delete an inherited expression and that's what we want.
    if (expr)
      DeleteExpr(value_index);
  }
  else {
    if (expr == NULL)
      expr = AllocExpr(value_index);
    else {  // make sure the expr was really changed
      // find the first/last non-whitespace characters of the present expr
      const char *existingFirstChar = NULL;
      const char *existingLastChar = NULL;
      int presentLen = findFirstAndLastChar(expr->GetString(),
					    existingFirstChar, existingLastChar);

      // Note that this check will not detect the same string with extra whitespace
      // in the middle. But I am willing to live with that.
      if (newLen == presentLen &&
	  strncmp(firstNewChar, existingFirstChar, newLen) == 0)
	// same expr - just return
	return status;

      // reset any previously inherited expressions
      expr->ResetStatusFlag(INHERITED);
    }
    
    // LTXun01703, 11/99: if this expression is the only user expression, 
    // and if it doesn't have any dependents, then it is ok for them to change the type.
    //  Just unfix the type and let SetChange__vtl fix up the types again.
    int only_one = FindSingleUserExprIndex();
    if (only_one >= 0 && only_one == value_index) {
      // Suspend error reporting while evaluating the string as a temporary expression
      Expr::SuspendErrorReports(); Expr tempExpr(expr_str); Expr::ResumeErrorReports();
      if (!tempExpr.GetExprType().Identical(expr->GetExprType())) {
	// make sure there are no dependents
	int hasDependents = 0;
	
	// This is where the dependents would be for references to this param
	// external to this spec.
	if (Value.GetElement(SELECTED) &&
	    Value.GetElement(SELECTED)->NumberDirectDescendents() > 0)
	  hasDependents = 1;

	// This is where the dependents would be for references to this param
	// internal to this spec.
	int category_number = EVO_Spec::GetCategoryNumber(value_index);
	if (Category.GetElement(category_number) &&
	    Category.GetElement(category_number)->NumberDirectDescendents() > 0)
	  hasDependents = 1;
	
	if (hasDependents)
	  tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_1_STR", 0,
			   __FILE__, __LINE__,
			   "This parameter is referenced in other expressions."
			   "Changing it's type is not permitted!!");
	else
	  expr->FixType(EXPR_ANY); // this unfixes the type
      }
    }
    
#if PHASE_EXEC_LIB
    // Save the existing ProcessType, before overwriting with PROC_UI. After calling
    // Change(...) method, restore the original ProcessType. Need to force the
    // ProcessType to PROC_UI, in order for it to mark Objects MCL dirty for any
    // changes made by current expression.
    ExprProcessType original_expr_type = Expr::GetProcessType ();
    Expr::SetProcessType (EXPR_PROC_UI);
#endif
    status = expr->Change(expr_str);
#if PHASE_EXEC_LIB
    Expr::SetProcessType (original_expr_type);
#endif
  }

  LTXC::UBI::Events::SendChangedEvent(GetParentSpec());

  return status;
}


void EVO_Parameter::
InsertSlot(int const how_many, int const at)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if (at >= Value.GetMin())
   {
      for (int ii = 0; ii < how_many; ii++)
      {
         Value.InsertElement(at, NULL);
      }
   }
}

void EVO_Parameter::
DeleteSlot(int const how_many,
           int const at,
           boolean const delete_exprs)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if (at >= Value.GetMin())
   {
      for (int ii = 0; ii < how_many; ii++)
      {
         if (at+ii <= LargestValueIndex())
         {
            if (delete_exprs)
               DeleteExpr(at+ii);
            else
               Value.RemoveElement(at+ii);
            Value.DeleteElement(at+ii);
            // This squeezes the array down at after.
         }
         else
            break;
      }
   }
}

void EVO_Parameter::
InsertCategory(int category)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    InsertSlot(NumSubcategories(), EVO_Spec::GetMinIndex(category));
    Category.InsertElement(category, NULL);
    AllocCategoryExpression(category);
}

void EVO_Parameter::
DeleteCategory(int category)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // diana, spr76976, 7/2003
   // This method is called by EVO_Spec::DeleteCategory for each of its parameters.
   // But if a parameter has no entries in this category, or any of the categories
   // after it, then there will not be an element for this category in the Category
   // array, in particular in the old spec syntax. So check and just return if the
   // category number is bigger than this Category array.
   if (category > (Category.GetMin() + Category.GetLen() - 1))
     return;
   
   int min_index = EVO_Spec::GetMinIndex(category);
   for (int ii = 0; ii < NumSubcategories(); ii++)
      // delete NumSubcategory elements starting at min_index. 
   {
      if (GetExpr(min_index) != NULL)
         InternalDeleteExpr(min_index);
      if (min_index < Value.GetMin() + Value.GetLen())
	 Value.DeleteElement(min_index);
   }
   Expr* cat = Category.GetElement(category);
   if (cat != NULL)
   {
      int num = Value.GetMin() + Value.GetLen();
      for (int jj = START_EXTERNAL_EXPRS;
           jj < num;
           jj++)
      {
         Expr* ee = GetExpr(jj);
         if (ee != NULL)
            ee->RemoveDependent(*cat);
      }
      delete cat;
      Category.RemoveElement(category);
   }
   Category.DeleteElement(category);
}

void EVO_Parameter::
SetMask(int const mask_val)
{
/* 4-28-04 Mark Deome. This routine is used very heavily in the run-time
 		       under the EVO_Test::ExecMasks call. Please make all
                       effort to keep this routine as fast as possible. If
		       you add any functionality, please measure the execution
		       time in EXEC_LIB before and after your change. */
   Expr* mask = Value.GetElement(MASK);
   if (mask != NULL) {
     if (mask_val == NO_PARAM_EXPR)
       mask->JamLazy(TR_NO_INT);
     else
       mask->JamLazy((double)mask_val);
   }
}

int EVO_Parameter::
GetMask() const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* mask = Value.GetElement(MASK);
   EV_ASSERT0(mask != NULL, "Got a NULL mask expression!!!\n");
   return mask->GetIntValue();
}

void EVO_Parameter::
InitInternalExpressions()
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   int id = 0; 
   for ( id = 0; id < EV_DIM(ParamExprTags); id++)
      // First pass, just make all the expressions
   {
      ParamExpression param_expr = ParamExprTags[id].ParamExprVal;
      if (Value.GetElement(param_expr) == NULL)
      {
         Expr* i_expr = new(BASE_SYMBOL_SHMINFO) Expr(*this,
                                 GetSharedString(ParamExprTags[id].Tag));
         if (ParamExprTags[id].DefaultType != EXPR_ANY)
            i_expr->FixType(ParamExprTags[id].DefaultType);
         Value.SetElement(param_expr, i_expr);
      }
   }
   char buf[PARAM_MAX_EXPR_LEN]; // diana, spr99182
   double jam_value = TR_NO_FLOAT; 
   for (id = 0; id < EV_DIM(ParamExprTags); id++)
      // Second pass, put in the default expressions.
   {
      buf[0]                     = '\0'; // initialize
      jam_value                  = TR_NO_FLOAT; 
      ParamExpression param_expr = ParamExprTags[id].ParamExprVal;
      Expr* i_expr               = Value.GetElement(param_expr);
      switch(param_expr)
      {
         case ISELECTED:
         sprintf(buf,
                 "EVP_GetParamValue(EVP_GetParamIndex(.%s, %s.%s), .%s, %s)",
                 EV_NS(GetParamExprTag(MASK)),
                 EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL ),
                 EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::CATEGORY)),
                 EV_NS(GetParamExprTag(NO_PARAM_EXPR)),
                 EV_NS(to_cmd_line()));
         break;
         
         case VOUT:
         sprintf(buf,
                 "EVP_CalcValueRatio(.%s,%s.%s)",
                 EV_NS(GetParamExprTag(ISELECTED)),
                 EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
                 EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::RATIO)));
         break;
         
         case MINIMUM:
         // see iselected, but with a fixed mask of Parameter.Min
         sprintf(buf,
                 "EVP_GetParamValue(EVP_GetParamIndex(%d, %s.%s), .%s, %s)",
                 EVO_Parameter::MINIMUM,
                 EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
                 EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::CATEGORY)),
                 EV_NS(GetParamExprTag(NO_PARAM_EXPR)),
                 EV_NS(to_cmd_line()));
         break;
         
         case TYPICAL:
         // see iselected, but with a fixed mask of Parameter.Typ
         sprintf(buf,
                 "EVP_GetParamValue(EVP_GetParamIndex(%d, %s.%s), .%s, %s)",
                 EVO_Parameter::TYPICAL,
                 EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
                 EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::CATEGORY)),
                 EV_NS(GetParamExprTag(NO_PARAM_EXPR)),
                 EV_NS(to_cmd_line()));
         break;
         
         case MAXIMUM:
         // see iselected, but with a fixed mask of Parameter.Max
         sprintf(buf,
                 "EVP_GetParamValue(EVP_GetParamIndex(%d, %s.%s), .%s, %s)",
                 EVO_Parameter::MAXIMUM,
                 EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
                 EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::CATEGORY)),
                 EV_NS(GetParamExprTag(NO_PARAM_EXPR)),
                 EV_NS(to_cmd_line()));
         break;
         
         case SELECTED:
         // if (spec.mode, Parameter.iselected, Parameter.vout)
         sprintf(buf,
                 "ValidRange(.%s,select(%s.%s,.%s,.%s),.%s)",
                 EV_NS(GetParamExprTag(MIN_CONSTRAINT)),
                 EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
                 EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::MODE)),
                 EV_NS(GetParamExprTag(ISELECTED)),
                 EV_NS(GetParamExprTag(VOUT)),
                 EV_NS(GetParamExprTag(MAX_CONSTRAINT)));
         break;
         
         case MEASURED:
         i_expr->SetStatusFlag(OUTPUT_EXPR);
	// Taken out as part of LTXun19391 .MED.         i_expr->SetRunTimeVariant();
         i_expr->SetPersistance(PERSIST_DEVICE);
         // Need to do this because of the Change call below.
         break;
         
         case MIN_CONSTRAINT:
         jam_value = EV_MIN_CONSTRAINT;
         break;
         
         case MAX_CONSTRAINT:
         jam_value = EV_MAX_CONSTRAINT;
         break;
         
         case NO_PARAM_EXPR:
         jam_value = 1.0;
         break;
         
         case MASK:
         jam_value = (double)NO_PARAM_EXPR;
         break;
         
         case START_EXTERNAL_EXPRS:
         default:
         break;
      }
      if (buf[0] != '\0')
         i_expr->Change(buf);

      if (jam_value != TR_NO_FLOAT)
         i_expr->Jam(jam_value);

      i_expr->SetStatusFlag(ParamExprTags[id].DefaultStatus);
   }
}

const SharedString& EVO_Parameter::
GetCategoryName(int const category_number) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
   if( GetParentSpec() ) 
      return GetParentSpec()->GetSharedCategoryName(category_number);

   static SharedString temp( FALSE );
   return temp;
}

const SharedString& EVO_Parameter::
GetCategoryIName(int const category_number) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
   if( GetParentSpec() )
      return GetParentSpec()->GetCategoryIName(category_number);

   static SharedString temp( FALSE );
   return temp;
}

const char* EVO_Parameter::
GetParamExprTag(EVO_Parameter::ParamExpression const expr_val)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   for (int ii = 0; ii < EV_DIM(ParamExprTags); ii++)
   {
      if (ParamExprTags[ii].ParamExprVal == expr_val)
         return ParamExprTags[ii].Tag;
   }
   return "";
}

EVO_Parameter::ParamExpression EVO_Parameter::
GetParamExprTagValue(const char* const expr_tag)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if (expr_tag != NULL)
   {
      for (int ii = 0; ii < EV_DIM(ParamExprTags); ii++)
      {
         if ((ParamExprTags[ii].Tag != NULL)
             && (strcmp(ParamExprTags[ii].Tag, expr_tag) == 0))
         {
            return ParamExprTags[ii].ParamExprVal;
         }
      }
   }
   return EVO_Parameter::NO_PARAM_EXPR;
}

int EVO_Parameter::
ParamIndex(int const mask,
           int const category)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   int rval = NO_PARAM_EXPR;
   if (mask != TR_NO_INT)
   {
      if ((mask == MEASURED)
          || (mask >= START_EXTERNAL_EXPRS))
         // If the mask_num is MEASURED, then we don't care what the value of
         // category is, just return mask as the index.
      {
         rval = mask; 
      }
      else if ((category != TR_NO_INT)
               && (IsSubcategory((ParamExpression const)mask)))
         // Now if we have a valid category, and a valid subcategory, then
         // calculate the index into the ExprArray and set that as the return
         // value.
      {
         rval = EVO_Parameter::START_EXTERNAL_EXPRS
                + (mask - EVO_Parameter::MINIMUM)
                + (NumSubcategories() * category);
      }
   }
   return rval;
}

int EVO_Parameter::
GetMaskIndex() const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* ee = GetExpr( MASK );
   return ParamIndex( ee ? ee->GetIntValue() : TR_NO_INT,
                     ( GetParentSpec()
                       ? GetParentSpec()->GetActiveCategory()
                       : 0 ));
}

void EVO_Parameter::
IncNumMasksWithMeas()
{
   // If we're the first, be sure to parse the internals
   if (NumMasksWithMeas == 0)
      MarkInternalNeedsParse();

   // Make sure that we have a valid array ID in the measured column if it's masked and
   // the type is array
   if( GetParameterType().GetType() == EXPR_ARRAY ) {
       // Get the measured column's expression
       Expr *meas_expr = GetExpr( MEASURED );

       // Don't do anything unless we don't have a valid array ID
       if( !meas_expr->GetArrayId().IsValid() ) {
	   // Search through the Max/Min/Typ values for a valid array
	   for( int i = 0; i <= LargestValueIndex(); i++ ) {
	       Expr *def_expr = GetExpr( i );

	       // If the array ID is valid then make a new one presizing to any this array ID
	       if( def_expr && def_expr->GetArrayId().IsValid() ) {

		   // Make a new array ID
		   ev_ArrayId tmp_id;
		   tmp_id.CopyAttrs( def_expr->GetArrayId() );

		   // Jam that ID back into it
		   meas_expr->Jam( tmp_id );
		   break;
	       }
	   }
       }
   }

   // Increment the reference count
   NumMasksWithMeas++;
}

void EVO_Parameter::
DecNumMasksWithMeas()
{
   NumMasksWithMeas--;
   if (NumMasksWithMeas <= 0)
   {
      NumMasksWithMeas = 0;
      MarkInternalNeedsParse();
   }
}

int EVO_Parameter::
GetParamExprId(ParamExpression const param_expr)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   for (int ii = 0; ii < EV_DIM(ParamExprTags); ii++)
   {
      if (ParamExprTags[ii].ParamExprVal == param_expr)
         return ii;
   }
   return -1;
}

int EVO_Parameter::
GetParamExprId(const char* const param_tag)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if (param_tag != NULL)
   {
      for (int ii = 0; ii < EV_DIM(ParamExprTags); ii++)
      {
         if ((ParamExprTags[ii].Tag != NULL)
             && (strcmp(ParamExprTags[ii].Tag, param_tag) == 0))
         {
            return ii;
         }
      }
   }
   return -1;
}

void EVO_Parameter::
FixupExprTypes(const ExprType& new_type)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if ((new_type.GetType() == EXPR_ANY_REAL)
       || (new_type.GetType() == EXPR_ANY)
       || (new_type.GetType() == EXPR_NONE))
   {
      return;
   }

   // LTXun18459/LTXun20261 - if the current type or the new type is EXPR_STRING,
   // then we need to fix the jammed value in some of the internal expressions. 
   enum NeedJam
   { NO_JAM,         // no jam needed, type did not change from/to a string
     JAM_NO_STRING,  // jam needed for non-strings, type was a string now its not
     JAM_FOR_STRING  // jam needed for strings, type was not a string now it is
   };
   NeedJam internals_need_jam = NO_JAM;
   if (Value.GetType().GetType() != new_type.GetType()) {
     if (Value.GetType().GetType() == EXPR_STRING)
       internals_need_jam = JAM_NO_STRING;
     else if (new_type.GetType() == EXPR_STRING)
       internals_need_jam = JAM_FOR_STRING;

     // if the new type is a string, do the jam here before the type is changed
     // if the old type is a string, do the jam below after the type is changed
     if (internals_need_jam == JAM_FOR_STRING) {
       Value.GetElement(MIN_CONSTRAINT)->Jam(0.0);
       Value.GetElement(MAX_CONSTRAINT)->Jam(0.0);
       Value.GetElement(NO_PARAM_EXPR)->Jam(0.0);
     }
   }
   
   Value.ChangeType(new_type);
   int ii = 0;
   for ( ii = 0; ii < EV_DIM(ParamExprTags); ii++)
   {
      if (ParamExprTags[ii].DefaultType == EXPR_ANY)
      {
         Expr* ee = GetExpr(ParamExprTags[ii].ParamExprVal);
         if (ee != NULL)
         {
            ee->FixType(new_type);
            if (ee->IsStatusFlagSet(OUTPUT_EXPR))
            {
               ee->JamType(new_type);
            }
         }
      }
   }

   Value.GetElement(NO_PARAM_EXPR)->FixType(new_type);
   for (ii = START_EXTERNAL_EXPRS; ii <= LargestValueIndex(); ii++)
   {
      Expr* ee = Value.GetElement(ii); 
      if (ee != NULL)
	ee->FixType(new_type);
   }

   int min_index = Category.GetMin();
   int len = Category.GetLen();
   for (ii = min_index; ii < (min_index+len); ii++)
   {
      Expr* ee = Category.GetElement(ii);
      if (ee != NULL)
         ee->FixType(new_type);
   }

   // LTXun18459/LTXun20261 - see comments above
   if (internals_need_jam == JAM_NO_STRING) {
     Value.GetElement(MIN_CONSTRAINT)->Jam(EV_MIN_CONSTRAINT);
     Value.GetElement(MAX_CONSTRAINT)->Jam(EV_MAX_CONSTRAINT);
     Value.GetElement(NO_PARAM_EXPR)->Jam(1.0);
   }
}

double EVO_Parameter::
GetValue(int const value_index) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* expr = GetExpr(value_index);
   if (expr != NULL)
      return expr->GetValue();
   return TR_NO_FLOAT;
}
   
int EVO_Parameter::
GetPriority() const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   return ( GetParentSpec() ? GetParentSpec()->FindParameterIndex(this) : 0 );
}

//Warning "A reference type cannot have a type qualifier" in WorkShop 6
//with arguments as "const char*& const". "const char* const &" and "const char*& const"
//are equivalent.
void EVO_Parameter::
ChangeExprLookupName__vtl(const Expr*  const context,
                          const char* const & subcat,
                          const char* const & cat,
                          const char* const &,
                          const char* const &,
                          const char* const &) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   if (context != NULL)
   {
      BaseSymbol* context_parent = context->GetBaseSymbol();
      if ((context_parent != NULL)
          && (context_parent->GetType() == EV_PARAM))
         // We only need to bother with this stuff if the context expression is
         // also an EVO_Parameter...
      {
         EVO_Parameter* parameter_context = (EVO_Parameter*)context_parent;
         if (parameter_context->GetParentSpec() == GetParentSpec())
            // ... and if the parameter_context is in the same spec sheet as
            // this is...
         {
            int index = parameter_context->FindExprIndex(context);
            if (index >= EVO_Parameter::START_EXTERNAL_EXPRS)
               // ... and the context is an expression in a category (i.e., not
               // an internal expression).
               //
               // Now that we know all that, we can check to see if we want to
               // modify the name of the expression being looked up to limit
               // its scope.
            {
               int cat_num = GetCategory(index); 
               if ((subcat == NULL)
                   && (cat == NULL))
                  // If both the subcategory name and category name are NULL,
                  // then set the the subcategory name to be the category name
                  // of category_num. I.e., if the lookup is going to be on
                  // the name of the parameter only, reference the value from
                  // the same category.
               {
               //subcat was defined as const. Castng it to a non const in order to reassign 
                 char*& non_const_subcat = (char*&)subcat;
                 non_const_subcat = (char*) GetCategoryIName(cat_num).GetString();
               }
               else if (cat == NULL)
                  // if the category is NULL, but the subcategory isn't, the
                  // set 'cat' to the category of category_num. So, if the
                  // user references 'param.subcat', then limit the lookup to
                  // the same category as the context.
               {
                  if (IsSubcategory(GetParamExprTagValue(subcat)))
                  {
                   //cat was defined as const. Castng it to a non const in order to reassign 
                   char*& non_const_cat = (char*&)cat;
                     non_const_cat = (char*)GetCategoryIName(cat_num).GetString();
                  } 
               }
               else
                  // Do nothing.
               {
               }
            }
         }
      }
   }
}

int EVO_Parameter::FindSingleUserExprIndex() const
{
  int IndexOfTheOnlyOne = -1;
  int FoundOne = FALSE;
  int largest_index = LargestValueIndex();
  for (int i = 0; i <= largest_index; i++) {
    Expr* value = Value.GetElement(i);
    if (value) {
      if (!FoundOne) {
	FoundOne = TRUE;
	IndexOfTheOnlyOne = i;
      }
      else
	IndexOfTheOnlyOne = -1;
    }
  }
  return IndexOfTheOnlyOne;
}

int EVO_Parameter::
FindExprIndex(const Expr* const value) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   int rval = -1;
   if (value != NULL)
   {
      int largest_index = LargestValueIndex();
      for (int index = START_EXTERNAL_EXPRS; index <= largest_index; index++)
         // index only needs to start at START_EXTERNAL_EXPRS because only expressions
         // past that can be in categories
      {
         if (Value.GetElement(index) == value)
         {
            rval = index;
            break;
         }
      }
   }
   return rval;
}

void EVO_Parameter::
MarkInternalNeedsParse()
{
   for (int ii = NO_PARAM_EXPR; ii < START_EXTERNAL_EXPRS; ii++)
   {
      Expr* ee = Value.GetElement(ii);
      if ((ee != NULL)
          && (ee->IsStatusFlagSet(USER_SPEC_EXPR) == TRUE)
          && ((ee->IsStatusFlagSet(JAMMED) == FALSE)
              || (ee->IsStatusFlagSet(OUTPUT_EXPR) == TRUE)))
      {
         ee->SetStatusFlag(NEEDS_PARSE);
         // Force a reparse so that all the dependencies are recalculated. 
         ee->MarkDependents(NEEDS_EVAL);
         // Dependents only need to reevaluate (which will cause 'ee' to
         // reparse, and if it fails then the dependents will need to
         // reparse). 
      }
   }
   int min = Category.GetMin();
   int len = Category.GetLen();
   for (int cat = min; cat < (min + len); cat++)
   {
      Expr* ee = Category.GetElement(cat);
      if (ee != NULL)
      {
         ee->SetStatusFlag(NEEDS_PARSE);
         // Force a reparse so that all the dependencies are recalculated. 
         ee->MarkDependents(NEEDS_EVAL);
         // Dependents only need to reevaluate (which will cause 'ee' to
         // reparse, and if it fails then the dependents will need to
         // reparse). 
      }
   }
}

void EVO_Parameter::
AllocCategoryExpression(int cat_num)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   Expr* ee = Category.GetElement(cat_num); 
   if (ee == NULL)
   {
      const SharedString& cat_name = GetCategoryIName(cat_num); 
      ee = new(BASE_SYMBOL_SHMINFO) Expr(*this, &cat_name);
      ee->SetStatusFlag(USER_SPEC_EXPR);
      if (cat_num >= (Category.GetMin() + Category.GetLen()))
         Category.InsertElement(cat_num, ee);
      else
         Category.SetElement(cat_num, ee);
      char buf[PARAM_MAX_EXPR_LEN]; // diana, spr99182
      sprintf(buf,
              "EVP_GetParamValue(EVP_GetParamIndex(.%s, %s.%s), .%s, %s)",
              EV_NS(GetParamExprTag(MASK)),
              EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
              EV_NS((char*)cat_name),
              EV_NS(GetParamExprTag(NO_PARAM_EXPR)),
              EV_NS(to_cmd_line()));
      ee->Change(buf);
   }
}



void EVO_Parameter::
DebugDump__vtl(      FILE*        file,
                     unsigned int indent,
                     const char*        selector) const
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // don't dump the BaseSymbol if a selector was passed
   if (selector == NULL)
     BaseSymbol::DebugDump__vtl(file, indent, selector);
   fprintf(file, "\n\n");

   fprintf(file, "%sDump of EVO_Parameter, selector %s, this = %0*tx\n",
           EV_NS(Indent(indent)), EV_NS(selector), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting

   fprintf(file, "%s%s\n", EV_NS(Indent(indent)), EV_NS(Id()));
   indent++;

   fprintf(file, "%sParentSpec = %s\n",
           EV_NS(Indent(indent)),
           EV_NS(GetParentSpec() ? Parent->Id() : NULL ));

   fprintf(file, "%sNumMasksWithMeas = %d\n",
           EV_NS(Indent(indent)), NumMasksWithMeas);
   if ((selector == NULL)
       || (strcmp(selector, "internals") == 0))
   {
      fprintf(file, "%sParameter type = %s\n", EV_NS(Indent(indent)), EV_NS(Value.GetType().PrintType()));
      fprintf(file, "%sInternal Values:\n", EV_NS(Indent(indent)));
      for (int ii = NO_PARAM_EXPR; ii < START_EXTERNAL_EXPRS; ii++)
      {
         fprintf(file, "%sValue[%d] = %s = %s\n",
                 EV_NS(Indent(indent+1)),
                 ii,
                 EV_NS(GetParamExprTag((ParamExpression)ii)),
                 EV_NS(Value.GetElement((ParamExpression)ii)->Id()));
      }
   }
   if ((selector == NULL)
       || (strcmp(selector, "user") == 0))
   {
      fprintf(file, "%sUser Values:\n", EV_NS(Indent(indent)));
      int min = Value.GetMin();
      int len = Value.GetLen(); 
      for (int ii = START_EXTERNAL_EXPRS;
           ii < (min + len);
           ii++)
      {
         Expr* ee = Value.GetElement(ii);
         if (ee != NULL)
         {
            fprintf(file, "%sValue[%d] = %s\n",
                    EV_NS(Indent(indent+1)),
                    ii,
                    EV_NS(Value.GetElement(ii)->Id()));
         }
      }
   }
   if ((selector == NULL)
       || (strcmp(selector, "categories") == 0))
   {
      fprintf(file, "%sCategories:\n", EV_NS(Indent(indent)));
      int min = Category.GetMin();
      int len = Category.GetLen();
      for (int ii = min; ii < (min + len); ii++)
      {
         Expr* ee = Category.GetElement(ii);
         if (ee != NULL)
         {
            fprintf(file, "%sCategory[%d] = %s\n",
                    EV_NS(Indent(indent+1)),
                    ii,
                    EV_NS(ee->Id()));
         }
      }
   }
}

void EVO_Parameter::
UserExprEvaluated(const Expr*)
{
}

void EVO_Parameter::
UserExprParsed(const Expr* expr)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   // These are flags used by the expression processor in parse.cxx. I set them
   // up as needed here to cause the right thing to happen.
   extern boolean tr_volatile_flag;
   extern boolean tr_multivalue_flag;
   extern boolean tr_variant_flag;

   int start = 0;
   int stop = ((Value.GetMin() + Value.GetLen()) - 1);
   // Either work on the meas or don't depending on how many mask objects
   // actually mask the measured column.
    
   if (NumMasksWithMeas == 0)
   {
      start = 0; // don't deal with measured.
      Expr *mea = GetExpr(MEASURED);
      if (mea)
         mea->RemoveDependent(*expr);
   }
   else
   {
      Expr* ee = GetExpr(MEASURED);
      if (ee != NULL)
      {
         ee->AddDependent(*expr);
         if (ee->IsStatusFlagSet (VOLATILE_EXPR))
            tr_volatile_flag = TRUE;
         if (ee->IsStatusFlagSet (RUN_TIME_VARIANT))
            tr_variant_flag = TRUE;
         if (ee->IsStatusFlagSet (MULTI_VALUED))
            tr_multivalue_flag = TRUE;
      }
   }

   // Now check to see if expr is a Category expression. If so, limit the work
   // to that category only.

   int cat_min = Category.GetMin();
   int cat_len = Category.GetLen();
   for (int cat = 0; cat < (cat_min+cat_len); cat++)
   {
      Expr* cat_expr = Category.GetElement(cat);
      if ((cat_expr != NULL)
          && (cat_expr == expr))
         // Now limit the list of expressions we deal with to the ones in this
         // category only.
      {
         int new_start = ParamIndex(MINIMUM, cat);
         int new_stop = ParamIndex(MAXIMUM, cat);

         start = (new_start <= stop ? new_start : INT_MAX);
         stop = (new_stop <= stop ? new_stop : stop);
         break;
      }
   }
   
   for (int ii = start; ii <= stop; ii++)
   {
      Expr* ee = Value.GetElement(ii);
      if (ee != NULL)
      {
         ee->AddDependent(*expr);
         if (ee->IsStatusFlagSet (VOLATILE_EXPR))
            tr_volatile_flag = TRUE;
         if (ee->IsStatusFlagSet (RUN_TIME_VARIANT))
            tr_variant_flag = TRUE;
         if (ee->IsStatusFlagSet (MULTI_VALUED))
            tr_multivalue_flag = TRUE;
      }
   }
}

void EVO_Parameter::
ConvertToMultivalued(const Expr*)
{
}

void EVO_Parameter::
SetupVOut(int start_mask, int stop_mask)
{
   const char* start = GetExpr(start_mask)->GetValue(NATURAL_FORMAT);
   const char* stop  = GetExpr(stop_mask)->GetValue(NATURAL_FORMAT);

   char buf[PARAM_MAX_EXPR_LEN];  // diana, spr99182
   sprintf(buf,
           "%s+((%s-%s)*%s.%s)",
           EV_NS(start),
           EV_NS(stop),
           EV_NS(start),
           EV_NS(GetParentSpec() ? Parent->GetFullName() : NULL),
           EV_NS(EVO_Spec::GetSpecExprTag(EVO_Spec::RATIO)));
   GetExpr(VOUT)->Change(buf);
}

void EVO_Parameter::
SetChange__vtl(const EVO_Status& status_flags)
{
   tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

   int changed_index = -1;

   // D. Snitily, LTXun08023:
   // Added a new status type and a new transaction count to expressions and modified
   // this code to use it. This was necessary so that the change would be properly
   // detected during the original parse.
   //
   // The notification of the original status, EVO_Status::ChangedExpr, occurs at the
   // beginning of parse, instead of at the end. And furthermore, the trigger used to
   // figure out which expression changed was it's transaction count, which is not
   // updated until the expression's value changes. Hence in most cases, when this
   // function was called during the orignal parse, the transaction count check
   // wouldn't find anything, and even if it did, the expression often had neither a
   // type nor a string, so this code would not do what it was intended to do. It was
   // working as a result of some strange side effects that resulted from reparsing
   // other non-user expressions of the parameter during evaluation.
   //
   // Because of this behavior, the inheritance was often being propagated during
   // the reparse and evaluation of the UpdateDependents code. Then the updates I needed
   // to make to inheritance for this spr, started causing the expression to detect
   // what it thought was a circular dependency because it was happening during an
   // evaluation loop instead of during the original parse.
   
   //boolean exprChanged = status_flags.IsChangeBitSet (EVO_Status::ChangedExpr);
   boolean exprChanged = status_flags.IsChangeBitSet (EVO_Status::ChangedExprEquation);

   if (exprChanged) {
     int largest_index = LargestValueIndex();
     
     // If we have not already typed this parameter, then we search for the
     // expression that parsed and use it to type this parameter. Otherwise
     // use the transaction count to figure out which expression changed.
     // LTXun01703, 11/99: Add code so param type can be changed if there is 
     // only one cell filled in.
     int DoType = (Value.GetType().GetType() == EXPR_NONE);
     if (!DoType) {
       int OnlyOne = FindSingleUserExprIndex();
       if (OnlyOne >= 0)
	 DoType = TRUE;
     }

     for (int ii = 0; changed_index < 0 && ii <= largest_index; ii++) {
       Expr* value = Value.GetElement(ii);
       if (value != NULL  &&  DoType) {
	 ExprFundementalType type = value->GetFundementalType();
	 if (type != EXPR_NONE && type != EXPR_ANY_REAL && type != EXPR_ANY) {
	   // Found the right expression, and it has a type so it parsed
	   // correctly. Now change the parameter to match its type.
	   ExprType new_type = value->GetExprType();
	   FixupExprTypes(new_type);
	   changed_index = ii;
	 }
       }
       else if (value != NULL &&
		value->GetParseTransactionCount() > TransactionCount) {
	 changed_index = ii;
       }
     }
   }
   
   // Propagate inheritance for the expression that changed.
   if (changed_index >= 0) {
     // Update our transaction count before we do the propagation. Propagating
     // may result in recursion back into this routine and we need to find the
     // new expr that changed not this one.
     TransactionCount = ev_ExprAssignTransactionCount();

     PropagateCategoryInheritance(changed_index);
   }


   WNQueue SetupNotify(__FILE__, __LINE__);
   if( GetParentSpec() ) GetParentSpec()->QueueEvent();
}




/*********************************************************************************
 *
 * New code to support category inheritance
 *
 */

void EVO_Parameter::AddCategoryInheritance(int fromCatNum, int toCatNum)
{
  int minFromIndex = EVO_Spec::GetMinIndex(fromCatNum);
  int minToIndex  = EVO_Spec::GetMinIndex(toCatNum);
  for (int i = 0; i < NumSubcategories(); i++)
    PropagateCellInheritance(minFromIndex + i, minToIndex + i);
}


void EVO_Parameter::DeleteCategoryInheritance(int toCatNum)
{
  int minIndex = EVO_Spec::GetMinIndex(toCatNum);
  for (int i = 0; i < NumSubcategories(); i++)
    if (IsInheritedExpr(minIndex + i))
      InternalDeleteExpr(minIndex + i);
}


boolean EVO_Parameter::IsInheritedExpr(int exprIndex) const
{
  if (exprIndex >= 0) {
    Expr* expr = GetExpr(exprIndex);

    if (expr && expr->IsStatusFlagSet(INHERITED))
      return TRUE;
  }
  return FALSE;
}


void
EVO_Parameter::PropagateCellInheritance(int fromIndex, int toIndex)
{
  // If the cell inheriting from has been deleted and the cell inheriting to
  // is not user defined, then we need to delete that too.
  if (GetExpr(fromIndex) == NULL) {
    if (IsInheritedExpr(toIndex))
      InternalDeleteExpr(toIndex);
  }
  else if (GetExpr(toIndex) == NULL || GetExpr(toIndex)->IsStatusFlagSet(INHERITED)) {

    Expr *inheritedExpr = GetExpr(toIndex);
    if (inheritedExpr == NULL)
      inheritedExpr = AllocExpr(toIndex);

    /*
     * D. Snitily, LTXun08023: our original approach was to create an expression that
     * referenced the parent cell. The problem with that was that parameters which
     * reference other parameters in the same spec always use the value of that
     * parameter from the same category. If we then subsequently inherit that into
     * another category, it will continue to use the value from the first category
     * instead of from its own. Now we just copy the expression from the inheritance
     * parent. But that means that when that expression changes, all the ones
     * inheriting from it must change as well. Hence, it was no longer sufficient to
     * execute this code only when GetExpr(toIndex) was NULL, and the additional
     * clause was add to the if above.
     * See also changes that were made to v__SetChange.
    EVO_Parameter::ParamExpression parentSubCat = GetSubcategory(fromIndex);
    const char* subcatName = GetParamExprTag(parentSubCat);

    int parentCat = EVO_Spec::GetCategoryNumber(fromIndex);
    const char* catName = GetCategoryName(parentCat).GetString();

    char *newRef = new char[strlen(subcatName) + strlen(catName) + 3];
    sprintf(newRef, ".%s.%s", subcatName, catName);
    */
    
    const char *newRef = GetExpr(fromIndex)->GetString();
    inheritedExpr->Change(newRef);
    inheritedExpr->SetStatusFlag(INHERITED);

    //if( newRef ) delete[] newRef;
  }
}


void EVO_Parameter::PropagateCategoryInheritance(int changedExprIndex)
{
  int changedCatNumber = EVO_Spec::GetCategoryNumber(changedExprIndex);
  EVO_Parameter::ParamExpression changedSubCat = GetSubcategory(changedExprIndex);

  // If the change to the changed expression was to delete it, and if we have
  // an inheritance parent, then we need to revert it back to use the inheritance.
  if (GetExpr(changedExprIndex) == NULL) {
     int parentCategory = ( GetParentSpec()
                            ? GetParentSpec()->GetCategoryInheritanceParent(changedCatNumber)
                            : -1 );
    if (parentCategory >= 0) {
      int parentIndex = ParamIndex(changedSubCat, parentCategory);
      PropagateCellInheritance(parentIndex, changedExprIndex);
    }
  }
  
  int numChildren = GetParentSpec()->NumCategoryInhertedChildren(changedCatNumber);
  for (int i = 0; i < numChildren; i++) {
     int childCategory = ( GetParentSpec()
                           ? GetParentSpec()->GetCategoryInheritedChild(changedCatNumber, i)
                           : -1 );
    int childIndex = ParamIndex(changedSubCat, childCategory);
    PropagateCellInheritance(changedExprIndex, childIndex);
  }
}

void EVO_Parameter::SetParentSpec( const EVO_Spec* the_parent )
{
   if( GetParentSpec() == NULL )
   {
      Parent = *the_parent;
      tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
      AddAncestor(the_parent);
      InitInternalExpressions();
   }
}

stgcore::Privacy EVO_Parameter::GetDerivedPrivacy__vtl() const
{
  auto parent = GetParentSpec();
  return (parent ? parent->GetDerivedPrivacy() : stgcore::Privacy::Public);
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
