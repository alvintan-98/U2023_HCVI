// ****************************** Unison ***************************************
// Trigonometry.cpp
// Source for vector processor trigonometry functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include <math.h>
#include <complex>
#include "Checking.h"
#include "include/UTL_TracerExtensions.h"
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UnisonErrors.h"
#include "include/Profiler/ProfilerTimer.hxx"
#include "internal/Vp.h"

/*
* Shows an error message in case of bad value for ACos and Asin
*/
static void errorMsgAcosAsin(FloatS value,const StringS& fName, IntS index , SITE site = NO_SITES)
{
	UTL_ErrorValueList  value_list;
	value_list.push_back (UTL_ErrorValueInfo("Value", value));
	value_list.push_back (UTL_ErrorValueInfo("Array Index", index));
	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
				fName + " function - "
				"Value in Array Index is out of range -1 : +1", 
				 UTL_VOID, site, value_list, __FILE__, __LINE__);
}


/////////////////////////////////////////////////////////////////
///////////////////   ASin   ////////////////////////////////////
/////////////////////////////////////////////////////////////////
static void arcsin_m(UTL_MT_StackS &stack)
{
    const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	IntS &Index = stack.PopIntS();
    int index = Index;
	LTXC::Vp::ASin(arg_from, Incr1, result_from, Incr2, Len, &index);
    Index = index;
}

//The ASin routine computes the arc sine of elements of Array1 and puts the result into Array2. 
//Values returned are in radians from -pi/2 to +pi/2.
//Single site
void UTL_VP::ASin(const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(),-1, Incr1, Incr2, 0,Len, "UTL_VP::ASin", NO_SITES))
		return;

	const double *arg_from, *arg_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		int index = -1;
		LTXC::Vp::ASin(arg_from, Incr1, result_from, Incr2, Len, &index);
		if (index != -1)
			errorMsgAcosAsin(*(arg_from+index), "UTL_MATH::ASin", index);
	}
}

//The ASin routine computes the arc sine of elements of Array1 and puts the result into Array2. 
//Values returned are in radians from -pi/2 to +pi/2.
//Multi site
void UTL_VP::ASin(const FloatM1D& Array1, const UnsignedS Incr1, 
						FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2,0, Len, "UTL_VP::ASin", NO_SITES))
		return;

    IntM Index(-1);
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
    stack.Push (Index);
	UTL_MT_Execute (arcsin_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Index[*si1] != -1)
		{
			const double *arg_from, *arg_to;
			UTL_SV_Helpers::GetPointers(Array1[*si1], arg_from, arg_to);
			errorMsgAcosAsin(*(arg_from+Index[*si1]),"UTL_MATH::ASin",Index[*si1],*si1);
		}
	}
}

/////////////////////////////////////////////////////////////////
///////////////////   ACos   ////////////////////////////////////
/////////////////////////////////////////////////////////////////
static void arccos_m(UTL_MT_StackS &stack)
{
    const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	IntS &Index = stack.PopIntS();
    int index = Index;
	LTXC::Vp::ACos(arg_from, Incr1, result_from, Incr2, Len, &index);
    Index = index;
}

//The ACos routine computes the arc cosine of elements of Array1 and puts the result into Array2.
//Values returned are in radians from 0 to +pi.
//Single site
void UTL_VP::ACos(const FloatS1D& Array1, const UnsignedS Incr1,
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(),-1, Incr1, Incr2, 0,Len, "UTL_VP::ACos", NO_SITES))
		return;

	const double *arg_from, *arg_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		int index = -1;
		LTXC::Vp::ACos(arg_from, Incr1, result_from, Incr2, Len, &index);
		if (index != -1)
			errorMsgAcosAsin(*(arg_from+index), "UTL_MATH::ACos", index);
	}
}

//The ACos routine computes the arc cosine of elements of Array1 and puts the result into Array2.
//Values returned are in radians from 0 to +pi.
//Multi site
void UTL_VP::ACos(const FloatM1D& Array1, const UnsignedS Incr1,
						FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2,0, Len, "UTL_VP::ACos", NO_SITES))
		return;

    IntM Index(-1);
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
    stack.Push (Index);
	UTL_MT_Execute (arccos_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Index[*si1] != -1)
		{
			const double *arg_from, *arg_to;
			UTL_SV_Helpers::GetPointers(Array1[*si1], arg_from, arg_to);
			errorMsgAcosAsin(*(arg_from+Index[*si1]),"UTL_MATH::ACos",Index[*si1],*si1);
		}
	}
}

/////////////////////////////////////////////////////////////////
///////////////////     ATan     /////////////////////////////////
/////////////////////////////////////////////////////////////////
static void atn_m(UTL_MT_StackS &stack)
{
    const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::ATan(arg_from, Incr1, result_from, Incr2, Len);
}

//The ATan procedure sets designated elements of <array 2> equal to the arc tangent 
//of selected elements of <array 1>. 
//Results are in radians, in the range   (-pi/2, +pi/2).
//Single site
void UTL_VP::ATan(const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(),-1, Incr1, Incr2,0, Len, "UTL_VP::ATan", NO_SITES))
		return;

	const double *arg_from, *arg_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		LTXC::Vp::ATan(arg_from, Incr1, result_from, Incr2, Len);
	}
}

//The ATan procedure sets designated elements of <array 2> equal to the arc tangent 
//of selected elements of <array 1>. 
//Results are in radians, in the range   (-pi/2, +pi/2).
//Multi site
void UTL_VP::ATan(const FloatM1D& Array1, const UnsignedS Incr1, 
						FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2, 0, Len, "UTL_VP::ATan", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (atn_m, stack);
}

/////////////////////////////////////////////////////////////////
///////////////////    ATan2    /////////////////////////////////
/////////////////////////////////////////////////////////////////
static void atan2_m(UTL_MT_StackS &stack)
{
    const double *arg1_from, *arg1_to;
	stack.PopConstFloat(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const double *arg2_from, *arg2_to;
	stack.PopConstFloat(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::ATan2(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

//The ATan2 procedure sets designated elements of <array3> equal to the arc tangent of 
//complex numbers represented by pairs of selected elements of <Array1>, <Array2> with four-quadrant results.
//<array3[n]> = arc tangent (<Array1[n]> / Array2[n]).
//Results are in radians, in the range -pi to +pi. If both values of the
//input are zero, a zero is returned.
//Single site
void UTL_VP::ATan2(const FloatS1D& Array1, const UnsignedS Incr1, 
					 const FloatS1D& Array2, const UnsignedS Incr2,
					 FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(),Array2.GetSize(),Array3.GetSize(),Incr1,Incr2,Incr3,Len,"UTL_VP::ATan2",NO_SITES))
		return;

	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::ATan2(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

//The ATan2 procedure sets designated elements of <array3> equal to the arc tangent of 
//complex numbers represented by pairs of selected elements of <Array1>, <Array2> with four-quadrant results.
//<array3[n]> = arc tangent (<Array1[n]> / Array2[n]).
//Results are in radians, in the range -pi to +pi. If both values of the
//input are zero, a zero is returned.
//Multi site
void UTL_VP::ATan2(const FloatM1D& Array1, const UnsignedS Incr1, 
					 const FloatM1D& Array2, const UnsignedS Incr2,
					 FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize1 = Array1.GetSize();
	unsigned int inArraySize2 = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize1, inArraySize2, outArraySize, Incr1, Incr2, Incr3, Len,"UTL_VP::ATan2",NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (atan2_m, stack);
}

/////////////////////////////////////////////////////////////////
///////////////////     Cos     /////////////////////////////////
/////////////////////////////////////////////////////////////////
static void cos_m(UTL_MT_StackS &stack)
{
    const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::Cos(arg_from, Incr1, result_from, Incr2, Len);
}

//The Cos procedure sets designated elements of <Array 2> equal to the cosine of selected 
//elements of <Array 1>. Input values are in radians.
//Single site
void UTL_VP::Cos(const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), -1, Incr1, Incr2, 0, Len, "UTL_VP::Cos", NO_SITES))
		return;

	const double *arg_from, *arg_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		LTXC::Vp::Cos(arg_from, Incr1, result_from, Incr2, Len);
	}
}

//The Cos procedure sets designated elements of <Array 2> equal to the cosine of selected 
//elements of <Array 1>. Input values are in radians.
//Multi site
void UTL_VP::Cos(const FloatM1D& Array1, const UnsignedS Incr1, 
						FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2, 0, Len, "UTL_VP::Cos", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (cos_m, stack);
}

/////////////////////////////////////////////////////////////////
///////////////////     Sin     /////////////////////////////////
/////////////////////////////////////////////////////////////////
static void sin_m(UTL_MT_StackS &stack)
{
    const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::Sin(arg_from, Incr1, result_from, Incr2, Len);
}

// The Sin procedure sets designated elements of <Array 2> equal to the sine of 
// selected elements of <Array 1>. Input values are in radians.
// Single site.
void UTL_VP::Sin(const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), -1, Incr1, Incr2, 0, Len, "UTL_VP::Sin", NO_SITES))
		return;

	const double *arg_from, *arg_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		LTXC::Vp::Sin(arg_from, Incr1, result_from, Incr2, Len);
	}
}

// The Sin procedure sets designated elements of <Array 2> equal to the sine of 
// selected elements of <Array 1>. Input values are in radians.
// Multi site.
void UTL_VP::Sin(const FloatM1D& Array1, const UnsignedS Incr1, 
						FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2,0, Len, "UTL_VP::Sin", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (sin_m, stack);
}

/////////////////////////////////////////////////////////////////
///////////////////     Tan     /////////////////////////////////
/////////////////////////////////////////////////////////////////
static void tan_m(UTL_MT_StackS &stack)
{
    const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *result_from, *result_to;
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::Tan(arg_from, Incr1, result_from, Incr2, Len);
}

// The Tan procedure sets designated elements of <Array2> equal to the tangent of 
// selected elements of <Array 1>. Input values are in radians.
// Single site
void UTL_VP::Tan(const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(),-1, Incr1, Incr2, 0, Len, "UTL_VP::Tan", NO_SITES))
		return;

	const double *arg_from, *arg_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		LTXC::Vp::Tan(arg_from, Incr1, result_from, Incr2, Len);
	}
}

// The Tan procedure sets designated elements of <Array2> equal to the tangent of 
// selected elements of <Array 1>. Input values are in radians.
// Multi site
void UTL_VP::Tan(const FloatM1D& Array1, const UnsignedS Incr1, 
						FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2, 0, Len, "UTL_VP::Tan", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (tan_m, stack);
}


/////////////////////////////////////////////////////////////////
///////////////   Schafer's Phase Unwrap rad   //////////////////
/////////////////////////////////////////////////////////////////

// The PhaseUnwrapRad routine performs a Schafer's Phase Unwrap. 
// It limits the discontinuities of a vector of consecutive phase angles, 
// in radians, by monitoring the change in angle along the array. 
// The scalar must be a variable, it cannot be a literal number, constant or expression. 

/* Factors for LTXC::Vp::PhaseUnwrap... */
#define VP_SCAL_PTYPE_FCIRCLE                             (1.0)  
/* Phase Type - Fractions of a circle */

#define VP_SCAL_PTYPE_RAD                                 (0.62831853071795862e001)
/* Phase Type - Radians */
static void phase_unwrap_rad_m(UTL_MT_StackS &stack)
{
	FloatS scalar = stack.PopFloatS();
    const double *array_input_from, *array_input_to;
	stack.PopConstFloat(array_input_from, array_input_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *array_output_from, *array_output_to;
	stack.PopFloat(array_output_from, array_output_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::PhaseUnwrap(VP_SCAL_PTYPE_RAD, scalar, array_input_from, Incr1, array_output_from, Incr2, Len);
}

// Single site
void UTL_VP::PhaseUnwrapRad(FloatS scalar, const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(),-1, Incr1, Incr2,0, Len, "UTL_VP::PhaseUnwrapRad", NO_SITES))
		return;

	const double *array_input_from, *array_input_to;
	double *array_output_from, *array_output_to;
	if (UTL_SV_Helpers::GetPointers(Array1, array_input_from, array_input_to) &&
		UTL_SV_Helpers::GetPointers(Array2, array_output_from, array_output_to))
	{
		LTXC::Vp::PhaseUnwrap(VP_SCAL_PTYPE_RAD, scalar, array_input_from, Incr1, array_output_from, Incr2, Len);
	}
}

// Multi site
void UTL_VP::PhaseUnwrapRad(FloatS scalar, const FloatM1D& Array1, const UnsignedS Incr1, 
					FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2, 0, Len, "UTL_VP::PhaseUnwrapRad", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (scalar);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (phase_unwrap_rad_m, stack);
}

/////////////////////////////////////////////////////////////////
///////////////     Schafer's Phase Unwrap     //////////////////
/////////////////////////////////////////////////////////////////

// The vp_phase_unwrap routine performs a Schafer's Phase Unwrap. 
// It limits the discontinuities of a vector of consecutive phase angles, 
// expressed as fractions of a circle per array index, by monitoring 
// the change in angle along the array. The scalar must be a variable, 
// it cannot be a literal number, constant, or expression.

static void phase_unwrap_m(UTL_MT_StackS &stack)
{
	FloatS scalar = stack.PopFloatS();
    const double *array_input_from, *array_input_to;
	stack.PopConstFloat(array_input_from, array_input_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *array_output_from, *array_output_to;
	stack.PopFloat(array_output_from, array_output_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::PhaseUnwrap(VP_SCAL_PTYPE_FCIRCLE, scalar, array_input_from, Incr1, array_output_from, Incr2, Len);
}

// Single site
void UTL_VP::PhaseUnwrap(FloatS scalar, const FloatS1D& Array1, const UnsignedS Incr1, 
						FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(),-1, Incr1, Incr2,0, Len, "UTL_VP::PhaseUnwrap", NO_SITES))
		return;

	const double *array_input_from, *array_input_to;
	double *array_output_from, *array_output_to;
	if (UTL_SV_Helpers::GetPointers(Array1, array_input_from, array_input_to) &&
		UTL_SV_Helpers::GetPointers(Array2, array_output_from, array_output_to))
	{
		LTXC::Vp::PhaseUnwrap(VP_SCAL_PTYPE_FCIRCLE, scalar, array_input_from, Incr1, array_output_from, Incr2, Len);
	}
}

// Multi site
void UTL_VP::PhaseUnwrap(FloatS scalar, const FloatM1D& Array1, const UnsignedS Incr1, 
					FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, outArraySize, -1, Incr1, Incr2, 0, Len, "UTL_VP::PhaseUnwrap", NO_SITES))
			return;

   	UTL_MT_Stack stack;
    stack.Push (scalar);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (phase_unwrap_m, stack);
}


