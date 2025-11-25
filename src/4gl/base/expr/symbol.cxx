
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: symbol.cxx - Symbol table methods for the expression class.

	Created: Don Organ - May 30, 1989

	Purpose: Simple symbol table implementation to be used during the
	development of the expr class. This is likely to be modified as we
	implement more capabilities to reference other expressions.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <expr_util.hxx>
#include <rpn_list.hxx>
#include "EVO_SpecCompat.hxx"
#include "ZipperTable.hxx"
#include "symtab.hxx"
#include "expr.hxx"
#include "array_typedefs.hxx"
#include <Lookup.hxx>

extern int ev_i_am_object_mgr;
/*-------------------------------------------
	tr_JammedValueLookup()
  -------------------------------------------*/

inline ExprPersistanceType
MIN_PERSIST (ExprPersistanceType v1, ExprPersistanceType v2)
{
    return (v1 <= v2 ? v1 : v2);
}

void
tr_JammedValueLookup (Expr * tr_this_ptr, token_type *ptr)
{
    tr_assert (tr_this_ptr != NULL);
    tr_assert (ptr != NULL);

    if (!tr_this_ptr->IsStatusFlagSet (OUTPUT_EXPR))
        exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, ptr, "EXPR_NOT_OUTPUT_EXPR");

    /* put the type in the token structure */
    ptr->TypePtr = tr_this_ptr->GetJamType ();
    if (ptr->TypePtr.HasTheAnyRealType())
        ev_jammed_value_with_any_real = 1;
}

/*-------------------------------------------
    parse_expression_name()
  -------------------------------------------*/
static void
parse_expression_name (const char *expression_name, char *&parameter, char *&category, char *&subcategory, char *&fourth_field, char *&fifth_field, char *&sixth_field)
{
    /* First break the symbol into its parameter name, category and
       subcategory. Syntax is Parameter[.[Category][.SubCategory]] (i.e.
       Parameter or Parameter.Category or Parameter.Category.Subcategory or
       Parameter..Subcategory) The square brackets here represent optional
       field. */

    if (expression_name != NULL)
    {
        static EV_String strbuff(EV_SYMBOL_NAME_LEN);
        strbuff.copy(expression_name);

        // I know I shouldn't do this, i.e. allow the code below to modify the
        // char* that EV_String owns - but it's my best option.
        char* buffer = (char*)strbuff.getString();

#ifdef NEVER
        /* This strtok should work, but it doesn't for a parm..subcat case.
           This may be a bug in our library's version of strtok. */
        /* NOTE: This has not been updated for the optional fourth field. */
        char* l;
        parameter = strtok_r (buffer, ".", &l);
        category = strtok_r (NULL, ".", &l);
        subcategory = strtok_r (NULL, ".", &l);
#else /* Brute force it */
        int str_size = strlen (buffer);
        int ii = 0;
        parameter = &buffer[ii];

        for (; buffer[ii]; ii++)
            if (buffer[ii] == '.')
            {
                buffer[ii] = '\0';
                break;
            }
        category = (ii >= str_size) ? NULL : &buffer[++ii];

        for (; buffer[ii]; ii++)
            if (buffer[ii] == '.')
            {
                buffer[ii] = '\0';
                break;
            }
        subcategory = (ii >= str_size) ? NULL : &buffer[++ii];

        for (; buffer[ii]; ii++)
            if (buffer[ii] == '.')
            {
                buffer[ii] = '\0';
                break;
            }
	fourth_field = (ii >= str_size) ? NULL : &buffer[++ii];

	for (; buffer[ii]; ii++)
	    if (buffer[ii] == '.')
	    {
		buffer[ii] = '\0';
		break;
	    }
	fifth_field = (ii >= str_size) ? NULL : &buffer[++ii];

	for (; buffer[ii]; ii++)
	    if (buffer[ii] == '.')
	    {
		buffer[ii] = '\0';
		break;
	    }

        /* sixth field is used only in expressions regarding timing
           statements. */
        sixth_field = (ii >= str_size) ? NULL : &buffer[++ii];

        if ((category != NULL) && (category[0] == '\0'))
            category = NULL;
        if ((subcategory != NULL) && (subcategory[0] == '\0'))
            subcategory = NULL;
        if ((fourth_field != NULL) && (fourth_field[0] == '\0'))
            fourth_field = NULL;
        if ((fifth_field != NULL) && (fifth_field[0] == '\0'))
            fifth_field = NULL;
        if ((sixth_field != NULL) && (sixth_field[0] == '\0'))
            sixth_field = NULL;
#endif
    }
};  /* parse_expression_name() */

/*-------------------------------------------
    ExprLookup()
  -------------------------------------------*/
Expr *Expr::
ExprLookup (const char *expression_name, const Expr *)
{
    Expr *result_ptr = NULL;

    char *parameter = NULL;
    char *category = NULL;
    char *subcategory = NULL;
    char *fourth_field = NULL;
    char *fifth_field = NULL;
    char *sixth_field = NULL;
    parse_expression_name (expression_name, parameter, category, subcategory, fourth_field, fifth_field, sixth_field);

    /* Do the lookup - call a method of the parameter class. */
    result_ptr = Lookup (parameter, category, subcategory, fourth_field, fifth_field, sixth_field).dref ();
    return result_ptr;
};  /* Expr::ExprLookup() */



/*-------------------------------------------
	tr_SetDependentAndParseFlags

	A helper function used by both
	tr_ArrayLookup and tr_SymbolLookup
  -------------------------------------------*/

void tr_SetDependentAndParseFlags(Expr *thisExpr, Expr *parentExpr,
				     boolean add_as_dependent)
{
  extern boolean tr_volatile_flag;
  extern boolean tr_multivalue_flag;
  extern boolean tr_variant_flag;
  extern boolean tr_persist_flag;

  extern ExprPersistanceType tr_persist_level;
    
  if (add_as_dependent)
    parentExpr->AddDependent(*thisExpr); 

  if (parentExpr->IsStatusFlagSet(VOLATILE_EXPR))
    tr_volatile_flag = TRUE;
  
  if (parentExpr->IsStatusFlagSet(RUN_TIME_VARIANT))
    tr_variant_flag = TRUE;
  
  if (parentExpr->IsStatusFlagSet(MULTI_VALUED))
    tr_multivalue_flag = TRUE;
  
  if (parentExpr->IsStatusFlagSet(LIMITED_PERSISTANCE)) {
    tr_persist_flag = TRUE;
    tr_persist_level = MIN_PERSIST (tr_persist_level, parentExpr->GetPersistance ());
  }
}

/*-------------------------------------------
	tr_ArrayModifierLookup

	A helper function used by both
	tr_ArrayLookup and tr_SymbolLookup
  -------------------------------------------*/
enum TR_ARRAY_MODIFIER { TR_ARRAY_SIZE, TR_ARRAY_INDEX_VALUES, TR_ARRAY_ANY_MODIFIER };
Expr *tr_ArrayModifierLookup(Expr *thisExpr, token_type *ptr, TR_ARRAY_MODIFIER &modifier)
{   Expr *ee = NULL;

    // find the last dot
    char *lastDot = (char *)strrchr(ptr->symbol,'.');
    int lenBeforeLastDot = lastDot - ptr->symbol;
    boolean haveSize = FALSE, haveIndexValues = FALSE;
      
    if (lastDot != 0) {
	if ((modifier == TR_ARRAY_SIZE  ||  modifier == TR_ARRAY_ANY_MODIFIER) &&
            strcmp(lastDot, ".Size") == 0) {
            haveSize = TRUE;
            modifier = TR_ARRAY_SIZE;
        }
	else if ((modifier==TR_ARRAY_INDEX_VALUES || modifier==TR_ARRAY_ANY_MODIFIER) &&
                 strcmp(lastDot, ".IndexValues") == 0) {
            haveIndexValues = TRUE;
            modifier = TR_ARRAY_INDEX_VALUES;
        }
    }

    if (haveSize || haveIndexValues) {
	// Symbol ends with an array modifier - retry lookup on the beginning part
	char *start = new char[lenBeforeLastDot + 1];
	strncpy(start, ptr->symbol, lenBeforeLastDot);
	start[lenBeforeLastDot] = '\0';
	ee = BaseSymbol::ExprLookup (start, (Expr *) thisExpr, true);
        if (ee != NULL  &&  ee->GetFundementalType() != EXPR_ARRAY)
            ee = NULL;
	delete[] start;
    }
    
    // remove ".Size" or ".IndexValues" from the symbol name
    if (ee)
        *lastDot = '\0';

    return ee;
}


/*--------------------------------------------------------
	tr_SetSubArrayType

	A helper function used by tr_ProcessArrayIndex
  --------------------------------------------------------*/
void tr_SetSubArrayType(ExprType &newArrayType, ExprType &oldArrayType, 
			token_type *index_ptr, int dimensions, int haveSubrange)
{
  // First set the new type to be an EXPR_ARRAY - after this we have a SCALAR[INTEGER]
  newArrayType.SetType(EXPR_ARRAY);

  // Now set the data type to be the same as the original. The assignment of the
  // data type to a local ExprType is important because the assignment will not copy 
  // in the index types which is what we want at this point.
  const ExprType *dataTypePtr = oldArrayType.GetIndirectType();
  EV_ASSERT0(dataTypePtr != NULL,
	     "tr_SetSubArrayType has unexpected NULL array data type!!")
  ExprType dataType = *dataTypePtr;
  newArrayType.SetIndirectType(dataType);

  // If we have subranges, then we need to traverse the index_ptr list twice, 
  // the first time to figure out how many new dimensions we need.
  int numOldDimensions = oldArrayType.GetNumArrayDimensions();
  int numNewDimensions = numOldDimensions - dimensions;
  if (haveSubrange) {
    // We also need a dimension for any subrange where min!=max. Note however
    // that we will only be able to eliminate the cases where min == max
    // for constant or named subranges with the same name.
    for (token_type *next_index = index_ptr; next_index != NULL;
	 next_index = next_index->brother) {
      token_type *min = next_index->lson;
      token_type *max = next_index->rson;
      if (min->token == F_CONST  &&  max->token == F_CONST) {
	if (min->value != max->value) 
	  numNewDimensions++;
      }
      else if (!(min->expr_ptr).IsNull() &&  !(max->expr_ptr).IsNull()) {
	if (min->expr_ptr != max->expr_ptr)
	  numNewDimensions++;
      }
      else
	numNewDimensions++;
    }
  }
  newArrayType.SetNumArrayDimensions(numNewDimensions);

  int newDim = 0;
  token_type *next_index = index_ptr;
  for (int oldDim = 0; oldDim < numOldDimensions; oldDim++) {
    int setType = FALSE;
    if (haveSubrange  &&  next_index) {
      // Make the same min/max comparison as above
      token_type *min = next_index->lson;
      token_type *max = next_index->rson;
      if (min->token == F_CONST  &&  max->token == F_CONST) {
	if (min->value != max->value) 
	  setType = TRUE;
      }
      else if (!(min->expr_ptr).IsNull() && !(max->expr_ptr).IsNull()) {
	if (min->expr_ptr != max->expr_ptr)
	  setType = TRUE;
      }
      else
	setType = TRUE;
    }
    else if (oldDim >= dimensions)
      setType = TRUE;
	
    if (setType) {
      const ExprType *indexType = oldArrayType.GetArrayIndexType(oldDim);
      EV_ASSERT1(indexType != NULL,
		 "tr_SetSubArrayType has NULL index type for dimension %d!",
		 oldDim);
      newArrayType.SetArrayIndexType(*indexType, newDim++);
    }
    
    if (next_index != NULL)
      next_index = next_index->brother;
  }
  
}



/*-----------------------------------------------
	tr_ProcessArrayIndex

	A helper function used by tr_ArrayLookup
  -----------------------------------------------*/
//boolean tr_ProcessArrayIndex(Expr *arr_expr, token_type *ptr, token_type *&index_ptr)
boolean tr_ProcessArrayIndex(token_type *top_token)
{
  boolean status = TRUE;

  //ptr->expr_ptr = shmptr(arr_expr);

  token_type *array_ptr = top_token->rson;
  token_type *&index_ptr = top_token->lson;

  ExprType &arrayType = array_ptr->TypePtr;

  
  // iterate all the index expressions, check for proper type, finish token setups
  int dimensions = 0;
  int haveSubrange = FALSE;
  int haveSimpleIndex = FALSE;
  token_type *last_index = NULL;
  for (token_type **next_index_ptr = &index_ptr; *next_index_ptr != NULL;
       next_index_ptr = &((*next_index_ptr)->brother), dimensions++) {

    token_type *next_index = *next_index_ptr;
    if (next_index->token == DOT_DOT) {
      haveSubrange = TRUE;
      token_type *lson = next_index->lson;
      token_type *rson = next_index->rson;
      if (lson == NULL  || !lson->TypePtr.IsScalar()) {
	status = FALSE;
	if (!tr_undefined_symbol)
	  exprInvalidRangeType(__FILE__, __LINE__, ERR_EVERROR, lson != NULL ? lson : next_index);
      }
      else if (rson == NULL  || !rson->TypePtr.IsScalar()) {
	status = FALSE;
	if (!tr_undefined_symbol)
	  exprInvalidRangeType(__FILE__, __LINE__, ERR_EVERROR, rson != NULL ? rson : next_index);
      }
    }
    else {
      haveSimpleIndex = TRUE;
      if (!next_index->TypePtr.IsScalar()) {
	// If the index is not a scalar, then make sure the index types match.
	const ExprType *arrIndex = arrayType.GetArrayIndexType(dimensions);
	if (arrIndex == NULL) {
	  status = FALSE;
          exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, next_index, "EXPR_ARRAY_DIMENSION_NOT DEFINED", dimensions+1);
	}
	else if (!arrIndex->Identical(next_index->TypePtr)) {
	  status = FALSE;
	  if (!tr_undefined_symbol)
	    exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, next_index, "EXPR_ARRAY_INDEX_TYPE_MISMATCH", 
			     EV_NS(arrIndex->PrintType()),
			     EV_NS(next_index->TypePtr.PrintType()));
	}
	else {

	  // Make the ARRAY_INDEX_BY_VALUE token, and make it this one's parent
	  token_type *index_val = ev_allocate_parse_block(next_index->lexTkn, next_index->symbol, strlen(next_index->symbol),
							  ARRAY_INDEX_BY_VALUE, next_index);
	  //	  index_val->expr_ptr = ExprPtr(arr_expr);

	  // Allocate a token for the current expression/array
	  token_type *index_arr = ev_allocate_parse_block(next_index->lexTkn, array_ptr->symbol, strlen(next_index->symbol),
							  array_ptr->token, next_index );
	  index_arr->parameter_ptr = array_ptr->parameter_ptr;
	  index_arr->expr_ptr = array_ptr->expr_ptr;
	  index_arr->TypePtr = array_ptr->TypePtr;
	  
	  // Allocate a token for the current dimension
	  token_type *index_dim = ev_allocate_parse_block(next_index->lexTkn, "dimension", 9,
							  F_CONST, next_index );
	  index_dim->value = dimensions;

	  // Make the array be the second thing popped (first is value)
	  index_arr->lson = index_dim;

	  // Make the current dimention be the third thing popped
	  index_val->lson = index_arr;

	  // Then glom on the next index
	  index_val->rson = next_index;

	  *next_index_ptr = index_val;
	}
      }
    }

    // save pointer to last index 
    last_index = *next_index_ptr;
  }

  // Make sure the number of dimensions parsed doesn't exceed array's.
  int numArrayDim = arrayType.GetNumArrayDimensions();
  if (dimensions <= 0 || dimensions > numArrayDim) {
    status = FALSE;
    if (!tr_undefined_symbol) 
      exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, last_index, "EXPR_ARRAY_DIMENSION_MISMATCH", numArrayDim, dimensions); 
  }

  if (status) {

    if (haveSimpleIndex && haveSubrange) {
      // if we have both, then make all the simple ones look like subranges...
      for (token_type **next_index_ptr1 = &index_ptr; *next_index_ptr1 != NULL;
	   next_index_ptr1 = &((*next_index_ptr1)->brother)) {
	token_type *next_index = *next_index_ptr1;
	if (next_index->token != DOT_DOT) {
	  token_type *new_dots = ev_allocate_parse_block(next_index->lexTkn, "..", 2, DOT_DOT, next_index);
	  new_dots->lson = next_index;
	  new_dots->rson = next_index;
	  new_dots->brother = next_index->brother;
	  next_index->brother = NULL;
	  *next_index_ptr1 = new_dots;
	}
	// save pointer to last index - we could be changing it
	last_index = *next_index_ptr1;
      }
    }

    if (haveSubrange) {
      top_token->token = ARRAY_SUBRANGE;
      if (!haveSimpleIndex  &&  dimensions == numArrayDim)
	// standard subrange - type is same as array's
	top_token->TypePtr = arrayType;
      else
	// then this will produce an array with fewer dimension than the original
	tr_SetSubArrayType(top_token->TypePtr, arrayType, index_ptr, 
			   dimensions, haveSubrange);
    }
    else if (dimensions == numArrayDim) {
      top_token->token = ARRAY_AT_INDEX;
      // The type will be the data type of the original array
        
      const ExprType *arrType = arrayType.GetIndirectType();
      EV_ASSERT0(arrType != NULL,
		 "tr_ProcessArrayIndex has EXPR_ARRAY with NULL data type!");
      top_token->TypePtr = *arrType;
    }
    else {
      // then this will produce an array with fewer dimension than the original
      top_token->token = ARRAY_SUBARRAY;
      tr_SetSubArrayType(top_token->TypePtr, arrayType, index_ptr, dimensions, 
			 haveSubrange);
    }
    
    // Make a new token to hold the number of dimensions specified and
    // add it to the end of the index list - that will make it the last pushed 
    // from the rpn list and hence the first popped which is what we need.
    token_type *num_dim = ev_allocate_parse_block(top_token->lexTkn, "dimensions", 10, F_CONST, top_token );
    num_dim->TypePtr.SetType(EXPR_INTEGER);
    num_dim->value = dimensions;
    last_index->brother = num_dim;

  }

  return status;
}

boolean tr_ProcessArrayIndexValues(Expr *arr_expr, token_type *ptr, 
				   token_type *&array_index_ptr, int dim1,
				   token_type *&values_index_ptr, int dim2)
{
  boolean status = TRUE;

  ptr->expr_ptr = ExprPtr(arr_expr);

  // Default is index values at dimension 0 if not specified
  const char* lexTkn;
  int dimension = 0;
  ptr->token = ARRAY_INDEX_VALUES;

  if (array_index_ptr) {
    // An expression of the form  array[index_1]...[index_n].IndexValues
    // is used to specify which dimension's IndexValues are requested.
    // If none are specified then returns IndexValues of dim 0, to get 
    // IndexValues for last dimension, specify numDimensions-1
    if (dim1 > (arr_expr->GetExprType().GetNumArrayDimensions() - 1)) {
      if (!tr_undefined_symbol) 
        exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, array_index_ptr, "EXPR_ARRAY_DIMENSION_MISMATCH",
			 arr_expr->GetExprType().GetNumArrayDimensions() - 1, dim1);
      status = FALSE;
    }
    else
      // It doesn't matter what values are specified for the indices, it just matters
      // how many indices are specified - there could even be subranges, which would
      // be meaningless, but we just don't care...
      dimension = dim1;
  }

  token_type *subrange = NULL;
  if (values_index_ptr) {
    // Here we are also indexing into the IndexValues array - can be a single
    // index or a subrange. But must be only a single set of brackets, i.e. an
    // array of index values is by definition a one-dimensional array.
    if (dim2 != 1) {
      if (!tr_undefined_symbol) 
	exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, values_index_ptr, "EXPR_ARRAY_DIMENSION_MISMATCH", 1, dim2); 
      status = FALSE;
    }
    else if (values_index_ptr->TypePtr.IsScalar())
      ptr->token = ARRAY_INDEX_VALUE;
    else if (values_index_ptr->token == DOT_DOT) {
      // then a subrange of the index values has been requested, so we make the 
      // index values array and then perform the subrange operation on that
      token_type* lson = values_index_ptr->lson;
      token_type* rson = values_index_ptr->rson;
      if (lson == NULL  || !lson->TypePtr.IsScalar()) {
	status = FALSE;
        if (!tr_undefined_symbol) 
	  exprInvalidRangeType(__FILE__, __LINE__, ERR_EVERROR, lson ? lson : values_index_ptr);  
      }
      else if (rson == NULL  || !rson->TypePtr.IsScalar()) {
	status = FALSE;
        if (!tr_undefined_symbol) 
	  exprInvalidRangeType(__FILE__, __LINE__, ERR_EVERROR, rson ? rson : values_index_ptr);
      }
      else {
	subrange = ev_allocate_parse_block(values_index_ptr->lexTkn, "index_subrange", 14, ARRAY_INDEX_SUBRANGE, values_index_ptr );
	ptr->brother = subrange;
      }
    }
    else {
      if (!tr_undefined_symbol)
        exprRunTimeError(__FILE__, __LINE__, ERR_EVERROR, values_index_ptr, "EXPR_ARRAY_INDEX_TYPE_MISMATCH", 
                         EV_NS(ExprType(EXPR_INTEGER).PrintType()), 
                         EV_NS(values_index_ptr->TypePtr.PrintType())
                         );
      status = FALSE;
    }
  }

  if (status) {
    // set the ExprType based on the type of the index for the dimension specified
    const ExprType *arrIndexType = arr_expr->GetExprType().GetArrayIndexType(dimension);
    EV_ASSERT0(arrIndexType != NULL, 
	       "tr_ProcessArrayIndexValues has EXPR_ARRAY with NULL index type!");
    if (ptr->token == ARRAY_INDEX_VALUE)
      ptr->TypePtr = *arrIndexType;
    else {
      ptr->TypePtr.SetIndirectType(*arrIndexType);
      ptr->TypePtr.SetArrayIndexType(ExprType(EXPR_INTEGER));
      // if this is a subrange of the index values then its type is the same
      if (subrange)
	subrange->TypePtr = ptr->TypePtr;
    }

    // Make a new token to specify which dimension of index values is being requested
    lexTkn = array_index_ptr ? array_index_ptr->lexTkn : ptr ? ptr->lexTkn : 0;
    token_type *dim = ev_allocate_parse_block(lexTkn, "dimension", 9, F_CONST, ptr);
    dim->TypePtr.SetType(EXPR_INTEGER);
    dim->value = dimension;

    ptr->rson = dim;
  }

  return status;
}

// New for LTXun19490
boolean tr_ProcessArrayIndices(Expr * this_ptr, token_type *top_token,
			       int num_dimensions)
{
  boolean status = TRUE;

  int array_op = top_token->token;
  
  token_type *array_token = NULL;

  if (array_op == ARRAY_AT_INDEX) {
    array_token = top_token->rson;
    
    status = tr_ProcessArrayIndex(top_token);
  }
  else if (array_op == ARRAY_INDEX_VALUES) {
    array_token = top_token;
    
    Expr *array_expr = top_token->expr_ptr.dref();
    token_type *index_token = top_token->lson;
    
    token_type *dummyToken = NULL;
    status = tr_ProcessArrayIndexValues(array_expr, array_token, dummyToken, 0, 
					index_token, num_dimensions);
  }
  
  if (!status) {
    array_token->expr_ptr.SetNull();
    array_token->TypePtr.SetType (EXPR_NONE);
    top_token->TypePtr.SetType (EXPR_NONE);
  }
  else if (array_token && !array_token->expr_ptr.IsNull()) {
    // If the array was named (as opposed to being a #) then its expression pointer
    // will be set to the expression which corresponds to that name and the 
    // "this" expression is a dependent of that one.
    // TODO: investigate how to set up dependents for the # case???
    tr_SetDependentAndParseFlags(this_ptr, array_token->expr_ptr.dref(), TRUE);
  }

  return status;
}


/*-------------------------------------------
	tr_ArrayLookup()
  -------------------------------------------*/
token_type* tr_ArrayLookup (Expr * this_ptr, token_type *name_token,
			    token_type *index_token, int num_dimensions)
{
  boolean status = FALSE;
  token_type *result_token = NULL;
  int new_token = 0;
  const char* unexpectedType = NULL;
  
  // First see if the standard lookup gives us an EXPR_ARRAY expression.
  // If it does then use it.
  Expr *ee = BaseSymbol::ExprLookup (name_token->symbol, (Expr *) this_ptr, true);
  if (ee) {
    if (ee->GetFundementalType() == EXPR_ARRAY) {

      // WAS...status = tr_ProcessArrayIndex(ee, name_token, index_ptr);

      // New for  LTXun19490 (use to process array indices here)
      // We make a new token below and use ARRAY_AT_INDEX for the token type for
      // now. Note however that subsequent index processing might change this.
      status = TRUE;
      new_token = ARRAY_AT_INDEX;
    }
    else {
      unexpectedType = ee->GetType();
      ee = NULL;
    }
  }

  // Didn't find an EXPR_ARRAY -- look for an array of expressions.
  ev_ArrayOfExpr *array = NULL;
  if (ee == NULL)
    array = BaseSymbol::ExprArrayLookup(name_token->symbol, (Expr *)this_ptr);
  if (array) {
    if (num_dimensions != 1)
      // Only one dimension is allowed for an array of expressions, so if there's
      // more than that, then null out "array" so we issue the undefined symbol error.
      array = NULL;
    else {
      status = TRUE;
      name_token->array_ptr = *array;
      name_token->token = ARRAY_OF_EXPR;
      name_token->TypePtr = array->GetType();
      name_token->lson = index_token;
      
      if (name_token->TypePtr.HasTheAnyRealType())
	tr_ref_expr_any_real = 1;

      /* HELP (DVO 10/13/92) How to handle dependencies??? */
    }
  }

  // Didn't find either an EXPR_ARRAY or an array of expressions, so see
  // if we have an EXPR_ARRAY with the .IndexValues modifier
  token_type *dummyToken = NULL;
  if (ee == NULL  &&  array == NULL) {
    TR_ARRAY_MODIFIER modifier = TR_ARRAY_INDEX_VALUES;
    ee = tr_ArrayModifierLookup(this_ptr, name_token, modifier);
    if (ee) {
      // WAS...
      //status = tr_ProcessArrayIndexValues(ee, ptr, dummyToken, 0, 
      //index_ptr, num_dimensions);

      // New for  LTXun19490 (use to process array indices here)
      status = TRUE;
      new_token = ARRAY_INDEX_VALUES;
    }
  }

  if (ee == NULL  &&  array == NULL) {
    if (unexpectedType == NULL) {
      tr_undefined_symbol = 1;
      exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, name_token, "EXPR_NO_SYMBOL", name_token->symbol);
    }
    else
      exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, name_token, "EXPR_WRONG_PARSE_TYPE", "ARRAY", EV_NS(unexpectedType));
  }

  if (!status) {
    name_token->array_ptr.SetNull();
    name_token->expr_ptr.SetNull();
    name_token->TypePtr.SetType (EXPR_NONE);
  }
  else if (ee) {
    // WAS... want to wait on this until after index check
    // Add this expression as a dependent of the expression returned
    // from Lookup() and update the global flags set by the parser.
    //tr_SetDependentAndParseFlags(this_ptr, ee, TRUE);

    // New for  LTXun19490
    // Set the type and expression pointer in the NAME token
    name_token->TypePtr = ee->GetExprType();
    name_token->expr_ptr = ExprPtr(ee);

    if (new_token == ARRAY_AT_INDEX) {
      // Allocate a token for the result with the same "symbol" as the array name.
      // The array name or # is the right son and produces the array id at eval time.
      result_token = ev_allocate_parse_block(name_token->lexTkn, name_token->symbol, strlen(name_token->symbol), new_token);
      result_token->rson = name_token;
    }
    else  { // new_token == ARRAY_INDEX_VALUES
      // I am doubtful that anyone actually uses ".IndexValues" so 
      // I am not going to support it with # unless someone asks for it
      result_token = name_token;
      result_token->token = ARRAY_INDEX_VALUES;
    }
    
    // The left son is the index values for both of the above cases
    result_token->lson = index_token;
  }
  return result_token;
}



    // extract the min and max index from the string whose format
    // should be "min..max", min and max should be non-negative integers
    // we should be guaranteed to have at least one digit before and after
    // the ".." but make sure

boolean tr_MakeSimpleArrayRangeTokens(token_type* range_token)
{
    if (!range_token || !range_token->symbol) return FALSE;

    const char * str = range_token->symbol;
    char * end = NULL;
    // Initialized to NULL
    char minStr[128] {}, maxStr[128] {};
    ptrdiff_t minLen = 0, maxLen = 0;

    signed int minVal = std::strtol(str, &end, 10);
    minLen = end - str;
    // If we parsed too large of a value
    // or the value string is too long
    // or if the value is negative
    // or we didn't parse a number
    // or we don't see any more data, fail

    if (str == end || !*end || minLen > 64)
    {
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_RANGE", str);
        return FALSE;
    }

    if (errno == ERANGE)
    {
        memcpy(&minStr, str, end - str);
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", minStr);
        return FALSE;
    }

    if (minVal < 0)
    {
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", minVal);
        return FALSE;
    }

    // Copy the string
    memcpy(&minStr, str, end - str);

    // Verify we have '..' between the values
    for(size_t it = 0; it < 2; ++it, ++end)
    {
        if (*end != '.')
        {
            Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_RANGE", str);
            return FALSE;
        }
    }

    str = end;
    signed int maxVal = std::strtol(str, &end, 10);
    maxLen = end - str;
    
    // Like above, but if there is still more data, fail
    if (str == end || *end || maxLen > 64)
    {
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_RANGE", str);
        return FALSE;
    }

    if (errno == ERANGE)
    {
        memcpy(&maxStr, str, end - str);
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", maxStr);
        return FALSE;
    }

    if (minVal < 0)
    {
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", minVal);
        return FALSE;
    } 

    // Copy the string
    memcpy(&maxStr, str, end - str);

    if (minStr[0] && maxStr[0]) {
        token_type* min_index = ev_allocate_parse_block(range_token->lexTkn, minStr, minLen, F_CONST, range_token);
        min_index->TypePtr.SetType(EXPR_INTEGER);
        min_index->value = minVal;

        token_type* max_index = ev_allocate_parse_block(range_token->lexTkn, maxStr, maxLen, F_CONST, range_token);
        max_index->TypePtr.SetType(EXPR_INTEGER);
        max_index->value = maxVal;

        range_token->token = DOT_DOT;
        range_token->lson = min_index;
        range_token->rson = max_index;

        return TRUE;
    }
    
    return FALSE;
}


/*-------------------------------------------
	tr_SymbolLookup()
  -------------------------------------------*/
boolean
tr_SymbolLookup (Expr * this_ptr, token_type *ptr, boolean add_as_dependent)
 /* Although this is a function instead of a C++ method, the C++ this pointer
    is needed during symbol table lookup. this_ptr provides the value. Must be
    implemented as a function instead of a method, so that it may be called
    from Lex and Yacc. */
{
    boolean status = TRUE;
    
    Expr *ee = BaseSymbol::ExprLookup (ptr->symbol, (Expr *) this_ptr, true);
    
    if (ee != NULL)   /* symbol has been found. */
    {  
        /* put the type in the token structure */
        ptr->TypePtr = (ee->GetExprType ());

        if (ee->GetExprType().HasTheAnyRealType())
            tr_ref_expr_any_real = 1;

    }
    else
    {  /* See if this an array modifier:  .Size or .IndexValues */
      TR_ARRAY_MODIFIER modifier = TR_ARRAY_ANY_MODIFIER;
      ee = tr_ArrayModifierLookup(this_ptr, ptr, modifier);
      if (ee != NULL) {
	// Found an array with a modifier - so finish token setup
	if (modifier == TR_ARRAY_SIZE) {
	  ptr->token = ARRAY_SIZE;
	  ptr->TypePtr.SetType(EXPR_INTEGER);
	}
	else if (modifier == TR_ARRAY_INDEX_VALUES) {
	  token_type *dummyToken = NULL;
	  status = tr_ProcessArrayIndexValues(ee, ptr, dummyToken, 0, dummyToken, 0);
	}
        else {
          // shouldn't happen...
            EV_ASSERT1(FALSE, "tr_SymbolLookup got unexpected TR_ARRAY_MODIFIER %d!",
                       modifier);
            ee = NULL;
        }
      }
    }
    
    if (ee != NULL)
    {
        // Finish setup and add this expression as a dependent of the expression
        // returned from Lookup() and update the global flags set by the parser.
        ptr->expr_ptr = ExprPtr(ee);
	tr_SetDependentAndParseFlags(this_ptr, ee, add_as_dependent);

    }
    else
    {  /* Lookup failed. */
        tr_undefined_symbol = 1;

        ptr->TypePtr.SetType (EXPR_NONE);

        status = FALSE;

	// EvB - 050516 - We're getting too many of these in customer apps (all legitimate)
	// to the tune of 1400 advisories in some cases.  We're disabling this for now
	// and we'll eventually give the customer the ability to request to see these.
	//
	// if (ev_i_am_object_mgr && Expr::FinalPhase == 1)
	//     exprParseError(ERR_ADVISORY, ptr, "EXPR_NO_SYMBOL", ptr->symbol);
	// else
	    exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, ptr, "EXPR_NO_SYMBOL", ptr->symbol);  
    }
      
    
    return status;
}  /* tr_SymbolLookup() */



/*-------------------------------------------
	tr_SaveString()
  -------------------------------------------*/
void
tr_SaveString (token_type *ptr)
{
    /* Save the string in a sm_chrptr - but remove the surronding quotes ('). */
    
    ptr->strptr.strcpy (ptr->symbol + 1, BASE_SHMINFO);  /* +1 to skip leading quote mark */
    int ii = strlen ((char *) ptr->strptr) - 1;  /* Find closing quote mark */

    tr_assert (((char *) ptr->strptr)[ii] == '\'');
    ((char *) ptr->strptr)[ii] = '\0';  /* zap the closing quote mark */

}  /* tr_SaveString() */


void ProcessObjectRef(token_type *result_token)
{
  BaseSymbol *objPtr = TR_FindSymbol(result_token->symbol);
  if (objPtr != NULL) {
    result_token->TypePtr.SetType(EXPR_OBJECT_REF);
    result_token->TypePtr.SetObjectGroupType(objPtr->GetGroupEvType());
    result_token->expr_ptr = objPtr->GetObjectRefExpr(); 
  }
  else  {
    tr_undefined_symbol = 1;
    result_token->TypePtr.SetType(EXPR_NONE);
    exprRunTimeOnlyError(__FILE__, __LINE__, ERR_EVERROR, result_token, "EXPR_NO_SYMBOL", result_token->symbol);  
  }
}
