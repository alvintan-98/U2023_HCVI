/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: parse.cxx - parsing methods for the expression class.

	Created: Don Organ - May 22, 1989
  
  History:
  
  3/11/04   rrvt  Removed the string from the CheckTypes function.  The function is a static
                  function (only visible herein) and the string is available in the global
                  variable, 'tr_input_string'.
                  
                  Modified the CheckTypes function to avoid checking enum indicies twice, 
                  once in the comparison of the ExprTypes and once in the CheckTypes 
                  function.
                  
                  Added an argument to Parse that is passed to the ErrorMgmt module to 
                  control output of errors.
                  
                  Errors are reported in a new way.

 ***************************************************************************/

#include <stdio.h>
#include <memory.h>
#include <rpn_list.hxx>
#include <func_table.hxx>
#include <UFMid_internal.hxx>
#include <TestProg.hxx>
#include <expr_util.hxx>
#include <expr_error.hxx>
#include <ErrorMgmt.hxx>
#include <UTL_TMBaseExec.h>
#include <UTL_BaseMid.h>

extern int ev_i_am_object_mgr;


Expr::RpnList::~RpnList()
{
  // I am not doing anything in here because Expr is managing this memory and 
  // its destructor calls RpnDestroy. For better encapsulation, some of the
  // interaction between Expr and its RpnNodes could be moved into this class, but I
  // am not going to do that at this time.
}

RpnNode* Expr::RpnList::GetListPtr() const 
{ 
  return list.dref(); 
}


void Expr::RpnList::Malloc(int numNodes, RpnNode *nodes)
{
  int numBytes = numNodes * sizeof (RpnNode);
  
  if (allocatedSize < numNodes) {
    list.realloc (numBytes, BASE_SHARED_SHMINFO);
    allocatedSize = numNodes;
  }

  // it's ok to call this with just the size
  if (nodes)
    memcpy (reinterpret_cast<void*>(GetListPtr()), nodes, numBytes);
}

bool Expr::RpnList::HasOneToken() const
{
  RpnNode *rpn = GetListPtr();
  if (rpn == NULL  ||  rpn[0].GetTokenType() == END_OF_RPN)
    return false;

  if (rpn[1].GetTokenType() == END_OF_RPN)
    return true;

  return false;
}


// Derive the rpn list size directly from the max token size - these two are
// directly related and this way there is only one size to maintain.
#define RPN_LIST_LENGTH (MAX_NUMBER_OF_TOKENS)
static RpnNode rpn_list[RPN_LIST_LENGTH];

/*
** Use this during parsing. At completion, dynamic memory will be allocated, and
** this will be copied into the specific object.
*/ 

static int rpn_index;

/*-------------------------------------------
	tr_token_name[] - translates the tokens
	into ASCII	 - Help - must match
	exactly the token definitions in parse.tab.h.
  -------------------------------------------*/
static const char *tr_token_name[] = {
    "ZERO!!!",
    "NAME_NO_DOT",
    "DOT_INDEX_VAL",
    "B_CONST",
    "PLUS",
    "MINUS",
    "MULT",
    "DIV",
    "COLON",
    "QUESTION_MARK",
    "DOT_DOT",
    "SIMPLE_SUBRANGE",
    "F_CONST",
    "NAME",
    "NAME_COLON_COLON",
    "L_PAREN",
    "R_PAREN",
    "L_S_BRACKET",
    "R_S_BRACKET",
    "EQUAL",
    "GTR_EQUAL",
    "LSS_EQUAL",
    "GTR_THEN",
    "LSS_THEN",
    "NOT_EQUAL",
    "AND",
    "OR",
    "XOR",
    "NOT",
    "STR_CONST",
    "COMMA",
    "ASSIGN_TO",
    "ASSIGN_TO_HIDDEN",
    "JAMMED_VALUE",
    "ENUM_CONST",
    "VALUE_MEM_PTR",
    "OBJECT_REF",
    "TEST_NUMBER_REF",
    "OUTPUT_REF",
    "END_OF_RPN",
    "FUNCTION",
    "RATIO_PLUS",
    "RATIO_MINUS",
    "OCTAVE_PLUS",
    "OCTAVE_MINUS",
    "DECADE_PLUS",
    "DECADE_MINUS",
    "DB_PLUS",
    "DB_MINUS",
    "DB_POWER_PLUS",
    "DB_POWER_MINUS",
    "ERROR",
    "PIN_UNION",
    "PIN_UNION_EQUALS",
    "PIN_DIFFERENCE",
    "PIN_DIFFERENCE_EQUALS",
    "PIN_INTERSECTION",
    "PIN_INTERSECTION_EQUALS",
    "PIN_EQUAL",
    "PIN_NOT_EQUAL",
    "PIN_SUB_SET",
    "PIN_SUPER_SET",
    "PIN_SUB_SET_EQUAL",
    "PIN_SUPER_SET_EQUAL",
    "PIN_CONST",
    "ARRAY_OF_EXPR",
    "ARRAY_AT_INDEX",
    "ARRAY_INDEX_BY_VALUE",
    "ARRAY_INDEX_VALUE",
    "ARRAY_INDEX_VALUES",
    "ARRAY_SUBARRAY",
    "ARRAY_SIZE",
    "ARRAY_PLUS",
    "ARRAY_RATIO_PLUS",
    "ARRAY_OCTAVE_PLUS",
    "ARRAY_DECADE_PLUS",
    "ARRAY_DB_PLUS",
    "ARRAY_DB_POWER_PLUS",
    "ARRAY_MINUS",
    "ARRAY_RATIO_MINUS",
    "ARRAY_OCTAVE_MINUS",
    "ARRAY_DECADE_MINUS",
    "ARRAY_DB_MINUS",
    "ARRAY_DB_POWER_MINUS",
    "ARRAY_MULT",
    "ARRAY_DIV",
    "ARRAY_AND",
    "ARRAY_OR",
    "ARRAY_XOR",
    "ARRAY_NOT",
    "ARRAY_SUBRANGE",
    "ARRAY_INDEX_SUBRANGE",
    "ARRAY_CONST",
    "ARRAY_MULTI_CONST",
    "ARRAY_FUNCTION",
    "PL_EQUAL",
    "PL_GTR_EQUAL",
    "PL_LSS_EQUAL",
    "PL_GTR_THEN",
    "PL_LSS_THEN",
    "PL_NOT_EQUAL",
    "PL_CONST",
    "PL_PLUS_SCALAR",
    "PL_MINUS_SCALAR",
    "PL_MINUS_LABEL",
    "FLOAT_REFERENCE",
    "STRING_REFERENCE",
    "ARRAY_REFERENCE",
    "OBJECT_REFERENCE",
    "USER_FUNCTION",
    "UTL_USER_FUNCTION",
    "MACRO_FUNCTION",
    "SKIP_INDEX",
    "SKIP_FALSE",
    "SKIP_POINT",
    "SKIP_OTHER",
    "SKIP_END",
    "SHARED_MEM_PTR",
    "EDGE_TIMING_PTR",
    "ASSIGN_TO_EXPR",
    "EXPR_PTR",
    "SIXTYTWO!!!",
    "UNARY_MINUS"
};

static ExprType parse_type;	/* HELP this is a kluge (but how else to return
				   this from yacc?) Ideally, the value should
				   be assigned directly into the object by
				   Yacc, but Yacc is C and doesn't know about
				   C++ objects. So instead we set this on by a
				   procedure call from Yacc when the parsing is
				   accepted, then it is copied into the object
				   after yacc returns. */

boolean tr_volatile_flag;	/* Another kluge. If true, then parsed an
				   expression that contained a volatile
				   function. */
boolean tr_multivalue_flag;
boolean tr_variant_flag;	/* Set if expression a) is volatile, b) is
				   JAM_ONLY, c) is dependent on another that
				   is. */
boolean tr_persist_flag;

boolean tr_has_pound;           /* Indicates that this expression makes a
                                   to the built in value '#' */
ExprPersistanceType tr_persist_level;

/*-------------------------------------------
	ParseInit()
  -------------------------------------------*/
 /* Initialize the global data structures used in Lex and Yacc. */
static void
ParseInit (Expr * this_ptr, const char *str, ExprParseModeType how_to_handle_errors)
{
    tr_persist_level = PERSIST_LAST;
    rpn_index = 0;	/* the index for the rpn_list[] */
    rpn_list[rpn_index].SetTokenType( END_OF_RPN );
    tr_lex_init (this_ptr, str);
    tr_report_errors   = how_to_handle_errors;
    tr_volatile_flag   = FALSE;
    tr_multivalue_flag = FALSE;
    tr_variant_flag    = FALSE;
    tr_has_pound       = FALSE; 
    ParseParamStack.Init();
}	       /* ParseInit() */

/*-------------------------------------------
	CheckTypes()
//   The first boolean expression is a little complex.  If the type expected is any type 
//   (i.e. ExPR_ANY) then return.  However, if they are not, then the equality of the two
//   ExprType objects is required to return.  The equality function contains a provision
//   that enum indicies are compared.
  -------------------------------------------*/
static void IssueMultipleTypeMismatchError(const ExprTypeArray &fixedTypes, 
                                           const ExprType &parseType)
{
  EV_String errMsg;

  int numTypes = fixedTypes.LargestDefined() + 1;
  if (numTypes == 0)
    return;

  // Multiple fixed types is only supported for OBJECT_REF and EXPR_REAL
  // If I have anything else just don't do anything
  ExprFundementalType fixedFundementalType = fixedTypes[0]->GetType();
  if (fixedFundementalType == EXPR_REAL  ||  fixedFundementalType == EXPR_OBJECT_REF) {

    if (fixedFundementalType == EXPR_REAL)
      errMsg = "Expecting units of ";
    else
      errMsg = "Expecting type ";

    for (int i = 0; i < numTypes; i++) {
      errMsg.concatSprintf("%s%s", (i > 0 ? " or " : ""), fixedTypes[i]->PrintType());
    }

    if (fixedFundementalType == EXPR_REAL)
      errMsg.concatSprintf(", but the expression resolves to units of %s.",
                           parseType.PrintType());
    else
      errMsg.concatSprintf(", but the expression resolves to type %s.",
                           parseType.PrintType());

    exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, 0, "ERROR_1_STR", errMsg.getString());
  }
}

static boolean
CheckTypes(const ExprType& expected, const ExprType& returned, bool issueError)
{
    if (returned.GetType() == EXPR_OUTPUT_REF)
    {
       const ExprType *data_type = returned.GetIndirectType();
       if (data_type != nullptr)
         return CheckTypes(expected, *data_type, issueError);
    }
    else if ((expected.GetType () != EXPR_ANY) && (returned.GetType() != EXPR_ANY_OUTPUT_REF)
	&& (expected != returned))
    {	       /* ERROR - didn't match expected type. */

	switch (expected.GetType ())
	{
	  case EXPR_ENUM:
           if (issueError)
            exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, 0, "EXPR_WRONG_ENUM_TYPE", 
			     EV_NS(expected.PrintType()), EV_NS(returned.PrintType()));
	    break;

	  case EXPR_ANY_REAL:
	  case EXPR_REAL:
	    if ((returned.GetType () == EXPR_ANY_REAL)
		&& (Expr::GetProcessType() == EXPR_PROC_LOADER))
		return TRUE;

	    if (issueError &&
                ((returned.GetType () == EXPR_REAL) 
		|| (returned.GetType () == EXPR_ANY_REAL)))
	    {
		/* Match on the fundemental types (both are REAL) must be a
		   mismatch on units. */
              exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, 0, "EXPR_WRONG_UNIT", EV_NS(expected.PrintType()), 
				   EV_NS(returned.PrintType()));
	    }
	    else if (issueError)
              exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, 0, "EXPR_WRONG_PARSE_TYPE", EV_NS(expected.PrintType()), 
				   EV_NS(returned.PrintType()));
	    break;

	  case EXPR_INTEGER:
           if (issueError)
            exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, 0, "EXPR_NOT_INTEGER", EV_NS(returned.PrintType())); 
	    break;

	  default:
           if (issueError)
            exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, 0, "EXPR_WRONG_PARSE_TYPE", EV_NS(expected.PrintType()), EV_NS(returned.PrintType()));
	}      /* switch */
	return FALSE;
    }
    return TRUE;
};	       /* CheckTypes() */

//-------------------------------------------
static bool isUserUnit(const char *str, const char *start)
{
  // to check if str has user unit with '/', expects str to start with '/'
  if (!str || *str != '/')
    return false;

  const char *ptr = str;

  // find the start of potential user unit string
  while (--ptr > start && EV_CURTP->ValidUserUnitChar(*ptr)) ;

  // no valid chars
  if (++ptr == str)
    return false;

  // search for the matching user defined units
  int numUnits = EV_CURTP->GetNumUserDefinedUnits();
  for (int idx = 0; idx < numUnits; ++idx) {
    UTL_UserDefinedUnit *userUnit = EV_CURTP->GetUserDefinedUnit(idx);
    if (userUnit) {
      int len = userUnit->getStrLen();
      // if found matching user unit and the next char is a valid delimiter
      if (strncmp(userUnit->getUnitStr(), ptr, len) == 0 &&
          ExprType::isValidUnitDelimiter(ptr[len]))
        return true;
    }
  }

  // not found
  return false;
}


bool Expr::IsSingleNameReference() const
{
  if (!rpnList.HasOneToken())
    return false;

  // now we know it has only 1 token -- so see if it is a name
  RpnNode *rpn = rpnList.GetListPtr();
  if (rpn[0].IsExprRef())
    return true;

  return false;
}



bool Expr::IsSingleStringLiteral() const
{
  if (!rpnList.HasOneToken())
    return false;

  RpnNode *rpn = rpnList.GetListPtr();
  if (rpn[0].GetTokenType() == STR_CONST)
    return true;

  return false;
}


/*-------------------------------------------
	Parse()
  -------------------------------------------*/
 /* Given the ASCII representation of an expression, parse it into RPN form.
    Uses Lex and Yacc to do most of the work. Update the object. Returns
    success of the operation. 
    
    str                 - String to parse.
    how_to_handle_errors- an Enum value that is used to signal to the expression error 
                          module whether to report the errors
    yaccErrorReporting  - Errors are reported through the parse error output module.  This 
                          argument controls whether the errors are actually output.  True
                          for output, false otherwise.
    */
boolean Expr::
Parse (const char *str,
       ExprParseModeType how_to_handle_errors) const
{
    // Establish the current context for errors etc
    ExprStackFrame stack_frame(this);

    Expr* non_const_this = (Expr*)this;

    RpnDestroy ();	/* Get rid of the old RPN list */

    ResetStatusFlag (ExprStatusType (UNRESOLVED
				     | HAS_ASSIGN_TO
				     | VOLATILE_EXPR
                                     | HAS_POUND
				     | LIMITED_PERSISTANCE
                                     | RUN_TIME_VARIANT
                                     | NEEDS_EVAL
                                     | HAS_VALUE_REF));
    bool was_output_ref = false;
    ExprFundementalType orig_type = GetFundementalType();
    if ((orig_type == EXPR_ANY_OUTPUT_REF) || (orig_type == EXPR_OUTPUT_REF))
    {
      // Need to reset JamType before the actual parse as the OutputRef feature sets the JamType
      // to EXPR_STRING and the parse will use that as the parse_type if we are switching to the normal
      // output expression (i.e. "#").
      was_output_ref = true;
      bool types_fixed = false;
      if (GetNumFixedTypes() > 0)	// If there is a fixed type, setup for that
      {
         const ExprType *fixed_type = GetArrayType(0);
         if (fixed_type != nullptr)
         {
           non_const_this -> JamType(*fixed_type);
           non_const_this -> SetInternalType(*fixed_type);
           types_fixed = true;
         }
      }
      if (types_fixed == false)
      {
         non_const_this -> JamType(EXPR_NONE);
         non_const_this -> SetInternalType(EXPR_NONE);
      }
    }
    // The NEEDS_EVAL bit gets reset here to ensure that MarkParentChange will
    // recurs at least one level. MarkParentChange will mark this expression and
    // all of its descendents NEEDS_EVAL, as well as notify their parent objects
    // of the change.
    if (GetProcessType() == EXPR_PROC_UI)
    {
       WNQueue SetupNotify (__FILE__, __LINE__);
       non_const_this->MarkParentChange(EVO_Status::ChangedExpr);
    }
    else
       non_const_this->MarkParentChange(EVO_Status::ChangedExpr);

    // store my present propagatable status for use later,
    // then clear any propagated display format and clear the propagatable status 
    // if the parse succeeds, we will propagate them again as appropriate, if it does
    // not succeed then we don't want the old propagation
    bool wasPropagatable = display_format.IsPropagatable();
    non_const_this->display_format.ClearPropagatedFormat(true);
    
    BaseSymbol *parent = my_parent.dref ();
    static EV_String strToParse;
    strToParse = NULL;
    if ((str == NULL) || (str[0] == '\0'))
    {
	if (IsStatusFlagSet (OUTPUT_EXPR)) {
	    str = "#";
            strToParse = str;
        }
	else
	{
	    if (!IsStatusFlagSet (FIXED_TYPE))
		non_const_this->SetInternalType (EXPR_NONE);

	    if (result_type.GetType () == EXPR_PIN)
		SetInternalValue ((double) TR_NULL_PIN, ev_AllSites);
	    else
		SetInternalValue (TR_NO_FLOAT, ev_AllSites);

	    non_const_this -> ParseStatusLevel = 0;

            // diana, 3/2012, SPR141001
            // If an expr contains nothing but a comment, i.e. "{this is a comment}"
            // then the first call to parse, makes a second call to parse below when
            // it determines that it is an empty expression and then we end up here
            // with NEEDS_PARSE still set. This was causing an infinite refresh
            // problem in TestTool.
            ResetStatusFlag(ExprStatusType(NEEDS_PARSE));

            return TRUE;
	}
    }
    else {
        // D. Snitily 5/97 - insert a blank before any slash ("/") that is
        // a division so that the parser can distinguish division from complex
        // units. This a nasty hack but it was the best compromise Don O. and myself
        // could come up with...

        // first count the slashes so we can allocate the string for the copy
        int numCharsToInsert = 0;
        const char *strPtr = NULL;
        for (strPtr = str; *strPtr  && *(strPtr+1); strPtr++)
            if (*strPtr != ' '  &&  *(strPtr+1) == '/') numCharsToInsert++;

        // Now check the word after each slash to see if it is a valid unit
        if (numCharsToInsert > 0) {
            char *strToParseBeg = new char[strlen(str) + numCharsToInsert + 1];
            char* strToParsePtr = strToParseBeg;
            strPtr = str;
            boolean insideString = FALSE;
            while (*strPtr) {
                if (*strPtr == '\'') {
                    if (insideString) {
                        // if we are already inside a string, then make sure this
                        // quote is not preceeded by a backslash. If it is then it
                        // is not the closing quote.
                        if (*(strPtr-1) != '\\')
                            insideString = FALSE;
                    }
                    else
                        insideString = TRUE;
                }

                if (!insideString  &&  *strPtr == '/') {
                    // we found a slash - see if we need to add a blank
                    if (strPtr != str   &&  *(strPtr-1) != ' '  &&
                        !isUserUnit(strPtr, str) &&
                        !ExprType::isNextWordValidUnit(strPtr+1)) {

                        // There isn't already a blank before the slash
                        // and the word after the slash is not a unit.
                        // So this is a divide - add a blank and copy the slash.
                        *strToParsePtr++ = ' ';
                        *strToParsePtr++ = *strPtr++;
                    }
                    else
                        // Either we already have a blank before or else
                        // the next word is a unit, so we don't want the blank
                        // just copy the slash
                        *strToParsePtr++ = *strPtr++;
                }
                else
                    *strToParsePtr++ = *strPtr++;
            }
            *strToParsePtr = '\0';
            strToParse = strToParseBeg;
            if( strToParseBeg ) delete[] strToParseBeg;
        }
        else
            strToParse = str;
        
    }

    non_const_this->UpdateGeneration();
    non_const_this->UpdateUserUnitCount();

    ParseInit (non_const_this, strToParse, how_to_handle_errors);

    /* Save a permanent copy of the string */
    non_const_this->input_str.strcpy (str, BASE_SHARED_SHMINFO);

    bool errorsWereTurnedOff = false;
    if (GetProcessType() == EXPR_PROC_LOADER  && ErrorMgmt::isOn()) {
      ErrorMgmt::off();
      errorsWereTurnedOff = true;
    }

    boolean yyparse_ok = expr_parse();

    if (errorsWereTurnedOff)
      ErrorMgmt::on();

    if (tr_empty_expression)
	return Parse (NULL, how_to_handle_errors);

    boolean successful_parse = boolean (yyparse_ok &&
					(tr_parse_errors == 0) &&
					(CycleCheck () == FALSE));
    
    /* Important - must do expr_parse () before checking tr_parse_errors.The
       operands are evaluated left to right.tr_parse_errors is set in Yacc -
       number of non - syntax errors caught (i.e.type mismatches)  */


    /* Save the RPN list (first find out how big it is, allocate memory, then
       copy it). Note: do this even though there may have been a parse error.
       The RpnDestroy() method works from rpn, and must be called even on
       errors to cancel the dependents created during symbol lookup. */
    int length = 0;
    for (length = 0; rpn_list[length].GetTokenType() != END_OF_RPN; length++)
	/* find length of RPN list */
	EV_ASSERT2 (length < RPN_LIST_LENGTH, "RPN list is too long! Maximum size (a compile-time constant) is %d\nParsing %s", RPN_LIST_LENGTH, str);

    // This will malloc the space and memcpy the nodes
    non_const_this->rpnList.Malloc(length + 1, rpn_list);
    
    // setup rpn length for evaluate to use --
    // don't need to include space allotted for END_OF_RPN
    non_const_this->eval_stack_size = length * sizeof(ExprValueType);
    
    // need to get usage count incremented for the array ids that just got
    // memcopied... and deallocate the ones in the static rpn list
    RpnNode *this_rpn_list = rpnList.GetListPtr();
    int numTokens = 0;
    ExprFundementalType output_ref_type = EXPR_NONE;
    ExprType indirect_type(EXPR_NONE);
    for (; rpn_list[numTokens].GetTokenType() != END_OF_RPN; numTokens++) {
        switch( this_rpn_list[numTokens].GetTokenType() ) {
          case ARRAY_INDEX_VALUES:
          case ARRAY_SUBARRAY:
          case ARRAY_PLUS:
          case ARRAY_RATIO_PLUS:           
          case ARRAY_OCTAVE_PLUS:           
          case ARRAY_DECADE_PLUS:           
          case ARRAY_DB_PLUS:           
          case ARRAY_DB_POWER_PLUS:           
          case ARRAY_MINUS:
          case ARRAY_RATIO_MINUS:           
          case ARRAY_OCTAVE_MINUS:           
          case ARRAY_DECADE_MINUS:           
          case ARRAY_DB_MINUS:           
          case ARRAY_DB_POWER_MINUS:           
          case ARRAY_MULT:
          case ARRAY_DIV:
          case ARRAY_AND:
          case ARRAY_OR:
          case ARRAY_XOR:
          case ARRAY_NOT:
          case ARRAY_SUBRANGE:
          case ARRAY_INDEX_SUBRANGE:
          case ARRAY_CONST:
          case ARRAY_MULTI_CONST:
            this_rpn_list[numTokens].IncrementArrayCount();
            rpn_list[numTokens].GetArrayId().Deallocate();
            break;
          case NAME:
            if (numTokens == 0)		// currently OUTPUT_REFs can only be referenced by other Expression. No operations are valid
            {
              // The intent of referencing an OUTPUT_REF needs to be known at parse time so any indirect type operations can be done at this point
              Expr *expr_ptr = rpn_list[numTokens].GetExprPtr();
              if (expr_ptr != nullptr) 
              {
                // capture the fundamental type and the result_type indirect if applicable (EXPR_OUTPUT_REF)
                ExprFundementalType ftype = expr_ptr -> GetFundementalType();
                if ((ftype == EXPR_ANY_OUTPUT_REF) || (ftype == EXPR_OUTPUT_REF))
                {
                  output_ref_type = ftype;
                  if (ftype == EXPR_OUTPUT_REF)
                  {
                    const ExprType *etype = expr_ptr -> GetExprType().GetIndirectType();
                    if (etype != nullptr)
                      indirect_type = *etype;
                  }
                }
              }
            }
            break;
          default:
            break;
        }
    }
    
    boolean rval = FALSE;
    bool valueWasPromoted = false;
    if (successful_parse)
    {
        if (output_ref_type != EXPR_NONE)
        {
            parse_type.SetType(output_ref_type);	// forward promote the OuputRef in parse instead of waiting for evaluate
            if (indirect_type.GetType() != EXPR_NONE)
              parse_type.SetIndirectType(indirect_type);
        }
        // If we have fixed types, then pass first one to DoValuePromotion,
        // otherwise pass EXPR_ANY
        ExprType AnyType(EXPR_ANY);
        const ExprType *expected_type = &AnyType;
        if (GetNumFixedTypes() > 0)
          expected_type = GetArrayType(0);

        // diana, 1/9/2009: 
        // This function checks to see if this is a case that is eligible for value
        // promotion and if it is then it updates the rpn list to produce the
        // expected result type from the parse type.
        valueWasPromoted = non_const_this->DoValuePromotion(*expected_type, parse_type);

	boolean type_is_ok = TRUE;
        int numTypes = GetNumFixedTypes();
        if (!valueWasPromoted  &&  numTypes > 0) {
          // Note:  if we don't have fixed types there is nothing to check
          bool foundOkType = false;
          for (int i = 0; i < numTypes  &&  !foundOkType; i++) {
            ExprType *thisType = fixedTypes[i].dref();

            // The last arg tells CheckTypes whether or not to issue the error and I
            // only want it to do that if this is the last type and it is not a match 
            // either. Don't issue the error in CheckTypes if we have more than one
            // type because I want to list all the types and I need to do that in a
            // different function.
            bool thisTypeOk = CheckTypes(*thisType, parse_type, (numTypes == 1));
            if (thisTypeOk)
              foundOkType = true;
          }
          if (!foundOkType) {
            type_is_ok = FALSE;
            if (numTypes > 1)
              IssueMultipleTypeMismatchError(fixedTypes, parse_type);
          }
        }

	if (!type_is_ok)
	{
	    successful_parse = FALSE;

	    SetStatusFlag (ExprStatusType (BAD_STRING | NEEDS_PARSE));
	}
        else if ((parse_type.GetType() == EXPR_ANY_OUTPUT_REF) || (parse_type.GetType() == EXPR_OUTPUT_REF))
        {
            ExprType temp1 = result_type;
            non_const_this -> result_type = parse_type;
            if (GetNumFixedTypes() > 0)	// promote to EXPR_OUTPUT_REF
                non_const_this -> result_type.SetType(EXPR_OUTPUT_REF);
            non_const_this -> result_type.SetIndirectType(temp1);
        }

        // initialize display_format only if there's one token with user unit for now
        // needs info on how complex expressions suppose to work for user units
        ExprDisplayFormat &format = const_cast<ExprDisplayFormat &>(display_format);
        if (utlUserUnits && length == 1) {
           format.SetUnits(utlUserUnits->getUnitStr());
           format.SetScale(utlUserUnits->getScale());
        }
        else // clear display_format
           format.Clear();
    }

    // if we have user display units, then do the necessary type checking
    if (successful_parse  &&  display_format.HasUnits() && !parse_type.IsScalar()) {
      static ExprType ExprRealScalar(EXPR_REAL);
      static ExprType ExprAnyRealScalar(EXPR_ANY_REAL);
      if (parse_type.GetType() == EXPR_ANY_REAL)
        parse_type = ExprAnyRealScalar;
      else
        parse_type = ExprRealScalar;
    }

    // if we still have a successful parse, then handle all display unit propagation
    if (successful_parse) {
      if (IsSingleNameReference()) {
        // this expression is a single token that is a name - so it is ok to
        // propagate display units into this
        non_const_this->display_format.SetPropagatable(true);

        // propagate our ancestor's format into this
        Expr *ancestor = GetDirectAncestor(0);
        if (ancestor)
          non_const_this->display_format.PropagateFormat(ancestor->display_format);
      }
      else if (wasPropagatable)
        // this was propagatable and now it is not, so need to clear the propagation
        // that we may have previously passed through to our dependents
        non_const_this->ClearPropagatedDisplayFormat();

      // if I have a display format, then need to propagate them to my dependents
      if (display_format.HasUnits())
        non_const_this->PropagateDisplayFormatToDependents(false);
    }

    if (successful_parse)
	/* Parsed with no errors */
    {
	/* Now update this object with all the information (do this only after
	   a successful parsing). */
	non_const_this -> ParseStatusLevel = 0;

        bool marked_for_parse = false;
        // if we promoted the value, then DoValuePromotion took care of result_type
	if (!valueWasPromoted  &&  !result_type.Identical (parse_type))
	{
// Try putting back old version and see if it fixes my problem...

            if (IsStatusFlagSet(FIXED_TYPE))
            {
                if( result_type.HasTheAnyRealType(TRUE) ) {
                    // EvB 030211 - We only want to do this if we're a fixed type,
                    // otherwise we don't care what our type used to be.

                    // If the result_type is an ANY_REAL, then we need to update the type
                    // but leave the any real status intact.
                    non_const_this->UpdateAnyRealType (parse_type);
                }
                else if ( result_type.GetType() == EXPR_OBJECT_REF && 
                          parse_type.GetType() == EXPR_ANY_OBJECT_REF) {
                    // I don't want to propagate ANY_OBJECT to this if I'm a fixed type, so
                    // just get the group type from the parse_type and set it in the result
                    ev_type parseGroupType = parse_type.GetObjectGroupType();
                    non_const_this->result_type.SetObjectGroupType(parseGroupType);
                }
                else if (GetNumFixedTypes() > 1  &&
                         (result_type.GetType() == EXPR_OBJECT_REF  ||
                          result_type.GetType() == EXPR_REAL)) {
                  non_const_this->SetInternalType (parse_type);
                }
            }
            else 
            {
		// If the type is not fixed, CheckTypes would have taken care of any
                // incompatible types up above.
		non_const_this->SetInternalType (parse_type);
            }
	    
	    MarkDependents (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));
	    MarkAssignedBy (NEEDS_PARSE);
            marked_for_parse = true;
            
            // Diana: 6/2009 If the type changes, we need this to also be treated as
            // value changed so increment transaction count
            non_const_this->SetTransactionCount(ev_ExprAssignTransactionCount()); 
	}
        if ((marked_for_parse == false) && was_output_ref)
        {
	  MarkDependents (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));
        }

	SetStatusFlag (NEEDS_EVAL);

        if (IsStatusFlagSet(USER_SPEC_EXPR) && (parent != NULL))
        {
            EV_ASSERT1(parent->GetType() == EV_PARAM,
                       "Illegal parent type %s for USER_SPEC_EXPR",
                       parent->Id());
            ((EVO_Parameter*)parent)->UserExprParsed(this);
        }

	if (tr_persist_flag || IsStatusFlagSet (FIXED_LIMITED_PERSISTANCE))
	{
	    if (IsStatusFlagSet (FIXED_LIMITED_PERSISTANCE))
		tr_persist_level = (tr_persist_level <= persistance_index
				    ? tr_persist_level
				    : persistance_index);
	    SetPersistance (tr_persist_level);
	    if (tr_persist_level != PERSIST_NONE)
		MarkDependents (ExprStatusType (LIMITED_PERSISTANCE));
	}

	if (tr_volatile_flag)
	{
	    SetStatusFlag (ExprStatusType (VOLATILE_EXPR));
	    MarkDependents (ExprStatusType (VOLATILE_EXPR));
	}

	if (tr_variant_flag || (IsStatusFlagSet(FIXED_RUNTIME_VARIANT)))
	{
	    SetStatusFlag (ExprStatusType (RUN_TIME_VARIANT));
	    MarkDependents (ExprStatusType (RUN_TIME_VARIANT));
	}

	if (tr_has_assign_to)
	    SetStatusFlag (HAS_ASSIGN_TO);

        if (tr_has_pound)
            SetStatusFlag(HAS_POUND);
        
	/* Mark the value invalid */
       /* Mark the value invalid */
        if (result_type.GetType () == EXPR_STRING) {
          // D. Snitily -- We don't want to do this if we just jammed a value 
          // because we will null out what we just jammed.
          if (!IsStatusFlagSet (JAMMED))
	    // D. Snitily, LTXun19052: Add FALSE so that the dependents are not
	    // notified at this point. When the expression is evaluated next,
	    // that SetInternalValue will notify dependents.
	    SetInternalValue (sm_chrptr(), ev_AllSites, FALSE);
	}
	  
	ResetStatusFlag (ExprStatusType (NEEDS_PARSE | BAD_STRING));


        non_const_this->parsed_as_multi = tr_multivalue_flag;
	if (tr_multivalue_flag)
	    non_const_this->ConvertToMultivalued ();
        else if (IsStatusFlagSet (MULTI_VALUED) && !IsStatusFlagSet (OUTPUT_EXPR))
	    non_const_this->ConvertToSinglevalued ();

	rval = TRUE;
    }
    
    if (successful_parse == FALSE)
    {
	RpnDestroy ();

        // This needs to be done even if we did not parse successfully because if
        // there is a pound sign, this is likely an output expression of a test
        // method or function in a test block. The code in the TestMethod/function
        // executor will not do the Jam if the expr does not have its pound sign, and 
        // then it won't try and reparse at runtime like it should.
        if (tr_has_pound)
            SetStatusFlag(HAS_POUND);

	SetStatusFlag (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));
    if (ParseStatusLevel != EVe_EXPR_PARSE_FAIL_QUEUED)
    {
        MarkDependents (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));
        MarkAssignedBy (NEEDS_PARSE);
    }
	if (parent != NULL)
            parent->SetErr (EVO_Status::SyntaxError);
	if (tr_undefined_symbol || tr_undefined_function)
	    SetStatusFlag (UNRESOLVED);
	else if (GetString () != NULL)
	    SetStatusFlag (BAD_STRING);
	if (ParseStatusLevel != EVe_EXPR_PARSE_FAIL_QUEUED)
	    non_const_this -> ParseStatusLevel = EVe_EXPR_PARSE_FAILED;
    }	       /* if successful_parse else */

    // This is so calls to the expr error functions outside of the parser
    // don't try to reference a bad string.
    tr_input_string = NULL;
    
    // D. Snitily, 8/98, fix for LTXsj22819:
    // This function reinitializes all the ExprTypes in the nodes of the parse tree
    // so that we don't have problems later with their destruction.
    // 8/2007 - also now frees the string literals if the parse did not succeed
    ev_deallocate_parse_blocks(non_const_this, successful_parse);
    
    // D. Snitily, 11/98, fix for LTXun01200
    // This one reinitializes all the ExprTypes in the parameter stack (the
    // argument is the depth of the stack that should be deallocated and by
    // default it is the whole stack).
    ParseParamStack.Deallocate();
    parse_type = ExprType(EXPR_NONE);

    if ( ev_i_am_object_mgr && rval == FALSE)
	non_const_this->AddToList(this);
    
    return rval;
}	       /* Expr::Parse */



/*-------------------------------------------
	tr_parse_accept()
  -------------------------------------------*/
 /* This routine is called by Yacc when parsing is completed. This is a kluge
    so we can retrieve the result type from the parse tree. (Yacc doesn't know
    about C++ stuff). */
void
tr_parse_accept (token_type * token_ptr)
{
    parse_type = token_ptr->TypePtr;
}	       /* tr_parse_accept() */



/*-------------------------------------------
	tr_allocate_array_id()
  -------------------------------------------*/
void
tr_allocate_array_id(ev_ArrayId &arrayId, const ExprType &array_type,
                     boolean enableMultiSite, Expr *creating_expr)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    arrayId.Allocate(enableMultiSite);
    int dim = array_type.GetNumArrayDimensions();
    arrayId.SetNumDimensions(dim);
    if (creating_expr)
      arrayId.SetCreatingExpression(ExprPtr(*creating_expr));
    
    // Note - it's possible to end up here when there are parse errors - if the error
    // involved an invalid array operation then we may not have a data or index type.
    const ExprType *dataType = array_type.GetIndirectType();
    if (tr_parse_errors == 0)
      EV_ASSERT0(dataType, "tr_allocate_array_id has NULL array data type!");

    if (dataType) {
      arrayId.SetDataType(*dataType);
      for (int i = 0; i < dim; i++) {
	const ExprType *indexType = array_type.GetArrayIndexType(i);
	if (tr_parse_errors == 0)
	  EV_ASSERT1(indexType,
		     "tr_allocate_array_id has NULL array index type for dimension %d!",
		     i);
	if (indexType)
	  arrayId.SetIndexType(*indexType, i);
      }
    }
}



/*-------------------------------------------
        tr_tree_to_rpn()
  -------------------------------------------*/
 /* Translate the parse tree into rpn notation. Do an infix tree walk (first
    visit left son, then right son, then the node itself, then the brothers. */
void
tr_tree_to_rpn (token_type * ptr, bool isTreeTop)
{
    extern Expr *tr_this_ptr;

    // SPR142513 -- for EXPR_PIN we now keep a list of dedicated Pgids to hold all the
    // Pgids we had to allocate, one of which will be the result which, in particular,
    // we don't want to deallocate/reallocate for every parse. For an expr like:
    //     p1 + p2 + p3
    // there will only be one Pgid allocated. But in some cases, like this one:
    //     p1 + p2 * p3
    // there will 2 allocated because the tree looks like this:
    //          +    <<---  because neither this node's lson
    //         / \   <<
    //        p1  *  <<---- or this node's lson is +, -, or *, both will allocate a pgid
    //           / \ <<
    //          p2  p3    
    // So we need an array and we have to keep track of which entry to use next.
    // So if this is the top of the tree, i.e. the first call to tr_tree_to_rpn from
    // the parser, then reset nextPgidIndex.
    if (isTreeTop)
      tr_this_ptr->nextPgidIndex = 0;

    /* Visit children */
    if (ptr->lson != NULL)
	tr_tree_to_rpn (ptr->lson);
    if (ptr->rson != NULL)
	tr_tree_to_rpn (ptr->rson);

    /* Visit this node - tr_append() adds to rpn notation. */
    EV_ASSERT1 (rpn_index < sizeof (rpn_list) / sizeof (RpnNode), "RPN list is too large (maximum is %d)",
		sizeof (rpn_list) / sizeof (RpnNode));
    rpn_list[rpn_index].SetTokenType( ptr->token );

    // Copy the input offset for this token into the rpn_list
    rpn_list[rpn_index].SetInputOffset( ptr->first_char_index );
	switch (ptr->token)
    {
      case NAME_NO_DOT:
      case NAME:
      {
        // Parse off beginning of name, lookup the BaseSymbol, add this expr as a
        // dependent of the BaseSymbol's objRefExpr and put the BaseSymbol in our 
        // dependentBaseSymbols list. If the name begins with a dot, there is nothing 
        // to do, because the base symbol name is not there.
        EV_String baseSymName(ptr->symbol);
        int dotPos = baseSymName.locate('.');
        if (dotPos != 0) {
          if (dotPos > 0)
            baseSymName.truncate(dotPos);
          BaseSymbol *symbol = TR_FindSymbol(baseSymName);
          if (symbol != NULL) {
            symbol->GetObjectRefExpr()->AddDependent(*tr_this_ptr);
            int nextSymIndex = tr_this_ptr->dependentBaseSymbols.LargestDefined() + 1;
            tr_this_ptr->dependentBaseSymbols[nextSymIndex] = symbol;
          }
        }
      }
      // now fall through to set the expr ptr

      case ASSIGN_TO_EXPR:
      case ASSIGN_TO_HIDDEN:
      case ARRAY_SIZE:
      case ARRAY_AT_INDEX:
      case ARRAY_INDEX_BY_VALUE:
      case ARRAY_INDEX_VALUE:
      case EXPR_PTR:
	rpn_list[rpn_index].SetExprPtr( ptr->expr_ptr );
	break;
      case F_CONST:
      case B_CONST:
      case SKIP_INDEX:
      case SKIP_FALSE:
      case SKIP_POINT:
      case SKIP_OTHER:
      case SKIP_END:
	rpn_list[rpn_index].SetValue( ptr->value );
	break;
      case ENUM_CONST:
	rpn_list[rpn_index].SetEnum(ptr->TypePtr.GetEnumIndex(), (int)ptr->value);
        ev_EnumAddClientExpr(ptr->TypePtr.GetEnumIndex(), tr_this_ptr);
	break;
      case STR_CONST:
	rpn_list[rpn_index].SetStrPtr( ptr->strptr );
	break;
      case FUNCTION:
      case ARRAY_FUNCTION:
	rpn_list[rpn_index].SetFunction( ptr->func_index, ptr->parm_count );
	break;
      case USER_FUNCTION:
	{
	    evm_MethodPtrRec *method_ptr_rec = new(BASE_SHARED_SHMINFO) evm_MethodPtrRec;
	    rpn_list[rpn_index].SetMidPtr( method_ptr_rec );
	    method_ptr_rec->PutMidPtr((EVO_UFMid*)(ptr->ufmid_ptr));
	    break;
	}
      case UTL_USER_FUNCTION:
	{
            UTL_FuncCallExec *funcExec = 
              new(BASE_SHARED_SHMINFO) UTL_FuncCallExec(*(UTL_FuncDescriptor*)(ptr->ufmid_ptr));
            rpn_list[rpn_index].SetUtlMidPtr(funcExec);
            break;
	}
      case ARRAY_OF_EXPR:
	rpn_list[rpn_index].SetArrayPtr( ptr->array_ptr );
	break;
      case ARRAY_INDEX_VALUES:
      case ARRAY_SUBARRAY:
      case ARRAY_SUBRANGE:
	rpn_list[rpn_index].SetExprPtr( ptr->expr_ptr );
	// fall through and do the allocate also
      case ARRAY_INDEX_SUBRANGE:
      case ARRAY_CONST:
	tr_allocate_array_id(rpn_list[rpn_index].GetArrayId(), ptr->TypePtr, FALSE, (Expr *)tr_this_ptr);
        break;
      case ARRAY_MULTI_CONST:
	tr_allocate_array_id(rpn_list[rpn_index].GetArrayId(), ptr->TypePtr, TRUE, (Expr *)tr_this_ptr);
	break;
      case VALUE_MEM_PTR:
      case SHARED_MEM_PTR:
      case EDGE_TIMING_PTR:
	{
	    rpn_list[rpn_index].SetShmptr( ptr->shared_mem_ptr );
	}
	break;
      case ASSIGN_TO:
	{
	    rpn_list[rpn_index].SetParameterPtr( ptr->parameter_ptr );
	}
	break;
      case ARRAY_PLUS:
      case ARRAY_RATIO_PLUS:
      case ARRAY_OCTAVE_PLUS:
      case ARRAY_DECADE_PLUS:
      case ARRAY_DB_PLUS:
      case ARRAY_DB_POWER_PLUS:
      case ARRAY_MINUS:
      case ARRAY_RATIO_MINUS:
      case ARRAY_OCTAVE_MINUS:
      case ARRAY_DECADE_MINUS:
      case ARRAY_DB_MINUS:
      case ARRAY_DB_POWER_MINUS:
      case ARRAY_MULT:
      case ARRAY_DIV:
      case ARRAY_AND:
      case ARRAY_OR:
      case ARRAY_XOR:
      case ARRAY_NOT:
        tr_allocate_array_id(rpn_list[rpn_index].GetArrayId(), ptr->TypePtr, FALSE, (Expr *)tr_this_ptr);
	break;
      case PLUS:
	if (ptr->TypePtr.GetType () == EXPR_PIN)
	{
            // We allocate the pgid for the first pin operation. After that we use
            // the PIN_xxx_EQUALS operations which will overwrite their results into
            // the first argument (similar to +=). We use the left son to determine
            // if we have a previous pin operation because under the default 
            // associativity rules that we define in parse.yxx, an expression like
            //    P1 + P2 + P3 + P4
            // would be parsed as if it were parenthesized like this
            //    ((P1 + P2) + P3) + P4
            // and the resulting parse tree will put all the + signs as the left son.
            // Futhermore, we limit our choice to the left son for 2 reasons. First,
            // that way evaluate knows which argument is the temporary pgid that can
            // be overwritten. Second, if we tried to do this for both subtrees,
            // there would be cases where we might overwrite some intermediate
            // results that we are not done with.
            int ltoken = ptr->lson->token;
            if (ltoken == PLUS  ||  ltoken == MINUS  ||  ltoken == MULT)
                rpn_list[rpn_index].SetTokenType( PIN_UNION_EQUALS );
            else {
                // SPR142513 -- see comments at top of this function.
                int pgidIndex = tr_this_ptr->nextPgidIndex;
                if (tr_this_ptr->pgidValues[pgidIndex] == -1)
                  tr_this_ptr->pgidValues[pgidIndex] = 
                    ev_PG_Allocate(BASE_SHMINFO,(EVO_PinGroupExpr *)tr_this_ptr);
                rpn_list[rpn_index].SetPgid(tr_this_ptr->pgidValues[pgidIndex]);
                rpn_list[rpn_index].SetTokenType( PIN_UNION );
                tr_this_ptr->nextPgidIndex++;
            }
	}
	else if (ptr->TypePtr.GetType () == EXPR_PAT_LABEL)
	{
	    rpn_list[rpn_index].SetPlid( EV_Plid::Alloc() );
	    rpn_list[rpn_index].SetTokenType( PL_PLUS_SCALAR );
	}
	break;
      case MINUS:
	if (ptr->TypePtr.GetType () == EXPR_PIN)
	{
            // See comments above in PLUS==>PIN_UNION.
            int ltoken = ptr->lson->token;
            if (ltoken == PLUS  ||  ltoken == MINUS  ||  ltoken == MULT)
                rpn_list[rpn_index].SetTokenType( PIN_DIFFERENCE_EQUALS );
            else {
                // SPR142513 -- see comments at top of this function.
                int pgidIndex = tr_this_ptr->nextPgidIndex;
                if (tr_this_ptr->pgidValues[pgidIndex] == -1)
                  tr_this_ptr->pgidValues[pgidIndex] = 
                    ev_PG_Allocate(BASE_SHMINFO,(EVO_PinGroupExpr *)tr_this_ptr);
                rpn_list[rpn_index].SetPgid(tr_this_ptr->pgidValues[pgidIndex]);
                rpn_list[rpn_index].SetTokenType( PIN_DIFFERENCE );
                tr_this_ptr->nextPgidIndex++;
            }
	}
	else if (ptr->TypePtr.GetType () == EXPR_PAT_LABEL)
	{
	    rpn_list[rpn_index].SetPlid( EV_Plid::Alloc() );

	    rpn_list[rpn_index].SetTokenType( PL_MINUS_SCALAR );
	}
	else if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
		 (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	{
	    rpn_list[rpn_index].SetPlid( EV_Plid::Alloc() );

	    rpn_list[rpn_index].SetTokenType( PL_MINUS_LABEL );
	}
	break;
      case MULT:
	if (ptr->TypePtr.GetType () == EXPR_PIN)
	{
            // See comments above in PLUS==>PIN_UNION.
            int ltoken = ptr->lson->token;
            if (ltoken == PLUS  ||  ltoken == MINUS  ||  ltoken == MULT)
                rpn_list[rpn_index].SetTokenType( PIN_INTERSECTION_EQUALS );
            else {
                // SPR142513 -- see comments at top of this function.
                int pgidIndex = tr_this_ptr->nextPgidIndex;
                if (tr_this_ptr->pgidValues[pgidIndex] == -1)
                  tr_this_ptr->pgidValues[pgidIndex] = 
                    ev_PG_Allocate(BASE_SHMINFO,(EVO_PinGroupExpr *)tr_this_ptr);
                rpn_list[rpn_index].SetPgid(tr_this_ptr->pgidValues[pgidIndex]);
                rpn_list[rpn_index].SetTokenType( PIN_INTERSECTION );
                tr_this_ptr->nextPgidIndex++;
            }
	}
	break;
      case EQUAL:
	if ((ptr->lson->TypePtr.GetType () == EXPR_PIN) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PIN))
	    rpn_list[rpn_index].SetTokenType( PIN_EQUAL );
	if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	    rpn_list[rpn_index].SetTokenType( PL_EQUAL );
	break;
      case GTR_EQUAL:
	if ((ptr->lson->TypePtr.GetType () == EXPR_PIN) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PIN))
	    rpn_list[rpn_index].SetTokenType( PIN_SUPER_SET_EQUAL );
	if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	    rpn_list[rpn_index].SetTokenType( PL_GTR_EQUAL );
	break;
      case LSS_EQUAL:
	if ((ptr->lson->TypePtr.GetType () == EXPR_PIN) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PIN))
	    rpn_list[rpn_index].SetTokenType( PIN_SUB_SET_EQUAL );
	if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	    rpn_list[rpn_index].SetTokenType( PL_LSS_EQUAL );
	break;
      case GTR_THEN:
	if ((ptr->lson->TypePtr.GetType () == EXPR_PIN) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PIN))
	    rpn_list[rpn_index].SetTokenType( PIN_SUPER_SET );
	if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	    rpn_list[rpn_index].SetTokenType( PL_GTR_THEN );
	break;
      case LSS_THEN:
	if ((ptr->lson->TypePtr.GetType () == EXPR_PIN) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PIN))
	    rpn_list[rpn_index].SetTokenType( PIN_SUB_SET );
	if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	    rpn_list[rpn_index].SetTokenType( PL_LSS_THEN );
	break;
      case NOT_EQUAL:
	if ((ptr->lson->TypePtr.GetType () == EXPR_PIN) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PIN))
	    rpn_list[rpn_index].SetTokenType( PIN_NOT_EQUAL );
	if ((ptr->lson->TypePtr.GetType () == EXPR_PAT_LABEL) &&
	    (ptr->rson->TypePtr.GetType () == EXPR_PAT_LABEL))
	    if (ptr->TypePtr.GetType () == EXPR_PAT_LABEL)
		rpn_list[rpn_index].SetTokenType( PL_NOT_EQUAL );
	break;
      case PIN_CONST:
      {
        // SPR142513 -- see comments at top of this function.
        int pgidIndex = tr_this_ptr->nextPgidIndex;
        if (tr_this_ptr->pgidValues[pgidIndex] == -1)
          tr_this_ptr->pgidValues[pgidIndex] = 
            ev_PG_Allocate(BASE_SHMINFO,(EVO_PinGroupExpr *)tr_this_ptr);;
        rpn_list[rpn_index].SetPgid(tr_this_ptr->pgidValues[pgidIndex]);	
        tr_this_ptr->nextPgidIndex++;
	break;
      }
      case PL_CONST:
	rpn_list[rpn_index].SetPlid( ptr->pat_label_index );
	break;
      // NOTE: these token_types named XXX_REFERENCE are the hidden value nodes
      case FLOAT_REFERENCE:
	rpn_list[rpn_index].SetValue( TR_NO_FLOAT );
	break;
      case STRING_REFERENCE:
	rpn_list[rpn_index].GetStrPtr().SetNull();
	break;
      case ARRAY_REFERENCE:
        // I don't think I need to do anything for this -- I want an invalid array id
        // to be sitting here and the only way this can have an valid array id in it
        // is if this node held an variety of array const in the previous parse - but
        // then the parse function iterates and deallocates those.
        break;
      case OBJECT_REFERENCE:
      {
        ExprPtr nullPtr;
        rpn_list[rpn_index].SetExprPtr(nullPtr);
	break;
      }
      // This OUTPUT_REF corresponds to the EXPR_OUTPUT_REF/EXPR_ANY_OUTPUT_REF tokens
      // and the expr put in the token during parse is the reference value Expr
      case OUTPUT_REF:
      { 
        if (!ptr->expr_ptr.IsNull()) {
          rpn_list[rpn_index].SetExprPtr( ptr->expr_ptr );
          ptr->expr_ptr->AddDependent(*tr_this_ptr);
        }
        else
          rpn_list[rpn_index].SetExprPtr(NULL);          
        break;
      }
      // This OBJECT_REF corresponds to the EXPR_OBJECT_REF/EXPR_ANY_OBJECT_REF tokens
      // and the expr put in the token during parse is the BaseSymbol's objectRefExpr
      case OBJECT_REF:
      case TEST_NUMBER_REF:
      { 
        if (!ptr->expr_ptr.IsNull()) {
          rpn_list[rpn_index].SetExprPtr( ptr->expr_ptr );
          ptr->expr_ptr->AddDependent(*tr_this_ptr);
        }
        else
          rpn_list[rpn_index].SetExprPtr(NULL);          
        break;
      }
      default:
	break;
    }	       /* switch */

    // These switch elements are the things that we don't add an rpn node for
    switch( rpn_list[rpn_index].GetTokenType() ) {
      case MACRO_FUNCTION:
        // no rpn node for this because the parse tree has already been augmented
        // to include the macro function's logic
        break;
      case DOT_DOT:
        // no rpn node for this because the DOT_DOT is just a place holder that
        // let me structure the parse tree more naturally
        break;
      default:
        // for everything else increment the rpn index
        // for the parse tokens above, there is no corresponding rpn node, and
        // so for those this index is not incremented
        rpn_index++;
    }
    
    rpn_list[rpn_index].SetTokenType( END_OF_RPN );

    /* Visit siblings */
    if (ptr->brother != NULL)
	tr_tree_to_rpn (ptr->brother);
}	       /* tr_tree_to_rpn() */



/*-------------------------------------------
	Expr::GetRpn()
  -------------------------------------------*/
 /* Make an ASCII version (human readable) of the parsed RPN form. Intended for
    debugging and to allow automatic regression tests. The output format is a
    comma separated list of tokens. For example, the parsed form of "1+2/3-4"
    would be represented as "1,2,3,DIV,PLUS,4,MINUS" */
const char *
 Expr::
GetRpn ()
const
{
    int ii = 0;

    // presize this to something big enough for most expressions
    // it can resize itself for the really big ones
    EV_String buf(EV_SYMBOL_NAME_LEN * 10);
    RpnNode *rpn_list_local = rpnList.GetListPtr();

    if (rpn_list_local == NULL)
	return "NULL";

    /* Walk through the RPN list, added one token to the output string each
       time through. */
    for (ii = 0; rpn_list_local[ii].GetTokenType() != END_OF_RPN; ii++)
    {
	switch( rpn_list_local[ii].GetTokenType() )
	{
	  case PLUS:
	  case MINUS:
	  case UNARY_MINUS:
	  case MULT:
	  case DIV:
	  case RATIO_PLUS:
	  case RATIO_MINUS:
	  case OCTAVE_PLUS:
	  case OCTAVE_MINUS:
	  case DECADE_PLUS:
	  case DECADE_MINUS:
          case DB_PLUS:
	  case DB_MINUS:
          case DB_POWER_PLUS:
	  case DB_POWER_MINUS:
	  case EQUAL:
	  case NOT_EQUAL:
	  case GTR_EQUAL:
	  case LSS_EQUAL:
	  case GTR_THEN:
	  case LSS_THEN:
	  case AND:
	  case OR:
	  case XOR:
	  case NOT:
	  case JAMMED_VALUE:
	  case PIN_UNION:
	  case PIN_UNION_EQUALS:
	  case PIN_DIFFERENCE:
	  case PIN_DIFFERENCE_EQUALS:
	  case PIN_INTERSECTION:
	  case PIN_INTERSECTION_EQUALS:
	  case PIN_EQUAL:
	  case PIN_NOT_EQUAL:
	  case PIN_SUB_SET:
	  case PIN_SUPER_SET:
	  case PIN_SUB_SET_EQUAL:
	  case PIN_SUPER_SET_EQUAL:
          case ARRAY_PLUS:            // for now just print the array token
          case ARRAY_RATIO_PLUS:      // later may want to add the array_id      
          case ARRAY_OCTAVE_PLUS:           
          case ARRAY_DECADE_PLUS:           
          case ARRAY_DB_PLUS:           
          case ARRAY_DB_POWER_PLUS:           
          case ARRAY_MINUS:           
          case ARRAY_RATIO_MINUS:           
          case ARRAY_OCTAVE_MINUS:           
          case ARRAY_DECADE_MINUS:           
          case ARRAY_DB_MINUS:           
          case ARRAY_DB_POWER_MINUS:           
          case ARRAY_MULT:
          case ARRAY_DIV:
          case ARRAY_AND:
          case ARRAY_OR:
          case ARRAY_XOR:
          case ARRAY_NOT:
          case ARRAY_CONST:           
          case ARRAY_MULTI_CONST:     
	  case PL_EQUAL:
	  case PL_GTR_EQUAL:
	  case PL_LSS_EQUAL:
	  case PL_GTR_THEN:
	  case PL_LSS_THEN:
	  case PL_NOT_EQUAL:
	  case PL_CONST:
	  case PL_PLUS_SCALAR:
	  case PL_MINUS_SCALAR:
	  case PL_MINUS_LABEL:
	    buf.concatSprintf("%s,", EV_NS(tr_token_name[rpn_list_local[ii].GetTokenType()]));
	    break;
          case SKIP_INDEX:
          case SKIP_FALSE:
          case SKIP_POINT:
          case SKIP_OTHER:
          case SKIP_END:
	    buf.concatSprintf("%s %d,", EV_NS(tr_token_name[rpn_list_local[ii].GetTokenType()]),
                     (int) rpn_list_local[ii].GetValue() );
	    break;
	  case F_CONST:
	  case B_CONST:
	    buf.concatSprintf("%g,", rpn_list_local[ii].GetValue() );
	    break;
	  case STR_CONST:
	    buf.concatSprintf("STRING:%s,", EV_NS((char *) rpn_list_local[ii].GetStrPtr().dref ()));
	    break;
	  case ENUM_CONST:
	    buf.concatSprintf("Enumeration: Type=%s, value=%g,", EV_NS(ev_EnumTypeName (rpn_list_local[ii].GetEnumIndex ())), rpn_list_local[ii].GetEnumValue() );
	    break;
	  case NAME_NO_DOT:
	  case NAME:
	    {

		buf.concatSprintf("parameter: %s,", EV_NS( rpn_list_local[ii].ExprPtrToCommandLine() ));
		/* HELP - should do a better job here - print the symbol 's
		   name */
	    }
	    break;
          case EXPR_PTR:
            buf.concatSprintf("ExprPtr: %s,", rpn_list_local[ii].ExprPtrToCommandLine());
            break;
	  case FUNCTION:
	  case ARRAY_FUNCTION:
	    buf.concatSprintf("%s():%d,", EV_NS(tr_func_table[rpn_list_local[ii].GetFunctionIndex()].name), rpn_list_local[ii].GetFunctionParamCount());
	    break;
	  case USER_FUNCTION:
	    {
		evm_MethodPtrRec *ptr = rpn_list_local[ii].GetMidPtr();
		EVO_UFMid *ufmid_ptr = (EVO_UFMid *) ptr->GetMidPtr ().dref ();
		buf.concatSprintf("UserFunc:%s():%d,", EV_NS(ufmid_ptr->GetName ()), ufmid_ptr->GetNumOfArgs ());
	    }
	    break;
	  case UTL_USER_FUNCTION:
	    {
              UTL_FuncCallExec *funcExec = rpn_list_local[ii].GetUtlMidPtr();
              buf.concatSprintf("UserFunc:%s():%d,", funcExec->GetName(), funcExec->GetNumParams());
	    }
	    break;
	  case ARRAY_AT_INDEX:
	    buf.concatSprintf("array_index,");
	    break;
	  case ARRAY_INDEX_BY_VALUE:
	    buf.concatSprintf("array_index_by_value," );
	    break;
	  case ARRAY_INDEX_VALUE:
	    buf.concatSprintf("array_index_value of: %s,", EV_NS(rpn_list_local[ii].ExprPtrToCommandLine()));
	    break;
	  case ARRAY_SIZE:
	    buf.concatSprintf("array_size of: %s,", EV_NS(rpn_list_local[ii].ExprPtrToCommandLine()));
          case ARRAY_SUBRANGE:           
	    buf.concatSprintf("array_subrange of: %s,", EV_NS(rpn_list_local[ii].ExprPtrToCommandLine()));
	    break;
          case ARRAY_INDEX_SUBRANGE:           
	    buf.concatSprintf("array_index_subrange,");
	    break;
	  case ARRAY_INDEX_VALUES:    
	    buf.concatSprintf("array_index_values of: %s,", EV_NS(rpn_list_local[ii].ExprPtrToCommandLine()));
	    break;
	  case ARRAY_SUBARRAY:
	    buf.concatSprintf("array_subarray of: %s,", EV_NS(rpn_list_local[ii].ExprPtrToCommandLine()));
	    break;
	  case ARRAY_OF_EXPR:
	    buf.concatSprintf("array_of_expr:,");
	    /* HELP - should do a better job here - print the array's name. */
	    break;
	  case PIN_CONST:
	    buf.concatSprintf("%s:PGID=%d,", EV_NS(tr_token_name[rpn_list_local[ii].GetTokenType()]), rpn_list_local[ii].GetPgid() );
	    break;
	  case ASSIGN_TO:
	    {
		EVO_Parameter *param_ptr = rpn_list_local[ii].GetParameterPtr();
		buf.concatSprintf("%s: %s,", 
			 EV_NS(tr_token_name[rpn_list_local[ii].GetTokenType()]),
			 EV_NS(param_ptr == NULL ? "NULL" : param_ptr->GetName ()));
	    }
	    break;
	  case ASSIGN_TO_EXPR:
	  case ASSIGN_TO_HIDDEN:
	    {
		buf.concatSprintf("%s: %s,",
			 EV_NS( tr_token_name[rpn_list_local[ii].GetTokenType()] ),
			 EV_NS( rpn_list_local[ii].ExprPtrToCommandLine() ) );
	    }
	    break;
	  case VALUE_MEM_PTR:
	  case SHARED_MEM_PTR:
	  case EDGE_TIMING_PTR:
	    {

		buf.concatSprintf("shared_mem_ptr: %s (%08x),", EV_NS(rpn_list_local[ii].GetShmptr().to_cmd_line ()),
			 rpn_list_local[ii].GetShmptr().dref() );
		break;
	    }
	  case FLOAT_REFERENCE:
	    buf.concatSprintf("FloatReference: %08x,", rpn_list_local[ii].GetValueRef() );
	    break;
	  case STRING_REFERENCE:
	    buf.concatSprintf("StringReference: %s,", EV_NS(rpn_list_local[ii].StrPtrToCommandLine()));
	    break;
	  case ARRAY_REFERENCE:
            // for the other array id values I'm not trying to print anything else
            // out so don't here
	    buf.concatSprintf("ArrayReference,");
	    break;
          case OBJECT_REFERENCE:
          {
            Expr *ee = rpn_list_local[ii].GetExprPtr();
            buf.concatSprintf("ObjectReference: %s,", ee ? ee->to_cmd_line() : "NULL");
            break;
          }
          case OUTPUT_REF:
            buf.concatSprintf("OutputRef Expr: %s,", EV_NS(rpn_list_local[ii].GetExprPtr()->to_cmd_line ()));
            break;
          case OBJECT_REF:
            buf.concatSprintf("ObjectRef Expr: %s,", EV_NS(rpn_list_local[ii].GetExprPtr()->to_cmd_line ()));
            break;
          case TEST_NUMBER_REF:
            buf.concatSprintf("TestNumRef Expr: %s,", EV_NS(rpn_list_local[ii].GetExprPtr()->to_cmd_line ()));
            break;
	  default:
	    tr_error_handler (FATAL, EXPR, TR, "EXPR_UNKNOWN_TOKEN", 0, __FILE__, __LINE__,
			      rpn_list_local[ii].GetTokenType());

	    break;
	}      /* switch */
    }	       /* for */

    if (buf.length() > 0)
	buf.removeTail(1);	/* remove trailing comma */

    return EV_Buffer::Submit (buf.getSafeString());
}	       /* GetRpn() */



/*-------------------------------------------
	Expr::RpnDestroy()
  -------------------------------------------*/
 /* Free up the RPN list and do clean up for each token. */
void Expr::
RpnDestroy ()
const
{
    Expr * /* const */ non_const_this = (Expr *) this;

    // take me out of the dependent list of the objRefExprin all my dependent
    // BaseSymbol's and clear the list
    int numDepBaseSym = dependentBaseSymbols.LargestDefined() + 1;
    for (int i = 0; i < numDepBaseSym; i++) {
      BaseSymbol *baseSym = dependentBaseSymbols[i].dref();
      if (baseSym != NULL) 
        baseSym->GetObjectRefExpr()->RemoveDependent(*this);
    }
    non_const_this->dependentBaseSymbols.Clear();

	/* Take me out of all dependents lists. Must be done before freeing
	   rpn. */
        RpnNode *rpn_list_local = rpnList.GetListPtr();

	if (rpn_list_local != NULL)
	{
	    /* Walk through the rpn list, for each symbol referenced, *this
	       object should be listed as a dependent, so send a message
	       stating that this is no longer a dependent */
	    for (int ii = 0; rpn_list_local[ii].GetTokenType() != END_OF_RPN; ii++)
		switch (rpn_list_local[ii].GetTokenType())
		{
		  case NAME_NO_DOT:
		  case NAME:
		  case EXPR_PTR:
		    {
			Expr *ee = rpn_list_local[ii].GetExprPtr();

			if (ee != NULL)
			    ee->RemoveDependent (*this);
		    }
		    break;
                  case ENUM_CONST:
                    ev_EnumRemoveClientExpr(rpn_list_local[ii].GetEnumIndex(), this);
		    break;

		  case STR_CONST:
		    {
                      // diana, spr109356, the code that was here was doing this
                      //   sm_chrptr temp(rpn_list_local[ii].GetStrPtr(),BASE_SHMINFO);
                      // and then freeing temp. But GetStrPtr returns a sm_chrptr&,
                      // and the sm_chrptr(sm_chrptr&) constructor copies the
                      // string. So all we were doing was freeing a new copy. This
                      // was a bug introduced when the rpn node was updated. The old
                      // code was constructing the sm_chrptr with a shmptr -- that
                      // version of the sm_chrptr just copies the pointer.
                      rpn_list_local[ii].GetStrPtr().free();
		    }
		    break;
		  case PIN_UNION:
		  case PIN_DIFFERENCE:
		  case PIN_INTERSECTION:
		  case PIN_CONST:
                    // SPR142513 -- for EXPR_PIN we now keep a dedicated Pgid to hold the
                    // final result that we do not keep deallocating/reallocating for
                    // every parse like the temporaries in the RPN list. So the
                    // deallocation is now done in the expr destructor.
		    //ev_PG_Deallocate( rpn_list_local[ii].GetPgid() );
		    break;
		  case ARRAY_SUBARRAY:
                  case ARRAY_SUBRANGE:
		  case ARRAY_INDEX_VALUES:
		    {
			Expr *ee = rpn_list_local[ii].GetExprPtr();
			if (ee != NULL)
			    ee->RemoveDependent (*this);
		    }   // fall through and do the array deallocate also
                  case ARRAY_INDEX_SUBRANGE:
                  case ARRAY_CONST:
                  case ARRAY_MULTI_CONST:
                  case ARRAY_PLUS:
                  case ARRAY_RATIO_PLUS:           
                  case ARRAY_OCTAVE_PLUS:           
                  case ARRAY_DECADE_PLUS:           
                  case ARRAY_DB_PLUS:           
                  case ARRAY_DB_POWER_PLUS:           
                  case ARRAY_MINUS:
                  case ARRAY_RATIO_MINUS:           
                  case ARRAY_OCTAVE_MINUS:           
                  case ARRAY_DECADE_MINUS:           
                  case ARRAY_DB_MINUS:           
                  case ARRAY_DB_POWER_MINUS:           
                  case ARRAY_MULT:
                  case ARRAY_DIV:
                  case ARRAY_AND:
                  case ARRAY_OR:
                  case ARRAY_XOR:
                  case ARRAY_NOT:
                    rpn_list_local[ii].GetArrayId().Deallocate();
                    break;
		  case PL_CONST:
		    break;
		  case PL_PLUS_SCALAR:
		  case PL_MINUS_SCALAR:
		    {
		    EV_Plid plid = EV_Plid(rpn_list_local[ii].GetPlid());
                    EV_Plid::Dealloc(  plid  );
		    }
		    break;
		  case ASSIGN_TO:
		    {
			EVO_Parameter *param_ptr = rpn_list_local[ii].GetParameterPtr();
			if (param_ptr != NULL)
			{
			    Expr *expr = param_ptr->GetExpr (EVO_Parameter::MEASURED);

			    EV_ASSERT1 (expr != NULL, "Cell pointer is NULL! (%s)", GetString ());
			    expr->RemoveAssignedBy (*this);
			}
		    }
		    break;
		  case ASSIGN_TO_EXPR:
		  case ASSIGN_TO_HIDDEN:
		    {
			rpn_list_local[ii].GetExprPtr()->RemoveAssignedBy (*this);
		    }
		    break;
		  case USER_FUNCTION:
		    {
			evm_MethodPtrRec *ptr = (evm_MethodPtrRec *) rpn_list_local[ii].GetMidPtr();
			EVO_UFMid *mid_ptr = (EVO_UFMid *) ptr->GetMidPtr().dref ();
			if (mid_ptr)
			    mid_ptr->RemoveClientExpression (non_const_this);
			delete ptr;
		    }
		    break;
		  case UTL_USER_FUNCTION:
		    {
                      UTL_FuncCallExec *funcExec = rpn_list_local[ii].GetUtlMidPtr();
                      if (funcExec) {
                        UTL_FuncDescriptor *funcDesc = 
                          (UTL_FuncDescriptor *)(funcExec->GetMid());
                        if (funcDesc)
                          funcDesc->RemoveClientExpression(non_const_this);
                        funcExec->Destruct();
                      }
		    }
		    break;
		  case STRING_REFERENCE:
		    rpn_list_local[ii].GetStrPtr().free();
		    break;
		  case ARRAY_REFERENCE:
		    rpn_list_local[ii].GetArrayId().Deallocate();
		    break;
                  case OUTPUT_REF:
                  {
                    Expr *outputExpr = rpn_list_local[ii].GetExprPtr();
                    if (outputExpr)
                      outputExpr->RemoveDependent(*this);
                    break;
                  }
                  case OBJECT_REF:
                  case TEST_NUMBER_REF:
                  {
                    Expr *objectExpr = rpn_list_local[ii].GetExprPtr();
                    if (objectExpr)
                      objectExpr->RemoveDependent(*this);
                    break;
                  }
		  default:
		    break;
		}	/* switch */
	}      /* if rpn_list_local != NULL */


	non_const_this->rpnList.free ();

};	       /* RpnDestroy */



/*-------------------------------------------
	ev_decode_shared_mem_ptr()
  -------------------------------------------*/
 /* This routine should be in the lex stuff - however, it can't be since it
    needs to use C++. Just decode the string version of a shared memory pointer
    into a shmptr object. */
void
ev_decode_shared_mem_ptr(token_type* tok)
{
    shmptr temp (tok->symbol);

    tok->shared_mem_ptr = temp;
};	       /* ev_decode_shared_mem_ptr() */


/*-------------------------------------------
        ev_decode_edge_timing_ptr()
  -------------------------------------------*/
 /* This routine is the same as the ev_decode_shared_mem_ptr() routine above
    except that the "etp" prefix is changed back to "shm" first. */
void
ev_decode_edge_timing_ptr(token_type* tok)
{
    char buff[64];
    strcpy (buff, "shm");
    strcat (&buff[3], &tok->symbol[3]);
    shmptr temp (buff);

    tok->shared_mem_ptr = temp;
};	       /* ev_decode_shared_mem_ptr() */








/*-------------------------------------------
        Expr::GetPinTerms()
  -------------------------------------------*/
static int
ProcessGetPinTermsError (char *error_buf, int error_length, const char *error_message)
{
    if (error_buf)
	tr_strncpy (error_buf, error_message, error_length);
    return 0;
};


int Expr::
GetPinTerms (int buffer[][3], int length, char *error_buf, int error_length)
{
    if (NeedsParse ())
	(void) GetValue (NATURAL_FORMAT);	/* Forces a parsing */
    if (NeedsParse ())	/* Re-parsing failed - generate a message and bail out */
	return ProcessGetPinTermsError (error_buf, error_length, "Won't parse (may be empty, or have unresolved references or syntax errors).");

    const char *input_string = GetString ();
    if (input_string == NULL || input_string[0] == '\0')
	return ProcessGetPinTermsError (error_buf, error_length, "Empty expression");

    RpnNode *rpn_list_local = rpnList.GetListPtr();
    if (rpn_list_local == NULL)
	return ProcessGetPinTermsError (error_buf, error_length, "Empty RPN (NULL expression).");

    int output_index = 0;

    /* Walk through the RPN list */
    for (int jj = 0; rpn_list_local[jj].GetTokenType() != END_OF_RPN; jj++)
    {
	switch (rpn_list_local[jj].GetTokenType())
	{
	  case NAME:
	  case NAME_NO_DOT:
	    {
		if (output_index >= length)
		    return output_index;
		Expr *expr_ptr = rpn_list_local[jj].GetExprPtr();
		if (expr_ptr == NULL)
		    return ProcessGetPinTermsError (error_buf, error_length, "Internal error (NULL parameter in RPN).");
		const char *expression_name = expr_ptr->GetName ();
		if (expression_name == NULL || expression_name[0] == '\0')
		    return ProcessGetPinTermsError (error_buf, error_length, "Internal error (reference to an un-named expression).");

                static EV_String nameStr(EV_SYMBOL_NAME_LEN);
                nameStr.copy(expression_name);
                nameStr.replace(nameStr.locate('.'), '\0');
                const char *expr_name_buffer = nameStr.getString();
                
		BaseSymbol *base_symbol_ptr = TR_FindSymbol (nameStr.getString());
		if (base_symbol_ptr == NULL)
		{
		    EV_String msg;
		    msg.sprintf("Reference to another object (%s) which does not exist.", expr_name_buffer);

		    return ProcessGetPinTermsError (error_buf, error_length, msg.getString());
		}

		ev_type reference_type = base_symbol_ptr->GetType ();
		if ((reference_type != EV_PIN_GROUP) && (reference_type != EV_PIN))
		{
		    EV_String msg;
		    msg.sprintf("Reference to %s is a %s object (not a Pin or PinGroup object).", EV_NS(base_symbol_ptr->GetFullName ()), EV_NS(ev_GetTypeStr (reference_type)));
		    return ProcessGetPinTermsError (error_buf, error_length, msg.getString());
		}


		/* passes all criteria - put it in the output buffer. */
		const char *pin_in_input = strstr (input_string, expr_name_buffer);
		if (pin_in_input == NULL)
		{
		    EV_String msg;
		    msg.sprintf("Internal error (string %s is in the RPN, but not in the input string)", expr_name_buffer);
		    return ProcessGetPinTermsError (error_buf, error_length, msg.getString());
		}

		buffer[output_index][0] = (pin_in_input - input_string);	/* calculate its offset
										   into the input_string */
		buffer[output_index][1] = strlen (expr_name_buffer);
		buffer[output_index][2] = 1;	/* May be changed by case
						   PIN_DIFFERENCE */

		output_index++;
	    }
	    break;
	  case PIN_UNION:
	  case PIN_UNION_EQUALS:
	    break;
	  case PIN_DIFFERENCE:
	  case PIN_DIFFERENCE_EQUALS:
	    buffer[output_index - 1][2] = -1;
	    break;
	  default:
	    return ProcessGetPinTermsError (error_buf, error_length, "Expression too complex (may contain only +/- or Pins and PinGroups)");
	}      /* switch */
    }	       /* for */
    return output_index;
};	       /* Expr::GetPinTerms() */



/*-------------------------------------------
        Expr::DoValuePromotion()
  -------------------------------------------*/
bool Expr::DoValuePromotion(const ExprType &expected_type, const ExprType &parse_type)
{
  bool promotable = false;

  // we promote values into arrays, and arrays into higher dimension arrays
  // so this only applies to array result types
  const ExprType *expDataType = expected_type.GetIndirectType();
  if (expected_type.GetType() == EXPR_ARRAY  &&  expDataType != NULL) {

    int numParseDim = 0;
    int numExpDim = expected_type.GetNumArrayDimensions();
    if (parse_type.GetType() == EXPR_ARRAY) {
      numParseDim = parse_type.GetNumArrayDimensions();
      const ExprType *parseDataType = parse_type.GetIndirectType();
      promotable = (parseDataType != NULL  && *parseDataType == *expDataType  &&
                    numParseDim < numExpDim);
                    
    }
    else if (parse_type.HasIntegerData() || parse_type.HasFloatData()) {
      promotable = (parse_type == *expDataType);
    }

    // I could make this faster by adding the needed RpnNodes manually but I expect
    // there will only be a handful of these in any given program so doing a double
    // parse should not be an issue.
    if (promotable) {
      const char *arrStr = "Array";
      const char *intArrStr = "IntArray";

      // We only need IntArray if we are creating an array of EXPR_INTEGER.
      // For all of the other types, the Array function will use the parse_type
      // correctly to set the resuling array type.
      // If we are creating a larger dimensioned array from an array, then we use
      // Array for all data types.
      if (parse_type.GetType() != EXPR_ARRAY  &&  expDataType->GetType() == EXPR_INTEGER)
        arrStr = intArrStr;

      EV_String exprStr(arrStr);
      exprStr += "(";
      for (int numArrs = 0; numArrs < (numExpDim - numParseDim - 1); numArrs++) {
        exprStr += arrStr;
        exprStr += "(";
      }
      exprStr += (char*)input_str;
      for (int numP = 0; numP < (numExpDim - numParseDim); numP++) {
        exprStr += ")";
      }
      
      // Copy in the parse type - do this here before the temporary array expr below
      // is parsed because its parse will overwrite parse_type
      // If the promotion fails, this is deleted.
      if (parseType.IsNull())
        parseType = new(BASE_SHARED_SHMINFO) ExprType();
      ExprType *pType = parseType.dref();
      *pType = parse_type;

       // Make a new expression with the Array function call in it and then consume
      // its rpn list. Also, in the parse function, when it sees that we have done
      // value promotion, it does not do the result_type updates, part of which
      // include updates to the type for ANY_REAL, e.g. if V changed to A, the
      // result_type needs updating. So we need to setup the result type in this new
      // expr and let its parse update that and then consume that here as well.
      Expr newExpr;
      if (IsStatusFlagSet(FIXED_TYPE)) 
        newExpr.FixType(expected_type);
      boolean changeStatus = newExpr.Change(exprStr.getString());
      if (changeStatus == TRUE) {
        // The new RPN list most likely has a different size than the orignal
        // Consume returns its new size so assign that to eval_stack_size which is
        // used in Evaluate to size its eval stack. Note that Consume returns the
        // size of the rpnList but the stack size is in bytes
        eval_stack_size = rpnList.Consume(newExpr.rpnList) * sizeof(ExprValueType);

        if (!result_type.Identical (newExpr.result_type)) {
          result_type = newExpr.result_type;

          // this is the other code in that part of parse that will not get executed 
          // when we have done value promotion
          MarkDependents (ExprStatusType (NEEDS_PARSE | NEEDS_EVAL));
          MarkAssignedBy (NEEDS_PARSE);
        }
      }
      else
        // the use of the array against the fixed type failed so this is not promotable
        promotable = false;
    }
  }

  if (!promotable && !parseType.IsNull()) {
    ExprType *pType = parseType.dref();
    delete pType;
    parseType.SetNull();
  }

  return promotable;
}
