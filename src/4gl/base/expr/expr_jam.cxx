//#include <expr.hxx>
#include <evc_ArrayId.hxx>
#include <TestProg.hxx>

//
// Guidelines and Rules for Jammed expressions.
//
// There are 2 scenarios under which an expression might have its value Jammed.
// Either the expression is an Output Expressions or a value is being jammed into
// an non-output expression temporarily. Each case is discussed separately below.
//
//
// JAM FOR OUTPUT EXPRESSIONS
//  In these cases, there should be a '#' in the expression which is the
//  place holder for the jammed value. A value passed for jamming must be of
//  the jammed type. Note that the overall expression type could be different from
//  jammed type depending on how the expression uses the '#'. For instance, in
//  the expression "# * 4V", if the jam type is Volts (EXPR_REAL with units Volts)
//  the expression type will be Volts squared.
//
//  When the Jam function is called, it first sets the expression's value to the
//  provided jammed value. Then evaluate is called. When evaluate processes the
//  JAMMED_VALUE token (the '#'), it retrieves the expression's own value (the one
//  we just jammed) and pushes it on the evaluation stack. But at the end of a
//  successful evaluation, the expression value will be updated with the result
//  of the evaluation, i.e. except in the simple case where the output expression
//  is literally "#", the jammed value is stored only temporarily.
//
//
// JAM TO TEMPORARILY CHANGE THE VALUE
//  In cases where the expression is not an output expression, the user might
//  want to temporarily jam a specific value into an expression, e.g. for debugging.
//  In these cases, the jammed value must have a type compatible with the expression
//  type.
//
//



const ExprType ExprAnyRealType(EXPR_ANY_REAL);



// Determine which phase this is being run in. (Either in the tools or in
// ev_exec. Is an error if not compiled in one or the other). Use this in if
// statements (simpler the # ifdefs). Rely on the compiler to do constant
// folding to optimize out the if statement.  

#ifdef PHASE_EV_LIB
#define CHECK_SHM_SEMAPHORE DEBUG_SHM_SEM_CHECK
// Verifies that the shared memory semaphore is held.
#else
#define CHECK_SHM_SEMAPHORE 
// Verifies that the shared memory semaphore is held. Replace with an empty
// macro (will be faster) once we see there are no problems. 11-07-95 .MED. Made
// EXEC macro a NOP. 
#endif

boolean Expr::SetJamOnly()
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   if ((input_str.IsNull())
       || (*(char *) input_str == '\0'))
   {
      SetStatusFlag (JAM_ONLY);
      return TRUE;
   }
   return FALSE;
}

void Expr::ResetJamOnly()
{
   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   ResetStatusFlag (JAM_ONLY);
}

void Expr::SetOutputExpr()
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   SetStatusFlag (OUTPUT_EXPR);
}

void Expr::ResetOutputExpr()
{
   ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);
   ResetStatusFlag (OUTPUT_EXPR);
}

void Expr::JamType(const ExprType &new_type, bool resetStatus)
{
   CHECK_SHM_SEMAPHORE;

   if (resetStatus)
     ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   if (new_type.GetType () == EXPR_ANY) {

   EV_ASSERT1 (new_type.GetType () != EXPR_ANY,
               "Called JamType(EXPR_ANY)! This doesn't make sense. Supply a distinct type! %s", id ());
   }

   SetStatusFlag (JAMMED_TYPE);
   jam_type = new_type;
}

void Expr::JamType(const ExprFundementalType new_type, bool resetStatus)
{
   CHECK_SHM_SEMAPHORE;

   if (resetStatus)
     ResetStatusFlag (SYSTEM_DEFAULTED_VALUE);

   EV_ASSERT1 (new_type != EXPR_ANY,
               "Called JamType(EXPR_ANY)! This doesn't make sense. Supply a distinct type! %s", id ());
   SetStatusFlag (JAMMED_TYPE);
   jam_type.SetType (new_type);
}

void Expr::JamUnits(const char *new_units)
{
   CHECK_SHM_SEMAPHORE;
   if (new_units == NULL)
	new_units = "";
   if (strcmp (jam_type.PrintType (), new_units) != 0) {
      jam_type.SetUnits (new_units);
      MarkNeedsParse ();
   }
}


void Expr::JamAnyRealArrayUnits(const evc_ArrayId &aid)
{
    // JamAnyRealArrayUnits is followed in the mid unload functions by
    // Jam(aid) and it's ok to jam an invalid array id. When we have that case,
    // there won't be any units to jam yet, so just return.
    if (!aid.IsValid())
        return;
    
    CHECK_SHM_SEMAPHORE;

    boolean typeChanged = jam_type.JamArrayType(aid);
    
    if (typeChanged)
    MarkNeedsParse ();
}



#ifdef DEBUG_JAMMED_TYPES
static const int debugBadType = 1;
#else
static const int debugBadType = 0;
#endif

#include <unistd.h>

// The various boolean flags in this function arg list are there so the
// original version of Jam can customize this functions behavior to match
// their original implementation.
void Expr::JamInternal(const ExprValueType &newValue, const ExprType &valueType,
                       ev_SiteNumber sn, boolean update1, boolean update2,
                       boolean checkPersistence)
{
   // this isn't going to be too usefull for the non-float values, but at
   // least we will get the expression id
   CHECK_SHM_SEMAPHORE;

   // verify type compatibility during development
   if (debugBadType) {
       // The debug flag can be set so that during development
       // I can make sure calls to Jam are type safe.
       const ExprType *myType = NULL;
       if (IsStatusFlagSet(OUTPUT_EXPR))
           myType = &(GetJamType());
       else
           myType = &(GetExprType());

       // The versions of Jam whose arg is int/double pass EXPR_ANY_REAL
       // for the value type and this comparison does what I want if
       // myType is real or integer. But Jam double is also used by the
       // test methods to jam many other (reasonably) compatible types
       // so we need to handle thaose separately.
       if (*myType != valueType) {
           if (valueType.GetType() != EXPR_ANY_REAL  ||
               (myType->GetType() != EXPR_PIN  && myType->GetType() != EXPR_RATIO &&
                myType->GetType() != EXPR_ENUM && myType->GetType() != EXPR_BOOLEAN &&
                myType->GetType() != EXPR_PAT_LABEL))
               //printf("\nIncompatible Jam, pid = %d, my id = %s, my type = %s, other type = %s\n",
               //     getpid(), id(), myType->PrintType(), valueType.PrintType());
               EV_WARNING2(0,
                           "Incompatible Jam types in Expr::Jam(), \ntypes are %s and %s",
                           valueType.PrintType(), myType->PrintType());
       }
   }

   // Always type check for string or array id output expressions
   // and set the jam type if it is none - this must be done in order for
   // evaluate to work properly for these two jammed types.
   if (IsStatusFlagSet(OUTPUT_EXPR)  &&
       (valueType.GetType() == EXPR_ARRAY  ||  valueType.GetType() == EXPR_STRING || 
        valueType.GetType() == EXPR_OBJECT_REF) &&  jam_type != valueType) {

       if (jam_type.GetType() == EXPR_NONE) {
           if (valueType.GetType() == EXPR_ARRAY  &&  !newValue.GetArrayId().IsValid()) {
               // Don't allow the jam of an invalid array id if the jam type has not
               // been set - in this case we have no way to set the jam type
               // properly. We could say it is an EXPR_ARRAY but we don't know what
               // the data and index types are if we don't have a DataArray allocated.
             tr_error_handler(EVERROR, EXPR, TR, "ERROR_4_STR", 0, __FILE__, __LINE__, 
                              "Incompatible Jam types in Expr::Jam(), \ntypes are ",
                              valueType.PrintType(), " and ", jam_type.PrintType());
             return;
           }
           else
           {
              // Shirley, If the EXPR_NONE is found and the valueType is
              // EXPR_STRING, check to make sure that value.GetValue() is not TR_NO_FLOAT
              // or BAD_FLOAT_NUMBER.  If that is true, then key of sm_string is
              // 66 and offset is 0, becuase of intializtion of TR_NO_FLOAT
              if( valueType.GetType() == EXPR_STRING )
              {
                 if(( value.GetValue() == TR_NO_FLOAT ) || ( value.GetValue() == BAD_FLOAT_NUMBER ))
                    value.SetStringNull();
              }
              JamType(valueType);
           }
       }
       else if (jam_type.GetType() == EXPR_ARRAY && valueType.GetType() == EXPR_ARRAY
                && !newValue.GetArrayId().IsValid()) {
           // it's ok to jam an invalid array id for any already set up array type
       }
       else if (jam_type.GetType() == EXPR_OBJECT_REF  && 
                jam_type.GetObjectGroupType() == EV_NOTHING  &&
                valueType.GetType() == EXPR_OBJECT_REF) {
         // if the jam group type is EV_NOTHING, then they are allowed to jam any
         // object type so this is ok
       }
       else {
           tr_error_handler(EVERROR, EXPR, TR, "ERROR_4_STR", 0, __FILE__, __LINE__, 
                            "Incompatible Jam types in Expr::Jam(), \ntypes are ",
                            valueType.PrintType(), " and ", jam_type.PrintType());
           return;
       }
   }


   // LTXun19376 -- Since result is EXPR_NONE, but valueType or JamType is
   // EXPR_STRING, when doing a SetInternalValue, an address assignment is
   // performed which is wrong for EXPR_STRING.  So need to set the result_type.
   if(( valueType.GetType() == EXPR_STRING ) && ( jam_type == valueType ) &&
      ( GetFundementalType() == EXPR_NONE ))
      result_type = valueType;
   
   ResetStatusFlag(SYSTEM_DEFAULTED_VALUE);

   SetStatusFlag(JAMMED);
   
   boolean match_flag = FALSE;
   if (valueType.GetType() != EXPR_STRING)
       match_flag = InternalValuesCompare(newValue, sn);
   else 
       match_flag = InternalValuesCompare((const char*)newValue.GetString(), sn);
   
   ResetNeedsEvalFlag();

   // Got this code from the original JamLazyCheckPersistence
   // which (at the time of this writing - 12/97) is the only version of Jam
   // that will call this function with checkPersistence = TRUE
   // Note also that I could find no callers of JamLazyCheckPersistence anywhere
   // in enVision.
   //
   // diana, 11/06, spr110795 -- added checkPersistance arg to one of the Jam
   // functions for a call being done from EVO_ETest::InitResults -- Based on my
   // analysis and a conversation I had with Mark D., I really think this check
   // should always be done,  but that is a little too risky.
   // See spr110795 task notes for a full description of the problem.
   boolean checkPersist = FALSE;
   if (checkPersistence  &&
       IsStatusFlagSet(LIMITED_PERSISTANCE) == TRUE  &&
       EV_CURTP->GetPersistance(persistance_index) > GetTransactionCount())
       checkPersist = TRUE;
                       
   if (IsStatusFlagSet(OUTPUT_EXPR) || match_flag == ev_False  ||
       checkPersist == ev_True)
   {
      if (sn != ev_AllSites)
          ConvertToMultivalued ();
      else if (!parsed_as_multi  &&  !IsStatusFlagSet(OUTPUT_EXPR))
        ConvertToSinglevalued();

      // D. Snitily 8/98: HACK ALERT!!
      // If we have an output expression whose expr string (i.e. formula) has never
      // been set, then the call to evaluate below will reparse it and parse will
      // set the string to "#" by default. That's ok, but if the type happens to be
      // EXPR_STRING then parse will also initialize the expr value to SHMNULL.
      // Problem is that this will wipe out the value we just jammed. So first time 
      // through, the jammed value disappears. After that it is ok because the "#" is 
      // already there and we don't NEED_PARSE anymore. We avoid this problem by doing
      // the reparse here before we SetInternalValue.
      if (IsStatusFlagSet(OUTPUT_EXPR) && NeedsParse() &&
          (GetString() == NULL  ||  GetString()[0] == '\0'))
          Reparse((GetProcessType() == EXPR_PROC_EXEC)  ?  PARSE_RUN : PARSE_UI);
      
      SetInternalValue(newValue, sn, update1);
      if (checkPersist)
          TransactionCount = ev_ExprAssignTransactionCount();
      if (IsStatusFlagSet(OUTPUT_EXPR))
         Evaluate(sn, TRUE);
      if (update2 && IsEager())
      {
         WNQueue bogus(__FILE__, __LINE__);
         QueueEvent();
         UpdateDependents();
      }
   }
   ResetStatusFlag(NEEDS_PARSE);
}



void Expr::Jam(const Expr& expr, const ev_SiteInfo& jam_sites)
{
    ev_SiteIterator Iter(jam_sites);

    // 3/02, LTXun20296, diana: Need to evaluate the input expr first
    // because evaluating it will parse it and all the expressions in it if 
    // they need it and this can result in an updated MULTI_VALUED flag. 
    // Once multi-valued always multi-valued, so I only need to do this if
    // expr is not currently multi-valued
    if (!expr.IsStatusFlagSet(MULTI_VALUED)  &&  expr.NeedsEval(ev_AllSites))
      expr.Evaluate(ev_AllSites);
  
    if (expr.IsStatusFlagSet(MULTI_VALUED) || IsStatusFlagSet(MULTI_VALUED))
    {
       const void* first_expr = NULL;
       const void* first_this = NULL;

        for(ev_SiteNumber site = Iter.Start();
            Iter.Done() == FALSE;  site = Iter.Next()) {
	  const void* addr_expr = NULL;
	  const void* addr_this = NULL;

	  if( expr.GetFundementalType() == EXPR_STRING )
	  {
	     addr_expr = expr.GetInternalValue( site ).GetString();
	     addr_this = GetInternalValue( site ).GetString();

	     // With EXPR_STRING of Multi, sometime the rest of the site is
	     // initialized to the first one,  Since the first one has been removed
	     // by SetInternalValue, need to reset to NULL or else FREEING
	     // UNALLOCATED MEMORY.
	     if( first_expr == addr_expr ) 
	     {
		(( ExprValueType& )expr.GetInternalValue( site )).SetStringNull();
		addr_expr = NULL;
	     }
	  }

	  expr.GetValue(site); // this is so expr gets eval'd if needed
        const ExprValueType& a_value = expr.GetInternalValue(site);

	  if( expr.GetFundementalType() == EXPR_STRING )
	  {
	     if(( first_this == addr_this ) || ( addr_expr == addr_this ))
		(( ExprValueType& )GetInternalValue( site )).SetStringNull();
	  }

            JamInternal(a_value, expr.GetExprType(), site);
	  if( first_expr == NULL ) first_expr = addr_expr;
	  if( first_this == NULL ) first_this = addr_this;
       }
    }
    else {
       const void* addr_expr = NULL;
       const void* addr_this = NULL;

       if( expr.GetFundementalType() == EXPR_STRING )
       {
	  addr_expr = expr.value.GetString();
	  addr_this = value.GetString();
       }

       // diana, LTXun20709, and LTXun20296 regression: if this expression needed
       // eval then it was done above (outside this if). For multi-site I had to
       // leave the GetValue because if this expression changed from single to 
       // multi site as a result of that eval, then the other sites still need eval.
       //expr.GetValue();
       
        const ExprValueType& a_value = expr.GetInternalValue( Iter.Start() );

	// With EXPR_STRING -- When doing a JamInternal/SetInternalValue, the
	// value is just doing an assignment.  So the two expression can be
	// pointed to the same string.  If the address is the same, then during
	// expr.GetValue(), and the value is changed, the string is deleted.  So
	// need to set it to SHMNULL or else FREEING UNALLOCATED MEMORY!!!!.
	if( addr_this && addr_expr &&
	    ( expr.GetFundementalType() == EXPR_STRING ) && ( addr_expr == addr_this ))
	   value.SetStringNull();

	JamInternal( a_value, expr.GetExprType());
    }
}

void Expr::Jam(int val, const ev_SiteInfo& jam_sites, boolean checkPersistance)
{
   ev_SiteIterator Iter(jam_sites);
   for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
       JamInternal(ExprValueType(val), ExprAnyRealType, site, TRUE, TRUE, checkPersistance);
}

void Expr::Jam(unsigned32 val, ev_SiteNumber sn)
{
    JamInternal(ExprValueType(val), EXPR_UNSIGNED, sn);
}

void Expr::Jam(int val, ev_SiteNumber sn)
{
    JamInternal(ExprValueType(val), ExprAnyRealType, sn);
}

void Expr::Jam(double new_value, ev_SiteNumber sn)
{
    JamInternal(ExprValueType(new_value), ExprAnyRealType, sn);
}

void Expr::Jam(double new_value, const ev_SiteInfo& jam_sites)
{
    ev_SiteIterator Iter(jam_sites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        JamInternal(ExprValueType(new_value), ExprAnyRealType, site);
}


void Expr::Jam(const ev_ArrayId& arr, ev_SiteNumber sn)
{
   ExprType arrType;
   arrType.SetIndirectType(arr.GetDataType());
   arrType.SetArrayIndexType(arr.GetIndexType());

   JamInternal(ExprValueType(arr), arrType, sn);
}


void Expr::Jam(const ev_ArrayId &arr, const ev_SiteInfo &sites)
{
   ExprType arrType;
   arrType.SetIndirectType(arr.GetDataType());
   arrType.SetArrayIndexType(arr.GetIndexType());

   ev_SiteIterator Iter(sites);
   for(ev_SiteNumber site = Iter.Start();  !Iter.Done();   site = Iter.Next())
      JamInternal(ExprValueType(arr), arrType, site);
}

void Expr::Jam(const evc_ArrayId& new_value, ev_SiteNumber sn)
{
    // If an evc_ArrayId is Deallocated it will set its ev_ArrayId reference pointer to
    // null - but this should be treated the same as an invalid array and that is what
    // we should jam - so change this code to handle that
    // Note that this is a result of investigation done for 87957
    static ev_ArrayId invalidArray(FALSE);
  
    const ev_ArrayId *arrId = new_value.GetArrayId();
    if (arrId)
        Jam(*arrId, sn);
    else
        Jam(invalidArray, sn);
}

void Expr::Jam(const evc_ArrayId &new_value, const ev_SiteInfo &sites)
{
    // If an evc_ArrayId is Deallocated it will set its ev_ArrayId reference pointer to
    // null - but this should be treated the same as an invalid array and that is what
    // we should jam - so change this code to handle that
    // Note that this is a result of investigation done for 87957
    static ev_ArrayId invalidArray(FALSE);
  
    const ev_ArrayId *arrId = new_value.GetArrayId();
    if (arrId)
        Jam(*arrId, sites);
    else
        Jam(invalidArray, sites);
}



void Expr::JamString(const char *string, ev_SiteNumber sn)
{
    if (string == NULL)	string = "";

    sm_chrptr str(string, BASE_SHARED_SHMINFO);
    JamInternal(ExprValueType(str),
		ExprType(EXPR_STRING), sn,
                FALSE, // don't update dependents in the call to SetInternalValue
                TRUE); // do update dependents if IsEager
    // Able to delete because JamInternal will create a copy for it.
    str.free();
}

void Expr::JamString(const char *string, const ev_SiteInfo& jam_sites)
{
    if( string == NULL ) string = "";

    sm_chrptr str(string, BASE_SHARED_SHMINFO);

    ev_SiteIterator Iter(jam_sites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
      JamInternal(ExprValueType(str),
		  ExprType(EXPR_STRING), site,
		  FALSE, // don't update dependents in the call to SetInternalValue
		  TRUE); // do update dependents if IsEager

    // Able to delete because JamInternal will create a copy for it, for each
    // site as well, or else a shared memory leaked will happen.
    str.free();
}

void Expr::JamString( const ev_multi_str& the_str, const ev_SiteInfo& the_site )
{
   ev_SiteIterator Iter( the_site );
   for( ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next() )
      JamString( the_str.GetString( site ), site );
}

// Same as Jam() except this does lazy instead of eager evaluation in the
// tools. Eager means that a changed expression causes all dependents to also
// re-evaluate. Lazy means that a changed expression does not cause the
// dependents to re-evaluate. Eager is normally used in the tools. Lazy is
// normally used in ev_exec (so this is no different in ev_exec). 
void Expr::JamLazy(double new_value, ev_SiteNumber sn)
{
   JamInternal(ExprValueType(new_value), ExprAnyRealType, sn, FALSE, FALSE);
}


boolean Expr::Jam(const char *expression_str, ev_SiteNumber sn)
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag(SYSTEM_DEFAULTED_VALUE);

   Expr temp;
   boolean result = temp.Change(expression_str);

   if (result == TRUE) {
       temp.GetValue(); // force evaluation
       const ExprValueType& a_value = temp.GetInternalValue( sn );
       JamInternal(a_value, temp.GetExprType(), sn);
   }
   return result;
}

void Expr::Jam(const ev_multi_float& val, const ev_SiteInfo& sites)
{
   ev_SiteIterator Iter(sites);
   for(ev_SiteNumber site = Iter.Start();  !Iter.Done();  site = Iter.Next())
      Jam(val.GetValue(site),site);
}

void Expr::Jam(const ev_multi_int32& val, const ev_SiteInfo& sites)
{
   ev_SiteIterator Iter(sites);
   for(ev_SiteNumber site = Iter.Start();  !Iter.Done();  site = Iter.Next())
      Jam(val.GetValue(site),site);
}

void Expr::Jam(const ev_multi_boolean& val, const ev_SiteInfo& sites)
{
   ev_SiteIterator Iter(sites);
   for(ev_SiteNumber site = Iter.Start();  !Iter.Done();  site = Iter.Next())
      Jam((double)val.GetValue(site),site);
}


void Expr::Jam(const BaseSymbol *objectRef, ev_SiteNumber sn)
{
   ExprType objType(EXPR_OBJECT_REF);
   if (objectRef != NULL)
     objType.SetObjectGroupType(objectRef->GetGroupEvType());
   else if (jam_type.GetType() == EXPR_OBJECT_REF)
     // I want a null to result in clearing the expr, so use the jam_type to set
     // the group type in the objType so that the type checking in jam passes
     objType.SetObjectGroupType(jam_type.GetObjectGroupType());

   JamInternal(ExprValueType(objectRef), objType, sn);
}

void Expr::JamOutputRefDisplayString(const char* str)
{
    if (str)
        output_ref_display_str.strcpy(str, BASE_SHARED_SHMINFO);
}

void Expr::UnJamOutputRefDisplayString()
{
    output_ref_display_str.free();
    output_ref_display_str.SetNull();
}


void Expr::UnJam()
{
   CHECK_SHM_SEMAPHORE;

   ResetStatusFlag(SYSTEM_DEFAULTED_VALUE);
   ResetStatusFlag(JAMMED);

   // to mark NEEDS_EVAL for multi site values as well
   MarkDependentsNeedsEval(ev_AllSites);
   DoTheMarkNeedsEval(ev_AllSites, false); // mark myself

   SetStatusFlag(NEEDS_PARSE);
}

// Force an expression value to be bad value without locking it.  This
// will revert any time that evaluate happens again.
void Expr::SetBadValue( ev_SiteNumber sn ) {

	// Put a BAD value into the desired site, don't update the dependents
	ExprValueType bad( BAD_FLOAT_NUMBER );
	SetInternalValue( bad, sn, FALSE );

	// Prevent this from evaluating till someone else marks us, if we still
	// need parse, too bad... setting it as not needing parse would be a big
	// mess, and the checks always look for both NEEDS_PARSE and NEEDS_EVAL
	if( !IsStatusFlagSet( NEEDS_PARSE ) ) {
		ResetStatusFlag( NEEDS_EVAL );
	}
}

