//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ArrayExprFuncs.cxx
// Created: Feb 24, 2009
// Description:
//   These functions were moved here from /vobs/src/4gl/base/expr/func_array.cxx
//   becasue they needed to be updated to use the new DataArrayIterator. The
//   "ReturnType" functions were left in func_array.cxx because they need token_type.
//

#include <expr_func.hxx>

#include <alloca.h>

#include "DataArrayIterator.hxx"

ExprValueType EVA_MakeArr1 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( result, num_points, value )

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    int NPoints = (int) num_points.GetValue();
    if (NPoints >= 0  &&  result.GetArrayId().SetNumPoints(NPoints)) {
        if (NPoints > 0) {
          // This iterator handles all the data types for us
          ev_DataArrayIterator iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
          double dval = value.GetValue();
          while (!iter.Done())
            iter.setCurrentValue(dval);
        }
        
	ret = result;
    }
    return ret;
}



ExprValueType EVA_MakeArr2 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS4( result, num_points, value, index_step );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    int NPoints = (int) num_points.GetValue();
    if (NPoints >= 0  &&  result.GetArrayId().SetNumPoints(NPoints)) {
	result.GetArrayId().SetIndexStep (index_step.GetValue());

        ev_ArrayFloat internalIndexValForZero =
                            result.GetArrayId().GetIndexType().ConvertValueToInternal(0.0);
        result.GetArrayId().SetIndexOffset(internalIndexValForZero);
        
        if (NPoints > 0) {
          // This iterator handles all the data types for us
          ev_DataArrayIterator iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
          double dval = value.GetValue();
          while (!iter.Done())
            iter.setCurrentValue(dval);
        }

	ret = result;
    }

    return ret;
}




ExprValueType EVA_MakeArr3( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( result, NPoints, points );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;
    
    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    // Set the number of points, if we allocated, copy the data
    if (result.GetArrayId().SetNumPoints(NPoints)) {

	// This iterator handles all the data types for us
        ev_DataArrayIterator iter1(*result.GetArrayId().GetDataArray(), ev_ExprSite);
        for (int i = 0; i < NPoints; i++)
          iter1.setCurrentValue(points[i]->GetValue());

	ret = result;
    }

    return ret;
}



ExprValueType EVA_MakeArr4( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( result );
    // This function makes an empty array and since the array type was 
    // already set in the function table to SCALAR[INTEGER] there is nothing
    // to do. Note that there is no way to use this function to create
    // an empty array with some other type because the presence of arguments
    // implies the array is not empty. If an empty array with a different
    // data or index type is wanted, then use "SimpleArray".
    
    return result;
}




ExprValueType EVA_MakeArr5( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( result, numArrays, evt_arrays );
    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    int iter, i, dim;

    // Get the array IDs for all the ExprValueTypes passed in
    ev_ArrayId **arrays = (ev_ArrayId**) alloca( sizeof(ev_ArrayId*) * numArrays );
    for( iter=0; iter < numArrays; iter++ ) {
	arrays[iter] = &( evt_arrays[iter]->GetArrayId() );
    }

    // Get the maximum coordinate
    ev_ArrayCoordinate old_max_coord = arrays[0]->GetMaxCoord();

    // Get the number of dimensions
    int numOrgDimensions = arrays[0]->GetNumDimensions();
    int numNewDimensions = numOrgDimensions + 1;
    if (numOrgDimensions <= 0)
        return ret;

    // Test all the arrays to be sure they match and are good
    if( !arrays[0]->IsValid() ) return ret;
    for( iter=1; iter < numArrays; iter++ ) {
	if( !arrays[iter]->IsValid() ||
		old_max_coord != arrays[iter]->GetMaxCoord() )
	    return ret;

	// Test the dimensions of each array
	for( dim = 0; dim < numOrgDimensions; dim++ ) {
	    if (arrays[iter]->GetNumPoints(dim) != arrays[0]->GetNumPoints(dim)  ||
		    arrays[iter]->GetIndexStep(dim).GetValue() != arrays[0]->GetIndexStep(dim).GetValue()  ||
		    arrays[iter]->GetIndexOffset(dim).GetValue() != arrays[0]->GetIndexOffset(dim).GetValue())
		return ret;
	}
    }

    // Our new array will have one more dimension than the original arrays.
    ev_ArrayCoordinate maxCoord;
    maxCoord.SetNumDimensions(numNewDimensions);

    // The first coordinate is the new dimension we are creating and max coords
    // are one less than size of that dimension.
    maxCoord.SetCoord(0, numArrays - 1);
    for (dim = 0; dim < numNewDimensions; dim++)
        maxCoord.SetCoord(dim+1, arrays[0]->GetNumPoints(dim) - 1);
    
    if (maxCoord.IsValid()  &&  result.GetArrayId().SetNumPoints(maxCoord)) {
        // Set the results index steps/offsets to match the input. The new dimension 
        // is the first one and index step/offset doesn't need to be set.
        for (dim = 0; dim < numOrgDimensions; dim++) {
	    result.GetArrayId().SetIndexStep(arrays[0]->GetIndexStep(dim).GetValue(), dim + 1);
	    result.GetArrayId().SetIndexOffset(arrays[0]->GetIndexOffset(dim).GetValue(), dim + 1);
        }
      
        // Now make a coord for iteration of the new data arrays - it does not contain
        // the last dimension.
        ev_ArrayCoordinate maxDataCoord(maxCoord);
        maxDataCoord.SetNumDimensions(numOrgDimensions);

        // This is how we will access each of the old arrays
        ev_ArrayCoordinate oldDataCoord;
        oldDataCoord.SetNumDimensions(numOrgDimensions-1);

        for (ev_ArrayCoordIterator Iter(maxDataCoord); !Iter.Done(); Iter.Next()) {

            // The old array coordinate does not include the first dimension
            // of the new array coordinate. The coordinate of the first dimension
            // determines which of the old arrays we are currently copying.
            for (i = 1; i < numOrgDimensions; i++)
                oldDataCoord.SetCoord(i - 1, Iter()[i]);

            int numPoints = maxCoord[numNewDimensions - 1] +1;
            ev_DataArrayIterator iterNew(*result.GetArrayId().GetDataArray(), 
                                         Iter(), numPoints, ev_ExprSite);
            ev_ConstDataArrayIterator iterOld(*(arrays[Iter()[0]]->GetDataArray()),
                                              oldDataCoord, numPoints, ev_ExprSite);
            while(!iterNew.Done() &&  !iterOld.Done())
              iterNew.setCurrentValue(iterOld.getCurrentValue());
        }
        
        ret = result;
    }
    
    return ret;
}


ExprValueType EVA_MakeIntArr1 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( result, num_points, value );

     // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    int NPoints = (int) num_points.GetValue();
    if (NPoints >= 0  &&  result.GetArrayId().SetNumPoints(NPoints)) {

        // If we already created an integer array, then nothing to do
        // Otherwise we must want IntForFloat...
        if (!result.GetArrayId().HasIntegerData())
            result.GetArrayId().SetIntForFloat();

        if (NPoints > 0) {
            ev_ArrayInt *iarr = result.GetArrayId().GetIntArray (ev_ExprSite);
            if (iarr != NULL) {
              ev_ArrayInt ivalue = value.GetIntValue(EXPR_NONE);
              for (int ii = 0; ii < NPoints; ii++)
                iarr[ii] = ivalue;
            }
        }
        
	ret = result;
    }
    return ret;
}


ExprValueType EVA_MakeIntArr2( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( result, NPoints, values );

     // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    if (result.GetArrayId().SetNumPoints(NPoints)) {
        // If we already created an integer array, then nothing to do
        // Otherwise we must want IntForFloat...
        if (!result.GetArrayId().HasIntegerData())
            result.GetArrayId().SetIntForFloat();

	ev_ArrayInt *iarr = result.GetArrayId().GetIntArray (ev_ExprSite);
	if (iarr != NULL) {
          for (int i = 0; i < NPoints; i++) {
	    iarr[i] = (ev_ArrayInt)(values[i]->GetIntValue(EXPR_NONE));
          }
        }

	ret = result;
    }
    return ret;
}



ExprValueType EVA_MakeUintArr1 ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( result, NPoints, values );

     // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    if (result.GetArrayId().SetNumPoints(NPoints)) {

      ev_ArrayUnsigned *uarr = result.GetArrayId().GetUnsignedArray (ev_ExprSite);
      if (uarr != NULL) {
        for (int ii = 0; ii < NPoints; ii++)
          uarr[ii] = values[ii]->GetUnsignedValue();

        ret = result;
      }
    }

    return ret;
}


ExprValueType EVA_ConcatArr( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( result, numArrays, evt_arrays );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    int iter, i;

    // Get the array IDs for all the ExprValueTypes passed in
    ev_ArrayId **arrays = (ev_ArrayId**) alloca( sizeof(ev_ArrayId*) * numArrays );
    for( iter=0; iter < numArrays; iter++ ) {
	arrays[iter] = &( evt_arrays[iter]->GetArrayId() );
        if (!arrays[iter]->IsValid())
            return ret;
    }

    int numDimensions = arrays[0]->GetNumDimensions();
    if (numDimensions <= 0)
        return ret;

    // We already know that the data and index types are compatible and that they
    // have the same dimensions because we specified SAMEARRAY in the function table.
    // But make sure all the index steps/offsets are equal. All the array sizes must
    // match except for the last size -- because we are concatenting that one does
    // not need to be the same -- the resulting size will be the sum of the size of
    // all the arrays being concatenated. 
    for (i = 1; i < numArrays; i++)
      for (int dim = 0; dim < (numDimensions - 1); dim++)
	if (arrays[i]->GetNumPoints(dim) != arrays[0]->GetNumPoints(dim)  ||
	    arrays[i]->GetIndexStep(dim).GetValue() != arrays[0]->GetIndexStep(dim).GetValue()  ||
	    arrays[i]->GetIndexOffset(dim).GetValue() != arrays[0]->GetIndexOffset(dim).GetValue())
	  return ret;
    
    // The size of the last dimension of our new array is the sum of the last
    // dimension  of all the original arrays.
    int newLastDimSize = 0;
    for (i = 0; i < numArrays; i++)
      newLastDimSize += arrays[i]->GetNumPoints(numDimensions - 1);
    ev_ArrayCoordinate newMaxCoord(arrays[0]->GetMaxCoord());
    newMaxCoord.SetCoord(numDimensions-1, newLastDimSize-1);

    if (newMaxCoord.IsValid()  &&  result.GetArrayId().SetNumPoints(newMaxCoord)) {
        // Set the results index steps/offsets to match the input.
        for (int dim = 0; dim < numDimensions; dim++) {
	  result.GetArrayId().SetIndexStep(arrays[0]->GetIndexStep(dim).GetValue(), dim + 1);
	  result.GetArrayId().SetIndexOffset(arrays[0]->GetIndexOffset(dim).GetValue(), dim + 1);
        }
      
	// Iterate each of the original arrays in turn and copy their data into the
	// new array.
        ev_DataArrayIterator newArrayIter(*result.GetArrayId().GetDataArray(), 
                                          ev_ExprSite);
	for (i = 0; i < numArrays; i++) {
	  ev_ConstDataArrayIterator Iter(*(arrays[i]->GetDataArray()), ev_ExprSite);
          while (!Iter.Done()) {
	    newArrayIter.setCurrentValue(Iter.getCurrentValue());
	  }
	}
        ret = result;
    }
    
    return ret;
}



ExprValueType EVA_RampArr1 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS5( result, num_points, start, stop, reso );

     // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    // D. Snitily - 10/99 - update to handle ramp with negative slope
    // make sure the start, stop and resolution are consistent
    if (start.GetValue() < stop.GetValue()) {
      // then resolution must be positive
      if (reso.GetValue() < 0)
	return ret;
    }
    else if (start.GetValue() > stop.GetValue()) {
      // then resolution must be negative
      if (reso.GetValue() > 0)
	return ret;
    }
    else // start == stop
      return ret;
    
    int NPoints = (int) num_points.GetValue();
    if (NPoints > 0  &&  result.GetArrayId().SetNumPoints(NPoints)) {
        if (start.GetValue() < stop.GetValue()) {
	  result.GetArrayId().SetMin(start.GetValue());
	  result.GetArrayId().SetMax(stop.GetValue());
	}
	else {
	  result.GetArrayId().SetMin(stop.GetValue());
	  result.GetArrayId().SetMax(start.GetValue());
	}

        // D. Snitily - 9/98 - change these to double to correct some round off
        // error problems in calculating the array values (as per Archie Kim).
	double offset = reso.GetValue();  // will be negative for downward sloping ramps
	double value = start.GetValue();
	double end = stop.GetValue();
        
        ev_DataArrayIterator iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
        while (!iter.Done()) {
            iter.setCurrentValue(value);
	    value += offset;
	    if (start.GetValue() < stop.GetValue()) {
	      if (value > end)
		value = start.GetValue();
	    }
	    else {
	      if (value < end)
		value = start.GetValue();
	    }
     	}
	ret = result;
    }
    return ret;
}



inline static int BitArrayFitsInShmem(unsigned int bits, unsigned int extra,
		unsigned int type_size) {
	return ( ( ( (unsigned long long) type_size ) << bits ) +
		( type_size * extra ) ) < shmptr::largest_size();
}

// Find the max number of bits:  log2(memory/size of cell)
//const int EVA_MaxRampBits = int( log( shmptr::largest_size() / sizeof(ev_ArrayFloat) ) / log(2) ); 
#define MAX_RAMP_BITS 31

ExprValueType EVA_RampBitsArr1( EXPR_FUNC_ARGS ) 
{
    EXTRACT_EXPR_FUNC_ARGS2( result, NumBits );

    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    // Make an integer copy of the number of bits
    int num_bits = (int)NumBits.GetValue();

    // Check that it's in bounds and fits in memory... 32 bytes of overhead is just a guess
    if ( num_bits < 0 || !BitArrayFitsInShmem( num_bits, 0, sizeof(ev_ArrayFloat) ) ) {

	// Find the maximum number of bits
       int MaxRampBits = int( log( (double)( shmptr::largest_size() - 32 ) / sizeof(ev_ArrayFloat) ) / log(2.0) ); 

	// Throw an error about the number of bits
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_RAMP_BITS_BITS", num_bits, MaxRampBits);

	return ret;
    }

    // Find out how many values we need to make
    unsigned int num_vals = 1ul << num_bits; 
    unsigned int max_val = num_vals - 1; 

    // Set the number of points as well as the max and min
    result.GetArrayId().SetNumPoints( num_vals );
    result.GetArrayId().SetMin( 0 );
    result.GetArrayId().SetMax( max_val );

    // Fill the array
    unsigned int off = 0;
    ev_DataArrayIterator iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    while (!iter.Done()) {
      iter.setCurrentValue(double(off++));
    }

    // Set the return value to the result
    ret = result;

    // Return it
    return ret;
}

ExprValueType EVA_RampBitsArr2( EXPR_FUNC_ARGS ) 
{
    EXTRACT_EXPR_FUNC_ARGS4( result, NumBits, PreCodes, PostCodes );
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    // Make an integer copy of the args
    int num_bits = (int)NumBits.GetValue();
    int pre_codes = (int)PreCodes.GetValue();
    int post_codes = (int)PostCodes.GetValue();

    // Check that it's in bounds
    // 20 bits is the last sane number we can deal with due to shared memory/patterns
    if ( num_bits < 0 || num_bits > MAX_RAMP_BITS || pre_codes < 0 || post_codes < 0 ||
	 !BitArrayFitsInShmem( num_bits, pre_codes+post_codes, sizeof(ev_ArrayFloat) ) ) {

	// Find the maximum number of bits
       int MaxRampBits = int( log( (double)( shmptr::largest_size() - 32 ) / sizeof(ev_ArrayFloat) ) / log(2.0) ); 
	if ( num_bits > MaxRampBits ) {
	    // Throw an error about the number of bits
	    Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_RAMP_BITS_BITS", num_bits, MaxRampBits);
	} else {
	    unsigned int MaxCodes = ( shmptr::largest_size() / sizeof(ev_ArrayFloat) ) - ( 1ul << MaxRampBits );

	    // Throw an error about the postcodes
	    Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_RAMP_BITS_CODES", num_bits, pre_codes, 
			  post_codes, MaxCodes);
	}

	return ret;
    }

    // Find out how many values we need to make
    unsigned int num_vals = ( 1ul << num_bits ) + pre_codes + post_codes; 
    unsigned int max_val = ( 1ul << num_bits ) - 1; 
    ev_ArrayFloat max_val_d = (ev_ArrayFloat) max_val; 

    // Set the number of points as well as the max and min
    result.GetArrayId().SetNumPoints( num_vals );
    result.GetArrayId().SetMin( 0 );
    result.GetArrayId().SetMax( max_val );

    // Get the internal array
    unsigned int off = 0;
    ev_DataArrayIterator iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    while (!iter.Done()) {

      // Start with precodes
      for ( off = 0; off < pre_codes; off++ ) {
	iter.setCurrentValue(0.0); // 0 float constant
      }

      // Fill the array (Note: This is basicly a while statement with an initialization)
      for ( off = 0; off <= max_val; ) {
	iter.setCurrentValue((double)off++);
      }

      // End off with postcodes
      for ( off = 0; off < post_codes; off++ ) {
	iter.setCurrentValue((double)max_val_d); // 0 float constant
      }
    }

    // Set the return value to the result
    ret = result;

    // Return it
    return ret;
}


// EVA_OnesCompArr: Do a one's complement of the array, this will result in an integer
// operation (in the original type of the array.)  So beware, if you put in an array in
// mV, it'll truncate to V and you'll have a bunch of 0s for input values.

ExprValueType EVA_OnesCompArr( EXPR_FUNC_ARGS ) 
{
    EXTRACT_EXPR_FUNC_ARGS3( result, Arr, Bits );
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    int bits = int( Bits.GetValue() );

    // Bail out if we don't have a valid array or too many bits
    if ( !Arr.GetArrayId().IsValid() || bits > 32 || bits < 1 ) {

	// Throw an error about the number of bits
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_COMP_ARR_BITS", bits, 1, 32);
	return ret;
    }

    // Build the mask
    unsigned int longMask;
    if ( bits == 32 ) {
	longMask = 0xffffffff;
    } else {
	longMask = ( 1 << bits ) - 1;
    }

    // Copy the attributes of the data array
    result.GetArrayId().CopyAttrs( Arr.GetArrayId() );

    // Walk the array
    ev_ConstDataArrayIterator iterOld(*Arr.GetArrayId().GetDataArray(), ev_ExprSite);
    ev_DataArrayIterator iterNew(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    while (!iterOld.Done()  &&  !iterNew.Done()) {
      unsigned32 inputVal = iterOld.getCurrentBits();

      // Perserve TR_NO_INTs and TR_MULTI_INTs, TR_NO_FLOAT and TR_MULTI_FLOAT
      if( inputVal != TR_NO_INT && inputVal != TR_MULTI_INT  && 
          inputVal != TR_NO_FLOAT  &&  inputVal != TR_MULTI_FLOAT) {
        inputVal = ( ~inputVal ) & longMask;
      }

      // Store it in the new array
      iterNew.setCurrentBits(inputVal);
    }

    // Set the return value
    ret = result;

    // Return it
    return ret;
}

// EVA_TwosCompArr: Do a two's complement of the array, this will result in an integer
// operation (in the original type of the array.)  So beware, if you put in an array in
// mV, it'll truncate to V and you'll have a bunch of 0s for input values.

ExprValueType EVA_TwosCompArr( EXPR_FUNC_ARGS ) 
{
    EXTRACT_EXPR_FUNC_ARGS3( result, Arr, Bits );
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    int bits = int( Bits.GetValue() );

    // Bail out if we don't have a valid array or too many bits
    if ( !Arr.GetArrayId().IsValid() || bits > 32 || bits < 1 ) {

	// Throw an error about the number of bits
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_COMP_ARR_BITS", bits, 1, 32);
	return ret;
    }

    unsigned int longMask;
    unsigned int longCtr;

    // Build the mask
    if ( bits == 32 ) {
	longMask = 0xffffffff;
    } else {
	longMask = ( 1 << bits ) - 1;
    }

    // Build the centerpoint
    longCtr = 1 << ( bits - 1 );

    // Copy the attributes of the data array
    result.GetArrayId().CopyAttrs( Arr.GetArrayId() );

    // Walk the array
    ev_ConstDataArrayIterator iterOld(*Arr.GetArrayId().GetDataArray(), ev_ExprSite);
    ev_DataArrayIterator iterNew(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    while (!iterOld.Done()  &&  !iterNew.Done()) {
      unsigned32 inputVal = iterOld.getCurrentBits();

      // Perserve TR_NO_INTs and TR_MULTI_INTs, TR_NO_FLOAT and TR_MULTI_FLOAT
      if( inputVal != TR_NO_INT && inputVal != TR_MULTI_INT  && 
          inputVal != TR_NO_FLOAT  &&  inputVal != TR_MULTI_FLOAT) {
        inputVal = ( inputVal + longCtr ) & longMask;
      }

      // Store it in the new array
      iterNew.setCurrentBits(inputVal);
    }

    // Set the return value
    ret = result;

    // Return it
    return ret;
}


ExprValueType EVA_SpreadArr( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( result, Arr, Spread );
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    int spread = int( Spread.GetValue() );

    if ( spread < 1 || Arr.GetArrayId().GetNumDimensions() > 1 ) {

	// Throw an error about too many dimensions (>1)
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_SPREAD_ARR_DIM");

	return ret;
    }

    if ( !BitArrayFitsInShmem( 0, Arr.GetArrayId().GetNumPoints() * spread, sizeof(ev_ArrayFloat) ) ) {

	// Find the maximum number of bits
	int MaxSpread = int( ( shmptr::largest_size() / sizeof(ev_ArrayFloat) ) / Arr.GetArrayId().GetNumPoints() ); 

	// Throw an error about too many dimensions (>1)
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_SPREAD_ARR", spread, MaxSpread);

	return ret;
    }

    // Get the maximum source coordinate
    ev_ArrayCoordinate maxInputCoord( Arr.GetArrayId().GetMaxCoord() );

    // Copy the attributes of the data array
    result.GetArrayId().CopyAttrs( Arr.GetArrayId() );

    // Set the number of points
    result.GetArrayId().SetNumPoints( Arr.GetArrayId().GetNumPoints() * spread );

    // Walk the array
    ev_ConstDataArrayIterator iterIn(*Arr.GetArrayId().GetDataArray(), ev_ExprSite);
    ev_DataArrayIterator iterResult(*result.GetArrayId().GetDataArray(),
                                    ev_ExprSite);
    while (!iterIn.Done()) {
        double currentInVal = iterIn.getCurrentValue();
	for (int spiter = 0 ; spiter < spread; spiter++) {
	    // Store it in the new array
          iterResult.setCurrentValue(currentInVal);
	}
    }

    // Set the return value
    ret = result;

    // Return it
    return ret;
}

#define EVa_2PI		(2 * M_PI)

ExprValueType EVA_SineArr1 ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS5_VA( result, num_points, duration, min, max, NumTones, evt_freqs );

     // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    int NPoints = (int) num_points.GetValue();
    if (NPoints > 0  &&  result.GetArrayId().SetNumPoints (NPoints)) {
        double Wp = duration.GetValue() / NPoints;
	result.GetArrayId().SetIndexStep (Wp);

#define EVa_MaxNumberSets	256

	// Be sure we're safe as this function uses fixed sized arrays
	if( NumTones > EVa_MaxNumberSets ) {
	    Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_FUNC_EXCEED", EVa_MaxNumberSets,
		"frequencies", "SineArray", NumTones );
	    return ret;
	}

	ret = result;
						/* lets get the tone amplitudes and frequencies */
	double FullRange = max.GetValue() - min.GetValue();
	double HalfRange = FullRange / 2.0;
	double FullOffset = min.GetValue() + (FullRange / 2.0);
	double min_value = FullOffset - (HalfRange / NumTones);
	double max_value = FullOffset + (HalfRange / NumTones);

						/* Now, lets build the waveform */
	double Multi = (max_value - min_value) / 2.0;	/* 2.0 represents the -1.0 to 1.0 range of the sin function */
	double RStep[EVa_MaxNumberSets];
	double PhaseStep = M_PI / NumTones;
	double PhaseOffset[EVa_MaxNumberSets];
	double SineXOverX[EVa_MaxNumberSets];
	int tone;
						/* Calculate the phase and Sine X over X compensation */
	for (tone = 0; tone < NumTones; tone++) {
	    const double freq = evt_freqs[tone]->GetValue();
	    RStep[tone] = EVa_2PI * Wp * freq;
	    PhaseOffset[tone] = 0.0 - ((tone * tone) * PhaseStep);
	    double XValue = M_PI * freq * Wp;
	    SineXOverX[tone] = XValue / sin (XValue);
	}
	double MinVal = TR_NO_FLOAT;
	double MaxVal = -TR_NO_FLOAT;

						/* Calculate the sine wave portion. I'm doing this in the time domain
						   so I don't have to worry about power of two issues. It makes for
						   a much friendlier use model. */

        ev_DataArrayIterator Iter1(*result.GetArrayId().GetDataArray(), ev_ExprSite);
	int ii = 0;
	for (ii = 0; ii < NPoints && !Iter1.Done(); ii++) {
	    double Val = 0.0;
	    for (tone = 0; tone < NumTones; tone++)
		Val += (sin (ii * RStep[tone] + PhaseOffset[tone]) * Multi * SineXOverX[tone]);
	    Iter1.setCurrentValue(Val);
	    if (Val > MaxVal)
		MaxVal = Val;
	    if (Val < MinVal)
		MinVal = Val;
	}
						/* Now compensate the waveform to best fit the original amplitude
						   and add the user's offset */
	double Factor = (fabs (MinVal) > fabs (MaxVal)) ? HalfRange / fabs (MinVal) : HalfRange / fabs (MaxVal);
	MinVal = (Factor * MinVal) + FullOffset;
	MaxVal = (Factor * MaxVal) + FullOffset;

        ev_DataArrayIterator Iter2(*result.GetArrayId().GetDataArray(), ev_ExprSite);
        ev_DataArrayIterator Iter3(*result.GetArrayId().GetDataArray(), ev_ExprSite);
	for (ii = 0; ii < NPoints && !Iter2.Done(); ii++)
	    Iter2.setCurrentValue((Factor * Iter3.getValue(ii)) + FullOffset);
	result.GetArrayId().SetMin(MinVal);
	result.GetArrayId().SetMax(MaxVal);
    }
    return ret;
}

ExprValueType EVA_SineArr2 ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3_VA( result, num_points, duration, NumParams, evt_mmf );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    int NPoints = (int) num_points.GetValue();
    if (NPoints > 0  &&  result.GetArrayId().SetNumPoints(NPoints)) {

        double Wp = duration.GetValue() / NPoints;
	result.GetArrayId().SetIndexStep (Wp);

#define EVa_MaxNumberSets	256

    	int NumTones = NumParams / 3;

	// Be sure we're safe as this function uses fixed sized arrays
	if( NumTones > EVa_MaxNumberSets ) {
	    Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_FUNC_EXCEED", EVa_MaxNumberSets,
		"min/max/freq sets", "SineArray", NumTones );
	    return ret;
	}

	ret = result;

						/* lets get the tone amplitudes and frequencies */
    	double Min[EVa_MaxNumberSets];
    	double Max[EVa_MaxNumberSets];
    	double Freq[EVa_MaxNumberSets];

	int tone = 0;
	int arg = 0;
	for (tone = 0; tone < NumTones; tone++) {
	    Min[tone] = evt_mmf[arg++]->GetValue();
	    Max[tone] = evt_mmf[arg++]->GetValue();
	    Freq[tone] = evt_mmf[arg++]->GetValue();
	}

						/* Now, lets build the waveform */
	double RStep[EVa_MaxNumberSets];
	double Multi[EVa_MaxNumberSets];
	double PhaseOffset[EVa_MaxNumberSets];
	double SineXOverX[EVa_MaxNumberSets];

	double PhaseStep = M_PI / NumTones;
	double min_total = 0.0;
	double max_total = 0.0;
						/* Calculate gain, phase and Sine X over X compensation */
	for (tone = 0; tone < NumTones; tone++) {
	    RStep[tone] = EVa_2PI * Wp * Freq[tone];
	    Multi[tone] = (Max[tone] - Min[tone]) / 2.0;	/* 2.0 is the sum of -1.0 to 1.0 returned from sin () */
	    min_total += Min[tone];
	    max_total += Max[tone];
	    PhaseOffset[tone] = 0.0 - ((tone * tone) * PhaseStep);
	    double XValue = M_PI * Freq[tone] * Wp;
	    SineXOverX[tone] = XValue / sin (XValue);
	}
 	double FullOffset = min_total + ((max_total - min_total) / 2.0);

	double MinVal = TR_NO_FLOAT;
	double MaxVal = -TR_NO_FLOAT;

        ev_DataArrayIterator Iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
	for (int ii = 0; ii < NPoints && !Iter.Done(); ii++) {
	    double Val = 0.0;
	    for (tone = 0; tone < NumTones; tone++)
		Val += ((sin (ii * RStep[tone] + PhaseOffset[tone])) * SineXOverX[tone] * Multi[tone]);
	    Val += FullOffset;
	    if (Val > MaxVal)
		MaxVal = Val;
	    if (Val < MinVal)
		MinVal = Val;
	    Iter.setCurrentValue(Val);
	}
	result.GetArrayId().SetMin(MinVal);
	result.GetArrayId().SetMax(MaxVal);
    }

    return ret;
}


ExprValueType EVA_SineArr3 ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS6_VA( result, num_points, duration, filter_freq, min, max, NumTones, evt_freqs );
    
    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    int NPoints = (int) num_points.GetValue();
    if (NPoints > 0  &&  result.GetArrayId().SetNumPoints (NPoints)) {
        double Wp = duration.GetValue() / NPoints;
	result.GetArrayId().SetIndexStep (Wp);

#define EVa_MaxNumberSets	256
	// Be sure we're safe as this function uses fixed sized arrays
	if( NumTones > EVa_MaxNumberSets ) {
	    Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_FUNC_EXCEED", EVa_MaxNumberSets,
		"frequencies", "SineArray", NumTones );
	    return ret;
	}

	ret = result;

						/* lets get the tone amplitudes and frequencies */
    	double Freq[EVa_MaxNumberSets];
    	const ExprValueType *temp = NULL;

	double FullRange = max.GetValue() - min.GetValue();
	double HalfRange = FullRange / 2.0;
	double FullOffset = min.GetValue() + (FullRange / 2.0);
	double min_value = FullOffset - (HalfRange / NumTones);
	double max_value = FullOffset + (HalfRange / NumTones);
	
	int tone = 0;
    	for (tone = 0; tone < NumTones; tone++) {
    	    Freq[tone] = evt_freqs[tone]->GetValue();
    	}
						/* Now, lets build the waveform */
	double RStep[EVa_MaxNumberSets];
	for (tone = 0; tone < NumTones; tone++) {
	    RStep[tone] = EVa_2PI * Wp * Freq[tone];
	}
	double Multi = (max_value - min_value) / 2.0;	/* 2.0 represents the -1.0 to 1.0 range of the sin function */
	double PhaseStep = M_PI / NumTones;
	double PhaseOffset[EVa_MaxNumberSets];
	double SineXOverX[EVa_MaxNumberSets];
	double FilterWp = 1.0 / filter_freq.GetValue();
	
	for(int i = 0 ; i < EVa_MaxNumberSets ; ++i)
		SineXOverX[i] = 0.0;
	
						/* Calculate the phase and Sine X over X compensation */
	for (tone = 0; tone < NumTones; tone++) {
	    PhaseOffset[tone] = 0.0 - ((tone * tone) * PhaseStep);
	    double XValue = M_PI * Freq[tone] * FilterWp;

	    SineXOverX[tone] = XValue / sin (XValue);
	}
                                                /* The final amplitude for filter compensation will most likely be
                                                   greater than the original amplitude in order to compensate for
                                                   the energy lost in the filter. Since the multitone normalization
                                                   below will adjust the waveform in an unknown way, we store off the
                                                   compensation of one tone and then adjust all tones to be relative
                                                   to it so we can add the overall adjust compensation after the level
                                                   compensation below. */
        double FinalSineX = SineXOverX[0];
        for (tone = 0; tone < NumTones; tone++)
            SineXOverX[tone] = 1.0 + (SineXOverX[tone] - FinalSineX);
	double MinVal = TR_NO_FLOAT;
	double MaxVal = -TR_NO_FLOAT;

						/* Calculate the sine wave portion. I'm doing this in the time domain
						   so I don't have to worry about power of two issues. It makes for
						   a much friendlier use model. */

        ev_DataArrayIterator Iter1(*result.GetArrayId().GetDataArray(), ev_ExprSite);
	int ii = 0;
	for (ii = 0; ii < NPoints  &&  !Iter1.Done(); ii++) {
	    double Val = 0.0;
	    for (tone = 0; tone < NumTones; tone++)
		Val += (sin (ii * RStep[tone] + PhaseOffset[tone]) * Multi * SineXOverX[tone]);
	    Iter1.setCurrentValue(Val);
	    if (Val > MaxVal)
		MaxVal = Val;
	    if (Val < MinVal)
		MinVal = Val;
	}
						/* Now compensate the waveform to best fit the original amplitude
						   and add the user's offset */
	double Factor = (fabs (MinVal) > fabs (MaxVal)) ? HalfRange / fabs (MinVal) : HalfRange / fabs (MaxVal);
	MinVal = (Factor * MinVal * FinalSineX) + FullOffset;
	MaxVal = (Factor * MaxVal * FinalSineX) + FullOffset;
        ev_DataArrayIterator Iter2(*result.GetArrayId().GetDataArray(), ev_ExprSite);
        ev_DataArrayIterator Iter3(*result.GetArrayId().GetDataArray(), ev_ExprSite);
	for (ii = 0; ii < NPoints &&  !Iter2.Done(); ii++)
	    Iter2.setCurrentValue((Factor * Iter3.getValue(ii) * FinalSineX) + FullOffset);
	result.GetArrayId().SetMin(MinVal);
	result.GetArrayId().SetMax(MaxVal);
    }
    return ret;
}


ExprValueType EVA_SineArr4 ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS4_VA( result, num_points, duration, filter_freq, NumParams, evt_mmf );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    int NPoints = (int) num_points.GetValue();
    if (NPoints > 0  &&  result.GetArrayId().SetNumPoints(NPoints)) {

        double Wp = duration.GetValue() / NPoints;
	result.GetArrayId().SetIndexStep (Wp);

    	int NumTones = NumParams / 3;

#define EVa_MaxNumberSets	256
	// Be sure we're safe as this function uses fixed sized arrays
	if( NumTones > EVa_MaxNumberSets ) {
	    Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_FUNC_EXCEED", EVa_MaxNumberSets,
		"min/max/freq sets", "SineArray", NumTones );
	    return ret;
	}

	ret = result;

						/* lets get the tone amplitudes and frequencies */
    	double Min[EVa_MaxNumberSets];
    	double Max[EVa_MaxNumberSets];
    	double Freq[EVa_MaxNumberSets];

	int tone = 0;
	int arg = 0;
	for (tone = 0; tone < NumTones; tone++) {
	    Min[tone] = evt_mmf[arg++]->GetValue();
	    Max[tone] = evt_mmf[arg++]->GetValue();
	    Freq[tone] = evt_mmf[arg++]->GetValue();
	}
						/* Now, lets build the waveform */
	double RStep[EVa_MaxNumberSets];
	double Multi[EVa_MaxNumberSets];
	double PhaseOffset[EVa_MaxNumberSets];
	double SineXOverX[EVa_MaxNumberSets];

	double PhaseStep = M_PI / NumTones;
	double min_total = 0.0;
	double max_total = 0.0;
	double FilterWp = 1.0 / filter_freq.GetValue();
						/* Calculate gain, phase and Sine X over X compensation */
	for (tone = 0; tone < NumTones; tone++) {
	    RStep[tone] = EVa_2PI * Wp * Freq[tone];
	    Multi[tone] = (Max[tone] - Min[tone]) / 2.0;	/* 2.0 is the sum of -1.0 to 1.0 returned from sin () */
	    min_total += Min[tone];
	    max_total += Max[tone];
	    PhaseOffset[tone] = 0.0 - ((tone * tone) * PhaseStep);
	    double XValue = M_PI * Freq[tone] * FilterWp;
	    SineXOverX[tone] = XValue / sin (XValue);
	}
 	double FullOffset = min_total + ((max_total - min_total) / 2.0);

	double MinVal = TR_NO_FLOAT;
	double MaxVal = -TR_NO_FLOAT;

        ev_DataArrayIterator Iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
	for (int ii = 0; ii < NPoints  &&  !Iter.Done(); ii++) {
	    double Val = 0.0;
	    for (tone = 0; tone < NumTones; tone++)
		Val += (sin (ii * RStep[tone] + PhaseOffset[tone]) * SineXOverX[tone] * Multi[tone]);
	    Val += FullOffset;
	    if (Val > MaxVal)
		MaxVal = Val;
	    if (Val < MinVal)
		MinVal = Val;
            Iter.setCurrentValue(Val);
	}
	result.GetArrayId().SetMin(MinVal);
	result.GetArrayId().SetMax(MaxVal);
    }

    return ret;
}


ExprValueType EVA_SineSweep ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS8( result, num_setup_points, num_points, sample_freq, min, max,
	start_freq, stop_freq );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    double StartFreq = (start_freq.GetValue() <= stop_freq.GetValue()) ? start_freq.GetValue() : stop_freq.GetValue();
    double StopFreq = (start_freq.GetValue() > stop_freq.GetValue()) ? start_freq.GetValue() : stop_freq.GetValue();

    if (StopFreq > (sample_freq.GetValue() / 2.0)) {
	EV_WARNING4 (FALSE, "SineSweep (%sHz, %sHz @ %sHz) - Sweep of frequency greater than nyquist (%sHz)",
		feng (StartFreq, 0), feng (StopFreq, 0), feng (sample_freq.GetValue(), 0), feng (sample_freq.GetValue() / 2.0, 0));
	return ret;
    }

    int NumSetup = (int) num_setup_points.GetValue();
    int NumPoints = (int) num_points.GetValue();
    
    if (!result.GetArrayId().SetNumPoints(NumPoints + NumSetup))
        return ret;

    result.GetArrayId().SetIndexStep (1 / sample_freq.GetValue());
    
    ev_DataArrayIterator Iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    if (Iter.Done()) return ret;

    ret = result;

    double Ratio1 = (-2.0 * M_PI * StartFreq) / sample_freq.GetValue();
    double Multi = (max.GetValue() - min.GetValue()) / 2;
    int ii = 0;
    for (ii = 0; ii < NumSetup; ii++) {
        Iter.setCurrentValue(((sin ((NumSetup - ii) * Ratio1) + 1.0) * Multi) + min.GetValue());
    }

    double Delta = StopFreq - StartFreq;
    double Ratio2 = Delta / ((NumPoints - 1) * sample_freq.GetValue());
    double Ratio3 = (2.0 * StartFreq) / sample_freq.GetValue();
    for (ii = 0; ii < NumPoints; ii++) {
#if ArrayExprFuncs_cxx_FIX_IN_LINUX_NEXT
        Iter.setValue(ii,
                      ((sin (M_PI * ((ii * ii * Ratio2) + (ii * Ratio3))) + 1.0) * Multi) + min.GetValue());
#else
        Iter.setValue(ii + NumSetup,
                      ((sin (M_PI * ((ii * ii * Ratio2) + (ii * Ratio3))) + 1.0) * Multi) + min.GetValue());
#endif
    }

    return ret;
}


ExprValueType EVA_CosSweep ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS8( result, num_setup_points, num_points, sample_freq, min, max,
	start_freq, stop_freq );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);

    double StartFreq = (start_freq.GetValue() <= stop_freq.GetValue()) ? start_freq.GetValue() : stop_freq.GetValue();
    double StopFreq = (start_freq.GetValue() > stop_freq.GetValue()) ? start_freq.GetValue() : stop_freq.GetValue();

    if (StopFreq > (sample_freq.GetValue() / 2.0)) {
	EV_WARNING4 (FALSE, "CosineSweep (%sHz, %sHz @ %sHz) - Sweep of frequency greater than nyquist (%sHz)",
		feng (StartFreq, 0), feng (StopFreq, 0), feng (sample_freq.GetValue(), 0), feng (sample_freq.GetValue() / 2.0, 0));
	return ret;
    }

    int NumSetup = (int) num_setup_points.GetValue();
    int NumPoints = (int) num_points.GetValue();

    if (!result.GetArrayId().SetNumPoints(NumPoints + NumSetup))
        return ret;

    result.GetArrayId().SetIndexStep(1 / sample_freq.GetValue());
    
    ev_DataArrayIterator Iter(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    if (Iter.Done()) return ret;

    ret = result;

    double Ratio1 = (-2.0 * M_PI * StartFreq) / sample_freq.GetValue();
    double Multi = (max.GetValue() - min.GetValue()) / 2;
    int ii = 0;
    for (ii = 0; ii < NumSetup; ii++) {
        Iter.setCurrentValue(((cos ((NumSetup - ii) * Ratio1) + 1.0) * Multi) + min.GetValue());
    }

    double Delta = StopFreq - StartFreq;
    double Ratio2 = Delta / ((NumPoints - 1) * sample_freq.GetValue());
    double Ratio3 = (2.0 * StartFreq) / sample_freq.GetValue();
    for (ii = 0; ii < NumPoints; ii++) {
        Iter.setValue(ii,
                      ((cos (M_PI * ((ii * ii * Ratio2) + (ii * Ratio3))) + 1.0) * Multi) + min.GetValue());
    }

    return ret;
}


// This function is used for all of the ConvertArray funcs:
//   ConvertArrayToInt, ConvertArrayToUnsigned and ConvertArrayToFloat
// They use to need to be separate functions because they called the type specific
// getters/setters. But now the iterator handles that. So the only difference between 
// these converts is their return type functions which set up the data type in the
// result array.
ExprValueType EVA_CopyArr( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( result, arrIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret (BAD_FLOAT_NUMBER);
    
    if (!arrIn.GetArrayId().IsValid())
      return ret;

    ev_ArrayCoordinate maxCoord(arrIn.GetArrayId().GetMaxCoord());
    if (maxCoord.IsValid()  &&  result.GetArrayId().SetNumPoints(maxCoord)) {

      // Set the result index steps/offsets to match the input.
      int numDimensions = arrIn.GetArrayId().GetNumDimensions();
      for (int dim = 0; dim < numDimensions; dim++) {
	result.GetArrayId().SetIndexStep(arrIn.GetArrayId().GetIndexStep(dim).GetValue(), dim);
	result.GetArrayId().SetIndexOffset(arrIn.GetArrayId().GetIndexOffset(dim).GetValue(), dim);
      }

      ev_DataArrayIterator IterResult(*result.GetArrayId().GetDataArray(), ev_ExprSite);
      ev_ConstDataArrayIterator IterArrIn(*arrIn.GetArrayId().GetDataArray(), ev_ExprSite);
      while (!IterResult.Done())
        IterResult.setCurrentValue(IterArrIn.getCurrentValue());

      ret = result;
      
    }

    return ret;
}


ExprValueType EVA_SumElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to 0.0
	double rval = 0.0;
    
	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn = arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;

                // iterate the array and sum the values	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  rval += val;
                }
        }

	// Set the return value
	ret.SetValue( rval );

	// Return the value
	return ret;
}



ExprValueType EVA_RangeElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to 0.0
	double max = TR_NO_FLOAT;
	double min = TR_NO_FLOAT;
    	int first = 1;

	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn = arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;
	
                // iterate the array and find the min/max the values	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();

                  // If we are first, update max and min
                  if( first ) {
                    max = min = val;
                    first = 0;
                  }

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  // If we are greater than the max, update the max to ourself
                  if( val > max ) max = val;

                  // If we are less than the min, update the min to ourself
                  if( val < min ) min = val;
                }
        }


	// Set the return value
	ret.SetValue( max - min );

	// Return the value
	return ret;
}



ExprValueType EVA_MeanElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to 0.0
	double rval = 0.0;
	int elems = 0;
    
	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn = arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;
	
                // iterate the array and sum the values	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  rval += val;
                  elems++;
                }
	}

	// Set the return value
	ret.SetValue( rval / double(elems) );

	// Return the value
	return ret;
}


ExprValueType EVA_MaxElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to no float
	double max = TR_NO_FLOAT;
	int first = 1;
    
	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn = arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;
	
                // iterate the array and find the max value	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();

                  // If we are first, update max
                  if( first ) {
                    max = val;
                    first = 0;
                  }

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  // If we are greater than the max, update the max to ourself
                  if( val > max ) max = val;
                }
        }

	// Return the value
	return max;
}



ExprValueType EVA_AbsMaxElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to no float
	double abs_max = 0.0;
	double max = TR_NO_FLOAT;
	int first = 1;
    
	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn =  arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;
	
                // iterate the array and find the absolute max value	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();
                  double abs_val = fabs(val);

                  // If we are first, update max
                  if( first ) {
                    max = val;
                    first = 0;
                  }

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  // If we are greater than the max, update the max to ourself
                  if( abs_val > abs_max ) {
                    max = val;
                    abs_max = abs_val;
                  }
                }
        }

	// Return the value
	return max;
}


ExprValueType EVA_MinElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to no float
	double min = TR_NO_FLOAT;
	int first = 1;
    
	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn = arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;
	
                // iterate the array and find the min value	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();

                  // If we are first, update min
                  if( first ) {
                    min = val;
                    first = 0;
                  }

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  // If we are less than the min, update the min to ourself
                  if( val < min ) min = val;
                }
        }

	// Return the value
	return min;
}


ExprValueType EVA_AbsMinElements( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( NumberOfParameters, arrsIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    // I am leaving the initialization with BAD_FLOAT_NUMBER but what is actually
    // important from the expression processor's point of view is that it has
    // an invalid array id.
    ExprValueType ret( BAD_FLOAT_NUMBER );

	// Set the return value to 0.0
	double abs_min = 0.0;
	double min = TR_NO_FLOAT;
	int first = 1;
    
	// Set up the temp space
	const ExprValueType *arrIn = NULL;

	// Recurse through the args
	for( int paramnum=0; paramnum < NumberOfParameters; paramnum++ ) {

		// Read in our argument
		arrIn = arrsIn[paramnum];

		// Make sure the array is valid
		if (!arrIn || !arrIn->GetArrayId().IsValid())
		  return ret;
	
                // iterate the array and find the min value	
                ev_ConstDataArrayIterator Iter(*(arrIn->GetArrayId().GetDataArray()), 
                                               ev_ExprSite);
                while (!Iter.Done()) {
                  double val = Iter.getCurrentValue();
                  double absVal = fabs(val);

                  // If we are first, update max
                  if( first ) {
                    min = val;
                    abs_min = absVal;
                    first = 0;
                  }

                  // if we have any of the "bad" values, return it
                  int intVal = (int)val;
                  if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
                      val == BAD_FLOAT_NUMBER) {
                    ret.SetValue( TR_NO_FLOAT );
                    return ret;
                  }
                  else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
                    ret.SetValue( TR_NO_INT );
                    return ret;
                  }

                  // If we are less than the min, update the min to ourself
                  if( absVal < abs_min ) {
                    min = val;
                    abs_min = absVal;
                  }
                }
        }

	// Return the value
	return min;
}


ExprValueType EVA_IndexMinElements( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( arrIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    ExprValueType ret( TR_NO_INT );

	// Set the return value to no float
	double min = TR_NO_FLOAT;
	int first = 1;

	if( arrIn.GetArrayId().GetNumDimensions() > 1 ) {
                Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_ARRAY_NO_MULTIDIMENSION", 
			      "IndexMinElements");
		return ret;
	}
    
	
        // iterate the array and find the min value	
        ev_ConstDataArrayIterator Iter(*arrIn.GetArrayId().GetDataArray(), 
                                       ev_ExprSite);
	int minIndex = -1;
	int curIndex = -1;
        while (!Iter.Done()) {
          curIndex++;
          double val = Iter.getCurrentValue();

          // If we are first, update min
          if( first ) {
            min = val;
            minIndex = 0;
            first = 0;
          }

          // if we have any of the "bad" values, return TR_NO_INT
          int intVal = (int)val;
          if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
              val == BAD_FLOAT_NUMBER) {
            return ret;
          }
          else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
            return ret;
          }

          // If we are less than the min, update the min to ourself
          if( val < min ) {
            min = val;
            minIndex = curIndex;
          }
        }

	// Return the value
	return minIndex;
}


ExprValueType EVA_IndexMaxElements( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( arrIn );

    // Filled in by Expr::Evaluate() with the current site under evaluation
    extern ev_SiteNumber ev_ExprSite;

    ExprValueType ret( TR_NO_INT );

	// Set the return value to no float
	double max = TR_NO_FLOAT;
	int first = 1;

	if( arrIn.GetArrayId().GetNumDimensions() > 1 ) {
          Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_ARRAY_NO_MULTIDIMENSION", 
			"IndexMaxElements");
          return ret;
	}
    
	
        // iterate the array and find the max value	
        ev_ConstDataArrayIterator Iter(*arrIn.GetArrayId().GetDataArray(), 
                                       ev_ExprSite);
	int maxIndex = -1;
	int curIndex = -1;
        while (!Iter.Done()) {
          curIndex++;
          double val = Iter.getCurrentValue();

          // If we are first, update min
          if( first ) {
            max = val;
            maxIndex = 0;
            first = 0;
          }

          // if we have any of the "bad" values, return TR_NO_INT
          int intVal = (int)val;
          if (val == TR_NO_FLOAT || val == TR_MULTI_FLOAT || 
              val == BAD_FLOAT_NUMBER) {
            return ret;
          }
          else if (intVal == TR_NO_INT || intVal == TR_MULTI_INT) {
            return ret;
          }

          // If we are less than the min, update the min to ourself
          if( val > max ) {
            max = val;
            maxIndex = curIndex;
          }
        }

	// Return the value
	return maxIndex;
}


ExprValueType EVA_ArrBit ( EXPR_FUNC_ARGS )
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

    ev_ConstDataArrayIterator iterOld(*arr1.GetArrayId().GetDataArray(), ev_ExprSite);
    ev_DataArrayIterator iterNew(*result.GetArrayId().GetDataArray(), ev_ExprSite);
    while (!iterOld.Done()  &&  !iterNew.Done())
      iterNew.setCurrentBits(1U << iterOld.getCurrentBits());

    ret = result;
  }
  
  return ret;
}


