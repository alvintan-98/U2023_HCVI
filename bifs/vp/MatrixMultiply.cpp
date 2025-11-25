// ****************************** Unison ***************************************
// MatrixMultiply.cpp
// Source for vector processor MatrixMultiply function
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>
#include "internal/Vp.hxx"


/////////////////////////////////////////////////////////////////
/////////////////////////  MatrixMultiply  //////////////////////
/////////////////////////////////////////////////////////////////

// Checks parameters passed to MatrixMultiply function and returns true if they are correct 
// and reports about error and returns false if at least one of them is incorrect
static bool checkMatrixMultiplyParams(const FloatS2D& arr1, const UnsignedS Incr1C, const UnsignedS Incr1R,
					const FloatS2D& arr2, const UnsignedS Incr2C, const UnsignedS Incr2R,
					FloatS2DRef arr3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
					const UnsignedS R1, const UnsignedS C2, const UnsignedS R2, SITE site)
{
	UTL_ErrorValueList values;
	if (arr1 == arr3)
	{
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_VP::MatrixMultiply function - "
	    "Input arr1 and output arr3 are the same", UTL_VOID,
	    site, values, __FILE__, __LINE__);
		return false;
	}
	if (arr2 == arr3)
	{
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::MatrixMultiply function - "
		"Input arr2 and output arr3 are the same", UTL_VOID,
		site, values, __FILE__, __LINE__);
		return false;
	}
	unsigned int uiSize = arr1.GetSize();
	if (arr1.GetSize(1) != R2 || (Incr1R * R1 * Incr1C * R2) > uiSize)
	{	
	    values.push_back( UTL_ErrorValueInfo("Input Array1 size", IntS(uiSize)) );
	    values.push_back( UTL_ErrorValueInfo("Input Array1 columns", IntS(arr1.GetSize(1))) );
	    values.push_back( UTL_ErrorValueInfo("R2", R2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_VP::MatrixMultiply function - "
	    "Input arr1 dimensions are incorrect", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    return false;
	}
	uiSize = arr2.GetSize();
	if (arr2.GetSize(2) != R2 || (Incr2R * R2 * Incr2C * C2) > uiSize)
	{	
		values.push_back( UTL_ErrorValueInfo("Input Array2 size", IntS(uiSize)) );
		values.push_back( UTL_ErrorValueInfo("Input Array2 rows", IntS(arr2.GetSize(2))) );
		values.push_back( UTL_ErrorValueInfo("R2", R2) );
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::MatrixMultiply function - "
		"Input arr2 dimensions are incorrect", UTL_VOID,
		site, values, __FILE__, __LINE__);
		return false;
	}
	uiSize = arr3.GetSize();
	if (arr3.GetSize(2) != R1 || (Incr3R * R1 * Incr3C * C2) > uiSize)
	{	
		values.push_back( UTL_ErrorValueInfo("Output Array3 size", IntS(uiSize)) );
		values.push_back( UTL_ErrorValueInfo("Output Array3 rows", IntS(arr3.GetSize(2))) );
		values.push_back( UTL_ErrorValueInfo("R1", R1) );
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::MatrixMultiply function - "
		"Output arr3 dimensions are incorrect", UTL_VOID,
		site, values, __FILE__, __LINE__);
		return false;
	}
	return true;
}

static void MatrixMultiply_fm(UTL_MT_StackS &stack)
{
	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;

	stack.PopConstFloat(arg1_from, arg1_to);
    const UnsignedS Incr1C = stack.PopConstUnsignedS();
    const UnsignedS Incr1R = stack.PopConstUnsignedS();
	stack.PopConstFloat(arg2_from, arg2_to);
    const UnsignedS Incr2C = stack.PopConstUnsignedS();
    const UnsignedS Incr2R = stack.PopConstUnsignedS();
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr3C = stack.PopConstUnsignedS();
    const UnsignedS Incr3R = stack.PopConstUnsignedS();
    const UnsignedS R1 = stack.PopConstUnsignedS();
    const UnsignedS C2 = stack.PopConstUnsignedS();
    const UnsignedS R2 = stack.PopConstUnsignedS();

	LTXC::Vp::MatrixMultiply(arg1_from, Incr1C, Incr1R, arg2_from, Incr2C, Incr2R, 
					 result_from, Incr3C, Incr3R, R1, C2, R2);
}

// Matrix multiplication. The arguments c_inc* and r_inc* are the column and row increments, 
// respectively, for <arr_1>, <arr_2>, and <arr_3>. The arguments <R1> and <R2> are 
// the number of rows in arrays 1 and 2, respectively; <C2> is the number of columns 
// in <Array2> (the number of columns in <Array1> is equal to the number of rows in <Array2>). 
// The result matrix <arr3> is of dimension <R1> by <C2>.
// The dimensions of two-dimensional arrays are defined as [row,column].
// Single site
void UTL_VP::MatrixMultiply(const FloatS2D& Array1, const UnsignedS Incr1C, const UnsignedS Incr1R,
					const FloatS2D& Array2, const UnsignedS Incr2C, const UnsignedS Incr2R,
					FloatS2DRef Array3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
					const UnsignedS R1, const UnsignedS C2, const UnsignedS R2)
{
	UTL_TRACE_BIFS_SSITE();

	if (!checkMatrixMultiplyParams(Array1, Incr1C, Incr1R, Array2, Incr2C, Incr2R, Array3, Incr3C, Incr3R, 
						 R1, C2, R2, NO_SITES))
		return;

	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::MatrixMultiply(arg1_from, Incr1C, Incr1R, arg2_from, Incr2C, Incr2R, 
						 result_from, Incr3C, Incr3R, R1, C2, R2);
	}
}

// Multi site
void UTL_VP::MatrixMultiply(const FloatM2D& Array1, const UnsignedS Incr1C, const UnsignedS Incr1R,
					const FloatM2D& Array2, const UnsignedS Incr2C, const UnsignedS Incr2R,
					FloatM2DRef Array3, const UnsignedS Incr3C, const UnsignedS Incr3R, 
					const UnsignedS R1, const UnsignedS C2, const UnsignedS R2)
{
	UTL_TRACE_BIFS_MSITE();

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
		if (!checkMatrixMultiplyParams(Array1[*si], Incr1C, Incr1R, Array2[*si], Incr2C, Incr2R, 
				Array3[*si], Incr3C, Incr3R, R1, C2, R2, *si))
			return;
    }    

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1C);
	stack.Push (Incr1R);
    stack.Push (Array2);
    stack.Push (Incr2C);
	stack.Push (Incr2R);
    stack.Push (Array3);
    stack.Push (Incr3C);
	stack.Push (Incr3R);
	stack.Push (R1);
	stack.Push (C2);
	stack.Push (R2);
	UTL_MT_Execute (MatrixMultiply_fm, stack);
}

