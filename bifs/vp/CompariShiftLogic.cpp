// ****************************** Unison ***************************************
// CompariShiftLogic.cpp
// Source for vector processor comparison,Shift,Logical functions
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
#include "internal/Vp.hxx"


/////////////////////////////////////////////////////////////////
/////////////////// CompareEqual  /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The CompareEqual procedure compares two vectors, element-by-element, and returns the results 
// to a third vector. The elements of <Array1> and <Array2> are compared to each other: 
// if the particular element of <Array 1> is not equal to the particular element 
// of <Array2>, then a zero (0) is returned to the particular element of <Array 3>. 
// If the <Array1> element is equal to the <Array2> element, a one (1) is returned to <Array3>.

static void cmp_eq_uim(UTL_MT_StackS &stack)
{
	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;

	stack.PopConstUnsigned(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstUnsigned(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopUnsigned(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

static void cmp_eq_im(UTL_MT_StackS &stack)
{
	const int *arg1_from, *arg1_to;
	const int *arg2_from, *arg2_to;
	int *result_from, *result_to;

	stack.PopConstInt(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstInt(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopInt(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

static void cmp_eq_fm(UTL_MT_StackS &stack)
{
	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;

	stack.PopConstFloat(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstFloat(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

// Single site
void UTL_VP::CompareEqual(const UnsignedS1D& Array1, const UnsignedS Incr1,
							   const UnsignedS1D& Array2, const UnsignedS Incr2,
							   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareEqual", NO_SITES))
		return;

	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Single site
void UTL_VP::CompareEqual(const IntS1D& Array1, const UnsignedS Incr1,
							   const IntS1D& Array2, const UnsignedS Incr2,
							   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareEqual", NO_SITES))
		return;

	const int *arg1_from, *arg1_to;
	const int *arg2_from, *arg2_to;
	int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Single site
void UTL_VP::CompareEqual(const FloatS1D& Array1, const UnsignedS Incr1,
							   const FloatS1D& Array2, const UnsignedS Incr2,
							   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareEqual", NO_SITES))
		return;

	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Multi site
void UTL_VP::CompareEqual(const UnsignedM1D& Array1, const UnsignedS Incr1,
							   const UnsignedM1D& Array2, const UnsignedS Incr2,
							   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareEqual", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_eq_uim, stack);
}

// Multi site
void UTL_VP::CompareEqual(const IntM1D& Array1, const UnsignedS Incr1,
							   const IntM1D& Array2, const UnsignedS Incr2,
							   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareEqual", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_eq_im, stack);
}

// Multi site
void UTL_VP::CompareEqual(const FloatM1D& Array1, const UnsignedS Incr1,
							   const FloatM1D& Array2, const UnsignedS Incr2,
							   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareEqual", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_eq_fm, stack);
}

/////////////////////////////////////////////////////////////////
/////////////////// CompareGreaterOrEqual  /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The CompareGreaterOrEqual procedure compares two vectors, element-by-element, and returns the results 
// to a third vector. The elements of <Array1> and <Array2> are compared to each other: 
// if the particular element of <Array1> is less than the particular element of <Array2>, 
// then a zero (0) is returned to the particular element of <Array3>. 
// If the <Array1> element is greater than or equal to the  <Array2> element, 
// a one (1) is returned to <Array3>.

static void cmp_ge_uim(UTL_MT_StackS &stack)
{
	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;

	stack.PopConstUnsigned(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstUnsigned(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopUnsigned(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareGreaterOrEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

static void cmp_ge_im(UTL_MT_StackS &stack)
{
	const int *arg1_from, *arg1_to;
	const int *arg2_from, *arg2_to;
	int *result_from, *result_to;

	stack.PopConstInt(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstInt(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopInt(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareGreaterOrEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

static void cmp_ge_fm(UTL_MT_StackS &stack)
{
	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;

	stack.PopConstFloat(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstFloat(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareGreaterOrEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

// Single site
void UTL_VP::CompareGreaterOrEqual(const UnsignedS1D& Array1, const UnsignedS Incr1,
							   const UnsignedS1D& Array2, const UnsignedS Incr2,
							   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreaterOrEqual", NO_SITES))
		return;

	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareGreaterOrEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Single site
void UTL_VP::CompareGreaterOrEqual(const IntS1D& Array1, const UnsignedS Incr1,
							   const IntS1D& Array2, const UnsignedS Incr2,
							   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreaterOrEqual", NO_SITES))
		return;

	const int *arg1_from, *arg1_to;
	const int *arg2_from, *arg2_to;
	int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareGreaterOrEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Single site
void UTL_VP::CompareGreaterOrEqual(const FloatS1D& Array1, const UnsignedS Incr1,
							   const FloatS1D& Array2, const UnsignedS Incr2,
							   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreaterOrEqual", NO_SITES))
		return;

	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareGreaterOrEqual(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Multi site
void UTL_VP::CompareGreaterOrEqual(const UnsignedM1D& Array1, const UnsignedS Incr1,
							   const UnsignedM1D& Array2, const UnsignedS Incr2,
							   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreaterOrEqual", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_ge_uim, stack);
}

// Multi site
void UTL_VP::CompareGreaterOrEqual(const IntM1D& Array1, const UnsignedS Incr1,
							   const IntM1D& Array2, const UnsignedS Incr2,
							   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreaterOrEqual", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_ge_im, stack);
}

// Multi site
void UTL_VP::CompareGreaterOrEqual(const FloatM1D& Array1, const UnsignedS Incr1,
							   const FloatM1D& Array2, const UnsignedS Incr2,
							   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreaterOrEqual", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_ge_fm, stack);
}

/////////////////////////////////////////////////////////////////
/////////////////// CompareGreater  /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The CompareGreater procedure compares two vectors, element-by-element, and returns  the results 
// to a third vector. The elements of <Array1> and <Array2> are compared to each other: 
// if the particular element of <Array1> is less than or equal to the particular element 
// of <Array2>, then a zero (0) is returned to the particular element of <Array3>. 
// If the <Array1> element is greater than the <Array2> element, a one (1) is returned to <Array3>.

static void cmp_gt_uim(UTL_MT_StackS &stack)
{
	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;

	stack.PopConstUnsigned(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstUnsigned(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopUnsigned(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareGreater(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

static void cmp_gt_im(UTL_MT_StackS &stack)
{
	const int *arg1_from, *arg1_to;
	const int *arg2_from, *arg2_to;
	int *result_from, *result_to;

	stack.PopConstInt(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstInt(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopInt(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareGreater(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

static void cmp_gt_fm(UTL_MT_StackS &stack)
{
	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;

	stack.PopConstFloat(arg1_from, arg1_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
	stack.PopConstFloat(arg2_from, arg2_to);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
	stack.PopFloat(result_from, result_to);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	LTXC::Vp::CompareGreater(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
}

// Single site
void UTL_VP::CompareGreater(const UnsignedS1D& Array1, const UnsignedS Incr1,
							   const UnsignedS1D& Array2, const UnsignedS Incr2,
							   UnsignedS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreater", NO_SITES))
		return;

	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareGreater(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Single site
void UTL_VP::CompareGreater(const IntS1D& Array1, const UnsignedS Incr1,
							   const IntS1D& Array2, const UnsignedS Incr2,
							   IntS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreater", NO_SITES))
		return;

	const int *arg1_from, *arg1_to;
	const int *arg2_from, *arg2_to;
	int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareGreater(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Single site
void UTL_VP::CompareGreater(const FloatS1D& Array1, const UnsignedS Incr1,
							   const FloatS1D& Array2, const UnsignedS Incr2,
							   FloatS1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(), 
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreater", NO_SITES))
		return;

	const double *arg1_from, *arg1_to;
	const double *arg2_from, *arg2_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array2, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array3, result_from, result_to))
	{
		LTXC::Vp::CompareGreater(arg1_from, Incr1, arg2_from, Incr2, result_from, Incr3, Len);
	}
}

// Multi site
void UTL_VP::CompareGreater(const UnsignedM1D& Array1, const UnsignedS Incr1,
							   const UnsignedM1D& Array2, const UnsignedS Incr2,
							   UnsignedM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreater", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_gt_uim, stack);
}

// Multi site
void UTL_VP::CompareGreater(const IntM1D& Array1, const UnsignedS Incr1,
							   const IntM1D& Array2, const UnsignedS Incr2,
							   IntM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreater", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_gt_im, stack);
}

// Multi site
void UTL_VP::CompareGreater(const FloatM1D& Array1, const UnsignedS Incr1,
							   const FloatM1D& Array2, const UnsignedS Incr2,
							   FloatM1DRef Array3, const UnsignedS Incr3, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), Array2.GetSize(), Array3.GetSize(),
						 Incr1, Incr2, Incr3, Len, "UTL_VP::CompareGreater", NO_SITES))
		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Array3);
	stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (cmp_gt_fm, stack);
}



/**
 * This procedure ANDs the selected elements of Array1 and
 * Array2 and puts the results in designated elements of
 * OuptputArray.
*/

void UTL_VP::And(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len3,
			"UTL_VP::And", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;
	const  int *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::And(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len3);
   	}
	
}

/*
*	single-site version of (unsigned) And function
*/

void UTL_VP::And(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len3,
			"UTL_VP::And", NO_SITES ))
    {	
    	return;
    }
   	
    const  unsigned int *inputFrom1, *inputTo1;
	const  unsigned int *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::And(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len3);
   	}
	
}


/*
* stack using helper function for multi-site (int) And function
*/

static void and_im (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	const int *inputFrom2, *inputTo2;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstInt (inputFrom2, inputTo2);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::And(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) And function
*/

void UTL_VP::And(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::And", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (and_im, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) And function
*/

static void and_uim (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *inputFrom2, *inputTo2;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (inputFrom2, inputTo2);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::And(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) And function
*/

void UTL_VP::And(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::And", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (and_uim, stack);        		
}

/**
 * This procedure ORs the selected elements of Array1 and
 * Array2 and puts the results in designated elements of
 * OuptputArray.
*/

void UTL_VP::Or(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Or", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;
	const  int *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Or(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}

/*
*	single-site version of (unsigned) Or function
*/
void UTL_VP::Or(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Or", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
	const  unsigned int *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
		
    	LTXC::Vp::Or(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}


/*
* stack using helper function for multi-site (int) Or function
*/

static void or_im (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	const int *inputFrom2, *inputTo2;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstInt (inputFrom2, inputTo2);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::Or(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) Or function
*/

void UTL_VP::Or(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Or", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (or_im, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) Or function
*/

static void or_uim (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *inputFrom2, *inputTo2;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (inputFrom2, inputTo2);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::Or(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (unsigned int) Or function
*/

void UTL_VP::Or(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Or", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (or_uim, stack);        		
}

/**
 * This procedure XORs the selected elements of Array1 and
 * Array2 and puts the results in designated elements of
 * OuptputArray.
*/

void UTL_VP::XOr(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::XOr", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;
	const  int *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::XOr(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}
/*
*	single-site version of (int) XOr function
*/

void UTL_VP::XOr(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::XOr", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::XOr(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}


/*
* stack using helper function for multi-site (int) XOr function
*/

static void xor_im (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	const int *inputFrom2, *inputTo2;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstInt (inputFrom2, inputTo2);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::XOr(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) XOr function
*/

void UTL_VP::XOr(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::XOr", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (xor_im, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) XOr function
*/

static void xor_uim (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *inputFrom2, *inputTo2;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (inputFrom2, inputTo2);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::XOr(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (unsigned int) XOr function
*/

void UTL_VP::XOr(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::XOr", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (xor_uim, stack);        		
}

/*
* Shows an error message in case of invalid length, sizes and shift value
*/

bool static checkShiftFuncParams(int shift, unsigned int inArray1Size, unsigned int Incr1, 						 
						 unsigned int outArraySize, unsigned int Incr2, unsigned int Len,
		const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = (Len - 1)*Incr1;
	unsigned int lastIndex2 = (Len - 1)*Incr2;	


	if (shift < 0 || shift > 32)
    {	
	    values.push_back( UTL_ErrorValueInfo("shift", UnsignedS(shift)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "shift must be in range 0 to 32", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }

    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", UnsignedS(Incr1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr1 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    
    if (Incr2 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr2", UnsignedS(Incr2)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr2 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    

    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", UnsignedS(Len)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }else
	{
	
		if ( inArray1Size <= lastIndex1  )
		{	
			values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArray1Size)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of the first array must be less than size of Array1", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}

		if ( outArraySize <= lastIndex2 )
		{	
			values.push_back( UTL_ErrorValueInfo("outArraySize size", UnsignedS(outArraySize)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex2)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of output array must be less than size of outArraySize", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}    
	}

	

	return ret;
}

/**
 * This procedure performs a left shift by <shift> bits of the
 *  selected elements of Array1 puts the results in
 *  designated elements of OuptputArray.
*/

void UTL_VP::LeftShift(const IntS& Shift, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::LeftShift", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;	
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::LeftShift(Shift, inputFrom1,Incr1,outFrom,Incr2,Len);
   	}
	
}

/*
*	single-site version of (unsigned int) LeftShift function
*/

void UTL_VP::LeftShift(const IntS& Shift, const UnsignedS1D& Array1, const UnsignedS& Incr1,
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::LeftShift", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::LeftShift(Shift, inputFrom1,Incr1,outFrom,Incr2,Len);
   	}
	
}


/*
* stack using helper function for multi-site (int) LeftShift function
*/

static void left_shift_im (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);	
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	UnsignedS Shift = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::LeftShift(Shift, inputFrom1,Incr1,outputFrom,Incr2,Len);
}

/*
*	multi-site version of (int) LeftShift function
*/

void UTL_VP::LeftShift(const IntS& Shift, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::LeftShift", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UnsignedM ShiftM((int)Shift);
	UTL_MT_Stack stack;	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	stack.Push (ShiftM);	
	UTL_MT_Execute (left_shift_im, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) LeftShift function
*/

static void left_shift_uim (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;	
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);	
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	UnsignedS Shift = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::LeftShift(Shift, inputFrom1,Incr1,outputFrom,Incr2,Len);
}

/*
*	multi-site version of (int) LeftShift function
*/

void UTL_VP::LeftShift(const IntS& Shift, const UnsignedM1D& Array1, const UnsignedS& Incr1,
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						
						 outArraySize, Incr2, Len,
			"UTL_VP::LeftShift", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);	
	UnsignedM Incr2M(Incr2);
	UnsignedM ShiftM((int)Shift);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (LenM);	
	stack.Push (ShiftM);	
	UTL_MT_Execute (left_shift_uim, stack);        		
}


/**
 * This procedure performs a right shift by <shift> bits of the
 *  selected elements of Array1 puts the results in
 *  designated elements of OuptputArray.
*/

void UTL_VP::RightShift(const IntS& Shift, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::RightShift", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;	
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::RightShift(Shift, inputFrom1,Incr1,outFrom,Incr2,Len);
   	}
	
}

/*
*	single-site version of (unsigned int) RightShift function
*/

void UTL_VP::RightShift(const IntS& Shift, const UnsignedS1D& Array1, const UnsignedS& Incr1,
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::RightShift", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::RightShift(Shift, inputFrom1,Incr1,outFrom,Incr2,Len);
   	}
	
}


/*
* stack using helper function for multi-site (int) RightShift function
*/

static void Right_shift_im (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);	
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	UnsignedS Shift = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::RightShift(Shift, inputFrom1,Incr1,outputFrom,Incr2,Len);
}

/*
*	multi-site version of (int) RightShift function
*/

void UTL_VP::RightShift(const IntS& Shift, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::RightShift", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UnsignedM ShiftM((int)Shift);
	UTL_MT_Stack stack;	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	stack.Push (ShiftM);	
	UTL_MT_Execute (Right_shift_im, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) RightShift function
*/

static void Right_shift_uim (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;	
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);	
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	UnsignedS Shift = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::RightShift(Shift, inputFrom1,Incr1,outputFrom,Incr2,Len);
}

/*
*	multi-site version of (int) RightShift function
*/

void UTL_VP::RightShift(const IntS& Shift, const UnsignedM1D& Array1, const UnsignedS& Incr1,
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!checkShiftFuncParams(Shift, inArray1Size, Incr1,						
						 outArraySize, Incr2, Len,
			"UTL_VP::RightShift", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);	
	UnsignedM Incr2M(Incr2);
	UnsignedM ShiftM((int)Shift);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (LenM);	
	stack.Push (ShiftM);	
	UTL_MT_Execute (Right_shift_uim, stack);        		
}

