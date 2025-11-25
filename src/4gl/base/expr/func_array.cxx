/* *****************************************************************************
Function Table Array Functions

  History:

  3/04   rrvt   Moved the functions used in the function table to this file in the expr 
                directory.
           
                The function parameter stack has been changed to contain a pointer to a 
                token (see token_type.hxx).  All of the functions herein that referenced the 
                param_stack were modified to accommodate the change.

  2/09  diana   I SPLIT THIS FILE UP INTO TWO PIECES:
                the return functions remain here in func_array.cxx (because they need
                token_type.h) but the actual array functions were moved back to the
                array directory because they now need the new DataArrayIterator.

   ***************************************************************************** */

#include <TestProg.hxx>
#include <expr_func.hxx>
#include <token_type.h>

#include <ArrayMath.hxx>

// Make some expression types that we can reuse in these functions.
static ExprType ExprTypeInteger(EXPR_INTEGER);
static ExprType ExprTypeUnsigned(EXPR_UNSIGNED);
static ExprType ExprTypeReal(EXPR_REAL);
static ExprType ExprTypeSeconds("s");
static ExprType ExprTypeHz("Hz");
static ExprType ExprTypeWatts("W");
static ExprType ExprTypeVolts("V");


//
// The return type functions can use these to set up the returned ExprType.
//

// Simple data and index types.
void ev_SetReturnType(ExprType &return_type, const ExprType &data_type,
                      const ExprType &index_type)
{
  return_type.SetIndirectType(data_type);
  return_type.SetArrayIndexType(index_type);
}

void ev_SetReturnType(ExprType &return_type, token_type *data_type_token,
                      const ExprType &index_type)
{
  ev_SetReturnType(return_type, data_type_token->TypePtr, index_type);
}

void ev_SetReturnType(ExprType &return_type, token_type *data_type_token,
                      token_type *index_type_token)
{
  ev_SetReturnType(return_type, data_type_token->TypePtr, index_type_token->TypePtr);
}

// Determine if this type is valid to be held by an array
bool ev_ValidArrayContentType( token_type *data_type_token )
{
    ExprFundementalType type = data_type_token->TypePtr.GetType();
    
    return ( type >= EXPR_REAL && type <= EXPR_BOOLEAN ) ||
           type == EXPR_INTEGER || type == EXPR_PIN || 
           type == EXPR_PAT_LABEL || type == EXPR_ENUM ||
           type == EXPR_UNSIGNED;
}

// Many of the waveform generating functions need to make this same set of
// data type checks...
boolean ev_SetWaveformReturnType(ExprType &returnType, const ExprType &dataType,
                                 const ExprType &indexType)
{
    // Make sure the dataType is either EXPR_REAL or EXPR_INTEGER. 
    ExprFundementalType dataTypeFund = dataType.GetType();
    if (dataTypeFund != EXPR_REAL  && dataTypeFund != EXPR_ANY_REAL &&
	dataTypeFund != EXPR_INTEGER && dataTypeFund != EXPR_UNSIGNED)
      return FALSE;

    ev_SetReturnType(returnType, dataType, indexType);
    
    return TRUE;
}

boolean ev_SetWaveformReturnType(ExprType &returnType, token_type *data_type_token,
				 const ExprType &indexType)
{
  return ev_SetWaveformReturnType(returnType, data_type_token->TypePtr, indexType);
}

boolean EVA_MakeArr1_ReturnType(ExprType &return_type, token_type** param_stack, 
                                int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    if( !ev_ValidArrayContentType( param_stack[0] ) ) return FALSE;

    // The second(last) argument corresponds to the data value that will be passed
    // to EVA_MakeArr1 and it determines the data type. The index type is integer.
    ev_SetReturnType(return_type, param_stack[0], ExprTypeInteger);
        
    return TRUE;
}


// ExprValueType EVA_MakeArr1 ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx

boolean EVA_MakeArr2_ReturnType(ExprType &return_type, token_type** param_stack, 
                                int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    if( !ev_ValidArrayContentType( param_stack[1] ) ) return FALSE;
    
    // The 2nd and 3rd arguments (next to last and last args) correspond to the
    // value and index_value arguments that will be passed to EVA_MakeArr2.
    // They determine the data and index types respectively of the new array.
    ev_SetReturnType(return_type, param_stack[1], param_stack[0]);
        
    return TRUE;
}


// ExprValueType EVA_MakeArr2 ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx

boolean EVA_MakeArr3_ReturnType(ExprType &return_type, token_type** param_stack, int)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    if( !ev_ValidArrayContentType( param_stack[0] ) ) return FALSE;
    
    // All the parameters are data values, we index by integer.
    ev_SetReturnType(return_type, param_stack[0], ExprTypeInteger);
        
    return TRUE;
}


// ExprValueType EVA_MakeArr3( EXPR_FUNC_VARGS )  and
// ExprValueType EVA_MakeArr4( EXPR_FUNC_ARGS )
//   are in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx
//
// There is no ReturnType function for EVA_MakeArr4 because it is always SCALAR[INTEGER]


boolean EVA_MakeArr5_ReturnType(ExprType &return_type, token_type** param_stack,
                                int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // All the params are SAMEARRAY so they should all have the same data/index types.

    token_type* token     = param_stack[0];
    ExprType&   type      = token->TypePtr;
    const char* arrayType = type.PrintType();

    // The new dimension will have INTEGER index type.
    // Add it to the front of the input arrays' index type.
    const char *newDimType = "[INTEGER]";
    char *newIndex = new char[strlen(arrayType) + strlen(newDimType) + 1];
    strcpy(newIndex, newDimType);
    int nextIndexPos = strlen(newIndex);
    char *index_ptr = (char *)strchr(arrayType, '[');
    if ( index_ptr == NULL ) 
	return FALSE; 
    for ( ; *index_ptr != '\0'; index_ptr++)
        newIndex[nextIndexPos++] = *index_ptr;
    newIndex[nextIndexPos] = '\0';

    // This will be an EXPR_ARRAY with EXPR_REAL data type because we didn't
    // specify the data type. Then we can extract the index type from it.
    ExprType tempArrayType(newIndex);

    // Get the data type from the input array and the index type from what
    // we just constructed.
    const ExprType &dataType = *type.GetIndirectType();
    const ExprType &indexType = *tempArrayType.GetArrayIndexType();
    ev_SetReturnType(return_type, dataType, indexType);
    
    if( newIndex ) delete[] newIndex;
    return TRUE;
}


// ExprValueType EVA_MakeArr5( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_MakeIntArr1_ReturnType(ExprType &return_type, token_type** param_stack, 
                                   int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // The second(last) argument corresponds to the data value that will be passed
    // to EVA_MakeArr1 and it determines the data type. The index type is integer.
    token_type* token     = param_stack[0];
    ExprType&   type      = token->TypePtr;
    if (type.HasIntegerData() || type.IsScalar())
        ev_SetReturnType(return_type, ExprTypeInteger, ExprTypeInteger);
    else
        ev_SetReturnType(return_type, type, ExprTypeInteger);
        
    return TRUE;
}


// ExprValueType EVA_MakeIntArr1 ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_MakeIntArr2_ReturnType(ExprType &return_type, token_type** param_stack, int)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // All the parameters are data values, we index by integer.
    token_type* token     = param_stack[0];
    ExprType&   type      = token->TypePtr;
    if (type.HasIntegerData() || type.IsScalar())
        ev_SetReturnType(return_type, ExprTypeInteger, ExprTypeInteger);
    else
        ev_SetReturnType(return_type, type, ExprTypeInteger);
        
    return TRUE;
}


// ExprValueType EVA_MakeIntArr2 ( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


ExprValueType EVA_MakeIntArr3( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( result );

    // This function makes an empty array and since the array type was 
    // already set in the function table to INTEGER[INTEGER] for "IntArray"
    // or UNSIGNED[INTEGER] for "UnsignedArray", there is nothing
    // to do. Note that there is no way to use this function to create
    // an empty array with some other type because the presence of arguments
    // implies the array is not empty. If an empty array with a different
    // index type is wanted, then use "SimpleIntArray".
    
    return result;
}


boolean EVA_MakeUintArr1_ReturnType(ExprType &return_type, token_type** param_stack, 
                                    int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // This is called for empty unsigned arrays so that we can restrict unsigned
    // arrays from being used in legacy mode.
    boolean status = FALSE;
    if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
      if (num_params == 0)
        status = TRUE;
      else {
        token_type* token     = param_stack[0];
        ExprType&   type      = token->TypePtr;
        if (type.HasIntegerData() || type.IsScalar())
          status = TRUE;
      }
    }
    else
      exprNewError(__FILE__, __LINE__, ERR_EVERROR, NULL, "EXPR_UNSIGNED_ILLEGAL");

    if (status)
      ev_SetReturnType(return_type, ExprTypeUnsigned, ExprTypeInteger);

    return status;
}


// ExprValueType EVA_MakeUintArr1 ( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_ConcatArr_ReturnType(ExprType &return_type, token_type** param_stack,
                                int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // All the params are SAMEARRAY so they should all have the same data/index types.
    // The result array will be exactly the same. So just get the data and index type
    // from the last input array.
    token_type*     token     = param_stack[0];
    ExprType&       type      = token->TypePtr;
    const ExprType& dataType  = *type.GetIndirectType();
    const ExprType& indexType = *type.GetArrayIndexType();
    ev_SetReturnType(return_type, dataType, indexType);
    
    return TRUE;
}


// ExprValueType EVA_ConcatArr( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_RampArr1_ReturnType(ExprType &return_type, token_type** param_stack,
                                int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // The last 3 arguments are the min, max and resolution arguments to EVA_RampArr1
    // They are all the same type and correspond to the resulting array data type.
    // The index type is integer
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, param_stack[0], ExprTypeInteger);
}


// ExprValueType EVA_RampArr1 ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_RampBitsArr_ReturnType(ExprType &return_type, token_type** param_stack,
								int /*num_params*/)
{
	// This function assumes that the parameters in the stack match what was
	// specified in the function table. And remember that this is a stack
	// so param_stack[0] is the last argument and param_stack[num_params-1]
	// is the first argument. Also this stack only contains those arguments
	// that were part of the original expression, it does not include anything that
	// will be added by the parser (e.g. like the result or the number of var args).

    
	// The last 3 arguments are the min, max and resolution arguments to EVA_RampArr1
	// They are all the same type and correspond to the resulting array data type.
	// The index type is integer
	// ev_SetWaveformReturnType makes sure the data type is real or integer.
	return ev_SetWaveformReturnType(return_type, param_stack[0], ExprTypeInteger);
}


// ExprValueType EVA_RampBitsArr1( EXPR_FUNC_ARGS )  and
// ExprValueType EVA_RampBitsArr2( EXPR_FUNC_ARGS ) 
//   are in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_CompArr_ReturnType(ExprType &return_type, token_type** param_stack,
			       int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // Make sure the number of bits is an integer (real, anyreal, etc)
    if (param_stack[0]->TypePtr != ExprTypeInteger ) {
	return FALSE;
    }

    // Set the type to match the input
    return_type = param_stack[1]->TypePtr;

    // Return a match
    return TRUE;
}


// ExprValueType EVA_OnesCompArr( EXPR_FUNC_ARGS ) and
// ExprValueType EVA_TwosCompArr( EXPR_FUNC_ARGS ) 
//   are in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx



boolean EVA_SpreadArr_ReturnType(ExprType &return_type, token_type** param_stack,
				 int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // Make sure the number of bits is an integer (real, anyreal, etc)
    if (param_stack[0]->TypePtr != ExprTypeInteger) {
	return FALSE;
    }

    // Set the type to match the input
    return_type = param_stack[1]->TypePtr;

    // Return a match
    return TRUE;
}


// ExprValueType EVA_SpreadArr( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx




boolean EVA_SineArr1_ReturnType(ExprType &return_type, token_type** param_stack,
                                int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // The 3rd and 4th arguments correspond to the min and max value and either
    // can be used to determine the data type. I'm using the 3rd and have to compute
    // its stack position from num_param because this function has var args.
    // The index type is always seconds.
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, param_stack[num_params-3],
                                    ExprTypeSeconds);
}


// ExprValueType EVA_SineArr1 ( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx

boolean EVA_SineArr2_ReturnType(ExprType &return_type, token_type** param_stack,
                                int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // Make use of this function to overcome our function table specification
    // deficiency regarding variable args. In this case we should have sets of 3
    // that have a min/max/freq relationship.
    // First check the number, after allowing for the 1st 2 args, it should be a
    // multiple of 3.
    if (((num_params - 2) % 3) != 0)
        return FALSE;

    // Now check the types using the 3rd arg as the dataType reference. Make 
    // sure all the min/max values match. We only need to check the args that
    // are in the variable section (everything after the 6th arg).
    ExprType& dataType  = param_stack[num_params-3]->TypePtr;
    for (int i = 0; i < (num_params-6); i++)
        if ((i % 3) == 0) {
            if (param_stack[i]->TypePtr != ExprTypeHz)
                return FALSE;
        }
        else {
            if (param_stack[i]->TypePtr != dataType)
                return FALSE;
        }
    
    // The index type is always seconds.
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, dataType, ExprTypeSeconds);
}


// ExprValueType EVA_SineArr2 ( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx

boolean EVA_SineArr3_ReturnType(ExprType &return_type, token_type** param_stack,
                                int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // The 4rd and 5th arguments correspond to the min/max values and they can
    // be used to determine the data type. I'm using the 4th and have to compute
    // its stack position from num_param because this function has var args.
    // The index type is always seconds.
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, param_stack[num_params-4],
                                    ExprTypeSeconds);
}


// ExprValueType EVA_SineArr3 ( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_SineArr4_ReturnType(ExprType &return_type, token_type** param_stack,
                                int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // Make use of this function to overcome our function table specification
    // deficiency regarding variable args. In this case we should have sets of 3
    // that have a min/max/freq relationship.
    // First check the number, it should be a multiple of 3.
    if ((num_params % 3) != 0)
        return FALSE;

    // Now check the types using the 4th arg as the dataType reference. Make 
    // sure all the min/max values match. We only need to check the args that
    // are in the variable section (everything after the 7th arg).
    ExprType& dataType  = param_stack[num_params-4]->TypePtr;
    for (int i = 0; i < (num_params-7); i++)
        if ((i % 3) == 0) {
            if (param_stack[i]->TypePtr != ExprTypeHz) 
                return FALSE;
        }
        else {
            if (param_stack[i]->TypePtr != dataType)   
                return FALSE;
        }
    
    // The 4rd and 5th arguments correspond to the 1st set of min/max values and they
    // can be used to determine the data type. I'm using the 4th and have to compute
    // its stack position from num_param because this function has var args.
    // The index type is always seconds.
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, dataType, ExprTypeSeconds);
}


// ExprValueType EVA_SineArr4 ( EXPR_FUNC_VARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_SineSweep_ReturnType(ExprType &return_type, token_type** param_stack,
                                 int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // The 4rd and 5th arguments correspond to the min/max values and they can
    // be used to determine the data type. I'm using the 4th.
    // The index type is always seconds.
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, param_stack[num_params-4],
                                    ExprTypeSeconds);
}


// ExprValueType EVA_SineSweep ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_CosSweep_ReturnType(ExprType &return_type, token_type** param_stack,
                                int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // The 4rd and 5th arguments correspond to the min/max values and they can
    // be used to determine the data type. I'm using the 4th.
    // The index type is always seconds.
    // ev_SetWaveformReturnType makes sure the data type is real or integer.
    return ev_SetWaveformReturnType(return_type, param_stack[num_params-4],
                                    ExprTypeSeconds);
}


// ExprValueType EVA_CosSweep ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx

boolean EVA_ArrToFloat_ReturnType(ExprType &return_type, token_type** param_stack,
				  int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // There is only one array arg, usually one with integer data. 
    // If it is integer, then result array will have scalar float data with the 
    // same index type as the arg. If the arg is already float, then the result
    // will have the same data/index type as the arg - this will either be
    // a simple copy or it could be a conversion of IntForFloat to float.
    token_type*     token     = param_stack[0];
    ExprType&       type      = token->TypePtr;
    const ExprType& dataType  = *type.GetIndirectType();
    const ExprType& indexType = *type.GetArrayIndexType();

    if (dataType.HasFloatData())
      ev_SetReturnType(return_type, dataType, indexType);
    else
      ev_SetReturnType(return_type, ExprTypeReal, indexType);
    
    return TRUE;
}


boolean EVA_ArrToInt_ReturnType(ExprType &return_type, token_type** param_stack,
				  int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // There is only one array arg, usually one with float data. 
    // The result array will have integer data with the same index type as the arg.
    const ExprType& indexType = *param_stack[0]->TypePtr.GetArrayIndexType();
    ev_SetReturnType(return_type, ExprTypeInteger, indexType);
    
    return TRUE;
}


boolean EVA_ArrToUnsigned_ReturnType(ExprType &return_type, token_type** param_stack,
                                     int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // There is only one array arg, usually one with float data. 
    // The result array will have unsigned data with the same index type as the arg.
    // Note that I expect the index type to be INTEGER but I will leave it generic here.

    boolean status = FALSE;

    // Unsigned support only in Unison session
    if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
      const ExprType& indexType = *param_stack[0]->TypePtr.GetArrayIndexType();
      ev_SetReturnType(return_type, ExprTypeUnsigned, indexType);
      status = TRUE;
    }
    else
      exprNewError(__FILE__, __LINE__, ERR_EVERROR, NULL, "EXPR_UNSIGNED_ILLEGAL");

    return status;
}

// For the three funcs above
// ExprValueType EVA_CopyArr ( EXPR_FUNC_ARGS )
//   is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx


boolean EVA_ElementsFuncs_ReturnType(ExprType &return_type, token_type** param_stack,
				  int num_params ) {
	// This function assumes that the parameters in the stack match what was
	// specified in the function table. And remember that this is a stack
	// so param_stack[0] is the last argument and param_stack[num_params-1]
	// is the first argument. Also this stack only contains those arguments
	// that were part of the original expression, it does not include anything that
	// will be added by the parser (e.g. like the result or the number of var args).

	// Get the type of the array
        token_type*     token     = param_stack[0];
        ExprType&       type      = token->TypePtr;
	const ExprType& arrayType = *type.GetIndirectType();

	// Make sure it's one we can handle
	if (type.GetType() != EXPR_ARRAY || !arrayType.IsaRealType() )
		return FALSE;

	// Make sure they all have the same array element type
	for ( int iter=1; iter < num_params; iter++ ) {

		// Test if the type matches for this array (dimensions don't matter), if not fail
		token = param_stack[iter];
		if (token->TypePtr.GetType() != EXPR_ARRAY ||
                                *(token->TypePtr.GetIndirectType()) != arrayType) 
			return FALSE;
	}

	// Set the return type
	return_type = arrayType;

	// Return TRUE to accept the construct
	return TRUE;
}


// ExprValueType EVA_SumElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_RangeElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_MeanElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_MaxElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_AbsMaxElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_MinElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_AbsMinElements( EXPR_FUNC_VARGS )
// ExprValueType EVA_IndexMinElements( EXPR_FUNC_ARGS )
// ExprValueType EVA_IndexMaxElements( EXPR_FUNC_ARGS )
//   are in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx





/* ***************************************************************************** */
/*                                                                               */
/*                      DFT and FFT functions and their helpers                  */
/*                                                                               */
/* ***************************************************************************** */

enum Array_FT_Mode { FT_DB_MODE, FT_VALUE_MODE, FT_POWER_MODE,
		     FT_INVERSE_DB_MODE, FT_INVERSE_VALUE_MODE };


int evA_PowerOfTwo (int num)
{
    int bit = -1;
    int value = 1;
    for (int ii = 0; ii < 31; ii++) {
	if (value & num) {
	    if (bit < 0)
		bit = ii;
	     else
		return -1;		/* more than 1 bit set, not a power of two */
	}
	value <<= 1;
	if (value > num)
	    break;
    }
    return bit;
}

int ev_CheckIntegerIndexTypes(const ExprType &argType,
			      const ExprType &lastDimType)
{
  // Verify that all the index types are integer except for the
  // last one which should be equal to lastDimType.
  int maxDim = argType.GetNumArrayDimensions();
  for (int i = 0; i < maxDim; i++) {
    const ExprType &indexType = *argType.GetArrayIndexType(i);
    if (i == (maxDim-1)) {
      if (indexType != lastDimType)
	return 0;
    }
    else if (indexType != ExprTypeInteger)
      return 0;
  }

  return maxDim;
}


void ev_SetMultiIntegerReturnType(ExprType &return_type, const ExprType &dataType,
				  const ExprType &lastIndexType,
				  int numDimensions)
{
  // Sets up the given return type with the specified data type and to have
  // the specified number of dimensions. The index type of each dimension
  // is integer except for the last which is also specified.

  // First set up the data type
  return_type.SetIndirectType(dataType);
  
  // this fills out the additional index types as integer
  return_type.SetNumArrayDimensions(numDimensions);
  
  // now reset the last index type to the type provided
  return_type.SetArrayIndexType(lastIndexType, numDimensions - 1);
}


boolean ev_SetAnyFT_ReturnType(ExprType &return_type, const ExprType &arrayArg,
			       Array_FT_Mode mode)
{
  if (arrayArg.GetIndirectType() == NULL  ||  arrayArg.GetArrayIndexType() == NULL)
    return FALSE;

  // Check the input data type - set the output data type
  ExprType ExprTypeDb("dB");
  const ExprType &inDataType = *arrayArg.GetIndirectType();
  const ExprType *outDataType = NULL;
  ExprType typeSquared;
  if (mode == FT_DB_MODE) {
    // Make sure the input array has data type watts/scalar/volts 
    // (we think this is right - may need to retrofit if other types are ok).
    // 1/99 - per Ric Dokken, added seconds as an acceptable data type.
    if (inDataType != ExprTypeWatts  &&  inDataType != ExprTypeVolts  &&
	inDataType != ExprTypeReal  && inDataType != ExprTypeSeconds  &&
	inDataType != ExprTypeInteger)
      return FALSE;
    outDataType = &ExprTypeDb;
  }
  else if (mode == FT_INVERSE_DB_MODE) {
    
    if (inDataType != ExprTypeDb)
      return FALSE;

    // Ideally we would produce the same type of data that we started with.
    // E.g. InvFFT(FFT(array-of-volts)) ==> produce array of volts
    // But that information is lost - so just produce unit-less reals.
    outDataType = &ExprTypeReal;
  }
  else if (mode == FT_POWER_MODE) {
    // This "power" version of fft would normally be used with the input type
    // volts and the output produced is volts squared but I don't see any reason
    // to restrict the input type. So in general the output type is the square of
    // the input type.
    if (inDataType.GetType() == EXPR_REAL  ||  inDataType.GetType() == EXPR_ANY_REAL ||
        inDataType.GetType() == EXPR_INTEGER) {
      const char* units = inDataType.PrintUnit();
      if (units && *units) {
	boolean square_ok = typeSquared.operate(inDataType, inDataType, '*');
	if (square_ok)
	  outDataType = &typeSquared;
	else
	  return FALSE;
      }
      else
	outDataType = &ExprTypeReal;
    }
    else
      return FALSE;
  }
  else // no checking at this time for any of the others
    outDataType = &inDataType;

  const ExprType *inputIndexType, *outputIndexType;
  if (mode == FT_INVERSE_VALUE_MODE || mode == FT_INVERSE_DB_MODE) {
    inputIndexType = &ExprTypeHz;
    outputIndexType = &ExprTypeSeconds;
  }
  else {
    inputIndexType = &ExprTypeSeconds;
    outputIndexType = &ExprTypeHz;
  }
  
  // If there are multiple dimensions, they must all be of type integer except
  // for the the last which must be seconds.
  int numDimensions = ev_CheckIntegerIndexTypes(arrayArg, *inputIndexType);
  if (numDimensions <= 0)
    return FALSE;

  ev_SetMultiIntegerReturnType(return_type, *outDataType, *outputIndexType,
			       numDimensions);

  return TRUE;
}

boolean ev_SetAnyFT_ReturnType(ExprType &return_type, token_type *arrayArgToken,
			       Array_FT_Mode mode)
{
  return ev_SetAnyFT_ReturnType(return_type, arrayArgToken->TypePtr, mode);
}

/*
 * This one does the actual DFT_DB or DFTV computations.
 */
boolean EVA_ArrDFT(ev_ArrayId &outArrId, const ev_ArrayId &inArrId,
		   const ev_ArrayCoordinate &inCoord, Array_FT_Mode mode)
{
    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    boolean status = FALSE;

    // only db or value mode for DFT
    if (mode != FT_DB_MODE  &&  mode != FT_VALUE_MODE)
      return status;
    
    // the coordinate provided should have one less dimension than the arrays...
    int numDim = inArrId.GetNumDimensions();
    if (numDim != outArrId.GetNumDimensions()  ||
	numDim != (inCoord.GetNumDimensions() + 1))
      return status;

    int maxDimIndex = numDim - 1;
    
    const ev_ArrayFloat *TimeDomainArray = inArrId.GetFloatArray(inCoord, ev_ExprSite);
    if (TimeDomainArray != NULL) {
	ev_ArrayFloat Ref = inArrId.GetReferenceValue(inCoord, ev_ExprSite);
        if (Ref != 0.0) {
            double Conv = 1 / Ref;		/* invert for multiply */
            int Samples = inArrId.GetNumPoints(maxDimIndex);
            int NumBins = Samples / 2;
            
	    outArrId.SetReferenceValue(Ref, inCoord, ev_ExprSite);

	    ev_ArrayFloat *OutArr = outArrId.GetFloatArray(inCoord, ev_ExprSite);
            if (OutArr == NULL) return status;

	    double multiplier = 20;
	    if (inArrId.GetDataType() == ExprTypeWatts)
	      multiplier = 10;
	    
	    EVM_SineCosineMag Magnitude;
	    for (int bin = 0; bin < NumBins; bin++) {
	      EVM_FVM (Magnitude, TimeDomainArray, Samples, bin);
	      if (mode == FT_DB_MODE)
		OutArr[bin] = multiplier * log10 (Magnitude.Magnitude * Conv);
	      else
		OutArr[bin] = Magnitude.Magnitude;
	    }
	    status = TRUE;
	}
    }		/* TimeDomainArray != NULL */

    return status;
}


/*
 * This one handles iteration for multi-dim arrays and calls the DFT
 * function for each data array.
 */
ExprValueType EVA_ArrDFT(ExprValueType &result, const ExprValueType &ArrId,
			 Array_FT_Mode mode)
{
    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    if (!ArrId.GetArrayId().IsValid())
      return ret;
    
    // Set up the output array... it has half as many data points (the last dimension)
    int numDimensions = ArrId.GetArrayId().GetNumDimensions();
    int lastIndex = numDimensions - 1;
    int Samples = ArrId.GetArrayId().GetNumPoints(lastIndex);

    ev_ArrayCoordinate maxOutputCoord(ArrId.GetArrayId().GetMaxCoord());
    maxOutputCoord.SetCoord(lastIndex, (Samples/2) - 1);

    if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {

      ev_ArrayFloat TimeStep  = ArrId.GetArrayId().GetIndexStep(lastIndex).GetValue();
      result.GetArrayId().SetIndexStep(1 / (TimeStep * Samples), lastIndex);

      // reduce this one dimension for iteration of the data arrays
      maxOutputCoord.SetNumDimensions(numDimensions - 1);

      ev_ArrayCoordIterator Iter(maxOutputCoord);

      // If the array has only 1 dimension, then maxOutputCoord has 0 dimensions
      // and all its coords are -1. And so is the present value of the iterator.
      // But that is correct for accessing the data of a 1-d array with a coordinate.
      // This first call is done outside the loop because in the case just described,
      // the iterator starts out "done" and the loop won't iterate.
      int ok = EVA_ArrDFT(result.GetArrayId(), ArrId.GetArrayId(), Iter(), mode);

      for (Iter.Next(); !Iter.Done()  &&  ok; Iter.Next())
	  ok = EVA_ArrDFT(result.GetArrayId(), ArrId.GetArrayId(), Iter(), mode);
      
      if (ok)
	ret = result;
    }
    

    return ret;
}


/*
 * This one does the actual FFT_DB, FFTV, FFT_Power computations.
 */
boolean EVA_ArrFFT(ev_ArrayId &outArrId, const ev_ArrayId &inArrId,
		   const ev_ArrayCoordinate &inCoord, Array_FT_Mode mode)
{
    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    boolean status = FALSE;

    // inverse has its own function
    if (mode == FT_INVERSE_VALUE_MODE || mode == FT_INVERSE_DB_MODE)
      return status;

    // the coordinate provided should have one less dimension than the arrays...
    int numDim = inArrId.GetNumDimensions();
    if (numDim != outArrId.GetNumDimensions()  ||
	numDim != (inCoord.GetNumDimensions() + 1))
      return status;

    int maxDimIndex = numDim - 1;
    
    const ev_ArrayFloat *TimeDomainArray = inArrId.GetFloatArray(inCoord, ev_ExprSite);
    if (TimeDomainArray != NULL) {
	ev_ArrayFloat Ref = inArrId.GetReferenceValue(inCoord, ev_ExprSite);
        if (Ref != 0.0) {
            int Samples = inArrId.GetNumPoints(maxDimIndex);
            int NumBins = Samples / 2;
            
	    outArrId.SetReferenceValue(Ref, inCoord, ev_ExprSite);

	    ev_ArrayFloat *OutArr = outArrId.GetFloatArray(inCoord, ev_ExprSite);
            if (OutArr == NULL) return status;

	    if (mode == FT_POWER_MODE)
	      EVM_PowFFT (OutArr, TimeDomainArray, Samples);
	    else
	      EVM_MagFFT (OutArr, TimeDomainArray, Samples);
	    
	    if (mode == FT_DB_MODE) {
	      double multiplier = 20;
	      if (inArrId.GetDataType() == ExprTypeWatts)
		multiplier = 10;
	    
	      double Conv = 1 / Ref;		/* invert for multiply */
	      for (int bin = 0; bin < NumBins; bin++)
		OutArr[bin] = multiplier * log10 (OutArr[bin] * Conv);
	    }
	    
	    status = TRUE;
	}
    }		/* TimeDomainArray != NULL */

    return status;
}


boolean EVA_ArrInvFFT(ev_ArrayId &outArrId, const ev_ArrayId &inArrId,
		      const ev_ArrayCoordinate &inCoord,
		      Array_FT_Mode mode)
{
  // Filled in by Expr::Evaluate() with the current site under evaluation
  extern ev_SiteNumber ev_ExprSite;

  boolean status = FALSE;

  // the coordinate provided should have one less dimension than the arrays...
  int numDim = inArrId.GetNumDimensions();
  if (numDim != outArrId.GetNumDimensions()  ||
      numDim != (inCoord.GetNumDimensions() + 1))
      return status;
  
  int maxDimIndex = numDim - 1;
    
  const ev_ArrayFloat *FreqDomainArray = inArrId.GetFloatArray(inCoord, ev_ExprSite);
  if (FreqDomainArray != NULL) {
    ev_ArrayFloat Ref = inArrId.GetReferenceValue(1.0, inCoord, ev_ExprSite);
    if (Ref != 0.0) {
      int Samples = inArrId.GetNumPoints(maxDimIndex);
      EVM_SineCosinePair *SCArr =
	(EVM_SineCosinePair *) alloca (sizeof (EVM_SineCosinePair) * Samples);
      if (SCArr == NULL) return status;
      
      EVM_MagPhasePair *MPArr =
	(EVM_MagPhasePair *) alloca (sizeof (EVM_MagPhasePair) * Samples);
      if (MPArr == NULL) return status;

      /* Put in DC component */
      if (mode == FT_INVERSE_DB_MODE)
	MPArr[0].Magnitude = pow(10,FreqDomainArray[0]/20) * Ref;
      else 
	MPArr[0].Magnitude = FreqDomainArray[0];		
      MPArr[0].Phase = 0.0;
      
      for (int ii = 1; ii < Samples; ii++) {
	if (mode == FT_INVERSE_DB_MODE) {
	  // First convert the dB back to value
	  // Note that if the original FFT was performed on an array of Watts,
	  // then this calculation will be wrong - we have no way of knowing that.
	  // We could provide another version of inverse FFT in the function table
	  // specifically for dB that began as watts and then we would rely on the
	  // user to call the right function.
	  MPArr[ii].Magnitude = pow(10,FreqDomainArray[ii]/20) * Ref;
	  MPArr[ii].Magnitude = MPArr[ii].Magnitude / 2;
	}
	else
	  MPArr[ii].Magnitude = FreqDomainArray[ii] / 2;	/* Convert for Peak */
	MPArr[ii].Phase = 0.0;
      }
      EVM_PolToCartArray (SCArr, MPArr, Samples);

      ev_ArrayFloat *OutArr = outArrId.GetFloatArray(inCoord, ev_ExprSite);
      if (OutArr == NULL) return status;

      outArrId.SetReferenceValue(Ref, inCoord, ev_ExprSite);
      
      int NumPoints = Samples * 2;
      EVM_InvFFT (OutArr, SCArr, NumPoints);
      
      status = TRUE;
    }		/* FreqDomainArray != NULL */
  }
  return status;
}

/*
 * This one handles iteration for multi-dim arrays and calls the FFT
 * function for each data array.
 */
ExprValueType EVA_ArrFFT(ExprValueType &result, const ExprValueType &ArrId,
			 Array_FT_Mode mode)
{
    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    if (!ArrId.GetArrayId().IsValid())
      return ret;
    
    const char *fnName = NULL;
    switch (mode) {
      case FT_DB_MODE:
	fnName = "FFT";
	break;
      case FT_VALUE_MODE:
	fnName = "FFTV";
	break;
      case FT_POWER_MODE:
	fnName = "FFTP";
	break;
      case FT_INVERSE_VALUE_MODE:
      case FT_INVERSE_DB_MODE:
	fnName = "InvFFT";
	break;
      default:
	return ret;
    }
    
    // Set up the output array... it has half as many data points (the last dimension)
    int numDimensions = ArrId.GetArrayId().GetNumDimensions();
    int lastIndex = numDimensions - 1;
    int samples = ArrId.GetArrayId().GetNumPoints(lastIndex);
    
    if (samples < EVM_minimum_FFT_samples  ||  samples > EVM_maximum_FFT_samples) {
      EV_WARNING4 (FALSE, "%s() - samples %d must be between %d and %d inclusive", 
		   fnName, samples, EVM_minimum_FFT_samples, EVM_maximum_FFT_samples);
      return ret;
    }
    if (evA_PowerOfTwo(samples) < 0) {
      EV_WARNING2 (FALSE, "%s() - samples %d not a power of 2", fnName, samples);
      return ret;
    }
    
    int newSamples = 0;
    if (mode == FT_INVERSE_VALUE_MODE  ||  mode == FT_INVERSE_DB_MODE)
      newSamples = samples * 2;
    else
      newSamples = samples / 2;

    ev_ArrayCoordinate maxOutputCoord(ArrId.GetArrayId().GetMaxCoord());
    maxOutputCoord.SetCoord(lastIndex, newSamples - 1);

    if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {

      boolean (*fftFn)(ev_ArrayId&, const ev_ArrayId&,
		       const ev_ArrayCoordinate&, Array_FT_Mode);
      
      ev_ArrayFloat step  = ArrId.GetArrayId().GetIndexStep(lastIndex).GetValue();
      if (mode == FT_INVERSE_VALUE_MODE  ||  mode == FT_INVERSE_DB_MODE) {
	int NumPoints = samples * 2;
	result.GetArrayId().SetIndexStep(1 / (NumPoints * step), lastIndex);
	fftFn = EVA_ArrInvFFT;
      }
      else {
	result.GetArrayId().SetIndexStep(1 / (step * samples), lastIndex);
	fftFn = EVA_ArrFFT;
      }

      // reduce this one dimension for iteration of the data arrays
      maxOutputCoord.SetNumDimensions(numDimensions - 1);

      ev_ArrayCoordIterator Iter(maxOutputCoord);

      // If the array has only 1 dimension, then maxOutputCoord has 0 dimensions
      // and all its coords are -1. And so is the present value of the iterator.
      // But that is correct for accessing the data of a 1-d array with a coordinate.
      // This first call is done outside the loop because in the case just described,
      // the iterator starts out "done" and the loop won't iterate.
      int ok = (*fftFn)(result.GetArrayId(), ArrId.GetArrayId(), Iter(), mode);

      for (Iter.Next(); !Iter.Done()  &&  ok; Iter.Next())
	  ok = (*fftFn)(result.GetArrayId(), ArrId.GetArrayId(), Iter(), mode);
      
      if (ok)
	ret = result;
    }
    

    return ret;
}


/* ***************************************************************************** */
/*
 * These are the actual DFT and FFT functions referenced in the expression
 * function table - they call the helper functions above.
 *
 * All of the ReturnType functions assume that the parameters in the stack match what 
 * was specified in the function table. So they all have only one argument which
 * is contained in param_stack[0].
 */
boolean EVA_ArrDFT_DB_ReturnType(ExprType &return_type, token_type** param_stack,
                                 int /*num_params*/)
{
    // DataType is EXPR_REAL only until DB is finished. Then this needs to be updated
    // to set the output type according to the data type of the input array (see
    // table below). param_stack[0] contains the array id of the input array.
    //     input data       output data
    //        watts            dBm
    //        scalar           dB
    //        volts            dBV
    //
    // This function
    // 1. verifies that the input array has data type watts/scalar/volts 
    //    because we pass the FT_DB_MODE
    //    (we think this is right - may need to retrofit if other types are ok).
    // 2. for 1 dimensional arrays, the index type must be seconds, 
    //    for multi-dimensional arrays, the last index type must be seconds and
    //    the rest must be integer
    // 3. sets up the returned array type - its data type is real and its index
    //    type is Hz, and again for multi-dim arrays, the last index type is Hz
    //    and all the rest are integer
    //
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_DB_MODE);
}


ExprValueType EVA_ArrDFT_DB( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrDFT(result, ArrId, FT_DB_MODE);
}


boolean EVA_ArrDFTVal_ReturnType(ExprType &return_type, token_type** param_stack,
                                 int /*num_params*/)
{
    // This function
    // 1. for 1 dimensional arrays, verifies that the index type is seconds, 
    //    for multi-dimensional arrays, the last index type must be seconds and
    //    the rest must be integer
    // 2. sets up the returned array type - its data type is the same as the input
    //    array's and its index type is Hz, and again for multi-dim arrays, 
    //    the last index type is Hz and all the rest are integer
    // 3. the FT_VALUE_MODE includes no restrictions on the input data type
    //    (we may need to change this when we figure out what they should be)
    //
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_VALUE_MODE);
}


ExprValueType EVA_ArrDFTVal( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrDFT(result, ArrId, FT_VALUE_MODE);
}


boolean EVA_ArrFFT_DB_ReturnType(ExprType &return_type, token_type** param_stack,
                                 int /*num_params*/)
{
    // DataType is EXPR_REAL only until DB is finished. Then this needs to be updated
    // to set the output type according to the data type of the input array (see
    // table below). param_stack[0] contains the array id of the input array.
    //     input data       output data
    //        watts            dBm
    //        scalar           dB
    //        volts            dBV
    //
    // This function
    // 1. verifies that the input array has data type watts/scalar/volts 
    //    because we pass the FT_DB_MODE
    //    (we think this is right - may need to retrofit if other types are ok).
    // 2. for 1 dimensional arrays, the index type must be seconds, 
    //    for multi-dimensional arrays, the last index type must be seconds and
    //    the rest must be integer
    // 3. sets up the returned array type - its data type is real and its index
    //    type is Hz, and again for multi-dim arrays, the last index type is Hz
    //    and all the rest are integer
    //
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_DB_MODE);
}


ExprValueType EVA_ArrFFT_DB( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrFFT(result, ArrId, FT_DB_MODE);
}


boolean EVA_ArrFFTVal_ReturnType(ExprType &return_type, token_type** param_stack,
                                 int /*num_params*/)
{
    // This function
    // 1. for 1 dimensional arrays, verifies that the index type is seconds, 
    //    for multi-dimensional arrays, the last index type must be seconds and
    //    the rest must be integer
    // 2. sets up the returned array type - its data type is the same as the input
    //    array's and its index type is Hz, and again for multi-dim arrays, 
    //    the last index type is Hz and all the rest are integer
    // 3. the FT_VALUE_MODE includes no restrictions on the input data type
    //    (we may need to change this when we figure out what they should be)
    // 
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_VALUE_MODE);
}


ExprValueType EVA_ArrFFTVal ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrFFT(result, ArrId, FT_VALUE_MODE);
}


boolean EVA_ArrFFTPower_ReturnType(ExprType &return_type, token_type** param_stack,
                                   int /*num_params*/)
{
    // This function
    // 1. for 1 dimensional arrays, verifies that the index type is seconds, 
    //    for multi-dimensional arrays, the last index type must be seconds and
    //    the rest must be integer
    // 2. sets up the returned array type - its data type is the same as the input
    //    array's and its index type is Hz, and again for multi-dim arrays, 
    //    the last index type is Hz and all the rest are integer
    // 3. the FT_POWER_MODE includes no restrictions on the input data type
    //    (we may need to change this when we figure out what they should be - maybe
    //     should be restricted to watts since this version was customized for power)
    // 
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_POWER_MODE);
}


ExprValueType EVA_ArrFFTPower ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrFFT(result, ArrId, FT_POWER_MODE);
}


boolean EVA_ArrInvFFT_ReturnType(ExprType &return_type, token_type** param_stack,
                                 int /*num_params*/)
{
    // D. Snitily, 2/99 - updated this to be the dB version of inverse FFT and
    // added InvFFTV as the "value" version which does what this function use to do.
    // This maintains naming consistency with the non-inverse versions of DFT/FFT.
    //
    // This function
    // 1. for 1 dimensional arrays, verifies that the index type is hz, 
    //    for multi-dimensional arrays, the last index type must be hz and
    //    the rest must be integer
    // 2. sets up the returned array type - its data type is real and 
    //    its index type is seconds, and again for multi-dim arrays, 
    //    the last index type is seconds and all the rest are integer
    // 3. the FT_INVERSE_DB_MODE restricts the input data type to real
    //    (effective R6.0.4) and to dB in R10.1
    // 4. the FT_INVERSE_DB_MODE is also what makes it check for the input Hz index 
    //    and setup the output seconds index
    //
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_INVERSE_DB_MODE);
}


ExprValueType EVA_ArrInvFFT( EXPR_FUNC_ARGS )
{
  // D. Snitily, 2/99 - updated this to be the dB version of inverse FFT and
  // added InvFFTV as the "value" version which does what this function use to do.
  // This maintains naming consistency with the non-inverse versions of DFT/FFT.
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrFFT(result, ArrId, FT_INVERSE_DB_MODE);
}


boolean EVA_ArrInvFFTVal_ReturnType(ExprType &return_type, token_type** param_stack,
				    int /*num_params*/)
{
    // This function
    // 1. for 1 dimensional arrays, verifies that the index type is hz, 
    //    for multi-dimensional arrays, the last index type must be hz and
    //    the rest must be integer
    // 2. sets up the returned array type - its data type is the same as the input
    //    array's and its index type is seconds, and again for multi-dim arrays, 
    //    the last index type is seconds and all the rest are integer
    // 3. the FT_INVERSE_VALUE_MODE includes no restrictions on the input data type
    //    (we may need to change this when we figure out what they should be)
    // 4. the FT_INVERSE_VALUE_MODE is also what makes it check for the input Hz index 
    //    and setup the output seconds index
    //
    return ev_SetAnyFT_ReturnType(return_type, param_stack[0], FT_INVERSE_VALUE_MODE);
}


ExprValueType EVA_ArrInvFFTVal( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, ArrId );
  return EVA_ArrFFT(result, ArrId, FT_INVERSE_VALUE_MODE);
}


/*
 * Array Bit Operation Functions:
 *    These functions were added to provide the same functionality for arrays
 *    as the existing bit operation functions were providing for scalars.
 *    See Bit, BitAnd, BitOr, BitXor and BitComplement in expr/func_table.cxx
 */

boolean EVA_ArrBitOp_ReturnType(ExprType &return_type, token_type** param_stack,
				int num_params)
{
  // This is used for all the Array Bit functions cause they all have the same
  // argument and return type behavior.
  //
  // Note that I'm writing these bit functions to have similar type restrictions and
  // behavior as the existing bit functions, namely that the argument types, the
  // array data type in this case, must be scalar (integer or real with no units).
  // I don't care what the index types are or even that they are the same for each
  // argument. It is only necessary that the args have the same number of dimensions,
  // and the same size of course, but I can't check for size here.
  //
  // Also in trying to keep similar behavior as the existing bit functions, the
  // return type is always an array with integer data type, integer
  // index type, default index steps/offsets and with the same number of
  // dimensions as the input arrays.
  //
  // Note also that the logical operators, AND, OR, XOR and NOT, have always been
  // overloaded for arrays to behave like bit operators. I don't want to change the
  // existing behavior that they have, which means that there will be some behavioral
  // differences between the existing logical operators for arrays, and these new
  // bit functions. The logical operators allow any array data type at parse time,
  // producing a resulting array of the same type. Then they do a runtime check 
  // requiring that the data be an integer (this also allows the data to be IntForFloat).
  //
  // We might have only one arg (in which case it will be an array), or there can
  // be two args, in which case they can both be arrays, or there can be one array
  // and a scalar.
  int numDimensions = 0;
  int numArrays = 1; // there has to be at least one array
  token_type* token         = param_stack[0];
  ExprType&   type          = token->TypePtr;
  token_type* token1        = param_stack[1];
  ExprType&   type1         = token1->TypePtr;

  if (num_params == 1)
    numDimensions = type.GetNumArrayDimensions();
  else if (num_params == 2 ) {
    if (type.GetType() == EXPR_ARRAY &&
	type1.GetType() == EXPR_ARRAY)
      numArrays = 2;
    if (type.GetType() == EXPR_ARRAY)
      numDimensions = type.GetNumArrayDimensions();
    else
      numDimensions = type1.GetNumArrayDimensions();
  }
  else // only suppose to be either 1 or 2 parameters
    return FALSE;

  // Check that the number of dimensions of array args match and that all the
  // arg arrays have integer or scalar data type. It is sufficient to compare the
  // type to EXPR_INTEGER cause op== allows scalars to match integers.
  // If there is only one array then there is nothing to do except set up the result.
  if (numArrays == 2) {
    if (type.GetNumArrayDimensions() != type1.GetNumArrayDimensions()) 
      return FALSE;
    if (*type.GetIndirectType() != ExprTypeInteger ||
	*type1.GetIndirectType() != ExprTypeInteger)
      return FALSE;
  }

  // This will set this up as EXPR_ARRAY and set the data type to integer.
  return_type.SetIndirectType(ExprTypeInteger);

  // This defaults the type for each dimension to integer which is what I want.
  return_type.SetNumArrayDimensions(numDimensions);
  
  return TRUE;
}

// ExprValueType EVA_ArrBit ( EXPR_FUNC_ARGS )
//    is in /vobs/src/4gl/base/array/ArrayExprFuncs.cxx



ExprValueType EVA_ArrBitAnd1 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, arr1, arr2 );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr1.GetArrayId().IsValid() ||  !arr2.GetArrayId().IsValid())
    return ret;

  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr1.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr1.GetArrayId(), arr2.GetArrayId(),
					    EV_ARRAY_AND, ev_ExprSite);
    ret = result;
  }
  
  return ret;
}

ExprValueType EVA_ArrBitAnd2 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, val, arr );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr.GetArrayId().IsValid())
    return ret;
  
  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr.GetArrayId(), (int)val.GetValue(),
					    EV_ARRAY_AND, ev_ExprSite);
    ret = result;
  }

  return ret;
}

ExprValueType EVA_ArrBitAnd3 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, arr, val );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr.GetArrayId().IsValid())
    return ret;
  
  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr.GetArrayId(), (int)val.GetValue(),
					    EV_ARRAY_AND, ev_ExprSite);
    ret = result;
  }

  return ret;
}

ExprValueType EVA_ArrBitOr1 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, arr1, arr2 );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr1.GetArrayId().IsValid() ||  !arr2.GetArrayId().IsValid())
    return ret;

  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr1.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr1.GetArrayId(), arr2.GetArrayId(),
					    EV_ARRAY_OR, ev_ExprSite);
    ret = result;
  }

  return ret;
}

ExprValueType EVA_ArrBitOr2 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, val, arr );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr.GetArrayId().IsValid())
    return ret;
  
  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr.GetArrayId(), (int)val.GetValue(),
					    EV_ARRAY_OR, ev_ExprSite);
    ret = result;
  }
  
  return ret;
}

ExprValueType EVA_ArrBitOr3 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, arr, val );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr.GetArrayId().IsValid())
    return ret;
  
  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr.GetArrayId(), (int)val.GetValue(),
					    EV_ARRAY_OR, ev_ExprSite);
    ret = result;
  }
  
  return ret;
}

ExprValueType EVA_ArrBitXor1 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, arr1, arr2 );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr1.GetArrayId().IsValid() ||  !arr2.GetArrayId().IsValid())
    return ret;

  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr1.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr1.GetArrayId(), arr2.GetArrayId(),
					    EV_ARRAY_XOR, ev_ExprSite);
    ret = result;
  }

  return ret;
}

ExprValueType EVA_ArrBitXor2 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, val, arr );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr.GetArrayId().IsValid())
    return ret;
  
  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr.GetArrayId(), (int)val.GetValue(),
					    EV_ARRAY_XOR, ev_ExprSite);
    ret = result;
  }
  
  return ret;
}

ExprValueType EVA_ArrBitXor3 ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS3( result, arr, val );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);

  if (!arr.GetArrayId().IsValid())
    return ret;
  
  // Don't have to check the dimensions cause EVA_ArrBitOp_ReturnType
  // already made did that. Just set up the size of the result array
  // and call the existing array logical operator method
  ev_ArrayCoordinate maxOutputCoord(arr.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    result = result.GetArrayId().logical_operate(arr.GetArrayId(), (int)val.GetValue(),
					    EV_ARRAY_XOR, ev_ExprSite);
    ret = result;
  }
  
  return ret;
}


ExprValueType EVA_ArrBitComplement ( EXPR_FUNC_ARGS )
{
  EXTRACT_EXPR_FUNC_ARGS2( result, arr1 );
  extern ev_SiteNumber ev_ExprSite;

  // Initialization with BAD_FLOAT_NUMBER will result in the value looking
  // like an invalid array id, which is the default error condition I want.
  ExprValueType ret (BAD_FLOAT_NUMBER);
  
  if (!arr1.GetArrayId().IsValid())
    return ret;
  
  ev_ArrayCoordinate maxOutputCoord(arr1.GetArrayId().GetMaxCoord());
  if (result.GetArrayId().SetNumPoints(maxOutputCoord)) {
    for (ev_ArrayCoordIterator arrayIter(maxOutputCoord);
	 !arrayIter.Done(); arrayIter.Next()) {
      // Get integer value from the input array -- if it actually contains
      // float values, GetIntValue converts for us.
      int inputVal = arr1.GetArrayId().GetIntValue(arrayIter(), ev_ExprSite);

      // I can't use the existing array NOT operand because it is doing a "!"
      // operation instead of "~" -- not sure if that is really what it should
      // be doing but until someone complains I don't want to change the existing
      // behavior.
      result.GetArrayId().SetIntValue(~inputVal, arrayIter(), ev_ExprSite);
    }
    ret = result;
  }

  return ret;
}
